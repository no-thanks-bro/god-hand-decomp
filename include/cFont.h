/* The letters on the screen; their packets stand in a buffer for each of the two pictures. */
#ifndef CFONT_H
#define CFONT_H

#include "types.h"

class cFont {
public:
    enum {
        PACKET_SIZE = 0x15000
    };

    void *allocPacket(u32 size); /* 0: the buffer is full */
    void setColor(u32 color);    /* red in the lowest byte */
    u8 getAttr(u16 code);        /* GUESS: the name; bit 0: the letter makes no sound */

    u8 field_0x00000[0x50];         /* 0x00000 */
    u8 m_Packet[2][PACKET_SIZE];    /* 0x00050 */
    u8 field_0x2a050[0x4];          /* 0x2A050 */
    u8 *m_pPacket;                  /* 0x2A054 the free part of the buffer */
    u8 *m_pPacketEnd;               /* 0x2A058 */
    u8 field_0x2a05c[0x30];         /* 0x2A05C */
    u32 m_PacketMax;                /* 0x2A08C the most that was ever used */
    /* size 0x2A090 or more */
};

extern cFont *Font;

#endif
