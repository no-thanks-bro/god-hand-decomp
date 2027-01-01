#ifndef ESP30_H
#define ESP30_H

#include "types.h"
#include "cObj.h"
#include "objId.h"
#include "espWork.h"

/* An effect in the middle between two parts of its object. */
class esp30 : public espBase {
public:
    virtual ~esp30() {}
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();

    /* from the first part to the middle of both */
    inline cVec getHalfWay();

    int m_PartsNo; /* 0x2B0 the second part; the first is EST_DATA::m_PartsNo */
    /* size 0x2C0 */
};

#endif
