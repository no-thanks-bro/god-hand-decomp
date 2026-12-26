/* A block of sounds: a file with its headers and samples. cSnd has 52 of them. */
#ifndef CSEDATA_H
#define CSEDATA_H

#include "types.h"

class cSeData {
public:
    /* m_State. GUESS: the names */
    enum {
        STATE_FREE,
        STATE_LOAD,
        STATE_ALIVE,
        STATE_RELEASE
    };
    enum {
        ID_NONE = -1,
        ID_FILE = 0x7FFFFFFF /* the data has no number of its own */
    };

    /* GUESS: the names, but that of IsAlive */
    cSeData();
    void Release();
    void Move();
    int Load(int no, char *name); /* se/<name>.ses; 0: it could not begin */
    int Load(int no, int id);
    int Set(int no, u32 *data, int id);
    int IsAlive();
    int IsFree();
    int IsRelease();
    void SetRelease();

    int m_State;           /* 0x00 */
    int field_0x04;        /* 0x04 */
    void *m_pHeap;         /* 0x08 */
    int field_0x0c;        /* 0x0C */
    u32 *m_pData;          /* 0x10 */
    u8 field_0x14[0x18];   /* 0x14 */
    int m_No;              /* 0x2C: its number in cSnd */
    u8 field_0x30[0xC];    /* 0x30 */
    int m_Id;              /* 0x3C: of the enemy or the room */
};

#endif
