//#include "iq_rd_liquid.h"
//
//typedef struct WAV_RIFF {
//    /* chunk "riff" */
//    char ChunkID[4];   /* "RIFF" */
//    /* sub-chunk-size */
//    uint32_t ChunkSize; /* 36 + Subchunk2Size */
//    /* sub-chunk-data */
//    char Format[4];    /* "WAVE" */
//} liquid_RIFF_t;
//
//typedef struct WAV_FMT {
//    /* sub-chunk "fmt" */
//    char Subchunk1ID[4];   /* "fmt " */
//    /* sub-chunk-size */
//    uint32_t Subchunk1Size; /* 16 for PCM */
//    /* sub-chunk-data */
//    uint16_t AudioFormat;   /* PCM = 1*/
//    uint16_t NumChannels;   /* Mono = 1, Stereo = 2, etc. */
//    uint32_t SampleRate;    /* 8000, 44100, etc. */
//    uint32_t ByteRate;      /* = SampleRate * NumChannels * BitsPerSample/8 */
//    uint16_t BlockAlign;    /* = NumChannels * BitsPerSample/8 */
//    uint16_t BitsPerSample; /* 8bits, 16bits, etc. */
//} liquid_FMT_t;
//
//typedef struct WAV_data {
//    /* sub-chunk "data" */
//    char Subchunk2ID[4];   /* "data" */
//    /* sub-chunk-size */
//    uint32_t Subchunk2Size; /* data size */
//    /* sub-chunk-data */
////    Data_block_t block;
//} liquid_Data_t;
//
////typedef struct WAV_data_block {
////} Data_block_t;
//
//typedef struct WAV_fotmat {
//	liquid_RIFF_t riff;
//	liquid_FMT_t fmt;
//	liquid_Data_t data;
//} liquid_Wav;
//
//
//
//typedef struct {
//	FILE *fp;
//	liquid_Wav wav;
//	liquid_RIFF_t riff;
//	liquid_FMT_t fmt;
//	liquid_Data_t data;
//
//}liquid_struct;
//static liquid_struct liquid_str;
//
//
//int liquid_rd_wav_for_IQ_src(char * file_path,bool isInvIQ)
//{
//
//	liquid_str.fp = fopen(file_path, "rb");
//    if (!liquid_str.fp) {
//        return -1;
//    }
//    fread(&liquid_str.wav, 1, sizeof(liquid_str.wav), liquid_str.fp);
//    liquid_str.riff = liquid_str.wav.riff;
//    liquid_str.fmt = liquid_str.wav.fmt;
//    liquid_str.data = liquid_str.wav.data;
//

//	return 0;
//}
//
//int main_liquid() {
//    // options
//    unsigned int h_len = 13;    // filter semi-length (filter delay)
//    float r=0.9f;               // resampling rate (output/input)
//    float bw=0.5f;              // resampling filter bandwidth
//    float slsl=-60.0f;          // resampling filter sidelobe suppression level
//    unsigned int npfb=32;       // number of filters in bank (timing resolution)
//
//    // create resampler
//    resamp_crcf q = resamp_crcf_create(r,h_len,bw,slsl,npfb);
//
//    unsigned int n = (unsigned int)ceilf(r);
//    float complex x = 0+0*I;            // complex input
//    float complex y[n];         // output buffer
//    unsigned int num_written;   // number of values written to buffer
//
//    // ... initialize input ...
//
//    // execute resampler, storing result in output buffer
//    resamp_crcf_execute(q, x, y, &num_written);
//
//    // ... repeat as necessary ...
//
//    // clean up allocated objects
//    resamp_crcf_destroy(q);
//    return 0;
//}
