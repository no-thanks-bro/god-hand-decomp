/* The collision of the scenery. */
#ifndef CCOLLISIONSCROLL_H
#define CCOLLISIONSCROLL_H

#include "types.h"
#include "vec.h"

struct AK_HIT_INFO;
class cGameObj;
class cObj;
class cCollisionScrollBox;

/* What one face of a shape is.
   GUESS: the names of this type and of its members; the game has none for them */
struct SCROLL_ATTR {
    u32 m_Kind;    /* 0x0: one bit: 0x10000, 0x20000 or 0x40000 */
    u32 m_Flag;    /* 0x4 */
    u16 field_0x8; /* 0x8: 0xFFFF in a shape */
    u8 field_0xa;  /* 0xA */
    u8 field_0xb;  /* 0xB */
    int field_0xc; /* 0xC */
    /* size 0x10 */
};

class cCollisionScroll {
public:
    cCollisionScroll();
    virtual ~cCollisionScroll();
    /* a box that moves with an object, with the kind of each of its six faces */
    cCollisionScrollBox *createBox(cObj *obj, const cMatrix *mtx, const cVec &ofs, const cVec &rot, const cVec &size, const SCROLL_ATTR &attr0,
                                   const SCROLL_ATTR &attr1, const SCROLL_ATTR &attr2, const SCROLL_ATTR &attr3, const SCROLL_ATTR &attr4,
                                   const SCROLL_ATTR &attr5);
    void release(cCollisionScrollBox *box);
    void SetCollEnable(u64 name, bool enable); /* the part of the scenery with this name, eight characters */
    void SetCollEnable(const char *name, bool enable);
    void SetLayerCollEnable(u8 layer, bool enable);
};

extern cCollisionScroll g_CollScr;

/* The line from `from` to `to` against the scenery. 1: it hits; pHit is the place, pNormal the direction of the surface (GUESS: the rest). */
int ChkLine(const cVec &from, const cVec &to, cVec *pHit, cVec *pNormal, u32 mask, u32 noMask, AK_HIT_INFO **ppInfo, u32, u32 *, cGameObj **, u32, u32 *, bool);

#endif
