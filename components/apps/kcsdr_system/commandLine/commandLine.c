#include <strings.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <alsa/asoundlib.h>
#include "../debug.h"
#include "commandLine.h"
#include "../engine/engine.h"
#include "../demo/demo.h"
#include "shell.h"
#include "../sysCfg.h"
#include "../deviceDriver/display.h"
#include "../deviceDriver/fpgaCtl.h"
#include "../eth/eth.h"
#include "../deviceDriver/audio.h"
#include "../cal/cal.h"

//#define FUNC_WAITING

DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);

struct cmdFuncStr cmd;

static int8_t cmd_charListGet(const char *cpi8_inBuf, const char **cppi8_list, uint8_t u8_num)
{
    for(uint8_t i = 0; i < u8_num; i++)
    {
        if(strcasecmp(cpi8_inBuf, cppi8_list[i]) == 0)
        {
            return i;
        }
    }

    return -1;
}
static bool cmd_freqGet(char *pi8_buf, uint64_t *pu64_freq)
{
    bool b_return = true;
    double f64_freq = 0;
    char *pi8_unit = NULL;

    f64_freq = strtod(pi8_buf, &pi8_unit);
    if(f64_freq == 0)
    {
        b_return = false;
        goto out;
    }

    const char * ci8_par[3] = {"G", "M", "K"};
    int8_t i8_index = cmd_charListGet(pi8_unit, ci8_par, 3);
    uint64_t u64_freq = 0;
    switch(i8_index)
    {
        case 0 : u64_freq = (uint64_t)(f64_freq * GHZ); break;
        case 1 : u64_freq = (uint64_t)(f64_freq * MHZ); break;
        case 2 : u64_freq = (uint64_t)(f64_freq * KHZ); break;
        default: u64_freq = (uint64_t)(f64_freq); break;
    }

    *pu64_freq = u64_freq;

out:
    return b_return;
}

#include "../deviceDriver/fpgaCtl.h"
static int cmd_shell_sysinfo(int argc, char *argv[])
{
    if(argc > 1)
    {
        ERR("parameter must = 1\n");
        return -1;
    }

    fpga.usb_irq_status();
    SHELL_OUT("hello kcl\r\n");

    return 0;
}
static int cmd_shell_irq_clear(int argc, char *argv[])
{
    engine.msgFpga_usb_irq_clear();
    return 0;
}
#ifdef FUNC_WAITING
static int cmd_shell_fpgaLed(int argc, char *argv[])
{
    int i32_return = 0;
    if(argc != 2)
    {
        ERR("parameter must = 2\n");
        i32_return = -1;
        goto out;
    }

    const char * ci8_par[2] = {"off", "on"};
    int8_t i8_index = cmd_charListGet(argv[1], ci8_par, 2);
    if(i8_index == -1)
    {
        ERR("paramter error: [%s]\n", argv[1]);
        i32_return = -1;
        goto out;
    }
    engine.msgFpgaLed(i8_index);
out:

    return i32_return;
}
static int cmd_shell_fpgaRbIo(int argc, char *argv[])
{
    int i32_return = 0;
    if(argc < 2)
    {
        ERR("parameter must >= 2\n");
        i32_return = -1;
        goto out;
    }

    const char * ci8_par[2] = {"write", "read"};
    int8_t i8_index = cmd_charListGet(argv[1], ci8_par, 2);
    if(i8_index == -1)
    {
        ERR("paramter error: [%s]\n", argv[1]);
        i32_return = -1;
        goto out;
    }
    if(i8_index == 0)
    {
        uint32_t u32_data = atol(argv[2]);
        engine.msgRfIo(i8_index, u32_data);
    }
    else
    {
        engine.msgRfIo(i8_index, 0);
        sleep(1);
        engineValStr *pstr_engine = engine.engineValGet();
        INFO("read rf io status = %d\n", pstr_engine->str_rfVal.str_gpio.u32_data);
    }
out:

    return i32_return;
}
static int cmd_shell_fpgaFft(int argc , char* argv[])
{
    int i32_return = 0;
    if(argc != 2)
    {
        ERR("parameter must = 2\n");
        i32_return = -1;
        goto out;
    }

    uint16_t u16_point = atol(argv[1]);
    engine.msgFpgaFft(u16_point);

out:
    return i32_return;
}
static int cmd_shell_rbUpdate(int argc , char* argv[])
{
    int i32_return = 0;
    if(argc != 1)
    {
        ERR("parameter must = 1\n");
        i32_return = -1;
        goto out;
    }
    updateFileStr str_update;

    engine.msgRbUpdate(&str_update);

out:
    return i32_return;
}
static int cmd_shell_fpgaSimulate(int argc , char* argv[])
{
    int i32_return = 0;
    struct fpgaCtl_simulate str_simulate;
    if(argc > 5)
    {
        ERR("parameter must <= 5\n");
        i32_return = -1;
        goto out;
    }
    if(argc == 5)
    {
        uint32_t u32_str = atol(argv[1]);
        cmd_freqGet(argv[1], (uint64_t *)&u32_str);
        uint32_t u32_stop = atol(argv[2]);
        cmd_freqGet(argv[2], (uint64_t *)&u32_stop);
        uint16_t u16_point = atol(argv[3]);
        uint32_t u32_changeTime = atol(argv[4]);


        str_simulate.u32_str = u32_str;
        str_simulate.u32_stop = u32_stop;
        str_simulate.u16_point = u16_point;
        str_simulate.u32_changeTime  = u32_changeTime;
        str_simulate.b_start = true;
    }
    else if (argc == 2)
    {
        const char * ci8_par[1] = {"stop"};
        int8_t i8_index = cmd_charListGet(argv[1], ci8_par, 1);
        if(i8_index == -1)
        {
            ERR("paramter error: [%s]\n", argv[1]);
            i32_return = -1;
            goto out;
        }
        str_simulate.u32_str = false;
    }
    engine.msgFpgaSimulate(&str_simulate);
out:
    return i32_return;
}
static int cmd_shell_getIqLow(int argc,char * argv[])
{
    engine.msgGetIqLow();
    return 0;
}
static int cmd_shell_fpgaWindow(int argc, char *argv[])
{
    int32_t i32_return = 0;
    if(argc != 2)
    {
        ERR("parameter must = 2\n");
        i32_return = -1;
        goto out;
    }
    const char * ci8_par[7] = {"rect", "ham", "han", "blackman", "tri", "kaiser", "flattop"};
    int8_t i8_index = cmd_charListGet(argv[1], ci8_par, 7);
    if(i8_index == -1)
    {
        ERR("parameter error :[%s]", argv[1]);
        goto out;
    }
    engine.msgFpgaWindow((windowTypeEnum)i8_index);
out:
    return i32_return;
}


#ifdef USE_DISPLAY_DRV
static int cmd_shell_disPrint(int argc, char *argv[])
{
    int i32_return = 0;
    if(argc != 1)
    {
        ERR("parameter must = 1\n");
        i32_return = -1;
        goto out;
    }
    display.printBuf();
out:
    return i32_return;
}

static int cmd_shell_disInit(int argc, char *argv[])
{
    int i32_return = 0;
    if(argc != 1)
    {
        ERR("parameter must = 1\n");
        i32_return = -1;
        goto out;
    }
    fpga.displayInit();
out:
    return i32_return;
}
static int cmd_shell_displayOnOff(int argc, char *argv[])
{
    int i32_return = 0;
    if(argc != 2)
    {
        ERR("parameter must = 2\n");
        i32_return = -1;
        goto out;
    }
    const char * ci8_par[2] = {"off", "on"};
    int8_t i8_index = cmd_charListGet(argv[1], ci8_par, 2);
    if(i8_index == -1)
    {
        ERR("paramter error: [%s]\n", argv[1]);
        i32_return = -1;
        goto out;
    }
    bool b_en = i8_index;
    display.displayOnOff(b_en);
out:
    return i32_return;
}
#endif
static int cmd_shell_fpgaDetectiontype(int argc, char *argv[])
{
    int32_t i32_return = 0;
    if(argc != 2)
    {
        ERR("parameter must = 2\n");
        i32_return = -1;
        goto out;
    }
    uint16_t u16_frameCount = atol(argv[1]);
    engine.msgFpga_ui_det_type(u16_frameCount);
out:
    return i32_return;
}
static int cmd_shell_status(int argc, char *argv[])
{
    char file_buf[100];
    pid_t sdr_pid = getpid();
    sprintf(file_buf, "/proc/%d/status", sdr_pid);
    FILE *file_index = NULL;
    if((file_index = fopen(file_buf, "r")) != NULL)
    {
        while(fgets(file_buf, sizeof(file_buf), file_index) != NULL)
        {
            printf("%s", file_buf);
        }
        fclose(file_index);
    }
    system("free");

    return 0;
}
static int cmd_shell_barometer(int argc, char *argv[])
{
    int i32_return = 0;
    if(argc != 1)
    {
        ERR("parameter must = 1\n");
        i32_return = -1;
        goto out;
    }
    barometerStr str_baro;
    memset(&str_baro, 0, sizeof(barometerStr));
    if(engine.msgGetBarometer(&str_baro) == STATE_SUCCEEDED)
    {
        PRINT("get baro: temperature -> %f, pressure -> %f, evelvation -> %f\n",
                str_baro.f32_temp, str_baro.f32_pressure, str_baro.f32_elevation);
        UNIT_RETURN("succeeded!\n");
        return 0;
    }
out:
    UNIT_RETURN("failed!\n");
    return i32_return;
}

static int cmd_shell_rf_temp(int argc, char *argv[])
{
    int i32_return = 0;
    if(argc != 1)
    {
        ERR("parameter must = 1\n");
        i32_return = -1;
        goto out;
    }
    float f32_temp;
    // if(engine.msgGetRfTemp(&f32_temp) == STATE_SUCCEEDED)
    // {
    //     PRINT("RF temperature is %f\n", f32_temp);
    //     UNIT_RETURN("succeeded!\n");
    //     return 0;
    // }
out:
    UNIT_RETURN("failed!\n");
    return i32_return;
}
static int cmd_shell_rf_xtal(int argc, char *argv[])
{
    int i32_return = 0;
    if(argc != 2)
    {
        ERR("parameter must = 2\n");
        i32_return = -1;
        goto out;
    }
    uint16_t xtal = atol(argv[1]);
    if(xtal > 255)
    {
        ERR("The range about XTAL is 0 ~ 255!");
    }
    if(engine.msgSend_rf_xtal(xtal) == STATE_SUCCEEDED)
    {
        UNIT_RETURN("succeeded!\n");
        return 0;
    }
out:
    UNIT_RETURN("failed!\n");
    return i32_return;
}
static int cmd_shell_tx(int argc, char *argv[])
{
    int32_t i32_return = 0;
    if((argc < 4) || (argc > 7))
    {
        PRINT("error:the range of input parameter is 4~7\n");
        return -1;
    }
    const char * ci8_par[3] = {" ","p1", "p2"};
    int8_t i8_index = cmd_charListGet(argv[1], ci8_par, 3);
    if(i8_index == -1)
    {
        PRINT("error:paramter error: [%s]\n", argv[1]);
        i32_return = -1;
        goto out;
    }
    float f32_amp = atof(argv[2]);
    float f32_ampMaximum = i8_index ? 109.75f : 121.25f;
    uint32_t u32_freqMinimum = i8_index ? 0 : 60ULL * MHZ;
    if((f32_amp > f32_ampMaximum) || (f32_amp < 0))
    {
        PRINT("error: the range of output power at port 1 is [0 ~ %f]dBm(0.25dB steps)\n", f32_ampMaximum);
        goto out;
    }

    uint64_t u64_strFreq = 0;
    cmd_freqGet(argv[3], &u64_strFreq);
    if((u64_strFreq < u32_freqMinimum) || (u64_strFreq > 6ULL * GHZ))
    {
        PRINT("error: the range of output frequency at port 1 is [%dHz ~ 6GHz](1Hz steps)\n", u32_freqMinimum);
        goto out;
    }
    uint64_t u64_stopFreq = 0;
    uint16_t u16_point = 1;
    uint16_t u16_delay = 0;
    if(argc > 4)
    {
        cmd_freqGet(argv[4], &u64_stopFreq);
        if((u64_stopFreq < u32_freqMinimum) || (u64_strFreq > 6ULL * GHZ))
        {
            PRINT("error: the range of output frequency at port 1 is [%dHz ~ 6GHz](1Hz steps)\n", u32_freqMinimum);
            goto out;
        }
        u16_point = atol(argv[5]);
        if(abs((int64_t)(u64_stopFreq - u64_strFreq) / u16_point) < 1)
        {
            PRINT("error: sweep point should max enough to support least 1Hz sweep step.\n");
            goto out;
        }
        if(argc == 7)
        {
            u16_delay = atol(argv[6]);
            if(u16_delay < 100)
            {
                PRINT("error: The delay time between two frequency is least 100 us\n");
                goto out;
            }
        }
    }
    // txrxStr str_tx =
    // {
    //     .u8_port = i8_index,
    //     .f32_amp = f32_amp,
    //     .u64_strFreq = u64_strFreq,
    //     .u64_stopFreq = u64_stopFreq,
    //     .u16_point = u16_point,
    //     .u16_delay = u16_delay,
    // };
    // engine.msgSendTransmitter(&str_tx);

    engine.tx_control(true);

out:
    UNIT_RETURN("failed!\n");
    return i32_return;
}
static int cmd_shell_rx(int argc, char *argv[])
{
    int32_t i32_return = 0;
    if((argc < 4) || (argc > 7))
    {
        ERR("the range of input parameter is 4~7\n");
        return -1;
    }
    const char * ci8_par[3] = {" ", "p1", "p2"};
    int8_t i8_index = cmd_charListGet(argv[1], ci8_par, 3);
    if(i8_index == -1)
    {
        ERR("paramter error: [%s]\n", argv[1]);
        i32_return = -1;
        goto out;
    }
    uint64_t u64_strFreq = 0;
    cmd_freqGet(argv[3], &u64_strFreq);
    uint64_t u64_maximumFreq = i8_index ? 6ULL * GHZ : 14500ULL * GHZ;
    if(u64_strFreq > u64_maximumFreq)
    {
#if __SIZEOF_POINTER__ == 8
        PRINT("error: input frequency range at port[%d] : 0Hz ~ %luHz\n",
                i8_index  == 2 ? 2: 1,
                u64_maximumFreq);
#else
        PRINT("error: input frequency range at port[%d] : 0Hz ~ %lluHz\n",
                i8_index  == 2? 2: 1,
                u64_maximumFreq);
#endif
    }

    float f32_amp = atoi(argv[2]);
    /**
     *  ad9361 gain range:
     *  70MHz~1.3GHz -1~73
     *  1.3GHz~4GHz -3~71
     *  4GHz~6GHz -10~62
     *
     *  actually frequency:
     *  0 ~ 150MHz  -> ad9361: 2.6GHz -> -3~71
     *  150MHz~6GHZ -> gain range
     *  6GHZ~14.5GHz -> ad9361:2.5GHz -> -3~71
     *  =>
     *  0~150MHz -> -3 ~71  p1 31.5  p2 20
     *  150MHz -> 1.3GHz -1 ~73
     *  1.3GHz~4GHz -> -3 ~71
     *  4GHz~6GHz -> -10~62
     *  6GHz~14.5GHz -> -3 ~71
     */
    float f32_ampMinimum, f32_ampMaximum;
    float f32_attThreshold = i8_index ? 20.0f : 31.5f;
    if((u64_strFreq <= 150ULL * MHZ))
    {
        f32_ampMinimum = -3 + f32_attThreshold;
        f32_ampMaximum = 71 + f32_attThreshold;
    }else if((u64_strFreq > 150ULL * MHZ) && (u64_strFreq <= 1300ULL * MHZ))
    {
        f32_ampMinimum = -1 + f32_attThreshold;
        f32_ampMaximum = 73 + f32_attThreshold;
    }else if((u64_strFreq > 1300ULL * MHZ) && (u64_strFreq <= 4000ULL * GHZ))
    {
        f32_ampMinimum = -3 + f32_attThreshold;
        f32_ampMaximum = 71 + f32_attThreshold;
    }if((u64_strFreq > 4000ULL * MHZ) && (u64_strFreq <= 6000ULL * GHZ))
    {
        f32_ampMinimum = -10 + f32_attThreshold;
        f32_ampMaximum = 62 + f32_attThreshold;
    }else
    {
        f32_ampMinimum = -3 + f32_attThreshold;
        f32_ampMaximum = 71 + f32_attThreshold;
    }
    if((f32_amp < f32_ampMinimum) || (f32_amp > f32_ampMaximum))
    {
        PRINT("error: The range of output is [%f ~ %f]\n", f32_ampMinimum, f32_ampMaximum);
        goto out;
    }



    uint64_t u64_stopFreq = 0;
    uint16_t u16_point = 1;
    uint16_t u16_delay = 0;
    if(argc > 4)
    {
        cmd_freqGet(argv[4], &u64_stopFreq);
        if(u64_stopFreq > u64_maximumFreq)
        {
#if __SIZEOF_POINTER__ == 8
            PRINT("error: input frequency range at port[%d] : 0Hz ~ %luHz\n",
                    i8_index == 2? 2: 1,
                    u64_maximumFreq);
#else
            PRINT("error: input frequency range at port[%d] : 0Hz ~ %lluHz\n",
                    i8_index == 2? 2: 1,
                    u64_maximumFreq);
#endif
        }
        u16_point = atol(argv[5]);
        if(abs((int64_t)(u64_stopFreq - u64_strFreq) / u16_point) < 1)
        {
            PRINT("error: sweep point should max enough to support least 1Hz sweep step.\n");
            goto out;
        }
        if(argc == 7)
        {
            u16_delay = atol(argv[6]);
            if(u16_delay < 100)
            {
                PRINT("error: The delay time between two frequency is least 100 us\n");
                goto out;
            }
        }
    }
    // txrxStr str_recv =
    // {
    //     .u8_port = i8_index,
    //     .f32_amp = f32_amp,
    //     .u64_strFreq = u64_strFreq,
    //     .u64_stopFreq = u64_stopFreq,
    //     .u16_point = u16_point,
    //     .u16_delay = u16_delay,
    // };
    // if(engine.msgSendReceiver(&str_recv) == STATE_SUCCEEDED)
    // {
    //     UNIT_RETURN("succeeded!\n");
    //     return 0;
    // }
out:
    UNIT_RETURN("failed!\n");
    return i32_return;
}
static int cmd_shell_adcBandwidth(int argc, char *argv[])
{
    int i32_return = 0;
    if(argc != 3)
    {
        ERR("parameter must = 3\n");
        i32_return = -1;
        goto out;
    }
    const char * ci8_par[2] = {"tx", "rx"};
    int8_t i8_index = cmd_charListGet(argv[1], ci8_par, 2);
    if(i8_index == -1)
    {
        ERR("paramter error: [%s]\n", argv[1]);
        i32_return = -1;
        goto out;
    }
    uint64_t u64_freq = 0;
    cmd_freqGet(argv[2], &u64_freq);
    if((u64_freq < 200ULL * KHZ) || (u64_freq > 56ULL * MHZ))
    {
        ERR("freq out of range\n");
        i32_return = -1;
        goto out;
    }
    // rfBwStr str_bw =
    // {
    //     .u32_freq = u64_freq,
    //     .b_isRx = i8_index,
    // };
    // if(engine.msgSendRfBw(&str_bw) == STATE_SUCCEEDED)
    // {
    //     UNIT_RETURN("succeeded!\n");
    //     return 0;
    // }
#if __SIZEOF_POINTER__ == 4
    INFO("set adc analog [%s] filter = %llu\n", i8_index ? "rx" : "tx" ,u64_freq);
    // rfBoard.rfBw(u64_freq, i8_index);
#endif
out:
    UNIT_RETURN("failed!\n");
    return i32_return;
}
static int cmd_shell_adc_samp_rate(int argc, char *argv[])
{
    int i32_return = 0;
    if(argc != 3)
    {
        ERR("parameter must = 3\n");
        i32_return = -1;
        goto out;
    }
    const char * ci8_par[2] = {"tx", "rx"};
    int8_t i8_index = cmd_charListGet(argv[1], ci8_par, 2);
    if(i8_index == -1)
    {
        ERR("paramter error: [%s]\n", argv[1]);
        i32_return = -1;
        goto out;
    }
    uint64_t u64_freq = 0;
    cmd_freqGet(argv[2], &u64_freq);
    if((u64_freq < 218ULL * KHZ) || (u64_freq > 61440000))
    {
        ERR("freq out of range\n");
        i32_return = -1;
        goto out;
    }
    rfBwStr samp_rate =
    {
        .u32_freq = u64_freq,
        .b_isRx = i8_index,
    };
    if(engine.msgSend_rf_sample_rate(&samp_rate) == STATE_SUCCEEDED)
    {
        UNIT_RETURN("succeeded!\n");
        return 0;
    }
out:
    UNIT_RETURN("failed!\n");
    return i32_return;
}
static int cmd_shell_rx_gain(int argc, char *argv[])
{
    int i32_return = 0;
    if(argc != 2)
    {
        ERR("parameter must = 2\n");
        i32_return = -1;
        goto out;
    }
    uint8_t val = atoi(argv[1]);

    rfBoard.rx_ext_amp(val, true);
out:
    UNIT_RETURN("failed!\n");
    return i32_return;
}
static int cmd_update(int argc, char *argv[])
{
#define UPDATE_FILE_PATH    "/var/run/media/mmcblk0p1/"
    if(engine.msg_send_update(UPDATE_FILE_PATH) == STATE_SUCCEEDED)
    {
        UNIT_RETURN("succeeded!\n");
        return 0;
    }
    UNIT_RETURN("failed!\n");
    return -1;
}
static int cmd_shell_demo(int argc, char *argv[])
{
    int32_t i32_return = 0;
    demoTypeEnum  en_type = EN_NONE;
    if(argc != 2)
    {
        ERR("parameter must = 2\n");
        i32_return = -1;
        goto out;
    }

    const char * ci8_par[5] = {"am","fm","ssb","cw","of"};
    int8_t i8_index = cmd_charListGet(argv[1], ci8_par, 5);
    if(i8_index == -1)
    {
        ERR("paramter error: [%s]\n", argv[1]);
        i32_return = -1;
        goto out;
    }
    bool b_start = false;
    switch(i8_index)
    {
        case 0:
        {
            b_start = true;
            en_type = EN_AM;
        }break;
        case 1:
        {
            b_start = true;
            en_type = EN_FM;
        }break;
        case 2:
        {
            b_start = true;
            // en_type = EN_SSB;
        }break;
        case 3:
        {
            b_start = true;
            en_type = EN_CW;
        }break;
        case 4:
        {
            b_start = true;
            en_type = EN_NONE;
        }break;
        default:break;
    }

    if(b_start == true)
    {
#if __SIZEOF_POINTER__ == 4        
        engine.msg_dma_start(false);
#endif        
        // engine.msgDemoStart(en_type);
    }
out:

    return i32_return;
}
#define PLAY_BUF_SIZE   (4410)
#define PI      (3.141592653f)
static int cmd_play_test(int argc, char *argv[])
{
    int32_t *buf = (int32_t *)malloc(PLAY_BUF_SIZE * sizeof(int32_t) * 2);

    ASSERT(buf != NULL);
    float f = 600.0f;
    unsigned int rate = 44100;
    double temp = 2 * PI * f / (double)rate;
    for(uint32_t i = 0; i < PLAY_BUF_SIZE; i++)
    {
        int32_t temp1 = cos(i * temp) * 0x70000000;
        int32_t temp2 = sin(i * temp) * 0x70000000;
        buf[2 *i] = temp1 ;
        buf[2 *i + 1] = temp2;
    }

#if __SIZEOF_POINTER__ == 8
    int err;
    snd_pcm_t *playback_handle; //PCM流 句柄
    snd_pcm_hw_params_t *hw_params;//PCM流设置参数
    //以输出流的方式打开
    if ((err = snd_pcm_open (&playback_handle, "default", SND_PCM_STREAM_PLAYBACK, 0)) < 0) {
            fprintf (stderr, "cannot open audio device %s (%s)\n",
                     argv[1],
                     snd_strerror (err));
            return (1);
    }

    //申请参数结构内存
    if ((err = snd_pcm_hw_params_malloc (&hw_params)) < 0) {
            fprintf (stderr, "cannot allocate hardware parameter structure (%s)\n",
                     snd_strerror (err));
            return (1);
    }

    //获取目前的参数
    if ((err = snd_pcm_hw_params_any (playback_handle, hw_params)) < 0) {
            fprintf (stderr, "cannot initialize hardware parameter structure (%s)\n",
                     snd_strerror (err));
            return (1);
    }

    //左右声道交替采样
    if ((err = snd_pcm_hw_params_set_access (playback_handle, hw_params, SND_PCM_ACCESS_RW_INTERLEAVED)) < 0) {
            fprintf (stderr, "cannot set access type (%s)\n",
                     snd_strerror (err));
            return (1);
    }
    //16位pcm,小端模式
    if ((err = snd_pcm_hw_params_set_format (playback_handle, hw_params, SND_PCM_FORMAT_S32_LE)) < 0) {
            fprintf (stderr, "cannot set sample format (%s)\n",
                     snd_strerror (err));
            return (1);
    }
    //采样数据 44.1k
    if ((err = snd_pcm_hw_params_set_rate_near (playback_handle, hw_params, &rate, 0)) < 0) {
            fprintf (stderr, "cannot set sample rate (%s)\n",
                     snd_strerror (err));
            return (1);
    }
    int frames = 1024;
    int dir = 0;
    if ((err = snd_pcm_hw_params_set_period_size_near (playback_handle, hw_params, (snd_pcm_uframes_t *)&frames, &dir)) < 0) {
            fprintf (stderr, "cannot set period size (%s)\n",
                     snd_strerror (err));
            return (1);
    }
    int buffer_size = 1024 * 5;
    if ((err = snd_pcm_hw_params_set_buffer_size_near (playback_handle, hw_params, (snd_pcm_uframes_t *)&buffer_size)) < 0) {
            fprintf (stderr, "cannot set buffer size (%s)\n",
                     snd_strerror (err));
            return (1);
    }
    //双通道输出
    if ((err = snd_pcm_hw_params_set_channels (playback_handle, hw_params, 2)) < 0) {
            fprintf (stderr, "cannot set channel count (%s)\n",
                     snd_strerror (err));
            return (1);
    }
    //将参数应用于硬件
    if ((err = snd_pcm_hw_params (playback_handle, hw_params)) < 0) {
            fprintf (stderr, "cannot set parameters (%s)\n",
                     snd_strerror (err));
            return (1);
    }
    //释放参数缓存
    snd_pcm_hw_params_free (hw_params);

    //获取设备权限
    if ((err = snd_pcm_prepare (playback_handle)) < 0) {
            fprintf (stderr, "cannot prepare audio interface for use (%s)\n",
                     snd_strerror (err));
            return (1);
    }

    //发送数据流
    for(uint16_t i = 0; i < 20; i++)
    if ((err = snd_pcm_writei (playback_handle, buf, PLAY_BUF_SIZE )) != PLAY_BUF_SIZE ) {
            fprintf (stderr, "write to audio interface failed (%s)\n",
                     snd_strerror (err));
            exit (1);
    }
    snd_pcm_drain(playback_handle);
    //关闭设备
    snd_pcm_close (playback_handle);
    free(buf);
#else
    audio.playback_open();
    for(uint16_t i = 0; i < 20; i++)
    audio.play((uint8_t *)buf, PLAY_BUF_SIZE); 

    audio.waiting_complete(); 
#endif

    //UNIT_RETURN("failed!\n");
    return 0;
}
static int cmd_shell_fpgaDdsFreq(int argc, char *argv[])
{
    int32_t i32_return = 0;
    if(argc != 2)
    {
        ERR("parameter must = 2\n");
        i32_return = -1;
        goto out;
    }
    uint64_t u64_freq = 0;
    cmd_freqGet(argv[1], &u64_freq);
    if((u64_freq < 1 * KHZ) || (u64_freq > 250 * MHZ))
    {
        ERR("freq out of range\n");
        i32_return = -1;
        goto out;
    }
    engine.msgFpga_change_dds(u64_freq);
out:
    return i32_return;
}
static int cmd_shell_gaswin(int argc, char *argv[])
{
    int32_t i32_return = 0;
    if(argc != 2)
    {
        ERR("parameter must = 2\n");
        i32_return = -1;
        goto out;
    }
    float  alpha = atof(argv[1]);
    fpga.gas_alpha_set(alpha);
    engine.msgFpga_ui_win(WINDOW_RECTANGULAR);
    engine.msgFpga_ui_win(WINDOW_GAUSSIAN);
out:
    return i32_return;
}
static int cmd_shell_ui_start(int argc, char *argv[])
{
    system("./kcsdr_ui&");
    return 0;
}
static int cmd_shell_demo_bw(int argc, char *argv[])
{
    int32_t i32_return = 0;
    if(argc != 2)
    {
        ERR("parameter must = 2\n");
        i32_return = -1;
        goto out;
    }
    uint64_t  bw = 0;
    cmd_freqGet(argv[1], &bw);

    engine.demodulation_bw(bw);
out:
    return i32_return;
}
static int cmd_shell_interferometer(int argc, char *argv[])
{
    int32_t i32_return = 0;
    if(argc != 2)
    {
        ERR("parameter must = 2\n");
        i32_return = -1;
        goto out;
    }

    const char * ci8_par[2] = {"stop","start"};
    int8_t i8_index = cmd_charListGet(argv[1], ci8_par, 2);
    if(i8_index == -1)
    {
        ERR("paramter error: [%s]\n", argv[1]);
        i32_return = -1;
        goto out;
    }
    if(i8_index)
    {
        engine.interferometer_start();
    }
    else
    {
        engine.interferometer_stop();
    }
out:

    return i32_return;
}
static int cmd_shell_usb_source(int argc, char *argv[])
{
    int32_t i32_return = 0;
    if(argc != 2)
    {
        ERR("parameter must = 2\n");
        i32_return = -1;
        goto out;
    }
    uint8_t source = atoi(argv[1]);

    printf("source = %d\n", source );

    uint8_t set = 0;

    if(source == 0)
    {
        set =  USB_DATA_OUT_SOURCE_DDS;
    }
    else if(source == 1)
    {
        set =  USB_DATA_OUT_SOURCE_FIX;
    }
    else if(source == 2)
    {
        set = USB_DATA_OUT_SOURCE_TEST;
    }
    fpga.adc_rx_source_select(set);
out:
    return i32_return;    
}
#endif
static int cmd_shell_lo_lev(int argc, char *argv[])
{
    if(argc != 2)
    {
        SHELL_OUT("\nusage: %s <lev>\n\n"
        "-lev : output lev of lo(0~63)\n", argv[0]);

        return 1;
    }
    uint8_t lev = atoi(argv[1]);

    if(lev <= 63)
    {
        SHELL_OUT("set output level of lo: %d\n", lev);
        rfBoard.lo_lev(lev);
    }
    else
    {
        SHELL_OUT("lev out of range!(0~63)\n");
    }

    return 0;
}
static int cmd_shell_limit_rssi(int argc, char *argv[])
{
    if(argc != 3)
    {
        SHELL_OUT("\nusage: %s <high> <range>\n" , argv[0]);

        return 1;
    }

    cal.limit_rssi_set(atof(argv[1]), atof(argv[2]));

    return 0;
}
static int cmd_shell_limit_fft(int argc, char *argv[])
{
    if(argc != 3)
    {
        SHELL_OUT("\nusage: %s <high> <range>\n" , argv[0]);

        return 1;
    }

    cal.limit_fft_set(atof(argv[1]), atof(argv[2]));

    return 0;
}
static int cmd_shell_limit_field(int argc, char *argv[])
{
    if(argc != 3)
    {
        SHELL_OUT("\nusage: %s <high> <range>\n" , argv[0]);

        return 1;
    }

    cal.limit_field_set(atof(argv[1]), atof(argv[2]));

    return 0;
}
static int cmd_shell_fpga_rst(int argc, char *argv[])
{
    SHELL_OUT("reset fpga!\n");

    fpga.sysInit();

    return 0;
}
static int cmd_shell_fft_frame(int argc, char *argv[])
{
    int32_t i32_return = 0;
    if(argc != 2)
    {
        ERR("parameter must = 2\n");
        i32_return = -1;
        goto out;
    }
    uint32_t frame = atoi(argv[1]);
    uint32_t value = frame;
    DEBUG("frame = %d\n", frame);

    fpga.ui_fft_point(value);
out:
    return i32_return;
}
#if TEMP_TEST
extern void rx_sweep_freq(uint64_t freq, int8_t att, int8_t examp, int8_t ifgain);
static int cmd_shell_rx_freq(int argc, char *argv[])
{
    if(argc < 2)
    {
        SHELL_OUT("\nusage: %s <freq> [att] [examp] [ifgain]\n" , argv[0]);

        return 1;
    }
    static int8_t att = 0;
    static int8_t examp = 0;
    static int8_t ifgain = 0;

    uint64_t freq = atoll(argv[1]) * 1000000;

    if(argc > 2)
    {
        att = atoi(argv[2]);
        examp = atoi(argv[3]);
        ifgain = atoi(argv[4]);
    }

    rx_sweep_freq(freq, att, examp, ifgain);

    return 0;
}
static int cmd_shell_temp(int argc, char *argv[])
{
    if(argc != 1)
    {
        SHELL_OUT("\nusage: %s\n" , argv[0]);

        return 1;
    }
    float adc_temp, rf_temp;

    engine.msgGetRfTemp(&adc_temp, &rf_temp);
    printf("temp:rb->%f,adc->%f\n",
    rf_temp, adc_temp);

    barometerStr str_baro;
    memset(&str_baro, 0, sizeof(str_baro));
    engine.msgGetBarometer(&str_baro);
    printf("temp:mb->%f,cpu->%f\n", 
    str_baro.f32_temp, str_baro.cpu_temp);

    struct voltage vol;

    engine.msg_send_voltage(&vol);
    printf("vol:usb->%f,pin->%f,vbta->%f\n",
    (float)vol.usb / 1000, (float)vol.pin / 1000,(float)vol.vbta / 1000);

    return 0;
}
#endif
static bool cmd_threadCreate(void)
{
    bool b_return = true;

    b_return = shell.threadCreate();

    return b_return;
}
static int cmd_shell_stop(int argc, char *argv[])
{
#if TEMP_TEST    
    fft_trigger trigger = 
    {
        .is_start = false,
        .is_double_chan = true,
    };
    eth.fft_channel_trigger(&trigger);
#endif    
    eth.free();
    shell.restore();
    engine.stop();
    return 0;
}
static bool cmd_dataInit(void)
{
    bool b_return = true;

    shell_strInit();
    shell.dataInit();

#ifdef FUNC_WAITING
    shell.addCmd(cmd_shell_fpgaFft, "fft", "get fft data");
    shell.addCmd(cmd_shell_fpgaLed, "led", "control led");
    shell.addCmd(cmd_shell_fpgaDetectionSize, "detection", "set detection");
    shell.addCmd(cmd_shell_getIqLow, "iq", "get iq low speed data");
    shell.addCmd(cmd_shell_fpgaSimulate, "simulate", "set fpga simulate value");
    shell.addCmd(cmd_shell_fpgaWindow, "win", "rect / ham / han/ blackman / tri /kaiser / flattop");
    shell.addCmd(cmd_shell_fpgaRbIo, "rf_io", "rf_io read / write xxx");
    shell.addCmd(cmd_shell_rbUpdate, "rf_update", "update the rf board");
#ifdef USE_DISPLAY_DRV
    shell.addCmd(cmd_shell_disPrint, "disprint", "display the framebuffer");
    shell.addCmd(cmd_shell_disInit, "disInit", "initialization the display device");
    shell.addCmd(cmd_shell_displayOnOff, "dis", "dis on / off");
#endif
    /// system control
    shell.addCmd(cmd_shell_sysinfo, "sysinfo", "display system information");
    shell.addCmd(cmd_shell_status, "status", "Display the status of this process");
    shell.addCmd(cmd_play_test, "play", "Play sine wave to speaker");
    shell.addCmd(cmd_shell_demo, "demo", "start demodulation");
    shell.addCmd(cmd_shell_demo_bw, "demo_bw", "set demodulation bw");
    shell.addCmd(cmd_shell_interferometer, "inter", "start or stop interferometer");

    /// controller board
    shell.addCmd(cmd_shell_barometer, "baro", "get barometer value");

    /// rf board
    shell.addCmd(cmd_shell_tx, "tx", "tx p1/p2 [ampvalue(p1:0~121.25,p2:0~109.75)] [freq] <[stop freq] [point] [delay]>");
    shell.addCmd(cmd_shell_rx, "rx", "rx p1/p2 [ampvalue] [freq] <[stop freq] [point] [delay]>");
    shell.addCmd(cmd_shell_rf_temp, "rftemp", "get the temperature about RF board");
    shell.addCmd(cmd_shell_rf_xtal, "rf_xtal", "set the offset about XTAL");
    shell.addCmd(cmd_shell_adcBandwidth, "bw", "bw tx/rx [freq](200KHz~56MHz)");
    shell.addCmd(cmd_shell_adc_samp_rate, "samp_rate", "samp_rate tx/rx [freq](218KHz~61.44MHz)");
    shell.addCmd(cmd_shell_rx_gain, "rx_gain", "rx_gain control");

    /// fpga
    shell.addCmd(cmd_shell_irq_clear, "usb_clear", "clear usb interrupt flag");
    shell.addCmd(cmd_shell_fpgaDdsFreq, "dds", "set dds freq");
    shell.addCmd(cmd_shell_fpgaDetectiontype, "det", "set detection type");
    shell.addCmd(cmd_shell_gaswin, "gas", "set gaussian window alpha value");
    shell.addCmd(cmd_shell_usb_source, "usb_s", "set usb3.0 source");
    
    

    /// system
    shell.addCmd(cmd_update, "update", "update system");
    shell.addCmd(cmd_shell_ui_start, "ui", "starting ui");
#endif
    shell.addCmd(cmd_shell_stop, "q", "stop engine running");
    shell.addCmd(cmd_shell_lo_lev, "lo_lev", "set the output level for lo");
    shell.addCmd(cmd_shell_limit_rssi, "lr", "set the limit for rssi");
    shell.addCmd(cmd_shell_limit_fft, "lfft", "set the limit for fft");
    shell.addCmd(cmd_shell_limit_field, "lfield", "set the limit for field");
    shell.addCmd(cmd_shell_fpga_rst, "rst", "reset fpga");
    shell.addCmd(cmd_shell_fft_frame, "fft_frame", "set fft frame");
    
    #if TEMP_TEST
    shell.addCmd(cmd_shell_rx_freq, "rx", "set rx freq");
    shell.addCmd(cmd_shell_temp, "temp", "get temperature");
    #endif
    return b_return;
}

void cmd_strInit(void)
{
    cmd.dataInit = cmd_dataInit;
    cmd.threadCreate = cmd_threadCreate;
}
