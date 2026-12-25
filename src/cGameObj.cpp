#include "cGameObj.h"
#include "PathFinding.h"
#include "Sys.h"
#include "cCamManager.h"
#include "cPlBase.h"
#include "fpu.h"
#include "include_asm.h"

/* the effects that a motion starts by itself, behind the head of its file */
struct SEQ_EFFECT {
    int m_No;          /* 0x0: -1 = none */
    u8 field_0x4[0x6]; /* 0x4 */
    u8 m_Flag;         /* 0xA: 2: ends in another way */
    u8 field_0xb;      /* 0xB */
};
struct SEQ_DATA_HEADER_1 {
    u8 field_0x00[0x14]; /* 0x00 */
    u16 m_EffectOfs;     /* 0x14: from the start of the file */
    u16 m_EffectNum;     /* 0x16 */
};

f32 Turn_dest(const f32 *pos, f32 angY, const f32 *tgt, f32 speed);
int setMotionInfo(cObjBase *obj, u32 no, u32 blend, u32 flag, f32 speed, f32 frame, u16 mode);

inline u32 maskTest(u32 flag, u32 mask) { return flag & mask; }

cGameObj::cGameObj()
    : m_RoutePos(0.0f, 0.0f, 0.0f) {
    m_pClassName = "cGameObj";
    m_MotionSpeed = 1.0f;
    m_RoutePointNo[0] = PathFinding::NO_POINT;
    field_0x531 = -1;
    m_RouteLength = 0.0f;
    m_SaveName = 0;
    m_ScrName = 0;
    m_GameObjFlag = 0;
}

cGameObj::~cGameObj() {
}

int cGameObj::Initialize() {
    m_RoutePos.set(0.0f, 0.0f, 0.0f);
    m_MotionEffNo = -1;
    m_MotionEffErase = 2;
    m_MotionSpeed = 1.0f;
    field_0x3a8 = 1.0f;
    m_GameObjFlag = 0;
    initHp(0);
    m_MutekiTime = 0.0f;
    field_0x254 |= 0x8000000;
    return 1;
}

bool cGameObj::isClip() const {
    if (bitTest(m_GameObjFlag, GAMEOBJ_CLIP_0) || bitTest(m_GameObjFlag, GAMEOBJ_CLIP_1)) {
        return true;
    }
    if (cModel::isClip()) {
        return true;
    }
    return false;
}

void cGameObj::SetTgtTurn(const cVec &tgt, f32 speed) {
    m_Rot.y = Adjust_theta(m_Rot.y + Turn_dest(*m_pPos, m_Rot.y, tgt, speed * Sys.m_FrameStep));
}

INCLUDE_ASM(searchRoute__8cGameObjRC4cVec);

u8 cGameObj::getRoutePos(cVec &pos) {
    pos = m_RoutePos;
    return m_RouteDirect;
}

INCLUDE_ASM(searchNearPoint__FRC4cVeci);

INCLUDE_ASM(searchNearLine__FRC4cVeci);

void KillMotionEffect(cGameObj *obj) {
    SEQ_DATA_HEADER_1 *seq = obj->field_0x42c;
    if (seq) {
        SEQ_EFFECT *effect = (SEQ_EFFECT *)((u8 *)seq + seq->m_EffectOfs);
        for (u32 i = 0; i < seq->m_EffectNum; i++, effect++) {
            if (effect->m_No != -1) {
                if (effect->m_Flag & 2) {
                    KillEffect(obj, effect->m_No, (eEspEraseMode)2);
                } else {
                    KillEffect(obj, effect->m_No, eEspEraseMode_0);
                }
            }
        }
    }
    if (obj->m_MotionEffNo != -1) {
        KillEffect(obj, obj->m_MotionEffNo, (eEspEraseMode)obj->m_MotionEffErase);
    }
    obj->m_MotionEffNo = -1;
    obj->m_MotionEffErase = 2;
}

void SetMotion(cGameObj *obj, u32 no, u32 blend, u32 flag, f32 frame, u16 mode, u16 keepEffect) {
    if (!keepEffect) {
        KillMotionEffect(obj);
    }
    setMotionInfo(obj, no, blend, flag, obj->m_MotionSpeed, frame, mode);
}

void SetMotionEffect(cGameObj *obj, eEffDataType type, eEffId id, int no, eEspEraseMode erase, cObj *parent) {
    tagEFF_PARAM param;
    obj->m_MotionEffNo = no;
    obj->m_MotionEffErase = erase;
    if (!parent) {
        if (obj && (obj->field_0x434 & 2)) {
            param.m_Flag |= 0x80;
            param.field_0x40 = obj->m_Scale.y;
        }
        SetEffect(type, id, obj, &param, no, obj);
    } else {
        if (obj) {
            param.field_0x40 = obj->m_Scale.y;
        }
        SetEffect(type, id, parent, &param, no, obj);
    }
}

void KillMotionEffectSub(cGameObj *obj) {
    SEQ_DATA_HEADER_1 *seq = obj->field_0x42c;
    if (seq) {
        SEQ_EFFECT *effect = (SEQ_EFFECT *)((u8 *)seq + seq->m_EffectOfs);
        for (u32 i = 0; i < seq->m_EffectNum; i++, effect++) {
            if (effect->m_No != -1) {
                if (effect->m_Flag & 2) {
                    KillEffect(obj, effect->m_No, (eEspEraseMode)2);
                } else {
                    KillEffect(obj, effect->m_No, eEspEraseMode_0);
                }
            }
        }
    }
    if (obj->m_MotionEffNo != -1) {
        KillEffect(obj, obj->m_MotionEffNo, (eEspEraseMode)obj->m_MotionEffErase);
    }
    obj->m_MotionEffNo = -1;
    obj->m_MotionEffErase = 2;
}

void cGameObj::fadeNearCamera(const cVec *pPos) {
    if (maskTest(Sys.m_Flag5e4[0], 0x20000000) || maskTest(Sys.m_Flag5e4[0], 0x40000000) || flagTest(Sys.m_Flag5e4[0], 6)) {
        m_Color.w = 1.0f;
        m_ModelFlag &= ~MODEL_FADE;
        return;
    }
    cCamera *camera = &CamManager.m_PlCamera;
    cPlBase *player = Getplayer();
    cVec camPos;
    if (!CamWork()) {
        return;
    }
    if (!pPos) {
        pPos = m_pPos;
    }
    camPos = CamWork()->m_Pos;
    f32 playerDist = fpuSqrt((camPos.x - player->m_pPos->x) * (camPos.x - player->m_pPos->x) + (camPos.z - player->m_pPos->z) * (camPos.z - player->m_pPos->z));
    f32 dist = fpuSqrt((camPos.x - pPos->x) * (camPos.x - pPos->x) + (camPos.z - pPos->z) * (camPos.z - pPos->z));
    f32 rate = dist - 2.0f;
    rate *= rate * rate;
    if (isIdInRange(m_Id, 0x200, 0x300)) {
        if (camPos.y > pPos->y + 1.7f) {
            rate = 1.0f;
        }
        if (CamWork() != camera) {
            rate = 1.0f;
        }
    }
    if (playerDist <= dist || rate >= 1.0f) {
        m_Color.w = 1.0f;
        m_ModelFlag &= ~MODEL_FADE;
    } else if (rate < 0.15f) {
        m_Color.w = 0.0f;
        m_ModelFlag &= ~MODEL_FADE;
    } else {
        m_Color.w = rate;
        m_ModelFlag |= MODEL_FADE;
    }
}

INCLUDE_ASM(__push_heap__H4ZP10NEAR_POINTZiZ10NEAR_POINTZ15NEAR_POINT_LESS_X01X11X11X21X31_v);

INCLUDE_ASM(__adjust_heap__H4ZP10NEAR_POINTZiZ10NEAR_POINTZ15NEAR_POINT_LESS_X01X11X11X21X31_v);

INCLUDE_ASM(__make_heap__H4ZP10NEAR_POINTZ15NEAR_POINT_LESSZ10NEAR_POINTZi_X01X01X11PX21PX31_v);

INCLUDE_ASM(sort_heap__H2ZP10NEAR_POINTZ15NEAR_POINT_LESS_X01X01X11_v);

INCLUDE_ASM(__partial_sort__H3ZP10NEAR_POINTZ10NEAR_POINTZ15NEAR_POINT_LESS_X01X01X01PX11X21_v);

INCLUDE_ASM(__unguarded_partition__H3ZP10NEAR_POINTZ10NEAR_POINTZ15NEAR_POINT_LESS_X01X01X11X21_X01);

INCLUDE_ASM(__introsort_loop__H4ZP10NEAR_POINTZ10NEAR_POINTZiZ15NEAR_POINT_LESS_X01X01PX11X21X31_v);

INCLUDE_ASM(__unguarded_linear_insert__H3ZP10NEAR_POINTZ10NEAR_POINTZ15NEAR_POINT_LESS_X01X11X21_v);

INCLUDE_ASM(__insertion_sort__H2ZP10NEAR_POINTZ15NEAR_POINT_LESS_X01X01X11_v);

INCLUDE_ASM(__unguarded_insertion_sort_aux__H3ZP10NEAR_POINTZ10NEAR_POINTZ15NEAR_POINT_LESS_X01X01PX11X21_v);

INCLUDE_ASM(__final_insertion_sort__H2ZP10NEAR_POINTZ15NEAR_POINT_LESS_X01X01X11_v);
