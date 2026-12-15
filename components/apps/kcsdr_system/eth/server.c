#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <assert.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <fcntl.h>
#include <sys/epoll.h>
#include <pthread.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <netdb.h>
#include <ifaddrs.h>
#include "server.h"
#include "../debug.h"
#include "../ds/rb.h"
#include "../engine/engine.h"
#include "../demo/demo.h"
#include "../usb3_0/usb3_0.h"
#include "../cal/cal.h"
#include "../zerospan/zeroSpan.h"
#include "../eth/eth.h"
#include "../deviceDriver/audio.h"
#include "mdns.h"


DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);

#define PORT_USER_INPUT     (60904)
#define PORT_MISC           (60905)
#define PORT_DEBUG          (60906)
#define PORT_REMOTE         (60907)

#define MAX_EVENT_NUMBER    (10)
#define ADDR_INFO_LEN       (20)

struct server_sock
{
    int user_input;
    int misc;
    int debug;
    int remote;
};
struct net_info
{
    char ip[ADDR_INFO_LEN];
    char msk[ADDR_INFO_LEN];
    char gw[ADDR_INFO_LEN];
    char dns[ADDR_INFO_LEN];
};
struct 
{
    struct server_sock  s_sock;
    struct server_sock  c_sock;
    pthread_t           t_server_mdns;
    pthread_t           t_server_connect;
    pthread_t           t_server_misc;
    pthread_t           t_server_remote;
    pthread_t           t_ui;
    pthread_mutex_t     mutex_misc;
    void (*stop_stream)(void);

    struct ring_buffer  *misc_rb;
    struct ring_buffer  *remote_rb;

    void (*clear_func)(void);

    bool                is_remote;

    uint32_t            demo_bw;
    demoTypeEnum        demo_type;

    struct net_info     info;
}server_val;

struct server_func_str server;

static void refresh_net_info(void)
{
    struct ifaddrs *ifaddr, *ifa;
    int family, s;
    char host[ADDR_INFO_LEN];

    if(getifaddrs(&ifaddr) == -1){
        log_error("getifaddrs failed: %s\n", errorGet(errno));
        return;
    }

    bool has_connected = false;
    for(ifa = ifaddr;ifa != NULL;ifa = ifa->ifa_next){
        if (ifa->ifa_addr == NULL){
            continue; 
        }
             
        s = getnameinfo(ifa->ifa_addr, sizeof(struct sockaddr_in),
        server_val.info.ip, ADDR_INFO_LEN, NULL, 0, NI_NUMERICHOST);
		
        if((strcmp(ifa->ifa_name,"eth0") == 0)&&
           (ifa->ifa_addr->sa_family == AF_INET)){
            if(s != 0){
                log_error("getnameinfo() failed: %s\n", gai_strerror(s));
                goto quick_exit;
            }
            has_connected = true;
        }
    }
quick_exit:
    if(!has_connected){
        server_val.info.ip[0] = '\0';
    }

    freeifaddrs(ifaddr);
}

static void server_init(void)
{
    rb_strinit();

    server_val.misc_rb = rb.create(1024);
    assert(server_val.misc_rb);

    server_val.remote_rb = rb.create(1024);
    assert(server_val.remote_rb); 
    pthread_mutexattr_t attr = mutex_robust();
    if(pthread_mutex_init(&server_val.mutex_misc, &attr) != 0)
    {
        ERR("mutex init error!\n");
    }       
}
static void server_create(uint16_t port, int *socket_fd)
{
    int ret = 0;

    if((port == PORT_REMOTE) || (port == PORT_DEBUG))
    {
        struct sockaddr_in server_addr;
        memset(&server_addr, 0, sizeof(server_addr));

        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
        server_addr.sin_port = htons(port);

        *socket_fd = socket(server_addr.sin_family, SOCK_STREAM, 0);
        assert(*socket_fd > 0);

        int option = true;
        socklen_t optlen;
        optlen = sizeof(option);

        ret = setsockopt(*socket_fd, SOL_SOCKET, SO_REUSEADDR, (void *)&option, optlen);
        assert(ret == 0);

        ret = bind(*socket_fd, (const struct sockaddr *)&server_addr,
        sizeof(server_addr));
        assert(ret == 0);        
    }
    else
    {
        struct sockaddr_un server_addr;
        memset(&server_addr, 0, sizeof(server_addr));

        server_addr.sun_family = AF_UNIX;
        strcpy(server_addr.sun_path, port == PORT_USER_INPUT ? "user_input" : "misc_ctl");

        *socket_fd = socket(server_addr.sun_family, SOCK_STREAM, 0);
        assert(*socket_fd > 0);

        unlink(server_addr.sun_path);
        ret = bind(*socket_fd, (const struct sockaddr *)&server_addr,
        sizeof(server_addr));
        assert(ret == 0);
    }

    ret = listen(*socket_fd, 5);
    assert(ret == 0);
}
static void server_addfd(int epoll_fd, int fd)
{
    struct epoll_event event;

    event.data.fd = fd;
    event.events = EPOLLIN;

    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, fd, &event);
}
static void server_sock_close(int *sock_fd)
{
    if(*sock_fd)
    {
        close(*sock_fd);
        *sock_fd = 0;
    }
}
static void server_sock_close_client(void)
{
    server_sock_close(&server_val.c_sock.user_input);
    server_sock_close(&server_val.c_sock.misc);
    server_sock_close(&server_val.c_sock.debug);
    server_sock_close(&server_val.c_sock.remote);
}
static void server_sock_close_server(void)
{
    server_sock_close(&server_val.s_sock.user_input);
    server_sock_close(&server_val.s_sock.misc);
    server_sock_close(&server_val.s_sock.debug);
    server_sock_close(&server_val.s_sock.remote);
}
static void server_misc_send(uint8_t cmd, uint8_t *buf, uint16_t len)
{
    misc_head head = 
    {
        .cmd = cmd,
        .len = len
    };
    mutex_get(&server_val.mutex_misc); 
    if(send(server_val.c_sock.misc, &head, sizeof(misc_head), MSG_NOSIGNAL) == -1)
    {
        if((errno == EPIPE) || (errno == ENOTCONN))
        {
            DEBUG("misc socket has been closed by client!\n");
            server_sock_close_client();
        }
        else
        {
            perror("socket user input fault:");
            assert(0);
        }
        
    }

    if(buf)
    {
        if(send(server_val.c_sock.misc, buf, len, MSG_NOSIGNAL) == -1)
        {
            if((errno == EPIPE) || (errno == ENOTCONN))
            {
                DEBUG("misc socket has been closed by client!\n");
                server_sock_close_client();
            }
            else
            {
                perror("socket user input fault:");
                assert(0);
            }
            
        }
    }
    if(pthread_mutex_unlock(&server_val.mutex_misc) != 0)
    {
        perror("unlock mutex failed!");
    }     
}
static void sep_demo_bw(void)
{
    engine.demodulation_bw(server_val.demo_bw);
}
/**
 * @note: 模拟解调下要限制解调带宽，以确保音频抽取到 32k，获得比较好的听感
 */
static void server_demo_bw_limit()
{
    engine.fir_bw_limit();
    engine.separate_thread(sep_demo_bw);
}
static void *thread_server_misc(void *parameter)
{
    int ret = 0;
    uint8_t temp_buf[256];
    misc_head head;

    enum
    {
        S_GET_HEAD,
        S_GET_CONTENTS,
    }misc_status;

    misc_status = S_GET_HEAD;

    cb.consume_input_event();
    while(1)
    {
        ret = recv(server_val.c_sock.misc, temp_buf, sizeof(temp_buf), 0);

        rb.write(server_val.misc_rb, ret, temp_buf);
        if(ret > 0)
        {
            while(1)
            {
                if(misc_status == S_GET_HEAD)
                {
                    if(rb.read(server_val.misc_rb, sizeof(misc_head), (uint8_t *)&head) == true)
                    {
                        misc_status = S_GET_CONTENTS;
                    }
                    else
                    {
                        break;
                    }
                }
                else
                {
                    if(rb.read(server_val.misc_rb, head.len, temp_buf) == true)
                    {                                               
                        misc_status = S_GET_HEAD;
                        switch(head.cmd)
                        {
                            case UPDATE_START:
                            {
                                engine.msg_send_update(temp_buf);
                            }break;
                            case FILE_RECORD_CTL:
                            {
                                file_record_t *record = (file_record_t *)temp_buf;

                                demo.record(record->type, record->is_start, record->name);
                            }break;
                            case FILE_RECORD_STATUS:
                            {
                                int8_t status = demo.record_status();

                                server.misc_send(FILE_RECORD_STATUS, &status, 1);
                                // printf("get record status = %d\n", status);
                            }break;

                            case TX_CAL_GET:
                            {
                                tx_lev lev = *(tx_lev *)temp_buf;

                                tx_cal tx_data;    
                                cal.tx_source_channel(&tx_data, &lev);

                                server.misc_send(TX_CAL_GET, &tx_data, sizeof(tx_data));
                            }break;
                            case RF_RX_SPEC_SWEEP_MODE:
                            {
                                eth.spec_mode_reset(temp_buf[0]);
                            }break;
                            case SYS_SPEC_ZERO_TRIG:
                            {
                                trig_t * trig = (trig_t *)temp_buf;
                                zerospan.set_trig_lev(trig);
                            }break;
                            case RF_RX_FFT_TRIGGER:
                            {
                                fft_trigger *trigger = (fft_trigger *)temp_buf;
                                eth.fft_channel_trigger(trigger);
                            }break;
                            case SYS_TIME_SET:
                            {
                    #if __SIZEOF_POINTER__ == 4                
                                time_t *time = (time_t *)temp_buf;


                                if(stime(time) != -1)
                                {
                                    //refresh time
                                    system("hwclock -w");
                                    system("hwclock -s");
                                }
                                else
                                {
                                    perror("Can not set time!\n");
                                }
                    #endif
                            }break;
                            case SYS_SDCARD_DET:
                            {
                                bool det = engine.sdcard_det();

                                server.misc_send(head.cmd, &det, sizeof(det));
                            }break;
                            case SYS_VOLTAGE_GET:
                            {
                                struct voltage *vol = (struct voltage *)temp_buf;

                                engine.msg_send_voltage(vol);

                                server.misc_send(head.cmd, vol, sizeof(struct voltage));
                            }break;
                            case SYS_TEMP_PRESS_GET:
                            {
                                struct temp_press *tp = (struct temp_press *)temp_buf;

                                barometerStr str_baro;
                                str_baro.f32_pressure = tp->pressure;
                                str_baro.f32_elevation = tp->altitude;
                                engine.msgGetBarometer(&str_baro);                 

                                tp->mb_temp = str_baro.f32_temp;
                                tp->pressure = str_baro.f32_pressure;
                                tp->altitude = str_baro.f32_elevation;
                                tp->cpu_temp = str_baro.cpu_temp;
                                engine.msgGetRfTemp(&tp->adc_temp, &tp->rb_temp);

                                server.misc_send(head.cmd, tp, sizeof(struct temp_press));                              
                            }break;
                            case SYS_SPEC_SWEEP_TIME:
                            {
                                uint32_t *sweep_time = (uint32_t *)temp_buf;

                                *sweep_time = eth.spec_sweep_time();
                                
                                server.misc_send(head.cmd, sweep_time, sizeof(uint32_t));
                            }break;
                            case SYS_VERSION:
                            {
                                struct version *ver = (struct version *)temp_buf;

                                config.version_get(ver);
                                ver->rf_id = rfBoard.rf_id();

                                server.misc_send(head.cmd, ver, sizeof(struct version));
                            }break;
                            case SYS_RESET:
                            {
                                engine.reset();
                            }break;
                            case SYS_BUZ:
                            {
                                engine.msg_send_buz(temp_buf[0]);
                            }break;
                            case SYS_LCD_LIGHT:
                            {
                                engine.lcd_light(temp_buf[0]);
                            }break;
                            case SYS_KEY_LIGHT:
                            {
                                engine.kb_light(temp_buf[0]);
                            }break;
                            case SYS_POWER_OFF:
                            {
                                engine.power_off();
                            }break;
                            case SYS_BOARD_VER:
                            {
                                bool ver = engine.board_version();

                                server.misc_send(head.cmd, &ver, sizeof(ver));
                            }break;            
                            case RF_RX_UI_DET_UNIT:
                            {
                                engine.msgFpga_ui_det_unit(temp_buf[0]);
                            }break;
                            case RF_RX_UI_WIN:
                            {
                                engine.msgFpga_ui_win(temp_buf[0]);
                            }break;
                            case RF_RX_UI_FFT_POINT:
                            {
                                uint16_t *point = (uint16_t *)temp_buf;
                                eth.set_actually_fft_point(*point);
                            }break;
                            case RF_RX_UI_DET_TYPE:
                            {
                                engine.msgFpga_ui_det_type(temp_buf[0]);
                                eth.det_type(temp_buf[0]);
                            }break;
                            case RF_RX_UI_SPEED:
                            {   
                                float speed = *((float *)temp_buf);
                                uint32_t sweep_time = eth.rx_ui_speed(speed);

                                server.misc_send(head.cmd, &sweep_time, sizeof(uint32_t));
                                
                            }break;
                            case RF_RX_DEMODU_CHAN:
                            {
                                engine.msgFpga_demodu_chan(temp_buf[0]);
                            }break;
                            case RF_RX_DEMODU_TRIGGER:
                            {
                                uint8_t trigger  = temp_buf[0];

                                if(trigger)
                                {
                                    engine.demo_start();
                                }
                                else
                                {
                                    engine.demo_stop();
                                }
                            }break;
                            case RF_RX_DEMODU_TYPE:
                            {
                                server_val.demo_type = temp_buf[0] <= EN_IQ ? temp_buf[0] : EN_NONE;

                                engine.demo_type(server_val.demo_type);
                                server_demo_bw_limit();
                            }break;
                            case RF_RX_DEMODU_BW:
                            {
                                demode_bw *request_bw = (demode_bw *)temp_buf;

                                DEBUG("request demodu bw = %d, have_fir = %d\n", 
                                request_bw->val, request_bw->have_fir);

                                server_val.demo_bw = request_bw->val;
                                if(request_bw->have_fir == true)
                                {
                                    server_demo_bw_limit();
                                }
                                else
                                {
                                    fpga.demodulate_freq(request_bw->val);
                                    interferometer.frame_point_refresh(request_bw->val);
                                }
                            }break;
                            case RF_INTER_FFT_SET:
                            {
                                fft_buf_t *buf_set = interferometer.buf_set_get();

                                server.misc_send(head.cmd, buf_set, sizeof(fft_buf_t));
                            }break;
                            case RF_RX_DEMODU_AUDIO:
                            {
                                audio_attach attach = (audio_attach)temp_buf[0];
                                engine.demo_audio_chan(attach);
                            }break;
                            case RF_INTER_TRIGGER:
                            {
                                pm.hit_run(temp_buf[0]);
                                if(temp_buf[0] == true)
                                {
                                    engine.interferometer_start();
                                }
                                else
                                {
                                    engine.interferometer_stop();
                                }
                            }break;
                            case CB_EXT_AMP:
                            {
                                engine.cb_examp(temp_buf[0]);
                            }break;
                            case RF_INTER_REFERENCE:
                            {
                                engine.interferometer_ref_set(temp_buf[0]);
                            }break;
                            case RF_INTER_GREP:
                            {
                                uint16_t point = *((uint16_t *)temp_buf);
                                engine.interferometer_fft_grep(point, temp_buf);   

                                server.misc_send(head.cmd, temp_buf, sizeof(temp_buf));        
                            }break;                                  
                            case UI_PATH:
                            {
                                char *path = config.ui_save_path_get();

                                strcpy(temp_buf, path);

                                server.misc_send(head.cmd, temp_buf, strlen(temp_buf) + 1);
                            }break;
                            case SERIAL_NUM:
                            {
                                char *serial = (char *)temp_buf;
                                memset(serial, '\0', 20);

                                config.serial_num_get(serial, 20);

                                server.misc_send(head.cmd, serial, strlen(serial) + 1);
                            }break;

                            case FREQ_RANGE:
                            {
                                struct user_custom *range = (struct user_custom *)temp_buf;
                                config.freq_range_get(range);
                                server.misc_send(head.cmd, range, sizeof(*range));
                            }break;

                            case BEEP_WARN:
                            {
                                engine.msg_send_warn(temp_buf[0]);
                            }break;

                            case CAL_TX_FREQ_RES:
                            {
                                cal_cmd cmd = *((cal_cmd *)temp_buf);
                                bool is_cal = cal.freq_txres_statue(&cmd);
                                eth.cal_det(is_cal);
                            }break;    

                            case CAL_CABLE:
                            {
                                cable_loss loss = *((cable_loss *)temp_buf);
                                cal.set_cable_loss(&loss);
                            }break; 
                            case RF_RX_FE_ATT:
                            {
                                gain_t *att = (gain_t *)temp_buf;
                                engine.fe_att(att->val, att->is_p1);
                            }break;
                            case RF_RX_FE_AMP:
                            {
                                gain_t *gain = (gain_t *)temp_buf;
                                engine.fe_amp(gain->val, gain->is_p1);
                            }break; 
                            case RF_TX_TRIGGER:
                            {
                                engine.tx_control(temp_buf[0]);
                            }break;
                            case RF_TX_MODE_STAT: {
                                engine.tx_mode_status(temp_buf[0]);
                            }break;
                            case RF_TX_FILE_OPEN: {
                                file_load* load_par = (file_load*)temp_buf;

                                uint8_t stat = engine.tx_file_open(load_par);

                                server.misc_send(head.cmd, &stat, sizeof(stat));
                            }break;
                            case RF_TX_FILE_LOAD_PROCESS: {
                                int8_t process = engine.tx_file_load_process();

                                server.misc_send(head.cmd, &process, sizeof(process));
                            }break;
                            case RF_TX_FILE_SEND_PROCESS: {
                                int8_t process = engine.tx_send_process();

                                server.misc_send(head.cmd, &process, sizeof(process));
                            }break;
                            case RF_TX_FILE_LOAD_FINISHED: {
                                bool finished = engine.tx_load_finished();

                                log_debug("return load finished: %d\n", finished);

                                server.misc_send(head.cmd, &finished, sizeof(finished));
                            }break;
                            case RF_TX_FILE_DATA_REVERSE: {
                                engine.tx_file_data_reverse(temp_buf[0]);
                            }break;
                            case RF_RX_RBW_MANUAL:
                            {
                                engine.rbw_is_manual(temp_buf[0]);
                            }break;
                            case RF_RX_RBW_VALUE:
                            {
                                fft_rbw_t bw = *((fft_rbw_t *)temp_buf);

                                engine.real_rbw(&bw.val, bw.is_set);
                                
                                server.misc_send(head.cmd, &bw, sizeof(bw));
                            }break;
                            case RF_RX_GAIN:
                            {
                                real_gain_tb *gain = (real_gain_tb *)temp_buf;

                                engine.rx_cur_gain(gain);

                                server.misc_send(head.cmd, gain, sizeof(real_gain_tb));
                            }break;
                            case AUDIO_VOLUME:
                            {
                                engine.audio_volume(temp_buf[0]);
                            }break;
                            case AUDIO_BW:
                            {
                                uint32_t bw = *((uint32_t *)temp_buf);
                                bw = engine.audio_bw(bw);
                            }break;
                            case RF_RX_LEVEL_TONE:
                            {
                                engine.rx_level_tone(*((float *)temp_buf));
                            }break;
                            case AUDIO_DEVICE:
                            {
                                engine.audio_device(temp_buf[0]);
                            }break;
                            case AUDIO_RECORD_CHANNEL:
                            {
                                engine.audio_record_channel(temp_buf[0]);
                            }break;
                            case AUDIO_WAVE_PLAY : {
                                audio_file_info* info = (audio_file_info*)temp_buf;
                                engine.wave_file_play(info);
                            }break;
                            case AUDIO_WAVE_OFFSET : {
                                float offset = *((float*)temp_buf);
                                engine.wave_file_offset(offset);
                            }break;
                            case AUDIO_WAVE_PROCESS : {
                                float process = engine.wave_file_process();

                                server.misc_send(head.cmd, &process, sizeof(process));
                            }break;
                            case SYS_USB30_STAT:
                            {
                                uint8_t stat = usb3.is_running() | server.remote();
                                server.misc_send(head.cmd, &stat, sizeof(uint8_t));
                            }break;
                            case SYS_USB30_LOCAL:
                            {
                                usb3.disconnect();
                            }break;
                            case RF_RX_SWEEP:
                            {
                                fft_buf_t *buf_set;
                                fft_buf_t ret = {0};
                                if((usb3.is_running() | server.remote()) == false)
                                {
                                    #if TEMP_TEST
                                    temp_sweep = *(fe_sweep_user_t *)protocol->buf;
                                    #endif
                                    buf_set = engine.rx_sweep_ctl((fe_sweep_user_t *)temp_buf);
                                    if(buf_set != NULL)
                                    {
                                        ret = *buf_set;
                                    }

                                    fpga.stable_wait_sw(!eth.data_is_double_chan());
                                }
                                else
                                {
                                    ret.point = 1024;
                                    ret.span = 1000000;
                                }

                                if(eth.sweep_mode() == ZERO_SPAN)
                                {
                                    ret.point = 800;
                                    ret.span = 0;
                                }
                                
                                server.misc_send(head.cmd, &ret, sizeof(ret));
                                
                                eth.refersh_buf();
                            }break;
                            case RF_TX_SWEEP:
                            {
                                if((usb3.is_running() | server.remote()) == false)
                                {
                                    engine.tx_sweep_ctl((fe_sweep_user_t *)temp_buf);
                                }
                            }break;        
                            case RF_INTER_AVG_CNT:
                            {
                                uint16_t cnt = *((uint16_t *)temp_buf);
                                engine.interferometer_avg_cnt(cnt);
                            }break;
                            case RF_INTER_TRIG_LEV:
                            {
                                float lev = *((float *)temp_buf);
                                engine.interferometer_trigger_lev(lev);
                            }break;
                            case RF_INTER_MODE:
                            {
                                engine.interferometer_mode_set(temp_buf[0]);
                            }break;
                            case RF_INTER_RBW_MODE:
                            {
                                engine.interferometer_rbw_mode(temp_buf[0]);
                            }break;
                            case RF_INTER_RBW_VALUE:
                            {
                                uint32_t *rbw_val = (uint32_t *)temp_buf;
                                *rbw_val = engine.interferometer_rbw_value(*rbw_val);

                                server.misc_send(head.cmd, rbw_val, sizeof(uint32_t));
                            }break;
                            case RF_INTER_SWEEP_TRIGGER:
                            {
                                int_trigger_t trigger = *((int_trigger_t *)temp_buf);
                                engine.interferometer_sweep_trigger(&trigger);
                            }break;
                            case RF_INTER_STREAM_DATA:
                            {
                                ret_data *data = (ret_data *)temp_buf;
                                engine.interferometer_stream_data(data);

                                server.misc_send(head.cmd, data, sizeof(ret_data));
                            }break;
                            case RF_RX_FIELD_GET:
                            {
                                float *field = (float *)temp_buf;

                                *field = engine.rx_field();

                                server.misc_send(head.cmd, field, sizeof(float));
                            }break;
                            case RF_RX_FIELD_DET_TYPE:
                            {
                                engine.field_det_type(temp_buf[0]);
                            }break;
                            case RF_RX_SQUELCH:
                            {
                                squelch *sql = (squelch *)(temp_buf);
                                engine.rx_squelch(sql);
                            }break;
                            case RF_RX_DEMODU_CW_FREQ:
                            {
                                float *freq = (float *)temp_buf;
                                engine.demo_cw_freq(*freq);
                            }break;
                            case RF_RX_DEMODU_SOUND_SQL:
                            {
                                engine.demo_audio_sql(temp_buf[0]);
                            }break;
                            case RF_RX_DEMODU_SOUND_NC:
                            {
                                engine.demo_nc(temp_buf[0]);
                            }break;
                            case RF_RX_DEMODU_SOUND_MUTE:
                            {
                                engine.sound_mute(temp_buf[0]);
                            }break;
                            case RF_RX_DEMODU_AGC:
                            {
                                engine.demo_agc(temp_buf[0]);
                            }break;
                            case RF_RX_DEMODU_AUDIO_HPF:
                            {
                                engine.demo_audio_hpf(temp_buf[0]);
                            }break;
                            case SYS_MPU_ACCEL:
                            {
                                mpu_val *val = (mpu_val *)temp_buf;

                                *val = engine.accel_get();

                                server.misc_send(head.cmd, val, sizeof(mpu_val));
                            }break;
                            case SYS_MPU_ANGLE:
                            {
                                mpu_val *val = (mpu_val *)temp_buf;
                                *val = engine.result_get();

                                server.misc_send(head.cmd, val, sizeof(mpu_val));
                            }break;
                            case SYS_USER_KEY:
                            {
                                uint8_t ret = engine.user_key();

                                server.misc_send(head.cmd, &ret, sizeof(uint8_t));
                            }break;
                            case SYS_CHARGE_STATUS:
                            {
                                bool ret = engine.is_charging();

                                server.misc_send(head.cmd, &ret, sizeof(bool));
                            }break;
                            case SYS_OVERLOAD_STATUS:
                            {
                                bool overload = eth.fft_is_run() ? cal.rx_rssi_overload() : 0;

                                server.misc_send(head.cmd, &overload, sizeof(bool));
                            }break;
                            case RF_RX_WATERFALL:
                            {
                                engine.waterfall_switch(temp_buf[0]);
                            }break;
                            case SYS_AUDIO_RECORD:
                            {
                                engine.record_op(temp_buf[0]);
                            }break;
                            case RF_SOURCE_VAL:
                            {
                                uint32_t *real_deviation = (uint32_t *)temp_buf;
                                rf_source_val set = *(rf_source_val *)temp_buf;
                                //首先预先计算最大调整深度，返回给 UI 尽量避免切换采样率而导致的 UI 卡顿
                                *real_deviation = engine.rf_source((rf_source_val *)temp_buf);
                                server.misc_send(head.cmd, real_deviation, sizeof(uint32_t));

                                if(set.type != MODU_OFF)
                                {
                                    engine.rst_tx_samp_rate();
                                }
                            }break;
                            case RF_RX_AUTOGAIN_RANGE:
                            {
                                cal.set_limit_range(temp_buf[0]);
                            }break;
                            case CAL_EXISTENCE:
                            {
                                bool ret = cal.have_cal();

                                server.misc_send(head.cmd, &ret, sizeof(bool));
                            }break;
                            case USB30_SW:
                            {
                                usb3.sw(temp_buf[0]);
                            }break;
                            case RF_DEMO_DDS_OFFSET:
                            {
                                int32_t offset = *(int32_t *)temp_buf;

                                engine.demo_dds_offset(offset);
                            }break;
                            case SYS_SPEAKER_MUTE:
                            {
                                engine.speaker_mute(temp_buf[0]);
                            }break;
                            case SYS_XTAL_ADJ:
                            {
                                int16_t *adj = (int16_t *)temp_buf;
                                engine.rb_xtal_adj(*adj);
                            }break;
                            case RF_RX_CTCSS_LIST:
                            {
                                const ctcss_list_t list = engine.ctcss_ret(CS_CTC);
                                server.misc_send(head.cmd, &list, sizeof(ctcss_list_t));
                            }break;
                            case RF_RX_CTCSS_TYPE:
                            {
                                const cs_control_t *ctl = (cs_control_t *)temp_buf;
                                engine.ctcss_type(ctl);
                            }break; 
                            case RF_RX_CTCSS_ANALYZE:
                            {
                                const cs_analyze_t *analyze = (cs_analyze_t *)temp_buf;
                                engine.ctcss_analyze(analyze);
                            }break;
                            case RF_RX_CDCSS_LIST:
                            {
                                const ctcss_list_t list = engine.ctcss_ret(CS_CDC);
                                server.misc_send(head.cmd, &list, sizeof(ctcss_list_t));
                            }break;
                            case RF_RX_SPEAKER_STAT:
                            {
                                bool stat = engine.demodu_spk_stat();

                                server.misc_send(head.cmd, &stat, sizeof(stat));
                            }break;
                            case SYS_NET_INFO:
                            {
                                refresh_net_info();
                                server.misc_send(head.cmd, &server_val.info, sizeof(struct net_info));
                            }break;
                            case SYS_UPDATE_VERSION:
                            {
                                char version[25];
                                engine.update_version(version);
                                server.misc_send(head.cmd, version, sizeof(version));
                            }break;
                            case SYS_LOG_COPY: {
                                config.copy_log_to_sdcard();
                            }break;
                            case SYS_LOG_STAT: {
                                uint8_t stat = config.get_copy_log_stat();
                                server.misc_send(head.cmd, &stat, sizeof(stat));
                            }break;
                            case SYS_LOG_CLEAR: {
                                config.clear_log();
                            }break;
                            default:
                            {
                                ERR("unkonwn misc cmd.\n");
                                // assert(0);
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
            DEBUG("misc socket has been closed by client.\n");
            rb.flush(server_val.misc_rb, server_val.misc_rb->size, NULL);

            break;
        }
        else
        {
            if(errno == ECONNRESET)
            {
                ret = false;
            } 
            else
            {                        
                perror("misc socket fault:");
                assert(0);
            }
        }
    }

    server_sock_close_client(); 

    return (void *)0;
}
static void server_remote_send(uint8_t cmd, uint8_t *buf, uint16_t len)
{
    misc_head head = 
    {
        .cmd = cmd,
        .len = len
    };

    if(send(server_val.c_sock.remote, &head, sizeof(misc_head), MSG_NOSIGNAL) == -1)
    {
        if((errno == EPIPE) || (errno == ENOTCONN))
        {
            DEBUG("remote socket has been closed by client!\n");
            server_sock_close_client();
        }
        else
        {
            perror("socket user input fault:");
            assert(0);
        }
        
    }

    if(buf)
    {
        if(send(server_val.c_sock.remote, buf, len, MSG_NOSIGNAL) == -1)
        {
            if((errno == EPIPE) || (errno == ENOTCONN))
            {
                DEBUG("remote socket has been closed by client!\n");
                server_sock_close_client();
            }
            else
            {
                perror("socket user input fault:");
                assert(0);
            }
            
        }
    }
}
static void *thread_server_remote(void *parameter)
{
    int ret = 0;
    uint8_t temp_buf[256];
    misc_head head;

    enum
    {
        S_GET_HEAD,
        S_GET_CONTENTS,
    }misc_status;

    misc_status = S_GET_HEAD;

    server_val.is_remote = true;
    while(1)
    {
        ret = recv(server_val.c_sock.remote, temp_buf, sizeof(temp_buf), 0);

        rb.write(server_val.remote_rb, ret, temp_buf);
        if(ret > 0)
        {
            while(1)
            {
                if(misc_status == S_GET_HEAD)
                {
                    if(rb.read(server_val.remote_rb, sizeof(misc_head), (uint8_t *)&head) == true)
                    {
                        misc_status = S_GET_CONTENTS;
                    }
                    else
                    {
                        break;
                    }
                }
                else
                {
                    if(rb.read(server_val.remote_rb, head.len, temp_buf) == true)
                    {
                        misc_status = S_GET_HEAD;
                        switch(head.cmd)
                        {
                            case KC908_CMD_ID:
                            {
                                struct version ver;
                                config.version_get(&ver);

                                uint64_t serial_num = 0;
                                uint8_t *serial_buf = (uint8_t *)&serial_num;
                                for(int i = 0; i < sizeof(serial_num); ++i)
                                {
                                    serial_buf[i] = 
                                    ver.dvs_id[sizeof(ver.dvs_id) - 1 - i];
                                }
                                // printf("return serial : %llx\n", serial_num);
                                server_remote_send(KC908_CMD_ID, (uint8_t *)&serial_num,
                                sizeof(serial_num));
                            }break;

                            default:
                            {
                                ERR("unkonwn remote cmd.\n");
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
            DEBUG("remote socket has been closed by client.\n");
            rb.flush(server_val.remote_rb, server_val.remote_rb->size, NULL);

            break;
        }
        else
        {
            if(errno == ECONNRESET)
            {
                ret = false;
            } 
            else
            {                        
                perror("remote socket fault:");
                assert(0);
            }
        }
    }

    server_val.is_remote = false;

    server_sock_close(&server_val.c_sock.remote);

    return (void *)0;
}
static bool server_is_remote(void)
{
    return server_val.is_remote;
}
static void *thread_mdns(void *parameter)
{
    while(1)
    {
        if(connect_net_test())
        {
            mdns_server_start();
        }
        sleep(2);
    }
}
static void *thread_server(void *parameter)
{
    server_create(PORT_USER_INPUT, &server_val.s_sock.user_input);
    server_create(PORT_MISC, &server_val.s_sock.misc);
    server_create(PORT_DEBUG, &server_val.s_sock.debug);
    server_create(PORT_REMOTE, &server_val.s_sock.remote);

    struct epoll_event events[MAX_EVENT_NUMBER];

    int epoll_fd = epoll_create(MAX_EVENT_NUMBER);
    assert(epoll_fd > 0);

    server_addfd(epoll_fd, server_val.s_sock.user_input);
    server_addfd(epoll_fd, server_val.s_sock.misc);
    server_addfd(epoll_fd, server_val.s_sock.debug);
    server_addfd(epoll_fd, server_val.s_sock.remote);

    int number = 0;
    while(1)
    {
        if((number = epoll_wait(epoll_fd, events, MAX_EVENT_NUMBER, -1)) < 0)
        {
            if(errno == EINTR)
            {
                continue;
            }
            perror("epoll wait failed:");
            break;
        }
        for(int i = 0; i < number; i++)
        {
            int request_fd = events[i].data.fd;
            int connect_fd = 0;

            if((request_fd == server_val.s_sock.remote) ||
               (request_fd == server_val.s_sock.debug))
               {
                    struct sockaddr_in client_addr;
                    socklen_t addr_len = sizeof(client_addr);
                    connect_fd = accept(request_fd, (struct sockaddr *)&client_addr, &addr_len);
                    if(connect_fd < 0)
                    {
                        perror("accept failed:");
                        break;
                    }
                    DEBUG("client: %s -> %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
               }
               else
               {
                    connect_fd = accept(request_fd, NULL, NULL);
                    if(connect_fd < 0)
                    {
                        perror("accept failed:");
                        break;
                    }
                    DEBUG("unix client is connected\n");
               }
            

            if(request_fd == server_val.s_sock.user_input)
            {
                DEBUG("client connected to user input server.\n");
                server_val.c_sock.user_input = connect_fd;
            }
            else if(request_fd == server_val.s_sock.misc)
            {
                DEBUG("client connected to misc server.\n");
                server_val.c_sock.misc = connect_fd;

                if(pthread_create(&server_val.t_server_misc, NULL,
                thread_server_misc, NULL) != 0)
                {
                    perror("can't create misc server thread:");
                    assert(0);
                }

                pthread_detach(server_val.t_server_misc);                
            }
            else if(request_fd == server_val.s_sock.remote)
            {
                DEBUG("client connected to remote server.\n");
                server_val.c_sock.remote = connect_fd;

                if(pthread_create(&server_val.t_server_remote, NULL,
                thread_server_remote, NULL) != 0)
                {
                    perror("can't create misc server thread:");
                    assert(0);
                }

                pthread_detach(server_val.t_server_remote);                
            }            
            else if(request_fd == server_val.s_sock.debug)
            {

            }
            else
            {
                perror("something is woring:");
                break;
            }
        }
    }
    server_sock_close_client();

    server_sock_close_server();

    return (void *)0;
}
static void server_send_user_input(const struct user_input *input)
{
    if(server_val.c_sock.user_input)
    {
        if(send(server_val.c_sock.user_input, input, sizeof(struct user_input), MSG_NOSIGNAL) == -1)
        {
            if((errno == EPIPE) || (errno == ENOTCONN))
            {
                DEBUG("user input has been closed by client!\n");
                server_sock_close_client();
            }
            else
            {
                perror("socket user input fault:");
                assert(0);
            }
            
        }
    }
}
#define ENGINE_STARTED      "/home/root/engine_started"
#define STARTED_CLEAR       "rm -f /home/root/engine_started"

static void sys_clear(void)
{
    struct stat st ;
 
    if(stat(ENGINE_STARTED, &st) != -1)
    {
        DEBUG("delete start flag file!\n");
        system(STARTED_CLEAR);
    }   
}
static void * thread_ui(void *parameter)
{
    char *ui_path = "./bin/kcsdr_ui";
    struct stat st;

    if(stat(ui_path, &st) == -1)
    {
        ui_path = "./kcsdr_ui";
    }
    while(1)
    {
        if(server_val.clear_func)
        {
            server_val.clear_func();
        }        
        INFO("starting UI.[%s]\n", ui_path);
        system(ui_path);
        ERR("process [ui] crashed!\n");
        sleep(1);
    }
}
static void server_start_ui(void)
{
    if(pthread_create(&server_val.t_ui,NULL,thread_ui,NULL) != 0)
    {
        ERR("create ui thread failed!\n");
    }
}
static void server_start(void)
{
    sys_clear();

    DEBUG("creat start flag file!\n");
    if(creat(ENGINE_STARTED, S_IRUSR | S_IWUSR) == -1)
    {
        perror("Can not create start flag file!");
    }
    else 
    {
        server_start_ui();
    } 

    if(pthread_create(&server_val.t_server_connect, NULL,
    thread_server, NULL) != 0)
    {
        perror("can't create server thread:");
        assert(0);
    }

    if(pthread_create(&server_val.t_server_mdns, NULL,
    thread_mdns, NULL) != 0)
    {
        perror("can't create mdns thread:");
        assert(0);
    }    

    pthread_detach(server_val.t_server_mdns);
}
static void server_stop_stream_set(void(*stop)(void))
{
    server_val.stop_stream = stop;
}
static void server_clear_stat(void (*func)(void))
{
    server_val.clear_func = func;
}
void server_str_init(void)
{
    server.init = server_init;
    server.start = server_start;
    server.send_user_input = server_send_user_input;
    server.stop_stream_set = server_stop_stream_set;
    server.misc_send = server_misc_send;
    server.clear_stat = server_clear_stat;
    server.remote = server_is_remote;
}