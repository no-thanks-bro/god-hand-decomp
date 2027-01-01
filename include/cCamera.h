/* The camera: from where, to where, and the matrices that follow from it. */
#ifndef CCAMERA_H
#define CCAMERA_H

#include "types.h"
#include "display.h"
#include "libvu0.h"
#include "math.h"
#include "vec.h"

class cCamera {
public:
    enum eMode {
        MODE_MOTION = 3, /* GUESS: the name; from cMotCamera::setMotion() */
        MODE_EVENT = 10, /* GUESS: the name; the cases that scenes set */
        MODE_NONE = 0 /* GUESS: no value is known, setMode() does nothing */
    };

    cCamera();
    virtual void reset();
    virtual void calc() {} /* each frame, from move(): the derived class sets m_Pos, m_Target and m_Fov */

    void init(); /* calls reset() */
    void setMode(eMode mode);
    cVec calcRotation(const cVec &from, const cVec &to) const;
    cVec getScreenPos(const cVec &pos) const; /* in pixels; w is the depth */
    void resetVib();
    void moveVib();
    void move();
    void updateView(); /* m_ViewMtx */
    void update(); /* the matrices */

    cMatrix m_ScreenMtx;    /* 0x000 m_ProjMtx and m_ViewMtx */
    /* what is seen lies between -w and w in each of them. GUESS: the names of all three */
    cMatrix m_ClipMtx;      /* 0x040 the whole picture */
    cMatrix m_ClipMtx2;     /* 0x080 the same */
    cMatrix m_ClipMtxWide;  /* 0x0C0 much more than the picture */
    cMatrix m_ProjMtx;      /* 0x100 */
    cMatrix m_ViewMtx;      /* 0x140 */
    cMatrix m_ParentMtx;    /* 0x180 for m_Pos and m_Target */
    int field_0x1c0;        /* 0x1C0 */
    cVec field_0x1d0;       /* 0x1D0 */
    cVec field_0x1e0;       /* 0x1E0 */
    u8 field_0x1f0[0x10];   /* 0x1F0 */
    cVec m_Target;          /* 0x200 */
    cVec m_Pos;             /* 0x210 */
    cVec m_Rot;             /* 0x220 calcRotation() */
    cVec field_0x230;       /* 0x230 */
    cVec m_Up;              /* 0x240 */
    f32 m_Fov;              /* 0x250 in degrees */
    f32 m_VibWidthX;        /* 0x254 */
    f32 m_VibSpeedX;        /* 0x258 added to m_VibAngleX */
    f32 m_VibDampX;         /* 0x25C factor for m_VibWidthX */
    f32 m_VibAngleX;        /* 0x260 */
    u8 m_VibTimeX;          /* 0x264 frames that are left */
    f32 m_VibWidthY;        /* 0x268 */
    f32 m_VibSpeedY;        /* 0x26C */
    f32 m_VibDampY;         /* 0x270 */
    f32 m_VibAngleY;        /* 0x274 */
    u8 m_VibTimeY;          /* 0x278 */
    s16 m_InterpTime;       /* 0x27A frames in which cMotCamera comes from the last picture to its motion */
    cVec field_0x280;       /* 0x280 */
    cVec field_0x290;       /* 0x290 */
    cVec field_0x2a0;       /* 0x2A0 */
    u8 field_0x2b0[0x4];    /* 0x2B0 */
    f32 m_Speed;            /* 0x2B4 of the motion, 1 = as usual */
    u8 field_0x2b8[0x48];   /* 0x2B8 */
    cVec field_0x300;       /* 0x300 */
    u8 field_0x310[0x10];   /* 0x310 */
    cVec field_0x320;       /* 0x320 */
    cVec field_0x330;       /* 0x330 */
    cVec field_0x340;       /* 0x340 */
    u8 field_0x350[0xC];    /* 0x350 */
    /* 0x35C: virtual table */
    /* size 0x360 */
};

/* the camera in use; a global pointer is read through a reference */
extern cCamera *pCamWork;
inline cCamera *&CamWork() { return pCamWork; }

/* The distance of the picture from the eye, in pixels. GUESS: the name */
inline f32 calcScreenDist(f32 fov) { return DISPLAY_HF / DISPLAY_SCALE_Y * 0.5f / tanf(fov * PI / 360.0f); }

/* What lies between -x and x, -y and y at nearZ is between -w and w behind this matrix. GUESS: the name */
inline void calcFrustum(cMatrix &mtx, f32 x, f32 y, f32 nearZ, f32 farZ) {
    sceVu0UnitMatrix(mtx);
    mtx.at(2, 2) = (farZ + nearZ) / (farZ - nearZ);
    mtx.at(3, 2) = -2.0f * farZ * nearZ / (farZ - nearZ);
    mtx.at(2, 3) = 1.0f;
    mtx.at(3, 3) = 0.0f;
    mtx.at(0, 0) = -(2.0f * nearZ / (x + x));
    mtx.at(1, 1) = -(2.0f * nearZ / (y + y));
}

#endif
