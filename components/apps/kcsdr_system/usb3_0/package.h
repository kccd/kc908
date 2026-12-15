#ifndef __PACKAGE_H__
#define __PACKAGE_H__

#include <stdbool.h>
#include <stdint.h>

#define PACKAGE_CHECK_HEAD  (0x1023456789abcdef)

typedef enum
{
    PACKAGE_DATA = 0x00,
    PACKAGE_END = 0x01,
    PACKAGE_FLOW_CTL = 0x04,
    PACKAGE_CMD = 0x08,
    PACKAGE_ACK = 0x0c,
    PACKAGE_ERR = 0x0d,
}package_type;
typedef struct 
{
    package_type    type;
    bool            has_time_flag;
    uint16_t        serial_num;
    uint16_t        len;
    uint32_t        id;
}package_header;
struct package_api
{
    void (*cmd)(uint32_t cmd, uint8_t *data, uint8_t data_len, 
                uint8_t *buf, uint8_t buf_len);
    void (*unpackge)(const uint32_t *in, uint32_t *out, package_header *header);
};

extern struct package_api package;
extern void package_str_init(void);
#endif
