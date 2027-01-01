/* The areas of a room that change the camera behind the player. */
#ifndef CAREACAMMANAGER_H
#define CAREACAMMANAGER_H

#include "types.h"
#include "cArea.h"

class cPlCamera;

/* GUESS: the names of both types and of all members */
struct AREA_CAM {
    /* m_Kind */
    enum {
        KIND_FIXED,  /* another angle and distance */
        KIND_LOOK_AT, /* only while the player looks at a place */
        KIND_FIXED_HEIGHT
    };

    /* GUESS: the name; is the place in the area? */
    u8 isIn(const cVec &pos) const { return m_Area.HitCheck(pos); }
    u8 isIn(const cVec &pos, f32 scale) const { return m_Area.HitCheck(pos, scale); }

    cArea m_Area;         /* 0x00 */
    f32 m_LeaveScale;     /* 0x30 the area is so much larger while the player is in it */
    f32 m_Rate;           /* 0x34 of the way in each frame */
    f32 m_Dist;           /* 0x38 */
    u8 field_0x3c[0x2];   /* 0x3C */
    u8 m_Priority;        /* 0x3E the lowest counts */
    u8 m_Kind;            /* 0x3F */
    u8 field_0x40[0x10];  /* 0x40 */
    union {
        f32 m_Pos[4]; /* 0x50 KIND_LOOK_AT */
        struct {
            u8 field_0x50[0xC];
            f32 m_Height; /* 0x5C KIND_FIXED_HEIGHT */
        };
    };
    f32 m_Angle;          /* 0x60 up and down; with KIND_LOOK_AT: how far from the place the player may look */
    u8 field_0x64[0x8];   /* 0x64 */
    /* size 0x6C */
};

struct AREA_CAM_HEAD {
    enum {
        MAGIC = 0x00444341, /* "ACD" */
        VERSION_1 = 1       /* this one ends before m_Height */
    };

    u32 m_Magic;         /* 0x00 */
    u32 m_Version;       /* 0x04 */
    u32 m_Num;           /* 0x08 */
    f32 m_Dist;          /* 0x0C outside of all areas */
    f32 m_Angle;         /* 0x10 */
    f32 m_Rate;          /* 0x14 */
    f32 m_Height;        /* 0x18 */
    u8 field_0x1c[0x10]; /* 0x1C */
    /* size 0x2C */
};

class cAreaCamManager {
public:
    cAreaCamManager();
    void clear();
    int SetData(u32 data); /* 1: the file is right */
    int search(const cVec &pos); /* sets m_pHit; 1: there is one */
    void calcLookAt(f32 *pAngle, f32 *pDist, const cVec &pos, const cVec &rot);
    f32 calcLookAtRate(cVec dir, cVec rot); /* 1: looks at it, 0: too far from it */
    void move(cPlCamera *pCamera);

    AREA_CAM *m_pArea;    /* 0x00 */
    AREA_CAM_HEAD m_Head; /* 0x04 */
    AREA_CAM *m_pHit;     /* 0x30 */
    /* size 0x34 */
};

#endif
