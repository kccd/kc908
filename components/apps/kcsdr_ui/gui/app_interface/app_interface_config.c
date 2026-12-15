#include "app_interface_config.h"
#include "../app_config/app_cfg_sysset_basic.h"
#if __SIZEOF_POINTER__ == 4
#include "../../engineLib/engineLib.h"
#include "../../deviceDriver/display.h"
#endif
#include "../app_config/app_cfg_dcmt_basic.h"
#include <dlfcn.h>

#include <time.h>
#include <unistd.h>
#include <sys/reboot.h>

#define CONFIG_TRACE

#ifdef CONFIG_TRACE
#define TRACE printf
#else
#define TRACE(...)
#endif

#if __SIZEOF_POINTER__ == 4
struct user_custom custom;
static cable_loss cable_loss_;
static bool beep_mute = false;
#endif

static struct
{
  uint8_t ver_rb;
}config_val;

uint8_t rb_ver(void)
{
  return config_val.ver_rb;
}

#define LOG_BUF_SIZE        (4096)
#define BOOT_TIMES_FILE_PATH  ("/mnt/data/time_val")
static char log_buf[LOG_BUF_SIZE];
/*itf_set_system_time set time
 * param:cfg_sysset_time str_now_time
	 typedef struct
	 {
		  int tim_sec;			 Seconds.	[0-59]
		  int tim_min;			 Minutes.	[0-59]
		  int tim_hour;			* Hours.	[0-23]
		  int tim_mday;			* Day.		[1-31] *
		  int tim_mon;			* Month.	[1-12] *
		  int tim_year;			* Year  *   [1900-2099]
	 }cfg_sysset_time;
 * return :true set success,false set failed!
 */
bool itf_set_system_time(cfg_sysset_time str_now_time)
{
    bool ret = true;
    struct tm time =
    {
        .tm_year = str_now_time.tim_year - 1900,
        .tm_mon = str_now_time.tim_mon - 1,
        .tm_mday = str_now_time.tim_mday,
        .tm_hour = str_now_time.tim_hour,
        .tm_min = str_now_time.tim_min,
        .tm_sec = str_now_time.tim_sec
    };
    time_t t = mktime(&time);
    TRACE("set time: %s\n", asctime(localtime(
                    &t
                    )));
#if __SIZEOF_POINTER__ == 4
    if(engine_lib.time_set(&time) == false)
    {
        ret = false;
        TRACE("set time failed!\n");
    }
#endif
	return ret;
}
/* itf_setGetUsedTimeBootTimes  设置开机次数和总使用时间
 * usedTime总计设置时间，
 * bootTimes 总计使用次数
 * isSet  true  是设置上面两个参数
 * 			false是获取上面两个参数
 */
bool itf_setGetUsedTimeBootTimes(uint64_t *usedTime,uint16_t *bootTimes,bool isSet)
{
#if __SIZEOF_POINTER__ == 4
    bool ret = false;
    FILE *fp = NULL;
    struct
    {
        uint64_t used;
        uint16_t boot;
    }t_val;

    if(isSet)
    {
        fp = fopen(BOOT_TIMES_FILE_PATH, "w");
        if(!fp)
        {
            goto quick_exit;
        }

        t_val.used = *usedTime;
        t_val.boot = *bootTimes;
        if(fwrite(&t_val, 1, sizeof(t_val), fp) != sizeof(t_val))
        {
            goto quick_exit;
        }
    }
    else
    {
        fp = fopen(BOOT_TIMES_FILE_PATH, "r");
        if(!fp)
        {
            goto quick_exit;
        }
        if(fread(&t_val, 1, sizeof(t_val), fp) != sizeof(t_val))
        {
            goto quick_exit;
        }

        *usedTime = t_val.used;
        *bootTimes = t_val.boot;
    }

quick_exit:
    if(fp)
    {
        fclose(fp);
    }
    return ret;
#else
	if(isSet == false)
	{
		*usedTime = 10;
		*bootTimes = 10;
		printf_str("usedTime = %ld\n",*usedTime);
		printf_str("bootTimes = %d\n",*bootTimes);
	}
	else
	{
		printf_str("usedTime = %ld\n",*usedTime);
		printf_str("bootTimes = %d\n",*bootTimes);
	}
	return true;
#endif
}

/*itf_get_ct_ver_ifm Get current version information
 * param:NULL
 *update_ct_ver->ct_hard_rb_ver ->获取射频板的版本号.
 *update_ct_ver->ct_hard_rb_ver== 5 4G版本
 *update_ct_ver->ct_hard_rb_ver== 4
 *update_ct_ver->ct_hard_rb_ver== 3
 *update_ct_ver->ct_hard_rb_ver== 2
 *update_ct_ver->ct_hard_rb_ver== 1
 * return :information
 */
void itf_get_ct_ver_ifm(update_ct_ver_str *update_ct_ver)
{
#if __SIZEOF_POINTER__ == 4
    struct version ver;

    engine_lib.version_get(&ver);

	sprintf(update_ct_ver->ct_hard_mb_ver,"V%d",
			ver.mb
            );
	sprintf(update_ct_ver->ct_hard_rb_ver,"V%d "
    "ID-%02x%02x%02x%02x%02x%02x%02x%02x%02x%02x",
            ver.rb,
            ver.dvs_id[0],ver.dvs_id[1],
            ver.dvs_id[2],ver.dvs_id[3],
            ver.dvs_id[4],ver.dvs_id[5],
            ver.dvs_id[6],ver.dvs_id[7],
            ver.dvs_id[8],ver.dvs_id[9]
            );
	sprintf(update_ct_ver->ct_soft_linux_ver,"V%s",
            ver.sys_ver
            );
    if((ver.rb == 9) ){
        ver.rb = 4;
    }
    config_val.ver_rb = ver.rb;
//	sprintf(update_ct_ver->ct_soft_linux_ver,"V%d.%02d.%02d",
//            ver.engine / 10000, ver.engine % 10000 / 100, ver.engine % 100
//            );
//	sprintf(update_ct_ver->ct_soft_power_mb_ver,"V%d.%02d.%02d",
//            ver.pm / 10000, ver.pm % 10000 / 100, ver.pm % 100
//            );
//	sprintf(update_ct_ver->ct_soft_rb_ver,"V%d.%02d.%02d",
//            ver.rfm / 10000, ver.rfm % 10000 / 100, ver.rfm % 100
//            );
#endif
}

/*itf_get_update_ver_ifm Get update version information
 * param:addr->Return the first address of the string
 *languageEnum language: 0->english 1->chinese simplified
 * return :True: detected update file.flase :No update file detected
 */
bool itf_get_update_ver_ifm(uint32_t *addr ,languageEnum language)
{
    bool ret = true;

    int8_t status = 0;
    TRACE("wait file flag...\n");
#if __SIZEOF_POINTER__ == 4
    engine_lib.process_get(&status);
    TRACE("read status = %d\n", status);
    if(status > 0)
    {
    	memset(log_buf, 0, LOG_BUF_SIZE);
        engine_lib.log_get(log_buf, sizeof(log_buf));
        *addr = (uint32_t)log_buf;
        if(language)
        {
            *addr = (log_buf + 512);
        }
        TRACE("log:\n%s", log_buf);
    }
    else
    {
        ret = false;
    }
#else
	static char *string[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
		 {
		 	/// English
		 	{" Software ver:V1.2.3\n" " HardWare vre:MB-V12"},
		 	/// Chinese simplified
			{" 软件版本；V1.2.2;\n" " 硬件版本:MB-V12 软件版本:V1.2.2\n" " 硬件版本：MB-V12 软件版本：V1.2.2\n" " 硬件版本：MB-V12 软件版本：V1.2.2\n" " 硬件版本：MB-V12\
				软件版本：V1.2.2\n" " 硬件版本：MB-V12 软件版本：V1.2.2\n" " 硬件版本：MB-V12 软件版本：V1.2.2\n" " 硬件版本：MB-V12 软件版本：V1.2.2\n" " 硬件版本：MB-V12\
				软件版本：V1.2.2\n" " 硬件版本：MB-V12 软件版本：V1.2.2\n" " 硬件版本：MB-V12 软件版本：V1.2.2\n" " 硬件版本：MB-V12 软件版本：V1.2.2\n" " 硬件版本：MB-V12\
				软件版本：V1.2.2\n" " 硬件版本：MB-V12 软件版本：V1.2.2\n" " 硬件版本：MB-V12 软件版本：V1.2.2\n" " 硬件版本：MB-V12 软件版本：V1.2.2\n" " 硬件版本：MB-V12"},
		 	/// Chinese traditional
		 	{""},
		 };

	*addr= (uint32_t)(string[language][APP_CONFIG_NAME]);
	return true;
#endif


    return ret;
}
/*
 * 获取升级的版本号,格式为固定格式
 *
 */
char * itf_get_update_sw_ver(void)
{
#if __SIZEOF_POINTER__ == 4    
    return engine_lib.update_version();
#else    
    static char buf[7] = "V1.2.3";
    return buf;
#endif  
}
/*itf_get_update_progress_rate return progress rate
 * param:NULL
 * return :return progress rate
 */
int rate=0;
int itf_get_update_progress_rate(void)
{
#if __SIZEOF_POINTER__ == 4
    engine_lib.process_get(&rate);
    TRACE("get process = %d%%\n", rate);
#endif
	return rate;
}
/*itf_get_update_flag 启动升级的标志位
 * param:bool flag ==（true = >start update）
 * return :NULL
 */
#define START_UPDATE        "update"
void itf_get_update_flag(bool flag)
{
    if(flag == true)
    {
#if __SIZEOF_POINTER__ == 4
        engine_lib.update_set(START_UPDATE, strlen(START_UPDATE) + 1);
#endif
    }
}
/*itf_get_update_path 升级文件存在的路径
 * param:char *path  路径-》默认："/var/run/media/mmcblk0p1"
 * return :NULL
 */
void itf_get_update_path(char *path)
{
#if __SIZEOF_POINTER__ == 4
    engine_lib.update_set(path, strlen(path) + 1);
#endif
}

/*itf_reboot_system reboot system now(when update success)
 * param:bool reboot-->true --reboot system now
 * 					-->false -- not reboot
 * return :NULL
 */
void itf_reboot_system(bool is_reboot)
{
    if(is_reboot == true)
    {
        sync();
#if __SIZEOF_POINTER__ == 4
        engine_lib.reset();
#endif
        //system("reboot");
    }
}

/*itf_powerOFF_system
 * 关机的时候会调用该函数，提醒底层现在正在关机。。。
 * return :NULL
 */
void itf_powerOFF_system(void)
{
#if __SIZEOF_POINTER__ == 4
	engine_lib.power_off();
#endif
}
/*itf_TFT_light_set set TFT backlight
 * param:int light_num   value -->range->1-100
 * return :NULL
 */
void itf_TFT_light_set(int light_num)
{
#if __SIZEOF_POINTER__ == 4
    engine_lib.lcd_light(light_num);
#endif
}

/*itf_KEY_light_set set KEY backlight
 * param:int light_num   value -->range->1-100
 * return :NULL
 */
void itf_KEY_light_set(int light_num)
{
  TRACE("key light = %d\n",light_num);
#if __SIZEOF_POINTER__ == 4
  engine_lib.key_light(light_num);
#endif
}

/*itf_beep_sound //让蜂鸣器发声,
 * param:type :声音类型, 1:报警,后续待补充
 * 					    2:连续响两声，（响的时间长度和键盘按下后的时间长度一样）
 * 					    3：连续响三声，（响的时间长度和键盘按下后的时间长度一样）
 * return :NULL
 */
void itf_beep_sound(int type)
{
#if __SIZEOF_POINTER__ == 4
    if (beep_mute) {
        return;
    }
    engine_lib.beep_warn(type);
#endif
}
/*itf_beep_set set_beep
 * param:bool bat
 * 		  --(true = ON ,false = OFF)--
 * return :NULL
 */
void itf_beep_set(bool bat)
{
#if __SIZEOF_POINTER__ == 4
    beep_mute = !bat;
    engine_lib.buz(bat);
#endif
}

/*itf_get_vlg  voltage
 * param:
 *
 * return :voltage
 */
void itf_get_vlg(cfg_voltage * voltage)
{
#if __SIZEOF_POINTER__ == 4
    struct voltage vol = {0};
    if(engine_lib.voltage_get(&vol) == true)
    {
        voltage->battery_capacity = vol.capacity;
        voltage->battery_voltage = (float)vol.vbta / 1000;
        voltage->charge_voltage = (float)vol.pin / 1000;
        voltage->usb_voltage = (float)vol.usb / 1000;
    }
#endif
}

/*
 * return:true,charging;	false,no charge;
 * */
uint8_t itf_get_charge_status(void)
{
#if __SIZEOF_POINTER__ == 4
	return engine_lib.is_charging();
#else
	return true;
#endif
}

/*itf_get_pressure pressure
 * param:
 *
 * return :pressure(气压)
 */
void itf_get_pressure(cfg_pressure *pressure)
{
#if __SIZEOF_POINTER__ == 4
    struct temp_press tp;

    memset(&tp, 0, sizeof(tp));
    tp.altitude = pressure->altitude_shift;
	tp.pressure = pressure->pressure_shift * 100;

    if(engine_lib.temp_press_get(&tp) == true)
    {
    	pressure->CPU_temperature = tp.cpu_temp;
    	pressure->ADC_temperature = tp.adc_temp;
        pressure->MB_temperature = tp.mb_temp;
        pressure->RB_temperature = tp.rb_temp;
        pressure->altitude = tp.altitude;
        pressure->pressure = (float)tp.pressure / 100;
    }
#else
	if(pressure->CPU_temperature < 90)
	{
		pressure->CPU_temperature =pressure->CPU_temperature + 1;
	}
	else
	{
		pressure->CPU_temperature =70.1;
	}
	pressure->MB_temperature = 30.1;
	pressure->RB_temperature =46.1;
	pressure->ADC_temperature = 80.1;

	pressure->altitude = 4444.1 + pressure->altitude_shift;	//150.1
	pressure->pressure =4444.1 + pressure->pressure_shift;	//902.1

#endif
}


/* Preserve the installed range provider's six-byte ABI. A missing
 * provider keeps the original conservative limit for this RF board. */
static bool has_extended_range(void)
{
    char dir[256];
    uint8_t flags[6] = {1};
    const char *path = itf_get_path_for_value();
    if (!path || strlen(path) >= sizeof dir) return false;
    strcpy(dir, path);
    const char *serial = itf_get_serial();
    if (!serial || !*serial) return false;
    void *lib = dlopen("/usr/lib/kc908/entitlements.so", RTLD_NOW | RTLD_LOCAL);
    if (!lib) return false;
    typedef int (*read_fn)(const char *, const char *, uint8_t *, size_t);
    read_fn query = (read_fn)dlsym(lib, "kc908_read_options_v1");
    bool extended = query && query(dir, serial, flags, sizeof flags) == 0 && flags[5] == 1;
    dlclose(lib);
    return extended;
}

/*itf_set_KC908Freq
 * 注：此函数是上层设置端口的最大频率。
 * 通常只会修改 TX_PORT1_MAXFREQ TX_PORT2_MAXFREQ 设置值相同
 *            RX_PORT1_MAXFREQ RX_PORT2_MAXFREQ 设置值相同
 * 此四个参数：上层UI只有两个设置接口，只设置最大RX TX的频率，
 * 下层需要根据硬件和设定值判断，并主动修改该结构体的值
 */
void itf_set_KC908Freq(KC908FreqRange_str *freqRange)
{
#if __SIZEOF_POINTER__ == 4
    struct user_custom custom;
    engine_lib.sys_freq_range(&custom);

    freqRange->TX_PORT1_MINFREQ = custom.p1tx.str;
    freqRange->TX_PORT1_MAXFREQ = custom.p1tx.stop;

    freqRange->TX_PORT2_MINFREQ = custom.p2tx.str;
    freqRange->TX_PORT2_MAXFREQ = custom.p2tx.stop;

    freqRange->RX_PORT1_MINFREQ = custom.p1rx.str;
    freqRange->RX_PORT1_MAXFREQ = custom.p1rx.stop;

    freqRange->RX_PORT2_MINFREQ = custom.p2rx.str;
    freqRange->RX_PORT2_MAXFREQ = custom.p2rx.stop;

    freqRange->RX_PORT12_MINFREQ = custom.p1rx.str < custom.p2rx.str ? custom.p1rx.str : custom.p2rx.str;
    freqRange->RX_PORT12_MAXFREQ = custom.p1rx.stop < custom.p2rx.stop ? custom.p1rx.stop : custom.p2rx.stop;
#endif
}
/*itf_get_KC908Freq 获取KC908的频率
 * param:
 *  freqRange->TX_PORT1_MAXFREQ = 22000.0; // 发射：端口1：最大频率
	freqRange->TX_PORT1_MINFREQ = 0.0; //发射：端口1：最小频率
	freqRange->TX_PORT2_MAXFREQ = 6000.0;//发射：端口2：最大频率
	freqRange->TX_PORT2_MINFREQ = 70.0;//发射：端口2：最小频率

	freqRange->RX_PORT1_MAXFREQ = 22000.0;//接收：端口1：最大频率
	freqRange->RX_PORT1_MINFREQ = 0.0;//接收：端口1：最小频率
	freqRange->RX_PORT2_MAXFREQ = 6000.0;//接收：端口2：最大频率
	freqRange->RX_PORT2_MINFREQ = 70.0;//接收：端口2：最小频率

	freqRange->RX_PORT12_MAXFREQ = 22000.0;//接收：双端口同时：最大频率->干涉仪专用
	freqRange->RX_PORT12_MINFREQ = 0.0;//接收：双端口同时：最小频率->干涉仪专用
 */
void itf_get_KC908Freq(KC908FreqRange_str* freqRange)
{
#if __SIZEOF_POINTER__ == 4

    engine_lib.sys_freq_range(&custom);
    struct version ver;

    engine_lib.version_get(&ver);

    if(ver.rb == 9){
        custom.p2rx.stop = 10800;
        custom.p1tx.stop = 10800;
        if(has_extended_range()){
            custom.p2rx.stop = 18600;
            custom.p1tx.stop = 18600;
        }
    }

    freqRange->TX_PORT1_MINFREQ = custom.p1tx.str;
    freqRange->TX_PORT1_MAXFREQ = custom.p1tx.stop;

    freqRange->TX_PORT2_MINFREQ = custom.p2tx.str;
    freqRange->TX_PORT2_MAXFREQ = custom.p2tx.stop;

    freqRange->RX_PORT1_MINFREQ = custom.p1rx.str;
    freqRange->RX_PORT1_MAXFREQ = custom.p1rx.stop;

    freqRange->RX_PORT2_MINFREQ = custom.p2rx.str;
    freqRange->RX_PORT2_MAXFREQ = custom.p2rx.stop;

    freqRange->RX_PORT12_MINFREQ = custom.p1rx.str < custom.p2rx.str ? custom.p1rx.str : custom.p2rx.str;
    freqRange->RX_PORT12_MAXFREQ = custom.p1rx.stop < custom.p2rx.stop ? custom.p1rx.stop : custom.p2rx.stop;
#endif
}
/*itf_get_serial
 * param:
 *
 * return :string serial
 */
char* itf_get_serial(void)
{
#if __SIZEOF_POINTER__ == 4
    memset(log_buf, '\0', sizeof(log_buf));
    engine_lib.serial_num(log_buf);
#endif
	return log_buf;
}

/*itf_get_now_dcmt_path//文件管理器的可操作公有路径
 * param:
 *
 * return :get status -->false (no file)
 * 					  -->true ,get success
 */
bool itf_get_now_dcmt_path(dcmt_mag * path_file)
{
#ifdef use_pc_linux
	sprintf(path_file->now_path,"%s","./gui/");
#else
	sprintf(path_file->now_path,"%s","/mnt/sdcard/");
#endif
	return true;
}
/*itf_get_path_for_value
 * param:
 *
 * return :返回存储文件和读取文件的路径（关机保存的参数）
 */
char * itf_get_path_for_value(void)
{
#if __SIZEOF_POINTER__ == 4
    engine_lib.ui_path_get(log_buf);
#endif
	return	log_buf;
}





 


  

  



  /*itf_set_syscal_txrsp
   * 发射频响校准的接口函数
   * itf_rsp_syscal cal_cmd.freq:单位(Hz),外部已经输入对应频率的信号,
   *				cal_cmd.port   暂定端口1
   *				cal_cmd.status 如果数据为:0xff,退出校准,0为启动校准,1为正在校准,2为存储校准值;
   * return :返回需要显示的信息,(只有6个字符的显示空间,必须是输出6个字符,包含符号位)
   */
  char freq_d[20];
  char *  itf_set_syscal_txrsp(itf_rsp_syscal ui_cmd)
  {
#if __SIZEOF_POINTER__ == 4
        cal_cmd cmd =
        {
            .port = ui_cmd.port == 1 ? 2 : 1,
            .freq = ui_cmd.freq,
            .lev = 0,
            .status = ui_cmd.status,
        };
        engine_lib.source_cal(&cmd, log_buf);

        if(strlen(log_buf))
        {
            return log_buf;
        }
        else
        {
            return NULL;
        }
#else
	  snprintf(freq_d,20,"%6.1f",(float)(cal_cmd.freq/1e6));
	  char * information = freq_d;
	  printf_str("ifm_len = %d\n" ,cal_cmd.status);
	  return information;
#endif
  }

  /*itf_sdCard_status
   *
	sdCardFlag  检测sd卡的状态0 无sd卡， 1 有sd卡
	每200ms我会主动调用一次该函数。判断状态由ui上层判断
   */
  uint8_t itf_sdCard_status(void)
  {
#if __SIZEOF_POINTER__ == 4
	  return engine_lib.sdcard_det();
#else
	  uint8_t sdCardFlag = 1;
	  return sdCardFlag;
#endif
  }


  /*
   *
   * 底层返回截图的数据接口
   */
#define LCD_SIZE (800 * 480)
static uint32_t dataCut[LCD_SIZE];
//unsigned char buff[BMP_HEIGHT][BMP_WIDTH][BMP_PERW];
#ifdef use_pc_linux
extern uint32_t * getTFTData(void);
#endif
uint32_t * itf_CutScr_DataPtr(void)
{
#if __SIZEOF_POINTER__ == 8
	int i = 0;
	uint32_t * ptr = getTFTData();
    for(i = 0;i < 800*480;i++)
    {
#ifdef use_pc_linux
    	dataCut[i] = 0xFF000000 | (*(ptr+i)>>0&0xFF)<<16 | (*(ptr+i)>>8&0xFF)<<8 | (*(ptr+i)>>16&0xFF)<<0;
#else
    	dataCut[i] = 0xffff0000;
#endif
    }
#else
    strfunc_display.fb_mem(dataCut);
#endif
	return dataCut;
}
/*
 * itf_get_rssi_flag  用于过载检测，每次刷新状态栏会调用一次，
 * return  ：true  代表过载
 * 			false  代表未过载
 *
 *
 */
bool itf_get_rssi_flag(void)
{
#if __SIZEOF_POINTER__ == 4
	return engine_lib.overload_status();
#endif
}

/**************itf_get_gyro_str
 *获取陀螺仪的数值，通过字符串返回
 *用于测试硬件是否存在问题
 */
char * itf_get_gyro_str(void)
{
	static char gyro[30];
#if __SIZEOF_POINTER__ == 4
	mpu_val mpu = engine_lib.mpu_angle_get();
	snprintf(gyro,30,"%.1f,%.1f,%.1f",mpu.x, mpu.y, mpu.z);
#else
	snprintf(gyro,30,"%s","123456");
#endif

	return gyro;
}


/**************itf_get_eKey_str
 *获取电键按键是否按下
 *返回0,则未按下，返回1 左边  反回2 右边  返回3 双边
 *用于测试硬件是否存在问题
 */
uint8_t itf_get_eKey(void)
{
#if __SIZEOF_POINTER__ == 4
	return engine_lib.user_key();
#else
static uint8_t i = 0;
i++;
if(i >= 4)
{
	i = 0;
	}
	return i;
#endif
}


/**************itf_GetUsb30Status
 *获取usb30的状态：每隔0.5秒获取一次
返回值：
0->此时未链接usb3.0
1->此时连接了usb3.0
 *
 */
#ifdef use_pc_linux
static int usb30statuscnt = 0;
#endif
uint8_t itf_GetUsb30Status(void)
{
#ifdef use_pc_linux
	if(usb30statuscnt <= 10)
	{
		usb30statuscnt++;
		return 0;
	}
	else if(usb30statuscnt <= 20)
	{
		usb30statuscnt++;
//		return 1;
		return 0;
	}
	else
	{
		usb30statuscnt = 0;
		return 0;
	}
#else
#if __SIZEOF_POINTER__ == 4
	return engine_lib.usb30_stat();
#endif
#endif

}
char * itf_GetUsb30_IP_addr(void)
{
#if __SIZEOF_POINTER__ == 4
  struct net_info *info = engine_lib.get_net_info();

  return info->ip[0] ? info->ip : NULL;
#endif  
	return NULL;
}

/**************itf_SetUsb30LocalMode
 *设置usb30切换回本地模式
 *
 */
void itf_SetUsb30LocalMode(void)
{
#if __SIZEOF_POINTER__ == 4
	engine_lib.usb30_local();
#endif
}
///**************itf_SetUsb30RemoteMode
// *设置usb30切换回远程模式
// *返回值：true 链接成功，false 链接失败
// *
// */
//bool itf_SetUsb30RemoteMode(void)
//{
//	printf_str("itf_SetUsb30RemoteMode\n");
//	return true;
//}

/**************itf_SetUsb30RemoteOpen
 *设置usb30打开硬件
 *返回值：true 链接成功，false 链接失败
 *
 */
bool itf_SetUsb30RemoteOpen(void)
{
#if __SIZEOF_POINTER__ == 4
    engine_lib.usb3_sw(true);
#endif
	return true;
}

/**************itf_SetUsb30RemoteClose
 *设置usb30关闭硬件
 *返回值：true 关闭成功，false 关闭失败
 *
 */
bool itf_SetUsb30RemoteClose(void)
{
#if __SIZEOF_POINTER__ == 4
    engine_lib.usb3_sw(false);
#endif
	return true;
}


/*itf_SetEXT_AMP_Control 设置外部放大器的控制（用于检测硬件）
 *bool ONOFF  打开。关闭
 */
void itf_SetEXT_AMP_Control(bool ONOFF)
{
#if __SIZEOF_POINTER__ == 4
    engine_lib.cb_extamp(ONOFF);
#endif
}
/*itf_GetCalStatus 获取是否校准的状态
 *返回值：0：全部已经校准，1：未校准
 */
uint8_t itf_GetCalStatus(void)
{
#if __SIZEOF_POINTER__ == 4
    return !engine_lib.cal_existence();
#endif
}


/**
  * @brief: 获取当前设备是否被标定过
  * @par: 返回值 为 true 时该设备已经被标定，为 false 时该设备未被标定
  * @note:
  */


/**
  * @brief: 启动或停止射频板的自检流程
  * @par: is_start 为 true 时启动自检，为 false 时停止自检
  * @note: 在自检流程的任何时刻，都可以停止该流程
  */

/**
  * @brief: 获取磁罗盘的角度。
  * @par: 返回值：0-360度
  * @note:
  */
uint16_t itf_getCompressAngle(void)
{
	static int i = 0;
	if(i < 360)
	{
		i++;
	}
	else
	{
		i = 0;
	}
	return i;
}

/**
  * @brief: 获取侧倾角就的角度。
  * @par: 返回值：-90～90度
  * @note:
  */
float itf_getRollAngle(void)
{
	static float i = 0;
	if(i < 90)
	{
		i++;
	}
	else
	{
		i = -90;
	}
	return i;
}


/**
  * @brief: 设置耳机的插入后是否自动静音
  * @par: 0 ->关闭自动静音，1->打开自动静音。（注：打开自动静音后，拔掉耳机后应该自动打开扬声器）
  * @note:
  */
void itf_headphone_mute_set(uint8_t headphone_set)
{
	printf_str("Headphone_set = %d\n",headphone_set);
#if __SIZEOF_POINTER__ == 4   
  engine_lib.speaker_mute(headphone_set);
#endif  
}

/**
  * @brief: 获取倾仰角就的角度。
  * @par: 返回值：-180～180度
  * @note:
  */
float itf_getTiltAngle(void)
{
	static float i = 0;
	if(i < 180)
	{
		i++;
	}
	else
	{
		i = -180;
	}
	return i;
}

/**
  * @brief: 获取磁罗盘是否需要校准的状态。
  * @par: true  是需要校准， false 不需要校准
  * @note:
  */
bool itf_GetCompassCalFlag(void)
{
	bool isNeedCal = false;
	return isNeedCal;
}

/*
 * 获取是否是新版本键盘（该区分是因为新版键盘和旧版本键盘的部分快捷键有冲突）
 * true 是新版本键盘，false 是旧版本键盘
 */
bool itf_GetKey_isNew_flag(void)
{
#if __SIZEOF_POINTER__ == 4  
  return engine_lib.board_version();
#else  
	return false;
#endif  
	return true;
}
/*
 * 设置参考时钟的偏移值（相对于校准数据）
 *value:范围-200～+200
 *onoff -> true 则调节才是有效的，false 调节无效
 */
void itf_set_ref_clock_adj_offset(int16_t value,bool onoff)
{
#if __SIZEOF_POINTER__ == 4  
  engine_lib.xtal_adj(value);
#endif  
}
/*
*设置电缆衰减,开机的时候会主动调用一次 
*cable_loss ->电缆衰减
*/
void itf_set_cable_loss(float cable_loss)
{
	printf_str("itf_set_cable_loss = %f;\n",cable_loss);
#if __SIZEOF_POINTER__ == 4
      cable_loss_.loss = cable_loss;
      engine_lib.cal_cable_loss(&cable_loss_);
#endif  
}

/*
*设置位于频率,开机的时候会主动调用一次 
*at_freq ->位于频率
*/
void itf_set_at_freq(uint16_t at_freq)
{
	printf_str("itf_set_at_freq = %d;\n",at_freq);
#if __SIZEOF_POINTER__ == 4
      cable_loss_.freq = at_freq;
      engine_lib.cal_cable_loss(&cable_loss_);
#endif  
}


/*******************************************
 * WAV REPLAY ITF
 *********************************************/
/*
 * 获取当前播放的时间单位秒(s)
 * 返回值: 最多精确到小数点后2位,
 * 该函数跟随UI的刷新线程调用,大概50ms获取一次
 */
float itf_WAV_getPlayBack_time(void)
{
#if __SIZEOF_POINTER__ == 4
    return engine_lib.wave_file_process();
#else    
	float now_time = 0.0;
	printf_str("itf_WAV_getPlayBack_time = %f\n",now_time);
	return now_time;
#endif
}
/*
 * 设置播放的起始时间单位秒(s)
 *
 */
void itf_WAV_setStartTime(float startTime)
{
	printf_str("itf_WAV_setStartTime = %f\n ",startTime);
#if __SIZEOF_POINTER__ == 4
    engine_lib.wave_file_offset(startTime);
#endif    
}
/*
 * 设置播放的停止和运行,并且告诉文件路径
 *runStop 0 ->停止   1->运行
 *filePath 文件路径,
 */
void itf_WAV_playBack_runStop(uint8_t runStop,char * filePath)
{
	printf_str("itf_WAV_playBack_runStop = %d\nfile_path:%s\n ",runStop,filePath);
#if __SIZEOF_POINTER__ == 4
    audio_file_info info;

    info.run = runStop;
    snprintf(info.path, sizeof(info.path), "%s", filePath);

    engine_lib.wave_file_play(&info);
#endif    
}
/*
 * void itf_export_log_start(bool flag)
 开始导出日志文件

 *  */

void itf_export_log_start(void)
{
#if __SIZEOF_POINTER__ == 4
    engine_lib.copy_log_to_sdcard();
#endif 
}
/*
 * void itf_export_log_get_status(bool flag)
用于获取导出的状态
 * return : 0-> 开始导出,1-> 正在导出 2-> 导出完成 3->导出错误
 *  */
uint8_t itf_export_log_get_status(void)
{
#if __SIZEOF_POINTER__ == 4
    uint8_t stat = engine_lib.copy_log_stat();

    if (stat > 3) {
        stat = 3;
    }

    return stat;
#endif
}
/*
 * void itf_clear_log_start(bool flag)
 清空日志文件
reutrn true  清空日志文件成功
 *  */
bool itf_clear_log_start(void)
{
#if __SIZEOF_POINTER__ == 4
    engine_lib.log_clear();
#endif
    return true;
}
