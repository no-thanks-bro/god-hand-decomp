#include <new>
#include "cCollisionScroll.h"
#include "cCamManager.h"
#include "cGameObj.h"
#include "cPlBase.h"
#include "cSubScr.h"
#include "fpu.h"
#include "gp.h"
#include "libvu0.h"
#include "moji.h"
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
/* the same faces as triangles, and as squares with the corners in the order of drawFace() */
static const int s_BoxTriangle[cCollisionScrollBox::FACE_NUM * 2][3] = {
    { 0, 3, 1 }, { 1, 3, 2 }, { 7, 4, 6 }, { 6, 4, 5 }, { 3, 7, 2 }, { 2, 7, 6 },
    { 2, 6, 1 }, { 1, 6, 5 }, { 1, 5, 0 }, { 0, 5, 4 }, { 0, 4, 3 }, { 3, 4, 7 }
};
static const int s_BoxSquare[cCollisionScrollBox::FACE_NUM][4] = {
    { 0, 3, 2, 1 }, { 4, 5, 6, 7 }, { 3, 7, 6, 2 }, { 2, 6, 5, 1 }, { 1, 5, 4, 0 }, { 0, 4, 7, 3 }
};

inline f32 getAbs(f32 x) {
    if (x < 0.0f) {
        x = -x;
    }
    return x;
}

inline f32 getDistSq(const f32 *a, const f32 *b) {
    f32 x = a[0] - b[0];
    f32 y = a[1] - b[1];
    f32 z = a[2] - b[2];
    return x * x + y * y + z * z;
}

inline void calcNormal(cVec &normal, const cVec &a, const cVec &b, const cVec &c) {
    cVec ab = b - a;
    cVec ac = c - a;
    sceVu0OuterProduct(normal, ab, ac);
    sceVu0Normalize(normal, normal);
}

cCollisionScrollBoard::cCollisionScrollBoard(cObj *obj, const cMatrix *mtx, const cVec &ofs, const cVec &rot, f32 width, f32 height, const AK_HIT_INFO &attr) {
    m_pMtx = mtx;
    m_Type = TYPE_BOARD;
    m_pObj = obj;
    m_ObjPos = *obj->m_pPos;
    m_Offset = ofs;
    m_ObjRot = obj->m_Rot;
    m_Rot = rot;
    m_Width = getAbs(width);
    m_Height = getAbs(height);
    m_Attr = attr;
    m_Attr.m_HideNo = AK_HIT_INFO::HIDE_NO_NONE;
    m_Attr.m_HideObjNum = 0;
    m_Attr.m_HideScrNum = 0;
    bitOn(m_Flag, FLAG_ACTIVE);
    bitOn(m_Flag, FLAG_MTX);
}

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

void cCollisionScrollBoard::draw(int mode, int style) {
    cVec line[5];
    line[0] = m_Corner[0];
    line[1] = m_Corner[1];
    line[2] = m_Corner[2];
    line[3] = m_Corner[3];
    line[4] = m_Corner[0];
    cVec face[4];
    face[0] = m_Corner[0];
    face[1] = m_Corner[3];
    face[2] = m_Corner[1];
    face[3] = m_Corner[2];
    switch (mode) {
    case DRAW_KIND:
        if (m_Attr.m_Kind & AK_HIT_INFO::KIND_WALL) {
            if (style == DRAW_LINE) {
                Draw_Line2(line, 5, 0x80FF0000, true);
            } else if (style == DRAW_FILL) {
                Draw_Line2(line, 5, 0x80FFFFFF, true);
                drawFace(face, true, 0x20FF0000);
            }
        } else if (m_Attr.m_Kind & AK_HIT_INFO::KIND_FLOOR) {
            if (style == DRAW_LINE) {
                Draw_Line2(line, 5, 0x80FFFFFF, true);
            } else if (style == DRAW_FILL) {
                Draw_Line2(line, 5, 0x80FFFFFF, true);
                drawFace(face, true, 0x20FFFFFF);
            }
        } else if (m_Attr.m_Kind & AK_HIT_INFO::KIND_CEILING) {
            if (style == DRAW_LINE) {
                Draw_Line2(line, 5, 0x8000FFFF, true);
            } else if (style == DRAW_FILL) {
                Draw_Line2(line, 5, 0x80FFFFFF, true);
                drawFace(face, true, 0x2000FFFF);
            }
        } else {
            if (style == DRAW_LINE) {
                Draw_Line2(line, 5, 0x80808080, true);
            } else if (style == DRAW_FILL) {
                Draw_Line2(line, 5, 0x80FFFFFF, true);
                drawFace(face, true, 0x80808080);
            }
        }
        break;
    case DRAW_MATERIAL:
        if (style == DRAW_LINE) {
            u32 color;
            switch (m_Attr.m_Material) {
            case AK_HIT_INFO::MATERIAL_SAND:
                color = 0x8000FFFF;
                break;
            case AK_HIT_INFO::MATERIAL_WOOD:
                color = 0x80FF0000;
                break;
            case AK_HIT_INFO::MATERIAL_IRON:
                color = 0x80808080;
                break;
            case AK_HIT_INFO::MATERIAL_STONE_TILE:
                color = 0x8000FF00;
                break;
            case AK_HIT_INFO::MATERIAL_ROCK:
                color = 0x80FFFFFF;
                break;
            case AK_HIT_INFO::MATERIAL_NONE:
                color = 0x800000FF;
                break;
            case AK_HIT_INFO::MATERIAL_CARPET:
                color = 0x800000FF;
                break;
            case AK_HIT_INFO::MATERIAL_WATER:
                color = 0x800000FF;
                break;
            case AK_HIT_INFO::MATERIAL_PLANT:
                color = 0x800000FF;
                break;
            case AK_HIT_INFO::MATERIAL_DESERT:
                color = 0x800000FF;
                break;
            default:
                color = 0x800000FF;
                break;
            }
            Draw_Line2(line, 5, color, true);
        } else if (style == DRAW_FILL) {
            u32 color;
            switch (m_Attr.m_Material) {
            case AK_HIT_INFO::MATERIAL_SAND:
                color = 0x2000FFFF;
                break;
            case AK_HIT_INFO::MATERIAL_WOOD:
                color = 0x20FF0000;
                break;
            case AK_HIT_INFO::MATERIAL_IRON:
                color = 0x20808080;
                break;
            case AK_HIT_INFO::MATERIAL_STONE_TILE:
                color = 0x2000FF00;
                break;
            case AK_HIT_INFO::MATERIAL_ROCK:
                color = 0x20FFFFFF;
                break;
            case AK_HIT_INFO::MATERIAL_NONE:
                color = 0x200000FF;
                break;
            case AK_HIT_INFO::MATERIAL_CARPET:
                color = 0x200000FF;
                break;
            case AK_HIT_INFO::MATERIAL_WATER:
                color = 0x200000FF;
                break;
            case AK_HIT_INFO::MATERIAL_PLANT:
                color = 0x200000FF;
                break;
            case AK_HIT_INFO::MATERIAL_DESERT:
                color = 0x200000FF;
                break;
            default:
                color = 0x200000FF;
                break;
            }
            Draw_Line2(line, 5, 0x80FFFFFF, true);
            drawFace(face, true, color);
        }
        break;
    case DRAW_FLAG_0 ... DRAW_FLAG_MAX: {
        int no = mode - DRAW_FLAG_0;
        u32 bit[32] = {
            0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
            0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
            0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
            0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
        };
        if (m_Attr.m_Flag & bit[no]) {
            if (style == DRAW_LINE) {
                Draw_Line2(line, 5, 0x80FFFFFF, true);
            } else if (style == DRAW_FILL) {
                Draw_Line2(line, 5, 0x80FFFFFF, true);
                drawFace(face, true, 0x20FFFFFF);
            }
        } else {
            if (style == DRAW_LINE) {
                Draw_Line2(line, 5, 0x800000FF, true);
            } else if (style == DRAW_FILL) {
                Draw_Line2(line, 5, 0x80FFFFFF, true);
                drawFace(face, true, 0x200000FF);
            }
        }
        break;
    }
    }
}

cCollisionScrollBox::cCollisionScrollBox(cObj *obj, const cMatrix *mtx, const cVec &ofs, const cVec &rot, const cVec &size, const AK_HIT_INFO &attr0,
                                         const AK_HIT_INFO &attr1, const AK_HIT_INFO &attr2, const AK_HIT_INFO &attr3, const AK_HIT_INFO &attr4,
                                         const AK_HIT_INFO &attr5) {
    m_pMtx = mtx;
    m_Type = TYPE_BOX;
    m_pObj = obj;
    m_ObjPos = *obj->m_pPos;
    m_Offset = ofs;
    m_ObjRot = obj->m_Rot;
    m_Rot = rot;
    m_Size.x = getAbs(size.x);
    m_Size.y = getAbs(size.y);
    m_Size.z = getAbs(size.z);
    m_Attr[0] = attr0;
    m_Attr[0].m_HideNo = AK_HIT_INFO::HIDE_NO_NONE;
    m_Attr[0].m_HideObjNum = 0;
    m_Attr[0].m_HideScrNum = 0;
    m_Attr[1] = attr1;
    m_Attr[1].m_HideNo = AK_HIT_INFO::HIDE_NO_NONE;
    m_Attr[1].m_HideObjNum = 0;
    m_Attr[1].m_HideScrNum = 0;
    m_Attr[2] = attr2;
    m_Attr[2].m_HideNo = AK_HIT_INFO::HIDE_NO_NONE;
    m_Attr[2].m_HideObjNum = 0;
    m_Attr[2].m_HideScrNum = 0;
    m_Attr[3] = attr3;
    m_Attr[3].m_HideNo = AK_HIT_INFO::HIDE_NO_NONE;
    m_Attr[3].m_HideObjNum = 0;
    m_Attr[3].m_HideScrNum = 0;
    m_Attr[4] = attr4;
    m_Attr[4].m_HideNo = AK_HIT_INFO::HIDE_NO_NONE;
    m_Attr[4].m_HideObjNum = 0;
    m_Attr[4].m_HideScrNum = 0;
    m_Attr[5] = attr5;
    m_Attr[5].m_HideNo = AK_HIT_INFO::HIDE_NO_NONE;
    m_Attr[5].m_HideObjNum = 0;
    m_Attr[5].m_HideScrNum = 0;
    bitOn(m_Flag, FLAG_ACTIVE);
    bitOn(m_Flag, FLAG_MTX);
}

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

void cCollisionScrollBox::draw(int mode, int style) {
    for (u32 i = 0; i < FACE_NUM; i++) {
        cVec line[5];
        line[0] = m_Corner[s_BoxFace[i][0]];
        line[1] = m_Corner[s_BoxFace[i][1]];
        line[2] = m_Corner[s_BoxFace[i][2]];
        line[3] = m_Corner[s_BoxFace[i][3]];
        line[4] = m_Corner[s_BoxFace[i][0]];
        cVec face[4];
        face[0] = m_Corner[s_BoxFace[i][0]];
        face[1] = m_Corner[s_BoxFace[i][3]];
        face[2] = m_Corner[s_BoxFace[i][1]];
        face[3] = m_Corner[s_BoxFace[i][2]];
        switch (mode) {
        case DRAW_KIND:
            if (m_Attr[i].m_Kind & AK_HIT_INFO::KIND_WALL) {
                if (style == DRAW_LINE) {
                    Draw_Line2(line, 5, 0x80FF0000, true);
                } else if (style == DRAW_FILL) {
                    Draw_Line2(line, 5, 0x80FFFFFF, true);
                    drawFace(face, true, 0x20FF0000);
                }
            } else if (m_Attr[i].m_Kind & AK_HIT_INFO::KIND_FLOOR) {
                if (style == DRAW_LINE) {
                    Draw_Line2(line, 5, 0x80FFFFFF, true);
                } else if (style == DRAW_FILL) {
                    Draw_Line2(line, 5, 0x80FFFFFF, true);
                    drawFace(face, true, 0x20FFFFFF);
                }
            } else if (m_Attr[i].m_Kind & AK_HIT_INFO::KIND_CEILING) {
                if (style == DRAW_LINE) {
                    Draw_Line2(line, 5, 0x8000FFFF, true);
                } else if (style == DRAW_FILL) {
                    Draw_Line2(line, 5, 0x80FFFFFF, true);
                    drawFace(face, true, 0x2000FFFF);
                }
            } else {
                if (style == DRAW_LINE) {
                    Draw_Line2(line, 5, 0x80808080, true);
                } else if (style == DRAW_FILL) {
                    Draw_Line2(line, 5, 0x80FFFFFF, true);
                    drawFace(face, true, 0x80808080);
                }
            }
            break;
        case DRAW_MATERIAL:
            if (style == DRAW_LINE) {
                u32 color;
                switch (m_Attr[i].m_Material) {
                case AK_HIT_INFO::MATERIAL_SAND:
                    color = 0x8000FFFF;
                    break;
                case AK_HIT_INFO::MATERIAL_WOOD:
                    color = 0x80FF0000;
                    break;
                case AK_HIT_INFO::MATERIAL_IRON:
                    color = 0x80808080;
                    break;
                case AK_HIT_INFO::MATERIAL_STONE_TILE:
                    color = 0x8000FF00;
                    break;
                case AK_HIT_INFO::MATERIAL_ROCK:
                    color = 0x80FFFFFF;
                    break;
                case AK_HIT_INFO::MATERIAL_NONE:
                    color = 0x800000FF;
                    break;
                case AK_HIT_INFO::MATERIAL_CARPET:
                    color = 0x800000FF;
                    break;
                case AK_HIT_INFO::MATERIAL_WATER:
                    color = 0x800000FF;
                    break;
                case AK_HIT_INFO::MATERIAL_PLANT:
                    color = 0x800000FF;
                    break;
                case AK_HIT_INFO::MATERIAL_DESERT:
                    color = 0x800000FF;
                    break;
                default:
                    color = 0x800000FF;
                    break;
                }
                Draw_Line2(line, 5, color, true);
            } else if (style == DRAW_FILL) {
                u32 color;
                switch (m_Attr[i].m_Material) {
                case AK_HIT_INFO::MATERIAL_SAND:
                    color = 0x2000FFFF;
                    break;
                case AK_HIT_INFO::MATERIAL_WOOD:
                    color = 0x20FF0000;
                    break;
                case AK_HIT_INFO::MATERIAL_IRON:
                    color = 0x20808080;
                    break;
                case AK_HIT_INFO::MATERIAL_STONE_TILE:
                    color = 0x2000FF00;
                    break;
                case AK_HIT_INFO::MATERIAL_ROCK:
                    color = 0x20FFFFFF;
                    break;
                case AK_HIT_INFO::MATERIAL_NONE:
                    color = 0x200000FF;
                    break;
                case AK_HIT_INFO::MATERIAL_CARPET:
                    color = 0x200000FF;
                    break;
                case AK_HIT_INFO::MATERIAL_WATER:
                    color = 0x200000FF;
                    break;
                case AK_HIT_INFO::MATERIAL_PLANT:
                    color = 0x200000FF;
                    break;
                case AK_HIT_INFO::MATERIAL_DESERT:
                    color = 0x200000FF;
                    break;
                default:
                    color = 0x200000FF;
                    break;
                }
                Draw_Line2(line, 5, 0x80FFFFFF, true);
                drawFace(face, true, color);
            }
            break;
        case DRAW_FLAG_0 ... DRAW_FLAG_MAX: {
            int no = mode - DRAW_FLAG_0;
            u32 bit[32] = {
                0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
                0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
                0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
                0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
            };
            if (m_Attr[i].m_Flag & bit[no]) {
                if (style == DRAW_LINE) {
                    Draw_Line2(line, 5, 0x80FFFFFF, true);
                } else if (style == DRAW_FILL) {
                    Draw_Line2(line, 5, 0x80FFFFFF, true);
                    drawFace(face, true, 0x20FFFFFF);
                }
            } else {
                if (style == DRAW_LINE) {
                    Draw_Line2(line, 5, 0x800000FF, true);
                } else if (style == DRAW_FILL) {
                    Draw_Line2(line, 5, 0x80FFFFFF, true);
                    drawFace(face, true, 0x200000FF);
                }
            }
            break;
        }
        }
    }
}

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
    m_pData->m_pHideModel = (AKG_HIDE_MODEL *)((u32)m_pData + (u32)m_pData->m_pHideModel);
    m_pGroup = m_pData->m_pGroup;
    m_pAttr = m_pData->m_pAttr;
    m_pVtx = m_pData->m_pVtx;
    m_pNormal = m_pData->m_pNormal;
    m_pFace = m_pData->m_pFace;
    m_pCell = m_pData->m_pCell;
    m_pFaceList = m_pData->m_pFaceList;
    m_pHideModel = m_pData->m_pHideModel;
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
    m_pHideModel = 0;
    releaseAll();
}

void cCollisionScroll::move() {
    for (cCollisionScrollSolid *p = m_pSolid; p; p = p->m_pNext) {
        p->update();
    }
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_DRAW_COLL)) {
        cPlBase *pPl = Getplayer();
        cVec pos(0.0f, 0.0f, 0.0f);
        if (CamManager.isCk_CamClass(cCamManager::CAM_CLASS_LOCK)) {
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

/* Shows the number and the material of a face on the screen. GUESS: nothing calls this function, all that is left of it in the game are its texts */
void printMaterial(int x, int y, int no, const AK_HIT_INFO &info) {
    printf(x, y, 0, 4, "%d", no);
    static const char *const names[] = {
        "NONE", "SAND", "WOOD", "IRON", "STONE_TILE", "ROCK", "CARPET", "WATER", "PLANT", "DESERT", "10",
        "11", "12", "13", "14", "15", "16", "17", "18", "19", "20"
    };
    if (info.m_Material < sizeof(names) / sizeof(names[0])) {
        printf(x, y + 16, 0, 4, "%s:%d", names[info.m_Material], info.m_Material);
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

int cCollisionScroll::checkLine(const cVec &from, const cVec &to, cVec *pHit, cVec *pNormal, u32 mask, u32 noMask, AK_HIT_INFO **ppInfo, u32 infoMax, u32 *pInfoNum,
                                cGameObj **ppObj, u32 objMax, u32 *pObjNum, bool isFirst) {
    if (!m_pData) {
        return 0;
    }
    m_AllFrom = m_From = from;
    m_AllTo = m_To = to;
    m_Dir = (m_AllTo - m_AllFrom).normalize();
    m_Mask = mask;
    m_DistMin = m_Dist = getDistSq(from, to);
    m_ppInfo = ppInfo;
    m_InfoMax = infoMax;
    m_IsFirst = isFirst;
    m_NoMask = noMask;
    m_InfoNum = 0;
    m_IsHit = false;
    if (!setCheckArea(m_AllFrom, m_AllTo)) {
        return 0;
    }
    clearChecked(m_StartX, m_EndX, m_StartY, m_EndY, m_StartZ, m_EndZ, m_Mask);
    u32 no[3]; /* the last one is not used */
    for (u32 x = m_StartX; x <= m_EndX; x++) {
        no[0] = x * m_CellNumY * m_CellNumZ;
        for (u32 y = m_StartY; y <= m_EndY; y++) {
            no[1] = y * m_CellNumZ;
            for (u32 z = m_StartZ; z <= m_EndZ; z++) {
                const AKG_CELL *pCell = &m_pCell[no[0] + no[1] + z];
                if (pCell->m_ListNo == AKG_CELL::EMPTY) {
                    continue;
                }
                const u16 *pList = &m_pFaceList[pCell->m_ListNo];
                if (m_Mask & AK_HIT_INFO::KIND_WALL) {
                    const u16 *pNo = pList;
                    for (u32 n = pCell->m_WallNum; n--;) {
                        checkLineFace(*pNo++);
                    }
                }
                if (m_Mask & AK_HIT_INFO::KIND_FLOOR) {
                    const u16 *pNo = pList + pCell->m_WallNum;
                    for (u32 n = pCell->m_FloorNum; n--;) {
                        checkLineFace(*pNo++);
                    }
                }
                if (m_Mask & AK_HIT_INFO::KIND_CEILING) {
                    const u16 *pNo = pList + pCell->m_WallNum + pCell->m_FloorNum;
                    for (u32 n = pCell->m_CeilingNum; n--;) {
                        checkLineFace(*pNo++);
                    }
                }
            }
        }
    }
    checkLineSolid(ppObj, objMax, pObjNum);
    if (m_IsHit) {
        if (pHit) {
            *pHit = m_HitPos;
        }
        if (pNormal) {
            *pNormal = m_HitNormal.normalize();
        }
        if (pInfoNum) {
            *pInfoNum = m_InfoNum;
        }
    }
    return m_IsHit;
}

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

void cCollisionScroll::checkLineFace(int no) {
    AKG_FACE *pFace = &m_pFace[no];
    AK_HIT_INFO *pInfo = &m_pAttr[pFace->m_AttrNo];
    if (pFace->m_Flag & (AKG_FACE::FLAG_OFF | AKG_FACE::FLAG_CHECKED)) {
        return;
    }
    pFace->m_Flag |= AKG_FACE::FLAG_CHECKED;
    if (pInfo->m_Flag & m_NoMask) {
        return;
    }
    cVec normal;
    normal.x = m_pNormal[pFace->m_NormalNo].x;
    normal.y = m_pNormal[pFace->m_NormalNo].y;
    normal.z = m_pNormal[pFace->m_NormalNo].z;
    if (sceVu0InnerProduct(m_Dir, normal) >= 0.0f) {
        return;
    }
    u32 no0 = pFace->m_VtxNo[0];
    u32 no1 = pFace->m_VtxNo[1];
    u32 no2 = pFace->m_VtxNo[2];
    u32 no3 = pFace->m_VtxNo[3];
    cVec pos[4];
    cVec hit;
    u32 vtxNo[4] = { no0, no1, no2, no3 };
    u16 bound = pFace->m_BoundVtx;
    cVec min;
    cVec max;
    min.x = m_pVtx[vtxNo[bound & 3]].x;
    max.x = m_pVtx[vtxNo[(bound >> 2) & 3]].x;
    min.y = m_pVtx[vtxNo[(bound >> 4) & 3]].y;
    max.y = m_pVtx[vtxNo[(bound >> 6) & 3]].y;
    min.z = m_pVtx[vtxNo[(bound >> 8) & 3]].z;
    max.z = m_pVtx[vtxNo[(bound >> 10) & 3]].z;
    m_CheckMin = m_From;
    m_CheckMax = m_To;
    sortMinMax(m_CheckMin, m_CheckMax);
    if (!isOverlap(min, max, m_CheckMin, m_CheckMax)) {
        return;
    }
    const AKG_VEC *pVtx = &m_pVtx[no0];
    pos[0].x = pVtx->x;
    pos[0].y = pVtx->y;
    pos[0].z = pVtx->z;
    pVtx = &m_pVtx[no1];
    pos[1].x = pVtx->x;
    pos[1].y = pVtx->y;
    pos[1].z = pVtx->z;
    pVtx = &m_pVtx[no2];
    pos[2].x = pVtx->x;
    pos[2].y = pVtx->y;
    pos[2].z = pVtx->z;
    int isHit;
    if (!(pFace->m_Flag & AKG_FACE::FLAG_QUAD)) {
        isHit = LineTriangle(m_From, m_To, pos, &hit);
    } else {
        pVtx = &m_pVtx[no3];
        pos[3].x = pVtx->x;
        pos[3].y = pVtx->y;
        pos[3].z = pVtx->z;
        isHit = LineSquare(m_From, m_To, pos, normal, &hit);
    }
    if (!isHit) {
        return;
    }
    addInfo(pInfo);
    m_Dist = getDistSq(m_From, hit);
    if (m_Dist <= m_DistMin) {
        m_HitNormal = normal;
        m_DistMin = m_Dist;
        m_HitPos = hit;
        if (m_IsFirst) {
            m_To = m_HitPos;
        }
    }
    m_IsHit = true;
}

void cCollisionScroll::checkSphereFace(int no) {
    AKG_FACE *pFace = &m_pFace[no];
    AK_HIT_INFO *pInfo = &m_pAttr[pFace->m_AttrNo];
    if (pFace->m_Flag & (AKG_FACE::FLAG_OFF | AKG_FACE::FLAG_CHECKED)) {
        return;
    }
    pFace->m_Flag |= AKG_FACE::FLAG_CHECKED;
    if (pInfo->m_Flag & m_NoMask) {
        return;
    }
    u32 no0 = pFace->m_VtxNo[0];
    u32 no1 = pFace->m_VtxNo[1];
    u32 no2 = pFace->m_VtxNo[2];
    u32 no3 = pFace->m_VtxNo[3];
    cVec pos[4];
    u32 vtxNo[4] = { no0, no1, no2, no3 };
    u32 bound = pFace->m_BoundVtx;
    cVec min;
    cVec max;
    min.x = m_pVtx[vtxNo[bound & 3]].x;
    max.x = m_pVtx[vtxNo[(bound >> 2) & 3]].x;
    min.y = m_pVtx[vtxNo[(bound >> 4) & 3]].y;
    max.y = m_pVtx[vtxNo[(bound >> 6) & 3]].y;
    min.z = m_pVtx[vtxNo[(bound >> 8) & 3]].z;
    max.z = m_pVtx[vtxNo[(bound >> 10) & 3]].z;
    int startX = m_StartX;
    int endX = m_EndX;
    int startY = m_StartY;
    int endY = m_EndY;
    int startZ = m_StartZ;
    int endZ = m_EndZ;
    cVec from(m_HitPos.x - m_Radius, m_HitPos.y - m_Radius, m_HitPos.z - m_Radius);
    cVec to(m_HitPos.x + m_Radius, m_HitPos.y + m_Radius, m_HitPos.z + m_Radius);
    if (!setCheckArea(from, to)) {
        return;
    }
    if (startX != m_StartX || endX != m_EndX || startY != m_StartY || endY != m_EndY || startZ != m_StartZ || endZ != m_EndZ) {
        clearChecked(m_StartX, m_EndX, m_StartY, m_EndY, m_StartZ, m_EndZ, m_Mask);
    }
    if (!isOverlap(min, max, m_CheckMin, m_CheckMax)) {
        return;
    }
    const AKG_VEC *pVtx = &m_pVtx[no0];
    pos[0].x = pVtx->x;
    pos[0].y = pVtx->y;
    pos[0].z = pVtx->z;
    pVtx = &m_pVtx[no1];
    pos[1].x = pVtx->x;
    pos[1].y = pVtx->y;
    pos[1].z = pVtx->z;
    pVtx = &m_pVtx[no2];
    pos[2].x = pVtx->x;
    pos[2].y = pVtx->y;
    pos[2].z = pVtx->z;
    cVec normal;
    cVec nearest;
    int isHit;
    if (!(pFace->m_Flag & AKG_FACE::FLAG_QUAD)) {
        {
            sceVu0OuterProduct(normal, pos[1] - pos[0], pos[2] - pos[0]);
            sceVu0Normalize(normal, normal);
        }
        cVec dir[3];
        dir[0] = (pos[0] - m_HitPos).normalize();
        dir[1] = (pos[1] - m_HitPos).normalize();
        dir[2] = (pos[2] - m_HitPos).normalize();
        if (sceVu0InnerProduct(normal, dir[0]) >= 0.0f && sceVu0InnerProduct(normal, dir[1]) >= 0.0f && sceVu0InnerProduct(normal, dir[2]) >= 0.0f) {
            return;
        }
        isHit = SphereTriangle(m_HitPos, m_Radius, pos[0], pos[1], pos[2], &nearest);
    } else {
        pVtx = &m_pVtx[no3];
        pos[3].x = pVtx->x;
        pos[3].y = pVtx->y;
        pos[3].z = pVtx->z;
        {
            sceVu0OuterProduct(normal, pos[1] - pos[0], pos[3] - pos[0]);
            sceVu0Normalize(normal, normal);
        }
        cVec dir[4];
        dir[0] = (pos[0] - m_HitPos).normalize();
        dir[1] = (pos[1] - m_HitPos).normalize();
        dir[2] = (pos[2] - m_HitPos).normalize();
        dir[3] = (pos[3] - m_HitPos).normalize();
        if (sceVu0InnerProduct(normal, dir[0]) >= 0.0f && sceVu0InnerProduct(normal, dir[1]) >= 0.0f && sceVu0InnerProduct(normal, dir[2]) >= 0.0f && sceVu0InnerProduct(normal, dir[3]) >= 0.0f) {
            return;
        }
        isHit = SphereSquare(m_HitPos, m_Radius, pos[0], pos[1], pos[2], pos[3], &nearest);
    }
    if (!isHit) {
        return;
    }
    f32 dist = (m_HitPos.x - nearest.x) * (m_HitPos.x - nearest.x) + (m_HitPos.z - nearest.z) * (m_HitPos.z - nearest.z);
    nearest.y = m_SpherePos.y;
    f32 push[4];
    sceVu0SubVector(push, nearest, m_HitPos);
    sceVu0ScaleVector(push, push, m_Radius);
    sceVu0DivVector(push, push, fpuSqrt(dist));
    sceVu0SubVector(push, nearest, push);
    m_HitPos = push;
    if (m_ppInfo) {
        if (m_InfoNum < m_InfoMax) {
            m_ppInfo[m_InfoNum] = pInfo;
            m_InfoNum++;
        }
    }
    m_IsHit = true;
}

void cCollisionScroll::checkLineSolid(cGameObj **ppObj, u32 objMax, u32 *pObjNum) {
    cVec hit;
    bool isHit; /* FAKE: never read. It keeps the constant of m_IsHit in a register of its own */
    if (pObjNum) {
        *pObjNum = 0;
    }
    for (cCollisionScrollSolid *pSolid = m_pSolid; pSolid; pSolid = pSolid->m_pNext) {
        if (!bitTest(pSolid->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE)) {
            continue;
        }
        if (!isOverlap(m_CheckMin, m_CheckMax, pSolid->m_Min, pSolid->m_Max)) {
            continue;
        }
        switch (pSolid->m_Type) {
        case cCollisionScrollSolid::TYPE_BOARD: {
            cCollisionScrollBoard *p = (cCollisionScrollBoard *)pSolid;
            AK_HIT_INFO *pInfo = &p->m_Attr;
            if (!(pInfo->m_Kind & m_Mask)) {
                break;
            }
            if (pInfo->m_Flag & m_NoMask) {
                break;
            }
            const cVec *pCorner = p->m_Corner;
            cVec pos[4];
            pos[0] = pCorner[s_BoardFace[0]];
            pos[1] = pCorner[s_BoardFace[1]];
            pos[2] = pCorner[s_BoardFace[2]];
            pos[3] = pCorner[s_BoardFace[3]];
            cVec normal;
            {
                cVec edge[2];
                sceVu0Normalize(edge[0], pos[1] - pos[0]);
                sceVu0Normalize(edge[1], pos[3] - pos[0]);
                sceVu0OuterProduct(normal, edge[0], edge[1]);
            }
            if (sceVu0InnerProduct(m_Dir, normal) < 0.0f) {
                if (LineSquare(m_From, m_To, pos, normal, &hit)) {
                    addInfo(pInfo);
                    if (ppObj && pObjNum && objMax) {
                        if (m_IsFirst) {
                            if (p->m_pObj) {
                                ppObj[0] = (cGameObj *)p->m_pObj;
                                *pObjNum = 1;
                            }
                        } else if (*pObjNum < objMax) {
                            if (p->m_pObj) {
                                ppObj[*pObjNum] = (cGameObj *)p->m_pObj;
                                (*pObjNum)++;
                            }
                        }
                    }
                    m_Dist = getDistSq(m_From, hit);
                    if (m_Dist < m_DistMin) {
                        cVec edge[2];
                        edge[0] = pCorner[s_BoardFace[1]] - pCorner[s_BoardFace[0]];
                        edge[1] = pCorner[s_BoardFace[3]] - pCorner[s_BoardFace[0]];
                        sceVu0OuterProduct(m_HitNormal, edge[0], edge[1]);
                        sceVu0Normalize(m_HitNormal, m_HitNormal);
                        m_DistMin = m_Dist;
                        m_HitPos = hit;
                        if (m_IsFirst) {
                            m_To = m_HitPos;
                        }
                    }
                    m_IsHit = isHit = true;
                }
            }
            break;
        }
        case cCollisionScrollSolid::TYPE_BOX: {
            cCollisionScrollBox *p = (cCollisionScrollBox *)pSolid;
            for (u32 i = 0; i < cCollisionScrollBox::FACE_NUM; i++) {
                AK_HIT_INFO *pInfo = &p->m_Attr[i];
                if (!(pInfo->m_Kind & m_Mask)) {
                    continue;
                }
                if (pInfo->m_Flag & m_NoMask) {
                    continue;
                }
                const cVec *pCorner = p->m_Corner;
                cVec pos[4];
                pos[0] = pCorner[s_BoxFace[i][0]];
                pos[1] = pCorner[s_BoxFace[i][1]];
                pos[2] = pCorner[s_BoxFace[i][2]];
                pos[3] = pCorner[s_BoxFace[i][3]];
                cVec normal;
                {
                    cVec edge[2];
                    sceVu0Normalize(edge[0], pos[1] - pos[0]);
                    sceVu0Normalize(edge[1], pos[3] - pos[0]);
                    sceVu0OuterProduct(normal, edge[0], edge[1]);
                }
                if (sceVu0InnerProduct(m_Dir, normal) < 0.0f) {
                    if (LineSquare(m_From, m_To, pos, normal, &hit)) {
                        addInfo(pInfo);
                        if (ppObj && pObjNum && objMax) {
                            if (m_IsFirst) {
                                if (p->m_pObj) {
                                    ppObj[0] = (cGameObj *)p->m_pObj;
                                    *pObjNum = 1;
                                }
                            } else if (*pObjNum < objMax) {
                                bool isNew = true;
                                for (u32 j = 0; j < *pObjNum; j++) {
                                    if (ppObj[j] == p->m_pObj) {
                                        isNew = false;
                                        break;
                                    }
                                }
                                if (isNew && p->m_pObj) {
                                    ppObj[*pObjNum] = (cGameObj *)p->m_pObj;
                                    (*pObjNum)++;
                                }
                            }
                        }
                        m_Dist = getDistSq(m_From, hit);
                        if (m_Dist < m_DistMin) {
                            cVec edge[2];
                            edge[0] = pCorner[s_BoxFace[i][1]] - pCorner[s_BoxFace[i][0]];
                            edge[1] = pCorner[s_BoxFace[i][3]] - pCorner[s_BoxFace[i][0]];
                            sceVu0OuterProduct(m_HitNormal, edge[0], edge[1]);
                            sceVu0Normalize(m_HitNormal, m_HitNormal);
                            m_DistMin = m_Dist;
                            m_HitPos = hit;
                            if (m_IsFirst) {
                                m_To = m_HitPos;
                            }
                        }
                        m_IsHit = isHit = true;
                    }
                }
            }
            break;
        }
        }
    }
}

/* pushes the sphere out of the boards and boxes */
void cCollisionScroll::checkSphereSolid(cObj *pObj) {
    cVec nearest;
    for (cCollisionScrollSolid *pSolid = m_pSolid; pSolid; pSolid = pSolid->m_pNext) {
        if (!pSolid->isActive()) {
            continue;
        }
        m_CheckMin = cVec(m_HitPos.x - m_Radius, m_HitPos.y - m_Radius, m_HitPos.z - m_Radius);
        m_CheckMax = cVec(m_HitPos.x + m_Radius, m_HitPos.y + m_Radius, m_HitPos.z + m_Radius);
        if (!isInCheckArea(pSolid)) {
            continue;
        }
        switch (pSolid->m_Type) {
        case cCollisionScrollSolid::TYPE_BOARD: {
            cCollisionScrollBoard *p = (cCollisionScrollBoard *)pSolid;
            AK_HIT_INFO *pInfo = &p->m_Attr;
            if (!isInMask(pInfo->m_Kind)) {
                break;
            }
            if (isInNoMask(pInfo->m_Flag)) {
                break;
            }
            const cVec *pos[4] = { &p->m_Corner[s_BoardFace[0]], &p->m_Corner[s_BoardFace[1]], &p->m_Corner[s_BoardFace[2]], &p->m_Corner[s_BoardFace[3]] };
            cVec normal;
            sceVu0OuterProduct(normal, *pos[1] - *pos[0], *pos[3] - *pos[0]);
            sceVu0Normalize(normal, normal);
            cVec dir[4];
            dir[0] = (*pos[0] - m_HitPos).normalize();
            dir[1] = (*pos[1] - m_HitPos).normalize();
            dir[2] = (*pos[2] - m_HitPos).normalize();
            dir[3] = (*pos[3] - m_HitPos).normalize();
            if (sceVu0InnerProduct(normal, dir[0]) >= 0.0f && sceVu0InnerProduct(normal, dir[1]) >= 0.0f && sceVu0InnerProduct(normal, dir[2]) >= 0.0f && sceVu0InnerProduct(normal, dir[3]) >= 0.0f) {
                break;
            }
            if (SphereSquare(m_HitPos, m_Radius, *pos[0], *pos[1], *pos[2], *pos[3], &nearest)) {
                f32 dist = (m_HitPos.x - nearest.x) * (m_HitPos.x - nearest.x) + (m_HitPos.z - nearest.z) * (m_HitPos.z - nearest.z);
                nearest.y = m_SpherePos.y;
                f32 push[4];
                sceVu0SubVector(push, nearest, m_HitPos);
                sceVu0ScaleVector(push, push, m_Radius);
                sceVu0DivVector(push, push, fpuSqrt(dist));
                sceVu0SubVector(push, nearest, push);
                m_HitPos = push;
                if (m_ppInfo) {
                    if (m_InfoNum < m_InfoMax) {
                        m_ppInfo[m_InfoNum] = pInfo;
                        m_InfoNum++;
                    }
                }
                p->addTouch(pObj);
                m_IsHit = true;
            }
            break;
        }
        case cCollisionScrollSolid::TYPE_BOX: {
            cCollisionScrollBox *p = (cCollisionScrollBox *)pSolid;
            for (u32 i = 0; i < cCollisionScrollBox::FACE_NUM; i++) {
                AK_HIT_INFO *pInfo = &p->m_Attr[i];
                if (!isInMask(pInfo->m_Kind)) {
                    continue;
                }
                if (isInNoMask(pInfo->m_Flag)) {
                    continue;
                }
                const cVec *pos[4] = { &p->m_Corner[s_BoxFace[i][0]], &p->m_Corner[s_BoxFace[i][1]], &p->m_Corner[s_BoxFace[i][2]], &p->m_Corner[s_BoxFace[i][3]] };
                cVec normal;
                sceVu0OuterProduct(normal, *pos[1] - *pos[0], *pos[3] - *pos[0]);
                sceVu0Normalize(normal, normal);
                cVec dir[4];
                dir[0] = (*pos[0] - m_HitPos).normalize();
                dir[1] = (*pos[1] - m_HitPos).normalize();
                dir[2] = (*pos[2] - m_HitPos).normalize();
                dir[3] = (*pos[3] - m_HitPos).normalize();
                if (sceVu0InnerProduct(normal, dir[0]) >= 0.0f && sceVu0InnerProduct(normal, dir[1]) >= 0.0f && sceVu0InnerProduct(normal, dir[2]) >= 0.0f && sceVu0InnerProduct(normal, dir[3]) >= 0.0f) {
                    continue;
                }
                if (SphereSquare(m_HitPos, m_Radius, *pos[0], *pos[1], *pos[2], *pos[3], &nearest)) {
                    f32 dist = (m_HitPos.x - nearest.x) * (m_HitPos.x - nearest.x) + (m_HitPos.z - nearest.z) * (m_HitPos.z - nearest.z);
                    nearest.y = m_SpherePos.y;
                    f32 push[4];
                    sceVu0SubVector(push, nearest, m_HitPos);
                    sceVu0ScaleVector(push, push, m_Radius);
                    sceVu0DivVector(push, push, fpuSqrt(dist));
                    sceVu0SubVector(push, nearest, push);
                    m_HitPos = push;
                    if (m_ppInfo) {
                        if (m_InfoNum < m_InfoMax) {
                            m_ppInfo[m_InfoNum] = pInfo;
                            m_InfoNum++;
                        }
                    }
                    p->addTouch(pObj);
                    m_IsHit = true;
                }
            }
            break;
        }
        }
    }
}

int ChkLine(const cVec &from, const cVec &to, cVec *pHit, cVec *pNormal, u32 mask, u32 noMask, AK_HIT_INFO **ppInfo, u32 infoMax, u32 *pInfoNum,
            cGameObj **ppObj, u32 objMax, u32 *pObjNum, bool isFirst) {
    if (isFirst) {
        f32 length = capVu0Length((to - from).v);
        cVec pos[2];
        cVec dir = (to - from).normalize();
        if (length == 0.0f) {
            return 0;
        }
        /* piece by piece, so that few cells have to be searched */
        f32 step = 8.0f / length;
        /* FAKE: the two empty loops; the game's code is in the order that they give, as if a macro without contents stood there */
        do { } while (0);
        if (step > 1.0f) {
            step = 1.0f;
        } else {
            if (step <= 0.0f) {
                return 0;
            }
            do { } while (0);
        }
        f32 start = 0.0f;
        f32 end = step;
        while (1) {
            pos[0] = from + dir * (length * start);
            pos[1] = from + dir * (length * end);
            if (g_CollScr.checkLine(pos[0], pos[1], pHit, pNormal, mask, noMask, ppInfo, infoMax, pInfoNum, ppObj, objMax, pObjNum, isFirst)) {
                return 1;
            }
            if (end >= 1.0f) {
                return 0;
            }
            start += step;
            start -= step / 100.0f;
            end = start + step;
            if (end > 1.0f) {
                end = 1.0f;
            }
        }
    }
    return g_CollScr.checkLine(from, to, pHit, pNormal, mask, noMask, ppInfo, infoMax, pInfoNum, ppObj, objMax, pObjNum, false);
}

/* num faces out of the list of a cell */
inline void checkSphereFaces(cCollisionScroll *pScr, const u16 *pNo, u32 num) {
    while (num--) {
        pScr->checkSphereFace(*pNo++);
    }
}

int cCollisionScroll::checkSphere(cObj *pObj, const cVec &pos, f32 radius, cVec *pHit, u32 mask, u32 noMask, AK_HIT_INFO **ppInfo, u32 infoMax, u32 *pInfoNum) {
    if (!m_pData) {
        return 0;
    }
    m_Mask = mask;
    m_NoMask = noMask;
    m_ppInfo = ppInfo;
    m_InfoMax = infoMax;
    m_InfoNum = 0;
    m_IsHit = false;
    m_SpherePos = pos;
    m_HitPos = m_SpherePos;
    m_Radius = radius;
    cVec from(m_SpherePos.x - radius, m_SpherePos.y - radius, m_SpherePos.z - radius);
    cVec to(m_SpherePos.x + radius, m_SpherePos.y + radius, m_SpherePos.z + radius);
    if (!setCheckArea(from, to)) {
        return 0;
    }
    clearChecked(m_StartX, m_EndX, m_StartY, m_EndY, m_StartZ, m_EndZ, m_Mask);
    u32 no[3]; /* the last one is not used */
    for (u32 x = m_StartX; x <= m_EndX; x++) {
        no[0] = x * m_CellNumY * m_CellNumZ;
        for (u32 y = m_StartY; y <= m_EndY; y++) {
            no[1] = y * m_CellNumZ;
            for (u32 z = m_StartZ; z <= m_EndZ; z++) {
                const AKG_CELL *pCell = &m_pCell[no[0] + no[1] + z];
                if (pCell->m_ListNo == AKG_CELL::EMPTY) {
                    continue;
                }
                const u16 *pList = &m_pFaceList[pCell->m_ListNo];
                if (m_Mask & AK_HIT_INFO::KIND_WALL) {
                    const u16 *pNo = pList;
                    checkSphereFaces(this, pNo, pCell->m_WallNum);
                }
                if (m_Mask & AK_HIT_INFO::KIND_FLOOR) {
                    const u16 *pNo = pList + pCell->m_WallNum;
                    checkSphereFaces(this, pNo, pCell->m_FloorNum);
                }
                if (m_Mask & AK_HIT_INFO::KIND_CEILING) {
                    const u16 *pNo = pList + pCell->m_WallNum + pCell->m_FloorNum;
                    checkSphereFaces(this, pNo, pCell->m_CeilingNum);
                }
            }
        }
    }
    checkSphereSolid(pObj);
    if (m_IsHit) {
        if (pHit) {
            *pHit = m_HitPos;
        }
        if (pInfoNum) {
            *pInfoNum = m_InfoNum;
        }
    }
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_DRAW_COLL)) {
        Circle_line2(m_SpherePos, m_Radius, m_IsHit ? 0x800000FF : 0x80FF0000, true, 1);
    }
    return m_IsHit;
}

void cCollisionScroll::draw(const cVec &pos) {
    if (!bitCk(Sys.m_Flag58c, cSys::FLAG58C_DRAW_COLL)) {
        return;
    }
    if (!m_pData) {
        return;
    }
    if (pos.x < m_Min.x || pos.y < m_Min.y || pos.z < m_Min.z || pos.x > m_Max.x || pos.y > m_Max.y || pos.z > m_Max.z) {
        return;
    }
    cVec dir = pos - m_Min;
    u32 x = (int)(dir.x / m_CellSize.x);
    u32 y = (int)(dir.y / m_CellSize.y);
    u32 z = (int)(dir.z / m_CellSize.z);
    const AKG_CELL *pCell = &m_pCell[(x * m_CellNumY + y) * m_CellNumZ + z];
    if (pCell->m_ListNo == AKG_CELL::EMPTY) {
        return;
    }
    const u16 *pList = &m_pFaceList[pCell->m_ListNo];
    u32 num = pCell->m_WallNum + pCell->m_FloorNum + pCell->m_CeilingNum;
    for (u32 i = 0; i < num; i++) {
                const AK_HIT_INFO *pInfo = &m_pAttr[m_pFace[*pList].m_AttrNo];
        u32 color = 0x800000FF;
        if (pInfo->m_Kind & AK_HIT_INFO::KIND_FLOOR) {
            color = 0x80FFFFFF;
        } else if (pInfo->m_Kind & AK_HIT_INFO::KIND_WALL) {
            color = 0x80FF0000;
        } else if (pInfo->m_Kind & AK_HIT_INFO::KIND_CEILING) {
            color = 0x8000FFFF;
        }
        const AKG_FACE *pFace = &m_pFace[*pList];
        u32 no0 = pFace->m_VtxNo[0];
        u32 no1 = pFace->m_VtxNo[1];
        u32 no2 = pFace->m_VtxNo[2];
        u32 no3 = pFace->m_VtxNo[3];
        if (!(pFace->m_Flag & AKG_FACE::FLAG_QUAD)) {
            cVec line[4];
            line[0].x = m_pVtx[no0].x;
            line[0].y = m_pVtx[no0].y;
            line[0].z = m_pVtx[no0].z;
            line[1].x = m_pVtx[no1].x;
            line[1].y = m_pVtx[no1].y;
            line[1].z = m_pVtx[no1].z;
            line[2].x = m_pVtx[no2].x;
            line[2].y = m_pVtx[no2].y;
            line[2].z = m_pVtx[no2].z;
            line[3].x = m_pVtx[no0].x;
            line[3].y = m_pVtx[no0].y;
            line[3].z = m_pVtx[no0].z;
            Draw_Line2(line, 4, color, true);
        } else {
            cVec line[5];
            line[0].x = m_pVtx[no0].x;
            line[0].y = m_pVtx[no0].y;
            line[0].z = m_pVtx[no0].z;
            line[1].x = m_pVtx[no1].x;
            line[1].y = m_pVtx[no1].y;
            line[1].z = m_pVtx[no1].z;
            line[2].x = m_pVtx[no2].x;
            line[2].y = m_pVtx[no2].y;
            line[2].z = m_pVtx[no2].z;
            line[3].x = m_pVtx[no3].x;
            line[3].y = m_pVtx[no3].y;
            line[3].z = m_pVtx[no3].z;
            line[4].x = m_pVtx[no0].x;
            line[4].y = m_pVtx[no0].y;
            line[4].z = m_pVtx[no0].z;
            Draw_Line2(line, 5, color, true);
        }
        pList++;
    }
}

int ChkCollScrGround(cGameObj &obj, f32 height, cVec *pHit, cVec *pNormal, AK_HIT_INFO **ppInfo) {
    cVec from;
    cVec to;
    cVec dir;
    dir = *obj.m_pPos - obj.m_PosOld;
    dir.y = 0.0f;
    f32 length = sqrtf(dir.magnitudeSq());
    dir = dir.normalize();
    if (length >= 1.5f) {
        /* in steps, so that it keeps to the ground on its way */
        f32 y = obj.m_PosOld.y + 1.0f;
        f32 dist = 1.5f;
        do {
            from = obj.m_PosOld + dir * dist;
            from.y = y;
            to = from;
            to.y -= height;
            cVec hit;
            if (g_CollScr.checkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_FLOOR, AK_HIT_INFO::FLAG_WATER, 0, 0, 0, 0, 0, 0, true)) {
                y = hit.y + 1.0f;
            }
            dist += 1.5f;
        } while (!(dist >= length));
        from = to = *obj.m_pPos;
        from.y = y;
        to.y -= height;
    } else {
        from = to = *obj.m_pPos;
        from.y += 1.0f;
        to.y -= height;
    }
    u32 max = 0;
    if (ppInfo) {
        max = 1;
    }
    if (ChkLine(from, to, pHit, pNormal, AK_HIT_INFO::KIND_FLOOR, AK_HIT_INFO::FLAG_WATER, ppInfo, max, 0, 0, 0, 0, true)) {
        return 1;
    }
    return 0;
}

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
inline u64 getName(const s8 *name) {
    u64 value = 0;
    for (int i = 0; i < 8; i++) {
        if (!name[i]) {
            break;
        }
        value |= (u64)name[i] << (i * 8);
    }
    return value;
}

void cCollisionScroll::SetCollEnable(u64 name, bool enable) {
    if (!m_pData) {
        return;
    }
    for (u32 i = 0; i < m_pData->m_GroupNum; i++) {
        if (name == getName(m_pGroup[i].m_Name)) {
            u32 no = m_pGroup[i].m_FaceNo;
            for (u32 n = m_pGroup[i].m_FaceNum; n--; no++) {
                if (enable) {
                    m_pFace[no].m_Flag &= ~(u32)AKG_FACE::FLAG_OFF;
                } else {
                    m_pFace[no].m_Flag |= AKG_FACE::FLAG_OFF;
                }
            }
            return;
        }
    }
}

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

AKG_HIDE_MODEL *cCollisionScroll::getHideModel(u16 no) {
    return &m_pHideModel[no];
}

/* Draws a box from its corners, as squares. GUESS: nothing calls this function, all that is left of it in the game is its table */
void drawBoxSquare(const cVec *pCorner, u32 color) {
    cVec pos[4];
    for (int i = 0; i < cCollisionScrollBox::FACE_NUM; i++) {
        for (int j = 0; j < 4; j++) {
            pos[j] = pCorner[s_BoxSquare[i][j]];
        }
        drawFace(pos, 1, color);
    }
}

/* The same as triangles. GUESS: nothing calls this function, all that is left of it in the game is its table */
void drawBoxTriangle(const cVec *pCorner, u32 color) {
    cVec pos[3];
    for (int i = 0; i < cCollisionScrollBox::FACE_NUM * 2; i++) {
        const int *pNo = s_BoxTriangle[i];
        for (int j = 0; j < 3; j++) {
            pos[j] = pCorner[pNo[j]];
        }
        drawFace(pos, 0, color);
    }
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

inline void cCollisionScroll::sortMinMax(cVec &min, cVec &max) {
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%0)\n"
        "lqc2 $vf5, 0(%1)\n"
        "vmini.xyzw $vf6, $vf4, $vf5\n"
        "vmax.xyzw $vf7, $vf4, $vf5\n"
        "sqc2 $vf6, 0(%0)\n"
        "sqc2 $vf7, 0(%1)"
        :
        : "r"(&min), "r"(&max));
}
