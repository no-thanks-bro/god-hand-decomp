#ifndef CNODE_H
#define CNODE_H

#include "types.h"
#include "vec.h"

/* A node of a tree of coordinate systems. Its world matrix is worked out when it is asked for. */
class cNode
{
public:
    enum eFlag
    {
        FLAG_WORLD_VALID = 1 /* m_WorldMtx fits to the local matrices of this node and of those above it */
    };

    cNode(int id, cNode *pParent);
    virtual ~cNode() {}
    virtual void update(); /* GUESS: the name; the work of one frame */

    void leave(cNode *pHeir);
    void setParent(cNode *pParent);
    cNode *getParent();
    int getChildNum();
    cNode *getChild(int no);
    void detach();

    void setWorldRotation(const cVec &rot);
    void setWorldTranslation(const cVec &trans);
    cVec getWorldScale();
    cVec getWorldRotation();
    cVec getWorldTranslation();
    const cMatrix &getWorldMatrix();

    void setLocalScale(const cVec &scale);
    void setLocalRotation(const cVec &rot);
    void setLocalTranslation(const cVec &trans);
    cVec getLocalScale();
    cVec getLocalRotation();
    cVec getLocalTranslation();
    const cMatrix &getLocalMatrix();
    void setWorldMatrix(const cMatrix &mtx);

    void invalidateWorld();
    void invalidateLocal();
    void updateWorldMatrix();
    void updateLocalMatrix();
    bool isWorldValid();

    int m_Id;           /* 0x00 GUESS: only written, 0 for effects */
    cNode *m_pParent;   /* 0x04 */
    cNode *m_pChild;    /* 0x08 the first one */
    cNode *m_pPrev;     /* 0x0C before it below the same parent */
    cNode *m_pNext;     /* 0x10 */
    u8 field_0x14;      /* 0x14 */
    u8 m_RotOrder;      /* 0x15 order of the axes, for MtxInitCoord */
    u8 m_LocalValid;    /* 0x16 m_LocalMtx fits to the three vectors */
    cVec m_LocalScale;  /* 0x20 */
    cVec m_LocalRot;    /* 0x30 */
    cVec m_LocalTrans;  /* 0x40 */
    cMatrix m_LocalMtx; /* 0x50 */
    u32 m_Flag;         /* 0x90 eFlag */
    cVec field_0xa0;    /* 0xA0 */
    cMatrix m_WorldMtx; /* 0xB0 */
    /* size 0x100 */
};

#endif
