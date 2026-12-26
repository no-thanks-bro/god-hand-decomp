/* A line of text that stands on the screen during the game. */
#ifndef CCOCKMESS_H
#define CCOCKMESS_H

#include "types.h"
#include "cCockBase.h"

class cCockMess : public cCockBase {
public:
    enum {
        WORK_TEXT0 = 0,
        WORK_TEXT1 = 1,
        WORK_BACK = 2, /* GUESS */
        WORK_NUM = 3,
        MESS_NONE = 0xFFFF
    };

    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();
    void SetMessNo(u16 no, f32 x, f32 y, u8 alpha); /* only if no text is there */

    cIDWork *m_pWork[WORK_NUM]; /* 0x90 */
    int m_MessNo;               /* 0x9C */
    /* size 0xA0 */
};

#endif
