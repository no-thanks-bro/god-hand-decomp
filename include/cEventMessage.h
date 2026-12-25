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
    void setMessage(u16);
    void closeMessage(u16);
    void deleteMessage(u16);

    u16 field_0x00; /* 0x000 */
    u16 field_0x02; /* 0x002 */
    /* size 0x4 or more */
};

extern cEventMessage EventMessage;

#endif
