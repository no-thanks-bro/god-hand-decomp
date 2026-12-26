/* 67.80%, 92 instructions of 118. The game has the product of two matrices inline (block 5 of process/leads/asm_rare_review.md, not allowed yet); here it is a call.
   Known: the loop counts down (addiu -1; bgez) only when two pointers walk; with an index it counts up.
   Left beside the product: in the game the step of pSrc stands in the slot of jal and that of pDst behind the counter.
   Next idea: when the inline product is allowed, put it in the place of sceVu0MulMatrix, then look at the order of the two steps (`*pDst++`, `*pSrc++` in the call is the other form, 66.95%). */
#include "cCollisionSolid.h"
#include "bit.h"
#include "libvu0.h"

void cCollisionSolidBox::update() {
    cMatrix world;
    world.setUnit();
    world.m[3][0] = m_Offset.x;
    world.m[3][1] = m_Offset.y;
    world.m[3][2] = m_Offset.z;
    sceVu0MulMatrix(world, *m_pMtx, world);
    const cVec *pSrc = m_Corner;
    cVec *pDst = m_WorldCorner;
    for (int i = 0; i < CORNER_NUM; i++, pSrc++, pDst++) {
        sceVu0ApplyMatrix(*pDst, world, *pSrc);
    }
    sceVu0ApplyMatrix(m_Obb.m_Center, *m_pMtx, m_Offset);
    cMatrix mtx(*m_pMtx);
    sceVu0CopyMatrix(m_Obb.m_Rot, mtx);
    m_Obb.m_Half = m_Size;
    m_Min.x = m_Obb.m_Center.x - m_Radius;
    m_Min.y = m_Obb.m_Center.y - m_Radius;
    m_Min.z = m_Obb.m_Center.z - m_Radius;
    m_Max.x = m_Obb.m_Center.x + m_Radius;
    m_Max.y = m_Obb.m_Center.y + m_Radius;
    m_Max.z = m_Obb.m_Center.z + m_Radius;
    bitOff(m_Flag, FLAG_HIT);
}

