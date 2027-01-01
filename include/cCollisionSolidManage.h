/* The solid bodies of the objects: where one stands, no other can walk. */
#ifndef CCOLLISIONSOLIDMANAGE_H
#define CCOLLISIONSOLIDMANAGE_H

#include "types.h"
#include "vec.h"
#include "cCollisionSolid.h"

class cGameObj;

/* the solid body of one object */
class cCollisionSolidManageUnit {
public:
    /* who gives way when two bodies touch: the lower number, 0 never */
    enum ePRIORITY {
        PRIORITY_FIXED = 0,  /* nothing pushes it away */
        PRIORITY_1 = 1,      /* GUESS: the names. Of two the one with the higher number gives way */
        PRIORITY_4 = 4,
        PRIORITY_FIGURE = 5, /* the player and nearly all others: two of them push each other */
        PRIORITY_6 = 6
    };

    cCollisionSolidManageUnit(cGameObj *pObj, ePRIORITY priority, f32 rate);
    ~cCollisionSolidManageUnit();
    cCollisionSolid *&getTop() { return m_pSolid; }
    void releaseAll();
    void addSphere(const cMatrix &mtx, const cVec &pos, f32 radius);
    void setActive(bool active);
    void setPriority(ePRIORITY priority);

    cGameObj *m_pObj;                   /* 0x00 */
    cCollisionSolid *m_pSolid;          /* 0x04 the first */
    ePRIORITY m_Priority;               /* 0x08 */
    f32 m_Rate;                         /* 0x0C the part of a push that the other one takes, at the same priority */
    cCollisionSolidManageUnit *m_pNext; /* 0x10 */
    cVec m_Min;                         /* 0x20 around all its shapes */
    cVec m_Max;                         /* 0x30 */

    static u32 s_SolidNum; /* of all units */
    /* size 0x40 */
};

class cCollisionSolidManage {
public:
    enum {
        HIT_MAX = 32
    };

    cCollisionSolidManage();
    void init();
    void Move();
    void clearHit() {
        for (u32 i = 0; i < HIT_MAX; i++) {
            m_pHit[i] = 0;
        }
        m_HitNum = 0;
    }
    cCollisionSolidManageUnit *findUnit(cGameObj *pObj);
    void CreateUnit(cGameObj *pObj, cCollisionSolidManageUnit::ePRIORITY priority, f32 rate);
    void ReleaseUnit(cGameObj *pObj); /* all that belong to it */
    void CreateSphere(cGameObj *pObj, const cMatrix &mtx, const cVec &pos, f32 radius);
    int ChkHit(cGameObj *pObj); /* pushes it out of the others; 1: it touches one */
    /* These push the object of the first unit and give 1 when the shapes touch. */
    int pushSphereSphere(cCollisionSolidManageUnit *pUnit, cCollisionSolidSphere *pSolid, cCollisionSolidManageUnit *pOther, cCollisionSolidSphere *pOtherSolid);
    int pushSphereBox(cCollisionSolidManageUnit *pUnit, cCollisionSolidSphere *pSphere, cCollisionSolidManageUnit *pOther, cCollisionSolidBox *pBox, int isBoxPushed);
    int pushBoxBox(cCollisionSolidManageUnit *pUnit, cCollisionSolidBox *pSolid, cCollisionSolidManageUnit *pOther, cCollisionSolidBox *pOtherSolid);
    void SetActive(cGameObj *pObj, bool active);
    void SetPriority(cGameObj *pObj, cCollisionSolidManageUnit::ePRIORITY priority);
    int isOverlap(const cVec &minA, const cVec &maxA, const cVec &minB, const cVec &maxB);

    cCollisionSolidManageUnit *m_pTop; /* 0x00 */
    u32 m_Num;                         /* 0x04 */
    cGameObj *m_pHit[HIT_MAX];         /* 0x08 what the last ChkHit touched */
    u32 m_HitNum;                      /* 0x88 */
    /* size 0x8C */
};

extern cCollisionSolidManage g_CollSolidManage;

#endif
