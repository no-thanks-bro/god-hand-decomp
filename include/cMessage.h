/* The messages on the screen; only what other files use so far. */
#ifndef CMESSAGE_H
#define CMESSAGE_H

#include "types.h"

class cObj;

/* GUESS: that these are static functions of it */
class cMessCommon {
public:
    static int getCodeSize(u16 code);        /* words, with the arguments */
    static int getCodeTime(const u16 *code); /* GUESS: the name; how much later the text goes on behind it */
};

class cMessage {
public:
    enum { MESS_NONE = 0xFFFF };

    void systemInit();
    void roomInit();
    int getWorkNum(u8 group); /* GUESS: the name; the messages with this number at 0x2C */
    u8 isField0xbf0();

    int create(u32 no, cObj *obj, u8 a, s16 b); /* MESS_NONE: it could not be made */
    int getMessNo(u16 kind, u16 no); /* GUESS: the name; the number of a message of the room */
    bool ckMessage(u16 no);
    void deleteMessNo(u16 no);
    void deleteAll();
    void deleteWorkId(u16 id);
    int searchWorkId(u16 id) const; /* 0: it is gone */
    void closeAll();
    void closeMessNo(u16 no);

    u8 field_0x000[0xBDA]; /* 0x000 */
    s16 m_Speed;           /* 0xBDA time that passes in a frame */
    u8 field_0xbdc[0x10];  /* 0xBDC */
    s16 m_Answer;          /* 0xBEC: GUESS: what the player chose; 0: yes */
    u16 m_ScrollMessNo;    /* 0xBEE: the line that cCockScroll shows */
    u8 field_0xbf0;        /* 0xBF0 */
};

extern cMessage *Message;
inline cMessage *&getMessage() { return Message; }

#endif
