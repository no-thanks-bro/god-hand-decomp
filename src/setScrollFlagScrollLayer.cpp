/* What the rooms and the characters share: turning to a place, tests of a place against simple shapes, the layers of the scenery,
   and the things that the player can do with the action button. */
#include "setScrollFlagScrollLayer.h"
#include "include_asm.h"
#include "bit.h"
#include "cActionButton.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cObjBaseArray.h"
#include "cOmItem.h"
#include "cOmWeapon.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "cSubScr.h"
#include "fpu.h"
#include "motion.h"
#include "mtx.h"
#include "objFind.h"
#include "objScroll.h"
#include "pl00.h"
#include "math.h"
#include "string.h"
#include "Sys.h"
#include "turn.h"

extern "C" f32 atanf(f32 x);

#define ABS(x) ((x) > 0.0f ? (x) : -(x))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
/* GUESS: the names of the inline functions of this file */
/* FAKE: a function for one comparison, with a reference; written out, the compiler puts the constant into the instruction, the game has it in a register */
static inline bool isFrom(const int &id, const int &min) { return id >= min; }
static inline bool isIdIn(int id, int min, int max) { return isFrom(id, min) && id < max; }

static inline f32 absV(const f32 &x) {
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

/* an angle, at most max to each side */
#define LIMIT_ANG(ang, max) { \
        f32 sign = -1.0f; \
        if (ang > 0.0f) { \
            sign = 1.0f; \
        } \
        ang = MIN(max, ABS(ang)); \
        ang *= sign; \
    }

/* the angle of a direction */
static inline f32 getAng(f32 x, f32 z) {
    f32 ang;
    if (z != 0.0f) {
        ang = atanf(x / z);
        if (z < 0.0f) {
            ang -= PI;
        }
    } else {
        ang = x > 0.0f ? PI / 2.0f : -PI / 2.0f;
    }
    return ang;
}

/* between -PI and PI */
#define NORMALIZE_ANG(ang) \
    if (ang > PI) { \
        ang -= PI * 2.0f; \
    } \
    if (ang < -PI) { \
        ang += PI * 2.0f; \
    }

f32 Turn_dest(const f32 *pos, f32 ang, const f32 *dest, f32 max) {
    f32 x = dest[0] - pos[0];
    f32 z = dest[2] - pos[2];
    if (x == 0.0f && z == 0.0f) {
        return 0.0f;
    }
    f32 diff = getAng(x, z) - ang;
    NORMALIZE_ANG(diff);
    LIMIT_ANG(diff, max);
    return diff;
}

f32 Turn_dest_dir(f32 ang, f32 dest, f32 max) {
    f32 diff = dest - ang;
    NORMALIZE_ANG(diff);
    LIMIT_ANG(diff, max);
    return diff;
}

int Dest_ck(const f32 *pos, f32 ang, const f32 *dest, f32 max) {
    f32 x = dest[0] - pos[0];
    f32 z = dest[2] - pos[2];
    f32 diff = getAng(x, z) - ang;
    NORMALIZE_ANG(diff);
    diff = MIN(max, ABS(diff));
    return diff == max ? 0 : 1;
}

void Turn_dest_Y(const f32 *from, f32 rotX, f32 rotY, const f32 *to, f32 maxX, f32 maxY, f32 *pRotX, f32 *pRotY) {
    f32 x = to[0] - from[0];
    f32 z = to[2] - from[2];
    f32 y = to[1] - from[1];
    f32 length = capVu0MagnitudeXZ(from, to);
    f32 ang;
    if (z != 0.0f) {
        ang = atanf(x / z);
        if (z < 0.0f) {
            ang -= PI;
        }
    } else {
        ang = x > 0.0f ? PI / 2.0f : -PI / 2.0f;
    }
    f32 diff = ang - rotX;
    NORMALIZE_ANG(diff);
    LIMIT_ANG(diff, maxX);
    *pRotX = diff;
    if (length != 0.0f) {
        ang = atanf(y / -length);
        if (length < 0.0f) {
            ang -= PI;
        }
    } else {
        ang = y > 0.0f ? PI / 2.0f : -PI / 2.0f;
    }
    diff = ang - rotY;
    NORMALIZE_ANG(diff);
    LIMIT_ANG(diff, maxY);
    *pRotY = diff;
}

f32 getTurnAng(const f32 *pos, f32 ang, const f32 *dest) {
    f32 x = dest[0] - pos[0];
    f32 z = dest[2] - pos[2];
    f32 diff = getAng(x, z) - ang;
    NORMALIZE_ANG(diff);
    return diff;
}

void Ang_mult_late(f32 ang, f32 dest, f32 rate) {
    dest = Adjust_theta(dest);
    ang = Adjust_theta(ang);
    Adjust_theta(dest + Adjust_theta(ang - dest) * rate);
}

f32 Diff_theta(f32 ang1, f32 ang2) {
    f32 diff = ang1 - ang2;
    if (diff > PI) {
        return diff - PI * 2.0f;
    }
    if (diff < -PI) {
        return diff + PI * 2.0f;
    }
    return diff;
}

void Add_nullspeed(cObjBase *obj) {
    sceVu0ApplyMatrix(*obj->m_pPos, obj->m_Mtx, obj->m_MotionPosDiff);
}

void Add_nullspeedDir(cObjBase *obj, f32 angY) {
    cMatrix mtx;
    cVec rot;
    rot.y = angY;
    rot.x = 0.0f;
    rot.z = 0.0f;
    MtxInitCoord(mtx, *obj->m_pPos, rot, obj->m_Scale, obj->m_RotOrder);
    sceVu0ApplyMatrix(*obj->m_pPos, mtx, obj->m_MotionPosDiff);
}

bool hitCkCylinder(const cVec *from, const cVec *to, const cVec *pos, f32 radius, f32 posRadius, f32 *pDist, cVec *pHit) {
    cVec v = *to - *from;
    f32 xz = fpuSqrt(v.x * v.x + v.z * v.z);
    f32 length = fpuSqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    cMatrix mtx;
    mtx.setUnit();
    sceVu0RotMatrixX(mtx, mtx, -capVu0Atan2(v.y, xz));
    sceVu0RotMatrixY(mtx, mtx, capVu0Atan2(v.x, v.z));
    sceVu0CopyVector(mtx.row(3), *from);
    cMatrix inv;
    sceVu0InversMatrix(inv, mtx);
    cVec p = inv * *pos;
    if (p.z > 0.0f && p.z < length) {
        f32 dist = fpuSqrt(p.x * p.x + p.y * p.y);
        if (dist < radius + posRadius) {
            if (pDist) {
                *pDist = dist;
            }
            if (pHit) {
                cVec hit(0.0f, 0.0f, p.z);
                *pHit = mtx * hit;
            }
            if (bitCkTop(Sys.m_Flag58c, cSys::NO58C_DRAW_HIT)) {
                drawCircleLine(from, to, radius + 1.0f, 0xFFFF0000);
            }
            return true;
        }
    }
    if (bitCkTop(Sys.m_Flag58c, cSys::NO58C_DRAW_HIT)) {
        drawCircleLine(from, to, radius, 0xFFFFFFFF);
    }
    return false;
}

bool hitCkBox(const cVec *from, const cVec *to, const cVec *pos, f32 width, f32 height, f32 posRadius, f32 *pDist, cVec *pHit) {
    cVec v = *to - *from;
    f32 xz = fpuSqrt(v.x * v.x + v.z * v.z);
    f32 length = fpuSqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    cMatrix mtx;
    mtx.setUnit();
    sceVu0RotMatrixX(mtx, mtx, -capVu0Atan2(v.y, xz));
    sceVu0RotMatrixY(mtx, mtx, capVu0Atan2(v.x, v.z));
    sceVu0CopyVector(mtx.row(3), *from);
    cMatrix inv;
    sceVu0InversMatrix(inv, mtx);
    cVec p = inv * *pos;
    if (p.z > 0.0f && p.z < length && p.y > -(height + posRadius) && p.y < height + posRadius &&
        p.x > -(width + posRadius) && p.x < width + posRadius) {
        if (pDist) {
            *pDist = fpuSqrt(p.x * p.x + p.y * p.y);
        }
        if (pHit) {
            cVec hit(0.0f, 0.0f, p.z);
            *pHit = mtx * hit;
        }
        return true;
    }
    return false;
}

int hitCkSphere(const cVec *center, const cVec *pos, f32 radius, f32 posRadius, f32 *pDist, cVec *pHit) {
    cVec v = *center - *pos;
    f32 dist = fpuSqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (dist < radius + posRadius) {
        if (pDist) {
            *pDist = dist;
        }
        if (pHit) {
            *pHit = *center;
        }
        return 1;
    }
    return 0;
}

int hitCkCylinderY(const cVec *center, const cVec *pos, f32 radius, f32 height, f32 posRadius, f32 *pDist, cVec *pHit) {
    cVec v = *center - *pos;
    f32 range = height + posRadius;
    if (v.y < -range || v.y > range) {
        return 0;
    }
    f32 dist = fpuSqrt(v.x * v.x + v.z * v.z);
    if (dist < radius + posRadius) {
        if (pDist) {
            *pDist = dist;
        }
        if (pHit) {
            *pHit = *center;
        }
        return 1;
    }
    return 0;
}

cObj *getNearestObj(int id, const cVec *pos, f32 distance) {
    cObj **p;
    if (pos == NULL) {
        for (p = objArray.begin(); p != objArray.end(); p++) {
            if ((*p)->m_Id == id && !((*p)->m_ModelFlag & 0xE0000000)) {
                return *p;
            }
        }
        return NULL;
    }
    cObj *near;
    if (distance >= 0.0f) {
        f32 min = distance;
        near = NULL;
        for (p = objArray.begin(); p != objArray.end(); p++) {
            if ((*p)->m_Id == id && !((*p)->m_ModelFlag & 0xE0000000)) {
                f32 length = capVu0LengthAB(*pos, *(*p)->m_pPos);
                if (length < min) {
                    near = *p;
                    min = length;
                }
            }
        }
    } else {
        f32 min = -1.0f;
        near = NULL;
        for (p = objArray.begin(); p != objArray.end(); p++) {
            if ((*p)->m_Id == id && !((*p)->m_ModelFlag & 0xE0000000)) {
                f32 length = capVu0LengthAB(*pos, *(*p)->m_pPos);
                if (min < 0.0f || length < min) {
                    near = *p;
                    min = length;
                }
            }
        }
    }
    return near;
}

void displayScrollLayer(u32 layer, bool on) {
    for (cObj **p = scrArray.begin(); p != scrArray.end(); p++) {
        if (layer == (*p)->m_Layer) {
            if (on) {
                (*p)->m_ModelFlag &= ~2;
            } else {
                (*p)->m_ModelFlag |= 2;
            }
        }
    }
}

void setAlphaScrollLayer(u32 layer, f32 alpha) {
    for (cObj **p = scrArray.begin(); p != scrArray.end(); p++) {
        if (layer == (*p)->m_Layer) {
            (*p)->m_Color.w = alpha;
            ((objScroll *)*p)->m_BaseColor.w = alpha;
        }
    }
}

void setColorScrollLayer(u32 layer, f32 r, f32 g, f32 b) {
    for (cObj **p = scrArray.begin(); p != scrArray.end(); p++) {
        if (layer == (*p)->m_Layer) {
            (*p)->m_Color.x = r;
            (*p)->m_Color.y = g;
            (*p)->m_Color.z = b;
            ((objScroll *)*p)->m_BaseColor.x = r;
            ((objScroll *)*p)->m_BaseColor.y = g;
            ((objScroll *)*p)->m_BaseColor.z = b;
        }
    }
}

void setScrollFlagScrollLayer(u32 layer, objScroll::ScrollFlags flag, bool on) {
    for (cObj **p = scrArray.begin(); p != scrArray.end(); p++) {
        if (layer == (*p)->m_Layer) {
            if (on == true) {
                bitOnTop(((objScroll *)*p)->m_ScrollFlag, flag);
            } else {
                bitOffTop(((objScroll *)*p)->m_ScrollFlag, flag);
            }
        }
    }
}

void displayOmLayer(u32 layer, bool on) {
    for (cObjBase **p = objbaseArray.begin(); p != objbaseArray.end(); p++) {
        if (isIdIn((*p)->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            if (layer == (*p)->m_Layer) {
                if (on) {
                    (*p)->m_ModelFlag &= ~2;
                } else {
                    (*p)->m_ModelFlag |= 2;
                }
            }
        }
    }
}

void SetSuspendScrollLayerAll(const u32 *pBit) {
    for (cObj **p = scrArray.begin(); p != scrArray.end(); p++) {
        cObj *pObj = *p;
        if (pBit[pObj->m_Layer >> 5] & (0x80000000 >> (pObj->m_Layer & 31))) {
            pObj->m_ModelFlag |= cObj::MODEL_SUSPEND;
        } else {
            pObj->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
        }
    }
}

void GetViewScrollIdAll(u32 *pBit) {
    for (cObj **p = scrArray.begin(); p != scrArray.end(); p++) {
        u32 layer = (*p)->m_Layer;
        if (layer < 256 && ((*p)->m_ModelFlag & 2)) {
            bitOnTop(pBit, layer);
        }
    }
}

void SetViewScrollIdAll(const u32 *pBit) {
    for (cObj **p = scrArray.begin(); p != scrArray.end(); p++) {
        cObj *pObj = *p;
        u32 layer = pObj->m_Layer;
        if (layer < 256) {
            if (pBit[layer >> 5] & (0x80000000 >> (layer & 31))) {
                pObj->m_ModelFlag |= 2;
            } else {
                pObj->m_ModelFlag &= ~2;
            }
        }
    }
}

cPlBase *Getplayer() {
    return Sys.m_pPlayer;
}

cObjBase *GetJacket() {
    return (cObjBase *)Sys.m_pHair;
}

f32 getFloorHeight(const cVec &pos) {
    cVec from; /* pos should go into both */
    cVec to;
    cVec hit;
    from.y += 1.0f;
    from.y -= 50.0f;
    if (ChkLine(from, to, &hit, NULL, 2, 0, NULL, 0, NULL, NULL, 0, NULL, true) == 1) {
        return hit.y;
    }
    return pos.y;
}

void setEscapeActBtn() {
    g_ActBtn.set(SCE_PRIORITY_11, ACT_TYPE_ESCAPE, ACT_BTN_TURN, NULL, NULL, ACT_FUNC_CALL);
}

void setMashActBtn() {
    g_ActBtn.set(SCE_PRIORITY_11, ACT_TYPE_MASH, ACT_BTN_DOWN, NULL, NULL, ACT_FUNC_CALL);
}

/* the player stands at the place, or he looks at it from near */
static bool isPlayerAt(const cVec &pos) {
    cPlBase *pl = Getplayer();
    f32 dist = capVu0MagnitudeSqXZ(*pl->m_pPos, pos);
    if (dist > 2.0f) {
        return false;
    }
    if (dist < 0.5f) {
        return true;
    }
    f32 diff = Turn_dest(*pl->m_pPos, pl->m_Rot.y, pos, PI);
    diff = absV(diff);
    if (diff < 15.0f * PI / 180.0f) {
        return true;
    }
    return false;
}

/* he lives, and nothing else goes on. GUESS: the names of both */
#define IS_FREE(pl) ((pl)->m_Hp > 0 && !((pl00 *)(pl))->isGodReelEnd() && g_EmManage.m_SlotWait <= 0)
#define IS_ACT_ENABLE(pl) (IS_FREE(pl) && !g_EmManage.CkPlCatched())

static void actPickUpItem(cOmItem *pItem);
static void actKickBomb();
static void actClearFire();
static void actStamp(cGameObj *obj);
static void actTakeWeapon();
static void actCreateWeapon();
static void actTakeNextWeapon();
static void actTakeThrowObj();
static void actBackAttack(cEm00 *pEm);
static void actCatched22(cEm00 *pEm);
static void actCatched39(cObj *pObj);
static void actBackAttackTurn(cEm00 *pEm);
static void actCatchWeak(cEm00 *pEm);
static void actJumpUp();
static void actJumpDown();

void SetActionPickUpItem(cOmItem *pItem) {
    cPlBase *pl = Getplayer();
    if (IS_FREE(pl) && pItem) {
        if (isPlayerAt(*pItem->m_pPos)) {
            g_ActBtn.set(SCE_PRIORITY_8, ACT_TYPE_PICK_UP, ACT_BTN_TYPE_0, (void *)actPickUpItem, pItem, ACT_FUNC_CALL);
        } else {
            g_ActBtn.set(SCE_PRIORITY_7, ACT_TYPE_PICK_UP, ACT_BTN_TYPE_0, (void *)actPickUpItem, pItem, ACT_FUNC_CALL);
        }
    }
}

static void actPickUpItem(cOmItem *pItem) {
    cPlBase *pl = Getplayer();
    if (IS_FREE(pl) && pItem) {
        if (!(pItem->m_ModelFlag & cObj::MODEL_RELEASED) && strcmp("cOmItem", pItem->m_pClassName) == 0) {
            pItem->setPickedUp();
        }
    }
}

void SetActionKickBomb() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        g_ActBtn.set(SCE_PRIORITY_11, ACT_TYPE_KICK, ACT_BTN_TYPE_0, (void *)actKickBomb, NULL, ACT_FUNC_CALL);
    }
}

static void actKickBomb() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, pl00::R1_KICK_BOMB, 0, 0);
    }
}

void SetActionClearFire() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        g_ActBtn.set(SCE_PRIORITY_11, ACT_TYPE_STOMP, ACT_BTN_TYPE_0, (void *)actClearFire, NULL, ACT_FUNC_CALL);
    }
}

static void actClearFire() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, pl00::R1_CLEAR_FIRE, 0, 0);
    }
}

void SetActionStamp(void *obj) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_STOMP, ACT_BTN_TYPE_0, (void *)actStamp, obj, ACT_FUNC_CALL);
    }
}

static void actStamp(cGameObj *obj) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        ((pl00 *)pl)->m_pTarget = obj;
        setRno(pl, pl00::R0_MOVE, pl00::R1_DOWN_ATTACK, 0, 0);
        ((pl00 *)pl)->m_TargetTime = 20;
        ((pl00 *)pl)->clearMotionCam(0, 0);
    }
}

void SetActionTakeWeapon(const cVec &pos) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        if (isPlayerAt(pos)) {
            g_ActBtn.set(SCE_PRIORITY_8, ACT_TYPE_PICK_UP, ACT_BTN_TYPE_0, (void *)actTakeWeapon, NULL, ACT_FUNC_CALL);
        } else {
            g_ActBtn.set(SCE_PRIORITY_7, ACT_TYPE_PICK_UP, ACT_BTN_TYPE_0, (void *)actTakeWeapon, NULL, ACT_FUNC_CALL);
        }
    }
}

static void actTakeWeapon() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, pl00::R1_TAKE_WEAPON, 0, 0);
        ((pl00 *)pl)->clearMotionCam(0, 0);
    }
}

void SetActionCreateWeapon() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        g_ActBtn.set(SCE_PRIORITY_7, ACT_TYPE_PICK_UP, ACT_BTN_TYPE_0, (void *)actCreateWeapon, NULL, ACT_FUNC_CALL);
    }
}

static void actCreateWeapon() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, pl00::R1_CREATE_WEAPON, 0, 0);
        ((pl00 *)pl)->clearMotionCam(0, 0);
    }
}

void SetActionTakeNextWeapon(const cVec &pos) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        if (isPlayerAt(pos)) {
            g_ActBtn.set(SCE_PRIORITY_8, ACT_TYPE_PULL_OUT, ACT_BTN_TYPE_0, (void *)actTakeNextWeapon, NULL, ACT_FUNC_CALL);
        } else {
            g_ActBtn.set(SCE_PRIORITY_7, ACT_TYPE_PULL_OUT, ACT_BTN_TYPE_0, (void *)actTakeNextWeapon, NULL, ACT_FUNC_CALL);
        }
    }
}

static void actTakeNextWeapon() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, pl00::R1_TAKE_NEXT_WEAPON, 0, 0);
        ((pl00 *)pl)->clearMotionCam(0, 0);
    }
}

void SetActionTakeThrowObj(const cVec &pos) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        if (isPlayerAt(pos)) {
            g_ActBtn.set(SCE_PRIORITY_8, ACT_TYPE_CARRY, ACT_BTN_TYPE_0, (void *)actTakeThrowObj, NULL, ACT_FUNC_CALL);
        } else {
            g_ActBtn.set(SCE_PRIORITY_7, ACT_TYPE_CARRY, ACT_BTN_TYPE_0, (void *)actTakeThrowObj, NULL, ACT_FUNC_CALL);
        }
    }
}

static void actTakeThrowObj() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, pl00::R1_TAKE_THROW_OBJ, 0, 0);
        ((pl00 *)pl)->clearMotionCam(0, 0);
    }
}

void SetActionBackAttack(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        g_ActBtn.set(SCE_PRIORITY_11, ACT_TYPE_COUNTER, ACT_BTN_TYPE_0, (void *)actBackAttack, pEm, ACT_FUNC_CALL);
    }
}

static void actBackAttack(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, pl00::R1_BACK_ATTACK, 0, 0);
        Turn_dest(*pl->m_pPos, pl->m_Rot.y, *pEm->m_pPos, PI);
    }
}

void SetActionCatched22(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        g_ActBtn.set(SCE_PRIORITY_11, ACT_TYPE_AVOID, ACT_BTN_TYPE_0, (void *)actCatched22, pEm, ACT_FUNC_CALL);
    }
}

static void actCatched22(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pEm, cEm00::R0_ACT, cEm00::R1_CATCH21, 2, 0);
        ((pl00 *)pl)->setCatched(pEm, 22);
    }
}

void SetActionCatched39(cObj *pObj) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        g_ActBtn.set(SCE_PRIORITY_11, ACT_TYPE_COUNTER, ACT_BTN_TYPE_0, (void *)actCatched39, pObj, ACT_FUNC_CALL);
    }
}

static void actCatched39(cObj *pObj) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pObj, cEm00::R0_DAMAGE, cEm00::R1_CATCHED28, 0, 0);
        ((pl00 *)pl)->setCatched((cEm00 *)pObj, 39);
    }
}

void SetActionBackAttackTurn(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        g_ActBtn.set(SCE_PRIORITY_11, ACT_TYPE_COUNTER, ACT_BTN_TYPE_0, (void *)actBackAttackTurn, pEm, ACT_FUNC_CALL);
    }
}

static void actBackAttackTurn(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, pl00::R1_BACK_ATTACK, 0, 1);
        pl->m_Rot.y += Turn_dest(*pl->m_pPos, pl->m_Rot.y, *pEm->m_pPos, PI) + PI;
        pl->m_Rot.y = Adjust_theta(pl->m_Rot.y);
    }
}

void SetActionCatchWeak(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        if (capVu0MagnitudeSqXZ(*pEm->m_pPos, *pl->m_pPos) > 4.0f) {
            return;
        }
        f32 height = pl->m_pPos->y - pEm->m_pPos->y;
        height = absV(height);
        if (height > 0.5f) {
            return;
        }
        f32 diff = Turn_dest(*pl->m_pPos, pl->m_Rot.y, *pEm->m_pPos, PI);
        diff = absV(diff);
        if (diff > PI / 4.0f) {
            return;
        }
        g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_POKE_OF_GOD, ACT_BTN_TYPE_0, (void *)actCatchWeak, pEm, ACT_FUNC_CALL);
    }
}

static void actCatchWeak(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        ((pl00 *)pl)->m_pCatchEm = pEm;
        setRno(pl, pl00::R0_MOVE, pl00::R1_CATCH_WEAK, 0, 0);
    }
}

void SetActionJumpUp() {
    cPlBase *pl = Getplayer();
    cVec to;
    f32 ang;
    if (IS_ACT_ENABLE(pl) && g_SceAt.getJumpUpPoint(*pl->m_pPos, &to, &ang)) {
        f32 diff = Turn_dest_dir(pl->m_Rot.y, ang, PI);
        diff = absV(diff);
        if (diff > 75.0f * (PI / 180.0f)) {
            return;
        }
        ((pl00 *)pl)->m_ActionPos = to;
        ((pl00 *)pl)->m_ActionAngY = ang;
        g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_JUMP_UP, ACT_BTN_TYPE_0, (void *)actJumpUp, NULL, ACT_FUNC_CALL);
    }
}

static void actJumpUp() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, pl00::R1_JUMP_UP, 0, 0);
    }
}

void SetActionJumpDown() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        cVec from;
        cVec to;
        cVec hit;
        cVec normal;
        from.x = 0.0f;
        from.y = 0.5f;
        from.z = -0.5f;
        to.x = 0.0f;
        to.y = 0.5f;
        to.z = 1.0f;
        from *= pl->m_Mtx;
        to *= pl->m_Mtx;
        AK_HIT_INFO *pInfo;
        if (ChkLine(from, to, &hit, &normal, 1, 0, &pInfo, 1, NULL, NULL, 0, NULL, true) && (pInfo->m_Flag & 0x20)) {
            cMatrix mtx;
            cVec pos;
            f32 ang = capVu0Atan2(-normal.x, -normal.z);
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = -0.5f;
            MtxInitRotY(mtx, ang);
            pos *= mtx;
            pos += hit;
            pos.y = pl->m_pPos->y;
            ((pl00 *)pl)->m_ActionPos = pos;
            ((pl00 *)pl)->m_ActionAngY = ang;
            g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_JUMP_DOWN, ACT_BTN_TYPE_0, (void *)actJumpDown, NULL, ACT_FUNC_CALL);
        }
    }
}

static void actJumpDown() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, pl00::R1_JUMP_DOWN, 0, 0);
    }
}

void actCatched28(cEm00 *pEm);
void actCatched29(cEm00 *pEm);
void actCatched30(cEm00 *pEm);
void actCatched31(cEm00 *pEm);
void actCatched32(cEm00 *pEm);
void actCatched33(cEm00 *pEm);
void actCatched34(cEm00 *pEm);
void actCatched35(cEm00 *pEm);
void actCatched36(cEm00 *pEm);
void actCatched37(cEm00 *pEm);
void actCatched38(cEm00 *pEm);

void SetActionCatch(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (g_EmManage.CkPlCatched()) {
        return;
    }
    if (IS_ACT_ENABLE(pl)) {
        f32 range;
        switch (pEm->m_EmKind) {
        default:
            range = 4.0f;
            if (pEm->m_IsActBtn) {
                range = 9.0f;
            }
            break;
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
            range = 25.0f;
            if (pEm->m_IsActBtn) {
                range = 49.0f;
            }
            break;
        case OBJ_ID_EM6A:
            range = 100.0f;
            if (pEm->m_IsActBtn) {
                range = 144.0f;
            }
            break;
        }
        if (capVu0MagnitudeSqXZ(*pEm->getLockOnPos(), *pl->m_pPos) > range) {
            return;
        }
        f32 height = pl->m_pPos->y - pEm->getLockOnPos()->y;
        height = absV(height);
        if (height > 0.5f) {
            return;
        }
        f32 diff = Turn_dest(*pl->m_pPos, pl->m_Rot.y, *pEm->getLockOnPos(), PI);
        diff = absV(diff);
        if (diff > PI / 4.0f) {
            return;
        }
        cVec from;
        cVec to;
        switch (pEm->m_EmKind) {
        case OBJ_ID_EM60:
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
        case OBJ_ID_EM6A:
            break;
        default:
            from = *pl->m_pPos;
            to = *pEm->getLockOnPos();
            from.y += 0.5f;
            to.y += 0.5f;
            if (ChkLine(from, to, NULL, NULL, 7, 0, NULL, 0, NULL, NULL, 0, NULL, true)) {
                return;
            }
            break;
        }
        pEm->m_IsActBtn = 1;
        switch (pEm->m_EmKind) {
        default:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_SUPLEX, ACT_BTN_TYPE_0, (void *)actCatched29, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_STAKE_DRIVER, ACT_BTN_TYPE_0, (void *)actCatched30, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM45:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_STINGER, ACT_BTN_TYPE_0, (void *)actCatched31, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM46:
            switch (pEm->m_StunAct) {
            case 0:
            default:
                g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_GORILLA_SUPLEX, ACT_BTN_TYPE_0, (void *)actCatched32, pEm, ACT_FUNC_CALL);
                break;
            case 1:
                g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_PUMMEL, ACT_BTN_TYPE_0, (void *)actCatched28, pEm, ACT_FUNC_CALL);
                break;
            }
            /* no break here: it is set once more */
        case OBJ_ID_EM18:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_PUMMEL, ACT_BTN_TYPE_0, (void *)actCatched28, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_GORILLA_SUPLEX, ACT_BTN_TYPE_0, (void *)actCatched32, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM1A:
        case OBJ_ID_EM1B:
        case OBJ_ID_EM1C:
        case OBJ_ID_EM1D:
        case OBJ_ID_EM1E:
        case OBJ_ID_EM25:
        case OBJ_ID_EM2C:
        case OBJ_ID_EM2D:
        case OBJ_ID_EM2E:
        case OBJ_ID_EM2F:
        case OBJ_ID_EM48:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4C:
        case OBJ_ID_EM4D:
        case OBJ_ID_EM4E:
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_SPANKING, ACT_BTN_TYPE_0, (void *)actCatched34, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM13:
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
        case OBJ_ID_EM17:
        case OBJ_ID_EM1F:
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
        case OBJ_ID_EM23:
        case OBJ_ID_EM41:
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
        case OBJ_ID_EM56:
        case OBJ_ID_EM75:
        case OBJ_ID_EM76:
        case OBJ_ID_EM7E:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_PUMMEL, ACT_BTN_TYPE_0, (void *)actCatched28, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM27:
        case OBJ_ID_EM28:
        case OBJ_ID_EM29:
        case OBJ_ID_EM2A:
        case OBJ_ID_EM2B:
        case OBJ_ID_EM3A:
        case OBJ_ID_EM43:
        case OBJ_ID_EM44:
        case OBJ_ID_EM4A:
        case OBJ_ID_EM4B:
        case OBJ_ID_EM5B:
            switch (pEm->m_StunAct) {
            case 0:
            default:
                g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_SUPLEX, ACT_BTN_TYPE_0, (void *)actCatched29, pEm, ACT_FUNC_CALL);
                break;
            case 1:
                g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_PUMMEL, ACT_BTN_TYPE_0, (void *)actCatched28, pEm, ACT_FUNC_CALL);
                break;
            }
            break;
        case OBJ_ID_EM60:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_PUMMEL, ACT_BTN_TYPE_0, (void *)actCatched35, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM64:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_PUMMEL, ACT_BTN_TYPE_0, (void *)actCatched36, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM65:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_PUMMEL, ACT_BTN_TYPE_0, (void *)actCatched37, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM6A:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_PUMMEL, ACT_BTN_TYPE_0, (void *)actCatched38, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_COBRA_TWIST, ACT_BTN_TYPE_0, (void *)actCatched33, pEm, ACT_FUNC_CALL);
            break;
        }
    }
}

void actCatched28(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        ((pl00 *)pl)->m_pTarget = pEm;
        ((pl00 *)pl)->m_TargetTime = 20;
        ((pl00 *)pl)->setCatched(pEm, 28);
    }
}

void actCatched29(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, cEm00::R0_DAMAGE, cEm00::R1_CATCHED29, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 29);
    }
}

void actCatched30(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, cEm00::R0_DAMAGE, cEm00::R1_CATCHED30, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 30);
    }
}

void actCatched31(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, cEm00::R0_DAMAGE, cEm00::R1_CATCHED31, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 31);
    }
}

void actCatched32(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, cEm00::R0_DAMAGE, cEm00::R1_CATCHED32, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 32);
    }
}

void actCatched33(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, cEm00::R0_DAMAGE, cEm00::R1_CATCHED33, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 33);
    }
}

void actCatched34(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        if (pEm->m_DeathTime > 0.0f && pEm->m_DeathTime < 10.0f) {
            pEm->m_DeathTime = 10.0f;
        }
        setRno(pEm, cEm00::R0_DAMAGE, cEm00::R1_CATCHED34, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 34);
    }
}

void actCatched35(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, cEm00::R0_DAMAGE, cEm00::R1_CATCHED36, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 35);
    }
}

void actCatched36(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, cEm00::R0_DAMAGE, cEm00::R1_CATCHED37, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 36);
    }
}

void actCatched37(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, cEm00::R0_DAMAGE, cEm00::R1_CATCHED38, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 37);
    }
}

void actCatched38(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, cEm00::R0_DAMAGE, cEm00::R1_CATCHED39, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 38);
    }
}

cOmWeapon *searchWeapon(const cVec &pos, f32 range, int all) {
    cObjBase **p = objbaseArray.begin();
    cObjBase **pEnd = objbaseArray.end();
    while (p != pEnd) {
        cObjBase **it = p++;
        if ((*it)->m_ModelFlag & cObj::MODEL_SUSPEND) {
            continue;
        }
        if ((*it)->m_ModelFlag & cObj::MODEL_RELEASED) {
            continue;
        }
        if (!isIdIn((*it)->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            continue;
        }
        switch ((*it)->m_Id) {
    case OBJ_ID_OM61:
    case OBJ_ID_OM62:
    case OBJ_ID_OM63:
    case OBJ_ID_OM68:
    case OBJ_ID_OM79:
    case OBJ_ID_OM80:
    case OBJ_ID_OMAF:
    case OBJ_ID_OMB7:
            break;
        default:
            continue;
        }
        cOmWeapon *pWeapon = (cOmWeapon *)*it;

        if (!pWeapon->ckGetEnable()) {
            continue;
        }
        if (!all && pWeapon->isReserved()) {
            continue;
        }
        if (capVu0MagnitudeSqXZ(pos, *pWeapon->m_pPos) > range * range) {
            continue;
        }
        f32 height = pos.y - pWeapon->m_pPos->y;
        if (height > 1.7f) {
            continue;
        }
        if (height < -0.5f) {
            continue;
        }
        cVec from;
        cVec to;
        from = pos;
        to = *pWeapon->m_pPos;
        from.y += 0.5f;
        to.y += 0.5f;
        if (ChkLine(from, to, NULL, NULL, 7, 0, NULL, 0, NULL, NULL, 0, NULL, true)) {
            continue;
        }
        return pWeapon;
    }
    return NULL;
}

f32 getGroundHeight(const cVec &pos) {
    cVec from;
    cVec to;
    cVec hit;
    f32 height = pos.y;
    from = pos;
    to = pos;
    from.y += 0.5f;
    to.y -= 20.0f;
    if (ChkLine(from, to, &hit, NULL, 2, 0, NULL, 0, NULL, NULL, 0, NULL, true) == 1) {
        height = hit.y;
    }
    return height;
}

u32 getItemNumInRoom() {
    u32 num = 0;
    for (cObjBase **p = objbaseArray.begin(); p != objbaseArray.end(); p++) {
        if (isIdIn((*p)->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            if (((cOmBase *)*p)->isItem() == true) {
                num++;
            }
        }
    }
    return num;
}

int GetEm00CharIndex(eObjId fileId, eObjId id) {
    int index = -1;
    switch (fileId) {
    case OBJ_ID_EM:
        break;
    case OBJ_ID_EM01:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM01:
            index = 1;
            break;
        case OBJ_ID_EM0C:
            index = 2;
            break;
        case OBJ_ID_EM1A:
            index = 3;
            break;
        case OBJ_ID_EM02:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM02:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM03:
            index = 1;
            break;
        case OBJ_ID_EM0A:
            index = 2;
            break;
        case OBJ_ID_EM0F:
            index = 3;
            break;
        case OBJ_ID_EM02:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM03:
        switch (id) {
        case OBJ_ID_EM50:
            index = 0;
            break;
        case OBJ_ID_EM51:
            index = 1;
            break;
        case OBJ_ID_EM05:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EM04:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM03:
            index = 1;
            break;
        case OBJ_ID_EM0A:
            index = 2;
            break;
        case OBJ_ID_EM14:
            index = 3;
            break;
        case OBJ_ID_EM15:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM05:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM1A:
            index = 1;
            break;
        case OBJ_ID_EM0A:
            index = 2;
            break;
        case OBJ_ID_EM0C:
            index = 3;
            break;
        case OBJ_ID_EM02:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM06:
        switch (id) {
        case OBJ_ID_EM1C:
            index = 0;
            break;
        case OBJ_ID_EM08:
            index = 1;
            break;
        case OBJ_ID_EM0B:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EM07:
        switch (id) {
        case OBJ_ID_EM05:
            index = 0;
            break;
        case OBJ_ID_EM1B:
            index = 1;
            break;
        case OBJ_ID_EM16:
            index = 2;
            break;
        case OBJ_ID_EM42:
            index = 3;
            break;
        }
        break;
    case OBJ_ID_EM08:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM02:
            index = 1;
            break;
        case OBJ_ID_EM05:
            index = 2;
            break;
        case OBJ_ID_EM0F:
            index = 3;
            break;
        case OBJ_ID_EM06:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM09:
        switch (id) {
        case OBJ_ID_EM09:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EM0A:
        switch (id) {
        case OBJ_ID_EM40:
            index = 0;
            break;
        case OBJ_ID_EM07:
            index = 1;
            break;
        case OBJ_ID_EM48:
            index = 2;
            break;
        case OBJ_ID_EM1D:
            index = 3;
            break;
        case OBJ_ID_EM49:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM0B:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM05:
            index = 1;
            break;
        case OBJ_ID_EM45:
            index = 2;
            break;
        case OBJ_ID_EM1E:
            index = 3;
            break;
        case OBJ_ID_EM04:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM0C:
        switch (id) {
        case OBJ_ID_EM04:
            index = 0;
            break;
        case OBJ_ID_EM05:
            index = 1;
            break;
        case OBJ_ID_EM0C:
            index = 2;
            break;
        case OBJ_ID_EM1A:
            index = 3;
            break;
        case OBJ_ID_EM01:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM0D:
        switch (id) {
        case OBJ_ID_EM01:
            index = 0;
            break;
        case OBJ_ID_EM06:
            index = 1;
            break;
        case OBJ_ID_EM10:
            index = 2;
            break;
        case OBJ_ID_EM25:
            index = 3;
            break;
        case OBJ_ID_EM1A:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM0E:
        switch (id) {
        case OBJ_ID_EM45:
            index = 0;
            break;
        case OBJ_ID_EM16:
            index = 1;
            break;
        case OBJ_ID_EM0A:
            index = 2;
            break;
        case OBJ_ID_EM1B:
            index = 3;
            break;
        case OBJ_ID_EM03:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM0F:
        switch (id) {
        case OBJ_ID_EM1A:
            index = 0;
            break;
        case OBJ_ID_EM49:
            index = 1;
            break;
        case OBJ_ID_EM46:
            index = 2;
            break;
        case OBJ_ID_EM07:
            index = 3;
            break;
        case OBJ_ID_EM41:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM10:
        switch (id) {
        case OBJ_ID_EM1A:
            index = 0;
            break;
        case OBJ_ID_EM48:
            index = 1;
            break;
        case OBJ_ID_EM1D:
            index = 2;
            break;
        case OBJ_ID_EM49:
            index = 3;
            break;
        }
        break;
    case OBJ_ID_EM11:
        switch (id) {
        case OBJ_ID_EM11:
            index = 0;
            break;
        case OBJ_ID_EM:
            index = 1;
            break;
        case OBJ_ID_EM03:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EM13:
        switch (id) {
        case OBJ_ID_EM17: /* GUESS: the number, the game only shows that a higher one than EM13 stands here */
        default:
            index = 0;
            break;
        case OBJ_ID_EM0E:
            index = 1;
            break;
        case OBJ_ID_EM13:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EM14:
        switch (id) {
        case OBJ_ID_EM0A:
            index = 0;
            break;
        case OBJ_ID_EM0C:
            index = 1;
            break;
        case OBJ_ID_EM0D:
            index = 2;
            break;
        case OBJ_ID_EM47:
            index = 3;
            break;
        }
        break;
    case OBJ_ID_EM15:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM02:
            index = 1;
            break;
        case OBJ_ID_EM05:
            index = 2;
            break;
        case OBJ_ID_EM1A:
            index = 3;
            break;
        case OBJ_ID_EM06:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM16:
        switch (id) {
        case OBJ_ID_EM1D:
            index = 0;
            break;
        case OBJ_ID_EM0D:
            index = 1;
            break;
        case OBJ_ID_EM49:
            index = 2;
            break;
        case OBJ_ID_EM07:
            index = 3;
            break;
        case OBJ_ID_EM1A:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM17:
        switch (id) {
        case OBJ_ID_EM17:
        default:
            index = 0;
            break;
        case OBJ_ID_EM0E:
            index = 1;
            break;
        case OBJ_ID_EM02:
            index = 2;
            break;
        case OBJ_ID_EM03:
            index = 3;
            break;
        case OBJ_ID_EM16:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM18:
        switch (id) {
        case OBJ_ID_EM18:
        default:
            index = 0;
            break;
        case OBJ_ID_EM3A:
            index = 1;
            break;
        case OBJ_ID_EM44:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EM1A:
        switch (id) {
        case OBJ_ID_EM42:
            index = 0;
            break;
        case OBJ_ID_EM05:
            index = 1;
            break;
        case OBJ_ID_EM46:
            index = 2;
            break;
        case OBJ_ID_EM1B:
            index = 3;
            break;
        case OBJ_ID_EM16:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM1B:
        switch (id) {
        case OBJ_ID_EM01:
            index = 0;
            break;
        case OBJ_ID_EM45:
            index = 1;
            break;
        case OBJ_ID_EM1B:
            index = 2;
            break;
        case OBJ_ID_EM16:
            index = 3;
            break;
        }
        break;
    case OBJ_ID_EM1C:
        switch (id) {
        case OBJ_ID_EM01:
            index = 0;
            break;
        case OBJ_ID_EM02:
            index = 1;
            break;
        case OBJ_ID_EM03:
            index = 2;
            break;
        case OBJ_ID_EM48:
            index = 3;
            break;
        case OBJ_ID_EM16:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM1D:
        switch (id) {
        case OBJ_ID_EM03:
            index = 0;
            break;
        case OBJ_ID_EM25:
            index = 1;
            break;
        case OBJ_ID_EM26:
            index = 2;
            break;
        case OBJ_ID_EM24:
            index = 3;
            break;
        case OBJ_ID_EM16:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM1E:
        switch (id) {
        case OBJ_ID_EM4F:
            index = 0;
            break;
        case OBJ_ID_EM25:
            index = 1;
            break;
        case OBJ_ID_EM01:
            index = 2;
            break;
        case OBJ_ID_EM24:
            index = 3;
            break;
        case OBJ_ID_EM0D:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM1F:
        switch (id) {
        case OBJ_ID_EM1F:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EM20:
        switch (id) {
        case OBJ_ID_EM20:
            index = 0;
            break;
        case OBJ_ID_EM21:
            index = 1;
            break;
        case OBJ_ID_EM22:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EM23:
        switch (id) {
        case OBJ_ID_EM23:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EM24:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM10:
            index = 1;
            break;
        case OBJ_ID_EM45:
            index = 2;
            break;
        case OBJ_ID_EM1E:
            index = 3;
            break;
        case OBJ_ID_EM04:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM25:
        switch (id) {
        case OBJ_ID_EM01:
            index = 0;
            break;
        case OBJ_ID_EM06:
            index = 1;
            break;
        case OBJ_ID_EM04:
            index = 2;
            break;
        case OBJ_ID_EM25:
            index = 3;
            break;
        case OBJ_ID_EM1A:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM3A:
        switch (id) {
        case OBJ_ID_EM3A:
        default:
            index = 0;
            break;
        case OBJ_ID_EM42:
            index = 1;
            break;
        case OBJ_ID_EM25:
            index = 2;
            break;
        case OBJ_ID_EM04:
            index = 3;
            break;
        case OBJ_ID_EM47:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM3B:
        switch (id) {
        case OBJ_ID_EM3B:
        default:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EM40:
        switch (id) {
        case OBJ_ID_EM40:
            index = 0;
            break;
        case OBJ_ID_EM49:
            index = 1;
            break;
        case OBJ_ID_EM1E:
            index = 2;
            break;
        case OBJ_ID_EM45:
            index = 3;
            break;
        }
        break;
    case OBJ_ID_EM41:
        switch (id) {
        case OBJ_ID_EM:
            index = 0;
            break;
        case OBJ_ID_EM01:
            index = 1;
            break;
        case OBJ_ID_EM04:
            index = 2;
            break;
        case OBJ_ID_EM25:
            index = 3;
            break;
        case OBJ_ID_EM47:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM42:
        switch (id) {
        case OBJ_ID_EM01:
            index = 0;
            break;
        case OBJ_ID_EM06:
            index = 1;
            break;
        case OBJ_ID_EM42:
            index = 2;
            break;
        case OBJ_ID_EM25:
            index = 3;
            break;
        case OBJ_ID_EM1A:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM43:
        switch (id) {
        case OBJ_ID_EM47:
            index = 0;
            break;
        case OBJ_ID_EM05:
            index = 1;
            break;
        case OBJ_ID_EM42:
            index = 2;
            break;
        case OBJ_ID_EM1A:
            index = 3;
            break;
        case OBJ_ID_EM0C:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM44:
        switch (id) {
        case OBJ_ID_EM44:
            index = 0;
            break;
        case OBJ_ID_EM3A:
            index = 1;
            break;
        case OBJ_ID_EM1A:
            index = 2;
            break;
        case OBJ_ID_EM1C:
            index = 3;
            break;
        case OBJ_ID_EM4F:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM46:
        switch (id) {
        case OBJ_ID_EM16:
            index = 0;
            break;
        case OBJ_ID_EM05:
            index = 1;
            break;
        case OBJ_ID_EM46:
            index = 2;
            break;
        case OBJ_ID_EM1B:
            index = 3;
            break;
        }
        break;
    case OBJ_ID_EM47:
        switch (id) {
        case OBJ_ID_EM47:
            index = 0;
            break;
        case OBJ_ID_EM4F:
            index = 1;
            break;
        }
        break;
    case OBJ_ID_EM4F:
        switch (id) {
        case OBJ_ID_EM0C:
            index = 0;
            break;
        case OBJ_ID_EM4F:
            index = 1;
            break;
        case OBJ_ID_EM40:
            index = 2;
            break;
        case OBJ_ID_EM46:
            index = 3;
            break;
        case OBJ_ID_EM49:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM52:
        switch (id) {
        case OBJ_ID_EM52:
            index = 0;
            break;
        case OBJ_ID_EM04:
            index = 1;
            break;
        case OBJ_ID_EM1E:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EM56:
        switch (id) {
        case OBJ_ID_EM56:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EM58:
        switch (id) {
        case OBJ_ID_EM56:
            index = 0;
            break;
        case OBJ_ID_EM:
            index = 1;
            break;
        }
        break;
    case OBJ_ID_EM5A:
        switch (id) {
        case OBJ_ID_EM5A:
            index = 0;
            break;
        case OBJ_ID_EM5B:
            index = 1;
            break;
        }
        break;
    case OBJ_ID_EM60:
        switch (id) {
        case OBJ_ID_EM60:
            index = 0;
            break;
        case OBJ_ID_EM50:
            index = 1;
            break;
        }
        break;
    case OBJ_ID_EM64:
        switch (id) {
        case OBJ_ID_EM64:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EM65:
        switch (id) {
        case OBJ_ID_EM65:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EM6A:
        switch (id) {
        case OBJ_ID_EM6A:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EM70:
        switch (id) {
        case OBJ_ID_EM70:
            index = 0;
            break;
        case OBJ_ID_EM74:
            index = 1;
            break;
        case OBJ_ID_EM0C:
            index = 2;
            break;
        case OBJ_ID_EM02:
            index = 3;
            break;
        case OBJ_ID_EM10:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM75:
        switch (id) {
        case OBJ_ID_EM75:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EM76:
        switch (id) {
        case OBJ_ID_EM76:
            index = 0;
            break;
        case OBJ_ID_EM24:
            index = 1;
            break;
        case OBJ_ID_EM26:
            index = 2;
            break;
        case OBJ_ID_EM0F:
            index = 3;
            break;
        case OBJ_ID_EM0D:
            index = 4;
            break;
        }
        break;
    case OBJ_ID_EM78:
        switch (id) {
        case OBJ_ID_EM78:
            index = 0;
            break;
        case OBJ_ID_EM0F:
            index = 1;
            break;
        }
        break;
    case OBJ_ID_EM79:
        switch (id) {
        case OBJ_ID_EM79:
            index = 0;
            break;
        case OBJ_ID_EM0F:
            index = 1;
            break;
        }
        break;
    case OBJ_ID_EM7E:
        switch (id) {
        case OBJ_ID_EM7E:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EMA2:
        switch (id) {
        case OBJ_ID_EMA2:
            index = 0;
            break;
        case OBJ_ID_EMA3:
            index = 1;
            break;
        case OBJ_ID_EMA4:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EMA3:
        switch (id) {
        case OBJ_ID_EMA7:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EMA4:
        switch (id) {
        case OBJ_ID_EMA2:
            index = 0;
            break;
        }
        break;
    case OBJ_ID_EMA5:
        switch (id) {
        case OBJ_ID_EMA2:
            index = 0;
            break;
        case OBJ_ID_EMA3:
            index = 1;
            break;
        case OBJ_ID_EMA4:
            index = 2;
            break;
        case OBJ_ID_EMA5:
            index = 3;
            break;
        case OBJ_ID_EMA6:
            index = 4;
            break;
        case OBJ_ID_EMA7:
            index = 5;
            break;
        case OBJ_ID_EMA9:
            index = 6;
            break;
        case OBJ_ID_EMAB:
            index = 7;
            break;
        }
        break;
    case OBJ_ID_EMA7:
        switch (id) {
        case OBJ_ID_EMA2:
            index = 0;
            break;
        case OBJ_ID_EMA3:
            index = 1;
            break;
        case OBJ_ID_EMA5:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EMA8:
        switch (id) {
        case OBJ_ID_EMA2:
            index = 0;
            break;
        case OBJ_ID_EMA3:
            index = 1;
            break;
        case OBJ_ID_EMA6:
            index = 2;
            break;
        }
        break;
    case OBJ_ID_EMA9:
        switch (id) {
        case OBJ_ID_EMA9:
            index = 0;
            break;
        }
        break;
    }
    return index;
}
