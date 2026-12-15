#ifndef __PM_H__
#define __PM_H__

#include <stdint.h>
#include <stdbool.h>
#include <sys/ioctl.h>

#define PM_CMD_MAGIC            'p'

#define PM_SHUTDOWN_SER         0x00
#define PM_CMD_SHUTDOWN         _IOWR(PM_CMD_MAGIC, PM_SHUTDOWN_SER, unsigned long)

#define PM_GET_ACK_SER         0x01
#define PM_CMD_GET_ACK         _IOWR(PM_CMD_MAGIC, PM_GET_ACK_SER, unsigned long)

#define PM_AUDIO_SPEAK_SER     0x02
#define PM_CMD_AUDIO_SPEAK     _IOWR(PM_CMD_MAGIC, PM_AUDIO_SPEAK_SER, unsigned long)

#define PM_AUDIO_CODEC_SER     0x03
#define PM_CMD_AUDIO_CODEC     _IOWR(PM_CMD_MAGIC, PM_AUDIO_CODEC_SER, unsigned long)

#define PM_HAND_SPEAK_SER      0x04
#define PM_CMD_HAND_SPEAK      _IOWR(PM_CMD_MAGIC, PM_HAND_SPEAK_SER, unsigned long)

typedef struct 
{
    unsigned char key[32];
    unsigned char encode[16];
    int           dna[4];
}aes_code_t;

typedef enum
{
    CMD_CLASS_SHUTDOWN = PM_CMD_SHUTDOWN,
    CMD_CLASS_GET_ACK = PM_CMD_GET_ACK,
    CMD_CLASS_AUDIO_SPEAK = PM_CMD_AUDIO_SPEAK,
    CMD_CLASS_AUDIO_CODEC = PM_CMD_AUDIO_CODEC,
    CMD_CLASS_HAND_SPEAK = PM_CMD_HAND_SPEAK,
}cmd_class;
typedef enum
{
    PM_CMD_DIR_GET,
    PM_CMD_DIR_SET,
}cmd_dir;
struct pm_cmd
{
    cmd_class   class;
    cmd_dir     dir;
    uint8_t     data;
};
struct voltage
{
    uint16_t    usb;
    uint16_t    pin;
    uint16_t    vbta;
    uint8_t     capacity;
};
typedef enum
{
    BUZZ_RESERVE,
    BUZZ_POWER_ON,
    BUZZ_KEY_PRESS,
    BUZZ_NOTICE,
    BUZZ_WARNING,
    BUZZ_ERROR,
}buzzer_sty;
struct pm_func
{
    bool (*dataInit)(void);
    bool (*is_poweroff)(void);
    void (*send_poweroff)(void);
    void (*chip_write)(uint8_t *buf, uint32_t number);
    uint8_t (*chip_read)(void);
    bool (*voltage_get)(struct voltage *vol);
    void (*pw_dect)(bool is_on);
    void (*audio_speaker)(bool is_on);
    void (*audio_codec)(bool is_on);
    void (*hand_speaker)(bool is_on);
    void (*voltage_monitor)(void);
    void (*poweroff_monitor)(void);
    void (*iic_lock)(bool is_on);
    void (*speaker_pw)(bool is_on);
    void (*speaker_vol)(bool is_on);
    void (*hp_pw)(bool is_on);
    void (*hp_vol)(bool is_on);    
    bool (*is_charging)(void);
    void (*aes_code_read)(aes_code_t *aes);
    void (*id_get)(uint8_t *id);
    void (*reset)(void);
    void (*ver_get)(uint8_t *ver);
    void (*poweroff)(void);
    void (*encoder_get)(uint8_t *val);
    void (*buzz)(buzzer_sty sty);
    void (*lcd_light)(uint8_t light);
    void (*hit_run)(bool is_run);
    void (*hit_custom_up)(bool is_on);
    void (*hit_custom_down)(bool is_on);
    bool (*is_new_lcd)(void);
    bool (*is_new_board)(void);
    void (*key_light_bind)(bool is_on);
    void (*custom_light_refresh)(void);
};

extern struct pm_func pm;
extern void pm_strInit(void);
#endif

