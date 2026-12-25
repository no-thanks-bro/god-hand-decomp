/* The messages on the screen; only what other files use so far. */
#ifndef CMESSAGE_H
#define CMESSAGE_H

#include "types.h"

class cObj;

class cMessage {
public:
    enum { MESS_NONE = 0xFFFF };

    int create(u32 no, cObj *obj, u8 a, s16 b); /* MESS_NONE: it could not be made */
    bool ckMessage(u16 no);
    void deleteMessNo(u16 no);
    void deleteAll();

    u8 field_0x000[0xBEC]; /* 0x000 */
    s16 m_Answer;          /* 0xBEC: GUESS: what the player chose; 0: yes */
};

extern cMessage *Message;

#endif
