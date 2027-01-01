/* A camera that a motion moves, as in scenes and in the throws of the player. */
#ifndef CMOTCAMERA_H
#define CMOTCAMERA_H

#include "types.h"
#include "cCamera.h"

class cParts;
struct MOTION_DATA;

class cMotCamera : public cCamera {
public:
    /* the numbers of the bits of m_Flag. GUESS: all names */
    enum {
        FLAG_LEAVE,    /* at its end the motion does not stay at the last picture */
        FLAG_END,      /* the motion is at its end */
        FLAG_POS_ONLY, /* only the place of m_pParts counts, not its rotation */
        FLAG_MOVED
    };

    virtual void reset();
    virtual void calc();
    virtual ~cMotCamera() {}

    void setMotion(u32 data, cParts *pParts, cVec *pos, f32 angY, int interp, bool leave);
    void moveMotion(); /* GUESS: the name */

    u8 field_0x360[0x10];   /* 0x360 */
    cVec field_0x370;       /* 0x370 */
    cVec field_0x380;       /* 0x380 */
    cVec field_0x390;       /* 0x390 */
    u8 field_0x3a0[0x4];    /* 0x3A0 */
    MOTION_DATA *m_pMotion; /* 0x3A4 */
    f32 m_Frame;            /* 0x3A8 */
    cParts *m_pParts;       /* 0x3AC the motion is against this part; 0: against the room */
    cVec m_Offset;          /* 0x3B0 */
    cVec m_OffsetRot;       /* 0x3C0 */
    cVec m_InterpUp;        /* 0x3D0 GUESS: the name; the upper side while m_InterpTime counts */
    u8 field_0x3e0[0x4];    /* 0x3E0 */
    u32 m_Flag;             /* 0x3E4 */
    /* size 0x3F0 */
};

#endif
