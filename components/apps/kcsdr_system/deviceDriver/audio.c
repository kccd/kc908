#include "audio.h"
#include "../debug.h"
#include <alsa/asoundlib.h>
#include <alsa/mixer.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include "pm.h"
#include "../deviceDriver/cb.h"
#include "../deviceDriver/fpgaCtl.h"
#include "../deviceDriver/axiDma.h"

#include <sndfile.h>

#define PLAYBACK_BUF_FRAME_CNT    (ADUIO_SOURCE_LEN / 2 * 4)

struct audio_func_str   audio;
struct card_ctl
{
   snd_mixer_t                  *handle;
   snd_mixer_selem_id_t         *sid;
   long                         vol_maximum;
   long                         vol_minimum;
   snd_mixer_elem_t             *elem;                    
};

struct wave_file_data {
    SNDFILE* fp;
    float offset_time;
    int offset;
    int current;
    bool run;
    pthread_mutex_t   mtx;
    SF_INFO info;
    pthread_t         t_play;
};

static struct
{
    snd_pcm_t           *playback_speaker;
    snd_pcm_t           *record;
    struct card_ctl     speaker;
    struct card_ctl     hand;
    audio_device        out_dev;
    bool                is_hand;
    uint8_t             current_vol;
    pthread_t           t_record;
    bool                record_status;
    bool                record_running;
    pthread_t           t_play;
    bool                play_status; 
    bool                play_running;
    bool                audio_rst;
    struct wave_file_data      wave_file;   
}audio_val;
DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);
static bool audio_playback_init(snd_pcm_t  **playback, char *name)
{
    bool ret = true;
    int err = 0;
    snd_pcm_hw_params_t *hw_params;
    //以输出流的方式打开
    //if ((err = snd_pcm_open (&audio.playback, "default", SND_PCM_STREAM_PLAYBACK, SND_PCM_NONBLOCK)) < 0) {
    if ((err = snd_pcm_open (playback, name, SND_PCM_STREAM_PLAYBACK, 0)) < 0) {
            ERR("cannot open audio device (%s)\n",
                     snd_strerror (err));
            goto quick_out;
    }

    //申请参数结构内存
    if ((err = snd_pcm_hw_params_malloc (&hw_params)) < 0) {
            ERR("cannot allocate hardware parameter structure (%s)\n",
                     snd_strerror (err));
            goto quick_out;
    }

    //获取目前的参数
    if ((err = snd_pcm_hw_params_any (*playback, hw_params)) < 0) {
            ERR("cannot initialize hardware parameter structure (%s)\n",
                     snd_strerror (err));
            goto quick_out;
    }

    //左右声道交替采样
    if ((err = snd_pcm_hw_params_set_access (*playback, hw_params, SND_PCM_ACCESS_RW_INTERLEAVED)) < 0) {
            ERR("cannot set access type (%s)\n",
                     snd_strerror (err));
            goto quick_out;
    }
    //pcm,小端模式
    if ((err = snd_pcm_hw_params_set_format (*playback, hw_params, SND_PCM_FORMAT_S32_LE)) < 0) {
            ERR ("cannot set sample format (%s)\n",
                     snd_strerror (err));
            goto quick_out;
    }
    unsigned int rate = AUDIO_RATE;
    if ((err = snd_pcm_hw_params_set_rate_near (*playback, hw_params, &rate, 0)) < 0) {
            ERR ("cannot set sample rate (%s)\n",
                     snd_strerror (err));
            goto quick_out;
    }
    unsigned long frames = ADUIO_SOURCE_LEN / 2;
    int dir = 0;
    if ((err = snd_pcm_hw_params_set_period_size_near (*playback, hw_params, &frames, &dir)) < 0) {
            ERR ("cannot set period size (%s)\n",
                     snd_strerror (err));
            goto quick_out;
    }
    unsigned long buffer_size = PLAYBACK_BUF_FRAME_CNT;
    if ((err = snd_pcm_hw_params_set_buffer_size_near (*playback, hw_params, &buffer_size)) < 0) {
            ERR ("cannot set buffer size (%s)\n",
                     snd_strerror (err));
            goto quick_out;
    }
    //双通道输出
    if ((err = snd_pcm_hw_params_set_channels (*playback, hw_params, 2)) < 0) {
            ERR ("cannot set channel count (%s)\n",
                     snd_strerror (err));
            goto quick_out;
    }
    //将参数应用于硬件
    if ((err = snd_pcm_hw_params (*playback, hw_params)) < 0) {
            ERR ("cannot set parameters (%s)\n",
                     snd_strerror (err));
            goto quick_out;
    }
    //释放参数缓存
    snd_pcm_hw_params_free (hw_params);

    //获取设备权限
    if ((err = snd_pcm_prepare (*playback)) < 0) {
            ERR ("cannot prepare audio interface for use (%s)\n",
                     snd_strerror (err));
            goto quick_out;
    }

    snd_pcm_sw_params_t *sw_params;
    snd_pcm_uframes_t boundary;

    snd_pcm_sw_params_alloca(&sw_params);
    memset(sw_params, 0, snd_pcm_sw_params_sizeof());

    snd_pcm_sw_params_current(*playback, sw_params);

    if((err = snd_pcm_sw_params_set_start_threshold(*playback, sw_params, frames * 2)) < 0){
            ERR ("cannot set start threshold size (%s)\n",
                snd_strerror (err));
            goto quick_out;
    }

    if((err = snd_pcm_sw_params_get_boundary(sw_params, &boundary)) < 0){
            ERR ("cannot get boundary (%s)\n",
            snd_strerror (err));
            assert(0);
            goto quick_out;        
    }

    if((err = snd_pcm_sw_params_set_stop_threshold(*playback, sw_params, boundary)) < 0){
            ERR ("cannot set stop_threshold (%s)\n",
            snd_strerror (err));
            assert(0);
            goto quick_out;
    }    

    if((err = snd_pcm_sw_params_set_silence_threshold(*playback, sw_params, 0)) < 0){
            ERR ("cannot set silence_threshold (%s)\n",
            snd_strerror (err));
            assert(0);
            goto quick_out;
    }
    if((err = snd_pcm_sw_params_set_silence_size(*playback, sw_params, boundary)) < 0){
            ERR ("cannot set silence size (%s)\n",
            snd_strerror (err));
            assert(0);
            goto quick_out;        
    }
    if((err = snd_pcm_sw_params(*playback, sw_params)) < 0)
    {
            ERR ("cannot set sw params (%s)\n",
            snd_strerror (err));
            assert(0);
            goto quick_out;             
    }

quick_out:
    if(err != 0)
    {
        ret = false;
    }
    return ret;
}
static void audio_volume(struct card_ctl *ctl, uint8_t volume)
{
    if(volume > ctl->vol_maximum)
    {
        volume = ctl->vol_maximum; 
    }     
    snd_mixer_selem_set_playback_volume_all(ctl->elem, 
    volume);    
}
static void audio_speaker_volume(uint8_t volume)
{
    uint8_t speaker_vol = 1;
    uint8_t handle_vol = 1;

    if(volume > 10)
    {
        speaker_vol += ((volume - 10) >> 1);
        handle_vol += ((volume - 10) >> 1);
    }

    audio_volume(&audio_val.speaker, speaker_vol);
    audio_volume(&audio_val.hand, volume);  

    audio_val.current_vol = volume;

    // printf("request vol = %d, speaker vol = %d\n", 
    // volume, speaker_vol);

    if(volume)
    {
        pm.speaker_vol(true);
        pm.hp_vol(true);
    }
    else 
    {
        pm.speaker_vol(false);
        pm.hp_vol(false);
    }       
}
static void  audio_vol_control(int32_t *audio_buf)
{
    if(audio_val.current_vol <= 9)
    {
        for(int i = 0; i < ADUIO_SOURCE_LEN; i++)
        {
            audio_buf[i] >>= (9 - audio_val.current_vol);
        }
    }
}
static void audio_speaker_volume_open(struct card_ctl *ctl, const char *card, const char *selem_name)
{
    int index = 0;
    snd_mixer_open(&ctl->handle, 0);
    snd_mixer_attach(ctl->handle, card);
    snd_mixer_selem_register(ctl->handle, NULL, NULL);
    snd_mixer_load(ctl->handle);

    snd_mixer_selem_id_alloca(&ctl->sid);
    snd_mixer_selem_id_set_index(ctl->sid, index++);
    snd_mixer_selem_id_set_name(ctl->sid, selem_name);
    ctl->elem = snd_mixer_find_selem(ctl->handle, ctl->sid);

    snd_mixer_selem_get_playback_volume_range(ctl->elem, 
    &ctl->vol_minimum, 
    &ctl->vol_maximum);  

    // printf("vol_maximum is %d, minimum is %d\n", 
    // ctl->vol_maximum, ctl->vol_minimum); 
}
static int audio_cset(int argc, char *argv[], int roflag, int keep_handle)
{
	int err;
	static snd_ctl_t *handle = NULL;
	snd_ctl_elem_info_t *info;
	snd_ctl_elem_id_t *id;
	snd_ctl_elem_value_t *control;
	snd_ctl_elem_info_alloca(&info);
	snd_ctl_elem_id_alloca(&id);
	snd_ctl_elem_value_alloca(&control);

	if (argc < 1) {
		fprintf(stderr, "Specify a full control identifier: [[iface=<iface>,][name='name',][index=<index>,][device=<device>,][subdevice=<subdevice>]]|[numid=<numid>]\n");
		return -EINVAL;
	}
	if (snd_ctl_ascii_elem_id_parse(id, argv[0])) {
		fprintf(stderr, "Wrong control identifier: %s\n", argv[0]);
		return -EINVAL;
	}
	if (handle == NULL &&
	    (err = snd_ctl_open(&handle, "default", 0)) < 0) {
		printf("Control %s open error: %s\n", "default", snd_strerror(err));
		return err;
	}
	snd_ctl_elem_info_set_id(info, id);
	if ((err = snd_ctl_elem_info(handle, info)) < 0) {
		printf("Cannot find the given element from control %s\n", "default");
		if (! keep_handle) {
			snd_ctl_close(handle);
			handle = NULL;
		}
		return err;
	}
	snd_ctl_elem_info_get_id(info, id);     /* FIXME: Remove it when hctl find works ok !!! */
	if (!roflag) {
		snd_ctl_elem_value_set_id(control, id);
		if ((err = snd_ctl_elem_read(handle, control)) < 0) {
			printf("Cannot read the given element from control %s\n", "default");
			if (! keep_handle) {
				snd_ctl_close(handle);
				handle = NULL;
			}
			return err;
		}
		err = snd_ctl_ascii_value_parse(handle, control, info, argv[1]);
		if (err < 0) {
				printf("Control %s parse error: %s\n", "default", snd_strerror(err));
			if (!keep_handle) {
				snd_ctl_close(handle);
				handle = NULL;
			}
			return err;
		}
		if ((err = snd_ctl_elem_write(handle, control)) < 0) {
				printf("Control %s element write error: %s\n", "default", snd_strerror(err));
			if (!keep_handle) {
				snd_ctl_close(handle);
				handle = NULL;
			}
			return err;
		}
	}
	if (! keep_handle) {
		snd_ctl_close(handle);
		handle = NULL;
	}
	// if (true) {
	// 	snd_hctl_t *hctl;
	// 	snd_hctl_elem_t *elem;
	// 	if ((err = snd_hctl_open(&hctl, "default", 0)) < 0) {
	// 		printf("Control %s open error: %s\n", "default", snd_strerror(err));
	// 		return err;
	// 	}
	// 	if ((err = snd_hctl_load(hctl)) < 0) {
	// 		printf("Control %s load error: %s\n", "default", snd_strerror(err));
	// 		return err;
	// 	}
	// 	elem = snd_hctl_find_elem(hctl, id);
	// 	if (elem)
	// 		show_control("  ", elem, (1 << 0) | (1 << 2));
	// 	else
	// 		printf("Could not find the specified element\n");
	// 	snd_hctl_close(hctl);
	// }
	return 0;
}
static void audio_mic_ctl(bool is_on)
{
    char *cset_str[2];

    cset_str[0] = "numid=8";
    cset_str[1] = is_on ? "6" : "0";

    audio_cset(2, cset_str, 0, 0);
}
static void audio_hand_ctl(bool is_on)
{
    char *cset_str[2];

    cset_str[0] = "numid=10";
    cset_str[1] = is_on ? "6" : "0";

    audio_cset(2, cset_str, 0, 0);
}
static bool audio_data_init(void)
{
    bool ret = true;

    char *cset_str[2];

    cset_str[0] = "numid=38";
    cset_str[1] = "1";
    audio_cset(2, cset_str, 0, 0);

    cset_str[0] = "numid=29";
    cset_str[1] = "on";
    audio_cset(2, cset_str, 0, 0);

    cset_str[0] = "numid=28";
    cset_str[1] = "off";
    audio_cset(2, cset_str, 0, 0);

    cset_str[0] = "numid=24";
    cset_str[1] = "off";    
    audio_cset(2, cset_str, 0, 0);

    cset_str[0] = "numid=23";
    cset_str[1] = "on";    
    audio_cset(2, cset_str, 0, 0);

    cset_str[0] = "numid=17";
    cset_str[1] = "on,on";
    audio_cset(2, cset_str, 0, 0);

    cset_str[0] = "numid=16";
    cset_str[1] = "50,50";
    audio_cset(2, cset_str, 0, 0); 

    cset_str[0] = "numid=36";
    cset_str[1] = "1";    
    audio_cset(2, cset_str, 0, 0);

    cset_str[0] = "numid=35";
    cset_str[1] = "0";    
    audio_cset(2, cset_str, 0, 0);

    cset_str[0] = "numid=34";
    cset_str[1] = "0";    
    audio_cset(2, cset_str, 0, 0);

    cset_str[0] = "numid=33";
    cset_str[1] = "1";    
    audio_cset(2, cset_str, 0, 0);

    cset_str[0] = "numid=15";
    cset_str[1] = "on,on";
    audio_cset(2, cset_str, 0, 0);

    cset_str[0] = "numid=14";
    cset_str[1] = "50,50";    
    audio_cset(2, cset_str, 0, 0);

    cset_str[0] = "numid=39";
    cset_str[1] = "1";    
    audio_cset(2, cset_str, 0, 0);

    audio_mic_ctl(true);

    audio_hand_ctl(true);

    audio_speaker_volume_open(&audio_val.speaker, "default", "Lineout");
    audio_speaker_volume_open(&audio_val.hand, "default", "Headphone");

    pthread_mutexattr_t attr = mutex_robust();
    if(pthread_mutex_init(&audio_val.wave_file.mtx, &attr) != 0) {
        log_error("mutex init error!\n");
    }

    return ret;
}
static bool audio_play(uint8_t *buf, int size)
{
    bool ret = true;
    int err = 0;

    if ((err = snd_pcm_writei (audio_val.playback_speaker, buf, size )) != size ) {
            ERR ("write to audio interface failed (%s)\n",
                     snd_strerror (err));
            audio.waiting_complete();
            audio.playback_open();  
            audio.play_fill();
            ret = false;                   
    }    
    if(ret == false)
    {
        ERR("ALSA crash!\n");
    }

    return ret;
}
static bool audio_playback_open(void)
{
    bool ret = true;

    ret = audio_playback_init(&audio_val.playback_speaker, "default");  

    return ret;
}

#define RECORD_BUF_SIZE (2000)
static bool audio_record_open(void)
{
    int err;
    bool ret = true;

    snd_pcm_hw_params_t *hw_params;

    if((err = snd_pcm_open(&audio_val.record, "default", SND_PCM_STREAM_CAPTURE, 0)) < 0)
    {
        ERR("cannot open record device: %s\n", snd_strerror(err));

        ret = false;
        goto quick_exit;
    }

    if((err = snd_pcm_hw_params_malloc(&hw_params)) < 0)
    {
        ERR("cannot allocate hardware parameter structure : %s\n", snd_strerror(err));

        ret = false;
        goto quick_exit;        
    }

    if((err = snd_pcm_hw_params_any(audio_val.record, hw_params)) < 0)
    {
        ERR("cannot initialize hardware parameter structure : %s\n", snd_strerror(err));

        ret = false;
        goto quick_exit; 
    }

    if((err = snd_pcm_hw_params_set_access(audio_val.record, hw_params, SND_PCM_ACCESS_RW_INTERLEAVED)) < 0)
    {
        ERR("cannot set access type : %s\n", snd_strerror(err));

        ret = false;
        goto quick_exit;        
    }

    if((err = snd_pcm_hw_params_set_format(audio_val.record, hw_params, SND_PCM_FORMAT_S32_LE)) < 0)
    {
        ERR("cannot set sample format : %s\n", snd_strerror(err));

        ret = false;
        goto quick_exit;
    }

    unsigned int rate = AUDIO_RATE;
    if((err = snd_pcm_hw_params_set_rate_near(audio_val.record, hw_params, &rate, 0)) < 0)
    {
        ERR("cannot set sample rate : %s\n", snd_strerror(err));

        ret = false;
        goto quick_exit;       
    }
    unsigned long frames = RECORD_BUF_SIZE;
    int dir = 0;
    if ((err = snd_pcm_hw_params_set_period_size_near (audio_val.record, hw_params, &frames, &dir)) < 0) {
            ERR ("cannot set period size (%s)\n",
                     snd_strerror (err));
            goto quick_exit;
    }
    unsigned long buffer_size = RECORD_BUF_SIZE * 10;
    if ((err = snd_pcm_hw_params_set_buffer_size_near (audio_val.record, hw_params, &buffer_size)) < 0) {
            ERR ("cannot set buffer size (%s)\n",
                     snd_strerror (err));
            goto quick_exit;
    }    

    if((err = snd_pcm_hw_params_set_channels(audio_val.record, hw_params, 2)) < 0)
    {
        ERR("cannot set channel : %s\n", snd_strerror(err));

        ret = false;
        goto quick_exit;        
    }

    if((err = snd_pcm_hw_params(audio_val.record, hw_params)) < 0)
    {
        ERR("cannot set parameter : %s\n", snd_strerror(err));

        ret = false;
        goto quick_exit; 
    }

    snd_pcm_uframes_t chunk_size = 0;

    snd_pcm_hw_params_get_period_size(hw_params, &chunk_size, 0);
	snd_pcm_hw_params_get_buffer_size(hw_params, &buffer_size);   

    // printf("get record device period size = %lu, buffer size = %lu\n",
    // chunk_size, buffer_size); 

    snd_pcm_hw_params_free(hw_params);

    if((err = snd_pcm_prepare(audio_val.record)) < 0)
    {
        ERR("cannot set parameter : %s\n", snd_strerror(err));

        ret = false;
        goto quick_exit;         
    }
quick_exit:
    return ret;
}
static bool audio_playback_stop(snd_pcm_t **playback)
{
    bool ret = true;

    int err = 0;
    if(( err = snd_pcm_drain(*playback)) != 0)
    {
        ERR("drain pcm failed: (%s)\n", snd_strerror(err));

        goto quick_exit;
        ret = false;
    }
    if(( err = snd_pcm_hw_free(*playback) < 0))
    {
        ERR("can not free pcm:(%s)\n", snd_strerror(err));
        goto quick_exit;
        ret = false;
    }    
    if(( err = snd_pcm_close(*playback) < 0))
    {
        ERR("can not close pcm:(%s)\n", snd_strerror(err));
        goto quick_exit;
        ret = false;
    }

quick_exit:
    return ret;
}
static bool audio_waiting_complete(void)
{
    bool ret = true;

    audio_playback_stop(&audio_val.playback_speaker);

    return ret;
}
static void  audio_out_device(audio_device device)
{
    audio_val.out_dev = device;
}
static void  audio_hand_pw(bool is_on)
{
    // if(is_on == true)
    // {
    //     if(audio_val.is_hand == true)
    //     {
    //         pm.hand_speaker(true);
    //         // pm.audio_codec(true);
    //     }
    // }
    // else 
    // {
    //     pm.hand_speaker(false);
    //     // pm.audio_codec(false);
    // }
}
static void audio_separate_channel(char *name)
{
    struct stat status;;
    if(stat(name, &status))
    {
        perror("can't stat file:");
        return;
    }    
    uint32_t file_size = status.st_size;
    uint32_t audio_frame = file_size / 8;
    int32_t *audio_buf = (int32_t *)malloc(file_size * 2);
    FILE *fp = fopen((const char *)name, "r");
    if(!fp)
    {
        perror("can't open file:");
        return;
    }

    if(fread(audio_buf, 1, file_size, fp) != file_size)
    {
        perror("read file failed:");
        return;
    }
    fclose(fp);
    fp = fopen((const char *)name, "w");
    if(!fp)
    {
        perror("can't open file:");
        return;
    }    
    memcpy(audio_buf + audio_frame * 2, audio_buf, file_size);
    for(int i = 0; i < audio_frame; i++)
    {
        audio_buf[2 * i + 1] = 0;
        audio_buf[audio_frame * 2 + 2 * i] = 0;
    }
    if(fwrite(audio_buf, 1, file_size * 2, fp) != (file_size * 2))
    {
        perror("can't write file:");
        return;
    }
    fclose(fp);

    free(audio_buf);
}
#define BOARD_RECORD_F  "/run/board_record"
#define HAND_RECORD_F   "/run/hand_record"
static void * thread_record(void *parameter)
{
    FILE *fp_record = fopen((const char *)parameter, "w");
    ASSERT(fp_record);
    bool is_b_mic = false;

    if(!strcmp(parameter, BOARD_RECORD_F))
    {
        is_b_mic = true;
    }

    if(audio.record_open() == false)
    {
        ERR("can not open record device!\n");
        
        return (void *)0;
    }
    int32_t *record_buf = (int32_t *)malloc(RECORD_BUF_SIZE * 2 * sizeof(int32_t));
    ASSERT(record_buf);
    audio_val.record_running = true;
    int err;
    while(1)
    {
        if(audio_val.record_status == false)
        {
            break;
        }
        if((err = snd_pcm_readi(audio_val.record, record_buf, RECORD_BUF_SIZE)) < 0)
        {
            ERR("read from audio interface failed: %s\n", snd_strerror(err));
            // audio_val.audio_rst = false;
            // fpga.audio_rx_reset(false);
            break;
        }
        if(is_b_mic)
        {
            for(int i = 0; i < RECORD_BUF_SIZE; i++)
            {
                record_buf[2 * i] <<= 4;
                record_buf[2 * i + 1] = record_buf[2 * i];
            }
        }
        else
        {
            for(int i = 0; i < RECORD_BUF_SIZE; i++)
            {
                record_buf[2 * i + 1] <<= 4;
                record_buf[2 * i] = record_buf[2 * i + 1];
            }
        }
        

        fwrite(record_buf, sizeof(int32_t), RECORD_BUF_SIZE * 2, fp_record);
    }
    INFO("record thread stopped!\n");
    audio_val.record_status = false;
    snd_pcm_close(audio_val.record);
    free(record_buf);
    fclose(fp_record);
    //we should play 2 channels respectively    
    audio_separate_channel(parameter);
    audio_val.record_running = false;
    return (void *)0;
}
static int32_t play_fill_buf[PLAYBACK_BUF_FRAME_CNT];
static void audio_play_fill(void)
{
    int err = 0;

    if ((err = snd_pcm_writei (audio_val.playback_speaker, play_fill_buf, PLAYBACK_BUF_FRAME_CNT )) != PLAYBACK_BUF_FRAME_CNT ) {
        ERR ("audio_play_fill failed (%s)\n",
                    snd_strerror (err));                
    } 
}
static void * thread_play(void *parameter)
{
    FILE *fp_play = fopen((const char *)parameter, "r");
    if(fp_play == NULL)
    {
        ERR("can not open file: %s\n", (const char *)parameter);
        return (void *)0;
    }

    if(audio.playback_open() == false)
    {
        ERR("can not open play device!\n");
        return (void *)0;
    }
    int32_t *play_buf = (int32_t *)malloc(ADUIO_SOURCE_LEN * sizeof(int32_t));
    ASSERT(play_buf);

    audio_val.play_status = true;

    int err;
    int read_bytes;
    while(1)
    {
        if(audio_val.play_status == false)
        {
            break;
        }
        if(( read_bytes = fread(play_buf, sizeof(int32_t), ADUIO_SOURCE_LEN, fp_play)))
        {
            // printf("read bytes: %d\n", read_bytes);
            audio.play(play_buf, ADUIO_SOURCE_LEN / 2);  
        }
        else 
        {
            perror("read file failed:");
            break;
        }
    }
    audio_val.play_status = false;
    audio.waiting_complete();
    free(play_buf);
    fclose(fp_play);

    return (void *)0;
}
static void audio_record_stop(void)
{
    audio_val.record_status = false;
    while(audio_val.record_running)
    {
        usleep(10000);
    }
    log_debug("record has been stopped!\n");
}
static void audio_play_stop(void)
{
    audio_val.play_status = false;
    while(audio_val.play_running)
    {
        usleep(10000);
    }
    log_debug("play has been stopped!\n");
}
static void audio_record_op(bool is_board_mic, record_op op)
{
    char *file_name = BOARD_RECORD_F;

    bool is_board_mic_on = true;
    if(is_board_mic == false)
    {
        file_name = HAND_RECORD_F;

        is_board_mic_on = false;
    }
    audio_mic_ctl(is_board_mic_on);

    audio_hand_ctl(!is_board_mic_on);    

    fpga.audio_record_chan(!is_board_mic);
    if(audio_val.audio_rst == false)
    {
        log_debug("reset\n");
        audio_val.audio_rst = true;

        // fpga.audio_rx_reset(true);
        // usleep(1000);
        fpga.dma_rst(false, false);
        fpga.audio_rx_reset(false);
        usleep(1000);
    }

    switch(op)
    {
        case START:
        {
            log_debug("start recording audio to file : %s\n", file_name);
            if(audio_val.record_status == false)
            {
                audio_play_stop();
                audio_val.record_status = true;

                audio.speaker_vol(80);

                if(pthread_create(&audio_val.t_record, NULL, thread_record, file_name) != 0)
                {
                    ERR("can not create record thread: %s\n", errorGet(errno));
                }
                pthread_detach(audio_val.t_record);
            }

        }break;
        case PLAY:
        {
            log_debug("start playing audio from file : %s\n", file_name);
            if(audio_val.play_status == false)
            {
                audio_record_stop();
                if(pthread_create(&audio_val.t_play, NULL, thread_play, file_name) != 0)
                {
                    ERR("can not create play thread: %s\n", errorGet(errno));
                }
                pthread_detach(audio_val.t_play);
            }
        }break;
        case STOP:
        {
            log_debug("stop record!\n");
            audio_record_stop();
            audio_play_stop();
        }break;
        case CLEAR:
        {
            log_debug("clear file!\n");
            char cmd_buf[30];
            snprintf(cmd_buf, 30, "rm -f %s", file_name);
            system(cmd_buf);

            audio_val.audio_rst = false;
            audio_record_stop();
            audio_play_stop();
        }break;
        default:break;
    }
}

static void audio_wave_file_run_flag_ctl(bool run) {
    mutex_get(&audio_val.wave_file.mtx);
    audio_val.wave_file.run = run;
    if(pthread_mutex_unlock(&audio_val.wave_file.mtx) != 0) {
        perror("unlock mutex failed!");
    } 
}

static bool audio_wave_file_run_flag(void) {
    bool ret;

    mutex_get(&audio_val.wave_file.mtx);
    ret = audio_val.wave_file.run;
    if(pthread_mutex_unlock(&audio_val.wave_file.mtx) != 0) {
        perror("unlock mutex failed!");
    }

    return ret;     
}

static void audio_wave_file_ck_offset(void) {
    mutex_get(&audio_val.wave_file.mtx);
    
    if (audio_val.wave_file.offset > audio_val.wave_file.info.frames) {
        log_warn("offset is out of range: %d\n", audio_val.wave_file.offset);
        audio_val.wave_file.offset = 0;
    }

    if(pthread_mutex_unlock(&audio_val.wave_file.mtx) != 0) {
        perror("unlock mutex failed!");
    }    
}

static void audio_wave_file_set_offset(float offset) {
    mutex_get(&audio_val.wave_file.mtx);
    audio_val.wave_file.offset_time = offset;
    audio_val.wave_file.offset = audio_val.wave_file.info.samplerate
                                * offset;
    audio_val.wave_file.current = 0;

    log_debug("set offset = %f, index = %d\n", offset, audio_val.wave_file.offset);                                
    if(pthread_mutex_unlock(&audio_val.wave_file.mtx) != 0) {
            perror("unlock mutex failed!");
    }
    audio_wave_file_ck_offset();     
}

static void audio_wave_file_close(void) {
    mutex_get(&audio_val.wave_file.mtx);
    if (audio_val.wave_file.fp) {
        sf_close(audio_val.wave_file.fp);
        audio_val.wave_file.fp = NULL;
    }
    if(pthread_mutex_unlock(&audio_val.wave_file.mtx) != 0) {
        perror("unlock mutex failed!");
    }    
}

static void* thread_wave_file_play(void* parameter) {
    const int frame_cnt = ADUIO_SOURCE_LEN / 2;
    int16_t read_buf[frame_cnt];
    int32_t play_buf[ADUIO_SOURCE_LEN];

    fpga.dma_rst(false, false);
    fpga.audio_rx_reset(false);
    usleep(1000);    
    // initialize
    if (!audio.playback_open()) {
        log_error("Can't open audio device!\n");

        return NULL;
    }

    log_debug("start audio play!\n");
    audio_wave_file_run_flag_ctl(true);

    while(audio_wave_file_run_flag()) {
        // read buffer
        mutex_get(&audio_val.wave_file.mtx);
        sf_seek(audio_val.wave_file.fp,
        audio_val.wave_file.offset + audio_val.wave_file.current, 
        SEEK_SET);
        int ret = sf_readf_short(audio_val.wave_file.fp, 
        read_buf, frame_cnt);
        if(pthread_mutex_unlock(&audio_val.wave_file.mtx) != 0) {
            perror("unlock mutex failed!");
        }        
        // conver buffer to 32bit play buffer
        for (int i = 0; i < frame_cnt; ++i) {
            play_buf[2*i] = read_buf[i] << 16;
            play_buf[2*i + 1] = play_buf[2*i];
        }
        // play
        // log_debug("play: %d\n", ret);
        audio.play(play_buf, ret);
        // usleep(10000);
        // read end of file,go back to the begin
        mutex_get(&audio_val.wave_file.mtx);
        audio_val.wave_file.current += ret;
        if (ret < frame_cnt) {
            audio_val.wave_file.current = 0;
            audio_val.wave_file.offset = 0;
        }
        if(pthread_mutex_unlock(&audio_val.wave_file.mtx) != 0) {
            perror("unlock mutex failed!");
        }
    }

    log_debug("stop audio play!\n");

    // close
    audio.waiting_complete();
    audio_wave_file_close();

    return NULL;
}

static void audio_wave_file_play(const audio_file_info* info) {
    if (!info->run) {
        audio_wave_file_run_flag_ctl(false);

        return;
    }

    audio_wave_file_close();

    log_debug("open file: %s\n", info->path);
    mutex_get(&audio_val.wave_file.mtx);
    audio_val.wave_file.fp = sf_open(info->path, SFM_READ, &audio_val.wave_file.info);
    if(pthread_mutex_unlock(&audio_val.wave_file.mtx) != 0) {
        perror("unlock mutex failed!");
    }    

    if ((audio_val.wave_file.fp == NULL) ||
     !(audio_val.wave_file.info.format & SF_FORMAT_WAV)) {
        log_warn("This isn't wav file!\n");

        return;
    }

    audio_val.wave_file.info.format &= 0xff;

    if ((audio_val.wave_file.info.channels != 1) 
    || !(audio_val.wave_file.info.format == SF_FORMAT_PCM_16)
    || (audio_val.wave_file.info.samplerate != AUDIO_RATE)) {
        log_warn("File format isn't supported!\n");

        sf_close(audio_val.wave_file.fp);
        audio_val.wave_file.fp = NULL;

        return;
    }

    log_debug("frame: %d\n", audio_val.wave_file.info.frames);
    audio_wave_file_set_offset(audio_val.wave_file.offset_time);

    if (!audio_wave_file_run_flag()) {
        if(pthread_create(&audio_val.wave_file.t_play, 
        NULL, 
        thread_wave_file_play, 
        NULL) != 0) {
            ERR("can not create play thread: %s\n", errorGet(errno));
        }
        pthread_detach(audio_val.wave_file.t_play);
    }
}

static float audio_wave_file_process(void) {
    mutex_get(&audio_val.wave_file.mtx);
    float current_idx = audio_val.wave_file.offset + 
    audio_val.wave_file.current;
    float current_time = current_idx / audio_val.wave_file.info.samplerate;

    if(pthread_mutex_unlock(&audio_val.wave_file.mtx) != 0) {
        perror("unlock mutex failed!");
    }

    return current_time;
}

static void audio_wave_file_stop(void) {
    if (audio_wave_file_run_flag()) {
        audio_wave_file_run_flag_ctl(false);
        usleep(200000);
    }
}

void audio_str_init(void)
{
    audio.dataInit = audio_data_init;
    audio.play = audio_play;
    audio.waiting_complete = audio_waiting_complete;
    audio.playback_open = audio_playback_open;
    audio.speaker_vol = audio_speaker_volume;
    audio.out_device = audio_out_device;
    audio.hand_pw = audio_hand_pw;
    audio.vol_control = audio_vol_control;
    audio.record_open = audio_record_open;
    audio.record_op = audio_record_op;
    audio.play_fill = audio_play_fill;
    audio.wave_file_play = audio_wave_file_play;
    audio.wave_file_offset = audio_wave_file_set_offset;
    audio.wave_file_process = audio_wave_file_process;
    audio.wave_file_stop = audio_wave_file_stop;
}
