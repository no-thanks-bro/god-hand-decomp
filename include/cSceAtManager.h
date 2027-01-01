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
    SCE_AT_NONE,
    SCE_AT_JUMP,   /* a door: the way to another room */
    SCE_AT_FUNC,   /* calls a function as a task of the room */
    SCE_AT_FLAG,   /* sets or clears a flag */
    SCE_AT_MESS,   /* shows a message */
    SCE_AT_5,      /* the manager only remembers it */
    SCE_AT_BUTTON, /* gives the button a function */
    SCE_AT_DISP,   /* which objects are hidden */
    SCE_AT_8,
    SCE_AT_9,
    SCE_AT_10,
    SCE_AT_FALL,   /* the player fell down: hurt and put back at a place */
    SCE_AT_12,     /* a circle in r700 */
    SCE_AT_13,     /* in r608 */
    SCE_AT_NUM
};

/* bits */
enum eAreaHitType {
    AREA_HIT_PLAYER, /* the own place of the player counts */
    AREA_HIT_FRONT,  /* the point in front of the player counts, not the player's own place */
    AREA_HIT_ANGLE,  /* the player must look in the direction of the area */
    AREA_HIT_FRONT_ANGLE
};

/* bits: when the unit does something */
enum eAreaTrgType {
    AREA_TRG_NONE = 0,      /* AtDataSet_exec: stays as it is */
    AREA_TRG_IN = 0x1,      /* the player is in the area */
    AREA_TRG_PUSH = 0x2,    /* and pushes the button */
    AREA_TRG_HOLD = 0x4,    /* and holds it */
    AREA_TRG_ACT_BTN = 0x8, /* the action button is shown and does it */
    AREA_TRG_ENTER = 0x10,
    AREA_TRG_LEAVE = 0x20,
    AREA_TRG_40 = 0x40,     /* HIT_BIT_5 is on */
    AREA_TRG_ONCE = 0x80    /* the unit is switched off then */
};

/* what the action button does. Its text is the message cCockActButton::MESS_ACT_TYPE and this number; the names are those texts */
enum eActType {
    ACT_TYPE_OPEN,
    ACT_TYPE_PICK_UP_ITEM,
    ACT_TYPE_CHECK,
    ACT_TYPE_KICK,
    ACT_TYPE_STOMP,
    ACT_TYPE_AIR_ATTACK,
    ACT_TYPE_PICK_UP,
    ACT_TYPE_CARRY,
    ACT_TYPE_JUMP_UP,
    ACT_TYPE_JUMP_DOWN,
    ACT_TYPE_GO_UP,
    ACT_TYPE_GO_DOWN,
    ACT_TYPE_COUNTER,
    ACT_TYPE_SUPLEX,
    ACT_TYPE_TALK,
    ACT_TYPE_STAKE_DRIVER,
    ACT_TYPE_STINGER,
    ACT_TYPE_POKE_OF_GOD, /* a weak enemy, actCatchWeak */
    ACT_TYPE_PUMMEL,
    ACT_TYPE_ESCAPE, /* this, the next one and ACT_TYPE_PICK_UP_OBJ have a picture and no text. GUESS: the names */
    ACT_TYPE_MASH,
    ACT_TYPE_SLOT_MACHINE,
    ACT_TYPE_COBRA_TWIST,
    ACT_TYPE_PULL_OUT,
    ACT_TYPE_DOG_RACE,
    ACT_TYPE_POKER,
    ACT_TYPE_SPANKING,
    ACT_TYPE_PICK_UP_OBJ, /* an object, cOmBase::setPickUpButton */
    ACT_TYPE_BLACKJACK,
    ACT_TYPE_SHOP,
    ACT_TYPE_SWITCH_ON,
    ACT_TYPE_SWITCH_OFF,
    ACT_TYPE_NEXT_AREA, /* a door */
    ACT_TYPE_AVOID,
    ACT_TYPE_JUMP,
    ACT_TYPE_IGNITE,
    ACT_TYPE_FIGHTING_RING,
    ACT_TYPE_AVOID_THROW, /* the same text as ACT_TYPE_AVOID: a throw of an enemy that the player answers */
    ACT_TYPE_GORILLA_SUPLEX,
    ACT_TYPE_EXIT_CASINO,
    ACT_TYPE_TUTORIAL, /* a text at a sign, cOmeb */
    ACT_TYPE_RADIO,
    ACT_TYPE_SPARRING, /* an enemy that sits, cEm00::R1_sitChair */
    ACT_TYPE_PRACTICE,
    ACT_TYPE_EXIT_PRACTICE,
    ACT_TYPE_TELEVISION,
    ACT_TYPE_JUKEBOX,
    ACT_TYPE_CHANGE_COSTUME,
    ACT_TYPE_48,
    ACT_TYPE_NONE,
    ACT_TYPE_REEL /* GUESS: the name; the wheel of the god blows */
};

enum eAreaType {
    AREA_TYPE_NONE,
    AREA_TYPE_QUAD
};

/* which list of cSceAtManager a unit is in */
enum eScePriority {
    SCE_PRIORITY_0,
    SCE_PRIORITY_1,
    SCE_PRIORITY_3 = 3,
    SCE_PRIORITY_4 = 4,
    SCE_PRIORITY_5 = 5,
    SCE_PRIORITY_7 = 7,
    SCE_PRIORITY_8 = 8,
    SCE_PRIORITY_10 = 10,
    SCE_PRIORITY_11 = 11,
    SCE_PRIORITY_13 = 13,
    SCE_PRIORITY_NUM = 16
};

/* what cSceAtUnit::isHit asks for */
enum eScehitType {
    SCE_HIT_IN,          /* the player is in the area */
    SCE_HIT_ENTER,       /* came in */
    SCE_HIT_LEAVE,       /* went out */
    SCE_HIT_ENTER_LEAVE, /* came in or went out */
    SCE_HIT_PUSH,        /* pushed the button in it */
    SCE_HIT_PUSH_IN,     /* the same, and is in it now */
    SCE_HIT_6,
    SCE_HIT_EXEC         /* the unit did something */
};

/* GUESS: the name of this class; an area of the sounds: a shape with four corners, a circle or a sphere */
class cSceHitArea {
public:
    enum {
        FLAG_ENABLE = 0x1,
        KIND_QUAD = 0,
        KIND_CIRCLE = 2,
        KIND_SPHERE = 4,
        KIND_MASK = 6
    };

    bool HitCheck(const cVec &pos, int ckEnable);
    bool hitCheckQuad(const cVec &pos);
    bool hitCheckCircle(const cVec &pos);
    bool hitCheckSphere(const cVec &pos);

    union {
        cArea::Point m_Corner[cArea::CORNER_NUM]; /* 0x00 */
        struct {
            cArea::Point m_Center; /* 0x00 */
            f32 m_Radius;          /* 0x08 */
        };
    };
    f32 m_Low;         /* 0x20 the height; the center of a sphere */
    f32 m_High;        /* 0x24 */
    s8 m_No;           /* 0x28 cSnd::BgmHitBeSet */
    u8 m_Flag;         /* 0x29 */
};

class cSceAtUnit {
public:
    /* m_Flag */
    enum {
        FLAG_ENABLE = 0x1,
        FLAG_NO_ROT = 0x10, /* it does not turn with its object */
        FLAG_DIR = 0x20     /* m_ObjDir is added to the direction of the object */
    };
    /* the bits of m_HitFlag, counted from the highest one */
    enum {
        HIT_BIT_ON,    /* the player is in the area */
        HIT_BIT_OLD,   /* was in it in the last frame */
        HIT_BIT_ENTER,
        HIT_BIT_LEAVE,
        HIT_BIT_PUSH,
        HIT_BIT_5,
        HIT_BIT_EXEC   /* the unit did something */
    };
    enum {
        NO_NONE = 0xFFFF,
        NO_NO_UNIT = 0xFFFFF /* cSceAtManager::getUnit returns 0 for it */
    };
    enum { JUMP_KIND_UP = 1 }; /* the player gets there with a jump */

    void AtInit(eSceAt_id id, eAreaHitType hitType, eAreaTrgType trgType, eActType actType);
    void AreaSet(cVec &pos, f32 size, f32 height, eAreaType type);
    void ActTypeSet(eActType type, eActType type2);
    void SetEnable(u8);
    void SetDisable(u8);
    void onEnable();  /* GUESS: the names of these two; they are empty */
    void onDisable();
    int isEnable();
    void getCenterPos(cVec &pos);
    bool isHit(eScehitType type);

    u32 m_Tag;            /* 0x00 the next unit or list, the highest bit: it is a unit */
    cArea m_Area;         /* 0x04 */
    u8 m_Flag;            /* 0x34 1: enabled */
    u8 m_Id;              /* 0x35 eSceAt_id */
    u16 m_No;             /* 0x36 0xFFFF: none */
    u8 m_HitType;         /* 0x38 eAreaHitType */
    u8 m_Priority;        /* 0x39 eScePriority */
    u8 m_ActType;         /* 0x3A eActType */
    u8 m_TrgType;         /* 0x3B eAreaTrgType */
    void *m_pExecFunc;    /* 0x3C AtDataSet_exec */
    void *m_pExecArg;     /* 0x40 */
    s8 m_ExecTaskNo;      /* 0x44 the task for m_pExecFunc */
    s8 m_Dir;             /* 0x45 where the player must look, in steps of two degrees */
    s8 m_DirRange;        /* 0x46 how far beside it, in the same steps */
    s8 m_ObjDir;          /* 0x47 */
    cObj *m_pObj;         /* 0x48 the object it moves with */
    s16 m_PartsNo;        /* 0x4C the part of the object, -1: the object itself */
    u8 m_TrgTypeOld;      /* 0x4E given back by AtDataReset */
    u32 m_HitFlag;        /* 0x50 */
    u8 m_ActType2;        /* 0x54 eActType */
    u8 field_0x55[0x7];   /* 0x55 */
    /* depends on m_Id */
    union {
        struct Jump {
            u8 field_0x5c[0x2];   /* 0x5C */
            u8 m_DoorKind;        /* 0x5E DOOR_JUMP::m_Kind */
            u8 field_0x5f[0x11];  /* 0x5F */
            void *m_pDoorArg;     /* 0x70 SetDoorFunc */
            void *m_pDoorFunc;    /* 0x74 */
            u8 field_0x78;        /* 0x78 */
            u8 m_JumpNo;          /* 0x79 cSceAtManager::getJumpPointAt */
            u8 m_Kind;            /* 0x7A */
        } m_Jump;
        struct FlagData {
            u8 m_Kind;            /* 0x5C FLAG_KIND_... */
            u8 m_On;              /* 0x5D 1: it is set, else cleared */
            u16 m_No;             /* 0x5E */
        } m_FlagData;
        struct Mess {
            u8 field_0x5c[0x2];   /* 0x5C */
            u16 m_MessNo;         /* 0x5E */
            u8 field_0x60[0x4];   /* 0x60 */
            u16 m_CamNo;          /* 0x64 from 1 on, 0: none */
            u32 *m_pCam;          /* 0x68 */
        } m_Mess;
        struct Button {
            void *m_pFunc;        /* 0x5C */
            u8 field_0x60[0x4];   /* 0x60 */
            void *m_pArg;         /* 0x64 */
        } m_Button;
        struct Disp {
            u32 m_Flag[8];        /* 0x5C a bit for each group of objects that is hidden */
            u32 field_0x7c[8];    /* 0x7C */
        } m_Disp;
        struct At8 {
            u32 field_0x5c[8];    /* 0x5C */
            u8 m_Enter;           /* 0x7C */
            u8 m_Leave;           /* 0x7D */
        } m_At8;
        f32 m_Pos[3];             /* 0x5C where the player goes on after a fall */
        u8 m_Data[0x40];          /* 0x5C */
    };
    /* size 0x9C */
};

/* the units in a file of the room */
struct SCE_AT_FILE {
    u32 field_0x00;   /* 0x00 */
    u16 m_Version;    /* 0x04 SCE_AT_VERSION */
    u16 m_Num;        /* 0x06 */
    u8 field_0x08[8]; /* 0x08 */
};
enum { SCE_AT_VERSION = 0x100 };

/* a way from one place to another; the values are 1/100 */
struct SCE_JUMP_POINT {
    s16 m_Pos[3];     /* 0x00 where the player comes out */
    s16 m_AngY;       /* 0x06 in degrees */
    s16 m_RoomNo;     /* 0x08 */
    s8 m_No;          /* 0x0A the door of that room */
    s16 m_DoorPos[3]; /* 0x0C */
    u16 m_DoorAngY;   /* 0x12 */
};
struct SCE_JUMP_FILE {
    u32 m_Num;                 /* 0x00 */
    SCE_JUMP_POINT m_Point[1]; /* 0x04 m_Num of them */
};

class cSceAtManager {
public:
    enum { JUMP_UNIT_NUM = 8 };
    enum { FLAG_NUM = 64 };
    /* cSceAtUnit::m_FlagData */
    enum {
        FLAG_KIND_ROOM, /* Sys.m_RoomWorkFlag */
        FLAG_KIND_1,
        FLAG_KIND_SAVE  /* the flags of the saved game */
    };

    void roomInit();
    void roomExit();
    void makeJumpUnit(); /* units for the ways that have none in the files */
    void move();
    void moveBegin();
    int hitCheckAll();
    int hitCheckUnit(cSceAtUnit *pUnit, const cVec &front, const cVec &pos);
    int isActBtnOk(cSceAtUnit *pUnit);
    void getWorldArea(cArea &area, const cSceAtUnit *pUnit); /* the area where its object stands */
    int isHitFall(const cVec &pos, cVec *back); /* back: where to go on, may be 0 */
    int isHitAt13(const cVec &pos, cVec *back);
    int isHitAt12(const cVec &pos, cVec *center, f32 *radius);
    void SetDoorFunc(cSceAtUnit *pUnit, void *func, void *arg);
    void AtDataSet_exec(cSceAtUnit *pUnit, int taskNo, void *func, void *arg, eAreaTrgType trgType);
    void AtDataSet_exec(u16 no, int taskNo, void *func, void *arg, eAreaTrgType trgType);
    void AtDataReset(cSceAtUnit *pUnit);
    void AtDataReset(u16 no);
    void AtExecute(cSceAtUnit *pUnit);
    void AtExecute(u16 no);
    int SetEnable(cSceAtUnit *pUnit);
    int SetEnable(u16 no);
    int SetDisable(cSceAtUnit *pUnit);
    int SetDisable(u16 no);
    void getCenterPos(u16 no, cVec &pos);
    bool isHit(u32 no, eScehitType type);
    cSceAtUnit *getJumpPointAt(u32 no);
    int getJumpUpPoint(const cVec &pos, cVec *to, f32 *angY);
    void initUnit();
    void initAt9(cSceAtUnit *pUnit);
    void initFall(cSceAtUnit *pUnit);
    int AtHitCheckNo(const cVec &pos, int no);
    void addUnitData(cSceAtUnit *pUnit, eScePriority priority, cObj *pObj, s16 partsNo);
    void delUnitData(cSceAtUnit *pUnit);
    cSceAtUnit *getUnit(u32 no);

    /* the lists: one after the other from the last to the first, their units in between */
    void clearOt(u32 *ot, int num);
    void addOt(u32 *ot, cSceAtUnit *pUnit);
    void delOt(u32 *ot, cSceAtUnit *pUnit);
    cSceAtUnit *getTop(); /* the last list, to begin getNext() with */
    cSceAtUnit *getNext(cSceAtUnit *pUnit);
    int isDisp(u8 no);
    f32 adjustAngle(f32 ang); /* between -pi and pi */

    SCE_AT_FILE *m_pSca;                    /* 0x000 */
    cSceAtUnit *m_pScaUnit;                 /* 0x004 */
    SCE_AT_FILE *m_pMeh;                    /* 0x008 */
    cSceAtUnit *m_pMehUnit;                 /* 0x00C */
    SCE_AT_FILE *m_pSci;                    /* 0x010 */
    cSceAtUnit *m_pSciUnit;                 /* 0x014 */
    SCE_AT_FILE *m_pScl;                    /* 0x018 */
    cSceAtUnit *m_pSclUnit;                 /* 0x01C */
    u32 m_Ot[SCE_PRIORITY_NUM];             /* 0x020 */
    cSceAtUnit *m_pAt5;                     /* 0x060 */
    u8 m_At8Value;                          /* 0x064 m_Enter or m_Leave of the unit of the kind SCE_AT_8 that the player came into or left */
    u32 *m_pDispFlag;                       /* 0x068 0: everything is shown */
    u32 *field_0x6c;                        /* 0x06C */
    void *m_pAt8;                           /* 0x070 */
    cSceAtUnit *m_pJumpUnit[JUMP_UNIT_NUM]; /* 0x074 */
    /* size 0x94 */
};

extern cSceAtManager g_SceAt;

#endif
