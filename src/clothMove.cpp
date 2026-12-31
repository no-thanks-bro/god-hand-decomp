/* The movement of hair and cloth: joints that hang from each other, swing, keep their distance and stay out of the body. */
#include <new>
#include "emCloth.h"
#include "cCollisionScroll.h"
#include "cObj.h"
#include "fpu.h"
#include "include_asm.h"
#include "libvu0.h"
#include "mtx.h"
#include "pl00.h"
#include "rnd.h"
#include "string.h"

/* a shape of the body, as it stands in this frame.
   GUESS: the names of these two types and of their members */
struct CLOTH_HIT {
    int m_Type;       /* 0x00: CLOTH_COLLISION::m_Type */
    u8 field_0x04[0xC];
    f32 m_Mtx[4][4];  /* 0x10: of a capsule: from its first end, y along it */
    f32 m_MtxInv[4][4]; /* 0x50 */
    f32 m_Pos[4];     /* 0x90: the middle of a ball, the first end of a capsule */
    f32 m_PosEnd[4];  /* 0xA0 */
    f32 m_Radius;     /* 0xB0 */
    f32 m_Length;     /* 0xB4 */
    u8 field_0xb8[8];
};

struct CLOTH_HIT_LIST {
    u32 m_Num;        /* 0x00 */
    CLOTH_HIT *m_pHit; /* 0x04 */
};

/* GUESS: the names of these four; the game only shows their code */
CLOTH_HIT_LIST *ClothMakeHitList(cObj *obj, CLOTH_COLLISION *collision, u32 num);
int ClothHitLine(cVec *pos, cVec *parent, CLOTH_HIT_LIST *list); /* the same for the whole joint from parent to pos */
void ClothHitLink(cVec *posA, cVec *posB, CLOTH_HIT_LIST *list); /* pushes both ends of a line out of all shapes */
int ClothHitJoint(cVec *pos, cVec *parent, CLOTH_HIT_LIST *list); /* pushes pos out of the balls; 1: it touched one */

extern u8 D_00461600[]; /* the list and its shapes behind it */

static f32 WindAngSpeed = 1.2f; /* GUESS: the name */
static cVec Wind = cVec(0.0f, 0.0f, 0.0f); /* of the rooms: none */

void ClothInit(cObj *obj, CLOTH_INFO *cloth, PEN_INFO *pen, f32 length, f32 radius) {
    cVec ofs;
    u32 i;
    u8 no;
    cParts *pParts;
    cParts *pOther;
    PEN_INFO *p;
    if (!cloth->m_Num) {
        return;
    }
    for (i = 0; i < cloth->m_Num; i++) {
        no = cloth->m_pParts[i];
        if (no == 0xFF) {
            continue;
        }
        pParts = obj->getParts(no);
        p = &pen[no];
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
        no = cloth->m_pChild[i];
        if (no == 0xFF) {
            no = cloth->m_pParent[i];
            if (no == 0xFF) {
                p->m_Length[0] = length;
                p->m_Ofs.set(0.0f, -length, 0.0f);
                p->m_Dir.set(0.0f, -1.0f, 0.0f);
                p->setPos(pParts->m_Mtx * p->m_Ofs);
            } else {
                pOther = obj->getParts(no);
                PEN_INFO *pPenParent = &pen[no];
                p->m_Length[0] = pPenParent->m_Length[0];
                p->m_Ofs = pPenParent->m_Ofs;
                p->m_Dir = pPenParent->m_Dir;
                p->m_Pos = *pParts->m_pPos;
                capVu0ApplyMatrixXYZ(ofs, obj->m_Mtx, p->m_Ofs);
                p->m_Pos += ofs;
            }
        } else {
            cParts *pChild = obj->getParts(no);
            pOther = pChild;
            p->m_Pos = *pOther->m_pPos;
            p->m_Length[0] = sqrtf((*pParts->m_pPos - *pOther->m_pPos).magnitudeSq());
            p->m_Ofs = *pOther->m_pPos - *pParts->m_pPos;
            p->m_Dir = p->m_Ofs.normalize();
        }
        p->m_Speed.set(0.0f, 0.0f, 0.0f);
    }
    for (i = 0; i < cloth->m_Num; i++) {
        no = cloth->m_pParts[i];
        if (no == 0xFF) {
            continue;
        }
        obj->getParts(no);
        p = &pen[no];
        if (cloth->m_pLink[0]) {
            no = cloth->m_pLink[0][i];
            if (no < 0xFF) {
                pOther = obj->getParts(no);
                p->m_LinkLength[0] = sqrtf((p->m_Pos - pen[no].m_Pos).magnitudeSq()) * 0.5f;
            }
        }
        if (cloth->m_pLink[1]) {
            no = cloth->m_pLink[1][i];
            if (no < 0xFF) {
                pOther = obj->getParts(no);
                p->m_LinkLength[1] = sqrtf((p->m_Pos - pen[no].m_Pos).magnitudeSq()) * 0.5f;
            }
        }
        if (cloth->m_pLink[2]) {
            no = cloth->m_pLink[2][i];
            if (no < 0xFF) {
                pOther = obj->getParts(no);
                p->m_LinkLength[2] = sqrtf((p->m_Pos - pen[no].m_Pos).magnitudeSq()) * 0.5f;
            }
        }
        if (cloth->m_pLink[3]) {
            no = cloth->m_pLink[3][i];
            if (no < 0xFF) {
                pOther = obj->getParts(no);
                p->m_LinkLength[3] = sqrtf((p->m_Pos - pen[no].m_Pos).magnitudeSq()) * 0.5f;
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

static inline void getDir(cVec &dir, PEN_INFO *p) {
    dir = p->m_Dir;
}

static inline void fixPos(PEN_INFO *p) {
    if (p->m_Fix & PEN_INFO::FIX) {
        p->m_Pos = p->m_FixPos;
    }
}

void ClothMove(cObj *obj, CLOTH_INFO *cloth, PEN_INFO *pen) {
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
    if (!cloth->m_Num) {
        return;
    }
    f32 scale = obj->m_Scale.y;
    if (cloth->m_pBody) {
        scale = cloth->m_pBody->m_Scale.y;
    }
    f32 floor = obj->m_pPos->y;
    cParts *pRoot = obj->getParts(0);
    pParts = pRoot;
    if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
        cVec from;
        cVec to;
        cVec hit;
        from = to = *pParts->m_pPos;
        from.y += 0.5f;
        to.y -= 10.0f;
        if (ChkLine(from, to, &hit, 0, 2, 0x400, 0, 0, 0, 0, 0, 0, true) == 1) {
            floor = hit.y + 0.03f;
        }
    }
    if (obj->field_0x2f0 & 1) {
        ClothReset(obj, cloth, pen);
    }
    CLOTH_HIT_LIST *list = 0;
    if (!(cloth->m_Flag & CLOTH_INFO::NO_COLLISION)) {
        cObj *body = obj;
        if (cloth->m_pBody && cloth->m_CollisionNum) {
            body = cloth->m_pBody;
        }
        list = ClothMakeHitList(body, cloth->m_pCollision, cloth->m_CollisionNum);
    }
    if (!(cloth->m_Flag & CLOTH_INFO::NO_WIND)) {
        cloth->m_WindAng += fRand0_1() * WindAngSpeed;
        cloth->m_WindAng = Adjust_theta(cloth->m_WindAng);
    }
    if (cloth->m_Flag & CLOTH_INFO::OWN_WIND) {
        cloth->m_WindAng += fRand0_1() * cloth->m_WindAngSpeed;
        cloth->m_WindAng = Adjust_theta(cloth->m_WindAng);
    }
    for (i = 0, parts = cloth->m_pParts; i < cloth->m_Num; i++, parts++) {
        if (cloth->m_ppParts) {
            pParts = cloth->m_ppParts[*parts];
        } else {
            pParts = obj->getParts(*parts);
            p = &pen[*parts];
        }
        p = &pen[*parts]; /* FAKE: the same once more behind the if */
        p->m_IsHit = 0;
    }
    if (!(cloth->m_Flag & CLOTH_INFO::NO_FOLLOW)) {
        dir.set(0.0f, 0.0f, 0.0f);
        cObj *body = cloth->m_pBody ? cloth->m_pBody : obj;
        if (isIdInRange(body->m_Id, 0x100, 0x1FF) && strcmp("pl00", ((cObjBase *)body)->m_pClassName) == 0) {
            dir = ((pl00 *)body)->field_0x650;
        }
        if (isIdInRange(body->m_Id, 0x100, 0x1FF) && strcmp("pl00", ((cObjBase *)body)->m_pClassName) == 0) {
            center = *body->m_pPos;
            blow = ((pl00 *)body)->field_0x674;
        }
        for (i = 0, parts = cloth->m_pParts; i < cloth->m_Num; i++, parts++) {
            if (cloth->m_ppParts) {
                pParts = cloth->m_ppParts[*parts];
            } else {
                pParts = obj->getParts(*parts);
                p = &pen[*parts];
            }
            p = &pen[*parts]; /* FAKE: the same once more behind the if */
            vu0AddVectorXYZ(p->m_Pos.v, dir.v); /* FAKE: += gives another place for the address of dir */
            p->m_PosOld = p->m_Pos;
            if (cloth->m_pGravity) {
                p->m_Speed.y -= cloth->m_pGravity[i];
            } else {
                p->m_Speed.y -= cloth->m_Gravity;
            }
            p->m_Pos += p->m_Speed;
            if (!(cloth->m_Flag & CLOTH_INFO::NO_WIND) && cloth->m_pWindScale) {
                ang = 0.0f;
                if (cloth->m_pWindPhase) {
                    ang = capVu0Sin(Adjust_theta(cloth->m_WindAng + cloth->m_pWindPhase[i])) + 1.0f;
                    wind = Wind * ang;
                }
                if (cloth->m_pWindScale) {
                    wind = Wind * ang;
                    wind *= cloth->m_pWindScale[i];
                }
                p->m_Pos += wind;
            }
            if (cloth->m_Flag & CLOTH_INFO::OWN_WIND) {
                ang = 0.0f;
                if (cloth->m_pWindPhase) {
                    ang = capVu0Sin(Adjust_theta(cloth->m_WindAng + cloth->m_pWindPhase[i])) + 1.0f;
                    wind = cloth->m_Wind * ang;
                }
                if (cloth->m_pWindScale) {
                    wind = cloth->m_Wind * ang;
                    wind *= cloth->m_pWindScale[i];
                }
                p->m_Pos += wind;
            }
            if (blow > 0.0f) {
                cVec away;
                away = p->m_Pos - center;
                away.y = 0.0f;
                away = away.normalize();
                away *= blow;
                if (cloth->m_pWindPhase) {
                    ang = capVu0Sin(Adjust_theta(cloth->m_WindAng + cloth->m_pWindPhase[i])) + 0.8f;
                    away *= ang;
                }
                p->m_Pos += away;
            }
            if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                f32 y = floor + p->m_Radius * scale;
                if (p->m_Pos.y < y) {
                    p->m_Pos.y = y;
                    u8 upper = cloth->m_pParent[i];
                    if (upper < 0xFF) {
                        if (cloth->m_ppParts) {
                            cloth->m_ppParts[upper]; /* not used */
                        } else {
                            obj->getParts(upper);
                        }
                        PEN_INFO *pUpper = &pen[upper];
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
    if (!(cloth->m_Flag & CLOTH_INFO::NO_ANGLE_LIMIT) && cloth->m_pAngleLimit) {
        for (i = 0, parts = cloth->m_pParts; i < cloth->m_Num; i++, parts++) {
            if (cloth->m_ppParts) {
                pParts = cloth->m_ppParts[*parts];
            } else {
                cParts *pOwn = obj->getParts(*parts);
                pParts = pOwn;
                p = &pen[*parts];
            }
            p = &pen[*parts]; /* FAKE: the same once more behind the if */
            if (p->m_Fix & PEN_INFO::FIX) {
                continue;
            }
            no = cloth->m_pParent[i];
            if (no < 0xFF) {
                if (cloth->m_ppParts) {
                    pOther = cloth->m_ppParts[no];
                } else {
                    pOther = obj->getParts(no);
                }
                pParent = &pen[no];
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
            rate = cloth->m_pAngleLimit[i];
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
    if (!(cloth->m_Flag & CLOTH_INFO::NO_LENGTH)) {
        for (u32 loop = 0; loop < cloth->m_LengthLoop; loop++) {
            for (i = 0, parts = cloth->m_pParts; i < cloth->m_Num; i++, parts++) {
                if (cloth->m_ppParts) {
                    pParts = cloth->m_ppParts[*parts];
                } else {
                    cParts *pOwn = obj->getParts(*parts);
                    pParts = pOwn;
                    p = &pen[*parts];
                }
                p = &pen[*parts]; /* FAKE: the same once more behind the if */
                if (!(cloth->m_Flag & CLOTH_INFO::NO_LINK)) {
                    if (cloth->m_pLink[2] && (no = cloth->m_pLink[2][i]) < 0xFF) {
                        if (cloth->m_ppParts) {
                            pOther = cloth->m_ppParts[no];
                        } else {
                            pOther = obj->getParts(no);
                        }
                        pParent = &pen[no];
                        ClothHitLink(&p->m_Pos, &pParent->m_Pos, list);
                        if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                            onFloor(p, pParent, floor + p->m_Radius * scale);
                            if (pParent->m_Pos.y < floor) {
                                pParent->m_Pos.y = floor;
                            }
                        }
                        fixPos(p);
                        fixPos(pParent);
                    }
                    if (cloth->m_pLink[3] && (no = cloth->m_pLink[3][i]) < 0xFF) {
                        if (cloth->m_ppParts) {
                            pOther = cloth->m_ppParts[no];
                        } else {
                            pOther = obj->getParts(no);
                        }
                        pParent = &pen[no];
                        ClothHitLink(&p->m_Pos, &pParent->m_Pos, list);
                        if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                            onFloor(p, pParent, floor + p->m_Radius * scale);
                            if (pParent->m_Pos.y < floor) {
                                pParent->m_Pos.y = floor;
                            }
                        }
                        fixPos(p);
                        fixPos(pParent);
                    }
                    if (cloth->m_pLink[0] && (no = cloth->m_pLink[0][i]) < 0xFF) {
                        if (cloth->m_ppParts) {
                            pOther = cloth->m_ppParts[no];
                        } else {
                            pOther = obj->getParts(no);
                        }
                        pParent = &pen[no];
                        ClothHitLink(&p->m_Pos, &pParent->m_Pos, list);
                        diff = pParent->m_Pos - p->m_Pos;
                        length = fpuSqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
                        diff *= (length * 0.5f - p->m_LinkLength[0] * scale) * cloth->m_LengthRate / length;
                        p->m_Pos += diff;
                        pParent->m_Pos -= diff;
                        if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                            onFloor(p, pParent, floor + p->m_Radius * scale);
                            if (pParent->m_Pos.y < floor) {
                                pParent->m_Pos.y = floor;
                            }
                        }
                        fixPos(p);
                        fixPos(pParent);
                    }
                    if (cloth->m_pLink[1] && (no = cloth->m_pLink[1][i]) < 0xFF) {
                        if (cloth->m_ppParts) {
                            pOther = cloth->m_ppParts[no];
                        } else {
                            pOther = obj->getParts(no);
                        }
                        pParent = &pen[no];
                        ClothHitLink(&p->m_Pos, &pParent->m_Pos, list);
                        diff = pParent->m_Pos - p->m_Pos;
                        length = fpuSqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
                        diff *= (length * 0.5f - p->m_LinkLength[1] * scale) * cloth->m_LengthRate / length;
                        p->m_Pos += diff;
                        pParent->m_Pos -= diff;
                        if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                            onFloor(p, pParent, floor + p->m_Radius * scale);
                            if (pParent->m_Pos.y < floor) {
                                pParent->m_Pos.y = floor;
                            }
                        }
                        fixPos(p);
                        fixPos(pParent);
                    }
                }
                no = cloth->m_pParent[i];
                if (no < 0xFF) {
                    if (cloth->m_ppParts) {
                        pOther = cloth->m_ppParts[no];
                    } else {
                        pOther = obj->getParts(no);
                    }
                    pParent = &pen[no];
                    ClothHitLink(&p->m_Pos, &pParent->m_Pos, list);
                    diff = pParent->m_Pos - p->m_Pos;
                    length = fpuSqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
                    diff *= (length - p->m_Length[0] * scale) * 0.5f * cloth->m_LengthRate / length;
                    p->m_Pos += diff;
                    pParent->m_Pos -= diff;
                    if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                        onFloor(p, pParent, floor + p->m_Radius * scale);
                        if (pParent->m_Pos.y < floor) {
                            pParent->m_Pos.y = floor;
                        }
                    }
                    fixPos(p);
                    fixPos(pParent);
                } else {
                    int isHit;
                    if (cloth->m_Flag & CLOTH_INFO::COLLISION_LINE) {
                        isHit = ClothHitLine(&p->m_Pos, pParts->m_pPos, list);
                    } else {
                        isHit = ClothHitJoint(&p->m_Pos, pParts->m_pPos, list);
                    }
                    if (isHit) {
                        p->m_IsHit |= 1;
                    }
                    diff = *pParts->m_pPos - p->m_Pos;
                    length = fpuSqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
                    diff *= (length - p->m_Length[0] * scale) * 0.5f * cloth->m_LengthRate / length;
                    p->m_Pos += diff;
                    if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                        onFloor(p, 0, floor + p->m_Radius * scale);
                    }
                    fixPos(p);
                }
            }
        }
    }
    for (i = 0, parts = cloth->m_pParts; i < cloth->m_Num; i++, parts++) {
        if (cloth->m_ppParts) {
            pParts = cloth->m_ppParts[*parts];
        } else {
            cParts *pOwn = obj->getParts(*parts);
            pParts = pOwn;
        }
        p = &pen[*parts];
        pParent = 0;
        no = cloth->m_pParent[i];
        if (no < 0xFF) {
            if (cloth->m_ppParts) {
                pOther = cloth->m_ppParts[no];
            } else {
                pOther = obj->getParts(no);
            }
            pParent = &pen[no];
            *pParts->m_pPos = pParent->m_Pos;
        }
        if (!(cloth->m_Flag & CLOTH_INFO::NO_LENGTH_FIX)) {
            diff = p->m_Pos - *pParts->m_pPos;
            if (diff.x == 0.0f && diff.y == 0.0f && diff.z == 0.0f) {
                getDir(diff, p);
            } else {
                diff = diff.normalize();
            }
            diff *= p->m_Length[0] * scale;
            p->m_Pos = *pParts->m_pPos + diff;
        }
        if (pParent) {
            if (cloth->m_Flag & CLOTH_INFO::COLLISION_LINE) {
                if (ClothHitLine(&p->m_Pos, &pParent->m_Pos, list)) {
                    p->m_IsHit |= 1;
                }
            } else {
                if (ClothHitJoint(&p->m_Pos, &pParent->m_Pos, list)) {
                    p->m_IsHit |= 1;
                }
            }
        } else {
            if (cloth->m_Flag & CLOTH_INFO::COLLISION_LINE) {
                if (ClothHitLine(&p->m_Pos, pParts->m_pPos, list)) {
                    p->m_IsHit |= 1;
                }
            } else {
                if (ClothHitJoint(&p->m_Pos, pParts->m_pPos, list)) {
                    p->m_IsHit |= 1;
                }
            }
        }
        if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
            onFloor(p, pParent, floor + p->m_Radius * scale);
        }
        fixPos(p);
        if (cloth->m_pDamping) {
            rate = cloth->m_pDamping[i];
        } else {
            rate = cloth->m_Damping;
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

CLOTH_HIT_LIST *ClothMakeHitList(cObj *obj, CLOTH_COLLISION *collision, u32 num) {
    cVec posA;
    cVec posB;
    cVec pos;
    cVec axisX;
    cVec axisY;
    cVec axisZ;
    if (!collision) {
        return 0;
    }
    if (!num) {
        return 0;
    }
    if (!obj) {
        return 0;
    }
    CLOTH_HIT_LIST *list = (CLOTH_HIT_LIST *)D_00461600;
    list->m_Num = num;
    CLOTH_HIT *hit = (CLOTH_HIT *)(list + 1);
    list->m_pHit = hit;
    for (u32 i = 0; i < num; i++, collision++, hit++) {
        u8 noA = collision->m_PartsA;
        u8 noB = collision->m_PartsB;
        f32 rate = collision->m_Rate;
        cParts *pPartsA = obj->getParts(noA);
        cParts *pPartsB = obj->getParts(noB);
        posA = pPartsA->m_Mtx * collision->m_OfsA;
        posB = pPartsB->m_Mtx * collision->m_OfsB;
        if (posA.x == posB.x && posA.y == posB.y && posA.z == posB.z) {
            /* FAKE: the game compares the two places and does not use the result; what stood here is not known */
        }
        switch (collision->m_Type) {
        default:
        case CLOTH_COLLISION::BALL:
            hit->m_Type = CLOTH_COLLISION::BALL;
            pos.x = posB.x * rate + posA.x * (1.0f - rate);
            pos.y = posB.y * rate + posA.y * (1.0f - rate);
            pos.z = posB.z * rate + posA.z * (1.0f - rate);
            *(cVec *)hit->m_Pos = pos;
            hit->m_Radius = collision->m_Radius * obj->m_Scale.y;
            break;
        case CLOTH_COLLISION::CAPSULE:
            hit->m_Type = collision->m_Type;
            hit->m_Radius = collision->m_Radius;
            *(cVec *)hit->m_Pos = posA;
            *(cVec *)hit->m_PosEnd = posB;
            hit->m_Length = sqrtf((posA - posB).magnitudeSq());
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
            hit->m_Mtx[0][0] = axisX.x;
            hit->m_Mtx[0][1] = axisX.y;
            hit->m_Mtx[0][2] = axisX.z;
            hit->m_Mtx[1][0] = axisY.x;
            hit->m_Mtx[1][1] = axisY.y;
            hit->m_Mtx[1][2] = axisY.z;
            hit->m_Mtx[2][0] = axisZ.x;
            hit->m_Mtx[2][1] = axisZ.y;
            hit->m_Mtx[2][2] = axisZ.z;
            hit->m_Mtx[3][0] = posA.x;
            hit->m_Mtx[3][1] = posA.y;
            hit->m_Mtx[3][2] = posA.z;
            MtxInverse(*(cMatrix *)hit->m_MtxInv, *(cMatrix *)hit->m_Mtx);
            break;
        }
    }
    return list;
}

int ClothHitJoint(cVec *pos, cVec *parent, CLOTH_HIT_LIST *list) {
    cMatrix mtx;
    cVec dir;
    cVec side;
    cVec axis;
    if (!list) {
        return 0;
    }
    f32 length = sqrtf((*pos - *parent).magnitudeSq());
    CLOTH_HIT *hit = list->m_pHit;
    int isHit = 0;
    for (u32 i = 0; i < list->m_Num; i++, hit++) {
        dir.x = pos->x - hit->m_Pos[0];
        dir.y = pos->y - hit->m_Pos[1];
        dir.z = pos->z - hit->m_Pos[2];
        f32 radiusSq = hit->m_Radius * hit->m_Radius;
        if (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z < radiusSq) {
            dir.x = hit->m_Pos[0] - parent->x;
            dir.y = hit->m_Pos[1] - parent->y;
            dir.z = hit->m_Pos[2] - parent->z;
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
                dir *= hit->m_Radius + 1.0f;
                pos->x = hit->m_Pos[0] + dir.x;
                pos->y = hit->m_Pos[1] + dir.y;
                pos->z = hit->m_Pos[2] + dir.z;
            }
            isHit = 1;
        }
    }
    return isHit;
}

int ClothHitLine(cVec *pos, cVec *parent, CLOTH_HIT_LIST *list) {
    cMatrix mtx;
    cVec line;
    cVec toHit;
    cVec dir;
    cVec axis;
    f32 ang;
    if (!list) {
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
    CLOTH_HIT *hit = list->m_pHit - 1;
    u32 num = list->m_Num;
    while (num--) {
        hit++;
        if (hit->m_Type != CLOTH_COLLISION::BALL) {
            continue;
        }
        dir.x = pos->x - hit->m_Pos[0];
        dir.y = pos->y - hit->m_Pos[1];
        dir.z = pos->z - hit->m_Pos[2];
        line.x = pos->x - parent->x;
        line.y = pos->y - parent->y;
        line.z = pos->z - parent->z;
        toHit.x = hit->m_Pos[0] - parent->x;
        toHit.y = hit->m_Pos[1] - parent->y;
        toHit.z = hit->m_Pos[2] - parent->z;
        f32 distanceSq = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
        if (toHit.x == 0.0f && toHit.y == 0.0f && toHit.z == 0.0f) {
            toHit.y = 1.0f;
        }
        f32 toHitSq = toHit.x * toHit.x + toHit.y * toHit.y + toHit.z * toHit.z;
        if (toHitSq < hit->m_Radius * hit->m_Radius) {
            continue;
        }
        if (distanceSq > hit->m_Radius * hit->m_Radius) {
            if (toHitSq > (length + hit->m_Radius) * (length + hit->m_Radius)) {
                continue;
            }
            dir.x = hit->m_Pos[0] - parent->x;
            dir.y = hit->m_Pos[1] - parent->y;
            dir.z = hit->m_Pos[2] - parent->z;
            f32 rate = dir.x * line.x + dir.y * line.y + dir.z * line.z;
            rate *= lengthSqInv;
            if (rate < 0.0f || rate > 1.0f) {
                continue;
            }
            dir.x = line.x * rate + parent->x - hit->m_Pos[0];
            dir.y = line.y * rate + parent->y - hit->m_Pos[1];
            dir.z = line.z * rate + parent->z - hit->m_Pos[2];
            if (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z > hit->m_Radius * hit->m_Radius) {
                continue;
            }
        }
        if (toHitSq - hit->m_Radius * hit->m_Radius > lengthSq) {
            cVec side;
            dir.x = hit->m_Pos[0] - parent->x;
            dir.y = hit->m_Pos[1] - parent->y;
            dir.z = hit->m_Pos[2] - parent->z;
            f32 radius = hit->m_Radius + 0.0001f;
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
                pos->x = hit->m_Pos[0] + dir.x;
                pos->y = hit->m_Pos[1] + dir.y;
                pos->z = hit->m_Pos[2] + dir.z;
            }
        } else {
            cVec end;
            toHitSq = fpuSqrt(toHitSq);
            ang = asinf(hit->m_Radius / toHitSq) + 0.0001f;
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

void ClothHitLink(cVec *posA, cVec *posB, CLOTH_HIT_LIST *list) {
    cVec from;
    cVec to;
    cVec line;
    cVec dir;
    f32 distanceSq;
    if (!list) {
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
    CLOTH_HIT *hit = list->m_pHit - 1;
    u32 num = list->m_Num;
    while (num--) {
        hit++;
        if (hit->m_Type == CLOTH_COLLISION::BALL) {
            cVec push;
            f32 radiusSq = hit->m_Radius * hit->m_Radius;
            f32 dot = (hit->m_Pos[0] - from.x) * line.x;
            dot += (hit->m_Pos[1] - from.y) * line.y;
            dot += (hit->m_Pos[2] - from.z) * line.z;
            f32 rate = dot * lengthSqInv;
            push.x = dir.x * rate + from.x - hit->m_Pos[0];
            push.y = dir.y * rate + from.y - hit->m_Pos[1];
            push.z = dir.z * rate + from.z - hit->m_Pos[2];
            distanceSq = push.x * push.x + push.y * push.y + push.z * push.z;
            if (distanceSq >= radiusSq) {
                continue;
            }
            f32 fromSq = (hit->m_Pos[0] - from.x) * (hit->m_Pos[0] - from.x);
            fromSq += (hit->m_Pos[1] - from.y) * (hit->m_Pos[1] - from.y);
            fromSq += (hit->m_Pos[2] - from.z) * (hit->m_Pos[2] - from.z);
            f32 toSq = (hit->m_Pos[0] - to.x) * (hit->m_Pos[0] - to.x);
            toSq += (hit->m_Pos[1] - to.y) * (hit->m_Pos[1] - to.y);
            toSq += (hit->m_Pos[2] - to.z) * (hit->m_Pos[2] - to.z);
            if (fromSq > radiusSq && toSq > radiusSq) {
                if (dot < 0.0f || dot >= lengthSq) {
                    continue;
                }
            }
            distanceSq = hit->m_Radius - fpuSqrt(distanceSq);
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
            localFrom = *(cMatrix *)hit->m_MtxInv * from;
            localTo = *(cMatrix *)hit->m_MtxInv * to;
            flat.x = localTo.x - localFrom.x;
            flat.y = 0.0f;
            flat.z = localTo.z - localFrom.z;
            localDir.x = localTo.x - localFrom.x;
            localDir.y = localTo.y - localFrom.y;
            localDir.z = localTo.z - localFrom.z;
            f32 radiusSq = hit->m_Radius * hit->m_Radius;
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
            if (push.y < 0.0f || push.y > hit->m_Length) {
                continue;
            }
            push.y = 0.0f;
            distanceSq = push.x * push.x + push.z * push.z;
            if (distanceSq >= hit->m_Radius * hit->m_Radius) {
                continue;
            }
            distanceSq = hit->m_Radius - fpuSqrt(distanceSq);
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
            from = *(cMatrix *)hit->m_Mtx * localFrom;
            to = *(cMatrix *)hit->m_Mtx * localTo;
        }
    }
    *posB = from;
    *posA = to;
}

void ClothReset(cObj *obj, CLOTH_INFO *cloth, PEN_INFO *pen) {
    const u8 *parts = cloth->m_pParts;
    for (u32 i = 0; i < cloth->m_Num; i++, parts++) {
        cParts *pParts;
        PEN_INFO *p;
        if (cloth->m_ppParts) {
            pParts = cloth->m_ppParts[*parts];
        } else {
            pParts = obj->getParts(*parts);
            p = &pen[*parts]; /* FAKE: the same once more behind the if */
        }
        p = &pen[*parts];
        p->m_Pos = pParts->m_Mtx * p->m_Ofs;
        p->m_PosOld = p->m_Pos;
        p->m_Speed.set(0.0f, 0.0f, 0.0f);
    }
}
