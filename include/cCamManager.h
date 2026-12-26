/* The cameras of the game and which of them is in use; only what other files use so far. */
#ifndef CCAMMANAGER_H
#define CCAMMANAGER_H

#include "types.h"
#include "cCamera.h"

class cParts;

/* behind the player */
class cPlCamera : public cCamera {
public:
    void setCamUpdate(u32 a);

    u8 field_0x360[0x1D0]; /* 0x360 */
};

/* moved by data */
class cMotCamera : public cCamera {
public:
    enum { FLAG_END = 1 }; /* the number of a bit of m_Flag */

    void setMotion(u32 data, cParts *parts, cVec *pos, f32 frame, int a, bool b);

    u8 field_0x360[0x48]; /* 0x360 */
    f32 field_0x3a8;      /* 0x3A8 */
    u8 field_0x3ac[0x38]; /* 0x3AC */
    u32 m_Flag;           /* 0x3E4 */
};

/* looks from one part of a model at another one */
class cPartsCamera : public cCamera {
public:
    void SetParts(cParts *parent, cParts *eye, cParts *target);

    cParts *m_pParent; /* 0x360 */
    cParts *m_pEye;    /* 0x364 */
    cParts *m_pTarget; /* 0x368 */
};

/* the cameras of the areas of a room */
class cAreaCamManager {
public:
    void SetData(u32 data);
};

class cCamManager {
public:
    u32 isCk_CamClass(u32 mask); /* is a camera of these kinds in use? */
    void setMotCamera(u8 a);
    cMotCamera *getMotCamera() { return &m_MotCamera; } /* GUESS: the name */
    void setPlCamera(u8 a);
    void setPartsCamera(u8 a);
    void setSubScrCamera(u8 a);

    cPlCamera m_PlCamera;   /* 0x000 */
    cMotCamera m_MotCamera; /* 0x530 */
    cPartsCamera m_PartsCamera; /* 0x920 */
    cCamera m_SubScrCamera; /* 0xC90 set by who takes it */
    u8 field_0xff0[0x4];    /* 0xFF0 */
    cAreaCamManager m_Area; /* 0xFF4 */
};

extern cCamManager CamManager;

#endif
