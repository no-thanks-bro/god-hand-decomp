/* The state of the whole game. */
#ifndef SYS_H
#define SYS_H

#include "types.h"
#include "bit.h"
#include "libgraph.h"

/* GUESS: the name of this class; the game has none for it */
class cSys {
public:
    enum {
        FLAG58C_HOST_DLL = 0x400,  /* m_Flag58c[1]: the modules come from the PC of the developer */
        FLAG594_NO_ALLOC = 0x80000 /* no heap gives out memory */
    };

    unsigned char m_Unknown[0x90];    /* 0x000 */
    u8 field_0x90;                    /* 0x090 GUESS: a menu for the developers is open */
    unsigned char m_Unknown91[7];     /* 0x091 */
    u32 m_PadRepeat;                  /* 0x098 GUESS: the buttons, again and again while they are held */
    unsigned char m_Unknown9C[0x184]; /* 0x09C */
    sceGsDBuffDc m_DBuff;             /* 0x220 */
    unsigned char m_Unknown550[0x14]; /* 0x550 */
    int m_Unknown564;                 /* 0x564 classFADE::start shifts the number of frames to the left by it */
    unsigned char m_Unknown568[0x1C]; /* 0x568 */
    u32 m_Flag584;                    /* 0x584 bit 17: r110 plays the scene that was reserved */
    unsigned int m_Unknown588;        /* 0x588 */
    u32 m_Flag58c[2];                 /* 0x58C asked for by the number of the bit, 0x35 in r104 and r806 */
    u32 m_Flag594;                    /* 0x594 0x800: r104 calls cE3::setEnding after its first scene */
    unsigned char m_Unknown598[0x18]; /* 0x598 */
    unsigned short m_RoomNo;          /* 0x5B0 the room that is played */
    unsigned char m_Unknown5B2[0x26]; /* 0x5B2 */
    unsigned int m_StopFlag;          /* 0x5D8 GUESS: the bits that a sub screen sets while the game waits behind it */
    unsigned int m_Unknown5DC;        /* 0x5DC */
    unsigned int m_StopFlag2;         /* 0x5E0 GUESS: like m_StopFlag */
    u32 m_Unknown5E4[2];              /* 0x5E4 */
    u32 m_Flag5ec;                    /* 0x5EC 0x40000000: the enemy of r704 has come apart */
    unsigned char m_Unknown5F0[0x1C]; /* 0x5F0 */
    u32 m_BgColor;                    /* 0x60C 0x00BBGGRR, for BG_MODE_COLOR */
};

extern cSys Sys;

/* GUESS: the name; 14: classFADE stands still */
inline u8 stopCk(u32 no) { return bitCkTop(&Sys.m_StopFlag2, no); }

#endif
