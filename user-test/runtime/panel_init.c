/* Restore KC908 LCD on board revisions 0, 1 and 2 after FPGA reload. */
#define _DEFAULT_SOURCE
#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>

static int fpga;
static int gpio(unsigned cmd, uint32_t value)
{
    unsigned long request = _IOWR('m', cmd, unsigned long);
    uint32_t args[3] = { request, 0, value };
    return ioctl(fpga, request, args);
}

static int bit(unsigned value)
{
    if (gpio(0x0b, 0)) return -1;
    usleep(10);
    if (gpio(0x0c, value)) return -1;
    usleep(10);
    if (gpio(0x0b, 1)) return -1;
    usleep(15);
    return 0;
}

static int send9(unsigned data, unsigned value)
{
    if (gpio(0x0a, 0)) return -1;
    usleep(100);
    if (bit(data)) return -1;
    for (unsigned mask = 128; mask; mask >>= 1)
        if (bit(!!(value & mask))) return -1;
    if (gpio(0x0b, 0)) return -1;
    usleep(100);
    if (gpio(0x0a, 1)) return -1;
    usleep(100);
    return 0;
}

/* KC908 production hx908_fb.c, Lcd_Initialize(), new-panel branch.
 * The 16-bit frames keep CS low across the prefix and payload. */
static int send16(unsigned prefix, unsigned value)
{
    if (gpio(0x0a, 0)) return -1;
    usleep(100);
    unsigned frame = (prefix << 8) | value;
    for (unsigned mask = 0x8000; mask; mask >>= 1) {
        if (gpio(0x0b, 0)) return -1;
        usleep(10);
        if (gpio(0x0c, !!(frame & mask)) || gpio(0x0b, 0)) return -1;
        usleep(10);
        if (gpio(0x0b, 1)) return -1;
        usleep(10);
    }
    usleep(100);
    if (gpio(0x0a, 1)) return -1;
    usleep(100);
    return 0;
}

static int init_new_lcd(void)
{
    static const struct {
        unsigned char cmd, count;
        unsigned short delay_us;
        unsigned char data[9];
    } table[] = {
        {0x20, 0, 0, {0}}, {0x29, 0, 0, {0}}, {0x3a, 1, 0, {0x77}},
        {0xb1, 3, 0, {0x00, 0x28, 0x04}},
        {0xb2, 2, 0, {0x10, 0xc8}},
        {0xb3, 1, 0, {0x00}}, {0xb4, 1, 0, {0x04}},
        {0xb5, 5, 0, {0x10, 0x30, 0x30, 0x00, 0x00}},
        {0xb6, 6, 0, {0x01, 0x18, 0x02, 0x40, 0x10, 0x00}},
        {0xc0, 2, 0, {0x01, 0x18}},
        {0xc3, 5, 400, {0x03, 0x04, 0x03, 0x03, 0x03}},
        {0xc4, 6, 200, {0x02, 0x23, 0x11, 0x12, 0x02, 0x77}},
        {0xc5, 1, 200, {0x73}},
        {0xc6, 3, 100, {0x24, 0x60, 0x00}},
        {0xd0, 9, 0, {0x14, 1, 0x53, 0x25, 2, 2, 0x66, 0x14, 3}},
        {0xd1, 9, 0, {0x14, 1, 0x53, 0x07, 2, 2, 0x66, 0x14, 3}},
        {0xd2, 9, 0, {0x14, 1, 0x53, 0x25, 2, 2, 0x66, 0x14, 3}},
        {0xd3, 9, 0, {0x14, 1, 0x53, 0x07, 2, 2, 0x66, 0x14, 3}},
        {0xd4, 9, 0, {0x14, 1, 0x53, 0x25, 2, 2, 0x66, 0x14, 3}},
        {0xd5, 9, 0, {0x14, 1, 0x53, 0x07, 2, 2, 0x66, 0x14, 3}},
        {0x11, 0, 1000, {0}},
        {0x36, 1, 0, {0x00}}, {0x51, 1, 0, {0xff}}, {0x53, 1, 0, {0x24}}
    };
    for (unsigned i = 0; i < sizeof(table) / sizeof(table[0]); ++i) {
        if (send16(0x70, table[i].cmd)) return -1;
        for (unsigned j = 0; j < table[i].count; ++j)
            if (send16(0x72, table[i].data[j])) return -1;
        if (table[i].delay_us) usleep(table[i].delay_us);
    }
    return 0;
}

int main(void)
{
    unsigned char reg = 0x24, val = 0;
    struct i2c_msg m[2] = {{.addr = 0x0a, .len = 1, .buf = &reg},
                           {.addr = 0x0a, .flags = I2C_M_RD, .len = 1, .buf = &val}};
    struct i2c_rdwr_ioctl_data t = {m, 2};
    static const unsigned char seq[][2] = {
        {0, 0x36}, {1, 0x00}, {0, 0x3a}, {1, 0x70}, {0, 0xb0}, {1, 0x00},
        {0, 0xb8}, {1, 0x01}, {0, 0xb9}, {1, 0x01}, {1, 0xf0}, {0, 0xb0}, {1, 0x03}
    };
    int fd = open("/dev/i2c-0", O_RDWR);
    if (fd < 0) return 2;
    int rc = ioctl(fd, I2C_RDWR, &t);
    close(fd);
    /* pm_current_ver(): active-low bits 0..2 board, bit 3 panel. */
    unsigned id = (~val) & 15;
    /* Board 0 uses panel brightness commands, 1/2 use the MCU.
     * Leave brightness control to the original measurement software. */
    const unsigned board = id & 7;
    if (rc != 2 || board > 2) {
        fprintf(stderr, "HX-LCD refuses board/panel raw=%02x\n", val);
        return 2;
    }
    fpga = open("/dev/fpga", O_RDWR);
    if (fpga < 0) return 1;
    if (gpio(0x0a, 1)) goto fail;
    if (id & 8) {
        usleep(100);
        if (gpio(0x0a, 0)) goto fail;
    }
    if (gpio(0x08, UINT32_C(0xfffffffb))) goto fail;
    usleep(20000);
    if (gpio(0x08, UINT32_MAX)) goto fail;
    usleep(20000);
    if (id & 8) {
        if (init_new_lcd()) goto fail;
    } else {
        if (send9(0, 0x29) || send9(0, 0x11)) goto fail;
        usleep(125000);
        for (unsigned i = 0; i < sizeof(seq) / sizeof(seq[0]); ++i)
            if (send9(seq[i][0], seq[i][1])) goto fail;
    }
    close(fpga);
    puts((id & 8) ? "HX-LCD new panel initialization sent" :
                    "HX-LCD legacy panel initialization sent");
    return 0;
fail:
    perror("HX-LCD ioctl");
    gpio(0x0a, 1);
    gpio(0x08, UINT32_MAX);
    close(fpga);
    return 1;
}
