/* Moves one part of the screen by the program, in place of the animation in its file. */
#ifndef CUSTOMIDWORK_H
#define CUSTOMIDWORK_H

#include "types.h"
#include "cIDParam.h"

/* a colour, 0x80 is the usual brightness */
union COL {
    u32 rgba;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    };
};

class CustomIDWork {
public:
    CustomIDWork();
    ~CustomIDWork();
    void Initialize(cIDWork *pWork);
    void Main();
    void SetDisp(bool isDisp);
    void SetNoDisp(bool isNoDisp);
    void SetChildNoDisp(bool isNoDisp);
    void SetNumber(int number);
    void SetMessNo(int no);
    void SetW(int w); /* GUESS: the names of these four */
    void SetH(int h);
    void GetH(f32 *pH);
    void SetUV(f32 u0, f32 v0, f32 u1, f32 v1);
    void SetLocalPosX(int x);
    void SetLocalPosY(int y);
    void SetLocalPosXY(int x, int y);
    void SetOffsetPosX(int x);
    void SetOffsetPosY(int y);
    void SetOffsetPosXY(int x, int y);
    void SetMoveOffsetPosX(int from, int to, u16 frames);
    void SetMoveOffsetPosXSin(int to, u16 frames);
    void SetMoveOffsetPosY(int from, int to, u16 frames);
    void SetMoveOffsetPosYSin(int to, u16 frames); /* GUESS: the name */
    void ResetMoveOffsetPos();
    void SetColorAnimNormal(COL to, u16 frames);
    void SetColorAnimNormal(COL from, COL to, u16 frames);
    void SetColorAnimSin(COL from, COL to, u16 frames);
    void ResetColorAnim();
    void SetScaleAnimNormal(f32 from, f32 to, u16 frames);
    void SetScaleXAnimNormal(f32 from, f32 to, u16 frames); /* GUESS: the name; the height stays */
    void SetScaleAnimSin(f32 from, f32 to, u16 frames);
    void ResetScaleAnim();

    int field_0x00;        /* 0x00 */
    cIDWork *m_pWork;      /* 0x04 */
    int m_MoveType;        /* 0x08 0: none. GUESS: the four types */
    f32 m_BaseX;           /* 0x0C */
    f32 m_BaseY;           /* 0x10 */
    f32 field_0x14[4];     /* 0x14 */
    u16 m_MoveFrames;      /* 0x24 */
    u16 m_MoveCount;       /* 0x26 */
    int m_OffsetType;      /* 0x28 */
    f32 field_0x2c[6];     /* 0x2C */
    u16 m_OffsetFrames;    /* 0x44 */
    u16 m_OffsetCount;     /* 0x46 */
    int m_ColorType;       /* 0x48 */
    COL m_BaseColor;       /* 0x4C */
    COL m_ColorFrom;       /* 0x50 */
    COL m_ColorTo;         /* 0x54 */
    u16 m_ColorFrames;     /* 0x58 */
    u16 m_ColorCount;      /* 0x5A */
    int m_ScaleType;       /* 0x5C */
    f32 field_0x60;        /* 0x60 */
    f32 m_ScaleFromX;      /* 0x64 */
    f32 m_ScaleToX;        /* 0x68 */
    f32 m_ScaleFromY;      /* 0x6C */
    f32 m_ScaleToY;        /* 0x70 */
    u16 m_ScaleFrames;     /* 0x74 */
    u16 m_ScaleCount;      /* 0x76 */
    u8 m_Layer;            /* 0x78 */
    /* size 0x7C */
};

#endif
