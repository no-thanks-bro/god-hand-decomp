/* Draws flat pictures and shapes straight onto the screen. */
#ifndef CSCRSPRITEDRAW_H
#define CSCRSPRITEDRAW_H

#include "types.h"
#include "cOtManager.h"

enum eSpriteRot {
    SPRITE_ROT_0 = 0 /* GUESS */
};

class cScrSpriteDraw {
public:
    void drawInit();
    void clearZ(eOtType type, unsigned int no); /* GUESS: the name; what is drawn later lies in front of everything */
    void drawTex(unsigned int tex, f32 x, f32 y, f32 w, f32 h, f32 u0, f32 v0, f32 u1, f32 v1, unsigned int color);
    void drawPolyF(f32 x, f32 y, f32 w, f32 h, unsigned int color);
    void drawRectLine(f32 x, f32 y, f32 w, f32 h, f32 width, unsigned int color, f32 rot, eSpriteRot rotType);

    u8 field_0x00[8]; /* 0x00 */
    f32 field_0x08;   /* 0x08 */
    f32 field_0x0c;   /* 0x0C */
    f32 field_0x10;   /* 0x10 */
    f32 field_0x14;   /* 0x14 */
    f32 field_0x18;   /* 0x18 */
    f32 field_0x1c;   /* 0x1C */
    f32 field_0x20;   /* 0x20 */
    f32 field_0x24;   /* 0x24 */
    int m_OtType;     /* 0x28 eOtType */
    int m_OtNo;       /* 0x2C */
    u16 field_0x30;   /* 0x30 */
    /* size 0x34 or more */
};

extern cScrSpriteDraw *ScrDraw;

inline cScrSpriteDraw *&getScrDraw() { return ScrDraw; } /* GUESS: the name */

#endif
