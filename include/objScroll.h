/* A piece of the scenery that moves by itself. */
#ifndef OBJSCROLL_H
#define OBJSCROLL_H

#include "cObj.h"

class objScroll : public cObj {
public:
    /* numbers of the bits of m_ScrollFlag, from the highest one */
    enum ScrollFlags {
        FLAG_STOP = 0, /* it stands still and its color stays */
        FLAG_1 = 1,    /* the color does not go up and down; the rooms set it before they change the alpha of a layer */
        FLAG_GLOW = 2, /* it is a light that turns to the camera */
        FLAG_ROT = 3,  /* m_RotSpeed counts */
        FLAG_FAR = 4   /* it always gets the program for far pieces */
    };

    objScroll() : m_IsInit(0) {}
    virtual ~objScroll() {}
    virtual int Initialize();
    virtual void Move();
    virtual bool isClip() const;
    void Set_test(u64 test);
    /* GUESS: the names of the next six */
    void turnToCamera();
    void moveExtra1(); /* empty */
    void moveExtra2(); /* empty */
    void scrollTexture(); /* one step of m_ScrollU and m_ScrollV */
    void setMeshRefTag(int no);
    void setMeshKind();

    /* GUESS: the names of these three */
    void onFlag(u32 no);
    void offFlag(u32 no);
    void setRotSpeed(const cVec &speed) {
        m_RotSpeed = speed;
        offFlag(FLAG_ROT);
        if (speed.x != 0.0f || speed.y != 0.0f || speed.z != 0.0f) {
            onFlag(FLAG_ROT);
        }
    }

    cVec m_BaseColor;         /* 0x310 m_Color before the room gets dark. GUESS: the name */
    const MESH_INFO *m_pInfo; /* 0x320 */
    f32 m_ScrollU;            /* 0x324 how far the texture moves in each frame */
    f32 m_ScrollV;            /* 0x328 */
    u8 m_IsInit;              /* 0x32C Initialize was called. GUESS: the name */
    u8 m_SetNo;               /* 0x32D GUESS: 0: a piece of the first set, else of the second one (cScrArray::m_DispSet) */
    u8 field_0x32e;           /* 0x32E */
    u16 field_0x330;          /* 0x330 */
    cVec m_RotSpeed;          /* 0x340 for each frame. GUESS: the names of the members */
    u32 m_ScrollFlag[4];      /* 0x350 */
    /* size 0x360 */
};

void setScrollFlagScrollLayer(u32 layer, objScroll::ScrollFlags flag, bool on); /* all pieces of the layer */

/* counters of a frame. GUESS: the names */
extern int UnusedTransWork;  /* set to 0 before each Trans, never read */
extern int g_ScrollUnused;   /* nothing uses it */
extern int g_ScrollMoveNum;  /* the pieces that were moved */

#endif
