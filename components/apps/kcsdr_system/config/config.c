#include <dlfcn.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mount.h>
#include <sys/statvfs.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <unistd.h>
#include "./config.h"
#include "../sysCfg.h"
#include "../deviceDriver/pm.h"
#include "../deviceDriver/fpgaCtl.h"
#include "../deviceDriver/rfBoard.h"

#include "../debug.h"
DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);
config_func_str  config;

#if __SIZEOF_POINTER__ == 8
#define ENGINE_FILE_PATH    "./test/engine"
#define UI_FILE_PATH        "./test/ui"
#define SD_FILE_PATH        "./test/sdcard"
#define UPDATE_FILE_PATH    "./test/update/"
#else
#define ENGINE_FILE_PATH    "/mnt/data/engine/"
#define UI_FILE_PATH        "/mnt/data/ui/"
#define SD_FILE_PATH        "/mnt/sdcard/"
#define UPDATE_FILE_PATH    "/mnt/update/"
#endif


#define ENGINE_VERSION_NAME     "version"
#define ENGINE_SERIAL_NAME      "serial"
#define ENGINE_RANGE_NAME       "range"
#define ENGINE_CAL_NAME_FLAG    "flag.cal"
#define ENGINE_CAL_NAME_XTAL    "xtal.cal"
#define ENGINE_CAL_NAME_SLOPE   "slope.cal"
#define ENGINE_CAL_NAME_RX_FREQ_RES_P1     "rx_freq_res_p1.cal"
#define ENGINE_CAL_NAME_RX_FREQ_RES_P2     "rx_freq_res_p2.cal"
#define ENGINE_CAL_NAME_TX_FREQ_RES_P1     "tx_freq_res_p1.cal"
#define ENGINE_CAL_NAME_TX_FREQ_RES_P2     "tx_freq_res_p2.cal"
#define ENGINE_CAL_NAME_RX_FILTER_META     "rx_filter_meta.cal"
#define ENGINE_CAL_NAME_RX_FILTER_RES      "rx_filter_res.cal"
#define ENGINE_CAL_NAME_ATT_IMPEDANCE_META   "att_impedance_meta.cal"
#define ENGINE_CAL_NAME_ATT_IMPEDANCE_RES    "att_impedance_res.cal"

#define PATH_SIZE       (100)
static char file_path[PATH_SIZE];
static FILE *serial_index;
static struct config_val   content;
static char *engine_file_path = ENGINE_FILE_PATH;
static char *ui_file_path = UI_FILE_PATH;
static char *sd_dev_file = "/dev/mmcblk1";
static char sd_path[PATH_SIZE];

enum LogSaveStat {
    kPrepareSaving,
    kSaving,
    kSucceeded,
    kNoSdcard,
    kNoSpace,
};

static struct
{
    char *sd_file_path;
    bool have_sdcard;
    enum LogSaveStat log_save_stat;
}config_val;


static char *config_cal_name_get(cal_type_t type)
{
    char *file_name = NULL;
    switch(type)
    {
        case FLAG:
        {
            file_name = ENGINE_CAL_NAME_FLAG;
        }break;
        case XTAL:
        {
            file_name = ENGINE_CAL_NAME_XTAL;
        }break;
        case SLOPE:
        {
            file_name = ENGINE_CAL_NAME_SLOPE;
        }break;
        case RX_FREQ_RES_P1:
        {
            file_name = ENGINE_CAL_NAME_RX_FREQ_RES_P1;
        }break;  
        case RX_FREQ_RES_P2:
        {
            file_name = ENGINE_CAL_NAME_RX_FREQ_RES_P2;
        }break;  
        case TX_FREQ_RES_P1:
        {
            file_name = ENGINE_CAL_NAME_TX_FREQ_RES_P1;
        }break;  
        case TX_FREQ_RES_P2:
        {
            file_name = ENGINE_CAL_NAME_TX_FREQ_RES_P2;
        }break;
        case RCV_FILTER_META:
        {
            file_name = ENGINE_CAL_NAME_RX_FILTER_META;
        }break;
        case RCV_FILTER_DATA:
        {
            file_name = ENGINE_CAL_NAME_RX_FILTER_RES;
        }break;
        case RCV_ATT_IMPEDANCE_META: {
            file_name = ENGINE_CAL_NAME_ATT_IMPEDANCE_META;
        }break;
        case RCV_ATT_IMPEDANCE_DATA: {
            file_name = ENGINE_CAL_NAME_ATT_IMPEDANCE_RES;
        }break;                     
        default:
        {
            goto out;
        }
    }
    snprintf(file_path, PATH_SIZE,"%s%s", engine_file_path, file_name);

out:
    return file_path;
}
static bool config_cal_save(uint8_t *buf, uint32_t size, cal_type_t type)
{
    bool ret = true;
    static FILE *cal_index = NULL;
    char *file_name = config_cal_name_get(type);

    INFO("saving calibration file : %s\n", file_name);
    if((cal_index = fopen(file_name, "w")) == NULL)
    {
        perror("can not open calibration file:\n");
        ret = false;
        goto out;
    }
    if(fwrite(buf, 1, size, cal_index) != size)
    {
        ret = false;
    }
    fclose(cal_index);

out:
    return ret;
}
static void system_file_check(void)
{
    struct stat st ;

    config_val.sd_file_path = SD_FILE_PATH;
    if(stat(ENGINE_FILE_PATH, &st) == -1)
    {
        if(mkdir(ENGINE_FILE_PATH, S_IRWXU) != 0)
        {
            ERR("can not create engine directory!\n");
            // ASSERT(0);
        }
    }

    if(stat(UI_FILE_PATH, &st) == -1)
    {
        if(mkdir(UI_FILE_PATH, S_IRWXU) != 0)
        {
            ERR("can not create ui directory!\n");
            // ASSERT(0);
        }
    }

    if(stat("/dev/mmcblk0p4", &st) == -1)
    {
        sd_dev_file = "/dev/mmcblk0";
    }
}
static bool serial_get(void)
{
    bool ret = true;
    struct stat st;
    snprintf(file_path, PATH_SIZE,"%s%s", engine_file_path, ENGINE_SERIAL_NAME);
    if(stat(file_path, &st) != -1)
    {
        DEBUG("reading serial from serial file!\n");

        if((serial_index = fopen(file_path, "r")) == NULL)
        {
            perror("can not open file!\n");
            goto quick_out;
        }
        fread(content.serial, 1, sizeof(content.serial), serial_index);
        fclose(serial_index);
    }
    else
    {
        DEBUG("%s is not exist , load default serial\n", file_path);
        //version
        strncpy(content.serial, ENGINE_SERIAL, sizeof(content.serial));
    }
quick_out:
    return ret;
}
static void read_licensed_ranges(void)
{
    void *lib = dlopen("/usr/lib/kc908/entitlements.so", RTLD_NOW | RTLD_LOCAL);
    if (!lib) return;
    typedef int (*read_ranges_fn)(const uint8_t *, size_t, struct user_custom *, size_t);
    read_ranges_fn query = (read_ranges_fn)dlsym(lib, "kc908_read_ranges_v1");
    struct user_custom range = content.custom;
    if (query && query(content.system.dvs_id, sizeof content.system.dvs_id, &range, sizeof range) == 0)
        content.custom = range;
    dlclose(lib);
}
static bool config_cal_get(uint8_t *buf, uint32_t size, cal_type_t type)
{
    bool ret = true;
    static FILE *cal_index = NULL;
    char *file_name = config_cal_name_get(type);

    INFO("reading calibration file : %s\n", file_name);
    if((cal_index = fopen(file_name, "r")) == NULL)
    {
        char bk_buf[50];
        snprintf(bk_buf, sizeof(bk_buf), "%s_bk", file_name);

        // printf("reading backup file: %s\n", bk_buf);
        if((cal_index = fopen(bk_buf, "r")) == NULL)
        {
            perror("can not open calibration file:\n");
            ret = false;
            goto out;
        }
    }    
    if(fread(buf, 1, size, cal_index) != size)
    {
        if(ferror(cal_index))
        {
            perror("read data failed:");
            ret = false;
        }
    }

    fclose(cal_index);

out:
    return ret;
}
static bool version_read(void)
{
    bool ret = true;
    snprintf(file_path, PATH_SIZE,"%s%s", engine_file_path, ENGINE_VERSION_NAME);

    struct stat st ;
    FILE *version_index;
    if(stat(file_path, &st) != -1)
    {
        if((version_index = fopen(file_path, "r+")) == NULL)
        {
            perror("can not open file!\n");
            goto quick_out;
        }
        fread(&content.system, 1, sizeof(content.system), version_index);
        fclose(version_index);
    }
    else
    {
        DEBUG("%s is not exist , load default config\n", file_path);
        //version
        snprintf(content.system.sys_ver, sizeof(content.system.sys_ver), 
        "%s", "user-test");
        content.system.engine = ENGINE_FULL_VERSION;
        content.system.pm = PM_DEFAULT_VERSION;
        content.system.rfm = RFM_DEFAULT_VERSION;
    }
quick_out:
    return ret;
}
static void config_version_save(struct version *ver)
{
    snprintf(file_path, PATH_SIZE,"%s%s", engine_file_path, ENGINE_VERSION_NAME);
    content.system = *ver;

    FILE *version_index;
    if((version_index = fopen(file_path, "w")) == NULL)
    {
        perror("can not open file!\n");
    }  
    fwrite(&content.system, 1, sizeof(content.system), version_index);
    fclose(version_index);      
}
static void config_freq_range_get(struct user_custom *custom)
{
    *custom = content.custom;
}
static void config_device_id(void)
{
    pm.id_get(content.system.dvs_id);
    uint32_t *dna = (uint32_t *)(content.system.dvs_id + 6);
    *dna = fpga.dna_get();

    // printf("get dna: %x\n", *dna);

    // printf("device id:\n");
    // for(int i = 0; i < sizeof(content.system.dvs_id); i++)
    // {
    //     printf("%x,",content.system.dvs_id[i]);
    // }
    // printf("\n");
}
static void config_custom_init(void)
{
    content.custom.name.h.ck = HEAD_CK;
    content.custom.name.h.type = GEN_NAME;
    strcpy(content.custom.name.val, "KC908");

    content.custom.p1rx.h.ck = HEAD_CK;
    content.custom.p1rx.h.type = GEN_P1RX;
    content.custom.p1rx.str = 0;
    content.custom.p1rx.stop = 6000;

    content.custom.p2rx.h.ck = HEAD_CK;
    content.custom.p2rx.h.type = GEN_P2RX;
    content.custom.p2rx.str = 0;
    content.custom.p2rx.stop = 10800;   

    content.custom.p1tx.h.ck = HEAD_CK;
    content.custom.p1tx.h.type = GEN_P1TX;
    content.custom.p1tx.str = 0;
    content.custom.p1tx.stop = 10800;

    content.custom.p2tx.h.ck = HEAD_CK;
    content.custom.p2tx.h.type = GEN_P2TX;
    content.custom.p2tx.str = 70;
    content.custom.p2tx.stop = 6000;

    uint8_t rb_ver = rfBoard.ver();
    if(rb_ver == 3 || rb_ver == 4)
    {
        content.custom.p2rx.stop = 18600;
        content.custom.p1tx.stop = 18600;
    }else if(rb_ver == RB_VER_4G){
        content.custom.p2rx.stop = content.custom.p2tx.stop = 4300;
        content.custom.p1rx.stop = content.custom.p1tx.stop = 4300;
    }else if(rb_ver == RB_VER_6G){
        content.custom.p2rx.stop = content.custom.p2tx.stop = 6000;
        content.custom.p1rx.stop = content.custom.p1tx.stop = 6000;        
    }else if(rb_ver == RB_VER_43G){
        content.custom.p2rx.stop = content.custom.p2tx.stop = 63000;
        content.custom.p1rx.stop = content.custom.p1tx.stop = 6000;        
    }

    read_licensed_ranges();
}
static bool config_init(void)
{
    bool ret = true;

    /// initialize power manage
    pm_strInit();
    if(pm.dataInit() == false)
    {
        ERR("engine: pm initialize failed!\n");
    }
    //initialize fpga control
    fpga_strInit();
    fpga.dataInit();   
    system_file_check();
    serial_get();
    version_read();
    uint8_t mb_ver;
    pm.ver_get(&mb_ver);
    config.mb_version_set(mb_ver);
    config_device_id(); 
    return ret;
}
static bool config_free(void)
{
    bool ret = true;

    return ret;
}
static void config_version_get(struct version *ver)
{
    *ver = content.system;
    FILE *boot = fopen("/sys/firmware/devicetree/base/chosen/kc908,boot-version", "rb");
    if (boot) {
        char name[24] = {0};
        size_t n = fread(name, 1, sizeof(name), boot);
        if (n > 1 && name[n-1] == 0)
            snprintf(ver->sys_ver, sizeof(ver->sys_ver), "%s", name);
        fclose(boot);
    }
}
static char * config_ui_save_path_get(void)
{
    return ui_file_path;
}
static void config_serial_num_get(char *serial, uint8_t size)
{
    strncpy(serial, content.serial, size);
}

static void config_sdcard_det(void)
{
    struct stat st ;

    if(config_val.have_sdcard == false)
    {
        bool is_exist = false;

        snprintf(sd_path, PATH_SIZE, "%s%s", sd_dev_file, "p1");
        if(stat(sd_path, &st) == 0)
        {
            is_exist = true;
        }
        else
        {
            snprintf(sd_path, PATH_SIZE, "%s", sd_dev_file);
            if(stat(sd_path, &st) == 0)
            {
                is_exist = true;
            }
        }

        
        if(is_exist == true)
        {
            bool mount_status = false;
            if(!mount(sd_path, SD_FILE_PATH, "vfat", 0, NULL))
            {
                mount_status = true;               
            }
            else if(!mount(sd_path, SD_FILE_PATH, "exfat", 0, NULL))
            {
                mount_status = true;
            }
            else
            {
                perror("mount sdcard failed:");
                umount(SD_FILE_PATH);
            }

            if(mount_status)
            {
                DEBUG("mount sdcard succeeded!\n");

                snprintf(file_path, PATH_SIZE,
                "echo %s > /sys/kernel/config/usb_gadget/g1/functions/mass_storage.ms0/lun.0/file", 
                sd_path, SD_FILE_PATH);
                system(file_path);
                
                config_val.have_sdcard = true; 
            }
        }
    }
    else
    {
        if(stat(sd_path, &st) != 0)
        {
            config_val.have_sdcard = false;
            if(umount(SD_FILE_PATH))
            {
                perror("umount sdcard failed:");
            }
            else
            {
                DEBUG("umount sdcard succeeded!\n");
            }     
        }       
    }
}

static void config_copy_log_to_sdcard(void) {
    if (!config.have_sdcard()) {
        config_val.log_save_stat = kNoSdcard;
        log_warn("SD card isn't existence!\n");
        return;
    }

    struct statvfs fs_info;

    if (statvfs(SD_FILE_PATH, &fs_info)) {
        perror("Can't get file system info:");
        return;
    }

    uint64_t sdcard_free_bytes = (uint64_t)fs_info.f_bsize * (uint64_t)fs_info.f_bfree;
    log_info("size of bfree = %d\n", sizeof(fs_info.f_bfree));
    log_info("bsize = %lu, bfree = %lu\n", fs_info.f_bsize, fs_info.f_bfree);
    log_info("free bytes of sdcard is : %llu\n", sdcard_free_bytes);

    struct stat st;
    if (stat(LOG_FILE_PATH, &st)) {
        perror("Can't get info of log file:");
        return;
    }
    log_info("log file size = %lld\n", st.st_size);

    if (st.st_size > sdcard_free_bytes) {
        config_val.log_save_stat = kNoSpace;
        log_warn("Sdcard hasn't enough space to save log file!\n");
        return;
    }

    config_val.log_save_stat = kSaving;

    //copy log file to sdcard
    system("cp " LOG_FILE_PATH " " SD_FILE_PATH);
    sync();

    config_val.log_save_stat = kSucceeded;
}

static uint8_t config_get_copy_log_stat(void) {
    return config_val.log_save_stat;
}

static void config_clear_log(void) {
    log_close();

    system("rm -f " LOG_FILE_PATH);
    system("rm -f " LOG_FILE_POS_PATH);

    reopen_log_file();
}

static bool config_have_sdcard(void)
{
    return config_val.have_sdcard;
}
static void config_sdcard_path_get(uint32_t *addr)
{
    if(config_val.have_sdcard == true)
    {
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpointer-to-int-cast"    
    *addr = (uint32_t)config_val.sd_file_path;
#pragma GCC diagnostic pop
    }

}
static char* config_update_path_get(void)
{    
    return UPDATE_FILE_PATH;
}
void config_rb_version_set(uint32_t rb)
{
    content.system.rb = rb;
}
void config_mb_version_set(uint32_t mb)
{
    content.system.mb = mb;
}
void config_func_str_init(void)
{
    config.init = config_init;
    config.free = config_free;
    config.version_get = config_version_get;
    config.version_save = config_version_save;
    config.ui_save_path_get = config_ui_save_path_get;
    config.serial_num_get = config_serial_num_get;
    config.freq_range_get = config_freq_range_get;
    config.cal_get = config_cal_get;
    config.cal_save = config_cal_save;
    config.sdcard_det = config_sdcard_det;
    config.sdcard_path_get = config_sdcard_path_get;
    config.update_path_get = config_update_path_get;
    config.rb_version_set = config_rb_version_set;
    config.mb_version_set = config_mb_version_set;
    config.have_sdcard = config_have_sdcard;
    config.custom_init = config_custom_init;
    config.copy_log_to_sdcard = config_copy_log_to_sdcard;
    config.get_copy_log_stat = config_get_copy_log_stat;
    config.clear_log = config_clear_log;
}
