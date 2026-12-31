#ifndef COMBASE_H
#define COMBASE_H

#include "types.h"
#include "Sys.h"
#include "cGameObj.h"
#include "espSys.h"
#include "vec.h"

class cDamageTake;

/* One object in the data of a room (cOmSetParam::setOmData).
   GUESS: the names of this type and of its members */
struct OM_SET_DATA {
    enum { GROUP_400 = 0x80 }; /* m_GroupFlag: the object is of the group 0x400 of eObjId, not 0x300 */

    cVec m_Pos;          /* 0x00 */
    cVec m_Rot;          /* 0x10 */
    u32 m_DropItem;      /* 0x20: 0 = none; else a number that gives an eObjId (cOmBase::setOmData) */
    u8 m_Id;             /* 0x24: the low byte of the eObjId */
    u8 field_0x25[0x3];  /* 0x25 */
    f32 m_FadeFar;       /* 0x28: not above 0.001 = the object keeps its own */
    u8 m_SizeNo;         /* 0x2C: which of its sizes the object has (cOm24) */
    u8 m_TexNo;          /* 0x2D: 0 = the texture of the model, else one more than the number for setTexChange */
    u8 m_GroupFlag;      /* 0x2E: GROUP_... */
    u8 m_Layer;          /* 0x2F: cObj::m_Layer */
    u64 m_SaveName;      /* 0x30: eight characters */
    u64 m_ScrName;       /* 0x38: eight characters */
    /* size 0x40 */
};

/* an object of the scenery: a door, a box, a weapon that lies on the ground */
class cOmBase : public cGameObj {
public:
    /* the numbers of the bits in m_OmStat */
    enum eOmStat {
        OM_STAT_BREAK = 0,    /* setBreak was called or the hit points are used up */
        OM_STAT_NO_BREAK = 1, /* GUESS: setBreak does nothing, no item is dropped */
        OM_STAT_THROW = 2,    /* somebody carries it or has thrown it (cOmThrow) */
        OM_STAT_CARRY = 3,    /* can be carried */
        OM_STAT_DROPPED = 4,  /* dropItem was called */
        OM_STAT_FIX_POS = 5   /* an item that stands at a fixed place of the room */
    };

    /* the numbers of the bits in m_OmFlag */
    enum eOmFlag {
        OM_FLAG_ACTIVE = 0,      /* switched on: a trap that shoots (cOmb5, cOmb6) */
        OM_FLAG_NO_DAMAGE = 1,   /* checkDamage does nothing */
        OM_FLAG_HIDE = 2,        /* GUESS: HideModelMgr may hide it */
        OM_FLAG_CALC_ALWAYS = 3, /* the matrices are made anew in each frame */
        OM_FLAG_MOVED = 4,       /* setPos or setRot was called; moveEnd makes the matrices anew */
        OM_FLAG_NO_SUSPEND = 6,  /* moves on while the others stand still (cScenario::setOmSuspend) */
        OM_FLAG_TARGET = 8,      /* can be a target */
        OM_FLAG_HARD = 11,       /* only a blow that sets bit 0 or 1 of m_DamageFlag hurts it */
        OM_FLAG_NO_TARGET = 13
    };

    cOmBase();
    virtual ~cOmBase();
    virtual int Initialize();
    virtual int setOmData(const OM_SET_DATA *data);
    virtual void Move();
    void setMeshColorFromLayer(u32 layer, f32 r, f32 g, f32 b);
    void setMeshAlphaFromLayer(u32 layer, f32 alpha);
    void setMeshDispFromLayer(u32 layer, bool disp);
    void setMeshTransFromLayer(u32 layer, bool trans);
    int checkDamage(cDamageTake *take);
    void setDamageFlag(cDamageTake *take);
    void setScrSollEnable(bool enable);
    int moveBegin(); /* 0 while the game stands still */
    void moveEnd();
    void breakCommon();
    void dieCommon();
    bool canCarry();
    bool canTarget();
    bool canItemDrop();
    void dropItem();
    void calcParabolaVector(cVec &, const cVec &, const cVec &, f32, f32);
    void setTexChange(u32 no);
    virtual void setPos(const cVec &pos);
    virtual void setRot(const cVec &rot);
    void setPickUpButton(f32 distance);
    bool isItem() const;
    virtual void setBreak() {}
    /* GUESS: the names of both */
    void setDamageEff(eEffDataType type, eEffId id) {
        m_DamageEffType = type;
        m_DamageEffId = id;
    }
    void setBreakEff(eEffDataType type, eEffId id) {
        m_BreakEffType = type;
        m_BreakEffId = id;
    }
    virtual bool isClip() const {
        if (Sys.m_StopFlag2 & cSys::STOPFLAG2_OM) {
            return true;
        }
        return cGameObj::isClip() != 0;
    }
    void setHard() { bitOn(m_OmFlag, OM_FLAG_HARD); } /* GUESS: the name, and which bit it sets */

    u32 m_OmStat;                 /* 0x5B0: eOmStat */
    u32 m_DamageFlag;             /* 0x5B4: 0 at the start of each frame, set by setDamageFlag */
    u32 m_OmFlag;                 /* 0x5B8: eOmFlag */
    cVec m_BreakSpeed;            /* 0x5C0: m_Pos - m_PosOld when it breaks */
    cVec m_RotOld;                /* 0x5D0 */
    const OM_SET_DATA *m_pOmData; /* 0x5E0 */
    eEffId m_DamageEffId;         /* 0x5E4 */
    eEffDataType m_DamageEffType; /* 0x5E8 */
    eEffId m_BreakEffId;          /* 0x5EC */
    eEffDataType m_BreakEffType;  /* 0x5F0 */
    s16 m_DamageSe;               /* 0x5F4: -1 = none */
    s16 m_BreakSe;                /* 0x5F6: -1 = none */
    /* size 0x600 */
};

/* a state of an object, in the table that its Move calls by m_Rno0. GUESS: the name */
typedef void (cOmBase::*OM_FUNC)();

#endif
