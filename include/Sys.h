/* The state of the whole game. */
#ifndef SYS_H
#define SYS_H

#include "types.h"
#include "vec.h"
#include "bit.h"
#include "libgraph.h"

/* GUESS: the name of this class; the game has none for it */
class cSys {
public:
    enum {
        FLAG58C_HOST_DLL = 0x400,  /* m_Flag58c[1]: the modules come from the PC of the developer */
        FLAG594_NO_ALLOC = 0x80000 /* m_Flag58c[2]: no heap gives out memory */
    };
    /* numbers of the bits of m_Flag5e4 */
    enum {
        FLAG5E4_SAVE_LOAD = 62, /* a screen for saving or loading is asked for or open */
        FLAG5E4_MC_TASK = 63    /* the task of the memory card runs */
    };

    /* m_Language */
    enum {
        LANGUAGE_JP = 0, /* GUESS: its files have no mark */
        LANGUAGE_US = 1,
        LANGUAGE_EN = 2,
        LANGUAGE_FR = 3,
        LANGUAGE_GE = 4,
        LANGUAGE_IT = 5,
        LANGUAGE_SP = 6
    };

    unsigned char m_Unknown[0x90];    /* 0x000 */
    u8 field_0x90;                    /* 0x090 GUESS: a menu for the developers is open */
    unsigned char m_Unknown91[7];     /* 0x091 */
    u32 m_PadRepeat;                  /* 0x098 GUESS: the buttons, again and again while they are held */
    unsigned char m_Unknown9C[0x184]; /* 0x09C */
    sceGsDBuffDc m_DBuff;             /* 0x220 */
    unsigned char m_Unknown550[0x4];  /* 0x550 */
    u32 *m_pTex;                      /* 0x554 GUESS: textures that are always there; [2] is the offset of the one for the parts of the screen */
    unsigned char m_Unknown558[0xC];  /* 0x558 */
    int m_Unknown564;                 /* 0x564 classFADE::start shifts the number of frames to the left by it */
    unsigned char m_Unknown568[0x4];  /* 0x568 */
    int m_Language;                   /* 0x56C */
    unsigned char m_Unknown570[0x14]; /* 0x570 */
    u32 m_Flag584;                    /* 0x584 bit 17: r110 plays the scene that was reserved */
    unsigned int m_Unknown588;        /* 0x588 */
    /* 0x58C asked for by the number of the bit: 0x35 in r104 and r806, 0x4B: r104 calls cE3::setEnding after its first scene */
    u32 m_Flag58c[4];
    unsigned char m_Unknown59C[0x8];  /* 0x59C */
    u32 *m_pRoomJumpTbl;              /* 0x5A4 where the player can appear in each room, see cRoomJump */
    unsigned char m_Unknown5A8[0x8];  /* 0x5A8 */
    union {
        unsigned short m_RoomNo;      /* 0x5B0 the room that is played */
        struct {
            u8 m_Room;                /* 0x5B0 */
            u8 m_Stage;               /* 0x5B1 */
        };
    };
    unsigned char m_Unknown5B2[0x2];  /* 0x5B2 */
    u16 m_NextRoomNo;                 /* 0x5B4 */
    unsigned char m_Unknown5B6[0x4];  /* 0x5B6 */
    u8 m_Unknown5BA;                  /* 0x5BA */
    unsigned char m_Unknown5BB[0x5];  /* 0x5BB */
    cVec m_NextPos;                   /* 0x5C0 where the player appears in the next room */
    f32 m_NextAngY;                   /* 0x5D0 */
    unsigned char m_Unknown5D4[0x4];  /* 0x5D4 */
    u32 m_StopFlag[2];                /* 0x5D8 GUESS: the bits that a sub screen sets while the game waits behind it */
    u32 m_StopFlag2;                  /* 0x5E0 GUESS: like m_StopFlag */
    u32 m_Flag5e4[2];                 /* 0x5E4 asked for by the number of the bit, FLAG5E4_... */
    u32 m_Flag5ec;                    /* 0x5EC 0x40000000: the enemy of r704 has come apart */
    unsigned char m_Unknown5F0[0x1C]; /* 0x5F0 */
    u32 m_BgColor;                    /* 0x60C 0x00BBGGRR, for BG_MODE_COLOR */
};

extern cSys Sys;

/* GUESS: the name; 14: classFADE stands still */
inline u8 stopCk(u32 no) { return bitCkTop(&Sys.m_StopFlag2, no); }

#endif
