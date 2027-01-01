/* The texts of a scene. */
#ifndef CEVENTMESSAGE_H
#define CEVENTMESSAGE_H

#include "types.h"

class cEventMessage {
public:
    void initPlay();
    void movePlay() const;
    void quitPlay();
    int isEndMessage();
    void setMessage(u16 no);
    void closeMessage(u16 no);
    void deleteMessage(u16 no);

    u16 m_MessNo; /* 0x0 0xFFFF: none */
    u16 m_WorkId; /* 0x2 */
    /* size 0x4 or more */
};

extern cEventMessage EventMessage;

#endif
