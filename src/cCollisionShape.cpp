#include "cCollisionUnit.h"
#include "bit.h"

void cCollisionUserData::clear() {
    for (u32 i = 0; i < NUM; i++) {
        m_Entry[i].clear();
    }
}

cCollisionUserData::Entry *cCollisionUserData::find(int key) {
    for (u32 i = 0; i < NUM; i++) {
        if (m_Entry[i].m_Key == key) {
            return &m_Entry[i];
        }
    }
    return 0;
}

cCollisionUserData::Entry *cCollisionUserData::findFree() {
    for (u32 i = 0; i < NUM; i++) {
        if (m_Entry[i].m_Key == 0) {
            return &m_Entry[i];
        }
    }
    return 0;
}

#include "cCollisionUnit.h"

int cCollisionUserData::set(int key, void *p) {
    Entry *pEntry = find(key);
    if (pEntry) {
        pEntry->m_pData = p;
    } else {
        Entry *pFree = findFree();
        if (!pFree) {
            return 0;
        }
        pFree->m_Key = key;
        pFree->m_pData = p;
    }
    return 1;
}

void *cCollisionUserData::get(int key) {
    Entry *pEntry = find(key);
    if (pEntry) {
        return pEntry->m_pData;
    }
    return 0;
}

cCollisionShape::cCollisionShape(const cMatrix &mtx, const cVec &pos, const cVec &rot) : m_Flag(0) {
    m_pParentMtx = &mtx;
    if (&mtx != &ZeroMat) {
        m_Flag |= FLAG_PARENT;
    } else {
        m_Flag &= ~FLAG_PARENT;
    }
    setOffsetPos(pos);
    setOffsetRot(rot);
}

void cCollisionShape::update() {
    if (bitTest(m_Flag, 0) == true && bitTest(m_Flag, 1) == true) {
        MtxMultiply(m_WorldMtx, *m_pParentMtx, m_OffsetMtx);
    }
    updateCenter();
}

void cCollisionShape::setOffsetPos(const cVec &pos) {
    m_OffsetPos = pos;
    updateOffset();
}

void cCollisionShape::setOffsetRot(const cVec &rot) {
    m_OffsetRot = rot;
    updateOffset();
}

void cCollisionShape::updateOffset() {
    if (m_OffsetPos.magnitudeSq() != 0.0f || m_OffsetRot.magnitudeSq() != 0.0f) {
        m_Flag |= FLAG_OFFSET;
        if (bitTest(m_Flag, 1) == true) {
            m_pWorldMtx = &m_WorldMtx;
            m_pWorldPos = &m_WorldMtx.row(3);
        } else {
            m_pWorldMtx = &m_OffsetMtx;
            m_pWorldPos = &m_OffsetMtx.row(3);
        }
    } else {
        m_Flag &= ~FLAG_OFFSET;
        m_pWorldMtx = m_pParentMtx;
        m_pWorldPos = &m_pParentMtx->row(3);
    }
    MtxInitRotVec(m_OffsetMtx, m_OffsetRot, 0);
    MtxSetTrans(m_OffsetMtx, m_OffsetPos);
}
