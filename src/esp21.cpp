#include "esp21.h"
#include "dbEffErr.h"
#include "include_asm.h"
#include "rnd.h"

int esp21::setup(tagEFF_PARAM *pParam) {
    m_Range = m_pEst->m_ParamF[0];
    m_Type = m_pEst->m_ParamI[0];
    m_Axis = m_pEst->m_ParamI[1];
    if (m_Type >= TYPE_NUM) {
        printEffErr(this, " esp21: I0[%d] invalid.", m_Type);
        return 0;
    }
    if (m_Type == TYPE_CIRCLE) {
        m_Num = (u8)m_pEst->m_ParamB[0] + 1;
    } else {
        m_Num = (u8)m_pEst->m_ParamB[0];
    }
    m_IsRandom = m_pEst->m_ParamB[1] != 0;
    m_HalfLine.set(m_pEst->m_ParamF[3], m_pEst->m_ParamF[4], m_pEst->m_ParamF[5], 1.0f);
    if (m_DetachFrame == -1) {
        m_StartPos = getLocalTranslation();
    } else {
        m_StartPos = getWorldTranslation();
    }
    if (m_IsRandom) {
        m_Seed = irand(&m_RandSeed);
    }
    if (m_Type == TYPE_LINE && m_Num == 0) {
        printEffErr(this, " esp21: c0[%d] is invalid!", m_Num);
        m_Num = 1;
    }
    return 1;
}

void esp21::update() {
    espBase::update();
}

INCLUDE_ASM(Trans__5esp21);
