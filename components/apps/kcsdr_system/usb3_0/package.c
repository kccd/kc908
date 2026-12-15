#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "package.h"
#include "../debug.h"

struct package_api package;

struct 
{
    bool is_little;
}package_val;

static uint64_t package_header_gen(package_header *header)
{
    uint64_t header_format = 0;

    //package type
    header_format |= (uint64_t)header->type << 60;
    //time flag
    header_format |= (uint64_t)header->has_time_flag << 61;
    //serinal number
    header_format |= (uint64_t)header->serial_num << 48;
    //package length
    header_format |= (uint64_t)header->len << 32;
    //id
    header_format |= header->id;

    return header_format;
}
static void package_be2le_16(uint16_t *buf)
{
    uint16_t tmp = 0;

    tmp = (*buf) >> 8;
    tmp |= ((*buf) & 0xff) << 8;

    *buf = tmp;
}
static void package_be2le_32(uint32_t *buf)
{
    uint16_t low = (uint16_t *)buf;
    uint16_t high = (uint16_t *)buf + 1;

    package_be2le_16(&low);
    package_be2le_16(&high);

    *buf = (uint32_t)low << 16 | high;
}
static void package_be2le_64(uint64_t *buf)
{
    uint32_t low = (uint32_t *)buf;
    uint32_t high = (uint32_t *)buf + 1;

    package_be2le_32(&low);
    package_be2le_32(&high);

    *buf = (uint64_t)low << 32 | high;
}

static void package_cmd(uint32_t cmd, uint8_t *data, uint8_t data_len, uint8_t *buf, uint8_t buf_len)
{
    package_header header = 
    {
        .type = PACKAGE_CMD,
        .has_time_flag = false,
        .serial_num = 0,
        .len = sizeof(uint64_t) + sizeof(cmd) + data_len,
        .id = 0,
    };

    uint64_t header_format = package_header_gen(&header);
    if(package_val.is_little == false)
    {
        package_be2le_64(&header_format);
        // package_be2le_64((uint64_t *)data);
        package_be2le_32(&cmd);
    }


    uint64_t check_head = PACKAGE_CHECK_HEAD;

    memcpy(buf, &check_head, sizeof(check_head));
    memcpy(buf + sizeof(check_head), &header_format, sizeof(header_format));
    memcpy(buf + sizeof(check_head) + sizeof(header_format), &cmd, sizeof(cmd));
    memcpy(buf + sizeof(check_head) + sizeof(header_format) + sizeof(cmd)
    , data, data_len);
    memset(buf + header.len +  sizeof(check_head), 0, buf_len - header.len - sizeof(check_head));

    log_debug("send cmd len = %d\n", header.len + sizeof(check_head));
}
static void unpackge(const uint32_t *in, uint32_t *out, package_header *header)
{
    uint64_t u64_header = (uint64_t)in[1] << 32 | in[0];
    //! package type
    header->type = ((u64_header >> 62) << 2) | ((u64_header >> 60) & 0x01);
    // printf("type = %s\n", header->type == PACKAGE_CMD ? "command" : "flow control");
    //! package time flag
    header->has_time_flag = (uint8_t)(u64_header >> 61) & 0x01;
    // printf("time flag = %s\n", header->has_time_flag == true ? "true" : "false");
    //! package serial number
    header->serial_num = (u64_header >> 48) & 0xfff;
    // printf("serial number = %d\n", header->serial_num);
    //! package length
    header->len = (u64_header >> 32) & 0xffff;
    // printf("length = %d\n", header->len);
    //! package stream ID
    header->id = u64_header;
    // printf("stream id = %u\n", header->id);

    memcpy(out, (in + 2), (header->len - 8));
}

void package_str_init(void)
{
    uint32_t val = 0x12345678;
    uint8_t *data = (uint8_t *)&val;
    if(*data == 0x78)
    {
        package_val.is_little = true;
    }

    log_debug("It is %s endian arch\n", 
    package_val.is_little ? "little" : "big");

    package.cmd = package_cmd;
    package.unpackge = unpackge;
}