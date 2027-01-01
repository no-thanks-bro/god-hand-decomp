#include <new>
#include "esp16.h"
#include "cCamera.h"
#include "cCollisionScroll.h"
#include "espSys.h"
#include "mtx.h"

int esp16::setup(tagEFF_PARAM *pParam) {
    m_ParamScale = pParam->m_SizeRate;
    m_EffType = m_pEst->m_ParamI[0];
    m_EffNo = (u8)m_pEst->m_ParamI[1];
    m_Space = m_pEst->m_ParamB[0];
    m_EffEndFrame = (u8)m_pEst->m_ParamB[1];
    m_Interval = m_pEst->m_ParamB[2];
    m_IsOnGround = m_pEst->m_ParamB[3];
    m_IsKeepScale = m_pEst->m_ParamB[4];
    if ((u32)m_Space >= SPACE_NUM) {
        return 0;
    }
    if (m_IsOnGround >= 2) {
        return 0;
    }
    if (m_IsKeepScale >= 2) {
        return 0;
    }
    return 1;
}

void esp16::update() {
    if (m_Interval == 0 || m_Frame % m_Interval == 0) {
        tagEFF_PARAM param;
        if (m_Space == SPACE_SCREEN) {
            param.m_Color = m_Color;
            cVec pos = getWorldTranslation();
            cVec screen = CamWork()->getScreenPos(pos);
            param.m_Trans.set(screen.x, screen.y, 0.0f);
        } else {
            param.m_Trans = getWorldTranslation();
            param.m_Color = m_Color;
            if (m_IsOnGround == 1) {
                cVec from = param.m_Trans;
                cVec to = param.m_Trans;
                cVec ground;
                from.y += 1.0f;
                to.y -= 11.0f;
                ChkLine(from, to, &ground, 0, AK_HIT_INFO::KIND_FLOOR, 0, 0, 0, 0, 0, 0, 0, true);
                param.m_Trans = ground;
            }
            cMatrix mtx;
            MtxCopy(mtx, getWorldMatrix());
            cVec rot;
            MtxGetRotVec(rot, mtx, 0);
            if (!m_pEst->m_ParamB[11]) { /* else its rotation is not handed on */
                param.m_Rot = rot;
            }
        }
        param.m_Flag = m_ParamFlag;
        param.m_EndFrame = m_EffEndFrame;
        cVec scale = getLocalScale();
        if (!m_IsKeepScale) {
            param.m_SizeRate = m_ParamScale * scale.x;
        }
        if (m_EffType == -1) {
            if (m_EffNo) {
                param.m_Group = m_EffNo;
                SetEffect((eEffDataType)m_DataType, (eEffId)m_EffId, 0, &param, -1, EFF_OWNER_SAME);
            }
        } else {
            SetEffect((eEffDataType)m_EffType, (eEffId)(m_EffNo + 1), 0, &param, -1, EFF_OWNER_SAME);
        }
    }
    if (m_Interval == 0) {
        kill();
    }
    espBase::update();
}

void esp16::Trans() {
}
