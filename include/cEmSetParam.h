/* Puts the enemies into the room, as g_RoomSave remembers them (EM_SAVE). */
#ifndef CEMSETPARAM_H
#define CEMSETPARAM_H

#include "types.h"
#include "cRoomSave.h"
#include "vec.h"

class cEmBase;

/* the enemies of a room, as its file has them */
struct EM_SET_FILE {
    enum { MAGIC = 0x00534D45 }; /* "EMS" */

    u32 magic;          /* 0x0 */
    int num;            /* 0x4 */
    u8 field_0x08[0x4]; /* 0x8 */

    EM_SET *getSet() { return (EM_SET *)(this + 1); } /* num of them */
};

class cEmSetParam {
public:
    enum {
        KEEP_NUM = 2
    };

    cEmSetParam() { roomInit(); }

    void roomInit();
    void rewriteDataSet(void *data);
    int setData(void *data); /* 0: there are no enemies in it */
    void setEmData(void *data);
    void setEmAll();
    cEmBase *createEm(EM_SAVE *pSave); /* GUESS: the name; 0: it could not be made */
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
    bool setKeptEm(); /* makes them again; false: there was none */
    void loadExtraEm(); /* the data of a kind that is not in the file of the room but can still come */

    u8 m_Stop1Time;         /* 0x000 */
    int m_ExtraId;          /* 0x004 eObjId of the enemy that came along, 0xFFFF = none */
    EM_SET_FILE *m_pFile;   /* 0x008 */
    EM_SET *m_pSet;         /* 0x00C */
    EM_SAVE m_Keep[KEEP_NUM]; /* 0x010 m_No is 0 when it is free */
    /* size 0x40 */
};

extern cEmSetParam g_EmSet;

#endif
