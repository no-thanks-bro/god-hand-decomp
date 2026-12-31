#include <new>
#include "cObjBase.h"
#include "bit.h"
#include "capVu0.h"
#include "cCamera.h"
#include "cCollisionScroll.h"
#include "cOtManager.h"
#include "cParts.h"
#include "espSys.h"
#include "include_asm.h"
#include "math.h"
#include "motion.h"
#include "mtx.h"
#include "obb.h"
#include "range.h"
#include "string.h"
#include "Sys.h"
#include "worldLight.h"

cObjBase::cObjBase() {
    m_pClassName = "cObjBase";
    memset(&field_0x4a8, 0, sizeof(field_0x4a8));
    field_0x4a0 = -1;
    field_0x4b4 = 0;
    field_0x4b0 = 0;
    field_0x4a4 = 0;
    m_pShadowData = 0;
    field_0x420 = 0;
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
        setMotionInfo(this, (u32)field_0x428, (u32)field_0x42c, (u32)field_0x438, field_0x440, field_0x430, field_0x434);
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
        setMotionInfo(this, (u32)field_0x428, (u32)field_0x42c, (u32)field_0x438, field_0x440, field_0x430, field_0x434);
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
        setMotionInfo(this, (u32)field_0x428, (u32)field_0x42c, (u32)field_0x438, field_0x440, field_0x430, field_0x434);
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
        setMotionInfo(this, (u32)field_0x428, (u32)field_0x42c, (u32)field_0x438, field_0x440, field_0x430, field_0x434);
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
        setMotionInfo(this, (u32)field_0x428, (u32)field_0x42c, (u32)field_0x438, field_0x440, field_0x430, field_0x434);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        field_0x340.GetEulerXYZ(m_Rot);
        VecCopy(*m_pPos, field_0x310);
        break;
    case 2:
        moveMotion(this);
        field_0x340.GetEulerXYZ(m_Rot);
        VecCopy(*m_pPos, field_0x310);
        break;
    }
}

void cObjBase::KageInit(GP_KAGE_WORK *work, _COBJBASE_SHADOWDATA *data) {
    m_pShadowData = data;
    m_pKageWork = work;
    for (int i = 0; i < 2; i++) {
        Gp_init_kage(&m_pKageWork[i]);
    }
}

/* From here the light falls on the shadow of a man; nothing sets it. GUESS: the name */
extern cVec KageDir;

static inline cVec lerp(const cVec &a, const cVec &b, f32 rate) { return a + (b - a) * rate; }

void cObjBase::KageDraw() {
    if (stopCk(9)) {
        return;
    }
    if (field_0x4a8 < 0 || (m_ModelFlag & MODEL_NO_CLIP_OUT) || m_Color.w <= 0.3f || m_pShadowData == 0 || m_pKageWork == 0) {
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
    cVec dir = KageDir.normalize();
    f32 scale = sqrtf(m_Scale.magnitudeSq());
    f32 length = scale * 1.3f;
    int isSimple = !(field_0x4a8 & 0x20000000) && (CamWork()->m_Pos - *m_pPos).magnitudeSq() >= 100.0f ? 1 : 0;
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
                    cParts *p = getParts(m_pShadowData[no].m_PartsNo);
                    pParts = p;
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
                if (bitCk(Sys.m_StopFlag, 12) || (!isEnd && ChkLine(start, pos, &pos, &normal, 2, 0, 0, 0, 0, 0, 0, 0, true))) {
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
                Quaternion r;
                r.Interpolate(rot, rotOld, rate);
                f32 a = alpha + (alphaOld - alpha) * rate;
                a = limit2(a, 0.0f, 128.0f);
                cVec p = lerp(pos, posOld, rate);
                setKageQuad(pQuad, p, r, (u8)a, (size + (sizeOld - size) * rate) * 0.5f);
            } else {
                clearKageQuad(pQuad);
            }
        }
    } else {
        cVec hit;
        int i = 0;
        GP_KAGE_WORK::QUAD *pQuad = m_pKageWork[Sys.m_FrameNo & 1].quad;
        if (ChkLine(*m_pPos, *m_pPos + cVec(0.0f, -length, 0.0f), &hit, &field_0x460, 2, 0, 0, 0, 0, 0, 0, 0, true)) {
            field_0x470 = hit.y;
            f32 rate = limit2(1.0f - (hit.y - m_pPos->y) / length, 0.0f, 1.0f);
            f32 a = rate * 128.0f * World_light_work.m_ShadowColor.x * m_Color.w;
            a = limit2(a, 0.0f, 128.0f);
            rot.SetVectorRotation(cVec(*(const cVec *)V0101), field_0x460);
            setKageQuad(pQuad, hit, rot, (u8)a, scale * 0.55f);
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
    if (!(Sys.m_Flag5e4[0] & 0x20000000)) {
        cVec speed;
        speed.x = field_0x330.x * m_Scale.x * rate;
        speed.y = field_0x330.y * m_Scale.y * rate;
        speed.z = field_0x330.z * m_Scale.z * rate;
        VecRotVec(speed, speed, m_Rot, 0);
        m_pPos->x += speed.x;
        m_pPos->y += speed.y;
        m_pPos->z += speed.z;
    }
}

void cObjBase::addNullSpeed_Rotation(f32 rate) {
    if (!(Sys.m_Flag5e4[0] & 0x20000000)) {
        m_Rot.x += field_0x360.x * rate;
        m_Rot.y += field_0x360.y * rate;
        m_Rot.z += field_0x360.z * rate;
        Adjust_theta_vec(m_Rot);
    }
}

void cObjBase::addNullSpeedDir(f32 angY, f32 rate) {
    if (!(Sys.m_Flag5e4[0] & 0x20000000)) {
        cVec speed;
        speed.x = field_0x330.x * m_Scale.x * rate;
        speed.y = field_0x330.y * m_Scale.y * rate;
        speed.z = field_0x330.z * m_Scale.z * rate;
        VecRotVec(speed, speed, cVec(0.0f, angY, 0.0f), 4);
        m_pPos->x += speed.x;
        m_pPos->y += speed.y;
        m_pPos->z += speed.z;
    }
}

void cObjBase::SetSeqEffect() {
    tagEFF_PARAM param;
    param.field_0x40 = m_Scale.y;
    for (u32 i = 0; i < field_0x3ae; i++) {
        if ((m_SeqEff[i].m_Flag & OBJ_SEQ_EFFECT::FLAG_4) && field_0x436) {
            continue;
        }
        eEffDataType type = (eEffDataType)m_SeqEff[i].m_DataType;
        eEffId id = (eEffId)m_SeqEff[i].m_Id;
        int parts = m_SeqEff[i].m_PartsNo;
        int no = m_SeqEff[i].m_No;
        if (m_SeqEff[i].m_Flag & OBJ_SEQ_EFFECT::FLAG_KILL) {
            KillEffect((m_SeqEff[i].m_Flag & OBJ_SEQ_EFFECT::FLAG_PARENT) ? this : 0, no, eEspEraseMode_2);
        } else {
            cObj *pParent = (m_SeqEff[i].m_Flag & OBJ_SEQ_EFFECT::FLAG_PARENT) ? this : 0;
            if (parts == 0xFF) {
                if (m_SeqEff[i].m_Flag & OBJ_SEQ_EFFECT::FLAG_POS) {
                    SetEffectPos(type, id, 0, *m_pPos, 1.0f, -1);
                } else if (field_0x434 & 2) {
                    param.m_Flag |= tagEFF_PARAM::FLAG_LINKED_PARTS;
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

INCLUDE_DATA
