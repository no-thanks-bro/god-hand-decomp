#include "esp20.h"
#include "capVu0.h"
#include "dbEffErr.h"
#include "dbObj.h"
#include "libgraph.h"
#include "mtx.h"

int esp20::createModel() {
    const SCR_HEADER *pModel;
    u32 texture;

    if (!EspModel.getModel(m_ModelNo, &pModel, &texture)) {
        printEffErr(this, "esp20: model[%d] data not found.", m_ModelNo);
        return 0;
    }
    m_pModel = (cObjTestSet *)CreateObj(OBJ_ID_EF, OBJ_ID_NONE);
    if (!m_pModel) {
        printEffErr(this, "esp20: model create failed.");
        return 0;
    }
    if (!m_pModel->Initialize()) {
        printEffErr(this, "esp20: model initial failed.");
        ReleaseObj(m_pModel);
        return 0;
    }
    if (m_Type >= TYPE_NUM) {
        printEffErr(this, "esp20: TYPE invalid.");
        ReleaseObj(m_pModel);
        return 0;
    }
    if (m_Type & TYPE_EFF_TEX) {
        texture = EspSys.getEffT32Addr((eEffDataType)m_pEst->m_Tim2Type, m_TexNo);
        if (!texture) {
            printEffErr(this, "esp20: EFF_TEX setup failed.");
            ReleaseObj(m_pModel);
            return 0;
        }
    }
    if (!m_pModel->setupModel(pModel, texture, false, false)) {
        printEffErr(this, "esp20: model setup failed.");
        ReleaseObj(m_pModel);
        return 0;
    }
    if (m_EffGroup) {
        tagEFF_PARAM param;
        param.m_Flag = m_ParamFlag;
        param.m_Group = m_EffGroup;
        param.m_SizeRate = m_ParamScale;
        SetEffect((eEffDataType)m_DataType, (eEffId)m_EffId, m_pModel, &param, -1, EFF_OWNER_SAME);
    }
    return 1;
}

int esp20::setup(tagEFF_PARAM *pParam) {
    m_ParamScale = pParam->m_SizeRate;
    m_ModelNo = m_pEst->m_Tim2No;
    m_Type = m_pEst->m_ParamB[0];
    m_TexNo = (u8)m_pEst->m_ParamB[1];
    m_MotionNo = m_pEst->m_ParamB[2];
    m_EffGroup = m_pEst->m_ParamB[3];
    m_TexScaleU = m_pEst->m_ParamB[4] * 0.1f + 1.0f;
    m_TexScaleV = m_pEst->m_ParamB[5] * 0.1f + 1.0f;
    m_TexAng = m_pEst->m_ParamB[6] * (PI / 100.0f);
    m_TexAngSpeed = m_pEst->m_ParamB[7] * 0.005f + 0.0f;
    m_ScrollU = m_pEst->m_ParamF[0] * 0.01f;
    m_SwingU = m_pEst->m_ParamF[1] * 0.01f;
    m_SwingSpeedU = m_pEst->m_ParamF[2] * 0.1f;
    m_ScrollV = m_pEst->m_ParamF[3] * 0.01f;
    m_SwingV = m_pEst->m_ParamF[4] * 0.01f;
    m_SwingSpeedV = m_pEst->m_ParamF[5] * 0.1f;
    if (!createModel()) {
        return 0;
    }
    if (!m_pModel) {
        return 0;
    }
    int otOffset = m_pEst->m_ParamB[10];
    if (otOffset) {
        m_pModel->m_OtOffset = otOffset;
    }
    if (m_pEst->m_ParamB[11]) { /* it is drawn at each distance */
        m_pModel->m_ModelFlag |= cModel::MODEL_CLIP_OFF;
        m_pModel->m_FadeFar = 6000;
    }
    m_Flag &= ~FLAG_KEEP_ROT;
    *m_pModel->m_pPos = getWorldTranslation();
    cVec scale = getLocalScale();
    scale.z = scale.x;
    setLocalScale(scale);
    m_pModel->m_Scale = scale;
    cVec rot = getWorldRotation();
    m_pModel->m_Rot = rot;
    m_pModel->m_Color.x = m_Color.r;
    m_pModel->m_Color.y = m_Color.g;
    m_pModel->m_Color.z = m_Color.b;
    m_pModel->m_Color.w = m_Color.a;

    u64 alpha;
    switch (m_BlendId) {
    case MODEL_BLEND_NORMAL:
        alpha = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80);
        break;
    case MODEL_BLEND_ADD:
        alpha = SCE_GS_SET_ALPHA(0, 2, 0, 1, 0x80);
        break;
    case MODEL_BLEND_INVERT_FULL:
        alpha = SCE_GS_SET_ALPHA(1, 0, 2, 2, 0x80);
        break;
    case MODEL_BLEND_INVERT:
        alpha = SCE_GS_SET_ALPHA(1, 0, 0, 1, 0x80);
        break;
    case MODEL_BLEND_ADD_FULL:
        alpha = SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80);
        break;
    case MODEL_BLEND_DIFF_FULL:
        alpha = SCE_GS_SET_ALPHA(0, 1, 2, 2, 0x80);
        break;
    case MODEL_BLEND_COVER_ADD:
        alpha = SCE_GS_SET_ALPHA(1, 2, 0, 0, 0x80);
        break;
    case MODEL_BLEND_SUB:
        alpha = SCE_GS_SET_ALPHA(2, 0, 0, 1, 0x80);
        break;
    case MODEL_BLEND_COVER_SUB:
        alpha = SCE_GS_SET_ALPHA(2, 1, 0, 0, 0x80);
        break;
    default:
        printEffErr(this, "ESP_ID[%d] : blendID[%d] invalid.", m_EspId, m_BlendId);
        return 0;
    }
    m_pModel->setAlphaReg(alpha, 0);
    m_pModel->setAlphaReg(alpha, 1);
    if (m_Flag & FLAG_NO_DEPTH_WRITE) {
        m_pModel->setTestReg(SCE_GS_SET_TEST(1, SCE_GS_ALPHA_NEVER, 1, 1, 0, 0, 1, SCE_GS_ZGEQUAL));
    }
    if (m_Flag & FLAG_OT_2) {
        if (m_Flag & FLAG_OT_5) {
            m_pModel->setOt(OT_TYPE_3, 1);
        } else {
            m_pModel->setOt(OT_TYPE_3, 2);
        }
    } else if (m_Flag & FLAG_OT_5) {
        m_pModel->setOt(OT_TYPE_3, 5);
    }
    if (m_MotionNo) {
        MOTION_DATA *pMotion;
        if (!EspModel.getMotion(m_ModelNo, m_MotionNo - 1, &pMotion)) {
            printEffErr(this, "esp20: motion setup failed.");
        }
        m_pModel->m_pMotion = pMotion;
    }
    if (m_TexScaleU != 1.0f || m_TexScaleV != 1.0f || m_TexAng != 0.0f || m_TexAngSpeed != 0.0f) {
        m_pModel->setPrgNo();
        m_IsTexMtx = 1;
    }
    m_pModel->m_TransFlag |= cModel::TRANS_LIGHT;
    m_pModel->Move();
    return 1;
}

void esp20::update() {
    if (!m_pModel) {
        kill();
        return;
    }
    espBase::update();
    if (isEspUsed(this)) {
        cVec scale = getLocalScale();
        scale.z = scale.x;
        setLocalScale(scale);
        *m_pModel->m_pPos = getWorldTranslation();
        m_pModel->m_Rot = getWorldRotation();
        m_pModel->m_Scale = scale;
        f32 rate = getFadeRate();
        m_pModel->m_Color.x = m_Color.r;
        m_pModel->m_Color.y = m_Color.g;
        m_pModel->m_Color.z = m_Color.b;
        m_pModel->m_Color.w = m_Color.a;
        m_pModel->m_Color.w *= rate;
        MESH *pMesh = m_pModel->getMeshPtr(0);
        pMesh->m_ScrollU += m_ScrollU;
        pMesh->m_ScrollV += m_ScrollV;
        if (m_SwingSpeedU != 0.0f) {
            pMesh->m_ScrollU += capVu0Sin(m_SwingAngU) * m_SwingU;
            m_SwingAngU += m_SwingSpeedU;
            m_SwingAngU = Adjust_theta(m_SwingAngU);
        }
        if (m_SwingSpeedV != 0.0f) {
            pMesh->m_ScrollV += capVu0Cos(m_SwingAngV) * m_SwingV;
            m_SwingAngV += m_SwingSpeedV;
            m_SwingAngV = Adjust_theta(m_SwingAngV);
        }
        if (pMesh->m_ScrollU > 2.0f) {
            pMesh->m_ScrollU -= 2.0f;
        }
        if (pMesh->m_ScrollU < -2.0f) {
            pMesh->m_ScrollU += 2.0f;
        }
        if (pMesh->m_ScrollV > 2.0f) {
            pMesh->m_ScrollV -= 2.0f;
        }
        if (pMesh->m_ScrollV < -2.0f) {
            pMesh->m_ScrollV += 2.0f;
        }
        cMatrix texMtx;
        if (m_IsTexMtx == 1) {
            if (m_TexAng != 0.0f || m_TexAngSpeed != 0.0f) {
                m_TexAng += m_TexAngSpeed;
                m_TexAng = Adjust_theta(m_TexAng);
                cMatrix toOrigin;
                cMatrix rot;
                cMatrix mtx;
                MtxInitTrans2D(toOrigin, -0.5f, 0.5f);
                MtxInitRot2D(rot, m_TexAng);
                MtxInitTrans2D(mtx, 0.5f, -0.5f);
                MtxMultiply(mtx, mtx, rot);
                MtxMultiply(texMtx, mtx, toOrigin);
                cMatrix scaleMtx;
                MtxInitScale2D(scaleMtx, m_TexScaleU, m_TexScaleV);
                MtxMultiply(texMtx, scaleMtx, texMtx);
            } else {
                MtxInitScale2D(texMtx, m_TexScaleU, m_TexScaleV);
            }
            texMtx.m[2][0] += pMesh->m_ScrollU;
            texMtx.m[2][1] += pMesh->m_ScrollV;
            pMesh->setTexMtx(texMtx);
        }
        u32 num = m_pModel->getMeshNum();
        if (num > 1) {
            for (u32 i = 1; i < num; i++) {
                MESH *pOther = m_pModel->getMeshPtr(i);
                if (m_IsTexMtx == 1) {
                    pOther->setTexMtx(texMtx);
                } else {
                    pOther->m_ScrollU = pMesh->m_ScrollU;
                    pOther->m_ScrollV = pMesh->m_ScrollV;
                }
            }
        }
    } else if (m_pModel) {
        m_pModel->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
}

void esp20::Trans() {
    if (m_pModel && m_pObj) {
        if (m_pObj->m_ModelFlag & cModel::MODEL_NO_CLIP_OUT) {
            m_pModel->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
        } else {
            m_pModel->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
        }
        if (m_pObj->m_ModelFlag & cObj::MODEL_SUSPEND) {
            m_pModel->m_ModelFlag |= cObj::MODEL_SUSPEND;
        } else {
            m_pModel->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
        }
    }
}

esp20::~esp20() {
    if (m_pModel) {
        m_pModel->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
        ReleaseObj(m_pModel);
    }
}
