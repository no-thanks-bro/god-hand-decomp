/* What all sub screens have in common. */
#ifndef CSUBSCRBASE_H
#define CSUBSCRBASE_H

#include "cDvd.h"
#include "cIDBase.h"
#include "cSubScr.h"

class cSubScrBase {
public:
    virtual void init();
    virtual void open();
    virtual void close();
    virtual void move();
    virtual void control();
    virtual void trans();

    void *load(char *name);
    void release();

    /* GUESS: these two; the game has only the last instruction of each */
    bool isLocked() { return m_Locked; }
    bool isHidden() { return m_Hidden; }

    cIDBase m_IdBase;         /* 0x00 */
    void *m_pData;            /* 0x50 */
    eDvdId m_DvdId;           /* 0x54 */
    unsigned char m_Locked;   /* 0x58 GUESS: while it is set the sub screens do not go on */
    unsigned char m_Hidden;   /* 0x59 */
    signed char m_Cursor;     /* 0x5A */
    signed char m_Cursor2;    /* 0x5B */
    signed char m_Cursor3;    /* 0x5C */
    signed char m_Unknown5D;  /* 0x5D */
    eSubScrId m_NextId;       /* 0x60 the screen that follows */
    unsigned char m_Mode;     /* 0x64 */
    unsigned int m_StopFlag;  /* 0x68 what Sys had before open() */
    unsigned int m_StopFlag2; /* 0x6C */
};

#endif
