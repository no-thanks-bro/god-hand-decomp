#include <new>
#include "IK.h"
#include "classCFILTER_TAG.h"
#include "cCamera.h"
#include "cHeap.h"
#include "cModel.h"
#include "cObjBase.h"
#include "bit.h"
#include "capVu0.h"
#include "cCollisionScroll.h"
#include "cSubScr.h"
#include "dbObj.h"
#include "display.h"
#include "libvu0.h"
#include "fpu.h"
#include "math.h"
#include "motion.h"
#include "mtx.h"
#include "mesh.h"
#include "packet.h"
#include "Quaternion.h"
#include "range.h"
#include "Sys.h"
#include "texture.h"
#include "tim2.h"
#include "worldLight.h"

/* A piece of code for the vector unit, with the commands that load it. GUESS: the names */
struct VU_PRG {
    u32 m_Addr; /* 0x0 */
    u32 m_Num;  /* 0x4 quadwords */
};

f32 V1001[4] = {1.0f, 0.0f, 0.0f, 1.0f};
f32 V0101[4] = {0.0f, 1.0f, 0.0f, 1.0f};
f32 V0011[4] = {0.0f, 0.0f, 1.0f, 1.0f};

/* the matrices and palettes that the drawing of a frame works with */
u8 FilClutLevel[FIL_CLUT_NUM] __attribute__((aligned(128)));
u8 FilClutWork[FIL_CLUT_NUM];
u32 FilClut[FIL_CLUT_NUM];
u32 FilClutLow[FIL_CLUT_NUM];
f32 CamClipMtx[4][4];
f32 ScreenMtx[4][4];
u32 FilClutCsm[FIL_CLUT_NUM] __attribute__((aligned(16)));

/* Two pieces for each program: the code, and the commands behind it that start it.
   GUESS: the names; the number is the place in VuPrgTbl, cModel::PRG_... says what it does */
#define VU_PRG_CODE(name) extern u128 name##Code[], name##CodeEnd[], name##Start[], name##End[]
#define VU_PRG_PIECE(start, end) {(u32)start, end - start}
#define VU_PRG_OF(name) VU_PRG_PIECE(name##Code, name##CodeEnd), VU_PRG_PIECE(name##Start, name##End)
#define VU_PRG_NONE {0, 0}, {0, 0}

extern "C" {
VU_PRG_CODE(VuPrg02);
VU_PRG_CODE(VuPrg04);
VU_PRG_CODE(VuPrg10);
VU_PRG_CODE(VuPrg14);
VU_PRG_CODE(VuPrg16);
VU_PRG_CODE(VuPrg18);
VU_PRG_CODE(VuPrg24);
VU_PRG_CODE(VuPrg26);
VU_PRG_CODE(VuPrg28);
VU_PRG_CODE(VuPrg30);
VU_PRG_CODE(VuPrg32);
VU_PRG_CODE(VuPrg34);
}

static VU_PRG VuPrgTbl[] = {
    VU_PRG_NONE,
    VU_PRG_OF(VuPrg02),
    VU_PRG_OF(VuPrg04),
    VU_PRG_NONE,
    VU_PRG_NONE,
    VU_PRG_OF(VuPrg10),
    VU_PRG_NONE,
    VU_PRG_OF(VuPrg14),
    VU_PRG_OF(VuPrg16),
    VU_PRG_OF(VuPrg18),
    VU_PRG_NONE,
    VU_PRG_NONE,
    VU_PRG_OF(VuPrg24),
    VU_PRG_OF(VuPrg26),
    VU_PRG_OF(VuPrg28),
    VU_PRG_OF(VuPrg30),
    VU_PRG_OF(VuPrg32),
    VU_PRG_OF(VuPrg34)
};

/* the tag that sends one */
#define VU_PRG_TAG(no) ((DMA_TAG_REF | VuPrgTbl[no].m_Num) | DMA_ADDR(VuPrgTbl[no].m_Addr))

void bendTwoParts(cParts *pFirst, cParts *pSecond, cParts *pEnd);
void placeHand(cObjBase *pObj, cParts *pHand, const cVec &pos);

/* the parts that the motion steers, from its first tracks: MOTION_TRACK::m_Axis */
void IK::setMotion(cObjBase *pObj, MOTION_DATA *pMotion) {
    MOTION_TRACK *pTrack = pMotion->m_Track;
    m_GroundReach = 1.0f;
    pObj->m_ModelFlag &= ~cModel::MODEL_BLEND_WORLD;
    for (int i = 0; i < pObj->getPartsNum(); i++) {
        cParts *pParts = pObj->getParts(i);
        pParts->m_Length = 0.0f;
        pParts->m_PartsFlag &= ~(1 << cParts::PARTS_NO_CALC_LOCAL | 1 << cParts::PARTS_IK | 1 << cParts::PARTS_IK_PLACE | 1 << cParts::PARTS_RESET_ROT |
                                  cParts::PARTS_LINE_MASK | 1 << cParts::PARTS_IK_ON);
    }
    for (int i = 0; i < pObj->getPartsNum(); i++) {
        cParts *pFirst = pObj->getParts(i);
        cParts *pSecond = 0;
        if (pFirst) {
            pSecond = pFirst->m_pNext;
        }
        cParts *pEnd = 0;
        if (pSecond) {
            pEnd = pSecond->m_pNext;
        }
        MOTION_TRACK *p = pTrack;
        while (p->m_PartsNo != 0x7F) {
            if (p->m_PartsNo == i) {
                break;
            }
            p++;
        }
        if (p->m_Axis != 0 && pFirst != 0 && pSecond != 0 && pEnd != 0) {
            pObj->m_ModelFlag |= cModel::MODEL_BLEND_WORLD;
            pFirst->m_PartsFlag |= (1 << cParts::PARTS_IK) | (1 << cParts::PARTS_IK_PLACE);
            pEnd->m_PartsFlag |= 1 << cParts::PARTS_RESET_ROT;
            cVec line = pSecond->m_InvBasePos - pFirst->m_InvBasePos;
            VecMul(line, line, pObj->m_Scale);
            pFirst->m_Length = sqrtf(line.magnitudeSq());
            cVec axis(*(const cVec *)V0011);
            switch (p->m_Axis) {
            case 1:
                axis.x = 0.0f;
                axis.y = 0.0f;
                axis.z = 1.0f;
                break;
            case 2:
                axis.x = 0.0f;
                axis.y = 0.0f;
                axis.z = -1.0f;
                break;
            case 5:
                axis.x = 0.0f;
                axis.y = 1.0f;
                axis.z = 0.0f;
                break;
            case 6:
                axis.x = 0.0f;
                axis.y = -1.0f;
                axis.z = 0.0f;
                break;
            case 4:
                axis.x = 1.0f;
                axis.y = 0.0f;
                axis.z = 0.0f;
                break;
            case 3:
                axis.x = -1.0f;
                axis.y = 0.0f;
                axis.z = 0.0f;
                break;
            }
            if (line.y == 0.0f && line.z == 0.0f) {
                pFirst->m_PartsFlag |= cParts::PARTS_LINE_X;
            } else if (line.x == 0.0f && line.z == 0.0f) {
                pFirst->m_PartsFlag |= cParts::PARTS_LINE_Y;
            } else if (line.x == 0.0f && line.y == 0.0f) {
                pFirst->m_PartsFlag |= cParts::PARTS_LINE_Z;
            } else {
                pFirst->m_PartsFlag &= ~cParts::PARTS_LINE_MASK;
            }
            line = pEnd->m_InvBasePos - pSecond->m_InvBasePos;
            VecMul(line, line, pObj->m_Scale);
            pSecond->m_Length = sqrtf(line.magnitudeSq());
            cVec dir = (pFirst->m_InvBasePos - pEnd->m_InvBasePos).normalize();
            Quaternion rot;
            rot.SetCoordinateRotationZ(dir, axis);
            rot.Inverse();
            pFirst->m_BoneRot = rot;
            pFirst->m_JointAxis = rot.Rotate(cVec(*(const cVec *)V1001));
        }
    }
}

/* bends the chains of the model so that they end where the motion has them, feet not under the ground */
void IK::InverseKinematics(cObjBase *pObj) {
    cMatrix inv;
    cVec move = *pObj->m_pPos - pObj->m_PosOld;
    for (cParts *pFirst = pObj->m_pNext; pFirst; pFirst = pFirst->m_pNext) {
        if (isFlag(pFirst->m_PartsFlag, 1 << cParts::PARTS_IK) && isFlagClear(pFirst->m_PartsFlag, 1 << cParts::PARTS_IK_OFF) &&
            isFlag(pFirst->m_PartsFlag, 1 << cParts::PARTS_IK_ON)) {
            bitOff(pFirst->m_PartsFlag, cParts::PARTS_IK_ON);
            cParts *pSecond = pFirst->m_pNext;
            cParts *pEnd = pSecond->m_pNext;
            cVec target;
            if (pEnd->m_PartsFlag & (1 << cParts::PARTS_IK_LOCAL)) {
                sceVu0ApplyMatrix(target, pObj->m_Mtx, *pEnd->m_pLocalPos);
            } else {
                target = (pFirst->m_PartsFlag & (1 << cParts::PARTS_IK_PLACE)) ? *pEnd->m_pNext->m_pPos : *pEnd->m_pPos;
            }
            if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_DRAW_IK)) {
                drawLocator(pObj->m_Mtx, 0.3f);
                Circle_line2(target, 0.1f, 0x809314FF, true, 1);
            }
            if (pObj->m_IKFlag >= 0) {
                int isHit;
                {
                    cVec hit(target);
                    cVec from(target);
                    cVec to(target);
                    from.y = to.y = pObj->m_pPos->y;
                    from.y += (pFirst->m_Length + pSecond->m_Length) * 0.6f;
                    to.y -= m_GroundReach * pSecond->m_WorldScale.y + pEnd->m_pLocalPos->y * pObj->m_Scale.y;
                    isHit = ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_FLOOR, 0, 0, 0, 0, 0, 0, 0, true);
                    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_DRAW_IK)) {
                        Circle_line2(hit, 0.15f, 0x8000FFFF, true, 1);
                        drawArrow3D(hit, hit + cVec(0.0f, pEnd->m_pLocalPos->y, 0.0f), 0.0f, 0x8000FFFF);
                    }
                    if (!(pObj->m_IKFlag & cModel::IK_NO_LIFT)) {
                        f32 lift = hit.y - target.y + pEnd->m_pLocalPos->y * pObj->m_Scale.y;
                        lift -= pFirst->m_FootLift;
                        if (fpuAbs(move.y) <= 0.01f) {
                            if (lift >= 0.0f) {
                                lift *= 0.28f;
                            } else {
                                lift *= 0.7f;
                            }
                        }
                        pFirst->m_FootLift += limit2(lift, -0.3f, 0.15f);
                        target.y += pFirst->m_FootLift - pEnd->m_pLocalPos->y * pObj->m_Scale.y;
                    } else {
                        target.y = hit.y;
                        pFirst->m_FootLift = 0.0f;
                    }
                }
                if (isHit) {
                    cVec foot;
                    foot.x = target.x;
                    foot.y = target.y + pEnd->m_pLocalPos->y * pObj->m_Scale.y;
                    foot.z = target.z;
                    if (target.y < target.y + pEnd->m_pLocalPos->y) {
                        target.y = foot.y;
                    }
                }
            }
            if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_DRAW_IK)) {
                Circle_line2(target, 0.2f, 0x80FFBF00, true, 1);
            }
            if (pFirst->m_PartsFlag & (1 << cParts::PARTS_IK_PLACE)) {
                placeHand(pObj, pEnd, target);
            } else {
                sceVu0MulMatrix(pEnd->m_Mtx, pObj->m_Mtx, pEnd->m_LocalMtx);
                *pEnd->m_pPos = target;
                sceVu0InversMatrix(inv, pEnd->m_pParentParts->m_Mtx);
                sceVu0MulMatrix(pEnd->m_LocalMtx, inv, pEnd->m_Mtx);
            }
            bendTwoParts(pFirst, pSecond, pEnd);
            sceVu0InversMatrix(inv, pFirst->m_pParentParts->m_Mtx);
            cVec pos(*pFirst->m_pLocalPos);
            sceVu0MulMatrix(pFirst->m_LocalMtx, inv, pFirst->m_Mtx);
            *pFirst->m_pLocalPos = pos;
            MtxGetRotVec(pFirst->m_Rot, pFirst->m_LocalMtx, 0);
            pFirst->calcLocalMtx();
            sceVu0InversMatrix(inv, pSecond->m_pParentParts->m_Mtx);
            pos = *pSecond->m_pLocalPos;
            sceVu0MulMatrix(pSecond->m_LocalMtx, inv, pSecond->m_Mtx);
            *pSecond->m_pLocalPos = pos;
            MtxGetRotVec(pSecond->m_Rot, pSecond->m_LocalMtx, 0);
            pSecond->calcLocalMtx();
            if (pFirst->m_PartsFlag & (1 << cParts::PARTS_IK_PLACE)) {
                cVec hand = pSecond->m_InvBasePos - pEnd->m_InvBasePos;
                sceVu0ApplyMatrix(hand, pEnd->m_pParentParts->m_Mtx, hand);
                *pEnd->m_pPos = hand;
                pEnd->m_pPos->w = 1.0f;
                sceVu0InversMatrix(inv, pEnd->m_pParentParts->m_Mtx);
                sceVu0MulMatrix(pEnd->m_LocalMtx, inv, pEnd->m_Mtx);
                MtxGetRotVec(pEnd->m_Rot, pEnd->m_LocalMtx, 0);
                pEnd->calcLocalMtx();
                bitOff(pEnd->m_PartsFlag, cParts::PARTS_IK_LOCAL);
            } else {
                sceVu0InversMatrix(inv, pEnd->m_pParentParts->m_Mtx);
                sceVu0MulMatrix(pEnd->m_LocalMtx, inv, pEnd->m_Mtx);
                bitOff(pEnd->m_PartsFlag, cParts::PARTS_IK_LOCAL);
            }
            if (pFirst->m_PartsFlag & (1 << cParts::PARTS_IK_PLACE)) {
                cParts *pHand = pEnd->m_pNext;
                pHand->calcLocalMtx();
                pHand->calcWorldMtx(pObj->m_ModelFlag);
            }
        }
    }
}

/* turns both parts so that the end of the second one lies at the place of pEnd. GUESS: the name */
void bendTwoParts(cParts *pFirst, cParts *pSecond, cParts *pEnd) {
    f32 dist = sqrtf((*pFirst->m_pPos - *pEnd->m_pPos).magnitudeSq());
    f32 length = dist;
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_DRAW_IK)) {
        length = -(Sys.m_Pad[1].m_RawLy - 128.0f) / 128.0f * dist + dist;
    }
    f32 angFirst = 0.0f;
    f32 angSecond = 0.0f;
    if (length < pFirst->m_Length + pSecond->m_Length) {
        f32 cosFirst = (pFirst->m_Length * pFirst->m_Length + length * length - pSecond->m_Length * pSecond->m_Length) / (2.0f * pFirst->m_Length * length);
        f32 cosSecond = (length * length + pSecond->m_Length * pSecond->m_Length - pFirst->m_Length * pFirst->m_Length) / (2.0f * length * pSecond->m_Length);
        angFirst = capVu0Acos(limit2(cosFirst, -1.0f, 1.0f));
        angSecond = capVu0Acos(limit2(cosSecond, -1.0f, 1.0f));
    }
    cVec axis = pFirst->m_BoneRot.Rotate(cVec(*(const cVec *)V1001));
    Quaternion rot;
    {
        cVec dir;
        capVu0ApplyMatrixXYZ(dir, pFirst->m_Mtx, axis);
        dir = dir.normalize();
        cVec to = (*pEnd->m_pPos - *pFirst->m_pPos).normalize();
        if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_DRAW_IK)) {
            Circle_line2(*pFirst->m_pPos, 0.2f, 0x808CE6F0, true, 1);
            Circle_line2(*pSecond->m_pPos, 0.2f, 0x80998877, true, 1);
            Circle_line2(*pEnd->m_pPos, 0.2f, 0x80FACE87, true, 1);
        }
        rot.SetCoordinateRotationXZ(dir, to);
        if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_DRAW_IK)) {
            drawArrow(*pFirst->m_pPos, *pFirst->m_pPos + dir, 0x807FFF00);
            drawArrow(*pFirst->m_pPos, *pFirst->m_pPos + to, 0x807FFF00);
        }
    }
    rot = rot * pFirst->m_BoneRot;
    Quaternion turn(axis, -angFirst);
    cVec pos(*pFirst->m_pPos);
    MtxInitRotQuaternion(pFirst->m_Mtx, rot * turn);
    *pFirst->m_pPos = pos;
    turn.SetRotationAxis(axis, angSecond);
    MtxInitRotQuaternion(pSecond->m_Mtx, rot * turn);
    sceVu0ApplyMatrix(*pSecond->m_pPos, pFirst->m_Mtx, *pSecond->m_pLocalPos);
}

/* the hand at the end of a chain comes to pos. GUESS: the name */
void placeHand(cObjBase *pObj, cParts *pHand, const cVec &pos) {
    cMatrix inv;
    cParts *pNext = pHand->m_pNext;
    sceVu0MulMatrix(pHand->m_Mtx, pObj->m_Mtx, pHand->m_LocalMtx);
    capVu0ApplyMatrixXYZ(*pHand->m_pPos, pHand->m_Mtx, *pNext->m_pLocalPos);
    cVec move = pos - *pHand->m_pPos;
    *pHand->m_pPos = move;
    sceVu0InversMatrix(inv, pHand->m_pParentParts->m_Mtx);
    sceVu0MulMatrix(pHand->m_LocalMtx, inv, pHand->m_Mtx);
    pNext->calcWorldMtx(pObj->m_ModelFlag);
}

void Trans_Clipmatrix_set() {
    f32 dist = tanf(CamWork()->m_Fov * PI / 360.0f);
    f32 scaleY = DISPLAY_SCALE_Y;
    f32 scaleX = DisplayW() / 640.0f;
    dist = DISPLAY_HF / scaleY * 0.5f / dist;
    f32 w = 51.2f / dist;
    f32 h = 44.8f / dist;
    f32 z = 2031585.0f / (2.0f * CamWork()->m_Fov) * 2.0f;
    f32 zNear = 0.1f;
    f32 center = 2048.0f;
    f32 maxW = 1.0f;
    f32 zMin = -z;
    sceVu0CopyMatrix(CamClipMtx, CamWork()->m_ClipMtx);
    sceVu0InversMatrix(ScreenMtx, CamClipMtx);
    sceVu0UnitMatrix(ScreenMtx);
    ScreenMtx[0][0] = dist * scaleX * w / zNear;
    ScreenMtx[1][1] = dist * scaleY * h / zNear;
    ScreenMtx[2][2] = (zMin + maxW) * 0.5f;
    ScreenMtx[3][0] = center;
    ScreenMtx[3][1] = center;
    ScreenMtx[3][2] = (z + maxW) * 0.5f;
    ScreenMtx[3][3] = maxW;
}

/* The fog between two depths, for the program that draws the mesh. GUESS: the names */
/* for a depth that is z / w */
inline void setFogDepth(MESH::VU_PACKET *pVu, f32 zNear, f32 zFar) {
    pVu->mtx[0][3] = ((zFar + zNear) * -255.0f / (zFar - zNear) + 255.0f) * 0.5f;
    pVu->mtx[1][3] = zFar * zNear * 255.0f / (zFar - zNear);
}

/* for a depth that is w */
inline void setFogRate(MESH::VU_PACKET *pVu, f32 zNear, f32 zFar) {
    pVu->mtx[0][3] = zNear / (zFar - zNear) * 255.0f + 255.0f;
    pVu->mtx[1][3] = -255.0f / (zFar - zNear);
}

void updateMeshPacket(cModel *pModel, MESH *pMesh) {
    int frame = Sys.m_FrameNo & 1;
    if (pMesh->m_Flag & MESH::NO_DISP) {
        return;
    }
    MESH::VU_PACKET *pVu = &pMesh->m_Vu[frame];
    sceVu0CopyMatrix(pVu->clipMtx, ScreenMtx);
    sceVu0FVECTOR color;
    color[0] = pModel->m_Color.x * pMesh->m_Color.r;
    color[1] = pModel->m_Color.y * pMesh->m_Color.g;
    color[2] = pModel->m_Color.z * pMesh->m_Color.b;
    color[3] = pModel->m_Color.w * pMesh->m_Color.a * (pModel->m_Alpha / 255.0f) * (pModel->m_AlphaFar / 255.0f) * (pModel->m_AlphaNear / 255.0f);
    if ((pMesh->m_Flag & MESH::NO_LIGHT) || bitCk(Sys.m_Flag58c, cSys::NO598_NO_LIGHT)) {
        pVu->texMtx[3] = color;
    } else if (pModel->m_ModelFlag & cModel::MODEL_800000) {
        World_light_work.setLightMatrix(pModel, *(cMatrix *)pVu->mtx, *(cMatrix *)pVu->texMtx, *pModel->m_pPos, *(cVec *)color, pModel->m_LightAreaNo);
    } else {
        cVec pos(*pModel->m_pPos);
        World_light_work.setLightColor(*(cMatrix *)pVu->mtx, *(cMatrix *)pVu->texMtx, pos, *(cVec *)color);
    }
    if (pModel->m_ModelFlag & cModel::MODEL_80000) {
        pVu->texMtx[3] = color;
    }
    if (pMesh->m_pInfo->m_Flag & MESH_INFO::EXTRA_ENV_MAP) {
        memcpy(pVu->texMtx[0], CamWork()->m_Pos.v, sizeof(f32) * 3);
        sceVu0CopyMatrix(pVu->mtx, pModel->m_Mtx);
    }
    if (pModel->m_PrgNo != cModel::PRG_CLIP_TEX_MTX && pModel->m_PrgNo != cModel::PRG_CLIP_CENTI_TEX_MTX) {
        sceVu0FVECTOR scroll = {pMesh->m_ScrollU, pMesh->m_ScrollV, 0.0f, 1.0f};
        pVu->texMtx[2] = scroll;
    }
    if (pMesh->m_Flag & MESH::MESH_8000) {
        sceVu0UnitMatrix(pVu->mtx);
    }
    if (pModel->m_FogType == cModel::FOG_TYPE_ROOM) {
        if ((pMesh->m_Flag & MESH::FOG_OFF) || bitCk(Sys.m_Flag58c, cSys::NO58C_NO_FOG)) {
            setFogDepth(pVu, 3000000.0f, 4000000.0f);
        } else if (pMesh->m_Flag & MESH::FOG_4) {
            f32 zNear = World_light_work.m_Near4;
            f32 zFar = World_light_work.m_Far4;
            setFogDepth(pVu, zNear, zFar);
            pModel->m_pPacket[frame]->m_FogCol = SCE_GS_SET_FOGCOL(World_light_work.m_R4, World_light_work.m_G4, World_light_work.m_B4);
            setFogRate(pVu, zNear, zFar);
        } else if (pMesh->m_Flag & MESH::FOG_2) {
            f32 zNear = World_light_work.m_Near2;
            f32 zFar = World_light_work.m_Far2;
            setFogDepth(pVu, zNear, zFar);
            pModel->m_pPacket[frame]->m_FogCol = SCE_GS_SET_FOGCOL(World_light_work.m_R2, World_light_work.m_G2, World_light_work.m_B2);
            setFogRate(pVu, zNear, zFar);
        } else if (pMesh->m_Flag & MESH::FOG_3) {
            f32 zNear = World_light_work.m_Near3;
            f32 zFar = World_light_work.m_Far3;
            setFogDepth(pVu, zNear, zFar);
            pModel->m_pPacket[frame]->m_FogCol = SCE_GS_SET_FOGCOL(World_light_work.m_R3, World_light_work.m_G3, World_light_work.m_B3);
            setFogRate(pVu, zNear, zFar);
        } else if (pMesh->m_Flag & MESH::FOG_5) {
            f32 zNear = World_light_work.m_Near5;
            f32 zFar = World_light_work.m_Far5;
            setFogDepth(pVu, zNear, zFar);
            pModel->m_pPacket[frame]->m_FogCol = SCE_GS_SET_FOGCOL(World_light_work.m_R5, World_light_work.m_G5, World_light_work.m_B5);
            setFogRate(pVu, zNear, zFar);
        } else {
            World_light_work.getFogRate((cVec *)pVu->mtx, &pModel->m_pPacket[frame]->m_FogCol);
        }
    } else {
        if (pModel->m_FogType == cModel::FOG_TYPE_BLACK) {
            pModel->m_pPacket[frame]->m_FogCol = SCE_GS_SET_FOGCOL(ModelFogBlack.r, ModelFogBlack.g, ModelFogBlack.b);
            pVu->mtx[0][3] = (getModelFogNear() / (getModelFogFar() - getModelFogNear()) + 1.0f) * 255.0f;
            pVu->mtx[1][3] = -255.0f / (getModelFogFar() - getModelFogNear());
        }
        if (pModel->m_FogType == cModel::FOG_TYPE_WHITE) {
            pModel->m_pPacket[frame]->m_FogCol = SCE_GS_SET_FOGCOL(ModelFogWhite.r, ModelFogWhite.g, ModelFogWhite.b);
            pVu->mtx[0][3] = (getModelFogNear() / (getModelFogFar() - getModelFogNear()) + 1.0f) * 255.0f;
            pVu->mtx[1][3] = -255.0f / (getModelFogFar() - getModelFogNear());
        }
    }
}

void updateMeshPacketSkin(cModel *pModel, MESH *pMesh) {
    int frame = Sys.m_FrameNo & 1;
    if (pMesh->m_Flag & MESH::NO_DISP) {
        return;
    }
    MESH::VU_PACKET *pVu = &pMesh->m_Vu[frame];
    cVec color;
    color.x = pModel->m_Color.x * pMesh->m_Color.r;
    color.y = pModel->m_Color.y * pMesh->m_Color.g;
    color.z = pModel->m_Color.z * pMesh->m_Color.b;
    color.w = pModel->m_Color.w * pMesh->m_Color.a * (pModel->m_Alpha / 255.0f) * (pModel->m_AlphaFar / 255.0f) * (pModel->m_AlphaNear / 255.0f);
    if (pMesh->m_Flag & MESH::NO_LIGHT) {
        pVu->mtx[3] = color.v;
        pVu->texMtx[0] = V0001;
        pVu->texMtx[1] = V0001;
        pVu->texMtx[2] = V0001;
        pVu->texMtx[3] = V1111;
        pVu->mtx[0] = V0001;
        pVu->mtx[1] = V0001;
        pVu->mtx[2] = V0001;
    } else if (pMesh->m_Flag2 & MESH::SCR_LIGHT) {
        pVu->mtx[3] = color.v;
        pVu->texMtx[0] = V0001;
        pVu->texMtx[1] = V0001;
        pVu->texMtx[2] = V0001;
        sceVu0MulVector(pVu->texMtx[3], World_light_work.m_ScrColor, color);
        pVu->mtx[0] = V0001;
        pVu->mtx[1] = V0001;
        pVu->mtx[2] = V0001;
    } else if (pModel->m_ModelFlag & cModel::MODEL_800000) {
        cVec pos(*pModel->m_pPos);
        World_light_work.setLightColor(*(cMatrix *)pVu->mtx, *(cMatrix *)pVu->texMtx, pos, color);
    } else {
        World_light_work.setLightMatrix(pModel, *(cMatrix *)pVu->mtx, *(cMatrix *)pVu->texMtx, *pModel->m_pPos, color, pModel->m_LightAreaNo);
    }
    if (pModel->m_ModelFlag & cModel::MODEL_80000) {
        pVu->texMtx[3] = V0000;
    }
    if ((pMesh->m_Flag & MESH::HIGHLIGHT) && color.w == 1.0f) {
        sceVu0FVECTOR scroll = {pMesh->m_ScrollU, pMesh->m_ScrollV, 0.0f, 1.0f};
        pVu->clipMtx[3] = scroll;
        cVec half = ((CamWork()->m_Pos - *pModel->m_pPos).normalize() - World_light_work.m_HighlightDir).normalize();
        memcpy(pVu->clipMtx[0], half.v, sizeof(f32) * 3);
        *(u16 *)pVu->clipMtx[2] = pMesh->m_pInfo->m_Highlight;
        f32 rate = pMesh->m_pInfo->m_HighlightRate * 2.0f / 15.0f;
        f32 light = (World_light_work.m_HighlightColor.x + World_light_work.m_HighlightColor.y + World_light_work.m_HighlightColor.z) / 3.0f;
        pVu->texMtx[3][3] *= rate * 0.5f * light;
    } else if ((pMesh->m_Flag & MESH::ENV_MAP) && Sys.m_pEnv) {
        memcpy(pVu->clipMtx[0], CamWork()->m_Pos.v, sizeof(f32) * 3);
    } else if (!(pMesh->m_Flag & MESH::NO_TEX_SCROLL)) {
        sceVu0FVECTOR scroll = {pMesh->m_ScrollU, pMesh->m_ScrollV, 0.0f, 1.0f};
        pVu->clipMtx[3] = scroll;
    }
    if (pModel->m_ModelFlag & cModel::MODEL_2000) {
        sceVu0CopyMatrix(pVu->clipMtx, ScreenMtx);
    }
    if ((pMesh->m_Flag & MESH::FOG_OFF) || bitCk(Sys.m_Flag58c, cSys::NO58C_NO_FOG)) {
        pModel->m_pPacket[frame]->m_FogCol = 0;
        pVu->mtx[1][3] = 255.0f;
    } else {
        World_light_work.getFogColor((cVec *)pVu->mtx, &pModel->m_pPacket[frame]->m_FogCol, pModel->m_OtNo * 0.1f);
    }
}

void *makeMeshPacketSkin(MESH *pMesh, void *pBuf, cHeap *pHeap) {
    pMesh->m_ScrollU = 0.0f;
    pMesh->m_ScrollV = 0.0f;
    pMesh->m_Color.r = 1.0f;
    pMesh->m_Color.g = 1.0f;
    pMesh->m_Color.b = 1.0f;
    pMesh->m_Color.a = 1.0f;
    for (u32 frame = 0; frame < MESH::FRAME_NUM; frame++) {
        MESH::GS_PACKET *pGs = &pMesh->m_Gs[frame];
        MESH::VU_PACKET *pVu = &pMesh->m_Vu[frame];
        sceVu0UnitMatrix(pVu->mtx);
        sceVu0UnitMatrix(pVu->clipMtx);
        pGs->vu.dma = DMA_ADDR(pVu) | DMA_TAG_REF | 13;
        pGs->vu.vif[0] = VIF1_NOP;
        pGs->vu.vif[1] = VIF1_NOP;
        pVu->vif[0] = VIF1_NOP;
        pVu->vif[1] = VIF1_NOP;
        pVu->vif[2] = VIF1_STCYCL | VIF1_CYCLE(4, 4);
        pVu->vif[3] = VIF1_UNPACK_V4_32 | 12 << 16 | 200;
        pGs->direct.dma = DMA_TAG_CNT | 5;
        pGs->direct.vif[0] = VIF1_NOP;
        pGs->direct.vif[1] = VIF1_DIRECT | 5;
        pGs->gif = SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1);
        pGs->gifRegs[0] = SCE_GIF_PACKED_AD;
        pGs->gifRegs[1] = 0;
        if (pMesh->m_Flag & MESH::SORT_ALPHA) {
            pGs->test = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL);
        } else {
            pGs->test = SCE_GS_SET_TEST(0, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL);
        }
        pGs->testAddr = SCE_GS_TEST_1;
        pGs->tex1 = SCE_GS_SET_TEX1(0, 0, 1, 5, 1, 0, -200);
        pGs->tex1Addr = SCE_GS_TEX1_1;
        if (pMesh->m_Flag & MESH::SORT_ALPHA) {
            pGs->alpha = SCE_GS_SET_ALPHA(0, 1, 0, 1, 128);
        } else {
            pGs->alpha = SCE_GS_SET_ALPHA(2, 2, 2, 0, 128);
        }
        pGs->alphaAddr = SCE_GS_ALPHA_1;
        pGs->clamp = 0;
        pGs->clampAddr = SCE_GS_CLAMP_1;
        pGs->prg[0].dma = DMA_TAG_CNT;
        pGs->prg[0].vif[0] = VIF1_NOP;
        pGs->prg[0].vif[1] = VIF1_NOP;
        pGs->prg[1].dma = DMA_TAG_CNT;
        pGs->prg[1].vif[0] = VIF1_NOP;
        pGs->prg[1].vif[1] = VIF1_NOP;
        pGs->tex.dma = DMA_ADDR(pBuf) | DMA_TAG_CALL;
        pGs->tex.vif[0] = VIF1_NOP;
        pGs->tex.vif[1] = VIF1_NOP;
        cMeshData data(pMesh->m_pData);
        int num = pMesh->m_PartNum = data.getPartNum();
        if (num > 16) {
            return 0;
        }
        int part = 0;
        do {
            pBuf = makeMeshTexPacketSkin(pMesh, pBuf, part, frame);
            pMesh->m_pTex[frame][part]->next.dma = DMA_ADDR(pBuf) | DMA_TAG_NEXT;
            pMesh->m_pTex[frame][part]->next.vif[0] = VIF1_NOP;
            pMesh->m_pTex[frame][part]->next.vif[1] = VIF1_NOP;
            part++;
        } while (--num);
        pMesh->m_pTex[frame][part - 1]->next.dma = DMA_TAG_RET;
        pMesh->m_pTex[frame][part - 1]->next.vif[0] = VIF1_NOP;
        pMesh->m_pTex[frame][part - 1]->next.vif[1] = VIF1_NOP;
        pGs->last.dma = DMA_TAG_END;
        pGs->last.vif[0] = VIF1_NOP;
        pGs->last.vif[1] = VIF1_FLUSH;
    }
    return pBuf;
}

void *makeMeshTexPacketSkin(MESH *pMesh, void *pBuf, int part, int frame) {
    pMesh->m_pTex[frame][part] = (MESH::TEX_PACKET *)pBuf;
    MESH::TEX_PACKET *pTex = (MESH::TEX_PACKET *)pBuf;
    pTex->head.dma = DMA_TAG_CNT | 2;
    pTex->head.vif[0] = VIF1_FLUSH;
    pTex->head.vif[1] = VIF1_DIRECT | 2;
    pTex->gif = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    pTex->gifRegs[0] = SCE_GIF_PACKED_AD;
    pTex->gifRegs[1] = 0;
    cMeshData data(pMesh->m_pData);
    cMeshPart meshPart(data.getPart(part));
    pTex->tex0Bits = TexWork[pMesh->m_TexWorkTop + meshPart.getTexNo()].tex0;
    pTex->tex0Addr = SCE_GS_TEX0_1;
    pBuf = pTex + 1;
    pTex->head.dma = DMA_ADDR(pBuf) | DMA_TAG_CALL | 2;
    pBuf = makeMeshVertexPacketSkin(pMesh, pBuf, part, frame);
    *(u128 *)((PACKET_TAG *)pBuf - 1) = 0;
    ((PACKET_TAG *)pBuf)[-1].dma = DMA_TAG_RET;
    ((PACKET_TAG *)pBuf)[-1].vif[0] = VIF1_NOP;
    ((PACKET_TAG *)pBuf)[-1].vif[1] = VIF1_NOP;
    return pBuf;
}

/* the registers of a vertex: ST, RGBAQ, XYZF2 */
enum { GIF_VERTEX_REGS = 0x412 };

/* num: vertices */
static inline u64 getVertexGif(u32 num, u64 tag) {
    return (num | 0x8000) | tag;
}

void *makeMeshVertexPacketSkin(MESH *pMesh, void *pBuf, int part, int frame) {
    PACKET_TAG *p = (PACKET_TAG *)pBuf;
    cMeshData data(pMesh->m_pData);
    cMeshPart meshPart(data.getPart(part));
    const u8 *pVertex = (const u8 *)meshPart.getVertex();
    const u8 *pNormal = (const u8 *)meshPart.getNormal();
    const u8 *pSt = (const u8 *)meshPart.getSt();
    const u8 *pWeight = (const u8 *)meshPart.getWeight();
    const u8 *pColor = (const u8 *)meshPart.getColor();
    int rest = meshPart.getVertexNum();
    do {
        u32 num;
        if (rest >= 26) {
            num = 26;
        } else {
            num = rest;
        }
        p->set(DMA_TAG_CNT | 2, VIF1_STCYCL | VIF1_CYCLE(4, 4), VIF1_UNPACK_V4_32 | 2 << 16 | VIF1_UNPACK_TOPS);
        p++;
        /* GUESS: the last part or not; the game still asks it here, but both have the same tag */
        if (rest <= 26) {
            p->dma = getVertexGif(num, SCE_GIF_SET_TAG(0, 0, 1, 0x7C, SCE_GIF_PACKED, 3));
        } else {
            p->dma = getVertexGif(num, SCE_GIF_SET_TAG(0, 0, 1, 0x7C, SCE_GIF_PACKED, 3));
        }
        p->setVif(GIF_VERTEX_REGS, 0);
        p++;
        p->set(getVertexGif(num, SCE_GIF_SET_TAG(0, 0, 1, 0x7D, SCE_GIF_PACKED, 3)), GIF_VERTEX_REGS, 0);
        p++;
        num += 7;
        num /= 8;
        p->dma = dmaRef(pVertex, num * 8);
        p->vif[0] = VIF1_STCYCL | VIF1_CYCLE(6, 1);
        p->vif[1] = vif1Unpack(VIF1_UNPACK_V4_32 | VIF1_UNPACK_TOPS | 2, num * 8);
        p++;
        p->set(dmaRef(pNormal, num * 2), VIF1_STCYCL | VIF1_CYCLE(6, 1), vif1Unpack(VIF1_UNPACK_V4_8 | VIF1_UNPACK_TOPS | 7, num * 8));
        p++;
        p->set(dmaRef(pColor, num * 2), VIF1_STCYCL | VIF1_CYCLE(6, 1), vif1Unpack(VIF1_UNPACK_V4_8 | VIF1_UNPACK_TOPS | VIF1_UNPACK_USN | 3, num * 8));
        p++;
        p->set(dmaRef(pSt, num * 2), VIF1_STCYCL | VIF1_CYCLE(6, 1), vif1Unpack(VIF1_UNPACK_V2_16 | VIF1_UNPACK_TOPS | 4, num * 8));
        p++;
        p->set(dmaRef(pWeight, num * 4), VIF1_STCYCL | VIF1_CYCLE(6, 2), VIF1_UNPACK_V4_8 | VIF1_UNPACK_TOPS | VIF1_UNPACK_USN | 5 | num * 16 << 16);
        p++;
        p->set(DMA_TAG_REF, VIF1_MSCNT, VIF1_STCYCL | VIF1_CYCLE(4, 4));
        p++;
        rest -= 24;
        pVertex += 24 * 16;
        pNormal += 24 * 4;
        pSt += 24 * 4;
        pWeight += 24 * 8;
        pColor += 24 * 4;
    } while (rest > 0);
    *(u128 *)p = 0;
    p->set(DMA_TAG_END, VIF1_NOP, VIF1_NOP);
    return p + 1;
}

int getMeshPacketSizeSkin(MESH *pMesh) {
    cMeshData data(pMesh->m_pData);
    int num = pMesh->m_PartNum = data.getPartNum();
    if (num > 16) {
        return 0;
    }
    int part = 0;
    int size = 0;
    do {
        size += getMeshTexPacketSizeSkin(pMesh, part++) * 2;
    } while (--num);
    return size;
}

int getMeshTexPacketSizeSkin(MESH *pMesh, int part) {
    return getMeshVertexPacketSizeSkin(pMesh, part) + sizeof(MESH::TEX_PACKET);
}

int getMeshVertexPacketSizeSkin(MESH *pMesh, int part) {
    cMeshData data(pMesh->m_pData);
    cMeshPart meshPart(data.getPart(part));
    int num;
    if (meshPart.getVertexNum() % 24) {
        num = meshPart.getVertexNum() / 24 + 1;
    } else {
        num = meshPart.getVertexNum() / 24;
    }
    num *= 9 * sizeof(PACKET_TAG);
    return num + sizeof(PACKET_TAG);
}

int getMeshPacketSize(MESH *pMesh) {
    cMeshData data(pMesh->m_pData);
    int num = pMesh->m_PartNum = data.getPartNum();
    if (num > 16) {
        return 0;
    }
    int part = 0;
    int size = 0;
    do {
        size += getMeshTexPacketSize(pMesh, part++) * 2;
    } while (--num);
    return size;
}

int getMeshTexPacketSize(MESH *pMesh, int part) {
    return getMeshVertexPacketSize(pMesh, part) + sizeof(MESH::TEX_PACKET);
}

int getMeshVertexPacketSize(MESH *pMesh, int part) {
    cMeshData data(pMesh->m_pData);
    cMeshPart meshPart(data.getPart(part));
    int num;
    if (meshPart.getVertexNum() % 24) {
        num = meshPart.getVertexNum() / 24 + 1;
    } else {
        num = meshPart.getVertexNum() / 24;
    }
    num *= 7 * sizeof(PACKET_TAG);
    return num + sizeof(PACKET_TAG);
}

void *makeMeshPacket(MESH *pMesh, void *pBuf, cHeap *pHeap) {
    pMesh->m_ScrollU = 0.0f;
    pMesh->m_ScrollV = 0.0f;
    pMesh->m_Color.r = 1.0f;
    pMesh->m_Color.g = 1.0f;
    pMesh->m_Color.b = 1.0f;
    pMesh->m_Color.a = 1.0f;
    for (int frame = 0; frame < MESH::FRAME_NUM; frame++) {
        MESH::GS_PACKET *pGs = &pMesh->m_Gs[frame];
        MESH::VU_PACKET *pVu = &pMesh->m_Vu[frame];
        sceVu0UnitMatrix(pVu->mtx);
        sceVu0UnitMatrix(pVu->clipMtx);
        pGs->vu.dma = DMA_ADDR(pVu) | DMA_TAG_REF | 13;
        pGs->vu.vif[0] = VIF1_NOP;
        pGs->vu.vif[1] = VIF1_NOP;
        pVu->vif[0] = VIF1_NOP;
        pVu->vif[1] = VIF1_NOP;
        pVu->vif[2] = VIF1_STCYCL | VIF1_CYCLE(4, 4);
        pVu->vif[3] = VIF1_UNPACK_V4_32 | 12 << 16 | 8;
        pGs->direct.dma = DMA_TAG_CNT | 5;
        pGs->direct.vif[0] = VIF1_NOP;
        pGs->direct.vif[1] = VIF1_DIRECT | 5;
        pGs->gif = SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1);
        pGs->gifRegs[0] = SCE_GIF_PACKED_AD;
        pGs->gifRegs[1] = 0;
        int ztst = (pMesh->m_Flag & MESH::TEST_ALWAYS) ? 1 : 2;
        if (pMesh->m_Flag & MESH::SORT_ALPHA) {
            pGs->test = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 1, 0, 0, 0, 1, ztst);
        } else if (!(pMesh->m_Flag & MESH::TEST_OFF)) {
            pGs->test = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 127, 0, 0, 0, 1, ztst);
        } else {
            pGs->test = SCE_GS_SET_TEST(0, SCE_GS_ALPHA_GREATER, 1, 0, 0, 0, 1, ztst);
        }
        pGs->testAddr = SCE_GS_TEST_1;
        pGs->tex1 = SCE_GS_SET_TEX1(0, 0, 1, 5, 1, 0, -200);
        pGs->tex1Addr = SCE_GS_TEX1_1;
        pGs->alpha = SCE_GS_SET_ALPHA(0, 1, 0, 1, 128);
        pGs->alphaAddr = SCE_GS_ALPHA_1;
        pGs->clamp = 0;
        pGs->clampAddr = SCE_GS_CLAMP_1;
        pGs->prg[0].dma = DMA_TAG_CNT;
        pGs->prg[0].vif[0] = VIF1_NOP;
        pGs->prg[0].vif[1] = VIF1_NOP;
        pGs->prg[1].dma = DMA_TAG_CNT;
        pGs->prg[1].vif[0] = VIF1_NOP;
        pGs->prg[1].vif[1] = VIF1_NOP;
        pGs->tex.dma = DMA_ADDR(pBuf) | DMA_TAG_CALL;
        pGs->tex.vif[0] = VIF1_NOP;
        pGs->tex.vif[1] = VIF1_NOP;
        cMeshData data(pMesh->m_pData);
        int num = pMesh->m_PartNum = data.getPartNum();
        if (num > 16) {
            return 0;
        }
        int part = 0;
        do {
            pBuf = makeMeshTexPacket(pMesh, pBuf, part, frame);
            pMesh->m_pTex[frame][part]->next.dma = DMA_ADDR(pBuf) | DMA_TAG_NEXT;
            pMesh->m_pTex[frame][part]->next.vif[0] = VIF1_NOP;
            pMesh->m_pTex[frame][part]->next.vif[1] = VIF1_NOP;
            part++;
        } while (--num);
        pMesh->m_pTex[frame][part - 1]->next.dma = DMA_TAG_RET;
        pMesh->m_pTex[frame][part - 1]->next.vif[0] = VIF1_NOP;
        pMesh->m_pTex[frame][part - 1]->next.vif[1] = VIF1_NOP;
        pGs->last.dma = DMA_TAG_END;
        pGs->last.vif[0] = VIF1_NOP;
        pGs->last.vif[1] = VIF1_FLUSH;
    }
    return pBuf;
}

void *makeMeshTexPacket(MESH *pMesh, void *pBuf, int part, int frame) {
    pMesh->m_pTex[frame][part] = (MESH::TEX_PACKET *)pBuf;
    MESH::TEX_PACKET *pTex = (MESH::TEX_PACKET *)pBuf;
    pTex->head.dma = DMA_TAG_CNT | 2;
    pTex->head.vif[0] = VIF1_FLUSH;
    pTex->head.vif[1] = VIF1_DIRECT | 2;
    pTex->gif = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    pTex->gifRegs[0] = SCE_GIF_PACKED_AD;
    pTex->gifRegs[1] = 0;
    cMeshData data(pMesh->m_pData);
    cMeshPart meshPart(data.getPart(part));
    pTex->tex0Bits = TexWork[pMesh->m_TexWorkTop + meshPart.getTexNo()].tex0;
    pTex->tex0Addr = SCE_GS_TEX0_1;
    if (pMesh->m_Flag & 0x800) {
        pTex->tex0 = SCE_GS_SET_TEX0(0x1400, 4, SCE_GS_PSMCT32, 8, 8, 1, 0, 0x0, 0, 0, 0, 0);
    }
    if (pMesh->m_Flag & MESH::MESH_8000) {
        pTex->tex0 = SCE_GS_SET_TEX0(0x3B20, 8, 20, 9, 9, 1, 0, 0x1DC0, 0, 0, 0, 1);
    }
    pBuf = pTex + 1;
    pTex->head.dma = DMA_ADDR(pBuf) | DMA_TAG_NEXT | 2;
    pBuf = makeMeshVertexPacket(pMesh, pBuf, part, frame);
    *(u128 *)((PACKET_TAG *)pBuf - 1) = 0;
    ((PACKET_TAG *)pBuf)[-1].dma = DMA_ADDR(&pTex->next) | DMA_TAG_NEXT;
    ((PACKET_TAG *)pBuf)[-1].vif[0] = VIF1_NOP;
    ((PACKET_TAG *)pBuf)[-1].vif[1] = VIF1_NOP;
    return pBuf;
}

void *makeMeshVertexPacket(MESH *pMesh, void *pBuf, int part, int frame) {
    PACKET_TAG *p = (PACKET_TAG *)pBuf;
    cMeshData data(pMesh->m_pData);
    cMeshPart meshPart(data.getPart(part));
    const u8 *pVertex = (const u8 *)meshPart.getVertex();
    const u8 *pSt = (const u8 *)meshPart.getSt();
    const u8 *pColor = (const u8 *)meshPart.getColor();
    int rest = meshPart.getVertexNum();
    do {
        int max = 38;
        u32 num = rest;
        if (rest >= max) {
            num = max;
        }
        p->set(DMA_TAG_CNT | 2, VIF1_STCYCL | VIF1_CYCLE(4, 4), VIF1_UNPACK_V4_32 | 2 << 16 | VIF1_UNPACK_TOPS);
        p++;
        p->dma = getVertexGif(num, SCE_GIF_SET_TAG(0, 0, 1, 0x7C, SCE_GIF_PACKED, 3));
        if (pMesh->m_Flag & MESH::NO_FOG) {
            p->dma = getVertexGif(num, SCE_GIF_SET_TAG(0, 0, 1, 0x5C, SCE_GIF_PACKED, 3));
        }
        p->setVif(GIF_VERTEX_REGS, 0);
        p++;
        p->dma = getVertexGif(num, SCE_GIF_SET_TAG(0, 0, 1, 0x7D, SCE_GIF_PACKED, 3));
        if (pMesh->m_Flag & MESH::NO_FOG) {
            p->dma = getVertexGif(num, SCE_GIF_SET_TAG(0, 0, 1, 0x5D, SCE_GIF_PACKED, 3));
        }
        p->setVif(GIF_VERTEX_REGS, 0);
        p++;
        num += 7;
        num /= 8;
        if (!(pMesh->m_Flag & MESH::VERTEX_16)) {
            p->set(dmaRef(pVertex, num * 8), VIF1_STCYCL | VIF1_CYCLE(3, 1), VIF1_UNPACK_V4_32 | VIF1_UNPACK_TOPS | 2 | num * 8 << 16);
        } else {
            p->set(dmaRef(pVertex, num * 4), VIF1_STCYCL | VIF1_CYCLE(3, 1), VIF1_UNPACK_V4_16 | VIF1_UNPACK_TOPS | 2 | num * 8 << 16);
        }
        p++;
        p->set(dmaRef(pColor, num * 2), VIF1_STCYCL | VIF1_CYCLE(3, 1), VIF1_UNPACK_V4_8 | VIF1_UNPACK_TOPS | VIF1_UNPACK_USN | 3 | num * 8 << 16);
        p++;
        p->set(dmaRef(pSt, num * 2), VIF1_STCYCL | VIF1_CYCLE(3, 1), VIF1_UNPACK_V2_16 | VIF1_UNPACK_TOPS | 4 | num * 8 << 16);
        p++;
        p->dma = DMA_TAG_REF;
        p->vif[0] = VIF1_MSCNT;
        p->vif[1] = VIF1_STCYCL | VIF1_CYCLE(4, 4);
        p++;
        rest -= 36;
        if (!(pMesh->m_Flag & MESH::VERTEX_16)) {
            pVertex += 36 * 16;
        } else {
            pVertex += 36 * 8;
        }
        pSt += 36 * 4;
        pColor += 36 * 4;
    } while (rest > 0);
    *(u128 *)p = 0;
    p->set(DMA_TAG_END, VIF1_NOP, VIF1_NOP);
    return p + 1;
}

void setMeshRefTag(MESH *pMesh, int no, int frame) {
    if (no >= 0) {
        no &= 0xFF;
        MESH::GS_PACKET *pGs = &pMesh->m_Gs[frame];
        pGs->prg[0].dma = VU_PRG_TAG(no);
        pGs->prg[1].dma = VU_PRG_TAG(no + 1);
    } else {
        no &= 0xFF;
        MESH::GS_PACKET *pGs = &pMesh->m_Gs[frame];
        pGs->prg[0].dma = DMA_TAG_CNT;
        pGs->prg[1].dma = VU_PRG_TAG(no + 1);
    }
}

void setModelRefTag(cModel *pModel, int no, int frame) {
    cModel::PACKET *pPacket = pModel->m_pPacket[frame];
    if (no >= 0) {
        no &= 0xFF;
        pPacket->m_Prg[0].dma = VU_PRG_TAG(no);
        pPacket->m_Prg[1].dma = DMA_TAG_CNT;
    } else {
        pPacket->m_Prg[0].dma = DMA_TAG_CNT;
        pPacket->m_Prg[1].dma = DMA_TAG_CNT;
    }
}

void setRefTag(u64 *pPrg, u64 *pStart, int no) {
    if (no >= 0) {
        no &= 0xFF;
        *pPrg = VU_PRG_TAG(no);
        *pStart = VU_PRG_TAG(no + 1);
    } else {
        no &= 0xFF;
        *pPrg = DMA_TAG_CNT;
        *pStart = VU_PRG_TAG(no + 1);
    }
}

void setMeshTestReg(MESH *pMesh, u64 test, int context) {
    int num = pMesh->m_PartNum;
    do {
    } while (--num);
    pMesh->m_Gs[context].test = test;
}

void setMeshAlphaReg(MESH *pMesh, u64 alpha, int context) {
    pMesh->m_Gs[context].alpha = alpha;
}
