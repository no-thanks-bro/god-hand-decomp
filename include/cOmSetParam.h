/* The objects that stand in a room from its start. */
#ifndef COMSETPARAM_H
#define COMSETPARAM_H

#include "types.h"

/* GUESS: the names of the members */
class cOmSetParam {
public:
    cOmSetParam() {
        m_Num = 0;
        m_pData = 0;
    }
    void setOmData(void *pData);

    void *m_pData; /* 0x0 */
    int m_Num;     /* 0x4 */
};

#endif
