#ifndef __USB3_0_H__
#define __USB3_0_H__
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#define KC908_CMD_NAME                  (0X40)
#define KC908_CMD_ID                    (0x41)
#define KC908_CMD_PAR                   (0x42)

#define KC908_RX_CMD_PORT_SET           (0x01)
#define KC908_RX_CMD_CENT_FREQ_SET      (0x02)
#define KC908_RX_CMD_ATT_SET            (0x03)
#define KC908_RX_CMD_GAIN_SET           (0x04)
#define KC908_RX_CMD_BANDWIDTH_SET      (0x05)
#define KC908_RX_CMD_START              (0x06)
#define KC908_RX_CMD_STOP               (0x07)
#define KC908_RX_CMD_AMP                (0x08)
#define KC908_RX_CONNECT                (0x09)
#define KC908_RX_DISCONNECT             (0x0a)

#define KC908_TX_CMD_PORT_SET           (0x81)
#define KC908_TX_CMD_CENT_FREQ_SET      (0x82)
#define KC908_TX_CMD_ATT_SET            (0x83)
#define KC908_TX_CMD_GAIN_SET           (0x84)
#define KC908_TX_CMD_BANDWIDTH_SET      (0x85)
#define KC908_TX_CMD_START              (0x86)
#define KC908_TX_CMD_STOP               (0x87)

#define KC908_TX_CMD_TAIL               (0xBF)

#define KC908_RESERVED_SLOT_7                (0xC0)
#define KC908_RESERVED_SLOT_8             (0xC1)

struct usb3FuncStr
{
    bool (*dataInit)(void);
    bool (*threadCreate)(void);
    bool (*is_running)(void);
    void (*disconnect)(void);
    void (*sw)(bool on);
};

extern struct usb3FuncStr usb3;
extern void usb3_strInit(void);
#endif
