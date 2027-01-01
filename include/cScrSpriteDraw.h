/* Draws flat pictures and shapes straight onto the screen. */
#ifndef CSCRSPRITEDRAW_H
#define CSCRSPRITEDRAW_H

#include "types.h"
#include "cOtManager.h"

/* the point that a picture turns around and that its place means. GUESS: the names */
enum eSpriteRot {
    SPRITE_ROT_CENTER = 0,
    SPRITE_ROT_LEFT_TOP = 1,
    SPRITE_ROT_RIGHT_TOP = 2,
    SPRITE_ROT_LEFT_BOTTOM = 3,
    SPRITE_ROT_RIGHT_BOTTOM = 4
};

/* a piece of a texture. GUESS: the names of the type and of its members */
struct SPRITE_DATA {
    u8 m_TexNo; /* 0x00 */
    f32 m_U0;   /* 0x04 */
    f32 m_V0;   /* 0x08 */
    f32 m_U1;   /* 0x0C */
    f32 m_V1;   /* 0x10 */
    f32 m_W;    /* 0x14 */
    f32 m_H;    /* 0x18 */
};

class cScrSpriteDraw {
public:
    void drawInit();
    /* GUESS: the names of the next five */
    void drawSprite(int no, u32 color, eSpriteRot rotType, f32 x, f32 y, f32 ang, f32 rate);
    void drawTexRot(u32 *pTex, f32 x, f32 y, f32 w, f32 h, f32 ang, f32 u0, f32 v0, f32 u1, f32 v1, u32 color, f32 rate, eSpriteRot rotType);
    void drawTexCenter(u32 *pTex, f32 x, f32 y, f32 w, f32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 color);
    /* one character of the texture of the digits */
    void drawDigit(int no, f32 x, f32 y, f32 w, f32 h, u32 color, s16 texNo, u16 data);
    void drawNumber(u32 digitNum, int num, f32 x, f32 y, f32 w, f32 h, u32 color, int isZero, int posType, s16 texNo, u16 data, f32 space);
    void clearZ(eOtType type, u32 no);          /* GUESS: the name; what is drawn later lies in front of everything */
    void drawTex(u32 tex, f32 x, f32 y, f32 w, f32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 color);
    void drawPolyF(f32 x, f32 y, f32 w, f32 h, u32 color);
    /* rate: the width of everything against the middle of the screen */
    void drawRectLine(f32 x, f32 y, f32 w, f32 h, f32 ang, u32 color, f32 rate, eSpriteRot rotType);

    SPRITE_DATA *m_pData; /* 0x00 */
    u32 *m_pTex;          /* 0x04 the distance of each texture from this place */
    f32 m_OfsX;           /* 0x08 */
    f32 m_OfsY;           /* 0x0C */
    f32 m_ScaleX;         /* 0x10 */
    f32 m_ScaleY;         /* 0x14 */
    f32 m_RateA;          /* 0x18 the colour is multiplied with these */
    f32 m_RateR;          /* 0x1C */
    f32 m_RateG;          /* 0x20 */
    f32 m_RateB;          /* 0x24 */
    int m_OtType;         /* 0x28 eOtType */
    int m_OtNo;           /* 0x2C */
    u16 m_Z;              /* 0x30 */
    /* size 0x34 or more */
};

/* GUESS: the name. The same without the settings of cScrSpriteDraw */
void drawTexRot(u32 *pTex, f32 x, f32 y, f32 w, f32 h, f32 ang, f32 u0, f32 v0, f32 u1, f32 v1, u32 color, f32 rate, eSpriteRot rotType, eOtType otType, u32 otNo);

extern cScrSpriteDraw *ScrDraw;

inline cScrSpriteDraw *&getScrDraw() { return ScrDraw; } /* GUESS: the name */

#endif
