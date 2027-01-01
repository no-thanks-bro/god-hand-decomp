#ifndef ESPEMITTER_H
#define ESPEMITTER_H

#include "types.h"
#include "cNode.h"
#include "cParts.h"
#include "cObj.h"
#include "mtx.h"
#include "rnd.h"
#include "libvu0.h"
#include "espSys.h"
#include "espWork.h"
#include "vec.h"

/* Makes the effects of one EST_DATA, a few in each frame. */
class espEmitter : public cNode {
public:
    /* GUESS: all names */
    enum eFlag
    {
        FLAG_PLACED = 0x800000,      /* it was put in its place or moved in this frame */
        FLAG_SPEED_RATE = 0x1000000, /* moves with espSys::m_SpeedRate */
        FLAG_STOP = 0x4000000,
        FLAG_END = 0x40000000        /* makes nothing any more, and goes when its last effect is gone */
    };

    espEmitter();
    virtual ~espEmitter();
    virtual int setup();
    virtual void Move();
    virtual void setEndFrame(int frame, int mode); /* it ends so many frames from now; mode 0: only if that is later than before, 1: always */
    virtual void initEsp(espBase *pEsp); /* fills in one effect */
    virtual void stepRot();
    virtual void stepPos();
    virtual void stepSpeed();
    virtual void leaveParent();

    /* GUESS: the names of all */
    int init(EST_DATA *pEst, cObj *pObj, cObj *pOwner, tagEFF_PARAM *pParam, int dataType, int ownerId, int effId); /* 0: it is not made */
    void setEst(EST_DATA *pEst);
    int getMakeNum(); /* how many effects it makes in this frame */
    void kill();
    void killOf(cObj *pOwner, int ownerId);
    void setSpeedRate() { m_Flag |= FLAG_SPEED_RATE; }
    void clearSpeedRate() { m_Flag &= ~FLAG_SPEED_RATE; }
    void setSpeed(const cVec &speed) {
        m_SpeedX = speed.x;
        m_SpeedY = speed.y;
        m_SpeedZ = speed.z;
    }
    void setRotSpeed(const cVec &speed) {
        m_RotSpeedX = speed.x;
        m_RotSpeedY = speed.y;
        m_RotSpeedZ = speed.z;
    }
    void setTransSpeed(const cVec &speed) {
        m_TransSpeedX = speed.x;
        m_TransSpeedY = speed.y;
        m_TransSpeedZ = speed.z;
    }
    void setOffset(const cVec &offset) {
        m_OffsetX = offset.x;
        m_OffsetY = offset.y;
        m_OffsetZ = offset.z;
    }
    void setTransAccel(const cVec &accel) {
        m_TransAccelX = accel.x;
        m_TransAccelY = accel.y;
        m_TransAccelZ = accel.z;
    }
    void setPlaced() { m_Flag |= FLAG_PLACED; }
    bool checkFlag(int flag) { return (m_Flag & flag) != 0; } /* flag: a value of eFlag. GUESS: the name */
    /* how much of its movement is over, 0 to 1 */
    f32 getMoveRate() {
        if (m_pEst->m_Emitter.m_Frame) {
            return (m_Timer - m_StartFrame) / m_pEst->m_Emitter.m_Frame;
        }
        return 0.0f;
    }

    EST_DATA *m_pEst;     /* 0x100 */
    cParts *m_pParts;     /* 0x104 the part of m_pObj it follows */
    cObj *m_pObj;         /* 0x108 */
    cObj *m_pOwner;       /* 0x10C with m_OwnerId for KillEffect */
    int m_OwnerId;        /* 0x110 */
    int m_Flag;           /* 0x114 */
    int m_ParamFlag;      /* 0x118 tagEFF_PARAM::m_Flag */
    f32 m_SpeedX;         /* 0x11C */
    f32 m_SpeedY;         /* 0x120 */
    f32 m_SpeedZ;         /* 0x124 */
    f32 m_RotSpeedX;      /* 0x128 */
    f32 m_RotSpeedY;      /* 0x12C */
    f32 m_RotSpeedZ;      /* 0x130 */
    f32 m_SpeedPosX;      /* 0x134 the way it went by m_Speed */
    f32 m_SpeedPosY;      /* 0x138 */
    f32 m_SpeedPosZ;      /* 0x13C */
    f32 m_PartsPosX;      /* 0x140 the place of m_pParts */
    f32 m_PartsPosY;      /* 0x144 */
    f32 m_PartsPosZ;      /* 0x148 */
    f32 m_TransSpeedX;    /* 0x14C along its own axes */
    f32 m_TransSpeedY;    /* 0x150 */
    f32 m_TransSpeedZ;    /* 0x154 */
    f32 m_TransAccelX;    /* 0x158 */
    f32 m_TransAccelY;    /* 0x15C */
    f32 m_TransAccelZ;    /* 0x160 */
    f32 m_OffsetX;        /* 0x164 EST_EMITTER::m_OffsetSpeed, summed up */
    f32 m_OffsetY;        /* 0x168 */
    f32 m_OffsetZ;        /* 0x16C */
    f32 m_Accel;          /* 0x170 along m_Speed */
    f32 m_SpeedKeep;      /* 0x174 */
    f32 m_Gravity;        /* 0x178 */
    f32 m_Interval;       /* 0x17C frames until the next effect */
    f32 m_Timer;          /* 0x180 frames, for m_StartFrame and m_LastFrame */
    u16 field_0x184;      /* 0x184 ? */
    s16 m_StartFrame;     /* 0x186 first m_Timer with a new effect */
    s16 m_LastFrame;      /* 0x188 last one, 0: no end */
    s16 m_DetachCnt;      /* 0x18A half frames until it leaves its parent, below 0: never */
    s16 m_DataType;       /* 0x18C eEffDataType */
    u16 m_EffId;          /* 0x18E eEffId */
    u8 m_Id;              /* 0x190 EST_DATA::m_EmitterId */
    tagEFF_PARAM m_Param; /* 0x1A0 handed to each effect it makes */
    u32 m_RandSeed;       /* 0x220 */
    u16 m_EndFrame;       /* 0x224 0: no end */
    u8 m_StartRno0;       /* 0x226 cObj::m_Rno0 and m_Rno1 at the start, EST_DATA::FLAG2_END_WITH_STATE */
    u8 m_StartRno1;       /* 0x227 */
    f32 m_FrameCnt;       /* 0x228 frames, for m_EndFrame */
    f32 m_MakeCnt;        /* 0x22C with 1 the next effects are made */
    u8 field_0x230;       /* 0x230 ? */
    /* size 0x240 */
};

/* the effects start on a circle around it and fly away from its middle */
class espEmitter01 : public espEmitter {
public:
    espEmitter01() {}
    virtual ~espEmitter01() {}
    virtual void initEsp(espBase *pEsp) {
        espEmitter::initEsp(pEsp);
        f32 radius = m_pEst->m_Emitter.m_Radius;
        cMatrix mtx;
        MtxInitRotY(mtx, fRand1_1() * PI);
        cVec dir(0.0f, 0.0f, radius);
        sceVu0ApplyMatrix(dir, mtx, dir);
        pEsp->setLocalTranslation(dir + pEsp->getLocalTranslation());
        dir.y = m_pEst->m_SpeedDir.dir[1];
        pEsp->setSpeed(dir.normalize() * m_pEst->m_SpeedDir.speed * m_pEst->m_Emitter.m_RadiusSpeed);
    }
    /* size 0x240 */
};

/* the effects of one frame stand on a circle that grows */
class espEmitter02 : public espEmitter {
public:
    enum eAxis /* the one that m_Radius lies on at first. GUESS: all names */
    {
        AXIS_Z,
        AXIS_X,
        AXIS_Y
    };

    espEmitter02() {}
    virtual ~espEmitter02() {}
    virtual void Move();
    virtual void stepRot();
    virtual void stepPos();
    virtual void stepSpeed();
    virtual void leaveParent();
    virtual int setup();

    f32 m_Radius;        /* 0x240 */
    f32 m_RadiusSpeed;   /* 0x244 */
    f32 m_RadiusAccel;   /* 0x248 */
    f32 m_RadiusKeep;    /* 0x24C */
    f32 m_Scale;         /* 0x250 of the effects it makes now */
    u8 m_Axis;           /* 0x254 eAxis */
    /* size 0x260 */
};

/* ends when its object goes into another state */
class espEmitter03 : public espEmitter {
public:
    espEmitter03() {}
    virtual ~espEmitter03() {}
    virtual int setup();
    virtual void Move();

    int m_Rno0; /* 0x240 the state at the start */
    int m_Rno1; /* 0x244 */
    int m_Rno2; /* 0x248 */
    int m_Rno3; /* 0x24C */
    /* size 0x250 */
};

/* is the object in this state? GUESS: the name */
inline bool isRno0(const cObj *pObj, int no) {
    if (pObj->m_Rno0 != no) {
        return false;
    }
    return true;
}

extern int g_iEmitterNum; /* 0x3C3BC0 those of the last frame */

void InitEmitterWork();
void MoveEmitter();
void EmitterAllKill();
void KillEventEmitter();
/* GUESS: the names of all below */
espEmitter *PullEmitter(u8 id); /* EST_DATA::m_EmitterId; 0: none is free */
void PushEmitter(espEmitter *pEmitter);
void KillEmitterOf(cObj *pOwner, int ownerId);
void KillEmitterOfType(eEffDataType type, int isOthers); /* isOthers: all but those of this type */
void KillEmitterOfFlag(int flag, int isSet); /* of tagEFF_PARAM::m_Flag; isSet: 1: those with it, 0: those without it */
void KillEmitter(eEffDataType type, eEffId id);

#endif
