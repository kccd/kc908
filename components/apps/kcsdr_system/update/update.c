#include "../sysCfg.h"
#include "update.h"
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/stat.h>
#include "../debug.h"
#include "../deviceDriver/rfBoard.h"
#include "../deviceDriver/pm.h"
#include "../eth/eth.h"
#include "../deviceDriver/cb.h"
#include "../eth/server.h"
#include "tea.h"

DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);
struct update_func update;

#define FILE_MAGIC      (0x4b434c) //"KCL"
#define VERSION_SIZE    (23)

#define DEVICE_ACK      (0x79)
#define DEVICE_NACK     (0x1f)

#define FILE_PATH_SIZE         (100)
#define START_UPDATE           "update"

#define PM_ONCE_BYTES      2048
#define RF_ONCE_BYTES      1024

#define UPDATE_BUSY         (1 << 2)
#define UPDATE_CRC          (1 << 3)
#define UPDATE_END          (1 << 15)
struct file_index
{
    uint32_t    offset;
    uint32_t    size;
};
struct __attribute__((__packed__))
{
    uint32_t            magic;
    char                version[VERSION_SIZE + 1];
    struct  file_index  change_log;
    struct  file_index  system;
    struct  file_index  fpga;
    struct  file_index  rootfs;
    struct  file_index  pmic;
    struct  file_index  rfic;
    struct file_index   engine;
    struct file_index   ui;    
    uint16_t            checksum;
    uint8_t             remain;
}header;

static struct
{
    FILE    *file_index;
    uint8_t *content;
    void (*chip_write)(uint8_t *buf, uint32_t number);
    uint8_t (*chip_read)(void);
    pthread_t t_update;
    char path[FILE_PATH_SIZE];
    float    status;
    float     step;
}update_val;

enum apps_type
{
    APP_SYSTEM,
    APP_FPGA,
    APP_ENGINE,
    APP_UI,
};

bool update_dataInit(void)
{
    memset(&header, 0, sizeof(header));
    return true;
}
static void update_process_return(int8_t process)
{
    DEBUG("return process = %d\n", process);

    server.misc_send(UPDATE_PROGRESS, &process, 1);
}
static void update_processing(void)
{
    update_val.status += update_val.step;

    if(update_val.status >= 100)
    {
        update_val.status = 99;
    }
    update_process_return(update_val.status);
}
static bool update_file_open(void);
static bool update_find_file(void)
{
    uint32_t addr = 0;
    config.sdcard_path_get(&addr);
    if(addr == 0)
    {
        update_val.status = -OP_ERR_UPDATE_FILE;

        return false;
    }

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wint-to-pointer-cast"
    strncpy(update_val.path, (const char *)addr, FILE_PATH_SIZE);
#pragma GCC diagnostic pop

    INFO("get path = %s\n", update_val.path);

    strcat(update_val.path, "sdr_908.kc");
    INFO("open file = %s\n", update_val.path);

    return update_file_open();
}
static void update_file_close(void);
#define LOG_MAXIMUM (1024)
static bool update_header_analyze(void)
{
    bool status = true;
    uint8_t read_count = 0;
    char *log_buf = NULL;

    if((read_count = fread(&header, 1, sizeof(header), update_val.file_index)) != sizeof(header))
    {
        status = false;
        ERR("read header failed! read number = %d\n", read_count);
        goto quick_out;
    }
    header.ui.size -= header.remain;
#ifdef CONFIG_ENABLE_DEBUG
    printf("\n******************\n");
    printf("magic = %#x\n", header.magic);
    printf("version = %s\n", header.version);
    printf("log offset= %d, size = %d \n",header.change_log.offset, header.change_log.size);
    printf("system offset= %d, size = %d \n",header.system.offset, header.system.size);
    printf("fpga offset= %d, size = %d \n",header.fpga.offset, header.fpga.size);
    printf("rootfs offset= %d, size = %d \n",header.rootfs.offset, header.rootfs.size);
    printf("pmic offset= %d, size = %d \n",header.pmic.offset, header.pmic.size);
    printf("rfic offset= %d, size = %d \n",header.rfic.offset, header.rfic.size);
    printf("engine offset= %d, size = %d \n",header.engine.offset, header.engine.size);
    printf("ui offset= %d, size = %d \n",header.ui.offset, header.ui.size);
    printf("remain = %d\n", header.remain);
    printf("checksum = %#x\n", header.checksum);
    printf("\n******************\n");
#endif
    log_buf = (char *)malloc(LOG_MAXIMUM + 1);
    if (!log_buf) {
        log_error("Can't alloc log buffer!\n");

        status = false;
        goto quick_out;
    }
    memset(log_buf, 0, LOG_MAXIMUM + 1);

    uint32_t read_size = header.change_log.size < LOG_MAXIMUM ? 
    header.change_log.size : LOG_MAXIMUM;
    if((read_count = fread(log_buf, read_size , 1, update_val.file_index))
            != 1)
    {
        status = false;
        ERR("read log failed! read number = %d\n", read_count);
        goto quick_out;
    }
    server.misc_send(UPDATE_LOG, log_buf, read_size + 1);
    update_process_return(1);
    //get step of update
    uint8_t total_size = 0;

    total_size += header.system.size ? 1 : 0;
    total_size += header.fpga.size ? 1 : 0;
    total_size += header.rootfs.size ? 1 : 0;
    total_size += header.engine.size ? 1 : 0;
    total_size += header.ui.size ? 1 : 0;
    if(header.pmic.size)
    {
        total_size += header.pmic.size / PM_ONCE_BYTES;
    }
    if(header.rfic.size)
    {
        total_size += header.rfic.size / RF_ONCE_BYTES;
    }
    update_val.step = 100.0f / total_size;
#ifdef CONFIG_ENABLE_DEBUG
    printf("get update step = %f\n", update_val.step);
    printf("\n******log en *******\n");
    printf("%s", log_buf);
    printf("\n******************\n");
    printf("\n******log ch *******\n");
    printf("%s", log_buf + (LOG_MAXIMUM / 2));
    printf("\n******************\n");    
#endif
quick_out:
    if (log_buf) {
        free(log_buf);
    }
    
    update_file_close();
    return status;
}
static bool update_crc_check(void)
{
    bool status = true;
    if(update_find_file() == false)
    {
        status = false;
        goto quick_out;
    }
    if(fseek(update_val.file_index, header.change_log.offset,SEEK_SET))
    {
        status = false;
        ERR("can not seek file!\n");
        goto quick_out;
    }
    uint32_t read_size = header.change_log.size +
            header.system.size +
            header.fpga.size +
            header.rootfs.size +
            header.pmic.size +
            header.rfic.size +
            header.engine.size +
            header.ui.size +
            header.remain
             ;
    INFO("read content size = %d\n", read_size);
    update_val.content = (uint8_t *)malloc(read_size);
    if (!update_val.content) {
        log_error("Can't alloc update buffer!\n");

        status = false;
        goto quick_out;
    }
    uint32_t read_count;
    if((read_count = fread(update_val.content, 1 , read_size, update_val.file_index))
            != read_size)
    {
        status = false;
        ERR("read content failed! read number = %d\n", read_count);
        goto quick_out;
    }
    uint16_t checksum_result = 0;
    if((checksum_result = rfBoard.checksum((uint16_t *)update_val.content, read_size/2)) != header.checksum)
    {
        status = false;
        ERR("checksum is not equal! checksum = %#x\n", checksum_result);
        goto quick_out;
    }
    if (header.change_log.size > read_size || !tea_decode(update_val.content + header.change_log.size, read_size - header.change_log.size)) {
        ERR("Cannot decode update package\n");
        status = false;
        goto quick_out;
    } 

    INFO("checksum check passed!\n");
quick_out:
    return status;
}
static bool update_file_open(void)
{
    bool status = true;
    if((update_val.file_index = fopen(update_val.path, "r")) == NULL)
    {
        status = false;
        ERR("open file <%s> failed\n", update_val.path);
    }
    return status;
}
static void update_file_close(void)
{
    if(update_val.file_index != NULL)
    {
        fclose(update_val.file_index);
        update_val.file_index = NULL;
    }
}
static void update_clear(void)
{
    if(update_val.content != NULL)
    {
        free(update_val.content);
    }
    update_file_close();
}
static bool package_cksum(const uint8_t* write_start, uint32_t* write_size) {
    uint16_t* origin_cksum = (uint16_t* )&write_start[(*write_size) - 2];
    uint16_t cksum_ret = rfBoard.checksum(write_start, (*write_size) - 2);

    log_debug("origin cksum = %d, cksum result = %d\n", *origin_cksum, cksum_ret);

    if ((*origin_cksum) == cksum_ret) {
        *write_size = (*write_size) - 2;

        return true;
    }

    return false;
}
static bool package_crc(const uint8_t* write_start, uint32_t write_size) {
    uint32_t* origin_crc = (uint32_t* )&write_start[write_size - 4];
    uint32_t crc_ret = rfBoard.crc(write_start, (write_size - 4) / 4);

    log_debug("origin crc = %u, cksum crc = %u\n", *origin_crc, crc_ret);

    if ((*origin_crc) == crc_ret) {

        return true;
    }

    return false;
}
static bool update_system(enum apps_type type)
{
    bool status = true;
    char *save_path;
    uint32_t write_size;
    uint8_t *write_start;

    save_path = config.update_path_get();

    switch(type)
    {
        case APP_SYSTEM:
        {
            INFO("updating system...\n");
            snprintf(update_val.path, FILE_PATH_SIZE, "%s%s",
            save_path, "image.ub");
            write_start = update_val.content + header.change_log.size;
            write_size = header.system.size;

            if (!package_cksum(write_start, &write_size)) {
                log_error("package 'system' verify failed!\n");
                return false;
            }
        }break;
        case APP_FPGA:
        {
            INFO("updating fpga...\n");
            snprintf(update_val.path, FILE_PATH_SIZE, "%s%s",
            save_path, "fpga.bit.bin");        
            write_start = update_val.content + header.change_log.size + header.system.size;  
            write_size = header.fpga.size;

            if (!package_cksum(write_start, &write_size)) {
                log_error("package 'fpga' verify failed!\n");
                return false;
            }            
        }break;
        case APP_ENGINE:
        {
            INFO("updating engine...\n");
            snprintf(update_val.path, FILE_PATH_SIZE, "%s%s",
            save_path, "kcsdr_system");        
            write_start = update_val.content + header.change_log.size + header.system.size +
            header.fpga.size + header.rootfs.size + header.pmic.size + header.rfic.size;  
            write_size = header.engine.size;
        }break;
        case APP_UI:
        {
            INFO("updating ui...\n");
            snprintf(update_val.path, FILE_PATH_SIZE, "%s%s",
            save_path, "kcsdr_ui");        
            write_start = update_val.content + header.change_log.size + header.system.size +
            header.fpga.size + header.rootfs.size + header.pmic.size + header.rfic.size + 
            header.engine.size;  
            write_size = header.ui.size;
        }break;
        default:break;
    }

    char *path = NULL;
    //if update file is exist, delete it
    FILE *index = fopen(update_val.path, "w");
    if(index != NULL)
    {
        path = update_val.path;
    }

    if(index == NULL)
    {
        status = false;
        ERR("can not open file: %s\n", path);
        goto quick_out;
    }
    INFO("write start = %d, size = %d\n", write_start , write_size);
    if((fwrite((const void *)write_start,
                1, write_size, index)) != write_size)
    {
        status = false;
        perror("write to file failed  : ");
    }

    fclose(index);

    //update system
    if(type == APP_SYSTEM)
    {
        system("cp /mnt/update/image.ub /mnt/system");
        system("sync");
        system("rm -f /mnt/update/image.ub");
    }
    else if(type == APP_FPGA)
    {
        system("cp /mnt/update/fpga.bit.bin /mnt/system");
        system("sync");
        system("rm -f /mnt/update/fpga.bit.bin");
    }
    system("sync");
quick_out:
    return status;
}
static bool update_rootfs(void)
{
    bool status = true;
    INFO("updating rootfs...\n");

    char *save_path;

    save_path = config.update_path_get();

    uint8_t* write_start = update_val.content + header.change_log.size + header.system.size 
    + header.fpga.size;
    uint32_t write_size = header.rootfs.size;

    if (!package_cksum(write_start, &write_size)) {
        log_error("package 'fs' verify failed!\n");
        return false;
    }    

    snprintf(update_val.path, FILE_PATH_SIZE, "%s%s",
    save_path, "rootfs.cpio");    
    FILE *file_index = fopen(update_val.path, "w");
    if(file_index == NULL)
    {
        status = false;
        ERR("can not open file: %s\n", update_val.path);
        goto quick_out;
    }
    if(fwrite(write_start, 1, write_size, file_index) != write_size)
    {
        status = false;
        ERR("write to file failed ->%d\n", write_size);
    }
    else
    {
        INFO("update rootfs succeeded!\n");     
    }
    fclose(file_index);

    //generate xor check file
    char ck_buf[50];
    snprintf(ck_buf, sizeof(ck_buf), "xorck %s", update_val.path);
    system(ck_buf);     

quick_out:
    return status;
}
static bool update_chip(uint8_t *code_buf, uint32_t size)
{
    bool status = true;
    ASSERT(update_val.chip_write != NULL);
    ASSERT(update_val.chip_read != NULL);

    uint8_t cmd, ret;
    /* step 1: send file */
    uint16_t count = size / PM_ONCE_BYTES;
    uint16_t remain = size % PM_ONCE_BYTES;

    uint16_t once_send_bytes = PM_ONCE_BYTES + 3;
    uint8_t  *once_buf = (uint8_t *)malloc(once_send_bytes);
    if (!once_buf) {
        log_error("Can't alloc once buffer!\n");

        status = false;
        goto error_out;
    }    
    uint8_t  *remain_buf = (uint8_t *)malloc(remain);
    if (!remain_buf) {
        log_error("Can't alloc remain buffer!\n");

        status = false;
        goto error_out;
    }     

    memcpy(remain_buf, code_buf + PM_ONCE_BYTES * count, remain);

    bool is_first = true;
    for(uint16_t i = 0 ; i < count; i++)
    {
        cmd = 0xf2; 
        uint32_t offset = (uint32_t)i * (uint32_t)PM_ONCE_BYTES;
        uint16_t once_size = PM_ONCE_BYTES;

        once_buf[0] = cmd;

        uint16_t tmp = once_size & 0xff;
        once_size = (once_size >> 8) | (tmp << 8);
        memcpy(once_buf + 1, &once_size, sizeof(once_size));
        memcpy(once_buf + 1 + sizeof(once_size), code_buf + offset, PM_ONCE_BYTES);

        update_val.chip_write(once_buf, once_send_bytes);

        uint8_t out_cnt = 10;
        do
        {
            update_processing();
            if(is_first)
            {
                is_first = false;
                sleep(3);
            }
            else
            {
                usleep(300000);
            }
            
            
            ret = update_val.chip_read();
        } while ((ret & UPDATE_BUSY) && (--out_cnt));  

        if(out_cnt == 0)
        {
            DEBUG("wait update busy timeout!\n");
            status = false;
            goto error_out;
        }  
    }  
    uint16_t once_size = remain;   

    uint16_t send_bytes = once_size | UPDATE_END;

    once_buf[0] = cmd;

    uint16_t tmp = send_bytes & 0xff;
    send_bytes = (send_bytes >> 8) | (tmp << 8); 
    memcpy(once_buf + 1, &send_bytes, sizeof(send_bytes));
    memcpy(once_buf + 1 + sizeof(once_size), remain_buf, once_size);

    update_val.chip_write(once_buf, 1 + once_size + sizeof(once_size));

    uint8_t out_cnt = 10;
    do
    {
        sleep(1);

        ret = update_val.chip_read();
    } while ((ret & UPDATE_BUSY) && (--out_cnt)); 

    if((ret & UPDATE_CRC) || (out_cnt == 0))
    {
        status = false;
        DEBUG("pm update failed!\n");
    }

error_out:
    if (once_buf) {
        free(once_buf);
    }
    if (remain_buf) {
        free(remain_buf);
    }
    
    return status; 
}
static bool update_pmic(void)
{
    bool status = true;
    INFO("updating pmic...\n");
    uint8_t *code_buffer = update_val.content + header.change_log.size + header.system.size +
        header.fpga.size + header.rootfs.size;
    uint32_t write_size = header.pmic.size;

    if (!package_crc(code_buffer, write_size)) {
        log_error("package 'pmic' verify failed!\n");
        return false;
    }

    update_val.chip_write = pm.chip_write;
    update_val.chip_read = pm.chip_read;
    if((status = update_chip(code_buffer, write_size)) == false)
    {
        status = false;
        ERR("update PMIC failed!\n");
        goto quick_out;
    }
    INFO("update PMIC succeeded!\n");

quick_out:
    return status;
}
static bool update_rfic(void)
{
    bool status = true;
    INFO("updating rfic...\n");
    uint8_t *code_buffer = update_val.content + header.change_log.size + header.system.size +
        header.fpga.size + header.rootfs.size + header.pmic.size;

    uint32_t write_size = header.rfic.size;

    if (!package_crc(code_buffer, write_size)) {
        log_error("package 'rfic' verify failed!\n");
        return false;
    }
    #define PACKAGE_LEN (68)
    uint8_t  protocol[PACKAGE_LEN];

    memset(&protocol, 0, sizeof(protocol));

    rfBoard.is_update(true);
    //1. send update cmd
    protocol[0] = 0x02;

    uint32_t file_size = write_size;

    uint64_t package_len = file_size;
    memcpy(protocol + 1, &package_len, sizeof(package_len));

    uint32_t package_crc = rfBoard.crc((uint32_t *)protocol, 
    PACKAGE_LEN / 4 - 1);
    // log_debug("get crc = %#x\n", package_crc);
    memcpy(protocol + (PACKAGE_LEN - 4), &package_crc, 4);
    
    rfBoard.chip_write((uint8_t *)protocol, sizeof(protocol));

    // for(uint8_t i = 0; i < sizeof(protocol); i++)
    // {
    //     printf("%#x,", protocol[i]);
    // }
    // printf("\n");
    //2. send file
    const uint8_t send_head = 0x03;

    uint32_t count = file_size / RF_ONCE_BYTES;
    uint32_t remain = file_size % RF_ONCE_BYTES;
    uint8_t *addr = code_buffer;
    for(uint32_t i = 0; i < count; i++)
    {
        addr = code_buffer + i * RF_ONCE_BYTES;

        rfBoard.chip_write((uint8_t *)&send_head, sizeof(send_head));
        rfBoard.chip_write((uint8_t *)addr, RF_ONCE_BYTES);

        usleep(100000);
        update_processing();
    }
    addr = code_buffer + count * RF_ONCE_BYTES;

    uint8_t *buf = (uint8_t *)malloc(remain);
    if (!buf) {
        log_error("Can't alloc rfic buffer!\n");

        status = false;       
        goto error_out;
    }
    memcpy(buf, addr, remain);
    rfBoard.chip_write((uint8_t *)&send_head, sizeof(send_head));
    rfBoard.chip_write((uint8_t *)buf, remain);
    //3. The file has been sent complete
    memset(&protocol, 0, sizeof(protocol));

    protocol[0] = 0x04;
    package_crc = rfBoard.crc((uint32_t *)protocol, 
    PACKAGE_LEN / 4 - 1);
    memcpy(protocol + (PACKAGE_LEN - 4), &package_crc, 4);

    rfBoard.chip_write((uint8_t *)protocol, sizeof(protocol));

error_out:

    if (buf) {
        free(buf);
    }

    rfBoard.is_update(false);
    return status;
}
static void update_version_save(void)
{
    struct version ver;

    config.version_get(&ver);

    snprintf(ver.sys_ver, sizeof(ver.sys_ver),
    "%s", header.version);
    config.version_save(&ver);
}
static bool update_update(void)
{
    bool status = true;

    if((header.system.size != 0) &&
       (header.system.offset != 0))
    {
        update_processing();
        if((status = update_system(APP_SYSTEM)) == false)
        {
            INFO("%s -- %d\n", __func__, __LINE__);
            update_val.status = -OP_ERR_UPDATE_SYSTEM;
            goto quick_out;
        }
    }
    if((header.fpga.size != 0) &&
       (header.fpga.offset != 0))
    {
        update_processing();
        if((status = update_system(APP_FPGA)) == false)
        {
            INFO("%s -- %d\n", __func__, __LINE__);
            update_val.status = -OP_ERR_UPDATE_FPGA;
            goto quick_out;
        }
    }    
    if((header.rootfs.size != 0) &&
       (header.rootfs.offset != 0))
    {
        update_processing();
        if((status = update_rootfs()) == false)
        {
            update_val.status = -OP_ERR_UPDATE_ROOTFS;
            goto quick_out;
        }
    }
    if((header.pmic.size != 0) &&
       (header.pmic.offset != 0))
    {
        if((status = update_pmic()) == false)
        {
            update_val.status = -OP_ERR_UPDATE_PM;
            goto quick_out;
        }
    }
    if((header.rfic.size > 4) &&
       (header.rfic.offset != 0))
    {
        if((status = update_rfic()) == false)
        {
            update_val.status = -OP_ERR_UPDATE_RF;
            goto quick_out;
        }
    }
    if((header.engine.size != 0) &&
       (header.engine.offset != 0))
    {
        update_processing();
        if((status = update_system(APP_ENGINE)) == false)
        {
            INFO("%s -- %d\n", __func__, __LINE__);
            update_val.status = -OP_ERR_UPDATE_ENGINE;
            goto quick_out;
        }
    } 
    if((header.ui.size != 0) &&
       (header.ui.offset != 0))
    {
        update_processing();
        if((status = update_system(APP_UI)) == false)
        {
            INFO("%s -- %d\n", __func__, __LINE__);
            update_val.status = -OP_ERR_UPDATE_UI;
            goto quick_out;
        }
    }         
    update_process_return(100);
    INFO("All of update operation succeeded!\n");

    update_version_save();
quick_out:
    return status;
}
static void * thread_update(void *parameter)
{
    pm.pw_dect(false);
    cb.det(false);    
    
    update_val.status = 0;
    //! get content and check crc
    if(update_crc_check() == false)
    {
        update_val.status = -OP_ERR_UPDATE_CRC;
        goto quick_out;
    }
    //! update
    if(update_update() == false)
    {
        goto quick_out;
    }
quick_out:
    //! clear
    update_clear();
    if(update_val.status < 0)
    {
        update_process_return(update_val.status);
    }
    pm.pw_dect(true);
    cb.det(true);
    return (void *)0;
}
bool update_process(char *buf)
{
    bool status = true;

    if(strncmp(buf, START_UPDATE, strlen(START_UPDATE)) == 0)
    {
        if(pthread_create(&update_val.t_update,NULL,thread_update,NULL) != 0)
        {
            perror("Can not create update thread!");
            status = false;
        }
        int status = pthread_detach(update_val.t_update);
        ASSERT(status == 0);        
    }
    else
    {
        //! find file
        if(update_find_file() == false)
        {
            update_val.status = -OP_ERR_UPDATE_FILE;
            goto quick_out;
        }
        //! get header
        if(update_header_analyze() == false)
        {
            update_val.status = -OP_ERR_UPDATE_FILE;
            goto quick_out;
        }
    }
    return status;
quick_out:
    update_process_return(update_val.status);
    return false;
}
static void update_version_get(char* buf)
{
    memcpy(buf, "V", 1);
    memcpy(buf + 1, header.version, sizeof(header.version));
}

void update_strInit(void)
{
    update.dataInit = update_dataInit;
    update.process = update_process;
    update.update_version = update_version_get;
}
