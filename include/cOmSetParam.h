/* The objects that stand in a room from its start. */
#ifndef COMSETPARAM_H
#define COMSETPARAM_H

#include "cOmBase.h"
#include "types.h"

/* GUESS: the names of the types and of the members */
struct OM_SET_FILE {
    enum { MAGIC = 0x00534D4F }; /* "OMS" */

    u32 magic;         /* 0x0 */
    u32 num;           /* 0x4 */
    u32 version;       /* 0x8: below 2 the objects have no names and begin at 0xC, else behind this */
    u8 oldSet[4];      /* 0xC: OM_SET_DATA of a file below version 2 */
    /* size 0x10 */
};

class cOmSetParam {
public:
    cOmSetParam() { clear(); }
    void clear() {
        m_pFile = 0;
        m_pSet = 0;
    }
    int checkData(void *pData);
    int setOmData(void *pData);

    OM_SET_FILE *m_pFile; /* 0x0 */
    OM_SET_DATA *m_pSet;  /* 0x4 */
};

#endif
