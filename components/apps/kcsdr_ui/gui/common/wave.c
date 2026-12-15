#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "wave.h"
#include "../app_config/app_config.h"

static int wave_main(void)
{
	FILE *fp = NULL;

    Wav wav;
    RIFF_t riff;
    FMT_t fmt;
    Data_t data;

    fp = fopen("test.wav", "rb");
    if (!fp) {
    	printf_str("can't open audio file\n");
        exit(1);
    }

    fread(&wav, 1, sizeof(wav), fp);

    riff = wav.riff;
    fmt = wav.fmt;
    data = wav.data;

    printf_str("ChunkID \t%c%c%c%c\n", riff.ChunkID[0], riff.ChunkID[1], riff.ChunkID[2], riff.ChunkID[3]);
    printf_str("ChunkSize \t%d\n", riff.ChunkSize);
    printf_str("Format \t\t%c%c%c%c\n", riff.Format[0], riff.Format[1], riff.Format[2], riff.Format[3]);

    printf_str("\n");

    printf_str("Subchunk1ID \t%c%c%c%c\n", fmt.Subchunk1ID[0], fmt.Subchunk1ID[1], fmt.Subchunk1ID[2], fmt.Subchunk1ID[3]);
    printf_str("Subchunk1Size \t%d\n", fmt.Subchunk1Size);
    printf_str("AudioFormat \t%d\n", fmt.AudioFormat);
    printf_str("NumChannels \t%d\n", fmt.NumChannels);
    printf_str("SampleRate \t%d\n", fmt.SampleRate);
    printf_str("ByteRate \t%d\n", fmt.ByteRate);
    printf_str("BlockAlign \t%d\n", fmt.BlockAlign);
    printf_str("BitsPerSample \t%d\n", fmt.BitsPerSample);

    printf_str("\n");

    printf_str("blockID \t%c%c%c%c\n", data.Subchunk2ID[0], data.Subchunk2ID[1], data.Subchunk2ID[2], data.Subchunk2ID[3]);
    printf_str("blockSize \t%d\n", data.Subchunk2Size);

    printf_str("\n");

//	duration = Subchunk2Size / ByteRate
    printf_str("duration \t%d\n", data.Subchunk2Size / fmt.ByteRate);

}
