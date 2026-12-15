#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include "fpgaCtl.h"
#include "pm.h"

#define BPOLY 0x1b //!< Lower 8 bits of (x^8+x^4+x^3+x+1), ie. (x^4+x^3+x+1).
#define BLOCKSIZE 16 //!< Block size in number of bytes.

#define KEY_COUNT 3

#if KEY_COUNT == 1
  #define KEYBITS 128 //!< Use AES128.
#elif KEY_COUNT == 2
  #define KEYBITS 192 //!< Use AES196.
#elif KEY_COUNT == 3
  #define KEYBITS 256 //!< Use AES256.
#else
  #error Use 1, 2 or 3 keys!
#endif

#if KEYBITS == 128
  #define ROUNDS 10 //!< Number of rounds.
  #define KEYLENGTH 16 //!< Key length in number of bytes.
#elif KEYBITS == 192
  #define ROUNDS 12 //!< Number of rounds.
  #define KEYLENGTH 24 //!< // Key length in number of bytes.
#elif KEYBITS == 256
  #define ROUNDS 14 //!< Number of rounds.
  #define KEYLENGTH 32 //!< Key length in number of bytes.
#else
  #error Key must be 128, 192 or 256 bits!
#endif


#define EXPANDED_KEY_SIZE (BLOCKSIZE * (ROUNDS+1)) //!< 176, 208 or 240 bytes.

static uint8_t AES_Key_Table[32];

static uint8_t block1[256]; //!< Workspace 1.
static uint8_t block2[256]; //!< Worksapce 2.
static uint8_t tempbuf[256];

static uint8_t *powTbl; //!< Final location of exponentiation lookup table.
static uint8_t *logTbl; //!< Final location of logarithm lookup table.
static uint8_t *sBox; //!< Final location of s-box.
static uint8_t *sBoxInv; //!< Final location of inverse s-box.
static uint8_t *expandedKey; //!< Final location of expanded key.

static void CalcPowLog(uint8_t *powTbl, uint8_t *logTbl)
{
	uint8_t i = 0;
	uint8_t t = 1;

	do {
		// Use 0x03 as root for exponentiation and logarithms.
		powTbl[i] = t;
		logTbl[t] = i;
		i++;

		// Muliply t by 3 in GF(2^8).
		t ^= (t << 1) ^ (t & 0x80 ? BPOLY : 0);
	}while( t != 1 ); // Cyclic properties ensure that i < 255.

	powTbl[255] = powTbl[0]; // 255 = '-0', 254 = -1, etc.
}

static void CalcSBox( uint8_t * sBox )
{
	uint8_t i, rot;
	uint8_t temp;
	uint8_t result;

	// Fill all entries of sBox[].
	i = 0;
	do {
		//Inverse in GF(2^8).
		if( i > 0 )
		{
			temp = powTbl[ 255 - logTbl[i] ];
		}
		else
		{
			temp = 0;
		}

		// Affine transformation in GF(2).
		result = temp ^ 0x63; // Start with adding a vector in GF(2).
		for( rot = 0; rot < 4; rot++ )
		{
			// Rotate left.
			temp = (temp<<1) | (temp>>7);

			// Add rotated byte in GF(2).
			result ^= temp;
		}

		// Put result in table.
		sBox[i] = result;
	} while( ++i != 0 );
}

static void CalcSBoxInv( uint8_t * sBox, uint8_t * sBoxInv )
{
	uint8_t i = 0;
	uint8_t j = 0;

	// Iterate through all elements in sBoxInv using  i.
	do {
	// Search through sBox using j.
		do {
			// Check if current j is the inverse of current i.
			if( sBox[ j ] == i )
			{
				// If so, set sBoxInc and indicate search finished.
				sBoxInv[ i ] = j;
				j = 255;
			}
		} while( ++j != 0 );
	} while( ++i != 0 );
}

static void CycleLeft( uint8_t * row )
{
	// Cycle 4 bytes in an array left once.
	uint8_t temp = row[0];

	row[0] = row[1];
	row[1] = row[2];
	row[2] = row[3];
	row[3] = temp;
}

static void InvMixColumn( uint8_t * column )
{
	uint8_t r0, r1, r2, r3;

	r0 = column[1] ^ column[2] ^ column[3];
	r1 = column[0] ^ column[2] ^ column[3];
	r2 = column[0] ^ column[1] ^ column[3];
	r3 = column[0] ^ column[1] ^ column[2];

	column[0] = (column[0] << 1) ^ (column[0] & 0x80 ? BPOLY : 0);
	column[1] = (column[1] << 1) ^ (column[1] & 0x80 ? BPOLY : 0);
	column[2] = (column[2] << 1) ^ (column[2] & 0x80 ? BPOLY : 0);
	column[3] = (column[3] << 1) ^ (column[3] & 0x80 ? BPOLY : 0);

	r0 ^= column[0] ^ column[1];
	r1 ^= column[1] ^ column[2];
	r2 ^= column[2] ^ column[3];
	r3 ^= column[0] ^ column[3];

	column[0] = (column[0] << 1) ^ (column[0] & 0x80 ? BPOLY : 0);
	column[1] = (column[1] << 1) ^ (column[1] & 0x80 ? BPOLY : 0);
	column[2] = (column[2] << 1) ^ (column[2] & 0x80 ? BPOLY : 0);
	column[3] = (column[3] << 1) ^ (column[3] & 0x80 ? BPOLY : 0);

	r0 ^= column[0] ^ column[2];
	r1 ^= column[1] ^ column[3];
	r2 ^= column[0] ^ column[2];
	r3 ^= column[1] ^ column[3];

	column[0] = (column[0] << 1) ^ (column[0] & 0x80 ? BPOLY : 0);
	column[1] = (column[1] << 1) ^ (column[1] & 0x80 ? BPOLY : 0);
	column[2] = (column[2] << 1) ^ (column[2] & 0x80 ? BPOLY : 0);
	column[3] = (column[3] << 1) ^ (column[3] & 0x80 ? BPOLY : 0);

	column[0] ^= column[1] ^ column[2] ^ column[3];
	r0 ^= column[0];
	r1 ^= column[0];
	r2 ^= column[0];
	r3 ^= column[0];

	column[0] = r0;
	column[1] = r1;
	column[2] = r2;
	column[3] = r3;
}

static void SubBytes( uint8_t * bytes, uint8_t count )
{
	do {
		*bytes = sBox[ *bytes ]; // Substitute every byte in state.
		bytes++;
	} while( --count );
}

static void InvSubBytesAndXOR( uint8_t * bytes, uint8_t * key, uint8_t count )
{
	do {
		// *bytes = sBoxInv[ *bytes ] ^ *key; // Inverse substitute every byte in state and add key.
		*bytes = block2[ *bytes ] ^ *key; // Use block2 directly. Increases speed.
		bytes++;
		key++;
	} while( --count );
}

static void InvShiftRows( uint8_t * state )
{
	uint8_t temp;

	// Note: State is arranged column by column.

	// Cycle second row right one time.
	temp = state[ 1 + 3*4 ];
	state[ 1 + 3*4 ] = state[ 1 + 2*4 ];
	state[ 1 + 2*4 ] = state[ 1 + 1*4 ];
	state[ 1 + 1*4 ] = state[ 1 + 0*4 ];
	state[ 1 + 0*4 ] = temp;

	// Cycle third row right two times.
	temp = state[ 2 + 0*4 ];
	state[ 2 + 0*4 ] = state[ 2 + 2*4 ];
	state[ 2 + 2*4 ] = temp;
	temp = state[ 2 + 1*4 ];
	state[ 2 + 1*4 ] = state[ 2 + 3*4 ];
	state[ 2 + 3*4 ] = temp;

	// Cycle fourth row right three times, ie. left once.
	temp = state[ 3 + 0*4 ];
	state[ 3 + 0*4 ] = state[ 3 + 1*4 ];
	state[ 3 + 1*4 ] = state[ 3 + 2*4 ];
	state[ 3 + 2*4 ] = state[ 3 + 3*4 ];
	state[ 3 + 3*4 ] = temp;
}

static void InvMixColumns( uint8_t * state )
{
	InvMixColumn( state + 0*4 );
	InvMixColumn( state + 1*4 );
	InvMixColumn( state + 2*4 );
	InvMixColumn( state + 3*4 );
}

static void XORBytes( uint8_t * bytes1, uint8_t * bytes2, uint8_t count )
{
	do {
		*bytes1 ^= *bytes2; // Add in GF(2), ie. XOR.
		bytes1++;
		bytes2++;
	} while( --count );
}

static void CopyBytes( uint8_t * to, uint8_t * from, uint8_t count )
{
	do {
		*to = *from;
		to++;
		from++;
	} while( --count );
}

static void KeyExpansion( uint8_t * expandedKey )
{
	uint8_t temp[4];
	uint8_t i;
	uint8_t Rcon[4] = { 0x01, 0x00, 0x00, 0x00 }; // Round constant.

	uint8_t * key = AES_Key_Table;

	// Copy key to start of expanded key.
	i = KEYLENGTH;
	do {
		*expandedKey = *key;
		expandedKey++;
		key++;
	} while( --i );

	// Prepare last 4 bytes of key in temp.
	expandedKey -= 4;
	temp[0] = *(expandedKey++);
	temp[1] = *(expandedKey++);
	temp[2] = *(expandedKey++);
	temp[3] = *(expandedKey++);

	// Expand key.
	i = KEYLENGTH;
	while( i < BLOCKSIZE*(ROUNDS+1) )
	{
		// Are we at the start of a multiple of the key size?
		if( (i % KEYLENGTH) == 0 )
		{
			CycleLeft( temp ); // Cycle left once.
			SubBytes( temp, 4 ); // Substitute each byte.
			XORBytes( temp, Rcon, 4 ); // Add constant in GF(2).
			*Rcon = (*Rcon << 1) ^ (*Rcon & 0x80 ? BPOLY : 0);
		}

		// Keysize larger than 24 bytes, ie. larger that 192 bits?
		#if KEYLENGTH > 24
		// Are we right past a block size?
		else if( (i % KEYLENGTH) == BLOCKSIZE ) {
		SubBytes( temp, 4 ); // Substitute each byte.
		}
		#endif

		// Add bytes in GF(2) one KEYLENGTH away.
		XORBytes( temp, expandedKey - KEYLENGTH, 4 );

		// Copy result to current 4 bytes.
		*(expandedKey++) = temp[ 0 ];
		*(expandedKey++) = temp[ 1 ];
		*(expandedKey++) = temp[ 2 ];
		*(expandedKey++) = temp[ 3 ];

		i += 4; // Next 4 bytes.
	}
}

static void InvCipher( uint8_t * block, uint8_t * expandedKey )
{
	uint8_t round = ROUNDS-1;
	expandedKey += BLOCKSIZE * ROUNDS;

	XORBytes( block, expandedKey, 16 );
	expandedKey -= BLOCKSIZE;

	do {
		InvShiftRows( block );
		InvSubBytesAndXOR( block, expandedKey, 16 );
		expandedKey -= BLOCKSIZE;
		InvMixColumns( block );
	} while( --round );

	InvShiftRows( block );
	InvSubBytesAndXOR( block, expandedKey, 16 );
}

static void aesDecInit(void)
{
	powTbl = block1;
	logTbl = block2;
	CalcPowLog( powTbl, logTbl );

	sBox = tempbuf;
	CalcSBox( sBox );

	expandedKey = block1;
	KeyExpansion( expandedKey );

	sBoxInv = block2; // Must be block2.
	CalcSBoxInv( sBox, sBoxInv );
}

static void aesDecrypt( uint8_t * buffer, uint8_t * chainBlock )
{
//	uint8_t temp[ BLOCKSIZE ];

//	CopyBytes( temp, buffer, BLOCKSIZE );
	InvCipher( buffer, expandedKey );
	XORBytes( buffer, chainBlock, BLOCKSIZE );
//	CopyBytes( chainBlock, temp, BLOCKSIZE );
}


static uint8_t AesEncodeNum[BLOCKSIZE];

static void aes_decode(uint32_t *code)
{
    aesDecInit();
    aesDecrypt((uint8_t *)code, AesEncodeNum);
}

static uint32_t aes_buf[BLOCKSIZE / sizeof(uint32_t)];
static uint32_t encode[BLOCKSIZE / sizeof(uint32_t)];


static aes_code_t aes_code;
void aes_init(void)
{
    pm.aes_code_read(&aes_code);

    for(int i = 0; i < 32; i++)
    {
        AES_Key_Table[i] = aes_code.key[i];
    }
    for(int i = 0; i < BLOCKSIZE; i++)
    {
        AesEncodeNum[i] = aes_code.encode[i];
    }    
}

void generate_dna(void)
{
    aes_buf[0] = fpga.dna_get();
    for(uint8_t i = 1; i < BLOCKSIZE / sizeof(uint32_t); i++)
    {
        aes_buf[i] = aes_buf[0] / i;
    }

    // printf("before encode:\n");
	// for(uint8_t i = 0; i < 4; i++)
	// {
	// 	printf("%#x,", aes_buf[i]);
	// }
	// printf("\n");   

    memcpy(encode, aes_code.dna, sizeof(encode));


   	// printf("read encode:\n");
	// for(uint8_t i = 0; i < 4; i++)
	// {
	// 	printf("%#x,", encode[i]);
	// }
	// printf("\n");    
    aes_decode(encode);

   	// printf("after decode:\n");
	// for(uint8_t i = 0; i < 4; i++)
	// {
	// 	printf("%#x,", encode[i]);
	// }
	// printf("\n");

    if(memcmp(encode, aes_buf, sizeof(encode)) == 0)
    {
        // printf("AES succeeded!\n");
    }
    else 
    {
        // printf("AES failed!\n");
    }
}