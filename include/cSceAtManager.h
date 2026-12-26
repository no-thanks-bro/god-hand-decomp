/* The places of a room where something happens when the player stands there: doors, messages, things to pick up. */
#ifndef CSCEATMANAGER_H
#define CSCEATMANAGER_H

#include "types.h"
#include "cArea.h"

class cObj;
class cSceAtUnit;
class cVec;

/* GUESS: the names of the values of all seven types; the game only shows the numbers */
enum eSceAt_id {
    SCE_AT_JUMP = 1, /* a door: the way to another room */
    SCE_AT_MESS = 4  /* shows a message */
};

enum eAreaHitType {
    AREA_HIT_0,
    AREA_HIT_1
};

enum eAreaTrgType {
    AREA_TRG_NONE = 0, /* AtDataSet_exec: stays as it is */
    AREA_TRG_8 = 8
};

enum eActType {
    ACT_TYPE_0,
    ACT_TYPE_2 = 2,
    ACT_TYPE_14 = 14,
    ACT_TYPE_PICK_UP = 27, /* an object, cOmBase::setPickUpButton */
    ACT_TYPE_TUTORIAL = 40 /* a text at a sign, cOmeb */
};

enum eAreaType {
    AREA_TYPE_0,
    AREA_TYPE_1
};

/* which list of cSceAtManager a unit is in */
enum eScePriority {
    SCE_PRIORITY_0,
    SCE_PRIORITY_1,
    SCE_PRIORITY_3 = 3,
    SCE_PRIORITY_4 = 4
};

/* which bits of cSceAtUnit::m_HitFlag are asked for */
enum eScehitType {
    SCE_HIT_0,
    SCE_HIT_1,
    SCE_HIT_2,
    SCE_HIT_3,
    SCE_HIT_4,
    SCE_HIT_5,
    SCE_HIT_6,
    SCE_HIT_7
};

class cSceAtUnit {
public:
    void AtInit(eSceAt_id id, eAreaHitType hitType, eAreaTrgType trgType, eActType actType);
    void AreaSet(cVec &pos, f32 a, f32 b, eAreaType type);
    void ActTypeSet(eActType type, eActType type2);
    void SetEnable(u8);
    void SetDisable(u8);
    void getCenterPos(cVec &pos);

    u32 field_0x00;       /* 0x00 the next unit */
    cArea m_Area;         /* 0x04 */
    u8 m_Flag;            /* 0x34 1: enabled */
    u8 m_Id;              /* 0x35 eSceAt_id */
    u16 m_No;             /* 0x36 0xFFFF: none (cSceAtManager::getUnit) */
    u8 m_HitType;         /* 0x38 eAreaHitType */
    u8 m_Priority;        /* 0x39 eScePriority */
    u8 m_ActType;         /* 0x3A eActType */
    u8 m_TrgType;         /* 0x3B eAreaTrgType */
    void *m_pExecFunc;    /* 0x3C AtDataSet_exec */
    void *m_pExecArg;     /* 0x40 */
    u8 field_0x44;        /* 0x44 */
    s8 field_0x45[0x3];   /* 0x45 */
    cObj *m_pObj;         /* 0x48 the object it moves with */
    s16 field_0x4c;       /* 0x4C */
    u8 m_TrgTypeOld;      /* 0x4E given back by AtDataReset */
    u8 field_0x4f;        /* 0x4F */
    u32 m_HitFlag;        /* 0x50 */
    u8 m_ActType2;        /* 0x54 eActType */
    u8 field_0x55[0x7];   /* 0x55 */
    /* depends on m_Id */
    union {
        struct {
            f32 m_Pos[3];         /* 0x5C where the player stands after the jump */
            u8 field_0x68[0x8];   /* 0x68 */
            void *m_pDoorArg;     /* 0x70 SetDoorFunc */
            void *m_pDoorFunc;    /* 0x74 */
            u8 field_0x78;        /* 0x78 */
            u8 m_JumpNo;          /* 0x79 cSceAtManager::getJumpPointAt */
        } m_Jump;
        struct {
            u8 field_0x5c[0x2];   /* 0x5C */
            u16 m_MessNo;         /* 0x5E */
        } m_Mess;
        u8 m_Data[0x40];          /* 0x5C */
    };
    /* size 0x9C */
};

class cSceAtManager {
public:
    void SetDoorFunc(cSceAtUnit *unit, void *func, void *arg);
    void AtDataSet_exec(cSceAtUnit *unit, int a, void *func, void *arg, eAreaTrgType trgType);
    void AtDataSet_exec(u16 no, int a, void *func, void *arg, eAreaTrgType trgType);
    void AtDataReset(cSceAtUnit *unit);
    void AtDataReset(u16 no);
    void AtExecute(cSceAtUnit *unit);
    void AtExecute(u16 no);
    int SetEnable(cSceAtUnit *unit);
    int SetEnable(u16 no);
    int SetDisable(cSceAtUnit *unit);
    int SetDisable(u16 no);
    void getCenterPos(u16 no, cVec &pos);
    int isHit(u32 no, eScehitType type);
    cSceAtUnit *getJumpPointAt(u32 no);
    int AtHitCheckNo(const cVec &pos, int no);
    void addUnitData(cSceAtUnit *unit, eScePriority priority, cObj *obj, s16 a);
    void delUnitData(cSceAtUnit *unit);
    cSceAtUnit *getUnit(u32 no);

    void *field_0x00; /* 0x000 ? */
    int field_0x04;         /* 0x004 ? */
    void *field_0x08; /* 0x008 ? */
    int field_0x0c;         /* 0x00C ? */
    void *field_0x10; /* 0x010 ? */
    int field_0x14;         /* 0x014 ? */
    void *field_0x18; /* 0x018 ? */
    int field_0x1c;         /* 0x01C ? */
    u8 field_0x20[0x40];    /* 0x020 */
    int field_0x60;         /* 0x060 ? */
    u8 field_0x64;          /* 0x064 ? */
    u8 field_0x65[0x3];     /* 0x065 */
    int field_0x68;         /* 0x068 */
    int field_0x6c;         /* 0x06C ? */
    int field_0x70;         /* 0x070 */
    cSceAtUnit *field_0x74; /* 0x074 */
    int field_0x78;         /* 0x078 */
    /* size 0x7C or more */
};

extern cSceAtManager g_SceAt;

#endif
