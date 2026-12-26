/* The simplest effect; and text on the picture. */
#ifndef ESP01_H
#define ESP01_H

#include "types.h"
#include "espWork.h"

/* the size of a letter comes first */
void printf(int width, int height, int x, int y, int a, int b, const char *format, ...);
void Moji_size_set(u8 width, u8 height); /* 0: the usual size */
void printf(int x, int y, int a, int b, const char *format, ...);

/* A flat picture. */
class esp01 : public espBase
{
public:
    esp01();
    virtual ~esp01();
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();
    virtual void draw();

    f32 m_CornerRate[4]; /* 0x2B0 the colour of each corner */
    int m_IsCornerAlpha; /* 0x2C0 1: the same for the alpha */
    u8 field_0x2c4[0xC]; /* 0x2C4 */
    /* size 0x2D0 */
};

#endif
