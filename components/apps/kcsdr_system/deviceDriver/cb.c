#define __USE_MISC
#include "cb.h"
#include "../sysCfg.h"
#include <fcntl.h>
#include <math.h>
#include <sys/ioctl.h>
#include <linux/types.h>
#include <linux/input.h>
#include <sys/sem.h>
#include <semaphore.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <stdlib.h>
#include <iio.h>
#include <poll.h>
#include "../debug.h"
#include "../eth/eth.h"
#include "pm.h"
#include "../eth/server.h"
#include "../engine/engine.h"
DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);

#if __SIZEOF_POINTER__ == 4
static const char *cpi8_key_device = "/dev/keyboard";
static const char *gpio_export = "/sys/class/gpio/export";
static const char *pwm_export = "/sys/class/pwm/pwmchip0/export";

static const char *encoder0_rel = "/dev/input/event0";
static const char *encoder1_rel = "/dev/input/event1";
static const char *buz_value = "/sys/class/gpio/gpio920/value";
static const char *buz_dir = "/sys/class/gpio/gpio920/direction";
static const char *led0_value = "/sys/class/gpio/gpio913/value";
static const char *led0_dir = "/sys/class/gpio/gpio913/direction";
static const char *led1_value = "/sys/class/gpio/gpio921/value";
static const char *led1_dir = "/sys/class/gpio/gpio921/direction";
static const char *audio_amp_dir = "/sys/class/gpio/gpio961/direction";
static const char *encoder0_button_value = "/sys/class/gpio/gpio957/value";
static const char *encoder1_button_value = "/sys/class/gpio/gpio922/value";
static const char *audio_att_value = "/sys/class/gpio/gpio927/value";
static const char *audio_key_amp = "/sys/class/gpio/gpio961/value";
static const char *audio_key_ptt = "/sys/class/gpio/gpio962/value";
static const char *audio_key_dash = "/sys/class/gpio/gpio963/value";
static const char *audio_jack_det = "/sys/class/gpio/gpio964/value";

static const char *pwm_enable = "/sys/class/pwm/pwmchip0/pwm0/enable";
static const char *pwm_period = "/sys/class/pwm/pwmchip0/pwm0/period";
static const char *pwm_duty = "/sys/class/pwm/pwmchip0/pwm0/duty_cycle";
#endif

#define PWM_PERIOD (10000000)
#define PWM_STEP   (100000)

#define MPU_USE_IIO 0

typedef enum
{
    KEY_STATE_PRESS,
    KEY_STATE_LONG,
    KEY_STATE_CONTINUE,
}keyStateEnum;
#define KEY_FIFO_SIZE (100)
typedef struct
{
    uint8_t  pu8_fifo[KEY_FIFO_SIZE];
    int8_t  i8_index;
    int8_t  i8_rd;
}keyFifo;

struct io_val{
	uint8_t encoder0 : 1;
	uint8_t encoder1 : 1;
	uint8_t att 	 : 1;
	uint8_t ptt 	 : 1;
	uint8_t dash 	 : 1;
	uint8_t jack 	 : 1;
};
struct channel_val
{
	int 	scale;
	int 	x_bias;
	int 	y_bias;
	int 	z_bias;
	int 	x_raw;
	int 	y_raw;
	int 	z_raw;
};
static struct mpu_dev_val
{
	struct channel_val	accel;
	struct channel_val	anglvel;
}dev_val;

typedef struct
{
    int   fd_key;
    int   fd_encoder_button0;
    int   fd_encoder_rel0;
    int   fd_encoder_rel1;
    int   fd_led0;
    int   fd_led1;    
    int   fd_audio_amp;
    int   fd_pwm;
    int   fd_misc_io;
    int   fd_mpu6050;
    struct io_val misc_val;
    pthread_t       str_threadKey;
    const uint16_t  *pcu16_keylev;
    keyStateEnum    en_keyState;
    keyFifo         str_keyFifo;
    bool  is_buz_on;
    bool  is_beep_warn;
    bool  is_ptt_on;
    bool  is_key_ptt_on;
    bool  is_key_dash_on;
    bool  is_jack_det;
    int   warn_index;
    struct user_input input;
    struct iio_channel * mb_temp;
    struct iio_channel * mb_press;
    struct iio_channel * cpu_temp;
    struct iio_device   *mpu;
    struct iio_channel  *mag;
    mpu_val accel_val;
    mpu_val angle_val;
    mpu_val mag_val;
    bool   power_off;
    bool    is_det_on;
    bool    is_encoder_send;
    pthread_mutex_t     mutex_baro;
    float   temp;
    float   pressure;
    float   elevation;
    float   xadc_temp;
    pthread_t       thread_encoder;
    int8_t     encoder_up_cnt;
    int8_t     encoder_down_cnt;
    pthread_mutex_t     mutex_encoder;
    pthread_mutex_t     mutex_encoder_get;
    pthread_t       thread_encoder_get;
    sem_t           encoder_trigger;
    bool            encoder_refresh;
    bool            speaker_mute;
}cbStr;

typedef struct
{
    uint8_t loop;
    uint8_t warn_on;
    uint8_t warn_off;
}warn_count;

static const warn_count beep_warn_list[] =
{
    //1
    {
        .loop = 1,
        .warn_on = 10,
        .warn_off = 4,
    },
    //2
    {
        .loop = 1,
        .warn_on = 10,
        .warn_off = 4,
    },
    //3
    {
        .loop = 1,
        .warn_on = 10,
        .warn_off = 4,
    },    
};

#define MY_KEY_DOWN     (0x8000)
#define MY_KEY_LONG     (0x4000)
#define MY_KEY_CONTINUE (0x2000)
#define MY_KEY_UP       (0x1000)
#define MY_KEY_NULL     (0x0f00)
#define SHIFT_INDEX     (26)
#define USER1_INDEX     (33)
#define USER2_INDEX     (34)

static const uint8_t pcu8_keyTab[] =
{
    16, 26, 36, 46, 56,
    15, 25, 35, 45, 55,
    14, 24, 34, 44, 54,
    13, 23, 33, 43, 53,
    12, 22, 32, 42, 52,
    11, 21, 31, 41, 51,
    66, 65, 64, 63, 62, 
    61, 60,
};

static const uint16_t pcu16_keyLev1[] =
{
    0x0001, 0x0002, 0x0003, 0x0004, 0x0005,
    0x0006, 0x0007, 0x0008, 0x0009, 0x000a,
    0x000b, 0x000c, 0x000d, 0x000e, 0x000f,
    0x0011, 0x0012, 0x0013, 0x0014, 0x0015,
    0x0016, 0x0017, 0x0018, 0x0019, 0x001a,
    0x001b, 0x001c, 0x001d, 0x001e, 0x001f,
    0x0041, 0x0042, 0x0043, 0x0044, 0x0045,
    0x0046, 0x0047, 0x0048, 0x0049, 0x004a,
};
static const uint16_t pcu16_keyLev2[] =
{
    0x0021, 0x0022, 0x0023, 0x0024, 0x0025,
    0x0026, 0x0027, 0x0028, 0x0029, 0x002a,
    0x002b, 0x002c, 0x002d, 0x002e, 0x002f,
    0x0031, 0x0032, 0x0033, 0x0034, 0x0035,
    0x0036, 0x0037, 0x0038, 0x0039, 0x003a,
    0x003b, 0x003c, 0x003d, 0x003e, 0x003f,
    0x0061, 0x0062, 0x0063, 0x0064, 0x0065,
    0x0066, 0x0067, 0x0068, 0x0069, 0x006a,    
};

static cbStr str_cb;

struct cbFuncStr cb;

static void *encoder_trace(void *parameter)
{
    struct pollfd fdset[2];
    int nfds = 2;

    while(1)
    {
        fdset[0].fd = str_cb.fd_encoder_rel0;
        fdset[0].events = POLLIN;

        fdset[1].fd = str_cb.fd_encoder_rel1;
        fdset[1].events = POLLIN;

        if(poll(fdset, nfds, -1) < 0)
        {
            perror("poll failed:");
        }

        if(str_cb.encoder_refresh == true)
        {
            if(sem_post(&str_cb.encoder_trigger) != 0)
            {
                ERR("sem post error!\n");
            }

            str_cb.encoder_refresh = false;
        }


        struct input_event ev;
        if(fdset[0].revents & POLLIN)
        {
            // *rel0 = *rel1 = 0;
            if(read(fdset[0].fd, &ev, sizeof(ev)) > 0)
            {
                if(ev.value)
                {
                    mutex_get(&str_cb.mutex_encoder);
                    str_cb.encoder_up_cnt += ev.value;
                    pthread_mutex_unlock(&str_cb.mutex_encoder);
                }
            }
        }
        if(fdset[1].revents & POLLIN)
        {
            // *rel0 = *rel1 = 0;
            if(read(fdset[1].fd, &ev, sizeof(ev)) > 0)
            {
                mutex_get(&str_cb.mutex_encoder);
                str_cb.encoder_down_cnt += ev.value;
                pthread_mutex_unlock(&str_cb.mutex_encoder);
            }
        }        
    }

    return (void *)0;
}
static void cb_encoder_rel_get(int16_t *rel0, int16_t *rel1);
static void *encoder_get(void *parameter)
{
    while(1)
    {
        if(sem_wait(&str_cb.encoder_trigger) != 0)
        {
            ERR("sem wait error!\n");
        }
        usleep(40000);

        //scan encoder relative
        mutex_get(&str_cb.mutex_encoder_get);
        cb_encoder_rel_get(&str_cb.input.encoder_up, &str_cb.input.encoder_down);
        pthread_mutex_unlock(&str_cb.mutex_encoder_get);
        if((str_cb.input.encoder_up) || (str_cb.input.encoder_down))
        {
            // printf("up: %d\n", str_cb.input.encoder_up);
            // printf("down: %d\n", str_cb.input.encoder_down);
            str_cb.is_encoder_send = true;
        }
        str_cb.encoder_refresh = true;
    }
}

static void cb_gpio_status(bool status, int fd)
{
    if(write(fd, status ? "0" :"1", 2) <= 0)
    {
        perror("Can not write file");
    }
}

static void cb_buz_status(bool status)
{
    write(str_cb.fd_misc_io, &status, sizeof(status));
}
static void cb_led0_status(bool status)
{
    cb_gpio_status(!status, str_cb.fd_led0);
}
static void cb_led1_status(bool status)
{
    cb_gpio_status(!status, str_cb.fd_led1);
}
static void cb_audio_amp_status(bool status)
{
    cb_gpio_status(status, str_cb.fd_audio_amp);
}
static void cb_beep_warning_on(int flag)
{
    uint8_t ver;
    pm.ver_get(&ver);

    if(ver >= 1)
    {
        pm.buzz(BUZZ_KEY_PRESS + flag);
    }
    else
    {
        if((flag > 0) &&
        (flag <= (sizeof(beep_warn_list) / sizeof(warn_count))))
        {
            str_cb.warn_index = flag;
            str_cb.is_beep_warn = true;
        }
    }
}
static void cb_beep_warning_sweep(void)
{
    uint8_t ver;
    pm.ver_get(&ver);

    if(ver >= 1)
    {
        return;
    }

    static uint8_t stat = 0;
    static warn_count count_temp;
    static warn_count count_exec =
    {
        .loop = 0,
        .warn_on = 0,
        .warn_off = 0,
    };
    if(str_cb.is_beep_warn == true)
    {
        switch(stat)
        {
            case 0:
            {
                count_exec.loop = 0;
                count_temp = beep_warn_list[str_cb.warn_index - 1];
                stat = 1;
            }break;
            case 1:
            {
                if(++count_exec.loop > count_temp.loop)
                {
                    stat = 0;
                    str_cb.is_beep_warn = false;
                }
                else
                {
                    count_exec.warn_on = 0;
                    count_exec.warn_off = 0;
                    cb_buz_status(true);
                    stat = 2;
                }
            }break;
            case 2:
            {
                if(++count_exec.warn_on > count_temp.warn_on)
                {
                    cb_buz_status(false);
                    stat = 3;
                }
            }break;
            case 3:
            {
                if(++count_exec.warn_off > count_temp.warn_off)
                {
                    stat = 1;
                }
            }break;
            default:
            {
                stat = 0;
                str_cb.is_beep_warn = false;
                cb_buz_status(false);
            }break;
        }
    }
}
static void cb_buz_key(void)
{
    uint8_t ver;
    pm.ver_get(&ver);

    if((ver >= 1) && (str_cb.is_buz_on == true))
    {
        pm.buzz(BUZZ_KEY_PRESS);
    }
    else
    {
        if((str_cb.is_buz_on == true) &&
        (str_cb.is_beep_warn == false))
        {
            cb_buz_status(true);
            usleep(50000);
            cb_buz_status(false);
        }
    }
}
static void cb_panel_encoder_get(uint8_t *val, int16_t *rel)
{
    uint8_t encoder_val;
    static bool button0_stat = false;
    pm.encoder_get(&encoder_val);

    bool button = encoder_val & 0x80;
    int8_t dir = encoder_val & 0x3f;
    if(encoder_val & 0x40)
    {
        dir = encoder_val | 0x80;
    }

    if(button)
    {
        if(button0_stat == false)
        {
            *val = 60 | 0x80;

            button0_stat = true;
        }
    }
    else
    {
        if(button0_stat == true)
        {
            button0_stat = false;
            *val = 60;
        }
    }
    
    if(dir)
    {
        *rel = -dir;

        // INFO("encoder: %d\n", *rel);
    }
}
static void cb_encoder_button_get(uint8_t *value0, uint8_t *value1)
{
#if __SIZEOF_POINTER__ == 4     
    static bool button0_stat = false;
    static bool button1_stat = false;

    read(str_cb.fd_misc_io, &str_cb.misc_val, sizeof(str_cb.misc_val));
   
    if(str_cb.misc_val.encoder0 == 0)
    {
        if(button0_stat == false)
        {
            *value0 = 12 | 0x80;
            button0_stat = true;
        }
    }
    else
    {
        if(button0_stat == true)
        {
            button0_stat = false;
            *value0 = 12;
        }
    }

    if(str_cb.misc_val.encoder1 == 0)
    {
        if(button1_stat == false)
        {
            *value1 = 22 | 0x80;
            button1_stat = true;
        }
    }
    else
    {
        if(button1_stat == true)
        {
            button1_stat = false;
            *value1 = 22;
        }
    }
#endif    
}
static void cb_encoder_rel_get(int16_t *rel0, int16_t *rel1)
{
    mutex_get(&str_cb.mutex_encoder);

    *rel0 = str_cb.encoder_up_cnt;
    *rel1 = str_cb.encoder_down_cnt; 

    str_cb.encoder_up_cnt = 0;
    str_cb.encoder_down_cnt = 0;
    pthread_mutex_unlock(&str_cb.mutex_encoder);
}
static float cb_mpu_val_get(double bias, double raw, double scale)
{
#if !MPU_USE_IIO
    return (raw * scale / 1e9f - bias / 1e6f);
#else    
    return (raw * scale - bias / 1e6f);
#endif    
}
static void cb_mpu_raw_get(const char *str, double *bias, double *raw)
{
    if(str_cb.mpu)
    {
        char buf[50];
        snprintf(buf, sizeof(buf), "%s_calibbias", str);
        iio_device_attr_read_double(str_cb.mpu, buf, bias);
        snprintf(buf, sizeof(buf), "%s_raw", str);
        iio_device_attr_read_double(str_cb.mpu, buf, raw);
    }
}
static mpu_val cb_mpu_accel_get(void)
{
#if !MPU_USE_IIO
    if(read(str_cb.fd_mpu6050, &dev_val, sizeof(struct mpu_dev_val)))
    {
        // printf("accel->scale = %d, bias = %d, %d, %d, raw = %d, %d, %d\n",
        // dev_val.accel.scale, 
        // dev_val.accel.x_bias,
        // dev_val.accel.y_bias,
        // dev_val.accel.z_bias,
        // dev_val.accel.x_raw,
        // dev_val.accel.y_raw,
        // dev_val.accel.z_raw);

        // printf("anglvel->scale = %d, bias = %d, %d, %d, raw = %d, %d, %d\n",
        // dev_val.anglvel.scale, 
        // dev_val.anglvel.x_bias,
        // dev_val.anglvel.y_bias,
        // dev_val.anglvel.z_bias,
        // dev_val.anglvel.x_raw,
        // dev_val.anglvel.y_raw,
        // dev_val.anglvel.z_raw);

        str_cb.accel_val.x = cb_mpu_val_get(dev_val.accel.x_bias, dev_val.accel.x_raw, dev_val.accel.scale);
        str_cb.accel_val.y = cb_mpu_val_get(dev_val.accel.y_bias, dev_val.accel.y_raw, dev_val.accel.scale);
        str_cb.accel_val.z = cb_mpu_val_get(dev_val.accel.z_bias, dev_val.accel.z_raw, dev_val.accel.scale);        
    }
#else
    if(str_cb.mpu)
    {
        double bias, raw, scale;
        iio_device_attr_read_double(str_cb.mpu, "in_accel_scale", &scale);

        cb_mpu_raw_get("in_accel_x", &bias, &raw);
        str_cb.accel_val.x = cb_mpu_val_get(bias, raw, scale);
        printf("accel x raw = %f\n", raw);

        cb_mpu_raw_get("in_accel_y", &bias, &raw);
        str_cb.accel_val.y = cb_mpu_val_get(bias, raw, scale);
        printf("accel y raw = %f\n", raw);

        cb_mpu_raw_get("in_accel_z", &bias, &raw);
        str_cb.accel_val.z = cb_mpu_val_get(bias, raw, scale); 
        printf("accel z raw = %f\n", raw);

        printf("accel x = %f, y = %f, z = %f\n", 
        str_cb.accel_val.x,
        str_cb.accel_val.y,
        str_cb.accel_val.z);
    }   
#endif
    return str_cb.accel_val;
}
static mpu_val cb_mpu_angle_get(void)
{
#if !MPU_USE_IIO
    str_cb.angle_val.x = cb_mpu_val_get(dev_val.anglvel.x_bias, dev_val.anglvel.x_raw, dev_val.anglvel.scale);
    str_cb.angle_val.y = cb_mpu_val_get(dev_val.anglvel.y_bias, dev_val.anglvel.y_raw, dev_val.anglvel.scale);
    str_cb.angle_val.z = cb_mpu_val_get(dev_val.anglvel.z_bias, dev_val.anglvel.z_raw, dev_val.anglvel.scale);

    // printf("angle x : %f, angle y: %f, angle z: %f\n", 
    // str_cb.angle_val.x * 180.0f / 3.14159f,
    // str_cb.angle_val.y * 180.0f / 3.14159f,
    // str_cb.angle_val.z * 180.0f / 3.14159f);    
#else     
    if(str_cb.mpu)
    {
        double bias, raw, scale;
        iio_device_attr_read_double(str_cb.mpu, "in_anglvel_scale", &scale);

        cb_mpu_raw_get("in_anglvel_x", &bias, &raw);
        str_cb.angle_val.x = cb_mpu_val_get(bias, raw, scale);

        cb_mpu_raw_get("in_anglvel_y", &bias, &raw);
        str_cb.angle_val.y = cb_mpu_val_get(bias, raw, scale);

        cb_mpu_raw_get("in_anglvel_z", &bias, &raw);
        str_cb.angle_val.z = cb_mpu_val_get(bias, raw, scale);

        // printf("angle x : %f, angle y: %f, angle z: %f\n", 
        // str_cb.angle_val.x * 180.0f / 3.14159f,
        // str_cb.angle_val.y * 180.0f / 3.14159f,
        // str_cb.angle_val.z * 180.0f / 3.14159f);       
    }
#endif     

    return str_cb.angle_val;
}
static mpu_val cb_mpu_mag_get(void)
{
#if !MPU_USE_IIO
#else    
    if(str_cb.mag)
    {
        double raw, scale;
        iio_device_attr_read_double(str_cb.mag, "in_magn_x_scale", &scale);
        iio_device_attr_read_double(str_cb.mag, "in_magn_x_raw", &raw);
        str_cb.mag_val.x = raw * scale;

        iio_device_attr_read_double(str_cb.mag, "in_magn_y_scale", &scale);
        iio_device_attr_read_double(str_cb.mag, "in_magn_y_raw", &raw);
        str_cb.mag_val.y = raw * scale;

        iio_device_attr_read_double(str_cb.mag, "in_magn_z_scale", &scale);
        iio_device_attr_read_double(str_cb.mag, "in_magn_z_raw", &raw);
        str_cb.mag_val.z = raw * scale;
               
    } 
#endif
    return str_cb.mag_val;
}
/**
 * @brief: consume key buffer before UI start.
 */ 
static void cb_consume_key(void)
{
    uint8_t pu8_keyval[10];
    int cnt = 0;
    while( cnt = read(str_cb.fd_key, pu8_keyval, 10))
    {
    }
}
static bool cb_init(void)
{
    bool b_return = true;
#if __SIZEOF_POINTER__ == 4

    str_cb.fd_encoder_button0 = open(gpio_export, O_WRONLY);
    ASSERT(str_cb.fd_encoder_button0 > 0);

    write(str_cb.fd_encoder_button0, "913", 4);
    write(str_cb.fd_encoder_button0, "921", 4);
    write(str_cb.fd_encoder_button0, "961", 4);

    close(str_cb.fd_encoder_button0);

    str_cb.fd_encoder_button0 = open(pwm_export, O_WRONLY);
    ASSERT(str_cb.fd_encoder_button0 > 0);
    write(str_cb.fd_encoder_button0, "0", 2);
    close(str_cb.fd_encoder_button0);

    str_cb.fd_encoder_button0 = open(pwm_enable, O_WRONLY);
    ASSERT(str_cb.fd_encoder_button0 > 0);
    write(str_cb.fd_encoder_button0, "1", 2);
    close(str_cb.fd_encoder_button0);

    char buf[20];

    snprintf(buf, 20, "%d", PWM_PERIOD);
    str_cb.fd_encoder_button0 = open(pwm_period, O_WRONLY);
    ASSERT(str_cb.fd_encoder_button0 > 0);
    write(str_cb.fd_encoder_button0, buf, strlen(buf));
    close(str_cb.fd_encoder_button0);    

    str_cb.fd_led0 = open(led0_dir, O_WRONLY);
    ASSERT(str_cb.fd_led0 > 0);
    write(str_cb.fd_led0, "out", 4);
    close(str_cb.fd_led0);

    str_cb.fd_led1 = open(led1_dir, O_WRONLY);
    ASSERT(str_cb.fd_led1 > 0);
    write(str_cb.fd_led1, "out", 4);
    close(str_cb.fd_led1);

    str_cb.fd_led0 = open(led0_value, O_WRONLY);
    ASSERT(str_cb.fd_led0 > 0);    
    str_cb.fd_led1 = open(led1_value, O_WRONLY);
    ASSERT(str_cb.fd_led1 > 0);       

    str_cb.fd_pwm = open(pwm_duty, O_WRONLY);
    ASSERT(str_cb.fd_pwm > 0);      

    str_cb.fd_encoder_rel0 = open(encoder0_rel, O_RDONLY | O_NONBLOCK);
    ASSERT(str_cb.fd_encoder_rel0 > 0);
    str_cb.fd_encoder_rel1 = open(encoder1_rel, O_RDONLY | O_NONBLOCK);
    ASSERT(str_cb.fd_encoder_rel1 > 0);
    
    str_cb.fd_misc_io = open("/dev/misc-io", O_RDWR);
    ASSERT(str_cb.fd_misc_io);

    str_cb.fd_mpu6050 = open("/dev/mpu", O_RDWR);
    ASSERT(str_cb.fd_mpu6050);    

    str_cb.fd_audio_amp = open(audio_amp_dir, O_WRONLY);
    ASSERT(str_cb.fd_audio_amp > 0);
    write(str_cb.fd_audio_amp, "out", 4);
    close(str_cb.fd_audio_amp);

    str_cb.fd_audio_amp = open(audio_key_amp, O_WRONLY);
    ASSERT(str_cb.fd_audio_amp > 0);      

    struct iio_context * context;
    struct iio_device  * baro;
    context = iio_create_local_context();
    ASSERT(context != NULL);

    baro = iio_context_find_device(context, "ms5611");
    if(baro != NULL)
    {
        str_cb.mb_temp = iio_device_find_channel(baro,
        "temp", false);
        str_cb.mb_press = iio_device_find_channel(baro,
        "pressure", false);              
    }
    else
    {
        ERR("can not find ms5611!\n");
    }

    struct iio_device  * xadc;
    xadc = iio_context_find_device(context, "xadc");
    if(xadc != NULL)
    {
        str_cb.cpu_temp = iio_device_find_channel(xadc,
        "temp0", false);            
    }
    else
    {
        ERR("can not find xadc!\n");
    }

    str_cb.fd_key = open(cpi8_key_device, O_RDWR);
    ASSERT(str_cb.fd_key > 0);

    str_cb.mpu = iio_context_find_device(context, "mpu9250");
    if(str_cb.mpu == NULL)
    {
        ERR("can not find mpu9250!\n");
    }
    str_cb.mag = iio_context_find_device(context, "ak8963");
    if(str_cb.mag == NULL)
    {
        ERR("can not find ak8963!\n");
    }    
    
#endif
    pthread_mutexattr_t attr = mutex_robust();
    if(pthread_mutex_init(&str_cb.mutex_baro, &attr) != 0)
    {
        ERR("mutex init error!\n");
    }

    if(pthread_mutex_init(&str_cb.mutex_encoder, &attr) != 0)
    {
        ERR("mutex init error!\n");
    }  
    if(pthread_mutex_init(&str_cb.mutex_encoder_get, &attr) != 0)
    {
        ERR("mutex init error!\n");
    }   
    if(sem_init(&str_cb.encoder_trigger, 0, 0) != 0)
    {
        ERR("sem init error!\n");
    }    

    pthread_create(&str_cb.thread_encoder, NULL,
    encoder_trace, NULL);

    pthread_create(&str_cb.thread_encoder_get, NULL,
    encoder_get, NULL);
    
    str_cb.pcu16_keylev = pcu16_keyLev1;
    str_cb.str_keyFifo.i8_index = 0;
    str_cb.str_keyFifo.i8_rd = 0;
    str_cb.is_buz_on = true;
    str_cb.is_beep_warn = 0;
    str_cb.is_det_on = true;
    str_cb.encoder_refresh = true;
    return b_return;
}
static uint16_t cb_getKeyIndex(uint8_t u8_value)
{
    uint16_t u16_keyIndex = MY_KEY_NULL;
    uint8_t     u8_valTemp = u8_value & 0x7f;
    if(u8_valTemp)
    {
        uint8_t i = 0;
        bool has_key = false;
        for(i = 0; i < sizeof(pcu8_keyTab); i++)
        {
            if(pcu8_keyTab[i] == u8_valTemp)
            {
                has_key = true;
                break;
            }
        }
        if(!has_key)
        {
            return 0;
        }
        u16_keyIndex = str_cb.pcu16_keylev[i];
        // INFO("get value = %#x\n", u16_keyIndex);
        if(u8_value & 0x80)
        {          
            //INFO("key level check..., index = %x\n", u16_keyIndex);
            if(u16_keyIndex == pcu16_keyLev1[SHIFT_INDEX])
            {
                str_cb.pcu16_keylev = pcu16_keyLev2;
                //INFO("check out to [shift]\n");
            }
            else
            {
                str_cb.pcu16_keylev = pcu16_keyLev1;
            }
        }
    }
    return u16_keyIndex;
}

#define KEY_SPEED_MAXIMUM   (30)
void key_map_str(uint16_t key, const char **str, const char **stat)
{
    typedef struct
    {
        uint16_t raw;
        const char *str;
    }key_map;
    
    key_map key_str[] = 
    {
        {0x01, "F1"},  {0x02, "F2"}, {0x03, "F3"}, {0x04, "F4"}, {0x05, "F5"},
        {0x06, "CENT"},{0x42, "SPAN"},{0x12, "LEVEL"},{0x0b, "-"},{0x0c, "+"},{0x43, "MARKER"},
        {0x44, "UP"},{0x0d, "1"},{0x0e, "2"},{0x0f, "3"},{0x47, "ENCODER USER"},
        {0x45, "DOWN"},{0x13, "4"},{0x14, "5"},{0x15, "6"},{0x11, "MODU"},{0x07, "AF"},
        {0x18, "7"},{0x19, "8"},{0x1a, "9"},{0x08, "HOME"},{0x0a, "RUN/STOP"},
        {0x1d, "."},{0x1e, "0"},{0x1f, "ENTER"},{0x09, "FUNC"},{0x1c, "SHIFT"},
        {0x16, "ENCODER UP"},{0x17, "ENCODER DOWN"},
        {0x21, "F1 MUX"},  {0x22, "F2 MUX"}, {0x23, "F3 MUX"}, {0x24, "F4 MUX"}, {0x25, "F5 MUX"},
        {0x26, "CENT MUX"},{0x62, "SPAN MUX"},{0x32, "LEVEL MUX"},{0x2b, "- MUX"},{0x2c, "+ MUX"},{0x63, "MARKER MUX"},
        {0x64, "UP MUX"},{0x2d, "1 MUX"},{0x2e, "2 MUX"},{0x2f, "3 MUX"},{0x67, "ENCODER USER MUX"},
        {0x65, "DOWN MUX"},{0x33, "4 MUX"},{0x34, "5 MUX"},{0x35, "6 MUX"},{0x31, "MODU MUX"},{0x27, "AF MUX"},
        {0x38, "7 MUX"},{0x39, "8 MUX"},{0x3a, "9 MUX"},{0x28, "HOME MUX"},{0x2a, "RUN/STOP MUX"},
        {0x3d, ". MUX"},{0x3e, "0 MUX"},{0x3f, "ENTER MUX"},{0x29, "FUNC MUX"},{0x3c, "SHIFT MUX"},
        {0x36, "ENCODER UP MUX"},{0x37, "ENCODER DOWN MUX"},        
    };
    int str_cnt = sizeof(key_str) / sizeof(key_map);
    uint16_t raw = key & 0xff;
    for(int i = 0; i < str_cnt; i++)
    {
        if(raw == key_str[i].raw)
        {
            *str = key_str[i].str;
            break;
        }
    }

    const char *key_stat[] = 
    {
        "DOWN","LONE","CONTINUE"
    };

    if(key & 0x8000)
    {
        *stat = key_stat[0];
    }
    else if(key & 0x4000)
    {
        *stat = key_stat[1];
    }
    else if(key & 0x2000)
    {
        *stat = key_stat[2];
    }
 }
static void cb_sendKey(uint16_t u16_key)
{
    if(u16_key & 0x8000)
    {
        cb_buz_key();
    }
    if(str_cb.power_off == true)
    {
        u16_key = pcu16_keyLev1[25] | 0x8000;
    }    
    //add and sub key speed
    {
        if((u16_key & 0xf000) && ((u16_key & 0xff) == pcu16_keyLev1[10]))
        {
            if(++str_cb.input.subkey_speed > KEY_SPEED_MAXIMUM)
            {
                str_cb.input.subkey_speed = KEY_SPEED_MAXIMUM;
            }
        }
        else
        {
            if(--str_cb.input.subkey_speed < 0)
            {
                str_cb.input.subkey_speed = 0;
            }
        }
        
        if((u16_key & 0xf000) && ((u16_key & 0xff) == pcu16_keyLev1[11]))
        {
            if(++str_cb.input.addkey_speed > KEY_SPEED_MAXIMUM)
            {
                str_cb.input.addkey_speed = KEY_SPEED_MAXIMUM;
            }
        }
        else
        {
            if(--str_cb.input.addkey_speed < 0)
            {
                str_cb.input.addkey_speed = 0;
            }
        }
                
    }

    if(u16_key & 0xf000)
    {
        const char *key_raw = "";
        const char *key_stat = "";
        key_map_str(u16_key, &key_raw, &key_stat);
        log_trace("button: [%s] [%s]\n", key_raw, key_stat);
    }
    if(str_cb.is_encoder_send)
    {
        if(str_cb.input.encoder_up)
            log_trace("encoder up: %d\n", str_cb.input.encoder_up);
        if(str_cb.input.encoder_down)
            log_trace("encoder down: %d\n", str_cb.input.encoder_down);
        if(str_cb.input.encoder_user)            
            log_trace("encoder user: %d\n", str_cb.input.encoder_user);
    }    

    if((u16_key & 0xf000) || 
     (str_cb.is_encoder_send == true))
    {
        str_cb.is_encoder_send = false;

        if(u16_key & 0xf000)
        {
            str_cb.input.key = u16_key;
        }
        else 
        {
            str_cb.input.key = 0;
        }
        
        // INFO("send : %#x\n", u16_key);
        mutex_get(&str_cb.mutex_encoder_get);
        server.send_user_input(&str_cb.input);

        str_cb.input.encoder_up = 0;
        str_cb.input.encoder_down = 0;
        str_cb.input.encoder_user = 0;
        pthread_mutex_unlock(&str_cb.mutex_encoder_get);
    }
}
static void cb_power_off_msg(void)
{
    str_cb.power_off = true;
}
static bool cb_is_key_on(uint16_t index, uint16_t current_key)
{
    static bool on = true;
    uint16_t key_val = pcu16_keyLev1[index];


    if((current_key & 0xfff) == key_val)
    {
        on = true;
    }
    else
    {
        on = false;
    }

    switch(index)
    {
        case USER1_INDEX:
        {
            // pm.hit_custom_up(on);
        }break;
        case USER2_INDEX:
        {
            // pm.hit_custom_down(on);
        }break;
        default:break;
    }       
}
static void cb_keyState(uint8_t u8_value, bool b_isKey)
{
    static uint16_t su16_keyValTemp = 0;
    static uint16_t u16_keyCnt = 0;
    uint16_t u16_key = 0;
    if(b_isKey == true)
    {
        u16_key = cb_getKeyIndex(u8_value);
        su16_keyValTemp = u16_key;
    }
    // INFO("u8_value = %x, key = %x\n", u8_value, su16_keyValTemp);
    switch(str_cb.en_keyState)
    {
        case KEY_STATE_PRESS:
            {
                if(u8_value & 0x80)
                {
                    u16_key = su16_keyValTemp | MY_KEY_DOWN;
                    str_cb.en_keyState = KEY_STATE_LONG;
                }

                cb_is_key_on(USER1_INDEX, u16_key);
                cb_is_key_on(USER2_INDEX, u16_key);
            }break;
        case KEY_STATE_LONG:
            {
                if(u8_value == 0)
                {
                    if(++u16_keyCnt >= 5)
                    {
                        u16_keyCnt = 0;
                        //shift message should only be sent once.
                        if((su16_keyValTemp == pcu16_keyLev1[SHIFT_INDEX]) ||
                           (su16_keyValTemp == pcu16_keyLev2[SHIFT_INDEX]))
                        {
                            return;
                        }
                        u16_key = su16_keyValTemp | MY_KEY_LONG;
                        str_cb.en_keyState = KEY_STATE_CONTINUE;
                    }
                }
                else
                {
                    u16_keyCnt = 0;
                    str_cb.en_keyState = KEY_STATE_PRESS;
                }
            }break;
        case KEY_STATE_CONTINUE:
            {
                if(u8_value == 0)
                {
                    u16_key = su16_keyValTemp | MY_KEY_CONTINUE;
                }
                else
                {
                    str_cb.en_keyState = KEY_STATE_PRESS;
                }
            }break;
        default:break;
    }
    cb_sendKey(u16_key);
}
static void cb_saveKey2Fifo(uint8_t *pu8_buf, uint8_t u8_num)
{
    for(uint8_t i = 0; i < u8_num; i++)
    {
        //INFO("save index = %d\n", str_cb.str_cbFifo.i8_index);
        str_cb.str_keyFifo.pu8_fifo[str_cb.str_keyFifo.i8_index] = pu8_buf[i];
        if(++str_cb.str_keyFifo.i8_index >= KEY_FIFO_SIZE)
        {
            str_cb.str_keyFifo.i8_index = 0;
        }
    }
}
static void cb_keyFifoPop(uint8_t *pu8_key, bool *pb_isKey)
{
    for(uint8_t i = 0; i < KEY_FIFO_SIZE; i++)
    {
        *pu8_key = str_cb.str_keyFifo.pu8_fifo[str_cb.str_keyFifo.i8_rd];
        str_cb.str_keyFifo.pu8_fifo[str_cb.str_keyFifo.i8_rd] = 0;
        if(*pu8_key)
        {
            *pb_isKey = true;
            if(++str_cb.str_keyFifo.i8_rd >= KEY_FIFO_SIZE)
            {
                str_cb.str_keyFifo.i8_rd = 0;
            }
            break;
        }
    }
}
static void cb_keyscan(void)
{
    uint8_t pu8_keyval[10];
    uint8_t u8_cnt;
#ifdef __linux__
    //scan keyboard
    if((u8_cnt = read(str_cb.fd_key, pu8_keyval, 10)))
    {
        cb_saveKey2Fifo(pu8_keyval, u8_cnt);
        for(uint8_t i = 0; i < u8_cnt; i++)
        {
            INFO("get key = %d, %s\n", pu8_keyval[i] & 0x7f, pu8_keyval[i] & 0x80 ? "press":"release");
        }
    }
    uint8_t encoder0_val = 0;
    uint8_t encoder1_val = 0;
    uint8_t encoder2_val = 0;

    cb_encoder_button_get(&encoder0_val, &encoder1_val);

    uint8_t ver;
    pm.ver_get(&ver);
    if(ver >= 2)
    {
        mutex_get(&str_cb.mutex_encoder_get);
        cb_panel_encoder_get(&encoder2_val, &str_cb.input.encoder_user);
        pthread_mutex_unlock(&str_cb.mutex_encoder_get);
    }
    
    if((str_cb.input.encoder_up) || (str_cb.input.encoder_down) ||
       (str_cb.input.encoder_user))
    {
        str_cb.is_encoder_send = true;
    }    
    if(encoder0_val)
    {
        // printf("button0 = %x\n", encoder0_val);
        cb_saveKey2Fifo(&encoder0_val, 1);
    }
    if(encoder1_val)
    {
        // printf("button1 = %x\n", encoder1_val);
        cb_saveKey2Fifo(&encoder1_val, 1);
    }
    if(encoder2_val)
    {
        // printf("button user = %x\n", encoder2_val);
        cb_saveKey2Fifo(&encoder2_val, 1);
    }    
    //scan encoder button
    uint8_t u8_key = 0;
    bool    b_isKey = false;
    cb_keyFifoPop(&u8_key, &b_isKey);
    cb_keyState(u8_key, b_isKey);
#endif
}
static void cb_audio_att_monitor(void)
{
#if __SIZEOF_POINTER__ == 4    
    if(str_cb.misc_val.att == 0)
    {
        str_cb.is_ptt_on = false;
    }
    else
    {
        str_cb.is_ptt_on = true;
    }  
#endif    
}
static void cb_audio_key_monitor(void)
{
#if __SIZEOF_POINTER__ == 4    
    char status;

    if(str_cb.misc_val.ptt == 1)
    {
        str_cb.is_key_ptt_on = false;
    }
    else
    {
        str_cb.is_key_ptt_on = true;
    }

    if(str_cb.misc_val.dash == 1)
    {
        str_cb.is_key_dash_on = false;
    }
    else
    {
        str_cb.is_key_dash_on = true;
    }   

    if(str_cb.misc_val.jack == 1)
    {
        str_cb.is_jack_det = true;
        pm.hp_pw(true);

        pm.speaker_pw(!str_cb.speaker_mute);
    }
    else
    {
        str_cb.is_jack_det = false;
        pm.hp_pw(false);
        pm.speaker_pw(true);
    }
#endif     
}
static bool cb_is_jack(void)
{
    return str_cb.is_jack_det;
}
static bool cb_is_ptt_on(void)
{
    return str_cb.is_ptt_on;
}
static bool cb_is_key_ptt_on(void)
{
    return str_cb.is_key_ptt_on;
}
static bool cb_is_key_dash_on(void)
{
    return str_cb.is_key_dash_on;
}
static void cb_speaker_mute_set(bool is_mute)
{
    str_cb.speaker_mute = is_mute;
    if(str_cb.misc_val.jack == 1)
    {
        pm.speaker_pw(!str_cb.speaker_mute);
    }
}
static bool cb_barometer_monitor(void);
static void *thread_keyScan(void *parameter)
{
    uint8_t pw_off_cnt = 0;
    uint8_t det_cnt = 0;
    // nice(-20);
    while(1)
    {
        cb_beep_warning_sweep();

        if(++det_cnt >= 5)
        {
            det_cnt = 0;

            cb_keyscan();
            cb_audio_att_monitor();
            cb_audio_key_monitor();
        }

        if(++pw_off_cnt >= 10)
        {
            pw_off_cnt = 0;
            pm.poweroff_monitor();
            if(pm.is_poweroff() == true)
            {
                cb.power_off_msg();
            }
        }

        usleep(10000);
    }
    return 0;
}
static void cb_refresh_monitor(void)
{
    pm.voltage_monitor(); 
    cb_barometer_monitor();
}
static bool cb_startkeyScan(void)
{
    bool b_return = true;

    pthread_attr_t  attr;

    attr = engine.rtThreadSet(KCSDR_RT_THREAD_MAXIMUM_PRIO - 10);

    if(pthread_create(&str_cb.str_threadKey, NULL, thread_keyScan, NULL) != 0)
    {
        b_return = false;
    }

    return b_return;
}
static void cb_det(bool is_on)
{
    str_cb.is_det_on = is_on;
}
#define STD_SEA_LEV         (101325.0f)

static bool cb_barometer_monitor(void)
{
    bool b_return = true;
    if((str_cb.mb_temp == NULL) || (str_cb.mb_press == NULL)
    || (str_cb.is_det_on == false) || (str_cb.cpu_temp == NULL))
    {
            b_return = false;
            goto quick_exit;
    }

    double val_temp = 0;
    pm.iic_lock(true);
    if(iio_channel_attr_read_double(str_cb.mb_temp, "input", &val_temp))
    {
        INFO("read temp failed!\n");
    }   
    
    double val_pressure = 0;
    if(iio_channel_attr_read_double(str_cb.mb_press, "input", &val_pressure))
    {
        INFO("read pressure failed!\n");
    }
    pm.iic_lock(false);

    long long raw;
    long long offset;
    double scale;
    if(iio_channel_attr_read_longlong(str_cb.cpu_temp, "raw", &raw))
    {
        INFO("read raw failed!\n");
    }
    if(iio_channel_attr_read_longlong(str_cb.cpu_temp, "offset", &offset))
    {
        INFO("read raw failed!\n");
    }   
    if(iio_channel_attr_read_double(str_cb.cpu_temp, "scale", &scale))
    {
        INFO("read raw failed!\n");
    }      
    mutex_get(&str_cb.mutex_baro);

    str_cb.temp = val_temp;
    str_cb.pressure = val_pressure;
    
    str_cb.temp /= 1000;
    str_cb.pressure *= 1000;

    str_cb.elevation = str_cb.pressure / STD_SEA_LEV;
    str_cb.elevation = (1 - powf(str_cb.elevation, 0.190295f)) * 44330;   

    str_cb.xadc_temp = (raw + offset) * scale / 1000.0;
    pthread_mutex_unlock(&str_cb.mutex_baro);

quick_exit:
    return b_return;    
}
static bool cb_barometer(float *pf32_temp, float *pf32_pressure, float *pf32_elevation,
float *cpu_temp)
{
    bool b_return = true;

    if((str_cb.mb_temp == NULL) || (str_cb.mb_press == NULL))
    {
        b_return = false;
        goto quick_exit;
    }

    mutex_get(&str_cb.mutex_baro);
    float press = str_cb.pressure;
    if(*pf32_pressure != 0)
    {
        press += *pf32_pressure;
    }   

    float alt = str_cb.elevation;
    if(*pf32_elevation != 0)
    {
        alt += *pf32_elevation;
    }

    *pf32_temp = str_cb.temp;
    *pf32_pressure = press;
    *pf32_elevation = alt;
    *cpu_temp = str_cb.xadc_temp;

    pthread_mutex_unlock(&str_cb.mutex_baro);
    
quick_exit:
    return b_return;
}
static void cb_buz_switch(bool is_on)
{
    str_cb.is_buz_on = is_on;
}
static void cb_key_light(uint8_t percent)
{
    uint32_t val = (uint32_t)percent * PWM_STEP;
    char buf[20];

    snprintf(buf, 20, "%d", val);
    if(write(str_cb.fd_pwm, buf, strlen(buf)) <= 0)
    {
        perror("can not set pwm duty");
    }
    pm.key_light_bind(percent);
}
void cb_strInit(void)
{
    cb.dataInit = cb_init;
    cb.startKeyScan = cb_startkeyScan;
    cb.barometer = cb_barometer;
    cb.buz_switch = cb_buz_switch;
    cb.beep_warn_on = cb_beep_warning_on;
    cb.led0_switch = cb_led0_status;
    cb.led1_switch = cb_led1_status;
    cb.is_ptt_on = cb_is_ptt_on;
    cb.audio_amp_ctl = cb_audio_amp_status;
    cb.is_key_ptt_on = cb_is_key_ptt_on;
    cb.is_key_dash_on = cb_is_key_dash_on;
    cb.is_jack = cb_is_jack;
    cb.key_light = cb_key_light;
    cb.power_off_msg = cb_power_off_msg;
    cb.det = cb_det;
    cb.accel_get = cb_mpu_accel_get;
    cb.angle_get = cb_mpu_angle_get;
    cb.mag_get = cb_mpu_mag_get;
    cb.refresh_monitor = cb_refresh_monitor;
    cb.speaker_mute_set = cb_speaker_mute_set;
    cb.consume_input_event = cb_consume_key;
}
