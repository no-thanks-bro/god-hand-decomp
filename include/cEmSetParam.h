/* Puts the enemies into the room, as g_RoomSave remembers them (EM_SAVE). */
#ifndef CEMSETPARAM_H
#define CEMSETPARAM_H

#include "types.h"
#include "vec.h"

class cEmSetParam {
public:
    void roomInit();
    void rewriteDataSet(void *data);
    void setEmData(void *data);
    void setEmAll();
    int setEm(u8 no); /* no: EM_SAVE::m_No */
    void updateSetDataPos(u32 no, const cVec &pos);
    void updateSetDataRot(u32 no, f32 angY);
    void updateSetDataAppPattern(u32 no, u8 pattern);
    void updateSetDataFlag(u32 no, u32 flag);
    cVec getSetDataPos(u32 no);
    void stopEmSet1Time(); /* the next time nobody is put into the room */

    u8 m_Stop1Time;         /* 0x000 */
    u8 field_0x01[0x3];     /* 0x001 */
    int field_0x04;         /* 0x004 */
    int field_0x08;         /* 0x008 ? */
    int field_0x0c;         /* 0x00C ? */
    u8 field_0x10[0x12];    /* 0x010 */
    u8 field_0x22;          /* 0x022 ? */
    u8 field_0x23;          /* 0x023 */
    u8 field_0x24[0x2];     /* 0x024 */
    s16 field_0x26;         /* 0x026 ? */
    u8 field_0x28[0x13];    /* 0x028 */
    u8 field_0x3b;          /* 0x03B */
    /* size 0x3C or more */
};

extern cEmSetParam g_EmSet;

#endif
