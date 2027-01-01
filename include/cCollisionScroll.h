/* The collision of the scenery: the faces of the room, and boards and boxes that move with objects. */
#ifndef CCOLLISIONSCROLL_H
#define CCOLLISIONSCROLL_H

#include <string.h>

#include "types.h"
#include "bit.h"
#include "vec.h"

class cGameObj;
class cObj;

/* What one face is. GUESS: the names of the members */
struct AK_HIT_INFO {
    enum eMaterial {
        MATERIAL_NONE,
        MATERIAL_SAND,
        MATERIAL_WOOD,
        MATERIAL_IRON,
        MATERIAL_STONE_TILE,
        MATERIAL_ROCK,
        MATERIAL_CARPET,
        MATERIAL_WATER,
        MATERIAL_PLANT,
        MATERIAL_DESERT
    };
    enum eKind { /* m_Kind has one of them, the mask of a search any */
        KIND_WALL = 1,
        KIND_FLOOR = 2,
        KIND_CEILING = 4, /* GUESS */
        KIND_ANY = KIND_WALL | KIND_FLOOR | KIND_CEILING
    };
    enum eFlag { /* GUESS: the names, but for the water; read from who passes and from the names of the pieces in the rooms */
        FLAG_FLY = 4,            /* what is in the air gets past it */
        FLAG_SEE_THROUGH = 8,    /* fences */
        FLAG_OBJECT = 0x10,      /* boxes, benches, barrels and other low things */
        FLAG_CLIMB = 0x20,       /* enemies climb it */
        FLAG_PATH = 0x40,        /* doors and what is climbed: the lines of the path lead through */
        FLAG_80 = 0x80,          /* most of the walls around a room */
        FLAG_100 = 0x100,        /* only ever asked together with FLAG_CLIMB */
        FLAG_NO_PLAYER = 0x200,  /* no wall for the player */
        FLAG_WATER = 0x400
    };
    enum ePass { /* the flags that a search lets out. GUESS: the names */
        PASS_PATH = FLAG_CLIMB | FLAG_PATH,
        PASS_AIR = FLAG_FLY | FLAG_CLIMB | FLAG_100,
        PASS_SIGHT = PASS_AIR | FLAG_SEE_THROUGH | FLAG_OBJECT,
        PASS_WEAPON = PASS_AIR | FLAG_OBJECT | FLAG_WATER
    };
    enum { HIDE_NO_NONE = 0xFFFF }; /* m_HideNo in a shape */

    u16 m_Material;  /* 0x0 eMaterial */
    u16 m_Kind;      /* 0x2 eKind */
    u32 m_Flag;      /* 0x4 eFlag */
    u16 m_HideNo;    /* 0x8 the first AKG_HIDE_MODEL */
    u8 m_HideScrNum; /* 0xA so many pieces of the scenery */
    u8 m_HideObjNum; /* 0xB and so many objects behind them */
    u8 field_0xc;    /* 0xC */
    u8 m_Layer;      /* 0xD */
    u16 field_0xe;   /* 0xE */
    /* size 0x10 */
};

/* A shape of the scenery that moves with an object.
   GUESS: the names of the members and of the functions */
class cCollisionScrollSolid {
public:
    enum {
        TOUCH_MAX = 8
    };
    enum eType {
        TYPE_NONE,
        TYPE_BOARD,
        TYPE_BOX
    };
    enum eFlag { /* the numbers of the bits in m_Flag */
        FLAG_ACTIVE = 0,
        FLAG_MTX = 2 /* it stands by m_pMtx, not by the place and the angles of the beginning */
    };
    enum eDrawMode { /* what the colors tell */
        DRAW_KIND,
        DRAW_MATERIAL,
        DRAW_FLAG_0, /* one for each bit of AK_HIT_INFO::m_Flag */
        DRAW_FLAG_MAX = 31
    };
    enum eDrawStyle {
        DRAW_LINE,
        DRAW_FILL
    };

    /* GUESS: the type and its names */
    struct sTouchList {
        cObj *&operator[](int no) { return m_pObj[no]; }

        cObj *m_pObj[TOUCH_MAX];
    };

    void clearTouch() {
        memset(&m_pTouchObj, 0, sizeof(m_pTouchObj));
        m_TouchNum = 0;
    }
    cCollisionScrollSolid() : m_Flag(0) {
        m_pMtx = 0;
        m_pObj = 0;
        m_pNext = 0;
        m_TouchNum = 0;
        memset(&m_pTouchObj, 0, sizeof(m_pTouchObj));
    }
    virtual ~cCollisionScrollSolid() {}
    virtual void draw(int mode, int style) = 0; /* eDrawMode, eDrawStyle */
    virtual void update() = 0; /* its place in the world */
    bool isActive() { return bitTest(m_Flag, FLAG_ACTIVE); }
    void addTouch(cObj *pObj) {
        if (m_TouchNum < TOUCH_MAX) {
            bool isNew = true;
            for (u32 i = 0; i < m_TouchNum; i++) {
                if (m_pTouchObj[i] == pObj) {
                    isNew = false;
                    break;
                }
            }
            if (isNew) {
                m_pTouchObj[m_TouchNum] = pObj;
                m_TouchNum++;
            }
        }
    }

    cCollisionScrollSolid *m_pNext; /* 0x00 */
    int m_Type;                     /* 0x04 eType */
    u32 m_Flag;                     /* 0x08 eFlag */
    cVec m_Min;                     /* 0x10 the smallest and the largest corner */
    cVec m_Max;                     /* 0x20 */
    cObj *m_pObj;                   /* 0x30 it moves with this one */
    sTouchList m_pTouchObj;         /* 0x34 who touches it in this frame */
    u32 m_TouchNum;                 /* 0x54 */
    const cMatrix *m_pMtx;          /* 0x58 */
    /* the virtual table is at 0x5C, size 0x60 */
};

/* a rectangle */
class cCollisionScrollBoard : public cCollisionScrollSolid {
public:
    enum {
        CORNER_NUM = 4
    };

    cCollisionScrollBoard(cObj *pObj, const cMatrix *mtx, const cVec &ofs, const cVec &rot, f32 width, f32 height, const AK_HIT_INFO &attr);
    virtual ~cCollisionScrollBoard();
    virtual void draw(int mode, int style);
    virtual void update();

    cVec m_ObjPos;             /* 0x60 */
    cVec m_Offset;             /* 0x70 */
    cVec m_ObjRot;             /* 0x80 */
    cVec m_Rot;                /* 0x90 */
    f32 m_Width;               /* 0xA0 */
    f32 m_Height;              /* 0xA4 */
    AK_HIT_INFO m_Attr;        /* 0xA8 */
    cVec m_Corner[CORNER_NUM]; /* 0xC0 in the world */
    /* size 0x100 */
};

class cCollisionScrollBox : public cCollisionScrollSolid {
public:
    enum {
        CORNER_NUM = 8,
        FACE_NUM = 6
    };

    cCollisionScrollBox(cObj *pObj, const cMatrix *mtx, const cVec &ofs, const cVec &rot, const cVec &size, const AK_HIT_INFO &attr0,
                        const AK_HIT_INFO &attr1, const AK_HIT_INFO &attr2, const AK_HIT_INFO &attr3, const AK_HIT_INFO &attr4,
                        const AK_HIT_INFO &attr5);
    virtual ~cCollisionScrollBox();
    virtual void draw(int mode, int style);
    virtual void update();

    cVec m_ObjPos;                /* 0x060 */
    cVec m_Offset;                /* 0x070 */
    cVec m_ObjRot;                /* 0x080 */
    cVec m_Rot;                   /* 0x090 */
    cVec m_Size;                  /* 0x0A0 */
    AK_HIT_INFO m_Attr[FACE_NUM]; /* 0x0B0 */
    cVec m_Corner[CORNER_NUM];    /* 0x110 in the world */
    /* size 0x190 */
};

/* The file "AKG" of the room, made of these. GUESS: all names; the numbers of the file become pointers when it is loaded. */
struct AKG_VEC {
    f32 x, y, z;
};

/* a model that is not shown while its part of the scenery stands in the way (HideModelMgr) */
union AKG_HIDE_MODEL {
    u64 m_Name; /* eight characters */
    struct {
        u32 m_NameLow; /* 0x0 0: the model was found */
        cObj *m_pObj;  /* 0x4 */
    };
};

/* faces that are switched on and off together */
struct AKG_GROUP {
    u8 field_0x0[8]; /* 0x00 */
    u16 m_FaceNo;    /* 0x08 the first */
    u16 m_FaceNum;   /* 0x0A */
    s8 m_Name[8];    /* 0x0C */
    /* size 0x14 */
};

struct AKG_FACE {
    enum eFlag {
        FLAG_QUAD = 1,   /* four corners, else three */
        FLAG_OFF = 2,
        FLAG_CHECKED = 4 /* by the search that runs */
    };

    u16 m_VtxNo[4];  /* 0x00 */
    u16 m_NormalNo;  /* 0x08 */
    u16 m_BoundVtx;  /* 0x0A two bits each: the corner with the smallest and the largest x, y, z */
    u16 m_AttrNo;    /* 0x0C */
    u16 field_0xe;   /* 0x0E */
    u32 m_Flag;      /* 0x10 eFlag */
    /* size 0x14 */
};

/* the faces in one part of the room: walls first, then floors, then ceilings */
struct AKG_CELL {
    enum {
        EMPTY = 0xFFFFFFFF
    };

    u32 m_ListNo;     /* 0x0 or EMPTY */
    u8 m_WallNum;     /* 0x4 */
    u8 m_FloorNum;    /* 0x5 */
    u8 m_CeilingNum;  /* 0x6 */
    /* size 0x8 */
};

struct AKG_HEADER {
    AKG_GROUP *m_pGroup;          /* 0x00 */
    AK_HIT_INFO *m_pAttr;         /* 0x04 */
    AKG_VEC *m_pVtx;              /* 0x08 */
    AKG_VEC *m_pNormal;           /* 0x0C */
    AKG_FACE *m_pFace;            /* 0x10 */
    AKG_CELL *m_pCell;            /* 0x14 */
    u16 *m_pFaceList;             /* 0x18 */
    AKG_HIDE_MODEL *m_pHideModel; /* 0x1C */
    u16 m_GroupNum;               /* 0x20 */
    u16 field_0x22[3];            /* 0x22 */
    u16 m_FaceNum;                /* 0x28 */
    u16 m_HideModelNum;           /* 0x2A */
    u16 field_0x2c[2];            /* 0x2C */
    f32 m_Min[3];                 /* 0x30 */
    f32 m_Max[3];                 /* 0x3C */
    f32 m_CellSize[3];            /* 0x48 */
    u8 field_0x54[0xC];           /* 0x54 */
    u16 m_CellNumX;               /* 0x60 */
    u16 m_CellNumY;               /* 0x62 */
    u16 m_CellNumZ;               /* 0x64 */
};

/* GUESS: the names of the members and of the functions that have none on the disc */
class cCollisionScroll {
public:
    cCollisionScroll();
    virtual ~cCollisionScroll();
    void setData(); /* from the file of the room */
    void clearData();
    void move();
    cCollisionScrollBoard *createBoard(cObj *pObj, const cMatrix *mtx, const cVec &ofs, const cVec &rot, f32 width, f32 height, const AK_HIT_INFO &attr);
    /* a box that moves with an object, with the kind of each of its six faces */
    cCollisionScrollBox *createBox(cObj *pObj, const cMatrix *mtx, const cVec &ofs, const cVec &rot, const cVec &size, const AK_HIT_INFO &attr0,
                                   const AK_HIT_INFO &attr1, const AK_HIT_INFO &attr2, const AK_HIT_INFO &attr3, const AK_HIT_INFO &attr4,
                                   const AK_HIT_INFO &attr5);
    void release(cCollisionScrollBox *pBox);
    void releaseAll();
    /* see ChkLine */
    int checkLine(const cVec &from, const cVec &to, cVec *pHit, cVec *pNormal, u32 mask, u32 noMask, AK_HIT_INFO **ppInfo, u32 infoMax, u32 *pInfoNum,
                  cGameObj **ppObj, u32 objMax, u32 *pObjNum, bool isFirst);
    bool setCheckArea(const cVec &from, const cVec &to);
    void clearChecked(u32 startX, u32 endX, u32 startY, u32 endY, u32 startZ, u32 endZ, u32 mask);
    void clearCheckedCell(const AKG_CELL *pCell, u32 mask);
    void checkLineFace(int no);
    void checkSphereFace(int no);
    void checkLineSolid(cGameObj **ppObj, u32 objMax, u32 *pObjNum);
    void checkSphereSolid(cObj *pObj);
    int checkSphere(cObj *pObj, const cVec &pos, f32 radius, cVec *pHit, u32 mask, u32 noMask, AK_HIT_INFO **ppInfo, u32 infoMax, u32 *pInfoNum);
    void addInfo(AK_HIT_INFO *pInfo) {
        if (m_ppInfo) {
            if (m_IsFirst) {
                *m_ppInfo = pInfo;
                m_InfoNum = 1;
            } else if (m_InfoMax) {
                m_ppInfo[m_InfoNum] = pInfo;
                m_InfoNum++;
                m_InfoMax--;
            }
        }
    }
    void draw(const cVec &pos); /* the faces around a place, for tests */
    void SetCollEnable(u64 name, bool enable); /* the part of the scenery with this name, eight characters */
    void SetCollEnable(const char *name, bool enable);
    void SetLayerCollEnable(u8 layer, bool enable);
    AKG_HIDE_MODEL *getHideModel(u16 no);
    int isOverlap(const cVec &minA, const cVec &maxA, const cVec &minB, const cVec &maxB);
    bool isInCheckArea(const cCollisionScrollSolid *pSolid) { return isOverlap(m_CheckMin, m_CheckMax, pSolid->m_Min, pSolid->m_Max); }
    bool isInMask(u32 kind) { return kind & m_Mask; }
    bool isInNoMask(u32 flag) { return flag & m_NoMask; }
    void sortMinMax(cVec &min, cVec &max); /* each number of the smaller one into min */

    AKG_HEADER *m_pData;               /* 0x000 */
    AKG_GROUP *m_pGroup;               /* 0x004 */
    AK_HIT_INFO *m_pAttr;              /* 0x008 */
    AKG_VEC *m_pVtx;                   /* 0x00C */
    AKG_VEC *m_pNormal;                /* 0x010 */
    AKG_FACE *m_pFace;                 /* 0x014 */
    AKG_CELL *m_pCell;                 /* 0x018 */
    u16 *m_pFaceList;                  /* 0x01C */
    AKG_HIDE_MODEL *m_pHideModel;      /* 0x020 */
    cVec m_Min;                        /* 0x030 around everything */
    cVec m_Max;                        /* 0x040 */
    cVec m_CellSize;                   /* 0x050 */
    u32 m_CellNumX;                    /* 0x060 */
    u32 m_CellNumY;                    /* 0x064 */
    u32 m_CellNumZ;                    /* 0x068 */
    int m_StartX;                      /* 0x06C the cells to search */
    int m_StartY;                      /* 0x070 */
    int m_StartZ;                      /* 0x074 */
    int m_EndX;                        /* 0x078 */
    int m_EndY;                        /* 0x07C */
    int m_EndZ;                        /* 0x080 */
    cVec m_CheckMin;                   /* 0x090 the box around the line or the sphere */
    cVec m_CheckMax;                   /* 0x0A0 */
    cVec m_AllFrom;                    /* 0x0B0 the line as it was given */
    cVec m_AllTo;                      /* 0x0C0 */
    cVec m_Dir;                        /* 0x0D0 */
    cVec m_From;                       /* 0x0E0 */
    cVec m_To;                         /* 0x0F0 ends at the first hit */
    cVec m_SpherePos;                  /* 0x100 where the sphere was */
    f32 m_Radius;                      /* 0x110 */
    cVec m_HitPos;                     /* 0x120 the place of the hit; where the sphere has to go */
    cVec m_HitNormal;                  /* 0x130 */
    u32 m_InfoMax;                     /* 0x140 */
    cVec field_0x150;                  /* 0x150 */
    cVec field_0x160;                  /* 0x160 */
    u8 field_0x170[4];                 /* 0x170 */
    u32 m_Mask;                        /* 0x174 */
    u32 m_NoMask;                      /* 0x178 */
    u32 m_InfoNum;                     /* 0x17C */
    bool m_IsHit;                      /* 0x180 */
    bool m_IsFirst;                    /* 0x181 only the nearest hit counts */
    f32 m_Dist;                        /* 0x184 squares of distances from the start of the line */
    f32 m_DistMin;                     /* 0x188 */
    AK_HIT_INFO **m_ppInfo;            /* 0x18C */
    cCollisionScrollSolid *m_pSolid;   /* 0x190 the first */
    u32 m_SolidNum;                    /* 0x194 */
    /* the virtual table is at 0x198, size 0x1A0 */
};

extern cCollisionScroll g_CollScr;
inline cCollisionScroll &CollScr() { return g_CollScr; } /* GUESS: the name */

/* The line from `from` to `to` against the scenery. 1: it hits; pHit is the place, pNormal the direction of the surface.
   mask: the kinds of faces that count, noMask: the flags that let a face out. ppInfo and ppObj get what was hit, at most infoMax and objMax;
   isFirst: only what is hit first. */
int ChkLine(const cVec &from, const cVec &to, cVec *pHit, cVec *pNormal, u32 mask, u32 noMask, AK_HIT_INFO **ppInfo, u32 infoMax, u32 *pInfoNum,
            cGameObj **ppObj, u32 objMax, u32 *pObjNum, bool isFirst);
/* The collision of an object with the room. The result is not 0 when there is one; pHit is the place where the object has to go */
int ChkCollScrGround(cGameObj &obj, f32 height, cVec *pHit, cVec *pNormal, AK_HIT_INFO **ppInfo); /* what is below it */
int ChkCollScrWall(cGameObj &obj, f32 radius, cVec *pHit, u32 noMask, AK_HIT_INFO **ppInfo, u32 infoMax, u32 *pInfoNum);

#endif
