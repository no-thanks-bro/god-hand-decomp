/* The solid bodies of the objects: where one stands, no other can walk. */
#ifndef CCOLLISIONSOLIDMANAGE_H
#define CCOLLISIONSOLIDMANAGE_H

#include "types.h"
#include "vec.h"

class cGameObj;

class cCollisionSolidManage {
public:
    void ReleaseUnit(cGameObj *pObj); /* all that belong to it */
    void CreateSphere(cGameObj *pObj, const cMatrix &mtx, const cVec &pos, f32 radius);
    int ChkHit(cGameObj *pObj);
    void SetActive(cGameObj *pObj, bool active);
};

extern cCollisionSolidManage g_CollSolidManage;

#endif
