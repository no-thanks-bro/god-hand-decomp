/* Puts the enemies into the room, as g_RoomSave remembers them (EM_SAVE). */
#ifndef CEMSETPARAM_H
#define CEMSETPARAM_H

#include "types.h"
#include "cRoomSave.h"
#include "vec.h"

class cEmBase;

class cEmSetParam {
public:
    void roomInit();
    void rewriteDataSet(void *data);
    int setData(void *data); /* 0: there are no enemies in it */
    void setEmData(void *data);
    void setEmAll();
    int setEm(u8 no); /* no: EM_SAVE::m_No */
    void updateSetDataPos(u32 no, const cVec &pos);
    void updateSetDataRot(u32 no, f32 angY);
    void updateSetDataAppPattern(u32 no, u8 pattern);
    void updateSetDataFlag(u32 no, u32 flag);
    void updateSetDataHp(u32 no, int hp);
    cVec getSetDataPos(u32 no);
    void stopEmSet1Time(); /* the next time nobody is put into the room */
    /* GUESS: the names; two kinds of enemies (OBJ_ID_EM + 0x20 and 0x23) come along into the next room */
    void initSlot();
    EM_SAVE *getFreeSlot(); /* 0: both are used */
    void saveHp(cEmBase *pEm);
    void keepEm(cEmBase *pEm);

    u8 m_Stop1Time;         /* 0x000 */
    u8 field_0x01[0x3];     /* 0x001 */
    int field_0x04;         /* 0x004 */
    int field_0x08;         /* 0x008 ? */
    int field_0x0c;         /* 0x00C ? */
    EM_SAVE m_Keep[2];      /* 0x010: m_No is 0 when it is free */
    /* size 0x40 */
};

extern cEmSetParam g_EmSet;

#endif
