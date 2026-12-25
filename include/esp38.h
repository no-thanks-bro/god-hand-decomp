#ifndef ESP38_H
#define ESP38_H

#include "types.h"
#include "espWork.h"

/* An effect on the ground below a part of its object, fainter the higher the part is: a shadow. */
class esp38 : public espBase
{
public:
    esp38();
    virtual ~esp38() {}
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();

    f32 m_Depth;      /* 0x2B0 how far below the part the ground is looked for */
    int m_PartsNo;    /* 0x2B4 */
    f32 m_FadeStart;  /* 0x2B8 height from which on it gets fainter */
    f32 m_FadeLength; /* 0x2BC */
    /* size 0x2C0 */
};

#endif
