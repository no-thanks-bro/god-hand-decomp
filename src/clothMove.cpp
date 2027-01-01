/* The movement of hair and cloth: joints that hang from each other, swing, keep their distance and stay out of the body. */
#include <new>
#include "emCloth.h"
#include "cCollisionScroll.h"
#include "cObj.h"
#include "fpu.h"
#include "libvu0.h"
#include "mtx.h"
#include "pl00.h"
#include "rnd.h"
#include "string.h"

/* a shape of the body, as it stands in this frame.
   GUESS: the names of these two types and of their members */
struct CLOTH_HIT {
    int m_Type;       /* 0x00 CLOTH_COLLISION::m_Type */
    u8 field_0x04[0xC];
    f32 m_Mtx[4][4];    /* 0x10 of a capsule: from its first end, y along it */
    f32 m_MtxInv[4][4]; /* 0x50 */
    f32 m_Pos[4];       /* 0x90 the middle of a ball, the first end of a capsule */
    f32 m_PosEnd[4];    /* 0xA0 */
    f32 m_Radius;       /* 0xB0 */
    f32 m_Length;       /* 0xB4 */
    u8 field_0xb8[8];
};

struct CLOTH_HIT_LIST {
    u32 m_Num;         /* 0x00 */
    CLOTH_HIT *m_pHit; /* 0x04 */
};

/* GUESS: the names of these four */
CLOTH_HIT_LIST *ClothMakeHitList(cObj *pObj, CLOTH_COLLISION *pCollision, u32 num);
int ClothHitLine(cVec *pos, cVec *parent, CLOTH_HIT_LIST *pList); /* the same for the whole joint from parent to pos */
void ClothHitLink(cVec *posA, cVec *posB, CLOTH_HIT_LIST *pList); /* pushes both ends of a line out of all shapes */
int ClothHitJoint(cVec *pos, cVec *parent, CLOTH_HIT_LIST *pList); /* pushes pos out of the balls; 1: it touched one */

static f32 WindAngSpeed = 1.2f; /* GUESS: the name */
static cVec Wind = cVec(0.0f, 0.0f, 0.0f); /* of the rooms: none */
static u8 HitListWork[0x1900]; /* the list of the shapes, and the shapes behind it. GUESS: the name and the size */

void ClothInit(cObj *pObj, CLOTH_INFO *pCloth, PEN_INFO *pPen, f32 length, f32 radius) {
    cVec ofs;
    u32 i;
    u8 no;
    cParts *pParts;
    cParts *pOther;
    PEN_INFO *p;
    if (!pCloth->m_Num) {
        return;
    }
    for (i = 0; i < pCloth->m_Num; i++) {
        no = pCloth->m_pParts[i];
        if (no == 0xFF) {
            continue;
        }
        pParts = pObj->getParts(no);
        p = &pPen[no];
        p->m_LinkLength[0] = 0.0f;
        p->m_LinkLength[1] = 0.0f;
        p->m_LinkLength[2] = 0.0f;
        p->m_LinkLength[3] = 0.0f;
        p->m_Length[0] = 0.0f;
        p->m_Length[1] = 0.0f;
        p->m_Length[2] = 0.0f;
        p->m_Length[3] = 0.0f;
        p->m_Length[4] = 0.0f;
        p->m_Length[5] = 0.0f;
        p->m_Radius = radius;
        p->m_IsHit = 0;
        p->m_Fix = 0;
        no = pCloth->m_pChild[i];
        if (no == 0xFF) {
            no = pCloth->m_pParent[i];
            if (no == 0xFF) {
                p->m_Length[0] = length;
                p->m_Ofs.set(0.0f, -length, 0.0f);
                p->m_Dir.set(0.0f, -1.0f, 0.0f);
                p->setPos(pParts->m_Mtx * p->m_Ofs);
            } else {
                pOther = pObj->getParts(no);
                PEN_INFO *pPenParent = &pPen[no];
                p->m_Length[0] = pPenParent->m_Length[0];
                p->m_Ofs = pPenParent->m_Ofs;
                p->m_Dir = pPenParent->m_Dir;
                p->m_Pos = *pParts->m_pPos;
                capVu0ApplyMatrixXYZ(ofs, pObj->m_Mtx, p->m_Ofs);
                p->m_Pos += ofs;
            }
        } else {
            cParts *pChild = pObj->getParts(no);
            pOther = pChild;
            p->m_Pos = *pOther->m_pPos;
            p->m_Length[0] = sqrtf((*pParts->m_pPos - *pOther->m_pPos).magnitudeSq());
            p->m_Ofs = *pOther->m_pPos - *pParts->m_pPos;
            p->m_Dir = p->m_Ofs.normalize();
        }
        p->m_Speed.set(0.0f, 0.0f, 0.0f);
    }
    for (i = 0; i < pCloth->m_Num; i++) {
        no = pCloth->m_pParts[i];
        if (no == 0xFF) {
            continue;
        }
        pObj->getParts(no);
        p = &pPen[no];
        if (pCloth->m_pLink[0]) {
            no = pCloth->m_pLink[0][i];
            if (no < 0xFF) {
                pOther = pObj->getParts(no);
                p->m_LinkLength[0] = sqrtf((p->m_Pos - pPen[no].m_Pos).magnitudeSq()) * 0.5f;
            }
        }
        if (pCloth->m_pLink[1]) {
            no = pCloth->m_pLink[1][i];
            if (no < 0xFF) {
                pOther = pObj->getParts(no);
                p->m_LinkLength[1] = sqrtf((p->m_Pos - pPen[no].m_Pos).magnitudeSq()) * 0.5f;
            }
        }
        if (pCloth->m_pLink[2]) {
            no = pCloth->m_pLink[2][i];
            if (no < 0xFF) {
                pOther = pObj->getParts(no);
                p->m_LinkLength[2] = sqrtf((p->m_Pos - pPen[no].m_Pos).magnitudeSq()) * 0.5f;
            }
        }
        if (pCloth->m_pLink[3]) {
            no = pCloth->m_pLink[3][i];
            if (no < 0xFF) {
                pOther = pObj->getParts(no);
                p->m_LinkLength[3] = sqrtf((p->m_Pos - pPen[no].m_Pos).magnitudeSq()) * 0.5f;
            }
        }
    }
}

/* the joint is lifted to the floor */
static inline void onFloor(PEN_INFO *p, PEN_INFO *pParent, f32 floor) {
    if (p->m_Pos.y < floor) {
        p->m_Pos.y = floor;
        if (pParent && p->m_Pos.x == pParent->m_Pos.x && p->m_Pos.z == pParent->m_Pos.z) {
            p->m_Pos.x += fRand1_1();
            p->m_Pos.z += fRand1_1();
        }
    }
}

static inline void fixPos(PEN_INFO *p) {
    if (p->m_Fix & PEN_INFO::FIX) {
        p->m_Pos = p->m_FixPos;
    }
}

void ClothMove(cObj *pObj, CLOTH_INFO *pCloth, PEN_INFO *pPen) {
    cMatrix mtx;
    cVec diff;
    cVec wind;
    cVec dir;
    cVec now;
    cVec center;
    f32 blow = 0.0f;
    cParts *pParts;
    PEN_INFO *pParent;
    PEN_INFO *p;
    cParts *pOther;
    u32 i;
    u8 no;
    const u8 *parts;
    f32 length;
    f32 ang;
    f32 rate;
    if (!pCloth->m_Num) {
        return;
    }
    f32 scale = pObj->m_Scale.y;
    if (pCloth->m_pBody) {
        scale = pCloth->m_pBody->m_Scale.y;
    }
    f32 floor = pObj->m_pPos->y;
    cParts *pRoot = pObj->getParts(0);
    pParts = pRoot;
    if (!(pCloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
        cVec from;
        cVec to;
        cVec hit;
        from = to = *pParts->m_pPos;
        from.y += 0.5f;
        to.y -= 10.0f;
        if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_FLOOR, AK_HIT_INFO::FLAG_WATER, 0, 0, 0, 0, 0, 0, true) == 1) {
            floor = hit.y + 0.03f;
        }
    }
    if (pObj->m_ObjFlag & cObj::CLOTH_RESET) {
        ClothReset(pObj, pCloth, pPen);
    }
    CLOTH_HIT_LIST *pList = 0;
    if (!(pCloth->m_Flag & CLOTH_INFO::NO_COLLISION)) {
        cObj *pBody = pObj;
        if (pCloth->m_pBody && pCloth->m_CollisionNum) {
            pBody = pCloth->m_pBody;
        }
        pList = ClothMakeHitList(pBody, pCloth->m_pCollision, pCloth->m_CollisionNum);
    }
    if (!(pCloth->m_Flag & CLOTH_INFO::NO_WIND)) {
        pCloth->m_WindAng += fRand0_1() * WindAngSpeed;
        pCloth->m_WindAng = Adjust_theta(pCloth->m_WindAng);
    }
    if (pCloth->m_Flag & CLOTH_INFO::OWN_WIND) {
        pCloth->m_WindAng += fRand0_1() * pCloth->m_WindAngSpeed;
        pCloth->m_WindAng = Adjust_theta(pCloth->m_WindAng);
    }
    for (i = 0, parts = pCloth->m_pParts; i < pCloth->m_Num; i++, parts++) {
        if (pCloth->m_ppParts) {
            pParts = pCloth->m_ppParts[*parts];
        } else {
            cParts *pOwn = pObj->getParts(*parts);
            pParts = pOwn;
        }
        p = &pPen[*parts];
        p->m_IsHit = 0;
    }
    if (!(pCloth->m_Flag & CLOTH_INFO::NO_FOLLOW)) {
        dir.set(0.0f, 0.0f, 0.0f);
        cObj *pBody = pCloth->m_pBody ? pCloth->m_pBody : pObj;
        if (isIdInRange(pBody->m_Id, 0x100, 0x1FF) && strcmp("pl00", ((cObjBase *)pBody)->m_pClassName) == 0) {
            dir = ((pl00 *)pBody)->m_FloorMove;
        }
        if (isIdInRange(pBody->m_Id, 0x100, 0x1FF) && strcmp("pl00", ((cObjBase *)pBody)->m_pClassName) == 0) {
            center = *pBody->m_pPos;
            blow = ((pl00 *)pBody)->m_WindPow;
        }
        for (i = 0, parts = pCloth->m_pParts; i < pCloth->m_Num; i++, parts++) {
            if (pCloth->m_ppParts) {
                pParts = pCloth->m_ppParts[*parts];
            } else {
                cParts *pOwn = pObj->getParts(*parts);
                pParts = pOwn;
            }
            p = &pPen[*parts];
            p->m_Pos += dir;
            p->m_PosOld = p->m_Pos;
            if (pCloth->m_pGravity) {
                p->m_Speed.y -= pCloth->m_pGravity[i];
            } else {
                p->m_Speed.y -= pCloth->m_Gravity;
            }
            p->m_Pos += p->m_Speed;
            if (!(pCloth->m_Flag & CLOTH_INFO::NO_WIND) && pCloth->m_pWindScale) {
                ang = 0.0f;
                if (pCloth->m_pWindPhase) {
                    ang = capVu0Sin(Adjust_theta(pCloth->m_WindAng + pCloth->m_pWindPhase[i])) + 1.0f;
                    wind = Wind * ang;
                }
                if (pCloth->m_pWindScale) {
                    wind = Wind * ang;
                    wind *= pCloth->m_pWindScale[i];
                }
                p->m_Pos += wind;
            }
            if (pCloth->m_Flag & CLOTH_INFO::OWN_WIND) {
                ang = 0.0f;
                if (pCloth->m_pWindPhase) {
                    ang = capVu0Sin(Adjust_theta(pCloth->m_WindAng + pCloth->m_pWindPhase[i])) + 1.0f;
                    wind = pCloth->m_Wind * ang;
                }
                if (pCloth->m_pWindScale) {
                    wind = pCloth->m_Wind * ang;
                    wind *= pCloth->m_pWindScale[i];
                }
                p->m_Pos += wind;
            }
            if (blow > 0.0f) {
                cVec away;
                away = p->m_Pos - center;
                away.y = 0.0f;
                away = away.normalize();
                away *= blow;
                if (pCloth->m_pWindPhase) {
                    ang = capVu0Sin(Adjust_theta(pCloth->m_WindAng + pCloth->m_pWindPhase[i])) + 0.8f;
                    away *= ang;
                }
                p->m_Pos += away;
            }
            if (!(pCloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                f32 y = floor + p->m_Radius * scale;
                if (p->m_Pos.y < y) {
                    p->m_Pos.y = y;
                    u8 upper = pCloth->m_pParent[i];
                    if (upper < 0xFF) {
                        if (pCloth->m_ppParts) {
                            pCloth->m_ppParts[upper]; /* not used */
                        } else {
                            pObj->getParts(upper);
                        }
                        PEN_INFO *pUpper = &pPen[upper];
                        if (p->m_Pos.x == pUpper->m_Pos.x && p->m_Pos.z == pUpper->m_Pos.z) {
                            p->m_Pos.x += fRand1_1();
                            p->m_Pos.z += fRand1_1();
                        }
                    }
                }
            }
            fixPos(p);
        }
    }
    if (!(pCloth->m_Flag & CLOTH_INFO::NO_ANGLE_LIMIT) && pCloth->m_pAngleLimit) {
        for (i = 0, parts = pCloth->m_pParts; i < pCloth->m_Num; i++, parts++) {
            if (pCloth->m_ppParts) {
                pParts = pCloth->m_ppParts[*parts];
            } else {
                cParts *pOwn = pObj->getParts(*parts);
                pParts = pOwn;
            }
            p = &pPen[*parts];
            if (p->m_Fix & PEN_INFO::FIX) {
                continue;
            }
            no = pCloth->m_pParent[i];
            if (no < 0xFF) {
                if (pCloth->m_ppParts) {
                    pOther = pCloth->m_ppParts[no];
                } else {
                    pOther = pObj->getParts(no);
                }
                pParent = &pPen[no];
                *pParts->m_pPos = pParent->m_Pos;
                dir = pParent->m_Pos - *pOther->m_pPos;
                if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
                    dir = p->m_Dir;
                } else {
                    dir = dir.normalize();
                }
            } else {
                capVu0ApplyMatrixXYZ(dir, pParts->m_Mtx, p->m_Dir);
                dir = dir.normalize();
            }
            now = p->m_Pos - *pParts->m_pPos;
            length = fpuSqrt(now.x * now.x + now.y * now.y + now.z * now.z);
            if (now.x == 0.0f && now.y == 0.0f && now.z == 0.0f) {
                now = p->m_Dir;
            } else {
                now = now.normalize();
            }
            ang = capVu0Acos(sceVu0InnerProduct(dir, now));
            rate = pCloth->m_pAngleLimit[i];
            if (rate < ang && ang < 3.1315928f) {
                rate = ang * 0.2f + rate * 0.8f;
                sceVu0OuterProduct(diff, dir, now);
                const cVec &origin = *(cVec *)V0001;
                MtxInitRotAxis(mtx, diff, origin, rate);
                capVu0ApplyMatrixXYZ(p->m_Pos, mtx, dir);
                p->m_Pos *= length;
                p->m_Pos += *pParts->m_pPos;
            }
        }
    }
    if (!(pCloth->m_Flag & CLOTH_INFO::NO_LENGTH)) {
        for (u32 loop = 0; loop < pCloth->m_LengthLoop; loop++) {
            for (i = 0, parts = pCloth->m_pParts; i < pCloth->m_Num; i++, parts++) {
                if (pCloth->m_ppParts) {
                    pParts = pCloth->m_ppParts[*parts];
                } else {
                    cParts *pOwn = pObj->getParts(*parts);
                    pParts = pOwn;
                }
                p = &pPen[*parts];
                if (!(pCloth->m_Flag & CLOTH_INFO::NO_LINK)) {
                    if (pCloth->m_pLink[2] && (no = pCloth->m_pLink[2][i]) < 0xFF) {
                        if (pCloth->m_ppParts) {
                            pOther = pCloth->m_ppParts[no];
                        } else {
                            pOther = pObj->getParts(no);
                        }
                        pParent = &pPen[no];
                        ClothHitLink(&p->m_Pos, &pParent->m_Pos, pList);
                        if (!(pCloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                            onFloor(p, pParent, floor + p->m_Radius * scale);
                            if (pParent->m_Pos.y < floor) {
                                pParent->m_Pos.y = floor;
                            }
                        }
                        fixPos(p);
                        fixPos(pParent);
                    }
                    if (pCloth->m_pLink[3] && (no = pCloth->m_pLink[3][i]) < 0xFF) {
                        if (pCloth->m_ppParts) {
                            pOther = pCloth->m_ppParts[no];
                        } else {
                            pOther = pObj->getParts(no);
                        }
                        pParent = &pPen[no];
                        ClothHitLink(&p->m_Pos, &pParent->m_Pos, pList);
                        if (!(pCloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                            onFloor(p, pParent, floor + p->m_Radius * scale);
                            if (pParent->m_Pos.y < floor) {
                                pParent->m_Pos.y = floor;
                            }
                        }
                        fixPos(p);
                        fixPos(pParent);
                    }
                    if (pCloth->m_pLink[0] && (no = pCloth->m_pLink[0][i]) < 0xFF) {
                        if (pCloth->m_ppParts) {
                            pOther = pCloth->m_ppParts[no];
                        } else {
                            pOther = pObj->getParts(no);
                        }
                        pParent = &pPen[no];
                        ClothHitLink(&p->m_Pos, &pParent->m_Pos, pList);
                        diff = pParent->m_Pos - p->m_Pos;
                        length = fpuSqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
                        diff *= (length * 0.5f - p->m_LinkLength[0] * scale) * pCloth->m_LengthRate / length;
                        p->m_Pos += diff;
                        pParent->m_Pos -= diff;
                        if (!(pCloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                            onFloor(p, pParent, floor + p->m_Radius * scale);
                            if (pParent->m_Pos.y < floor) {
                                pParent->m_Pos.y = floor;
                            }
                        }
                        fixPos(p);
                        fixPos(pParent);
                    }
                    if (pCloth->m_pLink[1] && (no = pCloth->m_pLink[1][i]) < 0xFF) {
                        if (pCloth->m_ppParts) {
                            pOther = pCloth->m_ppParts[no];
                        } else {
                            pOther = pObj->getParts(no);
                        }
                        pParent = &pPen[no];
                        ClothHitLink(&p->m_Pos, &pParent->m_Pos, pList);
                        diff = pParent->m_Pos - p->m_Pos;
                        length = fpuSqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
                        diff *= (length * 0.5f - p->m_LinkLength[1] * scale) * pCloth->m_LengthRate / length;
                        p->m_Pos += diff;
                        pParent->m_Pos -= diff;
                        if (!(pCloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                            onFloor(p, pParent, floor + p->m_Radius * scale);
                            if (pParent->m_Pos.y < floor) {
                                pParent->m_Pos.y = floor;
                            }
                        }
                        fixPos(p);
                        fixPos(pParent);
                    }
                }
                no = pCloth->m_pParent[i];
                if (no < 0xFF) {
                    if (pCloth->m_ppParts) {
                        pOther = pCloth->m_ppParts[no];
                    } else {
                        pOther = pObj->getParts(no);
                    }
                    pParent = &pPen[no];
                    ClothHitLink(&p->m_Pos, &pParent->m_Pos, pList);
                    diff = pParent->m_Pos - p->m_Pos;
                    length = fpuSqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
                    diff *= (length - p->m_Length[0] * scale) * 0.5f * pCloth->m_LengthRate / length;
                    p->m_Pos += diff;
                    pParent->m_Pos -= diff;
                    if (!(pCloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                        onFloor(p, pParent, floor + p->m_Radius * scale);
                        if (pParent->m_Pos.y < floor) {
                            pParent->m_Pos.y = floor;
                        }
                    }
                    fixPos(p);
                    fixPos(pParent);
                } else {
                    int isHit;
                    if (pCloth->m_Flag & CLOTH_INFO::COLLISION_LINE) {
                        isHit = ClothHitLine(&p->m_Pos, pParts->m_pPos, pList);
                    } else {
                        isHit = ClothHitJoint(&p->m_Pos, pParts->m_pPos, pList);
                    }
                    if (isHit) {
                        p->m_IsHit |= 1;
                    }
                    diff = *pParts->m_pPos - p->m_Pos;
                    length = fpuSqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
                    diff *= (length - p->m_Length[0] * scale) * 0.5f * pCloth->m_LengthRate / length;
                    p->m_Pos += diff;
                    if (!(pCloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                        onFloor(p, 0, floor + p->m_Radius * scale);
                    }
                    fixPos(p);
                }
            }
        }
    }
    for (i = 0, parts = pCloth->m_pParts; i < pCloth->m_Num; i++, parts++) {
        if (pCloth->m_ppParts) {
            pParts = pCloth->m_ppParts[*parts];
        } else {
            cParts *pOwn = pObj->getParts(*parts);
            pParts = pOwn;
        }
        p = &pPen[*parts];
        pParent = 0;
        no = pCloth->m_pParent[i];
        if (no < 0xFF) {
            if (pCloth->m_ppParts) {
                pOther = pCloth->m_ppParts[no];
            } else {
                pOther = pObj->getParts(no);
            }
            pParent = &pPen[no];
            *pParts->m_pPos = pParent->m_Pos;
        }
        if (!(pCloth->m_Flag & CLOTH_INFO::NO_LENGTH_FIX)) {
            diff = p->m_Pos - *pParts->m_pPos;
            if (diff.x == 0.0f && diff.y == 0.0f && diff.z == 0.0f) {
                diff = p->m_Dir;
            } else {
                diff = diff.normalize();
            }
            diff *= p->m_Length[0] * scale;
            p->m_Pos = *pParts->m_pPos + diff;
        }
        if (pParent) {
            if (pCloth->m_Flag & CLOTH_INFO::COLLISION_LINE) {
                if (ClothHitLine(&p->m_Pos, &pParent->m_Pos, pList)) {
                    p->m_IsHit |= 1;
                }
            } else {
                if (ClothHitJoint(&p->m_Pos, &pParent->m_Pos, pList)) {
                    p->m_IsHit |= 1;
                }
            }
        } else {
            if (pCloth->m_Flag & CLOTH_INFO::COLLISION_LINE) {
                if (ClothHitLine(&p->m_Pos, pParts->m_pPos, pList)) {
                    p->m_IsHit |= 1;
                }
            } else {
                if (ClothHitJoint(&p->m_Pos, pParts->m_pPos, pList)) {
                    p->m_IsHit |= 1;
                }
            }
        }
        if (!(pCloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
            onFloor(p, pParent, floor + p->m_Radius * scale);
        }
        fixPos(p);
        if (pCloth->m_pDamping) {
            rate = pCloth->m_pDamping[i];
        } else {
            rate = pCloth->m_Damping;
        }
        if (p->m_IsHit & 1) {
            rate *= 0.3f;
        }
        p->m_Speed = p->m_Pos - p->m_PosOld;
        p->m_Speed *= rate;
        capVu0ApplyMatrixXYZ(dir, pParts->m_Mtx, p->m_Dir);
        dir = dir.normalize();
        now = p->m_Pos - *pParts->m_pPos;
        if (now.x == 0.0f && now.y == 0.0f && now.z == 0.0f) {
            now = p->m_Dir;
        } else {
            now = now.normalize();
        }
        diff = *pParts->m_pPos;
        ang = capVu0Acos(sceVu0InnerProduct(dir, now));
        if (ang > 0.01f && ang < 3.1315928f) {
            sceVu0OuterProduct(dir, dir, now);
            MtxInitRotAxis(mtx, dir, *(cVec *)V0001, ang);
            MtxMultiply(pParts->m_Mtx, mtx, pParts->m_Mtx);
        }
        pParts->m_Mtx.m[3][0] = diff.x;
        pParts->m_Mtx.m[3][1] = diff.y;
        pParts->m_Mtx.m[3][2] = diff.z;
    }
}

CLOTH_HIT_LIST *ClothMakeHitList(cObj *pObj, CLOTH_COLLISION *pCollision, u32 num) {
    cVec posA;
    cVec posB;
    cVec pos;
    cVec axisX;
    cVec axisY;
    cVec axisZ;
    if (!pCollision) {
        return 0;
    }
    if (!num) {
        return 0;
    }
    if (!pObj) {
        return 0;
    }
    CLOTH_HIT_LIST *pList = (CLOTH_HIT_LIST *)HitListWork;
    pList->m_Num = num;
    CLOTH_HIT *pHit = (CLOTH_HIT *)(pList + 1);
    pList->m_pHit = pHit;
    for (u32 i = 0; i < num; i++, pCollision++, pHit++) {
        u8 noA = pCollision->m_PartsA;
        u8 noB = pCollision->m_PartsB;
        f32 rate = pCollision->m_Rate;
        cParts *pPartsA = pObj->getParts(noA);
        cParts *pPartsB = pObj->getParts(noB);
        posA = pPartsA->m_Mtx * pCollision->m_OfsA;
        posB = pPartsB->m_Mtx * pCollision->m_OfsB;
        bool isPoint = posA.x == posB.x && posA.y == posB.y && posA.z == posB.z; /* not used. GUESS: the name */
        switch (pCollision->m_Type) {
        default:
        case CLOTH_COLLISION::BALL:
            pHit->m_Type = CLOTH_COLLISION::BALL;
            pos.x = posB.x * rate + posA.x * (1.0f - rate);
            pos.y = posB.y * rate + posA.y * (1.0f - rate);
            pos.z = posB.z * rate + posA.z * (1.0f - rate);
            *(cVec *)pHit->m_Pos = pos;
            pHit->m_Radius = pCollision->m_Radius * pObj->m_Scale.y;
            break;
        case CLOTH_COLLISION::CAPSULE:
            pHit->m_Type = pCollision->m_Type;
            pHit->m_Radius = pCollision->m_Radius;
            *(cVec *)pHit->m_Pos = posA;
            *(cVec *)pHit->m_PosEnd = posB;
            pHit->m_Length = sqrtf((posA - posB).magnitudeSq());
            axisY = posB - posA;
            axisX.x = fpuAbs(axisY.x);
            axisX.z = fpuAbs(axisY.z);
            if (axisX.x < axisX.z) {
                axisZ.set(1.0f, 0.0f, 0.0f);
            } else {
                axisZ.set(0.0f, 0.0f, 1.0f);
            }
            sceVu0OuterProduct(axisX, axisY, axisZ);
            sceVu0OuterProduct(axisZ, axisX, axisY);
            axisX = axisX.normalize();
            axisY = axisY.normalize();
            axisZ = axisZ.normalize();
            pHit->m_Mtx[0][0] = axisX.x;
            pHit->m_Mtx[0][1] = axisX.y;
            pHit->m_Mtx[0][2] = axisX.z;
            pHit->m_Mtx[1][0] = axisY.x;
            pHit->m_Mtx[1][1] = axisY.y;
            pHit->m_Mtx[1][2] = axisY.z;
            pHit->m_Mtx[2][0] = axisZ.x;
            pHit->m_Mtx[2][1] = axisZ.y;
            pHit->m_Mtx[2][2] = axisZ.z;
            pHit->m_Mtx[3][0] = posA.x;
            pHit->m_Mtx[3][1] = posA.y;
            pHit->m_Mtx[3][2] = posA.z;
            MtxInverse(*(cMatrix *)pHit->m_MtxInv, *(cMatrix *)pHit->m_Mtx);
            break;
        }
    }
    return pList;
}

int ClothHitJoint(cVec *pos, cVec *parent, CLOTH_HIT_LIST *pList) {
    cMatrix mtx;
    cVec dir;
    cVec side;
    cVec axis;
    if (!pList) {
        return 0;
    }
    f32 length = sqrtf((*pos - *parent).magnitudeSq());
    CLOTH_HIT *pHit = pList->m_pHit;
    int isHit = 0;
    for (u32 i = 0; i < pList->m_Num; i++, pHit++) {
        dir.x = pos->x - pHit->m_Pos[0];
        dir.y = pos->y - pHit->m_Pos[1];
        dir.z = pos->z - pHit->m_Pos[2];
        f32 radiusSq = pHit->m_Radius * pHit->m_Radius;
        if (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z < radiusSq) {
            dir.x = pHit->m_Pos[0] - parent->x;
            dir.y = pHit->m_Pos[1] - parent->y;
            dir.z = pHit->m_Pos[2] - parent->z;
            f32 distance = fpuSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            f32 num = radiusSq - length * length - distance * distance;
            f32 den = length * -2.0f * distance;
            f32 ang = capVu0Acos(num / den);
            if (ang > 0.01f && ang < 3.1315928f) {
                side.x = pos->x - parent->x;
                side.y = pos->y - parent->y;
                side.z = pos->z - parent->z;
                sceVu0OuterProduct(axis, dir, side);
                MtxInitRotAxis(mtx, axis, *(cVec *)V0001, ang);
                dir = dir.normalize();
                dir *= length;
                sceVu0ApplyMatrix(dir, mtx, dir);
                pos->x = parent->x + dir.x;
                pos->y = parent->y + dir.y;
                pos->z = parent->z + dir.z;
            } else {
                dir = dir.normalize();
                dir *= pHit->m_Radius + 1.0f;
                pos->x = pHit->m_Pos[0] + dir.x;
                pos->y = pHit->m_Pos[1] + dir.y;
                pos->z = pHit->m_Pos[2] + dir.z;
            }
            isHit = 1;
        }
    }
    return isHit;
}

int ClothHitLine(cVec *pos, cVec *parent, CLOTH_HIT_LIST *pList) {
    cMatrix mtx;
    cVec line;
    cVec toHit;
    cVec dir;
    cVec axis;
    f32 ang;
    if (!pList) {
        return 0;
    }
    line = *pos - *parent;
    f32 lengthSq = line.x * line.x + line.y * line.y + line.z * line.z;
    if (lengthSq == 0.0f) {
        return 0;
    }
    f32 lengthSqInv = 1.0f / lengthSq;
    f32 length = fpuSqrt(lengthSq);
    int isHit = 0;
    CLOTH_HIT *pHit = pList->m_pHit - 1;
    u32 num = pList->m_Num;
    while (num--) {
        pHit++;
        if (pHit->m_Type != CLOTH_COLLISION::BALL) {
            continue;
        }
        dir.x = pos->x - pHit->m_Pos[0];
        dir.y = pos->y - pHit->m_Pos[1];
        dir.z = pos->z - pHit->m_Pos[2];
        line.x = pos->x - parent->x;
        line.y = pos->y - parent->y;
        line.z = pos->z - parent->z;
        toHit.x = pHit->m_Pos[0] - parent->x;
        toHit.y = pHit->m_Pos[1] - parent->y;
        toHit.z = pHit->m_Pos[2] - parent->z;
        f32 distanceSq = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
        if (toHit.x == 0.0f && toHit.y == 0.0f && toHit.z == 0.0f) {
            toHit.y = 1.0f;
        }
        f32 toHitSq = toHit.x * toHit.x + toHit.y * toHit.y + toHit.z * toHit.z;
        if (toHitSq < pHit->m_Radius * pHit->m_Radius) {
            continue;
        }
        if (distanceSq > pHit->m_Radius * pHit->m_Radius) {
            if (toHitSq > (length + pHit->m_Radius) * (length + pHit->m_Radius)) {
                continue;
            }
            dir.x = pHit->m_Pos[0] - parent->x;
            dir.y = pHit->m_Pos[1] - parent->y;
            dir.z = pHit->m_Pos[2] - parent->z;
            f32 rate = dir.x * line.x + dir.y * line.y + dir.z * line.z;
            rate *= lengthSqInv;
            if (rate < 0.0f || rate > 1.0f) {
                continue;
            }
            dir.x = line.x * rate + parent->x - pHit->m_Pos[0];
            dir.y = line.y * rate + parent->y - pHit->m_Pos[1];
            dir.z = line.z * rate + parent->z - pHit->m_Pos[2];
            if (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z > pHit->m_Radius * pHit->m_Radius) {
                continue;
            }
        }
        if (toHitSq - pHit->m_Radius * pHit->m_Radius > lengthSq) {
            cVec side;
            dir.x = pHit->m_Pos[0] - parent->x;
            dir.y = pHit->m_Pos[1] - parent->y;
            dir.z = pHit->m_Pos[2] - parent->z;
            f32 radius = pHit->m_Radius + 0.0001f;
            f32 distance = fpuSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            f32 num = radius * radius - length * length - distance * distance;
            f32 den = length * -2.0f * distance;
            ang = capVu0Acos(num / den);
            if (ang > 0.01f && ang < 3.1315928f) {
                side.x = pos->x - parent->x;
                side.y = pos->y - parent->y;
                side.z = pos->z - parent->z;
                sceVu0OuterProduct(axis, dir, side);
                MtxInitRotAxis(mtx, axis, *(cVec *)V0001, ang);
                dir = dir.normalize();
                dir.x *= length;
                dir.y *= length;
                dir.z *= length;
                sceVu0ApplyMatrix(dir, mtx, dir);
                pos->x = parent->x + dir.x;
                pos->y = parent->y + dir.y;
                pos->z = parent->z + dir.z;
            } else {
                dir = dir.normalize();
                dir.x *= radius;
                dir.y *= radius;
                dir.z *= radius;
                pos->x = pHit->m_Pos[0] + dir.x;
                pos->y = pHit->m_Pos[1] + dir.y;
                pos->z = pHit->m_Pos[2] + dir.z;
            }
        } else {
            cVec end;
            toHitSq = fpuSqrt(toHitSq);
            ang = asinf(pHit->m_Radius / toHitSq) + 0.0001f;
            sceVu0OuterProduct(axis, toHit, line);
            MtxInitRotAxis(mtx, axis, *(cVec *)V0001, ang);
            dir = toHit.normalize();
            dir.x *= length;
            dir.y *= length;
            dir.z *= length;
            capVu0ApplyMatrixXYZ(dir.v, mtx.m, dir.v);
            end.x = parent->x + dir.x;
            end.y = parent->y + dir.y;
            end.z = parent->z + dir.z;
            *pos = end;
        }
        isHit = 1;
    }
    return isHit;
}

void ClothHitLink(cVec *posA, cVec *posB, CLOTH_HIT_LIST *pList) {
    cVec from;
    cVec to;
    cVec line;
    cVec dir;
    f32 distanceSq;
    if (!pList) {
        return;
    }
    from = *posB;
    to = *posA;
    line = to - from;
    line.x = to.x - from.x;
    line.y = to.y - from.y;
    line.z = to.z - from.z;
    if (line.x == 0.0f && line.y == 0.0f && line.z == 0.0f) {
        line.y = 1.0f;
    }
    dir = line.normalize();
    f32 lengthSq = line.x * line.x + line.y * line.y + line.z * line.z;
    f32 length = fpuSqrt(lengthSq);
    if (length == 0.0f) {
        return;
    }
    f32 lengthSqInv = 1.0f / lengthSq;
    CLOTH_HIT *pHit = pList->m_pHit - 1;
    u32 num = pList->m_Num;
    while (num--) {
        pHit++;
        if (pHit->m_Type == CLOTH_COLLISION::BALL) {
            cVec push;
            f32 radiusSq = pHit->m_Radius * pHit->m_Radius;
            f32 dot = (pHit->m_Pos[0] - from.x) * line.x;
            dot += (pHit->m_Pos[1] - from.y) * line.y;
            dot += (pHit->m_Pos[2] - from.z) * line.z;
            f32 rate = dot * lengthSqInv;
            push.x = dir.x * rate + from.x - pHit->m_Pos[0];
            push.y = dir.y * rate + from.y - pHit->m_Pos[1];
            push.z = dir.z * rate + from.z - pHit->m_Pos[2];
            distanceSq = push.x * push.x + push.y * push.y + push.z * push.z;
            if (distanceSq >= radiusSq) {
                continue;
            }
            f32 fromSq = (pHit->m_Pos[0] - from.x) * (pHit->m_Pos[0] - from.x);
            fromSq += (pHit->m_Pos[1] - from.y) * (pHit->m_Pos[1] - from.y);
            fromSq += (pHit->m_Pos[2] - from.z) * (pHit->m_Pos[2] - from.z);
            f32 toSq = (pHit->m_Pos[0] - to.x) * (pHit->m_Pos[0] - to.x);
            toSq += (pHit->m_Pos[1] - to.y) * (pHit->m_Pos[1] - to.y);
            toSq += (pHit->m_Pos[2] - to.z) * (pHit->m_Pos[2] - to.z);
            if (fromSq > radiusSq && toSq > radiusSq) {
                if (dot < 0.0f || dot >= lengthSq) {
                    continue;
                }
            }
            distanceSq = pHit->m_Radius - fpuSqrt(distanceSq);
            if (push.x == 0.0f && push.y == 0.0f && push.z == 0.0f) {
                push.y = 1.0f;
            }
            push = push.normalize();
            push.x *= distanceSq;
            push.y *= distanceSq;
            push.z *= distanceSq;
            from.x += push.x;
            from.y += push.y;
            from.z += push.z;
            to.x += push.x;
            to.y += push.y;
            to.z += push.z;
        } else {
            cVec localFrom;
            cVec localTo;
            cVec flat;
            cVec localDir;
            cVec push;
            localFrom = *(cMatrix *)pHit->m_MtxInv * from;
            localTo = *(cMatrix *)pHit->m_MtxInv * to;
            flat.x = localTo.x - localFrom.x;
            flat.y = 0.0f;
            flat.z = localTo.z - localFrom.z;
            localDir.x = localTo.x - localFrom.x;
            localDir.y = localTo.y - localFrom.y;
            localDir.z = localTo.z - localFrom.z;
            f32 radiusSq = pHit->m_Radius * pHit->m_Radius;
            f32 dot = -localFrom.x * flat.x;
            dot += -localFrom.z * flat.z;
            f32 flatSq = flat.x * flat.x + flat.z * flat.z;
            f32 fromSq = localFrom.x * localFrom.x + localFrom.z * localFrom.z;
            f32 toSq = localTo.x * localTo.x + localTo.z * localTo.z;
            if (fromSq > radiusSq && toSq > radiusSq) {
                if (dot < 0.0f || dot >= flatSq) {
                    continue;
                }
            }
            f32 rate = dot / flatSq;
            if (flat.x == 0.0f && flat.z == 0.0f) {
                flat.x = 1.0f;
            }
            localDir = localDir.normalize();
            push.x = localDir.x * rate + localFrom.x;
            push.y = localDir.y * rate + localFrom.y;
            push.z = localDir.z * rate + localFrom.z;
            if (push.y < 0.0f || push.y > pHit->m_Length) {
                continue;
            }
            push.y = 0.0f;
            distanceSq = push.x * push.x + push.z * push.z;
            if (distanceSq >= pHit->m_Radius * pHit->m_Radius) {
                continue;
            }
            distanceSq = pHit->m_Radius - fpuSqrt(distanceSq);
            if (push.x == 0.0f && push.y == 0.0f && push.z == 0.0f) {
                continue;
            }
            push = push.normalize();
            push.x *= distanceSq;
            push.y *= distanceSq;
            push.z *= distanceSq;
            localFrom.x += push.x;
            localFrom.y += push.y;
            localFrom.z += push.z;
            localTo.x += push.x;
            localTo.y += push.y;
            localTo.z += push.z;
            from = *(cMatrix *)pHit->m_Mtx * localFrom;
            to = *(cMatrix *)pHit->m_Mtx * localTo;
        }
    }
    *posB = from;
    *posA = to;
}

void ClothReset(cObj *pObj, CLOTH_INFO *pCloth, PEN_INFO *pPen) {
    const u8 *parts = pCloth->m_pParts;
    for (u32 i = 0; i < pCloth->m_Num; i++, parts++) {
        cParts *pParts;
        PEN_INFO *p;
        if (pCloth->m_ppParts) {
            pParts = pCloth->m_ppParts[*parts];
        } else {
            cParts *pOwn = pObj->getParts(*parts);
            pParts = pOwn;
        }
        p = &pPen[*parts];
        p->m_Pos = pParts->m_Mtx * p->m_Ofs;
        p->m_PosOld = p->m_Pos;
        p->m_Speed.set(0.0f, 0.0f, 0.0f);
    }
}
