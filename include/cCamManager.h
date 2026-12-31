/* The cameras of the game and which of them is in use. */
#ifndef CCAMMANAGER_H
#define CCAMMANAGER_H

#include "types.h"
#include "cCamera.h"
#include "cPlCamera.h"
#include "cMotCamera.h"
#include "cPartsCamera.h"
#include "cAreaCamManager.h"

class cCamManager {
public:
    /* bits. GUESS: the names */
    enum {
        CAM_CLASS_PL = 0x1,
        CAM_CLASS_MOT = 0x4,
        CAM_CLASS_LOCK = 0x10, /* no other camera can be taken */
        CAM_CLASS_PARTS = 0x40,
        CAM_CLASS_SUB_SCR = 0x80
    };
    /* bits: what a camera takes from the one before. GUESS: the names */
    enum {
        COPY_POS = 0x1,
        COPY_TARGET = 0x2,
        COPY_ALL = 0x8
    };

    cCamManager();
    void init();
    void copyCamera(cCamera *dst, const cCamera *src, u8 copy); /* GUESS: the name */
    void setPlCamera(u8 copy);
    void setMotCamera(u8 copy);
    void setPartsCamera(u8 copy);
    void setSubScrCamera(u8 copy);
    void setOldCamera(u8 copy); /* GUESS: the name; copy is not used; changes the last two */
    u32 isCk_CamClass(u32 mask); /* is a camera of these kinds in use? */
    void moveMotCamera(); /* GUESS: the name; it has its turn before the enemies */
    void move();
    int setAreaData(u32 data) { return m_Area.SetData(data); } /* GUESS: the name */
    cCamera &getSubScrCamera() { return m_SubScrCamera; } /* GUESS: the name */
    cMotCamera *getMotCamera() { return &m_MotCamera; } /* GUESS: the name */

    cPlCamera m_PlCamera;       /* 0x000 */
    cMotCamera m_MotCamera;     /* 0x530 */
    cPartsCamera m_PartsCamera; /* 0x920 */
    cCamera m_SubScrCamera;     /* 0xC90 set by who takes it */
    cCamera *m_pOldCamera;      /* 0xFF0 */
    cAreaCamManager m_Area;     /* 0xFF4 */
    u32 m_CamClass;             /* 0x1028 of the camera in use */
    u32 m_OldCamClass;          /* 0x102C */
};

extern cCamManager CamManager;

#endif
