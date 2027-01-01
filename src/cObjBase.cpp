#include <new>
#include "cObjBase.h"
#include "bit.h"
#include "capVu0.h"
#include "cCamera.h"
#include "cCollisionScroll.h"
#include "cOtManager.h"
#include "cParts.h"
#include "espSys.h"
#include "math.h"
#include "motion.h"
#include "mtx.h"
#include "obb.h"
#include "range.h"
#include "stageData.h"
#include "string.h"
#include "Sys.h"
#include "worldLight.h"

cObjBase::cObjBase() {
    m_pClassName = "cObjBase";
    memset(&m_BaseFlag, 0, sizeof(m_BaseFlag));
    field_0x4a0 = -1;
    field_0x4b4 = 0;
    field_0x4b0 = 0;
    field_0x4a4 = 0;
    m_pShadowData = 0;
    m_SeqStop = 0;
}

cObjBase::~cObjBase() {
}

void cObjBase::R0_scenario() {
    switch (m_Rno1) {
    case SCENARIO_NONE: break;
    case SCENARIO_MOTION: R1_motion(); break;
    case SCENARIO_MOTION_TURN: R1_motionTurn(); break;
    case SCENARIO_MOTION_MOVE: R1_motionMove(); break;
    case SCENARIO_MOTION_MOVE_ROT: R1_motionMoveRot(); break;
    case SCENARIO_MOTION_FIX: R1_motionFix(); break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    }
}

void cObjBase::R1_motion() {
    switch (m_Rno2) {
    case 0:
        setMotionInfo(this, (u32)m_pMotionData, (u32)m_pSeq, (u32)m_MotionBlend, m_SeqSpeed, m_MotionFrame, m_MotionMode);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        break;
    case 2:
        moveMotion(this);
        break;
    }
}

void cObjBase::R1_motionTurn() {
    switch (m_Rno2) {
    case 0:
        setMotionInfo(this, (u32)m_pMotionData, (u32)m_pSeq, (u32)m_MotionBlend, m_SeqSpeed, m_MotionFrame, m_MotionMode);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        turnTo(m_ScenarioPos, m_ScenarioTurn);
        addNullSpeed(1.0f);
        break;
    case 2:
        moveMotion(this);
        turnTo(m_ScenarioPos, m_ScenarioTurn);
        addNullSpeed(1.0f);
        break;
    }
}

void cObjBase::R1_motionMove() {
    switch (m_Rno2) {
    case 0:
        setMotionInfo(this, (u32)m_pMotionData, (u32)m_pSeq, (u32)m_MotionBlend, m_SeqSpeed, m_MotionFrame, m_MotionMode);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed(1.0f);
        break;
    case 2:
        moveMotion(this);
        addNullSpeed(1.0f);
        break;
    }
}

void cObjBase::R1_motionMoveRot() {
    switch (m_Rno2) {
    case 0:
        setMotionInfo(this, (u32)m_pMotionData, (u32)m_pSeq, (u32)m_MotionBlend, m_SeqSpeed, m_MotionFrame, m_MotionMode);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cObjBase::R1_motionFix() {
    switch (m_Rno2) {
    case 0:
        setMotionInfo(this, (u32)m_pMotionData, (u32)m_pSeq, (u32)m_MotionBlend, m_SeqSpeed, m_MotionFrame, m_MotionMode);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        m_MotionRot.GetEulerXYZ(m_Rot);
        VecCopy(*m_pPos, m_MotionPos);
        break;
    case 2:
        moveMotion(this);
        m_MotionRot.GetEulerXYZ(m_Rot);
        VecCopy(*m_pPos, m_MotionPos);
        break;
    }
}

void cObjBase::KageInit(GP_KAGE_WORK *pWork, _COBJBASE_SHADOWDATA *data) {
    m_pShadowData = data;
    m_pKageWork = pWork;
    for (int i = 0; i < GP_KAGE_WORK::FRAME_NUM; i++) {
        Gp_init_kage(&m_pKageWork[i]);
    }
}

static inline cVec lerp(const cVec &a, const cVec &b, f32 rate) { return a + (b - a) * rate; }

void cObjBase::KageDraw() {
    if (stopCk(cSys::NOSTOP2_SHADOW)) {
        return;
    }
    if (m_BaseFlag < 0 || (m_ModelFlag & MODEL_NO_CLIP_OUT) || m_Color.w <= 0.3f || m_pShadowData == 0 || m_pKageWork == 0) {
        return;
    }
    GP_KAGE_WORK *pWork = &m_pKageWork[Sys.m_FrameNo & 1];
    int no = -1;
    int isEnd = 0;
    int num = 0;
    cParts *pParts = 0;
    cVec posOld;
    cVec pos = *m_pPos;
    f32 alpha = 1.0f;
    f32 alphaOld;
    int isHitOld = 1;
    int isHit = 1;
    f32 size = 1.0f;
    f32 sizeOld;
    Quaternion rotOld;
    Quaternion rot(V0001[0], V0001[1], V0001[2], V0001[3]);
    cVec dir = World_light_work.m_ShadowDir.normalize();
    f32 scale = sqrtf(m_Scale.magnitudeSq());
    f32 length = scale * 1.3f;
    int isSimple = !(m_BaseFlag & BASE_SHADOW_PARTS) && (CamWork()->m_Pos - *m_pPos).magnitudeSq() >= 100.0f ? 1 : 0;
    if (!isSimple) {
        GP_KAGE_WORK::QUAD *pQuad = pWork->quad;
        for (int i = 0; i < GP_KAGE_WORK::QUAD_NUM; i++, pQuad++) {
            if (num <= 0) {
                no++;
                isHitOld = isHit;
                num = m_pShadowData[no].m_Num;
                posOld = pos;
                rotOld = rot;
                alphaOld = alpha;
                sizeOld = size;
                if (m_pShadowData[no].m_PartsNo == _COBJBASE_SHADOWDATA::PARTS_END) {
                    isEnd = 1;
                } else {
                    cParts *quadPos = getParts(m_pShadowData[no].m_PartsNo);
                    pParts = quadPos;
                }
                if (pParts == 0) {
                    isEnd = 1;
                }
                cVec start;
                if (pParts) {
                    start = cVec(pParts->m_Mtx.m[3][0], pParts->m_Mtx.m[3][1], pParts->m_Mtx.m[3][2]);
                    pos = start + dir * length;
                }
                cVec normal;
                if (bitCk(Sys.m_StopFlag, 12) || (!isEnd && ChkLine(start, pos, &pos, &normal, AK_HIT_INFO::KIND_FLOOR, 0, 0, 0, 0, 0, 0, 0, true))) {
                    if (bitCk(Sys.m_StopFlag, 12)) {
                        cVec up(*(const cVec *)V0101);
                        LinePlane(start, pos, up, *m_pPos, &pos);
                    }
                    isHit = 1;
                    cVec up(*(const cVec *)V0101);
                    rot.SetVectorRotation(up, normal);
                    f32 rate = limit2(1.0f - (start.y - pos.y) / length, 0.0f, 1.0f);
                    alpha = m_pShadowData[no].m_Alpha * rate * World_light_work.m_ShadowColor.x * m_Color.w;
                    pos.y += 0.02f;
                    size = m_pShadowData[no].m_Size * scale;
                } else {
                    isHit = 0;
                }
            }
            num--;
            if (!isEnd && isHit == 1 && isHitOld == isHit) {
                f32 rate = (f32)num / m_pShadowData[no].m_Num;
                Quaternion quadRot;
                quadRot.Interpolate(rot, rotOld, rate);
                f32 quadAlpha = alpha + (alphaOld - alpha) * rate;
                quadAlpha = limit2(quadAlpha, 0.0f, 128.0f);
                cVec quadPos = lerp(pos, posOld, rate);
                setKageQuad(pQuad, quadPos, quadRot, (u8)quadAlpha, (size + (sizeOld - size) * rate) * 0.5f);
            } else {
                clearKageQuad(pQuad);
            }
        }
    } else {
        cVec hit;
        int i = 0;
        GP_KAGE_WORK::QUAD *pQuad = m_pKageWork[Sys.m_FrameNo & 1].quad;
        if (ChkLine(*m_pPos, *m_pPos + cVec(0.0f, -length, 0.0f), &hit, &m_KageNormal, AK_HIT_INFO::KIND_FLOOR, 0, 0, 0, 0, 0, 0, 0, true)) {
            m_KageY = hit.y;
            f32 rate = limit2(1.0f - (hit.y - m_pPos->y) / length, 0.0f, 1.0f);
            f32 quadAlpha = rate * 128.0f * World_light_work.m_ShadowColor.x * m_Color.w;
            quadAlpha = limit2(quadAlpha, 0.0f, 128.0f);
            rot.SetVectorRotation(cVec(*(const cVec *)V0101), m_KageNormal);
            setKageQuad(pQuad, hit, rot, (u8)quadAlpha, scale * 0.55f);
            pQuad++;
            i++;
        }
        for (; i < GP_KAGE_WORK::QUAD_NUM; i++) {
            clearKageQuad(pQuad);
            pQuad++;
        }
    }
    OtManager.add(OT_TYPE_2, limitInt(m_OtNo + m_OtOffset + 0x34, 1, 0x3FE), pWork);
}

void cObjBase::addNullSpeed(f32 rate) {
    if (!(Sys.m_Flag5e4[0] & cSys::MASK5E4_EVENT)) {
        cVec speed;
        speed.x = m_MotionPosDiff.x * m_Scale.x * rate;
        speed.y = m_MotionPosDiff.y * m_Scale.y * rate;
        speed.z = m_MotionPosDiff.z * m_Scale.z * rate;
        VecRotVec(speed, speed, m_Rot, 0);
        m_pPos->x += speed.x;
        m_pPos->y += speed.y;
        m_pPos->z += speed.z;
    }
}

void cObjBase::addNullSpeed_Rotation(f32 rate) {
    if (!(Sys.m_Flag5e4[0] & cSys::MASK5E4_EVENT)) {
        m_Rot.x += m_MotionRotDiff.x * rate;
        m_Rot.y += m_MotionRotDiff.y * rate;
        m_Rot.z += m_MotionRotDiff.z * rate;
        Adjust_theta_vec(m_Rot);
    }
}

void cObjBase::addNullSpeedDir(f32 angY, f32 rate) {
    if (!(Sys.m_Flag5e4[0] & cSys::MASK5E4_EVENT)) {
        cVec speed;
        speed.x = m_MotionPosDiff.x * m_Scale.x * rate;
        speed.y = m_MotionPosDiff.y * m_Scale.y * rate;
        speed.z = m_MotionPosDiff.z * m_Scale.z * rate;
        VecRotVec(speed, speed, cVec(0.0f, angY, 0.0f), 4);
        m_pPos->x += speed.x;
        m_pPos->y += speed.y;
        m_pPos->z += speed.z;
    }
}

void cObjBase::SetSeqEffect() {
    tagEFF_PARAM param;
    param.m_SizeRate = m_Scale.y;
    for (u32 i = 0; i < m_SeqEffNum; i++) {
        if ((m_SeqEff[i].m_Flag & OBJ_SEQ_EFFECT::FLAG_4) && m_MotionEndCnt) {
            continue;
        }
        eEffDataType type = (eEffDataType)m_SeqEff[i].m_DataType;
        eEffId id = (eEffId)m_SeqEff[i].m_Id;
        int parts = m_SeqEff[i].m_PartsNo;
        int no = m_SeqEff[i].m_No;
        if (m_SeqEff[i].m_Flag & OBJ_SEQ_EFFECT::FLAG_KILL) {
            KillEffect((m_SeqEff[i].m_Flag & OBJ_SEQ_EFFECT::FLAG_PARENT) ? this : 0, no, eEspEraseMode_Both);
        } else {
            cObj *pParent = (m_SeqEff[i].m_Flag & OBJ_SEQ_EFFECT::FLAG_PARENT) ? this : 0;
            if (parts == 0xFF) {
                if (m_SeqEff[i].m_Flag & OBJ_SEQ_EFFECT::FLAG_POS) {
                    SetEffectPos(type, id, 0, *m_pPos, 1.0f, -1);
                } else if (m_MotionMode & MOTION_MIRROR) {
                    param.m_Flag |= tagEFF_PARAM::FLAG_MIRROR;
                    SetEffect(type, id, pParent, &param, no, pParent);
                } else {
                    SetEffect(type, id, pParent, &param, no, pParent);
                }
            } else {
                SetEffectParts(type, id, pParent, parts, 0.0f, 0.0f, 0.0f, 1.0f, no);
            }
        }
    }
}

/* Finds the picture and the shape of an object in its file. GUESS: nothing calls this function, all that is left of it in the game are its texts */
int cObjBase::setupFileModel(int no) {
    const SCR_HEADER *pModel = (const SCR_HEADER *)SearchData(m_pData, "MD", no);
    if (!pModel) {
        return 0;
    }
    u32 tex = (u32)SearchData(m_pData, "TM3", no);
    if (!tex) {
        tex = (u32)SearchData(m_pData, "T32", no);
    }
    return setupModel(pModel, tex, false, false);
}
