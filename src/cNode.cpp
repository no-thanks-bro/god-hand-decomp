#include "cNode.h"
#include "mtx.h"

cNode::cNode(int id, cNode *pParent)
    : m_Id(id), m_pParent(NULL), m_pChild(NULL), m_pPrev(NULL), m_pNext(NULL), field_0x14(0), m_RotOrder(0),
      m_LocalValid(0), m_LocalScale(1.0f, 1.0f, 1.0f), m_Flag(0) {
    setParent(pParent);
    m_LocalMtx.setUnit();
    m_WorldMtx.setUnit();
}

void cNode::leave(cNode *pHeir) {
    while (m_pChild) {
        m_pChild->setParent(pHeir);
    }
    m_pChild = NULL;
    detach();
}

void cNode::setParent(cNode *pParent) {
    if (!pParent) {
        cVec scale = getWorldScale();
        cVec rot = getWorldRotation();
        cVec trans = getWorldTranslation();
        detach();
        m_pParent = NULL;
        setLocalScale(scale);
        setLocalRotation(rot);
        setLocalTranslation(trans);
    } else if (!getParent()) {
        m_pParent = pParent;
        if (!pParent->m_pChild) {
            pParent->m_pChild = this;
        } else {
            cNode *pLast = pParent->m_pChild;
            while (pLast->m_pNext) {
                pLast = pLast->m_pNext;
            }
            m_pPrev = pLast;
            pLast->m_pNext = this;
        }
    }
}

cNode *cNode::getParent() {
    return m_pParent;
}

int cNode::getChildNum() {
    int num = 0;
    cNode *pChild = m_pChild;
    if (pChild) {
        num = 1;
        while ((pChild = pChild->m_pNext) != NULL) {
            num++;
        }
    }
    return num;
}

cNode *cNode::getChild(int no) {
    cNode *pChild = m_pChild;
    while (no--) {
        pChild = pChild->m_pNext;
    }
    return pChild;
}

void cNode::detach() {
    if (m_pParent) {
        if (m_pNext) {
            m_pNext->m_pPrev = m_pPrev;
        }
        if (m_pPrev) {
            m_pPrev->m_pNext = m_pNext;
        } else {
            m_pParent->m_pChild = m_pNext;
        }
        m_pNext = NULL;
        m_pPrev = NULL;
        m_pParent = NULL;
    }
}

void cNode::vfunc_02() {
}

void cNode::setWorldRotation(const cVec &rot) {
    invalidateWorld();
    cVec parentRot;
    cNode *pParent = getParent();
    if (pParent) {
        parentRot = pParent->getWorldRotation();
    }
    setLocalRotation(rot - parentRot);
}

void cNode::setWorldTranslation(const cVec &trans) {
    invalidateWorld();
    cMatrix inv;
    cNode *pParent = getParent();
    if (pParent) {
        MtxInverse(inv, pParent->getWorldMatrix());
    } else {
        inv.setUnit();
    }
    setLocalTranslation(inv * trans);
}

cVec cNode::getWorldScale() {
    cVec scale;
    updateWorldMatrix();
    MtxGetScaleVec(scale, m_WorldMtx);
    return scale;
}

cVec cNode::getWorldRotation() {
    updateWorldMatrix();
    cVec rot;
    if (m_LocalScale.x != 0.0f && m_LocalScale.y != 0.0f && m_LocalScale.z != 0.0f) {
        MtxGetRotVec(rot, m_WorldMtx, 0);
    }
    return rot;
}

cVec cNode::getWorldTranslation() {
    cVec trans;
    updateWorldMatrix();
    MtxGetTrans(trans, m_WorldMtx);
    return trans;
}

const cMatrix &cNode::getWorldMatrix() {
    updateWorldMatrix();
    return m_WorldMtx;
}

void cNode::setLocalScale(const cVec &scale) {
    invalidateLocal();
    m_LocalScale = scale;
}

void cNode::setLocalRotation(const cVec &rot) {
    invalidateLocal();
    m_LocalRot = rot;
}

void cNode::setLocalTranslation(const cVec &trans) {
    invalidateLocal();
    m_LocalTrans = trans;
}

cVec cNode::getLocalScale() {
    return m_LocalScale;
}

cVec cNode::getLocalRotation() {
    return m_LocalRot;
}

cVec cNode::getLocalTranslation() {
    return m_LocalTrans;
}

const cMatrix &cNode::getLocalMatrix() {
    updateLocalMatrix();
    return m_LocalMtx;
}

void cNode::setWorldMatrix(const cMatrix &mtx) {
    MtxCopy(m_WorldMtx, mtx);
}

void cNode::invalidateWorld() {
    if (isWorldValid()) {
        int num = getChildNum();
        for (int i = 0; i < num; i++) {
            getChild(i)->invalidateWorld();
        }
        m_Flag &= ~FLAG_WORLD_VALID;
    }
}

void cNode::invalidateLocal() {
    m_LocalValid = 0;
    invalidateWorld();
}

void cNode::updateWorldMatrix() {
    if (!isWorldValid()) {
        cNode *pParent = getParent();
        if (pParent) {
            MtxMultiply(m_WorldMtx, pParent->getWorldMatrix(), getLocalMatrix());
        } else {
            MtxCopy(m_WorldMtx, getLocalMatrix());
        }
        m_Flag |= FLAG_WORLD_VALID;
    }
}

void cNode::updateLocalMatrix() {
    if (!m_LocalValid) {
        MtxInitCoord(m_LocalMtx, m_LocalTrans, m_LocalRot, m_LocalScale, m_RotOrder);
        m_LocalValid = 1;
    }
}

bool cNode::isWorldValid() {
    return m_Flag != 0;
}
