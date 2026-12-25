/* The camera: from where, to where, and the matrices that follow from it. */
#ifndef CCAMERA_H
#define CCAMERA_H

#include "types.h"
#include "vec.h"

class cCamera {
public:
    enum eMode {
        MODE_NONE /* GUESS: no value is known, setMode() does nothing */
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
    void updateView();
    void update(); /* the matrices */

    cMatrix m_ScreenMtx;    /* 0x000 m_ProjMtx and m_ViewMtx */
    cMatrix field_0x40;     /* 0x040 */
    cMatrix field_0x80;     /* 0x080 */
    cMatrix field_0xc0;     /* 0x0C0 */
    cMatrix m_ProjMtx;      /* 0x100 */
    cMatrix m_ViewMtx;      /* 0x140 */
    cMatrix m_ParentMtx;    /* 0x180 for m_Pos and m_Target */
    int field_0x1c0;        /* 0x1C0 */
    u8 field_0x1c4[0xC];    /* 0x1C4 */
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
    s16 field_0x27a;        /* 0x27A */
    u8 field_0x27c[0x4];    /* 0x27C */
    cVec field_0x280;       /* 0x280 */
    cVec field_0x290;       /* 0x290 */
    cVec field_0x2a0;       /* 0x2A0 */
    u8 field_0x2b0[0x4];    /* 0x2B0 */
    f32 field_0x2b4;        /* 0x2B4 */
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
extern cCamera CamManager; /* the camera that follows the player. GUESS: the class, it may be one derived from cCamera */
inline cCamera *&CamWork() { return pCamWork; }

#endif
