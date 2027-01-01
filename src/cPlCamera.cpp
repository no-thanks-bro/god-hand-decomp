#include <new>
#include "cPlCamera.h"
#include "bit.h"
#include "cCamera.h"
#include "cCollisionScroll.h"
#include "capVu0.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "fpu.h"
#include "moji.h"
#include "mtx.h"
#include "objId.h"
#include "pl00.h"
#include "range.h"
#include "rnd.h"
#include "Sys.h"
#include "turn.h"

typedef void (cCamera::*CAMERA_FUNC)();

cPlCamera::cPlCamera() {
    m_PlFlag = 0;
    m_Mode = MODE_NORMAL;
    m_ModeOld = MODE_NORMAL;
    m_AddHeight = 0.0f;
    m_AddHeightWall = 0.0f;
}

cPlCamera::~cPlCamera() {
}

void cPlCamera::calc() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_PL_CAMERA) {
        return;
    }
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_CAMERA) {
        return;
    }
    CAMERA_FUNC func[] = { (CAMERA_FUNC)&cPlCamera::moveNormal, (CAMERA_FUNC)&cPlCamera::moveSubjective };
    (this->*func[m_Mode])();
    m_Rot = calcRotation(m_Pos, m_Target);
}

void cPlCamera::SetNormalZoomOutMode(SET_PL_CAM_ZOOM_OUT_PARAM *param, bool keep) {
    if (param) {
        m_Normal.m_pObj = param->m_pObj;
        m_Normal.m_Offset = param->m_Offset;
        m_Normal.m_Rot = param->m_Rot;
        m_Normal.m_Dist = param->m_Dist;
    } else if (Sys.m_RoomNo != 0x104) {
        m_Normal.m_pObj = Getplayer();
        m_Normal.m_Offset.x = -0.2f;
        m_Normal.m_Offset.y = 1.06f;
        m_Normal.m_Offset.z = 0.0f;
        m_Normal.m_Rot.x = 0.07f;
        m_Normal.m_Rot.y = 0.0f;
        m_Normal.m_Rot.z = 0.0f;
        m_Normal.m_Dist = 4.0f;
    } else {
        m_Normal.m_pObj = Getplayer();
        m_Normal.m_Offset.x = -0.2f;
        m_Normal.m_Offset.y = 1.16f;
        m_Normal.m_Offset.z = 0.0f;
        m_Normal.m_Rot.x = 0.05f;
        m_Normal.m_Rot.y = 0.0f;
        m_Normal.m_Rot.z = 0.0f;
        m_Normal.m_Dist = 4.0f;
    }
    m_Now = m_Normal;
    m_KindTime = 0;
    m_ModeOld = m_Mode;
    m_Mode = MODE_NORMAL;
    m_PlFlag = 0;
    if (keep) {
        setCamUpdate(1);
    } else {
        setCamUpdate(0);
    }
    m_ParentMtx.setUnit();
}

void cPlCamera::moveNormal() {
    if (((pl00 *)Getplayer())->m_MoveType != 4) {
        calcNormal();
    } else {
        calcFixedAngle();
    }
}

/* none of the flags is set that take an object out of the game. GUESS: the name */
inline bool isInScene(const cObj *pObj) {
    if (!(pObj->m_ModelFlag & 0xE0000000)) {
        return true;
    }
    return false;
}

/* now goes to a new value; rate: how much of the old one stays. GUESS: the name */
inline void blend(f32 &now, f32 to, f32 rate) { now = now * rate + to * (1.0f - rate); }

/* the numbers of the camera behind the player */
static f32 s_CamMargin = 0.3f;
static f32 s_CamSideAngle = 5.0f * (PI / 180.0f);
static f32 s_CamNearDist = 0.3f;
static f32 s_CamFarDist = 2.1f;
static u32 s_CamKind = 0;
inline u32 &CamKind() { return s_CamKind; } /* which row of the tables */
static f32 s_CamKeep = 0.9f;
inline f32 &CamKeep() { return s_CamKeep; }
static f32 s_CamOffset[14][3] = {
    { -0.1f, 1.26f, 0.84f },
    { -0.15f, 1.06f, 0.84f },
    { -0.15f, 1.16f, 0.84f },
    { -0.05f, 0.41f, 0.0f },
    { -0.05f, 0.58f, 0.0f },
    { -0.1f, 1.56f, 0.85f },
    { -0.15f, 1.21f, 0.45f },
    { -0.1f, 1.36f, 0.78f },
    { -0.4f, 1.06f, 0.55f },
    { -0.15f, 0.56f, 0.84f },
    { -0.1f, 1.86f, 0.78f },
    { -0.1f, 1.31f, 0.83f },
    { -0.35f, 1.45f, 0.45f },
    { -0.15f, 1.36f, 0.0f }
};
static f32 s_CamAngle[14][3] = {
    { 0.18f, 0.42f, 0.0f },
    { 0.11f, 0.35f, 0.0f },
    { 0.05f, 0.35f, 0.0f },
    { -0.07f, 0.0f, 0.0f },
    { 0.1f, 0.0f, 0.0f },
    { -0.18f, 0.35f, 0.0f },
    { 0.07f, 0.39f, 0.0f },
    { -0.14f, 0.42f, 0.0f },
    { 0.07f, 0.14f, 0.0f },
    { 0.18f, 0.35f, 0.0f },
    { -0.14f, 0.42f, 0.0f },
    { -0.07f, 0.42f, 0.0f },
    { -0.12f, 0.21f, 0.0f },
    { 0.14f, 0.0f, 0.0f }
};
static f32 s_CamDistance[14] = { 3.08f, 4.38f, 4.38f, 1.5f, 3.2f, 5.31f, 4.5f, 4.5f, 4.0f, 6.0f, 7.0f, 5.0f, 6.0f, 3.0f };
static f32 s_CamNoTurn = 0.0f;
static f32 s_CamNearTurn = 0.21f;

void cPlCamera::calcNormal() {
    pl00 *pl = (pl00 *)Getplayer();
    cMatrix mtx;
    cVec hit;
    if (m_KindOffTime) {
        m_KindOffTime--;
    }
    f32 rate = ((pl00 *)Getplayer())->m_CamRate;
    cVec target;
    MtxInitRotVec(mtx, m_Now.m_pObj->m_Rot, 0);
    mtx.m[3][0] = m_Now.m_pObj->m_pPos->x;
    mtx.m[3][1] = m_Now.m_pObj->m_pPos->y;
    mtx.m[3][2] = m_Now.m_pObj->m_pPos->z;
    sceVu0ApplyMatrix(target, mtx.m, m_Now.m_Offset);
    m_Target.x = m_Target.x * rate + target.x * (1.0f - rate);
    m_Target.y = m_Target.y * rate + (target.y + m_AddHeight) * (1.0f - rate);
    m_Target.z = m_Target.z * rate + target.z * (1.0f - rate);
    cVec front;
    cVec from;
    front.x = 0.0f;
    front.y = 0.0f;
    front.z = 1.0f;
    front *= Getplayer()->m_Mtx;
    f32 height = 0.0f; /* of the player above something */
    front.y = Getplayer()->m_pPos->y + 1.0f;
    from = *Getplayer()->m_pPos;
    from.y += 0.3f;
    if (ChkLine(from, front, &hit, NULL, 1, 0, NULL, 0, NULL, NULL, 0, NULL, true) != 1) {
        from.set(front.x, front.y, front.z);
        from.y = Getplayer()->m_pPos->y - 1.0f;
        if (ChkLine(front, from, &hit, NULL, 7, 0, NULL, 0, NULL, NULL, 0, NULL, true) == 1) {
            height = hit.y - Getplayer()->m_pPos->y;
        }
        height *= -1.5f;
    }
    m_AddHeightWall = m_AddHeightWall * 0.8f + height * 0.2f;
    cVec pos;
    cVec dist;
    cVec rot(m_Now.m_pObj->m_Rot.x + m_Now.m_Rot.x, m_Now.m_pObj->m_Rot.y + m_Now.m_Rot.y, m_Now.m_pObj->m_Rot.z);
    Adjust_theta_vec(rot);
    MtxInitRotVec(mtx, rot, 0);
    mtx.m[3][0] = target.x;
    mtx.m[3][1] = target.y;
    mtx.m[3][2] = target.z;
    dist.set(0.0f, 0.0f, -m_Now.m_Dist);
    sceVu0ApplyMatrix(pos, mtx.m, dist);
    m_Pos.x = m_Pos.x * rate + pos.x * (1.0f - rate);
    m_Pos.y = m_Pos.y * rate + (pos.y + m_AddHeightWall - m_AddHeight * 0.6f) * (1.0f - rate);
    m_Pos.z = m_Pos.z * rate + pos.z * (1.0f - rate);
    m_InterpUp = V0101;
    cVec unused; /* not used */
    cVec dir;
    cVec unused2; /* not used */
    cVec eye(*m_Now.m_pObj->m_pPos);
    eye.y += m_Now.m_Offset.y;
    {
        cVec sub = m_Pos - m_Target;
        dir = sub;
        f32 length = fpuSqrt(sub.x * sub.x + sub.y * sub.y + sub.z * sub.z);
        f32 scale = (length + s_CamMargin) / length;
        dir.x *= scale;
        dir.y *= scale;
        dir.z *= scale;
    }
    /* the points beside the camera; nobody reads them */
    cVec turn;
    cVec side[3];
    cMatrix turnMtx;
    side[0] = m_Target + dir;
    turn.x = 0.0f;
    turn.y = s_CamSideAngle;
    turn.z = 0.0f;
    MtxInitRotVec(turnMtx, turn, 0);
    sceVu0ApplyMatrix(side[1], turnMtx, dir);
    side[1] += m_Target;
    turn.x = 0.0f;
    turn.y = -s_CamSideAngle;
    turn.z = 0.0f;
    MtxInitRotVec(turnMtx, turn, 0);
    sceVu0ApplyMatrix(side[2], turnMtx, dir);
    side[2] += m_Target;
    cVec sideHit[2]; /* not used */
    f32 fov = m_AddHeight * 15.0f + 31.0f;
    /* GUESS: a loop, not an if */
    while (fov > 45.0f) {
        fov = 45.0f;
    }
    if (bitTest(m_PlFlag, PL_FLAG_1)) {
                cVec sub = m_Pos - *Getplayer()->m_pPos;
        f32 length = fpuSqrt(sub.x * sub.x + sub.z * sub.z);
        f32 nearFov = (length - s_CamNearDist) / (s_CamFarDist - s_CamNearDist);
        nearFov = limit2(nearFov, 31.0f, 45.0f);
        if (fov < nearFov) {
            fov = nearFov;
        }
    }
    m_Fov = m_Fov * 0.9f + fov * 0.1f;
    f32 add = 0.0f;
    f32 keep = CamKeep();
    if (((pl00 *)Getplayer())->m_pTarget != NULL && isInScene(((pl00 *)Getplayer())->m_pTarget) == true) {
        if (capVu0MagnitudeSqXZ(*((pl00 *)Getplayer())->m_pTarget->getLockOnPos(), *Getplayer()->m_pPos) < 9.0f) {
            height = ((pl00 *)Getplayer())->m_pTarget->getLockOnPos()->y - Getplayer()->m_pPos->y;
            add = height * 0.5f;
        }
    }
    cParts *pParts = Getplayer()->getParts(0);
    if (pParts) {
        height = pParts->m_pPos->y - 1.5f - Getplayer()->m_pPos->y;
        if (add < height) {
            add = height;
        }
    }
    if (add < 0.0f) {
        add = 0.0f;
    }
    if (add > 3.0f) {
        add = 3.0f;
    }
    m_AddHeight = add;
    if (((pl00 *)Getplayer())->isDodge() || ((pl00 *)Getplayer())->isDamage()) {
        m_KindTime = 0;
        keep = 0.0f;
    }
    if (m_KindOffTime) {
        m_KindTime = 0;
        keep = 0.0f;
    }
    if (pl->m_pTarget != NULL && isInScene(pl->m_pTarget) == true) {
        if (m_KindTime == 0) {
            CamKind() = Rnd() & 1;
        }
        m_KindTime = 15;
        if (pl->m_pNearEm != NULL) {
            if (g_EmManage.searchNearTarget(*pl->m_pPos, pl->m_Rot.y, 8.0f, PI, pl->m_pNearEm, 0, 0)) {
                if (CamKind() == 0) {
                    CamKind() = 1;
                }
            }
        } else {
            CamKind() = 0;
        }
        if (((pl00 *)Getplayer())->isDownAttack()) {
            CamKind() = 1;
        }
        if (((pl00 *)Getplayer())->isDownAttack()) {
            CamKind() = 1;
        }
        if (m_AddHeight > 1.0f) {
            CamKind() = 1;
        }
        cEm00 *em = (cEm00 *)((pl00 *)Getplayer())->m_pTarget;
        if (isIdInRange(em->m_Id, OBJ_ID_EM00, OBJ_ID_OM00)) {
            switch (em->m_EmKind) {
            case OBJ_ID_EM04:
            case OBJ_ID_EM05:
            case OBJ_ID_EM06:
            case OBJ_ID_EM07:
            case OBJ_ID_EM08:
            case OBJ_ID_EM09:
            case OBJ_ID_EM18:
            case OBJ_ID_EM1F:
            case OBJ_ID_EM20:
            case OBJ_ID_EM21:
            case OBJ_ID_EM22:
            case OBJ_ID_EM24:
            case OBJ_ID_EM27:
            case OBJ_ID_EM28:
            case OBJ_ID_EM29:
            case OBJ_ID_EM2A:
            case OBJ_ID_EM2B:
            case OBJ_ID_EM2C:
            case OBJ_ID_EM2D:
            case OBJ_ID_EM2E:
            case OBJ_ID_EM2F:
            case OBJ_ID_EM41:
            case OBJ_ID_EM43:
            case OBJ_ID_EM44:
            case OBJ_ID_EM46:
            case OBJ_ID_EM47:
            case OBJ_ID_EM4A:
            case OBJ_ID_EM4B:
            case OBJ_ID_EM4F:
            case OBJ_ID_EM50:
            case OBJ_ID_EM51:
            case OBJ_ID_EM75:
            case OBJ_ID_EM76:
            case OBJ_ID_EM78:
            case OBJ_ID_EM79:
                CamKind() = 2;
                break;
            case OBJ_ID_EM60:
                CamKind() = 5;
                break;
            case OBJ_ID_EM23:
                CamKind() = 6;
                break;
            case OBJ_ID_EM64:
                if (em->isEm63Shooting()) {
                    CamKind() = 10;
                } else {
                    CamKind() = 7;
                }
                break;
            case OBJ_ID_EM65:
                CamKind() = 11;
                break;
            case OBJ_ID_EM6A:
                CamKind() = 12;
                break;
            }
        } else {
            CamKind() = 1;
        }
        if (pl->isLow()) {
            CamKind() = 9;
            m_KindTime = 0;
        }
    }
    if (pl->isThrow()) {
        CamKind() = 8;
        m_KindTime = 15;
    }
    if (pl->isThrowSubWeapon()) {
        CamKind() = 13;
        m_KindTime = 15;
    }
    if (pl->isPl03()) {
        m_KindTime = 1;
        CamKind() = 4;
    }
    if (CamKind() >= 14) {
        CamKind() = 0;
    }
    if (m_KindTime) {
        m_KindTime--;
        blend(m_Now.m_Offset.x, s_CamOffset[CamKind()][0], keep);
        blend(m_Now.m_Offset.y, s_CamOffset[CamKind()][1], keep);
        blend(m_Now.m_Offset.z, s_CamOffset[CamKind()][2], keep);
        blend(m_Now.m_Rot.x, s_CamAngle[CamKind()][0], keep);
        blend(m_Now.m_Rot.y, s_CamAngle[CamKind()][1], keep);
        blend(m_Now.m_Rot.z, s_CamAngle[CamKind()][2], keep);
        blend(m_Now.m_Dist, s_CamDistance[CamKind()], keep);
    } else {
        blend(m_Now.m_Offset.x, m_Normal.m_Offset.x, keep);
        blend(m_Now.m_Offset.y, m_Normal.m_Offset.y, keep);
        blend(m_Now.m_Offset.z, m_Normal.m_Offset.z, keep);
        blend(m_Now.m_Rot.x, m_Normal.m_Rot.x, keep);
        blend(m_Now.m_Rot.z, m_Normal.m_Rot.z, keep);
        blend(m_Now.m_Dist, m_Normal.m_Dist, keep);
                f32 add = s_CamNoTurn;
        if (((pl00 *)Getplayer())->m_pNearEm != NULL) {
            if (((pl00 *)Getplayer())->isWaitOrTaunt() || ((pl00 *)Getplayer())->isWalkBack() || ((pl00 *)Getplayer())->isDodge() ||
                ((pl00 *)Getplayer())->isDamage()) {
                add = s_CamNearTurn;
            }
        }
        blend(m_Now.m_Rot.y, (m_Normal.m_Rot.y + add), keep);
    }
}

static f32 s_CamFixedMargin = 0.3f;
static f32 s_CamFixedAngle = 0.0f;
inline f32 &FixedAngle() { return s_CamFixedAngle; }

void cPlCamera::calcFixedAngle() {
    cMatrix mtx;
    cVec hit;
    if (m_KindOffTime) {
        m_KindOffTime--;
    }
    f32 rate = ((pl00 *)Getplayer())->m_CamRate;
    cVec target;
    MtxInitRotVec(mtx, m_Now.m_pObj->m_Rot, 0);
    mtx.m[3][0] = m_Now.m_pObj->m_pPos->x;
    mtx.m[3][1] = m_Now.m_pObj->m_pPos->y;
    mtx.m[3][2] = m_Now.m_pObj->m_pPos->z;
    sceVu0ApplyMatrix(target, mtx.m, m_Now.m_Offset);
    m_Target.x = m_Target.x * rate + target.x * (1.0f - rate);
    m_Target.y = m_Target.y * rate + (target.y + m_AddHeight) * (1.0f - rate);
    m_Target.z = m_Target.z * rate + target.z * (1.0f - rate);
    cVec front;
    cVec from;
    front.x = 0.0f;
    front.y = 0.0f;
    front.z = 1.0f;
    front *= Getplayer()->m_Mtx;
    f32 height = 0.0f;
    front.y = Getplayer()->m_pPos->y + 1.0f;
    from = *Getplayer()->m_pPos;
    from.y += 1.0f;
    if (g_CollScr.checkLine(from, front, &hit, NULL, 1, 0, NULL, 0, NULL, NULL, 0, NULL, true) != 1) {
        from.set(front.x, front.y, front.z);
        from.y = Getplayer()->m_pPos->y - 1.0f;
        if (ChkLine(front, from, &hit, NULL, 7, 0, NULL, 0, NULL, NULL, 0, NULL, true) == 1) {
            height = hit.y - Getplayer()->m_pPos->y;
        }
        height *= -1.5f;
    }
    m_AddHeightWall = m_AddHeightWall * 0.8f + height * 0.2f;
    cVec pos;
    cVec dist;
    cVec rot;
    if (((pl00 *)Getplayer())->m_pTarget != NULL && isInScene(((pl00 *)Getplayer())->m_pTarget) == true) {
        f32 dest = Adjust_theta(m_Now.m_pObj->m_Rot.y + m_Now.m_Rot.y);
        FixedAngle() += Turn_dest_dir(FixedAngle(), dest, PI / 64.0f);
    } else {
        u32 on = Sys.m_Pad[0].m_On;
        if (on & PAD_R1) {
            FixedAngle() += 5.0f * (PI / 180.0f);
        }
        if (on & PAD_L1) {
            FixedAngle() -= 5.0f * (PI / 180.0f);
        }
        if (Sys.m_Pad[0].m_Push & PAD_R3) {
            FixedAngle() = Getplayer()->m_Rot.y;
        }
    }
    FixedAngle() = Adjust_theta(FixedAngle());
    rot.x = Adjust_theta(m_Now.m_pObj->m_Rot.x + m_Now.m_Rot.x);
    rot.y = FixedAngle();
    rot.z = 0.0f;
    MtxInitRotVec(mtx, rot, 0);
    mtx.m[3][0] = target.x;
    mtx.m[3][1] = target.y;
    mtx.m[3][2] = target.z;
    dist.set(0.0f, 0.0f, -m_Now.m_Dist);
    sceVu0ApplyMatrix(pos, mtx.m, dist);
    m_Pos.x = m_Pos.x * rate + pos.x * (1.0f - rate);
    m_Pos.y = m_Pos.y * rate + (pos.y + m_AddHeightWall - m_AddHeight * 0.6f) * (1.0f - rate);
    m_Pos.z = m_Pos.z * rate + pos.z * (1.0f - rate);
    m_InterpUp = cVec(0.0f, 1.0f, 0.0f);
    cVec dir;
    cVec eye(*m_Now.m_pObj->m_pPos);
    eye.y += m_Now.m_Offset.y;
    cVec sub = m_Pos - m_Target;
    dir = sub;
    f32 length = fpuSqrt(sub.x * sub.x + sub.y * sub.y + sub.z * sub.z);
    f32 scale = (length + s_CamFixedMargin) / length;
    dir.x *= scale;
    dir.y *= scale;
    dir.z *= scale;
    f32 fov = m_AddHeight * 15.0f + 31.0f;
    if (fov > 45.0f) {
        fov = 45.0f;
    }
    m_Fov = m_Fov * 0.9f + fov * 0.1f;
}

/* GUESS: nothing calls this function, all that is left of it in the game are its texts */
void cPlCamera::dispParam() {
    DebugPrintf(0, 0, 0, "Ofs: %4.2f %4.2f %4.2f", m_Now.m_Offset.x, m_Now.m_Offset.y, m_Now.m_Offset.z);
    DebugPrintf(0, 1, 0, "Rot: %4.2f %4.2f", m_Now.m_Rot.x, m_Now.m_Rot.y);
    DebugPrintf(0, 2, 0, "Dis: %4.2f, Fovy: %4.2f", m_Now.m_Dist, m_Fov);
}

void cPlCamera::moveSubjective() {
    CAMERA_FUNC func[] = { (CAMERA_FUNC)&cPlCamera::startSubjective, (CAMERA_FUNC)&cPlCamera::lookSubjective };
    (this->*func[m_SubjectiveStep])();
}

void cPlCamera::startSubjective() {
    if (Getplayer()) {
        m_SubjectivePos = *m_Subjective.m_pObj->m_pPos;
        cMatrix mtx;
        cVec pos;
        MtxInitRotVec(mtx, m_Subjective.m_pObj->m_Rot, 0);
        mtx.m[3][0] = m_Subjective.m_pObj->m_pPos->x;
        mtx.m[3][1] = m_Subjective.m_pObj->m_pPos->y;
        mtx.m[3][2] = m_Subjective.m_pObj->m_pPos->z;
        sceVu0ApplyMatrix(pos, mtx, m_Subjective.m_Offset);
        m_Pos.x += (pos.x - m_Pos.x) * 0.25f;
        m_Pos.y += (pos.y - m_Pos.y) * 0.25f;
        m_Pos.z += (pos.z - m_Pos.z) * 0.25f;
        MtxInitRotVec(mtx, m_Subjective.m_pObj->m_Rot, 0);
        m_Target.x = mtx.m[2][0] + m_Pos.x;
        m_Target.y = mtx.m[2][1] + m_Pos.y;
        m_Target.z = mtx.m[2][2] + m_Pos.z;
        m_InterpUp = cVec(0.0f, 1.0f, 0.0f);
        if (m_SubjectiveTime) {
            m_SubjectiveTime--;
        } else {
            m_SubjectiveStep = SUBJECTIVE_LOOK;
            m_PlFlag &= ~(1 << PL_FLAG_SUBJECTIVE_START);
        }
    }
}

void cPlCamera::lookSubjective() {
    pl00 *pl = (pl00 *)Getplayer();
    if (pl == NULL) {
        return;
    }
    cMatrix mtx;
    if (pl->m_Rno0 != pl00::R0_MOVE || pl->m_Rno1 != pl00::R1_WAIT) {
        cVec pos(*m_Subjective.m_pObj->m_pPos);
        if (pl->m_Rno0 != pl00::R0_MOVE || pl->m_Rno1 != pl00::R1_RUN) {
            m_Subjective.m_Dist += PI / 10.0f;
            if (m_Subjective.m_Dist > PI) {
                m_Subjective.m_Dist -= PI;
            }
            pos.y += capVu0Sin(m_Subjective.m_Dist) * 0.05f;
        } else {
            m_Subjective.m_Dist += PI / 15.0f;
            if (m_Subjective.m_Dist > PI) {
                m_Subjective.m_Dist -= PI;
            }
            pos.y += capVu0Sin(m_Subjective.m_Dist) * 0.05f;
        }
        m_SubjectivePos = pos;
        MtxInitRotVec(mtx, m_Subjective.m_pObj->m_Rot, 0);
        mtx.m[3][0] = pos.x;
        mtx.m[3][1] = pos.y;
        mtx.m[3][2] = pos.z;
        sceVu0ApplyMatrix(m_Pos, mtx, m_Subjective.m_Offset);
    } else {
        MtxInitRotVec(mtx, m_Subjective.m_pObj->m_Rot, 0);
        mtx.m[3][0] = m_SubjectivePos.x;
        mtx.m[3][1] = m_SubjectivePos.y;
        mtx.m[3][2] = m_SubjectivePos.z;
        sceVu0ApplyMatrix(m_Pos, mtx, m_Subjective.m_Offset);
    }
    f32 rateX = 0.0f;
    f32 rateY = 0.0f;
    f32 stickX = Sys.m_Key.m_Rx;
    f32 keyY = Sys.m_Key.m_Ry;
    if (stickX < 0.0f) {
        stickX = -stickX;
    }
    f32 stickY = keyY;
    if (stickY < 0.0f) {
        stickY = -stickY;
    }
    if (stickX > 60.0f) {
        rateX = (stickX - 60.0f) / 68.0f;
    }
    if (stickY > 60.0f) {
        rateY = (stickY - 60.0f) / 68.0f;
    }
    if (Sys.m_Key.m_Rx > 60) {
        m_Subjective.m_Rot.y += rateX * (-2.5f * (PI / 180.0f));
        if (m_Subjective.m_Rot.y < -50.0f * (PI / 180.0f)) {
            m_Subjective.m_Rot.y = -50.0f * (PI / 180.0f);
        }
    } else if (Sys.m_Key.m_Rx < -60) {
        m_Subjective.m_Rot.y += rateX * (2.5f * (PI / 180.0f));
        if (m_Subjective.m_Rot.y > 50.0f * (PI / 180.0f)) {
            m_Subjective.m_Rot.y = 50.0f * (PI / 180.0f);
        }
    }
    if (Sys.m_Key.m_Ry > 60) {
        m_Subjective.m_Rot.x += rateY * (-2.5f * (PI / 180.0f));
        if (m_Subjective.m_Rot.x < -40.0f * (PI / 180.0f)) {
            m_Subjective.m_Rot.x = -40.0f * (PI / 180.0f);
        }
    } else if (Sys.m_Key.m_Ry < -60) {
        m_Subjective.m_Rot.x += rateY * (2.5f * (PI / 180.0f));
        if (m_Subjective.m_Rot.x > 40.0f * (PI / 180.0f)) {
            m_Subjective.m_Rot.x = 40.0f * (PI / 180.0f);
        }
    }
    cVec rot(m_Subjective.m_Rot);
    rot.y = Adjust_theta(rot.y + m_Subjective.m_pObj->m_Rot.y);
    MtxInitRotVec(mtx, rot, 0);
    m_Target.x = mtx.m[2][0] + m_Pos.x;
    m_Target.y = mtx.m[2][1] + m_Pos.y;
    m_Target.z = mtx.m[2][2] + m_Pos.z;
    m_InterpUp = cVec(0.0f, 1.0f, 0.0f);
}

void cPlCamera::setCamUpdate(u32 keep) {
    if (!CamWork()) {
        return;
    }
    m_KindTime = 0;
    if (keep) {
        m_Pos = CamWork()->m_Pos;
        m_Target = CamWork()->m_Target;
        m_Fov = CamWork()->m_Fov;
    } else {
        cMatrix mtx;
        cVec target;
        MtxInitRotVec(mtx, m_Now.m_pObj->m_Rot, 0);
        mtx.m[3][0] = m_Now.m_pObj->m_pPos->x;
        mtx.m[3][1] = m_Now.m_pObj->m_pPos->y;
        mtx.m[3][2] = m_Now.m_pObj->m_pPos->z;
        sceVu0ApplyMatrix(target, mtx, m_Now.m_Offset);
        m_Target = target;
        cVec pos;
        cVec dist;
        cVec rot(m_Now.m_pObj->m_Rot.x + m_Now.m_Rot.x, m_Now.m_pObj->m_Rot.y + m_Now.m_Rot.y, m_Now.m_pObj->m_Rot.z);
        Adjust_theta_vec(rot);
        MtxInitRotVec(mtx, rot, 0);
        mtx.m[3][0] = target.x;
        mtx.m[3][1] = target.y;
        mtx.m[3][2] = target.z;
        dist.set(0.0f, 0.0f, -m_Now.m_Dist);
        sceVu0ApplyMatrix(pos, mtx, dist);
        m_Pos = pos;
        m_InterpUp = cVec(0.0f, 1.0f, 0.0f);
        m_Fov = 31.0f;
    }
}
