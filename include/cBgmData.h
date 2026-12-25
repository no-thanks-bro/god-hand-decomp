/* A block of music: the file with its headers. */
#ifndef CBGMDATA_H
#define CBGMDATA_H

#include "types.h"

struct SDE_LONG_HED;

class cBgmData {
public:
    /* m_State. GUESS: the name; the values before it are not known */
    enum {
        STATE_READY = 0xF
    };

    int IsReady();
    SDE_LONG_HED *GetHeadPtr(); /* 0: not there yet */

    int field_0x00;        /* 0x00 */
    int m_State;           /* 0x04 */
    int field_0x08;        /* 0x08 */
    SDE_LONG_HED *m_pHead; /* 0x0C */
    u8 field_0x10[0x34];   /* 0x10 */
};

#endif
