#include <new>
#include "cParts.h"
#include "cClassPool.h"
#include "mtx.h"
#include "objId.h"
#include "Quaternion.h"
#include "Sys.h"

static cClassPool<cParts> PartsPool;

cParts::cParts()
    : m_pLocalPos((cVec *)m_LocalMtx.m[3]), m_pPos((cVec *)m_Mtx.m[3]), m_Scale(1.0f, 1.0f, 1.0f),
      m_WorldScale(1.0f, 1.0f, 1.0f), m_RotOrder(0), m_pNext(NULL), m_pParentParts(NULL), m_pLinked(NULL), field_0x158(0) {
    m_LocalMtx.setUnit();
    m_Mtx.setUnit();
}

cParts::~cParts() {
}

void releasePartsPool() {
    PartsPool.release();
}

void initPartsPool(u32 num) {
    PartsPool.init(num);
}

cParts *newParts() {
    if (Sys.m_Flag58c[2] & cSys::FLAG594_NO_PARTS) {
        return NULL;
    }
    return PartsPool.create();
}

void deleteParts(cParts *pParts) {
    PartsPool.destroy(pParts);
}

void cParts::setRotationOrder(u8 order) {
    m_RotOrder = order;
}

void cParts::calcLocalMtx() {
    cVec rot(m_Rot.x + m_RotAdd.x, m_Rot.y + m_RotAdd.y, m_Rot.z + m_RotAdd.z);
    Adjust_theta_vec(rot);
    MtxInitTransVec(m_LocalMtx, *m_pLocalPos);
    MtxMulRotVec(m_LocalMtx, m_LocalMtx, rot, 0);
    MtxMulScaleVec(m_LocalMtx, m_LocalMtx, m_Scale);
}

void cParts::calcWorldMtx(u32 modelFlag) {
    cParts *pParent = m_pParentParts;
    if ((modelFlag & 0x40004) != 0x40000) {
        MtxMultiply(m_Mtx, pParent->m_Mtx, m_LocalMtx);
    } else {
        cVec rot(m_Rot.x + m_RotAdd.x, m_Rot.y + m_RotAdd.y, m_Rot.z + m_RotAdd.z);
        Adjust_theta_vec(rot);
        cVec inv;
        inv.x = 1.0f / pParent->m_WorldScale.x;
        inv.y = 1.0f / pParent->m_WorldScale.y;
        inv.z = 1.0f / pParent->m_WorldScale.z;
        inv.w = 1.0f;
        m_WorldScale.x = pParent->m_WorldScale.x * m_Scale.x;
        m_WorldScale.y = pParent->m_WorldScale.y * m_Scale.y;
        m_WorldScale.z = pParent->m_WorldScale.z * m_Scale.z;
        m_WorldScale.w = 1.0f;
        MtxMulTransVec(m_Mtx, pParent->m_Mtx, *m_pLocalPos);
        MtxMulScaleVec(m_Mtx, m_Mtx, inv);
        MtxMulRotVec(m_Mtx, m_Mtx, rot, 0);
        MtxMulScaleVec(m_Mtx, m_Mtx, m_WorldScale);
    }
    if (m_PartsFlag & (1 << PARTS_TURN_Y)) {
        cVec pos;
        MtxGetTrans(pos, m_Mtx);
        Quaternion q;
        q.SetRotationAxis(cVec(V0101), m_TurnY);
        cMatrix mtx;
        MtxInitRotQuaternion(mtx, q);
        MtxMultiply(m_Mtx, mtx, m_Mtx);
        MtxSetTrans(m_Mtx, pos);
    }
}

void cParts::getSkinMtx(cMatrix &mtx) const {
    cMatrix ofs;
    ofs.setUnit();
    ofs.m[3][0] = m_InvBasePos.x;
    ofs.m[3][1] = m_InvBasePos.y;
    ofs.m[3][2] = m_InvBasePos.z;
    MtxMultiply(mtx, m_Mtx, ofs);
}
