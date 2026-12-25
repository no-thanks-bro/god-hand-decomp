#include "esp05.h"
#include "dbEffErr.h"
#include "motion_math.h"
#include "mtx.h"
#include "objId.h"

esp05::~esp05() {
    World_light_work.Del_LightData(m_DelCode, (u32)m_pLightObj);
}

int esp05::setup(tagEFF_PARAM *pParam) {
    LIGHT_DATA_TBL light;

    m_LightType = m_pEst->m_ParamI[0];
    m_DelCode = m_pEst->m_ParamI[1];
    field_0x2e0 = m_pEst->m_ParamI[2];
    field_0x2e4 = m_pEst->m_ParamI[3];
    field_0x2b8 = m_pEst->m_ParamF[0];
    field_0x2d0 = m_pEst->m_ParamF[1];
    field_0x2d4 = m_pEst->m_ParamF[2];
    field_0x2d8 = m_pEst->m_ParamF[6];
    field_0x2dc = m_pEst->m_ParamF[7];
    m_IsFlag80000000 = m_pEst->m_ParamB[0];
    m_IsFlag40000000 = m_pEst->m_ParamB[1];
    m_IsFlag20000000 = m_pEst->m_ParamB[2];
    m_IsFlag10000000 = m_pEst->m_ParamB[3];
    m_IsFlag08000000 = m_pEst->m_ParamB[4];
    m_IsOffset = m_pEst->m_ParamB[5];
    m_IsTurning = m_pEst->m_ParamB[6];
    m_IsMoving = m_pEst->m_ParamB[7];
    field_0x2cf = m_pEst->m_ParamB[8] - 1;
    m_TurnSpeed = m_pEst->m_ParamB[10];
    m_IsPicture = m_pEst->m_ParamB[11];
    if (!m_IsFlag80000000 && !m_IsFlag40000000 && !m_IsFlag20000000 && !m_IsFlag10000000 && !m_IsTurning && !m_IsMoving) {
        printEffErr(this, "esp05: flag invalid.");
        return 0;
    }
    if (m_pEst->m_ParamB[9]) {
        m_DelCode = World_light_work.getFreeDelCode();
    }
    if (field_0x2cf >= 0) {
        field_0x2ce = 1;
    } else {
        field_0x2ce = 0;
    }
    if (m_DelCode == 0) {
        printEffErr(this, "esp05: DelCode is invalid.");
        return 0;
    }
    cObj *pObj = m_pObj;
    if ((m_IsTurning || m_IsMoving) && pObj == 0) {
        printEffErr(this, "esp05: Parent is NULL.");
        return 0;
    }
    m_pLightObj = pObj;
    light.m_Type = m_LightType;
    light.m_DelCode = m_DelCode;
    light.field_0x40 = field_0x2b8;
    light.m_Color.x = m_Color.r;
    light.m_Color.y = m_Color.g;
    light.m_Color.z = m_Color.b;
    light.field_0x04 = 0;
    light.m_pObj = pObj;
    light.field_0x44 = 0.0f;
    light.field_0x48 = 0.0f;
    light.m_Pos = getLocalTranslation();
    light.field_0x20.x = m_pEst->m_ParamF[3];
    light.field_0x20.y = m_pEst->m_ParamF[4];
    light.field_0x20.z = m_pEst->m_ParamF[5];
    m_Offset = ZeroVec;
    if (m_IsTurning) {
        light.m_Type = 1;
        light.m_pObj = m_pLightObj;
        m_IsOffset = 0;
        m_Offset = cVec(m_pEst->m_Trans[0], m_pEst->m_Trans[1], m_pEst->m_Trans[2]);
        m_pParts = pObj->getParts(0);
        if (m_pParts == 0) {
            printEffErr(this, "esp05: parts(0) ptr is NULL.");
            return 0;
        }
        if (m_TurnSpeed == 0) {
            m_TurnSpeed = 1;
        }
    } else if (!m_IsMoving) {
        m_pLightObj = 0;
        light.m_pObj = 0;
    }
    if (m_IsOffset) {
        light.m_Pos = cVec(m_pEst->m_Trans[0], m_pEst->m_Trans[1], m_pEst->m_Trans[2]);
    }
    light.field_0x4c[0] = field_0x2e0;
    light.field_0x4c[1] = field_0x2e4;
    light.field_0x5e = (s16)(field_0x2d0 * 100.0f);
    light.field_0x5c = F32toF16(field_0x2d4);
    light.field_0x61 = (s8)(field_0x2d8 * 100.0f);
    light.field_0x62 = F32toF16(field_0x2dc);
    light.m_Flag = 0;
    if (m_IsFlag80000000) {
        light.m_Flag |= LIGHT_DATA_TBL::FLAG_0x80000000;
    }
    if (m_IsFlag40000000) {
        light.m_Flag |= LIGHT_DATA_TBL::FLAG_0x40000000;
    } else {
        light.m_Flag &= ~LIGHT_DATA_TBL::FLAG_0x40000000;
    }
    if (m_IsFlag20000000) {
        light.m_Flag |= LIGHT_DATA_TBL::FLAG_0x20000000;
    } else {
        light.m_Flag &= ~LIGHT_DATA_TBL::FLAG_0x20000000;
    }
    if (m_IsFlag10000000) {
        light.m_Flag |= LIGHT_DATA_TBL::FLAG_0x10000000;
    } else {
        light.m_Flag &= ~LIGHT_DATA_TBL::FLAG_0x10000000;
    }
    if (m_IsFlag08000000) {
        light.m_Flag |= LIGHT_DATA_TBL::FLAG_0x08000000;
    } else {
        light.m_Flag &= ~LIGHT_DATA_TBL::FLAG_0x08000000;
    }
    if (m_IsTurning) {
        light.m_Flag |= LIGHT_DATA_TBL::FLAG_PARTS;
    } else {
        light.m_Flag &= ~LIGHT_DATA_TBL::FLAG_PARTS;
    }
    if (m_IsOffset) {
        light.m_Flag |= LIGHT_DATA_TBL::FLAG_OFFSET;
    } else {
        light.m_Flag &= ~LIGHT_DATA_TBL::FLAG_OFFSET;
    }
    if (m_IsOffset) {
        light.m_Flag |= LIGHT_DATA_TBL::FLAG_0x01000000;
    } else {
        light.m_Flag &= ~LIGHT_DATA_TBL::FLAG_0x01000000;
    }
    if (field_0x2ce) {
        light.m_Flag |= LIGHT_DATA_TBL::FLAG_0x00100000;
    } else {
        light.m_Flag &= ~LIGHT_DATA_TBL::FLAG_0x00100000;
    }
    m_Turn = ZeroVec;
    m_Light = light;
    World_light_work.Del_LightData(m_DelCode, (u32)m_pLightObj);
    World_light_work.Set_LightData(&light);
    return 1;
}

void esp05::update() {
    espBase::update();
    if (m_IsTurning) {
        cVec offset = m_Offset;
        LIGHT_DATA_TBL *pLight = World_light_work.Get_LightData2(m_DelCode, (u32)m_pLightObj);
        if (pLight) {
            m_Turn.y = Adjust_theta(m_Turn.y + m_TurnSpeed * (PI / 180.0f));
            MtxInitRotVec(m_TurnMtx, m_Turn, 0);
            offset *= m_TurnMtx;
            cVec pos = m_pParts->getWorldTranslation() + offset;
            pLight->m_Pos = pos;
            setLocalTranslation(offset);
        }
    } else if (m_IsMoving) {
        m_Light.m_Pos = getWorldTranslation();
        World_light_work.Del_LightData(m_DelCode, (u32)m_pLightObj);
        World_light_work.Set_LightData(&m_Light);
    }
}

void esp05::Trans() {
    if (!(m_Flag & FLAG_HIDE) && m_IsPicture) {
        espBase::Trans();
    }
}
