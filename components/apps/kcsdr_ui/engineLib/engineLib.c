#define __USE_UNIX98
#define __USE_MISC
#define _XOPEN_SOURCE   600
#include <stdio.h>
#ifdef __linux__
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/stat.h>
#include <sys/fcntl.h>
#include <sys/msg.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <assert.h>
#endif
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include "engineLib.h"
#include <sys/stat.h>
#include <stdbool.h>
#include <semaphore.h>
#include <errno.h>
#include <sys/time.h>
#include <sys/un.h>
#include <time.h>

#include "rb.h"

#define USE_POSIX_SEM   (1)

#define DEBUG

#ifdef DEBUG
#define TRACE   printf
#else
#define TRACE(...)
#endif

#define FUNC_FLAG           TRACE("%s -> %d\n", __func__, __LINE__);

#define DEFAULT_PORT        (60902)
#define BUF_CNT             (80)

#if __SIZEOF_POINTER__ == 8
#define SHM_KEY_PATH        "../kcsdr_system/shm_key"
#define SHM_PROJ_ID         'm'

#define SEM_KEY_PATH        "../kcsdr_system/sem_key"
#define SEM_PROJ_ID         's'

#define Q_SHM_KEY_PATH      "../kcsdr_system/q_shm_key"
#define Q_SHM_PROJ_ID       'n'

#define Q_SEM_KEY_PATH      "../kcsdr_system/q_sem_key"
#define Q_SEM_PROJ_ID       't'
#else
#define SHM_KEY_PATH        "/home/root/shm_key"
#define SHM_PROJ_ID         'm'

#if !USE_POSIX_SEM
#define SEM_KEY_PATH        "/home/root/sem_key"
#define SEM_PROJ_ID         's'
#endif

#define Q_SHM_KEY_PATH      "/home/root/q_shm_key"
#define Q_SHM_PROJ_ID       'n'

#if !USE_POSIX_SEM
#define Q_SEM_KEY_PATH      "/home/root/q_sem_key"
#define Q_SEM_PROJ_ID       't'
#endif
#endif

#define ENGINE_STARTED      "/home/root/engine_started"

#define SHM_BYTES            (4 * 4097 * BUF_CNT)
#define CHUNK_SIZE           (SHM_BYTES / BUF_CNT)
#define PROTOCOL_BUF_BYTES   (128)

#if !USE_POSIX_SEM
#define SEM_FULL_INDEX      0
#define SEM_EMPTY_INDEX     1
#endif

#define PORT_USER_INPUT     (60904)
#define PORT_UPDATE         (60905)

#define MSG_PERMISSION      (0600)

#define TMP_BUF_SIZE        (2048)


#define VERSION_SIZE    (23)
typedef struct
{
    int                 id;
#ifdef __linux__
    key_t               key;
#endif
    uint8_t             *buf;
    uint8_t             rd_index;
    char                *path;
    char                proj_id;    
#if USE_POSIX_SEM
    sem_t               *sem_full;
    sem_t               *sem_empty;
#endif    
}ipc_str;
typedef struct
{
    ipc_str         shm;
    ipc_str         sem;
    ipc_str         q_shm;
    ipc_str         q_sem;    
    int             socket_key;
    int             socket_misc;
    pthread_mutex_t   mutex_recv;
    pthread_mutex_t   mutex_send;
    pthread_mutex_t   mutex_misc;
    pthread_t       t_msg_handle;
    int32_t         msg_ctl;

    struct temp_press   tp;
    uint32_t            fft_rbw;
    sem_t               fft_rbw_trigger;
    struct voltage      sys_vol;
    struct version      sys_ver;
    sem_t               ver_trigger;
    char                buf[TMP_BUF_SIZE];
    sem_t               ui_path_trigger;
    char                serial[20];
    sem_t               serial_trigger;
    struct user_custom  custom;
    sem_t               range_trigger;
    sem_t               cal_trigger;
    ret_data_t          inter_val;
    sem_t               inter_trigger;
    uint32_t            inter_rbw;
    sem_t               inter_rbw_trigger;
    float               field_val;
    ret_data_t          inter_stream;
    sem_t               fft_set_trigger;
    sem_t               interferometer_fft_set_trigger;
    fft_buf_t           fft_set;
    fft_buf_t           interferometer_fft_set;
    uint8_t             charge_status;
    bool                is_rx_running;
    bool                overload_status;
    sem_t               overload_sem;
    mpu_val             accel;
    mpu_val             angle;
    uint8_t             user_key;

    pthread_t           t_misc;
    struct ring_buffer  *misc_rb;
    int8_t              update_progress;
    sem_t               update_progress_sem;
    sem_t               update_log_sem;

    bool                sdcard_det;

    uint32_t            real_deviation;
    sem_t               deviation_sem;

    int8_t              file_record_status;
    sem_t               record_sem;

    uint32_t            sweep_time;
    sem_t               spec_sweep;

    bool                is_usb30_running;

    real_gain_tb        rx_gain;
    sem_t               rx_gain_changed;

    bool                cal_existence;


    sem_t               tx_sem;
    tx_cal              tx_val;

    sem_t               sdcard_sem;

    uint8_t             board_ver;

    sem_t               ctcss_sem;
    sem_t               cdcss_sem;
    ctcss_list_t        ctcss_ret;

    bool                demodu_speaker_stat;

    struct net_info     engine_net_info;

    char                version[VERSION_SIZE + 2];
    sem_t               version_sem;

    uint8_t             tx_open_stat;
    sem_t               tx_open_stat_sem;

    uint8_t             tx_load_process;
    sem_t               tx_load_process_sem;

    uint8_t             tx_send_process;
    sem_t               tx_send_process_sem;

    uint8_t             tx_loaded;
    sem_t               tx_loaded_sem;

    float               audio_wave_process;
    sem_t               audio_wave_process_sem; 

    uint8_t             log_stat;
    sem_t               log_stat_sem;           
}lib_str;

typedef struct 
{
    uint8_t cmd;
    uint16_t len;
}misc_head;

typedef enum
{
    UPDATE_START,
    UPDATE_LOG,
    UPDATE_PROGRESS,
    FILE_RECORD_CTL,
    FILE_RECORD_STATUS,
    KC908_RESERVED_SLOT_1,
    KC908_RESERVED_SLOT_2,
    KC908_RESERVED_SLOT_3,
    TX_CAL_GET,
    RF_RX_SPEC_SWEEP_MODE,
    SYS_SPEC_ZERO_TRIG,
    RF_RX_FFT_TRIGGER,
    SYS_TIME_SET,
    SYS_VOLTAGE_GET,
    SYS_TEMP_PRESS_GET,
    SYS_VERSION,
    SYS_BUZ,
    SYS_LCD_LIGHT,
    SYS_KEY_LIGHT,
    SYS_POWER_OFF,
    SYS_CHARGE_STATUS,
    SYS_OVERLOAD_STATUS,
    SYS_MPU_ACCEL,
    SYS_MPU_ANGLE,
    SYS_USER_KEY,
    SYS_AUDIO_RECORD,
    SYS_SDCARD_DET,
    SYS_SPEC_SWEEP_TIME,
    SYS_USB30_STAT,
    SYS_USB30_LOCAL,
    SYS_RESET,
    SYS_BOARD_VER,
    SYS_SPEAKER_MUTE,
    SYS_XTAL_ADJ,
    SYS_NET_INFO,
    SYS_UPDATE_VERSION,
    SYS_LOG_COPY,
    SYS_LOG_STAT,
    SYS_LOG_CLEAR,
    UI_PATH,
    SERIAL_NUM,
    KC908_RESERVED_SLOT_4,
    FREQ_RANGE,
    RESERVED_DEVICE_SETTING,
    BEEP_WARN,
    USB30_SW,
    RF_RX_UI_WIN,
    RF_RX_UI_FFT_POINT,
    RF_RX_UI_DET_TYPE,
    RF_RX_UI_DET_UNIT,
    RF_RX_UI_SPEED,
    RF_RX_DEMODU_CHAN,
    RF_RX_DEMODU_TRIGGER,
    RF_RX_DEMODU_AUDIO,
    RF_RX_DEMODU_BW,
    RF_RX_DEMODU_TYPE,
    KC908_RX_RESERVED_8,
    KC908_RX_RESERVED_9,
    KC908_RX_RESERVED_10,
    RF_RX_DEMODU_CW_FREQ,
    RF_RX_DEMODU_SOUND_SQL,
    RF_RX_DEMODU_SOUND_NC,
    RF_RX_DEMODU_SOUND_MUTE,    
    RF_RX_DEMODU_AGC,
    RF_RX_DEMODU_AUDIO_HPF,
    RF_RX_SPEAKER_STAT,
    RF_RX_FE_ATT,
    RF_RX_FE_AMP,
    RF_RX_RBW_MANUAL,
    RF_RX_RBW_VALUE,
    RF_RX_LEVEL_TONE,
    RF_RX_FIELD_GET,
    RF_RX_FIELD_DET_TYPE,
    RF_RX_SQUELCH,
    RF_RX_WATERFALL,
    RF_RX_GAIN,
    RF_RX_AUTOGAIN_RANGE,
    RF_RX_CTCSS_LIST,
    RF_RX_CTCSS_TYPE,
    RF_RX_CTCSS_ANALYZE,
    RF_RX_CDCSS_LIST,
    RF_TX_TRIGGER,
    RF_TX_MODE_STAT,
    RF_TX_FILE_OPEN,
    RF_TX_FILE_LOAD_PROCESS,
    RF_TX_FILE_SEND_PROCESS,
    RF_TX_FILE_LOAD_FINISHED,
    RF_TX_FILE_DATA_REVERSE,
    RF_INTER_TRIGGER,
    RF_INTER_REFERENCE,
    RF_INTER_GREP,
    RF_INTER_AVG_CNT,
    RF_INTER_TRIG_LEV,
    RF_INTER_MODE,
    RF_INTER_RBW_MODE,
    RF_INTER_RBW_VALUE,
    RF_INTER_SWEEP_TRIGGER,  
    RF_INTER_STREAM_DATA,
    RF_INTER_FFT_SET,
    RF_SOURCE_VAL,
    RF_DEMO_DDS_OFFSET,    
    AUDIO_VOLUME,
    AUDIO_BW,
    AUDIO_DEVICE,
    AUDIO_RECORD_CHANNEL,
    AUDIO_WAVE_PLAY,
    AUDIO_WAVE_OFFSET,
    AUDIO_WAVE_PROCESS,
    CB_EXT_AMP,
    CAL_STATUS_REPLY,
    KC908_RESERVED_SLOT_5,
    CAL_TX_FREQ_RES,
    KC908_RESERVED_SLOT_6,
    CAL_EXISTENCE,
    CAL_CABLE,

    RF_RX_SWEEP,
    RF_TX_SWEEP,        
}misc_cmd_enum;

static lib_str lib;

static int mutex_lock_timeout(pthread_mutex_t *mutex, long timeout_ms)
{
    struct timespec timeout;

    clock_gettime(CLOCK_REALTIME, &timeout);
    timeout.tv_nsec += timeout_ms * 1000000;
    if(timeout.tv_nsec > 999999999)
    {
        timeout.tv_nsec -= 999999999;
        timeout.tv_sec += 1;
    }

    int ret = pthread_mutex_timedlock(mutex, &timeout);
    if(ret)
    {
        perror("=====> pthread_mutex_timedlock failed:");
    }

    return ret;
}
static void engine_misc_send(uint8_t cmd, uint8_t *buf, uint16_t len)
{
    if(mutex_lock_timeout(&lib.mutex_misc, 50))
    {
        return;
    }    
    misc_head head = 
    {
        .cmd = cmd,
        .len = len
    };

    if(send(lib.socket_misc, &head, sizeof(misc_head), MSG_NOSIGNAL) == -1)
    {
        if((errno == EPIPE) || (errno == ENOTCONN))
        {
            DEBUG("misc socket has been closed by client!\n");
        }
        else
        {
            perror("socket user input fault:");
            assert(0);
        }
        
    }

    if(buf)
    {
        if(send(lib.socket_misc, buf, len, MSG_NOSIGNAL) == -1)
        {
            if((errno == EPIPE) || (errno == ENOTCONN))
            {
                DEBUG("misc socket has been closed by client!\n");
            }
            else
            {
                perror("socket user input fault:");
                assert(0);
            }
            
        }
    }
    if(pthread_mutex_unlock(&lib.mutex_misc))
    {
        perror("can't release mutex:");
    }    
}
static void *engine_misc_handle(void *parameter)
{
    int ret = 0;
    uint8_t temp_buf[TMP_BUF_SIZE];
    misc_head head;

    enum
    {
        S_GET_HEAD,
        S_GET_CONTENTS,
    }misc_status;

    misc_status = S_GET_HEAD;

    while(1)
    {
        ret = recv(lib.socket_misc, temp_buf, sizeof(temp_buf), 0);

        rb.write(lib.misc_rb, ret, temp_buf);
        if(ret > 0)
        {
            while(1)
            {
                if(misc_status == S_GET_HEAD)
                {
                    if(rb.read(lib.misc_rb, sizeof(misc_head), (uint8_t *)&head) == true)
                    {
                        misc_status = S_GET_CONTENTS;
                        assert(head.len <= TMP_BUF_SIZE);
                    }
                    else
                    {
                        break;
                    }
                    
                }
                else
                {
                    if(rb.read(lib.misc_rb, head.len, temp_buf) == true)
                    {
                        misc_status = S_GET_HEAD;
                        switch(head.cmd)
                        {
                            case UPDATE_LOG:
                            {
                                memcpy(lib.buf, temp_buf, head.len);
                                sem_post(&lib.update_log_sem);
                            }break;
                            case UPDATE_PROGRESS:
                            {
                                lib.update_progress = (int8_t)temp_buf[0];
                                sem_post(&lib.update_progress_sem);
                            }break;
                            case FILE_RECORD_STATUS:
                            {
                                lib.file_record_status = (int8_t)temp_buf[0];
                                sem_post(&lib.record_sem);
                            }break;


                            case TX_CAL_GET:
                            {
                                lib.tx_val = *(tx_cal *)temp_buf;
                                sem_post(&lib.tx_sem);
                            }break;
                            case SYS_SDCARD_DET:
                            {
                                lib.sdcard_det = (bool)temp_buf[0];
                                sem_post(&lib.sdcard_sem);
                            }break;
                            case SYS_TEMP_PRESS_GET:
                            {
                                lib.tp = *(struct temp_press *)temp_buf;
                            }break;
                            case RF_RX_RBW_VALUE:
                            {
                                fft_rbw_t bw  = *(fft_rbw_t *)temp_buf;

                                lib.fft_rbw = bw.val;
                                sem_post(&lib.fft_rbw_trigger);
                            }break;
                            case SYS_VOLTAGE_GET:
                            {
                                lib.sys_vol = *(struct voltage *)temp_buf;
                            }break;
                            case SYS_VERSION:
                            {
                                lib.sys_ver = *(struct version *)temp_buf;
                                sem_post(&lib.ver_trigger);
                            }break;
                            case SYS_LOG_STAT: {
                                lib.log_stat = temp_buf[0];
                                sem_post(&lib.log_stat_sem);
                            }break;
                            case SYS_BOARD_VER:
                            {
                                lib.board_ver = temp_buf[0];
                            }break;
                            case UI_PATH:
                            {   
                                memcpy(lib.buf, temp_buf, 100);
                                sem_post(&lib.ui_path_trigger);
                            }break;
                            case SERIAL_NUM:
                            {
                                memcpy(lib.serial, temp_buf, sizeof(lib.serial));
                                sem_post(&lib.serial_trigger);
                            }break;
                            case FREQ_RANGE:
                            {
                                lib.custom = *(struct user_custom *)temp_buf;
                                sem_post(&lib.range_trigger);
                            }break;
                            case CAL_STATUS_REPLY:
                            {
                                memcpy(lib.buf, temp_buf, 200);
                                sem_post(&lib.cal_trigger); 
                            }break;
                            case RF_RX_UI_SPEED:
                            {
                                lib.sweep_time = *(uint32_t *)temp_buf;
                                sem_post(&lib.spec_sweep); 
                            }break;
                            case RF_RX_SWEEP:
                            {
                                lib.fft_set = *(fft_buf_t *)temp_buf;
                                sem_post(&lib.fft_set_trigger); 
                            }break;
                            case RF_INTER_GREP:
                            {
                                lib.inter_val = *(ret_data_t *)temp_buf;
                                sem_post(&lib.inter_trigger);
                            }break;
                            case RF_INTER_RBW_VALUE:
                            {
                                lib.inter_rbw = *(uint32_t *)temp_buf;
                                sem_post(&lib.inter_rbw_trigger);
                            }break;
                            case RF_RX_FIELD_GET:
                            {
                                lib.field_val = *(float *)temp_buf;
                            }break;
                            case RF_INTER_STREAM_DATA:
                            {
                                lib.inter_stream = *(ret_data_t *)temp_buf;
                            }break;
                            case SYS_CHARGE_STATUS:
                            {
                                lib.charge_status = *(uint8_t *)temp_buf;
                            }break;
                            case SYS_OVERLOAD_STATUS:
                            {
                                lib.overload_status = *(uint8_t *)temp_buf;
                                sem_post(&lib.overload_sem);
                            }break;
                            case RF_INTER_FFT_SET:
                            {
                                lib.interferometer_fft_set = *(fft_buf_t *)temp_buf;
                                sem_post(&lib.interferometer_fft_set_trigger);
                            }break;
                            case RF_RX_CTCSS_LIST:
                            {
                                lib.ctcss_ret = *(ctcss_list_t *)temp_buf;
                                sem_post(&lib.ctcss_sem);
                            }break;
                            case RF_RX_CDCSS_LIST:
                            {
                                lib.ctcss_ret = *(ctcss_list_t *)temp_buf;
                                sem_post(&lib.cdcss_sem);
                            }break;                            
                            case SYS_MPU_ACCEL:
                            {
                                lib.accel = *(mpu_val *)temp_buf;
                            }break;
                            case SYS_MPU_ANGLE:
                            {
                                lib.angle = *(mpu_val *)temp_buf;
                            }break;
                            case SYS_USER_KEY:
                            {
                                lib.user_key = *(uint8_t *)temp_buf;
                            }break;
                            case RF_SOURCE_VAL:
                            {
                                lib.real_deviation = *(uint32_t *)temp_buf;
                                sem_post(&lib.deviation_sem);
                            }break;
                            case SYS_SPEC_SWEEP_TIME:
                            {
                                lib.sweep_time = *(uint32_t *)temp_buf;
                                sem_post(&lib.spec_sweep); 
                            }break;
                            case SYS_USB30_STAT:
                            {
                                lib.is_usb30_running = temp_buf[0];
                            }break;
                            case RF_RX_GAIN:
                            {
                                lib.rx_gain = *(real_gain_tb *)temp_buf;
                                sem_post(&lib.rx_gain_changed);
                            }break;
                            case CAL_EXISTENCE:
                            {   
                                lib.cal_existence = temp_buf[0];
                            }break;
                            case RF_RX_SPEAKER_STAT:
                            {
                                lib.demodu_speaker_stat = temp_buf[0];
                            }break;
                            case SYS_NET_INFO:
                            {
                                memcpy(&lib.engine_net_info, temp_buf, sizeof(lib.engine_net_info));
                            }break;
                            case SYS_UPDATE_VERSION:
                            {
                                memcpy(&lib.version, temp_buf, sizeof(lib.version));
                                sem_post(&lib.version_sem);
                            }break;
                            case RF_TX_FILE_OPEN: {
                                lib.tx_open_stat = temp_buf[0];
                                sem_post(&lib.tx_open_stat_sem);
                            }break;
                            case RF_TX_FILE_LOAD_PROCESS: {
                                lib.tx_load_process = temp_buf[0];
                                sem_post(&lib.tx_load_process_sem);
                            }break;
                            case RF_TX_FILE_SEND_PROCESS: {
                                lib.tx_send_process = temp_buf[0];
                                sem_post(&lib.tx_send_process_sem);
                            }break;
                            case RF_TX_FILE_LOAD_FINISHED: {
                                lib.tx_loaded = temp_buf[0];
                                sem_post(&lib.tx_loaded_sem);
                            }break;
                            case AUDIO_WAVE_PROCESS: {
                                lib.audio_wave_process = *((float*)temp_buf);
                                sem_post(&lib.audio_wave_process_sem);
                            }break;                                                        
                            default:
                            {
                                printf("unkonwn misc cmd.\n");
                                assert(0);
                            }
                        }
                    }
                    else
                    {
                        break;
                    }
                }
            }
        }
        else if(ret == 0)
        {
            printf("misc socket has been closed by server.\n");
            rb.flush(lib.misc_rb, lib.misc_rb->size, NULL);

            break;
        }
        else
        {
            perror("misc socket fault:");
            assert(0);
        }
    }
    return (void *)0;
}

static void engine_waiting_for_server(void)
{
    struct stat st ;

    while(stat(ENGINE_STARTED, &st) == -1)
    {
        // TRACE("waiting for server...\n");
        usleep(10000);
    }
}
static void engine_connect_2_server(int *fd, uint16_t port)
{
    int ret = 0;

    struct sockaddr_un socket_addr;

    memset(&socket_addr, 0, sizeof(socket_addr));

    socket_addr.sun_family = AF_UNIX;
    strcpy(socket_addr.sun_path, port == PORT_USER_INPUT ? "user_input" : "misc_ctl");

    *fd = socket(socket_addr.sun_family, SOCK_STREAM, 0);
    assert(*fd > 0);

    ret = connect(*fd, (const struct sockaddr *)&socket_addr, sizeof(socket_addr));
    assert(ret == 0);
}
#if USE_POSIX_SEM
bool engine_connect_sem_shm(ipc_str *sem, ipc_str *shm, bool is_quick)
#else
bool engine_connect_sem_shm(ipc_str *sem, ipc_str *shm)
#endif
{
    int ret = true;
    /**
     * connect to semaphore
     */
    #if USE_POSIX_SEM
    const char *full_name = is_quick ? "/qmem_sem_full" : "/mem_sem_full";
    const char *empty_name = is_quick ? "/qmem_sem_empty" : "/mem_sem_empty";

    if((sem->sem_full = sem_open(full_name, 0)) == SEM_FAILED)
	{
		perror("Can not open sem");
		goto quick_out;
	}
	if((sem->sem_empty = sem_open(empty_name, 0)) == SEM_FAILED)
	{
		perror("Can not open sem");
		goto quick_out;
	}
    #else
    if((sem->key = ftok(sem->path, sem->proj_id)) == -1)
    {
        perror("Can not create semaphore key!");
        goto quick_out;
    }
    TRACE("semaphore key = %d\n", sem->key);
    if((sem->id = semget(sem->key, 2, S_IRUSR | S_IWUSR)) == -1)
    {
        perror("Can not get semaphore id!");
        goto quick_out;
    }
    TRACE("semaphore id = %d\n", sem->id);
    #endif
    /**
     * connect to share memory
     */
    if((shm->key = ftok(shm->path, shm->proj_id)) == -1)
    {
        perror("Can not create share memory key!");
        goto quick_out;
    }
    TRACE("share memory key = %d\n", shm->key);
    if((shm->id = shmget(shm->key, SHM_BYTES, S_IRUSR | S_IWUSR)) == -1)
    {
        perror("Can not get share memory id!");
        goto quick_out;
    }
    TRACE("share memory id = %d\n", shm->id);
    if((shm->buf = shmat(shm->id, 0, 0)) == (void *)-1)
    {
        perror("Can not map share memory!");
        goto quick_out;
    }
    TRACE("share memory mapped to virtual addr = %p\n", shm->buf);

quick_out:
    return ret;
}
bool engine_connect(void)
{
    int ret = 0;
#ifdef __linux__
    if(pthread_mutex_init(&lib.mutex_recv, NULL) != 0)
    {
        perror("mutex init failed!\n");
        goto quick_out;
    }
    if(pthread_mutex_init(&lib.mutex_send, NULL) != 0)
    {
        perror("mutex init failed!\n");
        goto quick_out;
    }
    if(pthread_mutex_init(&lib.mutex_misc, NULL) != 0)
    {
        perror("mutex init failed!\n");
        goto quick_out;
    }               
    lib.shm.path = SHM_KEY_PATH;
    lib.shm.proj_id = SHM_PROJ_ID;
#if !USE_POSIX_SEM    
    lib.sem.path = SEM_KEY_PATH;
    lib.sem.proj_id = SEM_PROJ_ID;
#endif    

    lib.q_shm.path = Q_SHM_KEY_PATH;
    lib.q_shm.proj_id = Q_SHM_PROJ_ID;
#if !USE_POSIX_SEM     
    lib.q_sem.path = Q_SEM_KEY_PATH;
    lib.q_sem.proj_id = Q_SEM_PROJ_ID;   
#endif     
    lib.cal_existence = true;

    rb_strinit();
#if USE_POSIX_SEM
    engine_connect_sem_shm(&lib.sem, &lib.shm, false);
    engine_connect_sem_shm(&lib.q_sem, &lib.q_shm, true);    
#else
    engine_connect_sem_shm(&lib.sem, &lib.shm);
    engine_connect_sem_shm(&lib.q_sem, &lib.q_shm);
#endif
    /**
     * connect to socket
     */
    engine_connect_2_server(&lib.socket_key, PORT_USER_INPUT);

    lib.misc_rb = rb.create(TMP_BUF_SIZE);
    engine_connect_2_server(&lib.socket_misc, PORT_UPDATE);

    pthread_create(&lib.t_misc, NULL, engine_misc_handle, NULL);
    pthread_detach(lib.t_misc);

    lib.msg_ctl = msgget(IPC_PRIVATE,IPC_CREAT | IPC_EXCL | MSG_PERMISSION);

    struct msqid_ds ds;
    msgctl(lib.msg_ctl, IPC_STAT, &ds);
    ds.msg_qbytes = 65536;
    msgctl(lib.msg_ctl, IPC_SET, &ds);
        
    sem_init(&lib.fft_rbw_trigger, 0, 0);
    sem_init(&lib.ver_trigger, 0, 0);
    sem_init(&lib.ui_path_trigger, 0, 0);
    sem_init(&lib.serial_trigger, 0, 0);
    sem_init(&lib.range_trigger, 0, 0);
    sem_init(&lib.cal_trigger, 0, 0);
    sem_init(&lib.inter_trigger, 0, 0);
    sem_init(&lib.inter_rbw_trigger, 0, 0);
    sem_init(&lib.fft_set_trigger, 0, 0);
    sem_init(&lib.interferometer_fft_set_trigger, 0, 0);
    sem_init(&lib.update_progress_sem, 0, 0);
    sem_init(&lib.update_log_sem, 0, 0);
    sem_init(&lib.deviation_sem, 0, 0);
    sem_init(&lib.record_sem, 0, 0);
    sem_init(&lib.spec_sweep, 0, 0);
    sem_init(&lib.rx_gain_changed, 0, 0);
    sem_init(&lib.tx_sem, 0, 0);
    sem_init(&lib.sdcard_sem, 0, 0);
    sem_init(&lib.ctcss_sem, 0, 0);
    sem_init(&lib.cdcss_sem, 0, 0);
    sem_init(&lib.overload_sem, 0, 0);
    sem_init(&lib.version_sem, 0, 0);
    sem_init(&lib.tx_open_stat_sem, 0, 0);
    sem_init(&lib.tx_load_process_sem, 0, 0);
    sem_init(&lib.tx_send_process_sem, 0, 0);
    sem_init(&lib.tx_loaded_sem, 0, 0);
    sem_init(&lib.audio_wave_process_sem, 0, 0);
    sem_init(&lib.log_stat_sem, 0, 0);
    
    engine_lib.board_version();
quick_out:
    if(ret == -1)
    {
        return false;
    }
#endif

    return true;
}
static bool engine_log_get(uint8_t *buf, uint32_t size)
{
    sem_wait(&lib.update_log_sem);

    memcpy(buf, lib.buf, size > TMP_BUF_SIZE ? TMP_BUF_SIZE : size);
}
static bool engine_time_set(struct tm *time)
{
    bool ret = true;

    time_t time_epoch = mktime(time);

    if(time_epoch != -1)
    {
        engine_misc_send(SYS_TIME_SET, (uint8_t *)&time_epoch, sizeof(time_t));
    }
    else
    {
        ret = false;
    }

    return ret;
}
static bool engine_voltage_get(struct voltage *vol)
{
    bool ret = true;

    *vol = lib.sys_vol;
    engine_misc_send(SYS_VOLTAGE_GET, NULL, 0);
    

    return ret;
}
static bool engine_key_get(struct user_input *input)
{
    int ret = 0;

#ifdef __linux__
    ret = recv(lib.socket_key, input, sizeof(struct user_input), 0);
    if(ret == 0)
    {
        TRACE("key socket has been closed by server!\n");
        assert(0);
    }
    else if(ret < 0)
    {
        perror("key socket fault:");
        assert(0);
    }
#endif
    return ret;
}
static bool engine_temp_press_get(struct temp_press *tp)
{
    bool ret = true;

    engine_misc_send(SYS_TEMP_PRESS_GET, (uint8_t * )tp, sizeof(struct temp_press));
    *tp = lib.tp;
    
    return ret;
}
static bool engine_version_get(struct version *ver)
{
    bool ret = true;

    engine_misc_send(SYS_VERSION, NULL, 0);
    sem_wait(&lib.ver_trigger);

    *ver = lib.sys_ver;

    return ret;
}
static bool engine_update_set(char *buf, uint8_t size)
{
    engine_misc_send(UPDATE_START, (uint8_t *)buf, size);

    return true;
}
static void engine_file_record_ctl(file_record_t *record)
{
    engine_misc_send(FILE_RECORD_CTL, (uint8_t *)record, sizeof(file_record_t)); 
}
static int8_t engine_file_record_status(void)
{
    engine_misc_send(FILE_RECORD_STATUS, NULL, 0);

    sem_wait(&lib.record_sem);

    return lib.file_record_status;
}
static void engine_reset(void)
{
    engine_misc_send(SYS_RESET, NULL, 0);
}
static int engine_shm_get(uint8_t *buf, uint32_t size, bool is_block,
    ipc_str *sem, ipc_str *shm)
{
    int ret = 0;
    if(lib.is_rx_running == false)
    {
        usleep(10000);
        ret = -1;
        goto quick_out;
    }
#if USE_POSIX_SEM
    if(is_block)
    {
        if((ret = sem_wait(sem->sem_full)) == -1)
		{
			perror("Waitting semaphore failed!");
			goto quick_out;
		}
    }
    else
    {
        if((ret = sem_trywait(sem->sem_full)) == -1)
        {
            goto quick_out;
        }
    }
    
#else    
    struct sembuf semops;
    semops.sem_flg = is_block ? 0 : IPC_NOWAIT;

    //getting an full flag
    semops.sem_num = SEM_FULL_INDEX;
    semops.sem_op = -1;
    if((ret = semop(sem->id, &semops, 1)) == -1)
    {
        // perror("Can not getting a full flag!");
        ret = -1;
        goto quick_out;
    }
#endif    
    //fill buffer
    uint8_t *str_buf = shm->buf + (uint32_t)shm->rd_index * CHUNK_SIZE;
    uint32_t copy_size = size;
    if(copy_size > CHUNK_SIZE)
    {
        copy_size = CHUNK_SIZE;
        TRACE("read size -> %d is larger than chunk size -> %d\n", size, CHUNK_SIZE);
    }
    memcpy(buf, str_buf, copy_size);
    if(++shm->rd_index >= BUF_CNT)
    {
        shm->rd_index = 0;
    }
#if USE_POSIX_SEM
    if((ret = sem_post(sem->sem_empty)) == -1)
    {
        perror("release semaphore failed!");
        goto quick_out;
    }
#else    
    //release an empty flag
    semops.sem_num = SEM_EMPTY_INDEX;
    semops.sem_op = 1;
    if((ret = semop(sem->id, &semops, 1)) == -1)
    {
        perror("release empty semaphore failed!");
        goto quick_out;
    }
#endif    
quick_out:
    return ret;
}
static void engine_shm_clear(ipc_str *sem, ipc_str *shm)
{
    while(!sem_trywait(sem->sem_full))
    {
        if(++shm->rd_index >= BUF_CNT)
        {
            shm->rd_index = 0;
        }
        sem_post(sem->sem_empty);
    }
}
static int engine_shm_get_normal(uint8_t *buf, uint32_t size, bool is_block)
{
    return engine_shm_get(buf, size, is_block, &lib.sem, &lib.shm);
}
static int engine_shm_get_fast(uint8_t *buf, uint32_t size, bool is_block)
{
    return engine_shm_get(buf, size, is_block, &lib.q_sem, &lib.q_shm);
}
static void engine_process_get(int8_t *status)
{
    sem_wait(&lib.update_progress_sem);
    *status = lib.update_progress;
}
static void engine_rx_field_val(float *val)
{
    *val = lib.field_val;

    engine_misc_send(RF_RX_FIELD_GET, NULL, 0);
}
static void engine_buz(bool is_on)
{
    engine_misc_send(SYS_BUZ, (uint8_t *)&is_on, sizeof(bool));
}
static void engine_lcd_light(uint8_t light)
{
    engine_misc_send(SYS_LCD_LIGHT, (uint8_t *)&light, sizeof(uint8_t));
}
static void engine_rx_ui_win(engine_window_type type)
{
    engine_misc_send(RF_RX_UI_WIN, (uint8_t *)&type, sizeof(engine_window_type));
}
static void engine_rx_ui_fft_point(uint16_t point)
{
    engine_misc_send(RF_RX_UI_FFT_POINT, (uint8_t *)&point, sizeof(uint16_t));
}
static void engine_rx_ui_det_type(engine_detector_type type)
{
    engine_misc_send(RF_RX_UI_DET_TYPE, (uint8_t *)&type, sizeof(engine_detector_type));
}
static void engine_rx_field_det_type(engine_detector_type type)
{
    engine_misc_send(RF_RX_FIELD_DET_TYPE, (uint8_t *)&type, sizeof(engine_detector_type));
}
static void engine_rx_ui_det_unit(bool b_islinear)
{
    engine_misc_send(RF_RX_UI_DET_UNIT, (uint8_t *)&b_islinear, sizeof(bool));
}
static void engine_rx_ui_fft_trigger(const fft_trigger *val)
{
    lib.is_rx_running = val->is_start;
    if(lib.is_rx_running)
    {
        engine_shm_clear(&lib.q_sem, &lib.q_shm);
        engine_shm_clear(&lib.sem, &lib.shm);
    }

    engine_misc_send(RF_RX_FFT_TRIGGER, (uint8_t *)val, sizeof(fft_trigger));
}
static void engine_rx_demodu_chan(demodu_chan chan)
{
    engine_misc_send(RF_RX_DEMODU_CHAN, (uint8_t *)&chan, sizeof(demodu_chan));
}
static void engine_rx_demodu_type(demoTypeEnum demo)
{
    engine_misc_send(RF_RX_DEMODU_TYPE, (uint8_t *)&demo, sizeof(demoTypeEnum));
}
static void engine_rx_demodu_trigger(bool is_start)
{
    engine_misc_send(RF_RX_DEMODU_TRIGGER, (uint8_t *)&is_start, sizeof(bool));
}

static void engine_rx_demodu_audio(audio_attach audio)
{
    engine_misc_send(RF_RX_DEMODU_AUDIO, (uint8_t *)&audio, sizeof(audio_attach));   
}
static void engine_ui_path_get(char *buf)
{
    engine_misc_send(UI_PATH, NULL, 0);
    sem_wait(&lib.ui_path_trigger); 
    memcpy(buf, lib.buf, strlen(lib.buf) + 1);
}
static void engine_ui_serial(char *serial)
{
    engine_misc_send(SERIAL_NUM, NULL, 0); 
    sem_wait(&lib.serial_trigger); 

    strncpy(serial, lib.serial, sizeof(lib.serial));
}
static void engine_sys_freq_range(struct user_custom *custom)
{
    engine_misc_send(FREQ_RANGE, NULL, 0);
    sem_wait(&lib.range_trigger); 

    *custom = lib.custom;
}
static void engine_beep_warn(int warn)
{
    engine_misc_send(BEEP_WARN, (uint8_t *)&warn, sizeof(int));   
}


static void engine_source_cal(cal_cmd *cmd, uint8_t *buf)
{
    engine_misc_send(CAL_TX_FREQ_RES, (uint8_t *)cmd, sizeof(cal_cmd));

    sem_wait(&lib.cal_trigger);  
    memcpy(buf, lib.buf, strlen(lib.buf) + 1);    
}
static uint32_t engine_rx_ui_speed(float speed)
{
    engine_misc_send(RF_RX_UI_SPEED, (uint8_t *)&speed, sizeof(float)); 

    sem_wait(&lib.spec_sweep);  

    return lib.sweep_time;
}
static void engine_rx_fe_att(gain_t *att)
{
    engine_misc_send(RF_RX_FE_ATT, (uint8_t *)att, sizeof(gain_t));   
}
static void engine_rx_fe_amp(gain_t *gain)
{
    engine_misc_send(RF_RX_FE_AMP, (uint8_t *)gain, sizeof(gain_t));
}
static void engine_tx_control(bool is_start)
{
    engine_misc_send(RF_TX_TRIGGER, (uint8_t *)&is_start, sizeof(bool));
}
static void engine_rx_rbw_manual(bool set)
{
    engine_misc_send(RF_RX_RBW_MANUAL, (uint8_t *)&set, sizeof(bool));
}
static void engine_rx_rbw_val(fft_rbw_t *rbw)
{
    engine_misc_send(RF_RX_RBW_VALUE, rbw, sizeof(fft_rbw_t));
    sem_wait(&lib.fft_rbw_trigger);

    rbw->val = lib.fft_rbw;
}
static uint32_t engine_rx_demodu_bw(demode_bw bw)
{
    engine_misc_send(RF_RX_DEMODU_BW, (uint8_t *)&bw, sizeof(demode_bw));
    
    return 0;
}
static void engine_audio_volume(uint8_t vol)
{
    engine_misc_send(AUDIO_VOLUME, (uint8_t *)&vol, sizeof(uint8_t));
}
static uint32_t engine_audio_bw(uint32_t bw)
{
    engine_misc_send(AUDIO_BW, (uint8_t *)&bw, sizeof(uint32_t));

    return 0;
}
static void engine_rx_level_tone(float val)
{
    engine_misc_send(RF_RX_LEVEL_TONE, (uint8_t *)&val, sizeof(float));
}
static void engine_audio_device(uint8_t device)
{
    engine_misc_send(AUDIO_DEVICE, (uint8_t *)&device, sizeof(uint8_t));
}
static void engine_audio_record_channel(bool is_hand)
{
    engine_misc_send(AUDIO_RECORD_CHANNEL, (uint8_t *)&is_hand, sizeof(bool));
}
static void engine_interferometer_trigger(bool is_start)
{
    lib.is_rx_running = is_start;

    engine_misc_send(RF_INTER_TRIGGER, (uint8_t *)&is_start, sizeof(bool));
}
static void engine_interferometer_ref_set(bool is_chan1)
{
    engine_misc_send(RF_INTER_REFERENCE, (uint8_t *)&is_chan1, sizeof(bool));
}


static fft_buf_t engine_rx_sweep_ctl(fe_sweep_user_t *rx)
{
    static fe_sweep_user_t hist_sweep = {0};
    bool reset_sweep = true;

    if((lib.is_rx_running == true) && 
    (memcmp(&hist_sweep, rx, sizeof(fe_sweep_user_t)) == 0))
    {
        reset_sweep = false;
    }
    hist_sweep = *rx;

    if(reset_sweep == true)
    {
        engine_misc_send(RF_RX_SWEEP, (uint8_t *)rx, sizeof(fe_sweep_user_t));
        sem_wait(&lib.fft_set_trigger);
    }

    return lib.fft_set;
}
static void engine_tx_sweep_ctl(fe_sweep_user_t *tx)
{
    engine_misc_send(RF_TX_SWEEP, (uint8_t *)tx, sizeof(fe_sweep_user_t));    
}
static void engine_interferometer_avg_cnt(uint16_t cnt)
{
    engine_misc_send(RF_INTER_AVG_CNT, (uint8_t *)&cnt, sizeof(uint16_t));    
}
static void engine_interferometer_trigger_lev(float lev)
{
    engine_misc_send(RF_INTER_TRIG_LEV, (uint8_t *)&lev, sizeof(float));   
}
static void engine_interferometer_mode_set(bool is_single)
{
    engine_misc_send(RF_INTER_MODE, (uint8_t *)&is_single, sizeof(bool));   
}
static bool engine_interferometer_ref_data(ret_data_t *ret)
{
    *ret = lib.inter_stream;

    engine_misc_send(RF_INTER_STREAM_DATA, NULL, 0);

    return true;
}
static bool engine_interferometer_fft_grep(uint16_t grep_index, ret_data_t *ret)
{
    engine_misc_send(RF_INTER_GREP, (uint8_t *)&grep_index, sizeof(uint16_t)); 

    sem_wait(&lib.inter_trigger);
    *ret = lib.inter_val;
    
    return true;
}
static void engine_interferometer_rbw_mode(bool manual)
{
    engine_misc_send(RF_INTER_RBW_MODE, (uint8_t *)&manual, sizeof(bool)); 
}
static uint32_t engine_interferometer_rbw_value(uint32_t val)
{
    engine_misc_send(RF_INTER_RBW_VALUE, (uint8_t *)&val, sizeof(uint32_t)); 
    sem_wait(&lib.inter_rbw_trigger);

    return lib.inter_rbw;
}
static void engine_interferometer_sweep_trigger(int_trigger_t *trigger)
{
    engine_misc_send(RF_INTER_SWEEP_TRIGGER, (uint8_t *)trigger, sizeof(int_trigger_t)); 
}
static void engine_rx_squelch(squelch *par)
{
    engine_misc_send(RF_RX_SQUELCH, (uint8_t *)par, sizeof(squelch));    
}
static void engine_rx_demodu_cw_freq(float freq)
{
    engine_misc_send(RF_RX_DEMODU_CW_FREQ, (uint8_t *)&freq, sizeof(float));   
}
static void engine_rx_demodu_sound_sql(bool is_sql)
{
    engine_misc_send(RF_RX_DEMODU_SOUND_SQL, (uint8_t *)&is_sql, sizeof(bool));      
}
static void engine_rx_demodu_agc(uint8_t agc_level)
{
    engine_misc_send(RF_RX_DEMODU_AGC, &agc_level, sizeof(uint8_t));      
}
static void engine_key_light(uint8_t light)
{
    engine_misc_send(SYS_KEY_LIGHT, (uint8_t *)&light, sizeof(uint8_t));      
}
static void engine_power_off(void)
{
    engine_misc_send(SYS_POWER_OFF, NULL, 0);  
}

static bool engine_is_charging(void)
{
    engine_misc_send(SYS_CHARGE_STATUS, NULL, 0);

    return  lib.charge_status; 
}
static bool engine_overload_status(void)
{
    engine_misc_send(SYS_OVERLOAD_STATUS, NULL, 0); 

    sem_wait(&lib.overload_sem);
    return  lib.overload_status; 
}

static void engine_waterfall_sw(bool is_on)
{
    engine_misc_send(RF_RX_WATERFALL, (uint8_t *)&is_on, sizeof(bool)); 
}
static void engine_rx_demodu_nc(bool is_on)
{
    engine_misc_send(RF_RX_DEMODU_SOUND_NC, (uint8_t *)&is_on, sizeof(bool)); 
}
static void engine_sound_mute(bool is_on)
{
    engine_misc_send(RF_RX_DEMODU_SOUND_MUTE, (uint8_t *)&is_on, sizeof(bool)); 
}
static fft_buf_t enigne_interferometer_fft_set(void)
{
    engine_misc_send(RF_INTER_FFT_SET, NULL, 0);
    sem_wait(&lib.interferometer_fft_set_trigger);

    return lib.interferometer_fft_set;
}
static mpu_val engine_mpu_accel_value(void)
{
    engine_misc_send(SYS_MPU_ACCEL, NULL, 0);

    return lib.accel;
}
static mpu_val engine_mpu_angle_value(void)
{
    engine_misc_send(SYS_MPU_ANGLE, NULL, 0);

    return lib.angle;
}
static uint8_t engine_user_key(void)
{
    engine_misc_send(SYS_USER_KEY, NULL, 0); 

    return lib.user_key;
}
static bool engine_sdcard_det(void)
{
    engine_misc_send(SYS_SDCARD_DET, NULL, 0);
    sem_wait(&lib.sdcard_sem); 

    return lib.sdcard_det;
}
static void engine_record_op(uint8_t op)
{
    engine_misc_send(SYS_AUDIO_RECORD, (uint8_t *)&op, sizeof(uint8_t));
}
static uint32_t engine_rf_source(rf_source_val *val)
{
    engine_misc_send(RF_SOURCE_VAL, (uint8_t *)val, sizeof(rf_source_val));

    sem_wait(&lib.deviation_sem);

    return lib.real_deviation;
}
static uint32_t engine_sweep_time(void)
{
    engine_misc_send(SYS_SPEC_SWEEP_TIME, NULL, 0);

    sem_wait(&lib.spec_sweep); 

    return lib.sweep_time;
}
static bool engine_usb30_stat(void)
{
    engine_misc_send(SYS_USB30_STAT, NULL, 0);

    return lib.is_usb30_running;
}
static void engine_usb30_local(void)
{
    engine_misc_send(SYS_USB30_LOCAL, NULL, 0);
}
static void engine_rx_gain_get(real_gain_tb *gain)
{
    engine_misc_send(RF_RX_GAIN, NULL, 0);

    sem_wait(&lib.rx_gain_changed);

    *gain = lib.rx_gain;
}
static void engine_rx_gain_range(uint8_t range)
{
    engine_misc_send(RF_RX_AUTOGAIN_RANGE, &range, sizeof(uint8_t));
}

static void engine_ext_amp(bool is_on)
{
    engine_misc_send(CB_EXT_AMP, (uint8_t *)&is_on, sizeof(bool)); 
}
static void engine_usb3_sw(bool is_on)
{
    engine_misc_send(USB30_SW, (uint8_t *)&is_on, sizeof(bool));
}
static bool engine_cal_existence(void)
{
    engine_misc_send(CAL_EXISTENCE, NULL, 0);

    return lib.cal_existence;
}



static void engine_tx_cal_get(tx_cal *cal, const tx_lev *lev)
{
    engine_misc_send(TX_CAL_GET, lev, sizeof(tx_lev));

    sem_wait(&lib.tx_sem);

    *cal = lib.tx_val;
}
static void engine_spec_sweep_mode(bool is_zerospan)
{
    engine_misc_send(RF_RX_SPEC_SWEEP_MODE, (uint8_t *)&is_zerospan, sizeof(bool)); 
}
static void engine_spec_zero_trig(const trig_t *trig)
{
    engine_misc_send(SYS_SPEC_ZERO_TRIG, (uint8_t *)trig, sizeof(trig_t)); 
}
static bool engine_board_version(void)
{
    engine_misc_send(SYS_BOARD_VER, NULL, 0);

    return lib.board_ver;
}
static void engine_demo_dds_offset(int32_t offset)
{
    engine_misc_send(RF_DEMO_DDS_OFFSET, (uint8_t *)&offset, sizeof(offset));
}
static void engine_speaker_mute(bool mute)
{
    engine_misc_send(SYS_SPEAKER_MUTE, (uint8_t *)&mute, 1);
}
static void engine_xtal_adj(int16_t offset)
{
    engine_misc_send(SYS_XTAL_ADJ, (uint8_t *)&offset, sizeof(offset));
}
static void engine_ctcss_list(ctcss_list_t *list)
{
    engine_misc_send(RF_RX_CTCSS_LIST, NULL, 0);
    sem_wait(&lib.ctcss_sem);

    *list = lib.ctcss_ret;
}
static void engine_ctcss_type(const cs_control_t *ctl)
{
    engine_misc_send(RF_RX_CTCSS_TYPE, ctl, sizeof(cs_control_t));
}
static void engine_ctcss_analyze(const cs_analyze_t *analyze)
{
    engine_misc_send(RF_RX_CTCSS_ANALYZE, analyze, sizeof(cs_analyze_t));
}
static void engine_ctcss_dcs_ret(ctcss_list_t *list)
{
    engine_misc_send(RF_RX_CDCSS_LIST, NULL, 0);

    sem_wait(&lib.cdcss_sem);

    *list = lib.ctcss_ret;
}
static bool engine_demodu_speaker_stat(void)
{
    engine_misc_send(RF_RX_SPEAKER_STAT, NULL, 0);

    return lib.demodu_speaker_stat;
}
static void engine_cal_cable_loss(const cable_loss *loss)
{
    engine_misc_send(CAL_CABLE, loss, sizeof(cable_loss));
}
static struct net_info *engine_get_net_info(void)
{
    engine_misc_send(SYS_NET_INFO, NULL, 0);

    return &lib.engine_net_info;
}
static void engine_rx_demodu_audio_hpf(bool is_on)
{
    engine_misc_send(RF_RX_DEMODU_AUDIO_HPF, (uint8_t *)&is_on, sizeof(is_on));
}
static char* engine_update_version(void)
{
    engine_misc_send(SYS_UPDATE_VERSION, NULL, 0);

    sem_wait(&lib.version_sem);

    return lib.version;
}

static void engine_tx_init(bool inout) {
    engine_misc_send(RF_TX_MODE_STAT, (uint8_t *)&inout, sizeof(inout));
}

static uint8_t engine_tx_file_open(file_load* load_par) {
    engine_misc_send(RF_TX_FILE_OPEN, load_par, sizeof(file_load));

    sem_wait(&lib.tx_open_stat_sem);

    return lib.tx_open_stat;
}

static int8_t engine_tx_load_process(void) {
    engine_misc_send(RF_TX_FILE_LOAD_PROCESS, NULL, 0);

    sem_wait(&lib.tx_load_process_sem);

    return lib.tx_load_process;
}

static int8_t engine_tx_send_process(void) {
    engine_misc_send(RF_TX_FILE_SEND_PROCESS, NULL, 0);

    sem_wait(&lib.tx_send_process_sem);

    return lib.tx_send_process;    
}

static bool engine_tx_load_finished(void) {
    engine_misc_send(RF_TX_FILE_LOAD_FINISHED, NULL, 0);

    sem_wait(&lib.tx_loaded_sem);

    return lib.tx_loaded;     
}

static void engine_tx_file_data_reverse(bool reverse) {
    engine_misc_send(RF_TX_FILE_DATA_REVERSE, (uint8_t *)&reverse, sizeof(reverse));
}

static void engine_wave_file_play(const audio_file_info* info) {
    engine_misc_send(AUDIO_WAVE_PLAY, (uint8_t *)info, sizeof(audio_file_info));
}

static void engine_wave_file_offset(float offset) {
    engine_misc_send(AUDIO_WAVE_OFFSET, (uint8_t *)&offset, sizeof(offset));
}

static float engine_wave_file_process(void) {
    engine_misc_send(AUDIO_WAVE_PROCESS, NULL, 0);

    sem_wait(&lib.audio_wave_process_sem);

    return lib.audio_wave_process;
}

static void engine_copy_log_to_sdcard(void) {
    engine_misc_send(SYS_LOG_COPY, NULL, 0);
}

static uint8_t engine_copy_log_stat(void) {
    engine_misc_send(SYS_LOG_STAT, NULL, 0);

    sem_wait(&lib.log_stat_sem);

    return lib.log_stat;
}

static void engine_log_clear(void) {
    engine_misc_send(SYS_LOG_CLEAR, NULL, 0);
}

struct lib_func_str engine_lib;
void engine_lib_init(void)
{
    engine_lib.waiting_for_server = engine_waiting_for_server;
    engine_lib.connect = engine_connect;
    engine_lib.time_set = engine_time_set;
    engine_lib.voltage_get = engine_voltage_get;
    engine_lib.key_get = engine_key_get;
    engine_lib.temp_press_get = engine_temp_press_get;
    engine_lib.version_get = engine_version_get;
    engine_lib.update_set = engine_update_set;
    engine_lib.shm_get = engine_shm_get_normal;
    engine_lib.shm_get_fast = engine_shm_get_fast;
    engine_lib.process_get = engine_process_get;
    engine_lib.buz = engine_buz;
    engine_lib.lcd_light = engine_lcd_light;
    engine_lib.key_light = engine_key_light;
    engine_lib.rx_ui_win = engine_rx_ui_win;
    engine_lib.rx_ui_fft_point = engine_rx_ui_fft_point;
    engine_lib.rx_ui_det_type = engine_rx_ui_det_type;
    engine_lib.rx_field_det_type = engine_rx_field_det_type;
    engine_lib.rx_ui_det_unit = engine_rx_ui_det_unit;
    engine_lib.rx_ui_fft_trigger = engine_rx_ui_fft_trigger;
    engine_lib.rx_demodu_chan = engine_rx_demodu_chan;
    engine_lib.rx_demodu_type = engine_rx_demodu_type;
    engine_lib.rx_demodu_trigger = engine_rx_demodu_trigger;
    engine_lib.rx_demodu_audio = engine_rx_demodu_audio;
    engine_lib.rx_demodu_audio_hpf = engine_rx_demodu_audio_hpf;
    engine_lib.rx_field = engine_rx_field_val;
    engine_lib.ui_path_get = engine_ui_path_get;
    engine_lib.serial_num = engine_ui_serial;
    engine_lib.sys_freq_range = engine_sys_freq_range;
    engine_lib.beep_warn = engine_beep_warn;
    engine_lib.rx_ui_speed = engine_rx_ui_speed;
    engine_lib.rx_fe_att = engine_rx_fe_att;
    engine_lib.rx_fe_amp = engine_rx_fe_amp;
    engine_lib.tx_control = engine_tx_control;
    engine_lib.rx_rbw_manual = engine_rx_rbw_manual;
    engine_lib.rx_rbw_val = engine_rx_rbw_val;
    engine_lib.rx_demodu_bw = engine_rx_demodu_bw;
    engine_lib.audio_volume = engine_audio_volume;
    engine_lib.audio_bw =  engine_audio_bw;
    engine_lib.rx_level_tone = engine_rx_level_tone;
    engine_lib.audio_device = engine_audio_device;
    engine_lib.audio_record_channel = engine_audio_record_channel;
    engine_lib.source_cal = engine_source_cal;
    engine_lib.interferometer_trigger = engine_interferometer_trigger;
    engine_lib.interferometer_ref_set = engine_interferometer_ref_set;
    engine_lib.interferometer_avg_cnt = engine_interferometer_avg_cnt;
    engine_lib.interferometer_trigger_lev = engine_interferometer_trigger_lev;
    engine_lib.interferometer_mode_set = engine_interferometer_mode_set;
    engine_lib.interferometer_fft_grep = engine_interferometer_fft_grep;
    engine_lib.interferometer_ref_data = engine_interferometer_ref_data;
    engine_lib.interferometer_rbw_mode = engine_interferometer_rbw_mode;
    engine_lib.interferometer_rbw_value = engine_interferometer_rbw_value;
    engine_lib.interferometer_sweep_trigger = engine_interferometer_sweep_trigger;
    engine_lib.interferometer_fft_set = enigne_interferometer_fft_set;
    engine_lib.rx_squelch = engine_rx_squelch;
    engine_lib.rx_demodu_cw_freq = engine_rx_demodu_cw_freq;
    engine_lib.rx_demodu_sound_sql = engine_rx_demodu_sound_sql;
    engine_lib.rx_demodu_agc = engine_rx_demodu_agc;
    engine_lib.power_off = engine_power_off;
    engine_lib.log_get = engine_log_get;
    engine_lib.is_charging = engine_is_charging;
    engine_lib.waterfall_sw = engine_waterfall_sw;
    engine_lib.rx_demodu_nc = engine_rx_demodu_nc;
    engine_lib.sound_mute = engine_sound_mute;
    engine_lib.overload_status = engine_overload_status;
    engine_lib.mpu_accel_get = engine_mpu_accel_value;
    engine_lib.mpu_angle_get = engine_mpu_angle_value;
    engine_lib.user_key = engine_user_key;
    engine_lib.record_op = engine_record_op;
    engine_lib.rf_source = engine_rf_source;
    engine_lib.sdcard_det = engine_sdcard_det;
    engine_lib.file_record_ctl = engine_file_record_ctl;
    engine_lib.file_record_status = engine_file_record_status;
    engine_lib.sweep_time = engine_sweep_time;
    engine_lib.usb30_stat = engine_usb30_stat;
    engine_lib.usb30_local = engine_usb30_local;
    engine_lib.rx_gain_get = engine_rx_gain_get;
    engine_lib.rx_gain_range = engine_rx_gain_range;
    engine_lib.reset = engine_reset;
    engine_lib.cb_extamp = engine_ext_amp;
    engine_lib.cal_existence = engine_cal_existence;
    engine_lib.usb3_sw = engine_usb3_sw;
    engine_lib.xtal_adj = engine_xtal_adj;

    engine_lib.rx_sweep_ctl = engine_rx_sweep_ctl;
    engine_lib.tx_sweep_ctl = engine_tx_sweep_ctl;



    engine_lib.tx_cal_get = engine_tx_cal_get;
    engine_lib.spec_sweep_mode = engine_spec_sweep_mode;
    engine_lib.spec_zero_trig = engine_spec_zero_trig;
    engine_lib.board_version = engine_board_version;
    engine_lib.demo_dds_offset = engine_demo_dds_offset;
    engine_lib.speaker_mute = engine_speaker_mute;
    engine_lib.ctcss_list = engine_ctcss_list;
    engine_lib.ctcss_type = engine_ctcss_type;
    engine_lib.ctcss_analyze = engine_ctcss_analyze;
    engine_lib.ctcss_dcs_ret = engine_ctcss_dcs_ret;
    engine_lib.demodu_speaker_stat = engine_demodu_speaker_stat;
    engine_lib.cal_cable_loss = engine_cal_cable_loss;
    engine_lib.get_net_info = engine_get_net_info;
    engine_lib.update_version = engine_update_version;
    engine_lib.tx_init = engine_tx_init;
    engine_lib.tx_file_open = engine_tx_file_open;
    engine_lib.tx_load_process = engine_tx_load_process;
    engine_lib.tx_send_process = engine_tx_send_process;
    engine_lib.tx_load_finished = engine_tx_load_finished;
    engine_lib.tx_file_data_reverse = engine_tx_file_data_reverse;
    engine_lib.wave_file_play = engine_wave_file_play;
    engine_lib.wave_file_offset = engine_wave_file_offset;
    engine_lib.wave_file_process = engine_wave_file_process;
    engine_lib.copy_log_to_sdcard = engine_copy_log_to_sdcard;
    engine_lib.copy_log_stat = engine_copy_log_stat;
    engine_lib.log_clear = engine_log_clear;
}

