#ifndef CGAMEOBJ_H
#define CGAMEOBJ_H

#include "types.h"
#include "bit.h"
#include "cObjBase.h"
#include "espSys.h"
#include "vec.h"

class cGameObj : public cObjBase {
public:
    enum eGameObjFlag {
        GAMEOBJ_CLIP_0 = 0, /* the numbers of the bits in m_GameObjFlag; isClip is true with one of these two */
        GAMEOBJ_CLIP_1 = 1,
        GAMEOBJ_NO_SCR_COLL = 2, /* the scenery does not stop it (cEmWrap::setScrCollEnable) */
        GAMEOBJ_SUSPEND = 3,
        GAMEOBJ_HIDE = 4 /* GUESS: HideModelMgr sets GAMEOBJ_CLIP_1 when it stands in the way */
    };

    cGameObj();
    virtual ~cGameObj();
    virtual int Initialize();
    virtual bool isClip() const;
    void SetTgtTurn(const cVec &tgt, f32 speed);
    /* GUESS: the names of these two */
    void searchRoute(const cVec &goal, int a); /* a is not used; sets m_RoutePos and the other members of the way */
    u8 getRoutePos(cVec &pos);          /* gives m_RouteDirect */
    virtual void setSuspend(bool suspend) {
        cObj::setSuspend(suspend);
        if (suspend == true) {
            bitOn(m_GameObjFlag, GAMEOBJ_SUSPEND);
        } else {
            bitOff(m_GameObjFlag, GAMEOBJ_SUSPEND);
        }
    }
    virtual cVec *getLockOnPos() { return getPos(); }
    virtual void setPos(const cVec &pos) {
        m_PosOld = pos;
        *m_pPos = m_PosOld;
    }
    virtual void setRot(const cVec &rot) { m_Rot = rot; }
    virtual cVec *getPos() { return m_pPos; }
    virtual cVec *getRot() { return &m_Rot; }
    virtual cVec *getHitCheckPos() { return getPos(); }
    void fadeNearCamera(const cVec *pPos); /* m_Color.w from the distance to the camera; 0: at its own place.
                                              GUESS: the name */
    void setPosAng(const cVec &pos, f32 angY) {
        setPos(pos);
        setRot(cVec(0.0f, angY, 0.0f));
    }
    /* GUESS: the name; the game only shows its code */
    void setHp(int hp) {
        if (hp >= m_HpMax) {
            m_Hp = m_HpMax;
        } else {
            m_Hp = hp;
        }
    }

    s8 getRaderMark() { return m_RaderMark; } /* GUESS: the name */

    int m_RoutePointNo[16]; /* 0x4D0: the way to the goal, numbers of PathFinding::getPoint, NO_POINT behind the last one */
    f32 m_RouteLength;    /* 0x510: how far it is to the goal */
    cVec m_RoutePos;      /* 0x520: the next place on the way to the goal */
    u8 m_RouteDirect;     /* 0x530: 1: nothing stands between the object and the goal */
    s8 m_RaderMark;       /* 0x531: its mark on the map, see cCockRader; -1: none */
    u8 field_0x532[0x6];  /* 0x532 */
    u64 m_SaveName;       /* 0x538: eight characters, the name in g_RoomSave; 0 = none */
    u64 m_ScrName;        /* 0x540: eight characters, the name of its part of the scenery in g_CollScr; 0 = none */
    s16 m_HpMax;          /* 0x548 */
    s16 m_Hp;             /* 0x54A */
    f32 m_MutekiTime;     /* 0x54C cannot be hurt for that time */
    cVec m_FramePosDiff;  /* 0x550: how far it moved in the last frame */
    int m_DropItem;       /* 0x560: eObjId, 0xFFFF = none */
    int m_EmKind;         /* 0x564: eObjId of an enemy: many kinds share one m_Id */
    s16 m_StateTimer;     /* 0x568: frames, for the states of an object (cOmbf) */
    s16 m_SeTimer;        /* 0x56A GUESS: frames until the next sound (cOmbf) */
    s16 m_StateWork;      /* 0x56C: a number for the states, each uses it in its own way */
    s16 m_StateCount;     /* 0x56E: another one, mostly the frames for which it still turns or moves with somebody */
    s16 m_MotionEffNo;    /* 0x570: the effect of SetMotionEffect, -1 = none */
    int m_MotionEffErase; /* 0x574: eEspEraseMode, how it ends */
    u8 field_0x578[0x8];  /* 0x578 */
    cVec m_StateVec;      /* 0x580: the same as a place, a direction or a speed */
    cVec m_StateVec2;     /* 0x590 */
    u32 m_GameObjFlag;    /* 0x5A0: eGameObjFlag */
    u16 m_RouteLineNo;    /* 0x5A4: the line of the net of ways where the object stands */
    f32 m_MotionSpeed;    /* 0x5A8: 1 = as usual */
    /* size 0x5B0 */
};

/* The motions and the effects that belong to them. GUESS: the names */
void KillMotionEffect(cGameObj *obj);
void SetMotion(cGameObj *obj, u32 no, u32 blend, u32 flag, f32 frame, u16 mode, u16 keepEffect);
void SetMotionEffect(cGameObj *obj, eEffDataType type, eEffId id, int no, eEspEraseMode erase, cObj *parent);

/* GUESS: the name */
inline void initHp(cGameObj *obj, int hp) {
    obj->m_HpMax = hp;
    obj->setHp(hp);
}

/* GUESS: the name */
inline void setPosAng(cGameObj *obj, const cVec &pos, f32 angY) {
    obj->setPos(pos);
    obj->setRot(cVec(0.0f, angY, 0.0f));
}

#endif
