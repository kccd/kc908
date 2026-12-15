#ifndef __CONFIG_H__
#define __CONFIG_H__
#include <stdint.h>
#include <stdbool.h>

struct version
{
    char     sys_ver[30];
    uint32_t mb;
    uint32_t rb;
    uint32_t engine;
    uint32_t pm;
    uint32_t rfm;
    uint64_t rf_id;
    uint8_t  dvs_id[10];
};

#define MAX_LEN 	(20)
#define NAME_LEN    (8)
#define HEAD_CK     (0xf5)
typedef enum
{
    GEN_NAME = 0x12,
    GEN_P1RX = 0x31,
    GEN_P2RX = 0x59,
    GEN_P1TX = 0xa5,
    GEN_P2TX = 0x87,
}genType;

#ifdef _MSC_VER
#pragma pack(push, 1)
#endif
struct head
{
    uint8_t ck;
    uint8_t type;
#ifdef _MSC_VER
};
#pragma pack(pop)
#else
}__attribute__((__packed__));
#endif

#ifdef _MSC_VER
#pragma pack(push, 1)
#endif
struct devname
{
    struct head h;
    char    val[NAME_LEN];
#ifdef _MSC_VER
};
#pragma pack(pop)
#else
}__attribute__((__packed__));
#endif

#ifdef _MSC_VER
#pragma pack(push, 1)
#endif
struct range
{
    struct head h;
    uint16_t str;
    uint16_t stop;
#ifdef _MSC_VER
};
#pragma pack(pop)
#else
}__attribute__((__packed__));
#endif

#ifdef _MSC_VER
#pragma pack(push, 1)
#endif
struct user_custom
{
    struct devname name;
    struct range p1rx;
    struct range p2rx;
    struct range p1tx;
    struct range p2tx;
#ifdef _MSC_VER
};
#pragma pack(pop)
#else
}__attribute__((__packed__));
#endif

struct config_val
{
    struct version      system;
    struct user_custom  custom;
    char                serial[20];
};
typedef enum 
{
    FLAG,
    XTAL,
    SLOPE,
    FIR,
    RX_FREQ_RES_P1,
    RX_FREQ_RES_P2,
    TX_FREQ_RES_P1,
    TX_FREQ_RES_P2,
    RCV_FILTER_META,
    RCV_FILTER_DATA,
    RCV_ATT_IMPEDANCE_META,
    RCV_ATT_IMPEDANCE_DATA,        
}cal_type_t;

#define FILE_NAME_LEN    (30)
#define FILE_MAXIMUM_NUM (10)
typedef struct __attribute__((__packed__))
{
    char        name[FILE_NAME_LEN];
    uint32_t    offset;
    uint32_t    size;
}single_file_t;
typedef struct __attribute__((__packed__))
{
    uint32_t            magic;
    single_file_t       sf[FILE_MAXIMUM_NUM];   
    uint16_t            checksum;
    uint8_t             remain;
}user_file_t;

typedef struct
{
    bool (*init)(void);
    bool (*free)(void);
    void (*version_get)(struct version *ver);
    void (*version_save)(struct version *ver);
    char* (*ui_save_path_get)(void);
    void (*serial_num_get)(char *serial, uint8_t size);
    void (*freq_range_get)(struct user_custom *range);
    bool (*cal_get)(uint8_t *buf, uint32_t size, cal_type_t type);
    bool (*cal_save)(uint8_t *buf, uint32_t size, cal_type_t type);
    void (*sdcard_det)(void);
    void (*sdcard_path_get)(uint32_t *addr);
    void (*rb_version_set)(uint32_t rb);
    void (*mb_version_set)(uint32_t mb);
    char * (*update_path_get)(void);
    bool (*have_sdcard)(void);
    void (*custom_init)(void);
    void (*copy_log_to_sdcard)(void);
    uint8_t (*get_copy_log_stat)(void);
    void (*clear_log)(void);
}config_func_str;
extern config_func_str  config;
extern void config_func_str_init(void);

#endif

