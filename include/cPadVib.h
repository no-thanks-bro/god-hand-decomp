/* The sequences of vibration of the pad. */
#ifndef CPADVIB_H
#define CPADVIB_H

#include "types.h"

class cPadVib {
public:
    /* The file. GUESS: the names of these types and of all members */
    struct KEY {
        u8 m_Power;  /* 0x0 */
        u16 m_Frame; /* 0x2 */
    };
    struct SEQ {
        u8 m_LargeNum; /* 0x0 how many keys for the large motor */
        u8 m_SmallNum; /* 0x1 those of the small motor stand behind them */
        u16 m_KeyNo;   /* 0x2 */
    };
    struct FILE_HEAD {
        u16 m_SeqNum;  /* 0x0 */
        u16 field_0x2; /* 0x2 */
        SEQ m_Seq[1];  /* 0x4 m_SeqNum of them, and the keys behind them */
    };
    enum {
        FLAG_LOOP = 1 /* in m_Flag */
    };

    void systemInit();
    void moveCk(); /* GUESS: the name */
    /* GUESS: the names of the next six */
    void move();
    bool isOff() { return m_IsOn == false; }
    int getLastFrame();
    int getPower(KEY *pKey, int num, f32 frame); /* between two keys */
    KEY *findKeyBefore(KEY *pKey, int num, f32 frame);
    KEY *findKeyBehind(KEY *pKey, int num, f32 frame);
    void setSeq(int no, u32 flag, f32 speed); /* GUESS: the names of the last two */
    void stopSeq();

    FILE_HEAD *m_pFile; /* 0x00 */
    SEQ *m_pSeq;        /* 0x04 0: none is running */
    KEY *m_pLarge;      /* 0x08 */
    KEY *m_pSmall;      /* 0x0C */
    bool m_IsOn : 1;    /* 0x10 */
    int m_SeqNo;        /* 0x14 */
    u32 m_Flag;         /* 0x18 */
    f32 m_Speed;        /* 0x1C frames for each frame of the game */
    f32 m_Frame;        /* 0x20 */
    u32 m_SmallSum;     /* 0x24 the small motor is only on or off: it runs each time the sum is full */
    /* size 0x28 */
};

extern cPadVib PadVib;

#endif
