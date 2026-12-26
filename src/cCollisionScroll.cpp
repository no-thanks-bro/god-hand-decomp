#include <new>
#include "cCollisionScroll.h"
#include "cCamManager.h"
#include "cGameObj.h"
#include "cPlBase.h"
#include "cSubScr.h"
#include "fpu.h"
#include "gp.h"
#include "include_asm.h"
#include "libvu0.h"
#include "mtx.h"
#include "obb.h"
#include "stageData.h"
#include "Sys.h"

#include <math.h>

static void drawFace(const cVec *pPos, int isQuad, u32 color);

/* the corners of a board and of a box in its own space, for a size of 1 */
static cVec s_BoardCorner[cCollisionScrollBoard::CORNER_NUM] = {
    cVec(-0.5f, 0.5f, 0.0f), cVec(0.5f, 0.5f, 0.0f), cVec(0.5f, -0.5f, 0.0f), cVec(-0.5f, -0.5f, 0.0f)
};
static cVec s_BoxCorner[cCollisionScrollBox::CORNER_NUM] = {
    cVec(-0.5f, 0.5f, -0.5f), cVec(0.5f, 0.5f, -0.5f), cVec(0.5f, 0.5f, 0.5f), cVec(-0.5f, 0.5f, 0.5f),
    cVec(-0.5f, -0.5f, -0.5f), cVec(0.5f, -0.5f, -0.5f), cVec(0.5f, -0.5f, 0.5f), cVec(-0.5f, -0.5f, 0.5f)
};

/* the corners of each face, in the order of its edge */
static const int s_BoardFace[cCollisionScrollBoard::CORNER_NUM] = { 0, 3, 2, 1 };
static const int s_BoxFace[cCollisionScrollBox::FACE_NUM][4] = {
    { 0, 3, 2, 1 }, { 4, 7, 6, 5 }, { 3, 7, 6, 2 }, { 2, 6, 5, 1 }, { 1, 5, 4, 0 }, { 0, 4, 7, 3 }
};

inline f32 getAbs(f32 x) {
    if (x < 0.0f) {
        x = -x;
    }
    return x;
}

inline f32 getDistSq(const cVec &a, const cVec &b) {
    f32 x = a.x - b.x;
    f32 y = a.y - b.y;
    f32 z = a.z - b.z;
    return x * x + y * y + z * z;
}

inline void calcNormal(cVec &normal, const cVec &a, const cVec &b, const cVec &c) {
    cVec ab = b - a;
    cVec ac = c - a;
    sceVu0OuterProduct(normal, ab, ac);
    sceVu0Normalize(normal, normal);
}

INCLUDE_ASM(__21cCollisionScrollBoardP4cObjPC7cMatrixRC4cVecT3ffRC11AK_HIT_INFO);

cCollisionScrollBoard::~cCollisionScrollBoard() {
}

void cCollisionScrollBoard::update() {
    cMatrix mtx;
    if (bitTest(m_Flag, FLAG_MTX)) {
        MtxMulRotVec(mtx, *m_pMtx, m_Rot, 0);
        MtxMulTransVec(mtx, mtx, m_Offset);
    } else {
        MtxInitTransVec(mtx, m_ObjPos);
        MtxMulRotVec(mtx, mtx, m_ObjRot, 0);
        MtxMulTransVec(mtx, mtx, m_Offset);
    }
    for (int i = 0; i < CORNER_NUM; i++) {
        m_Corner[i].x = s_BoardCorner[i].x * m_Width;
        m_Corner[i].y = s_BoardCorner[i].y * m_Height;
        m_Corner[i].z = 0.0f;
        sceVu0ApplyMatrix(m_Corner[i], mtx, m_Corner[i]);
    }
    m_Min = m_Corner[0];
    m_Max = m_Min;
    for (int i = 1; i < CORNER_NUM; i++) {
        if (m_Min.x > m_Corner[i].x) {
            m_Min.x = m_Corner[i].x;
        }
        if (m_Min.y > m_Corner[i].y) {
            m_Min.y = m_Corner[i].y;
        }
        if (m_Min.z > m_Corner[i].z) {
            m_Min.z = m_Corner[i].z;
        }
        if (m_Max.x < m_Corner[i].x) {
            m_Max.x = m_Corner[i].x;
        }
        if (m_Max.y < m_Corner[i].y) {
            m_Max.y = m_Corner[i].y;
        }
        if (m_Max.z < m_Corner[i].z) {
            m_Max.z = m_Corner[i].z;
        }
    }
}

INCLUDE_ASM(draw__21cCollisionScrollBoardii);

INCLUDE_ASM(__19cCollisionScrollBoxP4cObjPC7cMatrixRC4cVecN23RC11AK_HIT_INFON56);

cCollisionScrollBox::~cCollisionScrollBox() {
}

void cCollisionScrollBox::update() {
    cMatrix mtx;
    if (bitTest(m_Flag, FLAG_MTX)) {
        MtxMulRotVec(mtx, *m_pMtx, m_Rot, 0);
        MtxMulTransVec(mtx, mtx, m_Offset);
    } else {
        MtxInitTransVec(mtx, m_ObjPos);
        MtxMulRotVec(mtx, mtx, m_ObjRot, 0);
        MtxMulTransVec(mtx, mtx, m_Offset);
    }
    for (int i = 0; i < CORNER_NUM; i++) {
        m_Corner[i].x = s_BoxCorner[i].x * m_Size.x;
        m_Corner[i].y = s_BoxCorner[i].y * m_Size.y;
        m_Corner[i].z = s_BoxCorner[i].z * m_Size.z;
        sceVu0ApplyMatrix(m_Corner[i], mtx, m_Corner[i]);
    }
    m_Min = m_Corner[0];
    m_Max = m_Min;
    for (int i = 1; i < CORNER_NUM; i++) {
        if (m_Min.x > m_Corner[i].x) {
            m_Min.x = m_Corner[i].x;
        }
        if (m_Min.y > m_Corner[i].y) {
            m_Min.y = m_Corner[i].y;
        }
        if (m_Min.z > m_Corner[i].z) {
            m_Min.z = m_Corner[i].z;
        }
        if (m_Max.x < m_Corner[i].x) {
            m_Max.x = m_Corner[i].x;
        }
        if (m_Max.y < m_Corner[i].y) {
            m_Max.y = m_Corner[i].y;
        }
        if (m_Max.z < m_Corner[i].z) {
            m_Max.z = m_Corner[i].z;
        }
    }
}

INCLUDE_ASM(draw__19cCollisionScrollBoxii);

cCollisionScroll::cCollisionScroll() {
    m_pData = 0;
    m_pGroup = 0;
    m_pAttr = 0;
    m_pFace = 0;
    m_pVtx = 0;
    m_pCell = 0;
    m_pFaceList = 0;
    m_pSolid = 0;
    m_SolidNum = 0;
}

cCollisionScroll::~cCollisionScroll() {
}

void cCollisionScroll::setData() {
    if (m_pData) {
        return;
    }
    u32 *pFile = SearchData(Sys.m_pRoomData, "AKT", 0);
    if (!pFile) {
        return;
    }
    m_pData = (AKG_HEADER *)SearchData(pFile, "AKG", 0);
    if (!m_pData) {
        return;
    }
    m_pData->m_pGroup = (AKG_GROUP *)((u32)m_pData + (u32)m_pData->m_pGroup);
    m_pData->m_pAttr = (AK_HIT_INFO *)((u32)m_pData + (u32)m_pData->m_pAttr);
    m_pData->m_pVtx = (AKG_VEC *)((u32)m_pData + (u32)m_pData->m_pVtx);
    m_pData->m_pNormal = (AKG_VEC *)((u32)m_pData + (u32)m_pData->m_pNormal);
    m_pData->m_pFace = (AKG_FACE *)((u32)m_pData + (u32)m_pData->m_pFace);
    m_pData->m_pCell = (AKG_CELL *)((u32)m_pData + (u32)m_pData->m_pCell);
    m_pData->m_pFaceList = (u16 *)((u32)m_pData + (u32)m_pData->m_pFaceList);
    m_pData->m_pUnknown = (u64 *)((u32)m_pData + (u32)m_pData->m_pUnknown);
    m_pGroup = m_pData->m_pGroup;
    m_pAttr = m_pData->m_pAttr;
    m_pVtx = m_pData->m_pVtx;
    m_pNormal = m_pData->m_pNormal;
    m_pFace = m_pData->m_pFace;
    m_pCell = m_pData->m_pCell;
    m_pFaceList = m_pData->m_pFaceList;
    m_pUnknown = m_pData->m_pUnknown;
    m_CellNumX = m_pData->m_CellNumX;
    m_CellNumY = m_pData->m_CellNumY;
    m_CellNumZ = m_pData->m_CellNumZ;
    m_CellSize.x = m_pData->m_CellSize[0];
    m_CellSize.y = m_pData->m_CellSize[1];
    m_CellSize.z = m_pData->m_CellSize[2];
    m_Min.x = m_pData->m_Min[0];
    m_Min.y = m_pData->m_Min[1];
    m_Min.z = m_pData->m_Min[2];
    m_Max.x = m_pData->m_Max[0];
    m_Max.y = m_pData->m_Max[1];
    m_Max.z = m_pData->m_Max[2];
    releaseAll();
}

void cCollisionScroll::clearData() {
    m_pData = 0;
    m_pGroup = 0;
    m_pAttr = 0;
    m_pVtx = 0;
    m_pNormal = 0;
    m_pFace = 0;
    m_pCell = 0;
    m_pFaceList = 0;
    m_pUnknown = 0;
    releaseAll();
}

void cCollisionScroll::move() {
    for (cCollisionScrollSolid *p = m_pSolid; p; p = p->m_pNext) {
        p->update();
    }
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_DRAW_COLL)) {
        cPlBase *pPl = Getplayer();
        cVec pos(0.0f, 0.0f, 0.0f);
        if (CamManager.isCk_CamClass(0x10)) {
            if (pCamWork) {
                pos = pCamWork->m_Target;
            }
        } else if (pPl) {
            pos = *pPl->m_pPos;
        }
        draw(pos);
        for (cCollisionScrollSolid *p = m_pSolid; p; p = p->m_pNext) {
            p->draw(cCollisionScrollSolid::DRAW_KIND, cCollisionScrollSolid::DRAW_LINE);
        }
    }
}

cCollisionScrollBoard *cCollisionScroll::createBoard(cObj *obj, const cMatrix *mtx, const cVec &ofs, const cVec &rot, f32 width, f32 height, const AK_HIT_INFO &attr) {
    if (obj) {
        if (m_pSolid) {
            cCollisionScrollSolid *p = m_pSolid;
            while (p->m_pNext) {
                p = p->m_pNext;
            }
            p->m_pNext = new cCollisionScrollBoard(obj, mtx, ofs, rot, width, height, attr);
            if (p->m_pNext) {
                m_SolidNum++;
                return (cCollisionScrollBoard *)p->m_pNext;
            }
        } else {
            m_pSolid = new cCollisionScrollBoard(obj, mtx, ofs, rot, width, height, attr);
            if (m_pSolid) {
                m_SolidNum++;
                return (cCollisionScrollBoard *)m_pSolid;
            }
        }
    }
    return 0;
}

cCollisionScrollBox *cCollisionScroll::createBox(cObj *obj, const cMatrix *mtx, const cVec &ofs, const cVec &rot, const cVec &size, const AK_HIT_INFO &attr0,
                                                       const AK_HIT_INFO &attr1, const AK_HIT_INFO &attr2, const AK_HIT_INFO &attr3, const AK_HIT_INFO &attr4,
                                                       const AK_HIT_INFO &attr5) {
    if (obj) {
        if (m_pSolid) {
            cCollisionScrollSolid *p = m_pSolid;
            while (p->m_pNext) {
                p = p->m_pNext;
            }
            p->m_pNext = new cCollisionScrollBox(obj, mtx, ofs, rot, size, attr0, attr1, attr2, attr3, attr4, attr5);
            if (p->m_pNext) {
                m_SolidNum++;
                return (cCollisionScrollBox *)p->m_pNext;
            }
        } else {
            m_pSolid = new cCollisionScrollBox(obj, mtx, ofs, rot, size, attr0, attr1, attr2, attr3, attr4, attr5);
            if (m_pSolid) {
                m_SolidNum++;
                return (cCollisionScrollBox *)m_pSolid;
            }
        }
    }
    return 0;
}

void cCollisionScroll::release(cCollisionScrollBox *box) {
    cCollisionScrollSolid *p = m_pSolid;
    cCollisionScrollSolid *pPrev = 0;
    while (p) {
        if (box == p) {
            break;
        }
        pPrev = p;
        p = p->m_pNext;
    }
    if (p) {
        if (p != m_pSolid) {
            pPrev->m_pNext = p->m_pNext;
        } else {
            m_pSolid = p->m_pNext;
        }
        delete p;
        m_SolidNum--;
    }
}

void cCollisionScroll::releaseAll() {
    while (m_pSolid) {
        cCollisionScrollSolid *pNext = m_pSolid->m_pNext;
        delete m_pSolid;
        m_pSolid = pNext;
        m_SolidNum--;
    }
}

INCLUDE_ASM(checkLine__16cCollisionScrollRC4cVecT1P4cVecT3UiUiPP11AK_HIT_INFOUiPUiPP8cGameObjUiT9b);

bool cCollisionScroll::setCheckArea(const cVec &from, const cVec &to) {
    m_CheckMin = from;
    m_CheckMax = to;
    sortMinMax(m_CheckMin, m_CheckMax);
    if (!isOverlap(m_Min, m_Max, m_CheckMin, m_CheckMax)) {
        return false;
    }
    m_StartX = (int)((m_CheckMin.x - m_Min.x) / m_CellSize.x);
    m_StartY = (int)((m_CheckMin.y - m_Min.y) / m_CellSize.y);
    m_StartZ = (int)((m_CheckMin.z - m_Min.z) / m_CellSize.z);
    if (m_StartX < 0) {
        m_StartX = 0;
    }
    if (m_StartY < 0) {
        m_StartY = 0;
    }
    if (m_StartZ < 0) {
        m_StartZ = 0;
    }
    if ((u32)m_StartX >= m_CellNumX || (u32)m_StartY >= m_CellNumY || (u32)m_StartZ >= m_CellNumZ) {
        return false;
    }
    m_EndX = (int)((m_CheckMax.x - m_Min.x) / m_CellSize.x);
    m_EndY = (int)((m_CheckMax.y - m_Min.y) / m_CellSize.y);
    m_EndZ = (int)((m_CheckMax.z - m_Min.z) / m_CellSize.z);
    if ((u32)m_EndX > m_CellNumX - 1) {
        m_EndX = m_CellNumX - 1;
    }
    if ((u32)m_EndY > m_CellNumY - 1) {
        m_EndY = m_CellNumY - 1;
    }
    if ((u32)m_EndZ > m_CellNumZ - 1) {
        m_EndZ = m_CellNumZ - 1;
    }
    if (m_EndX < 0 || m_EndY < 0 || m_EndZ < 0) {
        return false;
    }
    return true;
}

void cCollisionScroll::clearChecked(u32 startX, u32 endX, u32 startY, u32 endY, u32 startZ, u32 endZ, u32 mask) {
    u32 no[3]; /* the last one is not used */
    for (u32 x = startX; x <= endX; x++) {
        no[0] = x * m_CellNumY * m_CellNumZ;
        for (u32 y = startY; y <= endY; y++) {
            no[1] = y * m_CellNumZ + no[0];
            for (u32 z = startZ; z <= endZ; z++) {
                const AKG_CELL *pCell = &m_pCell[no[1] + z];
                if (pCell->m_ListNo != AKG_CELL::EMPTY) {
                    clearCheckedCell(pCell, mask);
                }
            }
        }
    }
}

void cCollisionScroll::clearCheckedCell(const AKG_CELL *pCell, u32 mask) {
    const u16 *pList = &m_pFaceList[pCell->m_ListNo];
    if (mask & AK_HIT_INFO::KIND_WALL) {
        const u16 *pNo = pList;
        for (u32 n = pCell->m_WallNum; n--;) {
            m_pFace[*pNo++].m_Flag &= ~(u32)AKG_FACE::FLAG_CHECKED;
        }
    }
    if (mask & AK_HIT_INFO::KIND_FLOOR) {
        const u16 *pNo = pList + pCell->m_WallNum;
        for (u32 n = pCell->m_FloorNum; n--;) {
            m_pFace[*pNo++].m_Flag &= ~(u32)AKG_FACE::FLAG_CHECKED;
        }
    }
    if (mask & AK_HIT_INFO::KIND_CEILING) {
        const u16 *pNo = pList + pCell->m_WallNum + pCell->m_FloorNum;
        for (u32 n = pCell->m_CeilingNum; n--;) {
            m_pFace[*pNo++].m_Flag &= ~(u32)AKG_FACE::FLAG_CHECKED;
        }
    }
}

INCLUDE_ASM(checkLineFace__16cCollisionScrolli);

INCLUDE_ASM(checkSphereFace__16cCollisionScrolli);

INCLUDE_ASM(checkLineSolid__16cCollisionScrollPP8cGameObjUiPUi);

INCLUDE_ASM(checkSphereSolid__16cCollisionScrollP4cObj);

INCLUDE_ASM(ChkLine__FRC4cVecT0P4cVecT2UiUiPP11AK_HIT_INFOUiPUiPP8cGameObjUiT8b);

INCLUDE_ASM(checkSphere__16cCollisionScrollP4cObjRC4cVecfP4cVecUiUiPP11AK_HIT_INFOUiPUi);

INCLUDE_ASM(draw__16cCollisionScrollRC4cVec);

INCLUDE_ASM(ChkCollScrGround__FR8cGameObjfP4cVecT2PP11AK_HIT_INFO);

int ChkCollScrWall(cGameObj &obj, f32 radius, cVec *pHit, u32 noMask, AK_HIT_INFO **ppInfo, u32 infoMax, u32 *pInfoNum) {
    if (bitTest(obj.m_GameObjFlag, cGameObj::GAMEOBJ_NO_SCR_COLL)) {
        return 0;
    }
    cVec from;
    cVec to;
    cVec move;
    cVec dir;
    cVec hit;
    cVec pos;
    f32 height = 0.8f; /* above the ground */
    from = obj.m_PosOld;
    from.y += height;
    to = *obj.m_pPos;
    to.y += height;
    move = to - from;
    dir = move.normalize();
    f32 half = radius * 0.5f;
    from -= dir * half;
    to += dir * half;
    if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_WALL, noMask, 0, 0, 0, 0, 0, 0, true)) {
        cVec back;
        back = from - hit;
        back = back.normalize();
        sceVu0ScaleVector(back, back, half);
        pos = hit + back;
    } else {
        pos = *obj.m_pPos;
        pos.y += height;
    }
    return g_CollScr.checkSphere(&obj, pos, radius, pHit, AK_HIT_INFO::KIND_WALL, noMask, ppInfo, infoMax, pInfoNum) != 0;
}

/* the eight characters as one number */
inline u64 getName(const s8 *p) {
    u64 name = 0;
    for (int i = 0; i < 8; i++) {
        if (!*p) {
            break;
        }
        name |= (u64)*p++ << (i * 8);
    }
    return name;
}

INCLUDE_ASM(SetCollEnable__16cCollisionScrollUlb);

void cCollisionScroll::SetCollEnable(const char *name, bool enable) {
    SetCollEnable(getName((const s8 *)name), enable);
}

void cCollisionScroll::SetLayerCollEnable(u8 layer, bool enable) {
    if (!m_pData) {
        return;
    }
    for (u32 i = 0; i < m_pData->m_FaceNum; i++) {
        if (m_pAttr[m_pFace[i].m_AttrNo].m_Layer == layer) {
            if (enable) {
                m_pFace[i].m_Flag &= ~(u32)AKG_FACE::FLAG_OFF;
            } else {
                m_pFace[i].m_Flag |= AKG_FACE::FLAG_OFF;
            }
        }
    }
}

u64 *cCollisionScroll::getUnknown(u16 no) {
    return &m_pUnknown[no];
}

int cCollisionScroll::isOverlap(const cVec &minA, const cVec &maxA, const cVec &minB, const cVec &maxB) {
    if (maxA.x < minB.x || minA.x > maxB.x) {
        return 0;
    }
    if (maxA.z < minB.z || minA.z > maxB.z) {
        return 0;
    }
    if (maxA.y < minB.y || minA.y > maxB.y) {
        return 0;
    }
    return 1;
}

static void drawFace(const cVec *pPos, int isQuad, u32 color) {
    f32 pos[4][4];
    u32 num;
    if (!isQuad) {
        sceVu0CopyVector(pos[0], pPos[0]);
        sceVu0CopyVector(pos[1], pPos[1]);
        sceVu0CopyVector(pos[2], pPos[2]);
        num = 3;
    } else {
        sceVu0CopyVector(pos[0], pPos[0]);
        sceVu0CopyVector(pos[1], pPos[1]);
        sceVu0CopyVector(pos[2], pPos[2]);
        sceVu0CopyVector(pos[3], pPos[3]);
        num = 4;
    }
    for (u32 i = 0; i < num; i++) {
        cVec screen;
        sceVu0ApplyMatrix(screen, *(const cMatrix *)pCamWork, pos[i]);
        if (screen.w == 0.0f) {
            return;
        }
        screen.x /= screen.w;
        screen.y /= screen.w;
        screen.z = screen.w;
        if (screen.z < 0.0f || screen.x < 0.0f || screen.y < 0.0f || screen.x > 4096.0f || screen.y > 4096.0f) {
            return;
        }
    }
    if (!isQuad) {
        Gp_draw_poly3(pos, color, 0, OT_TYPE_2, 2);
    } else {
        Gp_draw_poly4(pos, color, 0, 0, OT_TYPE_2, 2);
    }
}

INCLUDE_INLINE(sortMinMax__16cCollisionScrollR4cVecT1, 32);
