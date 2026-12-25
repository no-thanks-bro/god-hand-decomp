/* Move__5cEm12: 97.3%, [flow]: one `beql` in place of `beq; nop` at the copy to the root joint, 185 instructions against 184. The same text in cEm12, cEm53, cEm7a.
   cEm57 and cEm7f match: there the place is copied inside `if (parent)`. Here it stands in front of it.
   Tried: the local `pos` (93 to 97%), locals for the root, for the angle and for the object: no change. Next: the setters of cGameObj (setPos, setRot) called with the class name, permute.py. */
#include <new>
#include "cEm12.h"
#include "Sys.h"
#include "cEm00.h"
#include "mtx.h"

void cEm12::Move() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE) {
        return;
    }
    switch (m_Rno0) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        R0_scenario();
        break;
    }
    if (field_0x2f0 & 2) {
        if (m_pParentObj) {
            cVec diff;
            cParts *root = getParts(0);
            cParts *parent = m_pParentObj->getParts(m_ParentPartsNo);
            if (root) {
                if (parent) {
                    diff = *parent->m_pPos - *root->m_pPos;
                    cParts *parts = m_pNext;
                    for (int i = 0; i < m_PartsNum; i++) {
                        parts->m_Mtx.m[3][0] += diff.x;
                        parts->m_Mtx.m[3][1] += diff.y;
                        parts->m_Mtx.m[3][2] += diff.z;
                        parts = parts->m_pNext;
                    }
                    ClothReset(this, &m_Cloth, m_Pen);
                }
            }
        }
    }
    if (m_pParentObj) {
        cParts *parent = m_pParentObj->getParts(m_ParentPartsNo);
        *m_pPos = *m_pParentObj->m_pPos;
        if (parent) {
            cVec *pos = parent->m_pPos;
            *getParts(0)->m_pPos = *pos;
        }
        m_Rot = m_pParentObj->m_Rot;
        m_Color.w = m_pParentObj->m_Color.w;
        m_ModelFlag &= ~0x10;
        m_ModelFlag |= m_pParentObj->m_ModelFlag & 0x10;
        if (m_pParentObj->m_ModelFlag & 0x10000) {
            m_ModelFlag |= 0x10000;
        } else {
            m_ModelFlag &= ~0x10000;
        }
    }
    calcParts();
    moveCloth();
}
