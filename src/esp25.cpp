#include "esp25.h"
#include "dbEffErr.h"
#include "dbObj.h"
#include "libgraph.h"
#include "rnd.h"

int esp25::createModel() {
    const SCR_HEADER *pModel;
    u32 texture;

    if (!EspModel.getModel(m_ModelNo, &pModel, &texture) || !(m_pModel = (cObjTestSet *)CreateObj(OBJ_ID_EF, OBJ_ID_NONE))) {
        printEffErr(this, "esp25: model create failed.");
        return 0;
    }
    if (!m_pModel->setupModel(pModel, texture, false, false)) {
        printEffErr(this, "esp25: model setup failed.");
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

int esp25::setup(tagEFF_PARAM *pParam) {
    m_ParamScale = pParam->m_SizeRate;
    m_ModelNo = m_pEst->m_Tim2No;
    m_MotionNo = m_pEst->m_ParamB[2];
    m_EffGroup = m_pEst->m_ParamB[3];
    if (!createModel()) {
        return 0;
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
            printEffErr(this, "esp25: motion setup failed.");
        }
        m_pModel->m_pMotion = pMotion;
        m_pModel->m_IsMotionSet = 1;
    }
    f32 rate = 1.0f;
    if (m_pModel->m_pMotion) {
        rate = 1.0f / m_pModel->m_pMotion->m_FrameNum;
    }
    m_MotionSpeed = m_pEst->m_ParamF[0] * rate;
    m_MotionAccel = m_pEst->m_ParamF[1] * rate * 0.1f;
    m_MotionStart = m_pEst->m_ParamF[2] * rate;
    m_AddSpeed = m_pEst->m_ParamF[3] * rate;
    m_AddAccel = m_pEst->m_ParamF[4] * rate * 0.1f;
    m_StartRange = m_pEst->m_ParamF[5] * rate;
    m_MotionPos = m_MotionStart + m_StartRange * fRand1_1(&m_RandSeed);
    m_MotionSpeed += m_AddSpeed;
    m_MotionAccel += m_AddAccel;
    u32 lastFrame = 0;
    if (m_pModel->m_pMotion) {
        lastFrame = m_pModel->m_pMotion->m_FrameNum - 1;
    }
    f32 frame = lastFrame * m_MotionPos;
    if (m_MotionPos > 1.0f) {
        m_MotionPos = 1.0f;
    }
    if (m_MotionPos < 0.0f) {
        m_MotionPos = 0.0f;
    }
    setMotionInfo(m_pModel, (u32)m_pModel->m_pMotion, 0, 0, 0.0f, frame, 0);
    moveMotion(m_pModel);
    m_pModel->m_TransFlag |= cModel::TRANS_LIGHT;
    m_pModel->Move();
    return 1;
}

void esp25::update() {
    espBase::update();
    u32 lastFrame = 0;
    m_MotionPos += m_MotionSpeed;
    m_MotionSpeed += m_MotionAccel;
    if (m_MotionPos > 1.0f) {
        m_MotionPos = 1.0f;
    }
    if (m_MotionPos < 0.0f) {
        m_MotionPos = 0.0f;
    }
    if (m_pModel->m_pMotion) {
        lastFrame = m_pModel->m_pMotion->m_FrameNum - 1;
    }
    f32 frame = lastFrame * m_MotionPos;
    setMotionInfo(m_pModel, (u32)m_pModel->m_pMotion, 0, 0, 0.0f, frame, 0);
    moveMotion(m_pModel);
    *m_pModel->m_pPos = getWorldTranslation();
    cVec scale = getLocalScale();
    scale.z = scale.x;
    setLocalScale(scale);
    cVec rot = getWorldRotation();
    m_pModel->m_Rot = rot;
    m_pModel->m_Scale = scale;
    m_pModel->m_Color.x = m_Color.r;
    m_pModel->m_Color.y = m_Color.g;
    m_pModel->m_Color.z = m_Color.b;
    m_pModel->m_Color.w = m_Color.a;
    m_pModel->m_Color.w *= getFadeRate();
}

void esp25::Trans() {
}

esp25::~esp25() {
    if (m_pModel) {
        ReleaseObj(m_pModel);
    }
}
