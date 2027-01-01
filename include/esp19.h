#ifndef ESP19_H
#define ESP19_H

#include "types.h"
#include "espWork.h"

struct tagEFF_PARAM;

class esp19 : public espBase {
public:
    virtual ~esp19() {}
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();

    int m_EffType;       /* 0x2B0 the effect that it makes, eEffDataType */
    int m_EffNo;         /* 0x2B4 */
    /* size 0x2C0 or more */
};

#endif
