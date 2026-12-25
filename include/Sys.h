/* The state of the whole game. */
#ifndef SYS_H
#define SYS_H

/* GUESS: the name of this class; the game has none for it */
class cSys {
public:
    unsigned char m_Unknown[0x5D8]; /* 0x000 */
    unsigned int m_StopFlag;        /* 0x5D8 GUESS: the bits that a sub screen sets while the game waits behind it */
    unsigned int m_Unknown5DC;      /* 0x5DC */
    unsigned int m_StopFlag2;       /* 0x5E0 GUESS: like m_StopFlag */
};

extern cSys Sys;

#endif
