#include <assert.h>
#include <stdio.h>
#include <sys/time.h>
#include <stdbool.h>
#include <stdlib.h>

#include "file_record.h"

#define IQ_TEMP_FILE_NAME   "/mnt/sdcard/iq_temp.wav"

struct record_func_str file_record;
static void record_init(void)
{

}
static record_obj *record_create(RECORD_TYPE type, const char *name,
                                uint32_t samp_rate)
{
    if(type > RCD_AUDIO)
    {
        return NULL;
    }
    record_obj *obj = (record_obj *)malloc(sizeof(record_obj));
    assert(obj);
    memset(obj, 0, sizeof(record_obj));

    obj->type = type;

    snprintf(obj->file_name, sizeof(obj->file_name),
            "%s.wav", name);
    switch(type)
    {
        case RCD_IQ:
        {
            SF_INFO info = 
            {
                .samplerate = samp_rate,
                .channels = 2,
                .format = SF_FORMAT_WAV | SF_FORMAT_PCM_32
            };
#if IQ_NORMALIZATION            
            obj->iq_ecd = sf_open(IQ_TEMP_FILE_NAME, SFM_WRITE, &info);
            assert(obj->iq_ecd);           

            obj->iq_maximum = 0;
            obj->iq_samp_rate = samp_rate;
#else
            obj->iq_ecd = sf_open(obj->file_name, SFM_WRITE, &info);
            assert(obj->iq_ecd); 
#endif            
        }break;
        case RCD_AUDIO:
        {
#if USE_MA3_ENCODER             
            obj->audio_ecd = lame_init();
            assert(obj->audio_ecd);
            lame_set_in_samplerate(obj->audio_ecd, samp_rate);
            lame_set_num_channels(obj->audio_ecd, 1);
            lame_set_mode(obj->audio_ecd, MONO);

            int ret = lame_init_params(obj->audio_ecd);
            assert(ret != -1);

            obj->fp = fopen(file_name, "w");
            assert(obj->fp);
#else
            SF_INFO info = 
            {
                .samplerate = samp_rate,
                .channels = 1,
                .format = SF_FORMAT_WAV | SF_FORMAT_PCM_16
            };
            obj->audio_ecd = sf_open(obj->file_name, SFM_WRITE, &info);
            assert(obj->audio_ecd);
            
            snprintf(obj->file_name, sizeof(obj->file_name),
            "%s_sql.wav", name);
            obj->audio_rcd_sql = sf_open(obj->file_name, SFM_WRITE, &info);
            assert(obj->audio_rcd_sql);
#endif            
        }break;
        default:break;
    }

    return obj;
}
static int record_write_obj(SNDFILE *file, uint8_t *buf, uint32_t len, bool is_32bit)
{
    int ret = 0;
    sf_count_t w_cnt = 0;
    if(is_32bit == true)
    {
        int *tmp = (int *)buf;
        w_cnt = sf_write_int(file, buf, len);
    }
    else
    {
        w_cnt = sf_write_short(file, buf, len);
    }
    if(w_cnt < len)
    {
        if(sf_error(file) != SF_ERR_NO_ERROR)
        {
            ret = -1;
        }
        else
        {
            ret = RCD_SAVING;
        }
    } 

    return ret;
}
static int record_write(record_obj *obj, uint8_t *buf, uint32_t len)
{
    int ret = 0;
    switch(obj->type)
    {
        case RCD_IQ:
        {
            len /= sizeof(int32_t);
#if IQ_NORMALIZATION
            int32_t current;
            int32_t *iq_buf = (int32_t *)buf;
            for(int i = 0; i < len; i++)
            {
                current = iq_buf[i] < 0 ? (-iq_buf[i]) : iq_buf[i];
                if(obj->iq_maximum < current)
                {
                    obj->iq_maximum = current;
                }
            }
#endif            

            ret = record_write_obj(obj->iq_ecd, buf, len, true);           
        }break;
        case RCD_AUDIO:
        {
#if USE_MA3_ENCODER            
            ret = lame_encode_buffer(obj->audio_ecd, 
            (short *)buf,NULL, len, obj->buf, RECORD_BUF_LEN);
            if(ret < 0)
            {
                printf("encode failed: %d\n", ret);
                assert(0);
            }
            else if(ret > 0)
            {
                if(fwrite(obj->buf, 1, ret, obj->fp) < ret)
                {
                    printf("really write bytes: %d\n", ret);
                    if(ferror(obj->fp))
                    {
                        ret = -1;
                    }
                    else 
                    {
                        ret = 1;
                    }
                    file_record.stop(obj);
                }
                else
                {
                    ret = 0;
                }
            }
#else
        len /= sizeof(int16_t);
        ret = record_write_obj(obj->audio_ecd, buf, len, false);
#endif            
            
        }break;
        default:break;
    }

    return ret;
}
static int record_write_sql(record_obj *obj, uint8_t *buf, uint32_t len)
{
    int ret = 0;
    switch(obj->type)
    {
        case RCD_IQ:
        {
          
        }break;
        case RCD_AUDIO:
        {
            len /= sizeof(int16_t);
            ret = record_write_obj(obj->audio_rcd_sql, buf, len, false);            
        }break;
        default:break;
    }

    return ret;
}
static void record_stop_obj(SNDFILE **file)
{
    if(*file)
    {
        sf_write_sync(*file);
        sf_close(*file);
        *file = NULL;
        sync();
    }
}
#if IQ_NORMALIZATION
static void record_iq_scale(record_obj *obj)
{
    float scale = (double)INT32_MAX / (double)obj->iq_maximum;

    SF_INFO info = 
    {
        .samplerate = obj->iq_samp_rate,
        .channels = 2,
        .format = SF_FORMAT_WAV | SF_FORMAT_PCM_32
    };
    obj->iq_ecd = sf_open(IQ_TEMP_FILE_NAME, SFM_READ, &info);
    assert(obj->iq_ecd);
    SNDFILE *iq_file = sf_open(obj->file_name, SFM_WRITE, &info);
    assert(iq_file);         

    #define SCALE_BUF_SIZE (10240)
    int32_t *scale_buf = (int32_t *)malloc(SCALE_BUF_SIZE * sizeof(int32_t));
    assert(scale_buf);
    sf_count_t read_cnt = 0;
    do
    {
        read_cnt = sf_read_int(obj->iq_ecd, scale_buf, SCALE_BUF_SIZE);
        for(int i = 0; i < read_cnt; i++)
        {
            scale_buf[i] *= scale;
        }
        sf_write_int(iq_file, scale_buf, read_cnt);
    }while(read_cnt == SCALE_BUF_SIZE);

    sf_close(iq_file);
    sf_close(obj->iq_ecd);
    free(scale_buf);

    system("rm -f " IQ_TEMP_FILE_NAME);
    sync();
}
#endif
static void record_stop(record_obj *obj)
{
    switch(obj->type)
    {
        case RCD_IQ:
        {
            record_stop_obj(&obj->iq_ecd);
#if IQ_NORMALIZATION            
            record_iq_scale(obj);
#endif            
        }break;
        case RCD_AUDIO:
        {
#if USE_MA3_ENCODER
            if(obj->fp)
            {
                fclose(obj->fp);
                obj->fp = NULL;
            }
            
            if(obj->audio_ecd)
            {
                lame_close(obj->audio_ecd);
                obj->audio_ecd = NULL;
            }
#else
            record_stop_obj(&obj->audio_ecd);
            record_stop_obj(&obj->audio_rcd_sql);
#endif            
        }break;
        default:break;
    }
    free(obj);
}

void record_str_init(void)
{
    file_record.init = record_init;
    file_record.create = record_create;
    file_record.write = record_write;
    file_record.write_sql = record_write_sql;
    file_record.stop = record_stop;
}