#include "../debug.h"
#include "../sysCfg.h"
#include "pm.h"
#include "../update/tea.h"
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>
#include <math.h>
#include <stdlib.h>

DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);

#define POWER_OFF_MASK      (1 << 0)
#define POWER_CHARGE_MASK   (1 << 1)

#define CMD_VOLTAGE_GET     (0x17)
#define CMD_WR_TEA          (0x71)
#define CMD_ID_GET          (0x04)
#define CMD_RESET           (0x23)
#define CMD_VERSION         (0x24)
#define CMD_LOCK            (0x25)
#define CMD_POWEROFF        (0x22)
#define CMD_ENCODER         (0x26)
struct audio_sw
{
    bool is_pw_on;
    bool is_vol_on;
};
struct power_manage
{
    int     fd;
    struct  pm_cmd cmd;
    bool    is_pw_dect;
    struct voltage vol_val;
    int8_t  temp;
    bool    power_off;
    bool    power_charge;
    struct audio_sw speaker;
    struct audio_sw headphone;
    pthread_mutex_t     mutex_iic;
    pthread_mutex_t     mutex_val;
    uint8_t       ver;
    uint8_t hit_val;
    bool    is_newlcd;
    bool    is_newboard;
    bool    key_light_bind;
    bool    is_run;
};

static struct power_manage pm_val;

static void pm_val_lock(bool is_on)
{
    if(is_on == true)
    {
        mutex_get(&pm_val.mutex_val);        
    }
    else 
    {
        pthread_mutex_unlock(&pm_val.mutex_val);       
    }
}
static bool cmd(void)
{
    bool status = true;
    switch(pm_val.cmd.class)
    {
        case CMD_CLASS_SHUTDOWN:
            {

            }break;
        case CMD_CLASS_GET_ACK:
            {

            }break;
        case CMD_CLASS_AUDIO_SPEAK:
        case CMD_CLASS_AUDIO_CODEC:
        case CMD_CLASS_HAND_SPEAK:
            {

            }
    }
    pm.iic_lock(true);
    if(ioctl(pm_val.fd , pm_val.cmd.class, &pm_val.cmd) != 0)
    {
        ERR(" control error!\n");
        status = false;
    }
    pm.iic_lock(false);

    return status;
}

static void pm_pw_dect(bool is_on)
{
    pm_val.is_pw_dect = is_on;
}
static void pm_poweroff_monitor(void)
{
    if(pm_val.is_pw_dect == true)
    {
        pm_val.cmd.dir = PM_CMD_DIR_GET;
        pm_val.cmd.class = CMD_CLASS_SHUTDOWN;
        cmd();
        pm_val.power_off = pm_val.cmd.data & POWER_OFF_MASK;
        pm_val.power_charge = pm_val.cmd.data & POWER_CHARGE_MASK;
    }
}
static bool pm_is_charging(void)
{
    return pm_val.power_charge;
}
static bool pm_is_poweroff(void)
{
    return pm_val.power_off;
}
static void pm_send_poweroff(void)
{
    pm_val.cmd.dir = PM_CMD_DIR_SET;
    pm_val.cmd.class = CMD_CLASS_SHUTDOWN;
    cmd();
}
static void pm_tea_code_get(aes_code_t *aes)
{
    struct __attribute__((__packed__))
    {
        uint8_t cmd;
        aes_code_t wr_aes;
    }aes_code;

    aes_code.cmd = CMD_WR_TEA;

    pm.iic_lock(true);
    read(pm_val.fd, &aes_code, sizeof(aes_code));
    pm.iic_lock(false);     

    *aes =  aes_code.wr_aes;    
}
static void pm_encoder_get(uint8_t *val)
{
    uint8_t cmd[2] = {CMD_ENCODER};

    pm.iic_lock(true);
    read(pm_val.fd, cmd, sizeof(cmd));
    pm.iic_lock(false);

    *val = cmd[1];
}
static void pm_ver_get(uint8_t *ver)
{
    *ver = pm_val.ver;
}
static void pm_id_get(uint8_t *id)
{
    struct __attribute__((__packed__))
    {
        uint8_t cmd;
        uint8_t buf[12];
    }id_cmd;

    id_cmd.cmd = CMD_ID_GET;

    pm.iic_lock(true);
    read(pm_val.fd, &id_cmd, sizeof(id_cmd));
    pm.iic_lock(false); 

    for(uint8_t i = 0; i < sizeof(id_cmd.buf) / 2; i++)
    {
        id_cmd.buf[i] = id_cmd.buf[i] ^ id_cmd.buf[i + sizeof(id_cmd.buf) / 2];
    }

    memcpy(id, id_cmd.buf, 6);   
}
static void pm_write(uint8_t *buf, uint32_t number);
static void pm_protect(void)
{
    uint8_t cmd[2] = {CMD_LOCK, 1};

    pm_write(cmd, sizeof(cmd));
}
static void pm_buzz(buzzer_sty sty)
{
    if(pm_val.ver >= 1)
    {
        uint8_t cmd[2] = {0x28, sty};

        pm_write(cmd, sizeof(cmd));
    }
}
static void pm_poweroff(void)
{
    uint8_t cmd[2] = {CMD_POWEROFF, 1};

    pm_write(cmd, sizeof(cmd));    
}
static void pm_current_ver(void)
{
    struct __attribute__((__packed__))
    {
        uint8_t cmd;
        uint8_t val;
    }version;

    version.cmd = CMD_VERSION;
    pm.iic_lock(true);
    read(pm_val.fd, &version, sizeof(version));
    pm.iic_lock(false);    

    // printf("get version of mb:%d\n", version.val);

    pm_val.ver = (~version.val) & 0xf;

    pm_val.is_newlcd = pm_val.ver & 0x08;
    pm_val.ver &= 0x07;
}
static bool pm_is_new_lcd(void)
{
    return pm_val.is_newlcd;
}
static bool pm_data_init(void)
{
    bool status = true;

    pm_val.is_pw_dect = true;
    pthread_mutexattr_t attr = mutex_robust();
    if(pthread_mutex_init(&pm_val.mutex_iic, &attr) != 0)
    {
        ERR("mutex init error!\n");
    }
    if(pthread_mutex_init(&pm_val.mutex_val, &attr) != 0)
    {
        ERR("mutex init error!\n");
    }      

    pm_val.speaker.is_pw_on = true;
    pm_val.speaker.is_vol_on = true;
    pm_val.headphone.is_pw_on = true;
    pm_val.headphone.is_vol_on = true;
    pm_val.key_light_bind = true;

    pm_val.fd = open("/dev/pm",O_RDWR);
    if(pm_val.fd < 1)
    {
        ERR("Unable to open pm  device  file!\n");
        status= false;
    }    
    pm_current_ver();
    pm_protect();

    return status;
}
static void pm_write(uint8_t *buf, uint32_t number)
{
    pm.iic_lock(true);
    if(write(pm_val.fd, buf, number) <= 0)
    {
        perror("can not write data to pm!");
    }
    pm.iic_lock(false);
}
static void pm_reset(void)
{
    uint8_t cmd[2] = {CMD_RESET, 1};

    pm_write(cmd, sizeof(cmd));
}
static void pm_lcd_light(uint8_t light)
{
    uint8_t cmd[2] = {0x27, light};

    pm_write(cmd, sizeof(cmd));
}
static void pm_key_hit(uint8_t light)
{
    uint8_t cmd[2] = {0x29, light};

    pm_write(cmd, sizeof(cmd));
}
static void pm_hit_run(bool is_run)
{
    pm_val.hit_val &= ~0x03;
    if(pm_val.key_light_bind)
    {
        pm_val.hit_val |= 1 << (is_run ? 0 : 1);
    }
    pm_val.is_run = is_run;
    
    pm_key_hit(pm_val.hit_val); 
}
static void pm_hit_run_off(void)
{
    pm_val.hit_val &= ~0x03;
    pm_key_hit(pm_val.hit_val); 
}
static void pm_hit_custom_key_up(bool is_on)
{
    static bool tmp = false;
    if(tmp == is_on)
    {
        return;
    }
    tmp = is_on;

    pm_val_lock(true);
    pm_val.hit_val &= ~(1 << 2);
    if(is_on && pm_val.key_light_bind)
    {
        pm_val.hit_val |= (1 << 2);
    }
    pm_val_lock(false);
    // pm_key_hit(pm_val.hit_val);
}
static void pm_hit_custom_key_down(bool is_on)
{
    static bool tmp = false;
    if(tmp == is_on)
    {
        return;
    }
    tmp = is_on;

    pm_val_lock(true);        
    pm_val.hit_val &= ~(1 << 3);
    if(is_on && pm_val.key_light_bind)
    {
        pm_val.hit_val |= (1 << 3);
    }
    pm_val_lock(false);
    // pm_key_hit(pm_val.hit_val);
}
static uint8_t pm_read(void)
{
    uint8_t read_data = 0;
    pm_val.cmd.dir = PM_CMD_DIR_GET;
    pm_val.cmd.class = CMD_CLASS_SHUTDOWN;
    cmd();
    read_data = pm_val.cmd.data;

    return read_data;
}
static void pm_key_light_bind(bool is_on)
{
    pm_val.key_light_bind = is_on;
    if(pm_val.key_light_bind)
    {
        pm_hit_run(pm_val.is_run);
    }
    else
    {
        pm_hit_run_off();
    }
}
static void pm_audio_speaker(bool is_on)
{
    static int his_set = -1;

    if(his_set != is_on)
    {
        his_set = is_on;

        pm_val.cmd.dir = PM_CMD_DIR_SET;
        pm_val.cmd.class = CMD_CLASS_AUDIO_SPEAK;
        pm_val.cmd.data = is_on;
        cmd();
    }
}
static void pm_audio_codec(bool is_on)
{
    pm_val.cmd.dir = PM_CMD_DIR_SET;
    pm_val.cmd.class = CMD_CLASS_AUDIO_CODEC;
    pm_val.cmd.data = is_on;
    cmd();
}
static void pm_hand_speaker(uint8_t is_on)
{
    static int his_set = -1;

    if(his_set != is_on)
    {
        his_set = is_on;

        pm_val.cmd.dir = PM_CMD_DIR_SET;
        pm_val.cmd.class = CMD_CLASS_HAND_SPEAK;
        pm_val.cmd.data = is_on;
        cmd();
    }
}
#define CAPACITY_SIZE 13
static uint16_t vol_capacity[][CAPACITY_SIZE] =
{
    {6400, 6500, 6650, 6800, 6900, 7000, 
     7200, 7500, 7600, 8000, 8100, 8200, 
     8300},
    {5,    10,   20,   30,   35,   40,   
     45,   50,   60,   70,   80,   90,   
     100}
};
static void pm_voltage_monitor(void)
{
    if(pm_val.is_pw_dect == true)
    {
    #if __SIZEOF_POINTER__ == 4
    #define VOLTAGE_SIZE 7
        uint8_t buf[VOLTAGE_SIZE + 1];
        pm.iic_lock(true);
        buf[0] = CMD_VOLTAGE_GET;
        if(read(pm_val.fd, buf, VOLTAGE_SIZE + 1) != VOLTAGE_SIZE + 1)
        {
            // ERR("can not read voltage!\n");
            // return;
        }
        pm.iic_lock(false);
        pm_val.vol_val.usb = (uint16_t)buf[1] << 8 | buf[2];
        pm_val.vol_val.pin = (uint16_t)buf[3] << 8 | buf[4];
        pm_val.vol_val.vbta = (uint16_t)buf[5] << 8 | buf[6];
        pm_val.vol_val.capacity = 100;
        pm_val.temp = (int8_t)buf[7];
    #endif
        pm_val.vol_val.capacity = 0;
        for(uint8_t i = 0; i < CAPACITY_SIZE; i++)
        {
            if(pm_val.vol_val.vbta >= vol_capacity[0][i])
            {
                pm_val.vol_val.capacity = vol_capacity[1][i];
            }
        }
        if(pm_val.vol_val.capacity == 0)
        {
            pm_val.vol_val.capacity = vol_capacity[1][0];
        }
    }
}
static bool pm_voltage_get(struct voltage *vol)
{
    *vol = pm_val.vol_val;

    return true;
}
static void pm_iic_lock(bool is_on)
{
    if(is_on == true)
    {
        mutex_get(&pm_val.mutex_iic);        
    }
    else 
    {
        pthread_mutex_unlock(&pm_val.mutex_iic);       
    }
}
static void pm_speaker_pw_ctl(void)
{
    if(pm_val.speaker.is_pw_on & pm_val.speaker.is_vol_on)
    {
        pm_audio_speaker(true);
    }
    else
    {
        pm_audio_speaker(false);
    }
}
static void pm_hp_pw_ctl(void)
{
    // printf("headphone pw %d, vol %d\n", pm_val.headphone.is_pw_on,
    // pm_val.headphone.is_vol_on);    
    if(pm_val.headphone.is_pw_on & pm_val.headphone.is_vol_on)
    {
        pm_hand_speaker(0x03);
    }
    else
    {
        pm_hand_speaker(0x00);
    }
}
static void pm_speaker_pw(bool is_on)
{
    pm_val.speaker.is_pw_on = is_on;
    pm_speaker_pw_ctl();
}
static void pm_speaker_vol(bool is_on)
{
    pm_val.speaker.is_vol_on = is_on;
    pm_speaker_pw_ctl();
}
static void pm_hp_pw(bool is_on)
{
    pm_val.headphone.is_pw_on = is_on;
    pm_hp_pw_ctl();
}
static void pm_hp_vol(bool is_on)
{
    pm_val.headphone.is_vol_on = is_on;
    pm_hp_pw_ctl();
}
static bool pm_is_new_board(void)
{
    if(pm_val.ver >= 2)
    {
        return true;
    }

    return false;
}
static void pm_custom_light_refresh(void)
{
    static uint8_t val_tmp = 0xff;
    pm_val_lock(true); 
    uint8_t val = pm_val.hit_val;
    pm_val_lock(false);

    if(val_tmp != val)
    {
        val_tmp = val;
        pm_key_hit(val);
    }
}
struct pm_func pm;
void pm_strInit(void)
{
    pm.dataInit = pm_data_init;
    pm.is_poweroff = pm_is_poweroff;
    pm.send_poweroff = pm_send_poweroff;
    pm.chip_write = pm_write;
    pm.chip_read = pm_read;
    pm.voltage_get = pm_voltage_get;
    pm.pw_dect = pm_pw_dect;
    pm.audio_speaker = pm_audio_speaker;
    pm.audio_codec = pm_audio_codec;
    pm.hand_speaker = pm_hand_speaker;
    pm.voltage_monitor = pm_voltage_monitor;
    pm.poweroff_monitor = pm_poweroff_monitor;
    pm.iic_lock = pm_iic_lock;
    pm.speaker_pw = pm_speaker_pw;
    pm.speaker_vol = pm_speaker_vol;
    pm.hp_pw = pm_hp_pw;
    pm.hp_vol = pm_hp_vol;
    pm.is_charging = pm_is_charging;
    pm.aes_code_read = pm_tea_code_get;
    pm.id_get = pm_id_get;
    pm.reset = pm_reset;
    pm.ver_get = pm_ver_get;
    pm.poweroff = pm_poweroff;
    pm.encoder_get = pm_encoder_get;
    pm.buzz = pm_buzz;
    pm.lcd_light = pm_lcd_light;
    pm.hit_run = pm_hit_run;
    pm.hit_custom_up = pm_hit_custom_key_up;
    pm.hit_custom_down = pm_hit_custom_key_down;
    pm.is_new_lcd = pm_is_new_lcd;
    pm.is_new_board = pm_is_new_board;
    pm.key_light_bind = pm_key_light_bind;
    pm.custom_light_refresh = pm_custom_light_refresh;
}
