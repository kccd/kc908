#ifndef __AUDIO_H__
#define __AUDIO_H__
#include <stdint.h>
#include <stdbool.h>

#define AUDIO_RATE          (32000)
#define AUDIO_OFFSET        (552)//553
#define ADUIO_SOURCE_LEN    (640)

#define ONCE_POINT          (10 * (AUDIO_RATE / 1000))
#define ONCE_TIME           (1000.0 * ADUIO_SOURCE_LEN / 2 / (AUDIO_RATE + AUDIO_OFFSET))

typedef enum 
{
    CH_SPEAKER,
    CH_HANDLE,
    CH_ALL,
}audio_device;

typedef enum 
{
    START,
    PLAY,
    STOP,
    CLEAR,
}record_op;

typedef struct {
    bool run;
    char path[255];
}audio_file_info;

struct audio_func_str
{
    bool    (*dataInit)(void);
    bool    (*play)(uint8_t *buf, int size);
    bool    (*waiting_complete)(void);
    bool    (*playback_open)(void);
    bool    (*record_open)(void);
    void    (*speaker_vol)(uint8_t vol);
    void    (*out_device)(audio_device device);
    void    (*hand_pw)(bool is_on);
    void    (*vol_control)(int32_t *audio_buf);
    void    (*record_op)(bool is_board_mic, record_op op);
    void    (*play_fill)(void);
    void    (*wave_file_play)(const audio_file_info* info);
    void    (*wave_file_offset)(float offset);
    float    (*wave_file_process)(void);
    void    (*wave_file_stop)(void);
};
extern struct audio_func_str   audio;
extern void audio_str_init(void);
#endif

