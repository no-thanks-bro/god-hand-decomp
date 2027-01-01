#ifndef ESP06_H
#define ESP06_H

#include "types.h"
#include "espWork.h"
#include "cOtManager.h"

struct tagEFF_PARAM;

/* What is bright on the screen is drawn over it again, small and blurred: a glow. */
class esp06 : public espBase
{
public:
    enum eBuffer {
        BUFFER_SMALL,   /* the small copy of the picture, at the end the result */
        BUFFER_BLUR_X,  /* blurred to the sides */
        BUFFER_BLUR_XY  /* and up and down */
    };

    esp06();
    virtual ~esp06() {}
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();

    /* GUESS: the names of all */
    void calcWeight(f32 dispersion);
    void calcOffset(f32 step);
    static void blur(int no, u32 dst, u32 src, int isX, int isY);
    void copyScreen(eOtType type, int no);
    void drawGlow(eOtType type, int no, int isBlurred);
    void clearBuffer(eOtType type, int no, int buffer);

    int m_IsCompare;    /* 0x2B0 the small copy above, the blurred one below */
    f32 m_Dispersion;   /* 0x2B4 of the blur, 0: the usual one */
    f32 m_Step;         /* 0x2B8 from one copy of the blur to the next, 0: the usual one */
    u32 m_Num;          /* 0x2BC copies */
    /* size 0x2C0 */
};

#endif
