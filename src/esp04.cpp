#include <new>
#include "esp04.h"
#include "capVu0.h"
#include "cCollisionScroll.h"
#include "dbEffErr.h"
#include "dbObj.h"
#include "espSys.h"
#include "fpu.h"
#include "libgraph.h"
#include "math.h"

/* GUESS: the name; both vectors are copied */
static inline f32 dot(cVec a, cVec b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

esp04::~esp04() {
    if (m_pModel) {
        ReleaseObj(m_pModel);
    }
}

int esp04::createModel() {
    const SCR_HEADER *pModel;
    u32 texture;

    if (!EspModel.getModel(m_ModelNo, &pModel, &texture)) {
        printEffErr(this, "esp04: model[%d] data not found.", m_ModelNo);
        return 0;
    }
    m_pModel = (cObjTestSet *)CreateObj(OBJ_ID_EF, OBJ_ID_NONE);
    if (!m_pModel) {
        printEffErr(this, "esp04: model create failed.");
        return 0;
    }
    if (!m_pModel->Initialize()) {
        printEffErr(this, "esp04: model initial failed.");
        ReleaseObj(m_pModel);
        return 0;
    }
    if (!m_pModel->setupModel(pModel, texture, false, false)) {
        printEffErr(this, "esp04: model setup failed.");
        ReleaseObj(m_pModel);
        return 0;
    }
    return 1;
}

int esp04::setup(tagEFF_PARAM *pParam) {
    m_ParamScale = pParam->m_SizeRate;
    m_ModelNo = m_pEst->m_Tim2No;
    m_Type = m_pEst->m_ParamI[0];
    m_HitType = m_pEst->m_ParamI[1];
    m_IsOff = m_pEst->m_ParamI[2];
    if (m_Type >= TYPE_NUM) {
        return 0;
    }
    if (m_HitType >= HIT_TYPE_NUM) {
        return 0;
    }
    if (m_IsOff) {
        return 0;
    }
    m_Bounce.set(m_pEst->m_ParamF[0], m_pEst->m_ParamF[1], 0.0f, 1.0f);
    m_Bounce *= 0.1f;
    m_GroundEffType = m_pEst->m_ParamB[0];
    m_GroundEffNo = m_pEst->m_ParamB[1];
    m_WallEffType = m_pEst->m_ParamB[2];
    m_WallEffNo = m_pEst->m_ParamB[3];
    m_LieFrame = m_pEst->m_ParamB[4];
    m_GroundGroup = m_pEst->m_ParamB[5];
    m_WallGroup = m_pEst->m_ParamB[6];
    if (m_GroundEffType != -1) {
        EST_FILE *pEst = EspSys.getEst(m_GroundEffType, m_GroundEffNo + 1);
        if (!pEst) {
            printEffErr(this, "esp04:GND EFF_NO[%d:%d] invalid ", m_GroundEffType, m_GroundEffNo);
            return 0;
        }
        if (pEst->m_Magic != EST_MAGIC) {
            printEffErr(this, "esp04:GND EFF_NO[%d:%d] invalid EST data(old version?)", m_GroundEffType, m_GroundEffNo);
            return 0;
        }
    } else if (!m_GroundGroup) {
        printEffErr(this, "esp04:[C5] is invalid( C5:%d )", m_GroundGroup);
        return 0;
    }
    if (m_WallEffType != -1) {
        EST_FILE *pEst = EspSys.getEst(m_WallEffType, m_WallEffNo + 1);
        if (!pEst) {
            printEffErr(this, "esp04:WALL EFF_NO[%d:%d] invalid ", m_WallEffType, m_WallEffNo);
            return 0;
        }
        if (pEst->m_Magic != EST_MAGIC) {
            printEffErr(this, "esp04:WALL EFF_NO[%d:%d] invalid EST data(old version?)", m_WallEffType, m_WallEffNo);
            return 0;
        }
    } else if (!m_WallGroup) {
        printEffErr(this, "esp04:[C6] is invalid( C6:%d )", m_WallGroup);
        return 0;
    }
    if (m_PatNum <= 0 && m_pEst->m_ColorType == COLOR_TYPE_KEY) {
        m_PatNum = 0xFF;
        m_State |= STATE_VANISH;
    }
    if (m_LieFrame) {
        m_State |= STATE_VANISH;
    }
    if (!createModel()) {
        return 0;
    }
    if (!m_pModel) {
        return 0;
    }
    m_Flag &= ~FLAG_KEEP_ROT;
    *m_pModel->m_pPos = getWorldTranslation();
    cVec scale = getLocalScale();
    scale.z = scale.x;
    setLocalScale(scale);
    m_pModel->m_Scale = scale;
    m_pModel->m_Rot = getWorldRotation();
    m_pModel->m_Color.x = m_Color.r;
    m_pModel->m_Color.y = m_Color.g;
    m_pModel->m_Color.z = m_Color.b;
    m_pModel->m_Color.w = m_Color.a;
    if (m_Flag & FLAG_NO_DEPTH_WRITE) {
        m_pModel->setTestReg(SCE_GS_SET_TEST(1, SCE_GS_ALPHA_NEVER, 1, 1, 0, 0, 1, SCE_GS_ZGEQUAL));
    }
    m_pModel->m_TransFlag |= cModel::TRANS_LIGHT;
    m_pModel->Move();
    return 1;
}

void esp04::update() {
    espBase::update();
    if (!(m_State & STATE_LIES)) {
        switch (m_Type) {
        case TYPE_FLAT:
            checkGroundOnce();
            break;
        case TYPE_GROUND:
            checkGround();
            break;
        case TYPE_WALL:
            checkWall();
            break;
        default:
            kill();
            return;
        }
    } else if (m_State & STATE_VANISH) {
        if (m_LieFrame) {
            m_VanishFrame = m_LieFrame;
        } else {
            m_VanishFrame = 30;
        }
        m_State &= ~STATE_VANISH;
    }
    if (m_pModel && isEspUsed(this)) {
        *m_pModel->m_pPos = getWorldTranslation();
        cVec scale = getLocalScale();
        scale.z = scale.x;
        setLocalScale(scale);
        m_pModel->m_Rot = getWorldRotation();
        m_pModel->m_Scale = scale;
        m_pModel->m_Color.x = m_Color.r;
        m_pModel->m_Color.y = m_Color.g;
        m_pModel->m_Color.z = m_Color.b;
        m_pModel->m_Color.w = m_Color.a;
        m_pModel->m_Color.w *= getFadeRate();
    } else {
        m_pModel->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
}

void esp04::Trans() {
    if (m_pObj) {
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

void esp04::hitGround(f32 height) {
    cVec pos;
    cVec scale;
    pos = getWorldTranslation();
    scale = getLocalScale();
    f32 half = scale.y * 0.5f;
    if (pos.y - half < height) {
        pos.y = height + half;
        if (m_HitType == HIT_TYPE_EFFECT_END || m_HitType == HIT_TYPE_EFFECT_BOUNCE) {
            tagEFF_PARAM param;
            cVec rot;
            cVec place;
            if (m_Speed[0] == 0.0f && m_Speed[2] == 0.0f) {
                rot.x = rot.y = rot.z = 0.0f;
            } else {
                rot.x = rot.z = 0.0f;
                rot.y = capVu0Atan2(m_Speed[0], m_Speed[2]);
            }
            place = pos;
            place.y = height + 0.65f;
            param.m_Trans = place;
            param.m_Rot = rot;
            if (m_GroundEffType != -1) {
                SetEffect((eEffDataType)m_GroundEffType, (eEffId)(m_GroundEffNo + 1), 0, &param, -1, EFF_OWNER_SAME);
            } else {
                param.m_Group = m_GroundGroup;
                SetEffect((eEffDataType)m_DataType, (eEffId)m_EffId, 0, &param, -1, EFF_OWNER_SAME);
            }
            if (m_HitType != HIT_TYPE_EFFECT_BOUNCE) {
                kill();
                return;
            }
        }
        if (m_HitType == HIT_TYPE_END) {
            kill();
            return;
        }
        m_Speed[0] *= m_Bounce.x;
        m_Speed[1] *= -m_Bounce.y;
        m_Speed[2] *= m_Bounce.x;
        cVec speed(m_Speed[0], m_Speed[1], m_Speed[2]);
        if (sqrtf(speed.magnitudeSq()) < 0.1f) {
            m_State |= STATE_LIES;
            m_Speed[0] = m_Speed[1] = m_Speed[2] = 0.0f;
            m_Accel[0] = m_Accel[1] = m_Accel[2] = 0.0f;
            m_RotSpeed[0] = m_RotSpeed[1] = m_RotSpeed[2] = 0.0f;
        }
    }
    setWorldTranslation(pos);
}

void esp04::checkGroundOnce() {
    if (!(m_State & STATE_GROUND)) {
        cVec pos = getWorldTranslation();
        cVec from = pos;
        cVec to = pos;
        cVec ground;
        cVec normal;
        from.y += 1.0f;
        to.y -= 11.0f;
        if (ChkLine(from, to, &ground, &normal, AK_HIT_INFO::KIND_FLOOR, 0, 0, 0, 0, 0, 0, 0, true)) {
            m_GroundY = ground.y;
            m_State |= STATE_GROUND;
        }
    }
    if (m_State & STATE_GROUND) {
        hitGround(m_GroundY);
    }
}

void esp04::checkGround() {
    cVec pos = getWorldTranslation();
    cVec from = pos;
    cVec to = pos;
    cVec ground;
    cVec normal;
    from.y += 1.0f;
    to.y -= 11.0f;
    if (ChkLine(from, to, &ground, &normal, AK_HIT_INFO::KIND_FLOOR, 0, 0, 0, 0, 0, 0, 0, true)) {
        hitGround(ground.y);
    }
}

void esp04::checkWall() {
    cVec next;
    cVec hit;
    cVec from;
    cVec normal;
    cVec pos = getWorldTranslation();
    cVec speed(m_Speed[0], m_Speed[1], m_Speed[2]);
    from = pos - speed;
    if (pos == from) {
        return;
    }
    if (!ChkLine(from, pos, &hit, &normal,
                 AK_HIT_INFO::KIND_WALL | AK_HIT_INFO::KIND_FLOOR, AK_HIT_INFO::FLAG_FLY | AK_HIT_INFO::FLAG_CLIMB, 0, 0, 0, 0, 0, 0, true)) {
        return;
    }
    hit += normal * 0.1f;
    setWorldTranslation(hit);
    if (m_HitType == HIT_TYPE_EFFECT_END || m_HitType == HIT_TYPE_EFFECT_BOUNCE) {
        tagEFF_PARAM param;
        cVec rot;
        if (m_Speed[0] == 0.0f && m_Speed[2] == 0.0f) {
            rot.x = rot.y = rot.z = 0.0f;
        } else {
            rot.x = rot.z = 0.0f;
            rot.y = capVu0Atan2(m_Speed[0], m_Speed[2]);
        }
        cVec place = getWorldTranslation();
        param.m_Trans = place;
        param.m_Rot = rot;
        if (normal.y > 0.98f) {
            if (m_GroundEffType != -1) {
                SetEffect((eEffDataType)m_GroundEffType, (eEffId)(m_GroundEffNo + 1), 0, &param, -1, EFF_OWNER_SAME);
            } else {
                param.m_Group = m_GroundGroup;
                SetEffect((eEffDataType)m_DataType, (eEffId)m_EffId, 0, &param, -1, EFF_OWNER_SAME);
            }
        } else {
            if (m_WallEffType != -1) {
                SetEffect((eEffDataType)m_WallEffType, (eEffId)(m_WallEffNo + 1), 0, &param, -1, EFF_OWNER_SAME);
            } else {
                param.m_Group = m_WallGroup;
                SetEffect((eEffDataType)m_DataType, (eEffId)m_EffId, 0, &param, -1, EFF_OWNER_SAME);
            }
        }
        if (m_HitType != HIT_TYPE_EFFECT_BOUNCE) {
            kill();
            return;
        }
    }
    if (m_HitType == HIT_TYPE_END) {
        kill();
        return;
    }
    f32 lengthSq = m_Speed[0] * m_Speed[0] + m_Speed[1] * m_Speed[1] + m_Speed[2] * m_Speed[2];
    speed.set(m_Speed[0], m_Speed[1], m_Speed[2]);
    cVec dir(m_Speed[0], m_Speed[1], m_Speed[2]);
    f32 length = fpuSqrt(lengthSq);
    dir *= -1.0f;
    f32 rate = dot(normal, dir);
    next = normal * (rate * 2.0f) + speed;
    length *= m_Bounce.y;
    dir = next * length;
    cVec rotSpeed(m_RotSpeed[0], m_RotSpeed[1], m_RotSpeed[2]);
    rotSpeed *= -0.8f;
    if (sqrtf(dir.magnitudeSq()) < 0.05f) {
        m_State |= STATE_LIES;
        m_Speed[0] = m_Speed[1] = m_Speed[2] = 0.0f;
        m_Accel[0] = m_Accel[1] = m_Accel[2] = 0.0f;
        m_RotSpeed[0] = m_RotSpeed[1] = m_RotSpeed[2] = 0.0f;
    } else {
        m_Speed[0] = dir.x;
        m_Speed[1] = dir.y;
        m_Speed[2] = dir.z;
        m_RotSpeed[0] = rotSpeed.x;
        m_RotSpeed[1] = rotSpeed.y;
        m_RotSpeed[2] = rotSpeed.z;
    }
}
