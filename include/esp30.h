#ifndef ESP30_H
#define ESP30_H

#include "types.h"
#include "cObj.h"
#include "objId.h"
#include "espWork.h"

/* An effect in the middle between two parts of its object. */
class esp30 : public espBase
{
public:
    esp30();
    virtual ~esp30() {}
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();

    /* from the first part to the middle of both */
    cVec getHalfWay() {
        cVec half = ZeroVec;
        cParts *pFrom = m_pObj->getParts(m_pEst->m_PartsNo);
        cVec from(pFrom->m_Mtx.m[3][0], pFrom->m_Mtx.m[3][1], pFrom->m_Mtx.m[3][2]);
        cParts *pTo = m_pObj->getParts(m_PartsNo);
        cVec to(pTo->m_Mtx.m[3][0], pTo->m_Mtx.m[3][1], pTo->m_Mtx.m[3][2]);
        half.set((to.x - from.x) * 0.5f, (to.y - from.y) * 0.5f, (to.z - from.z) * 0.5f);
        return half;
    }

    int m_PartsNo; /* 0x2B0 the second part; the first is EST_DATA::m_PartsNo */
    u8 field_0x2b4[0xC]; /* 0x2B4 */
    /* size 0x2C0 */
};

#endif
