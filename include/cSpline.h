#ifndef CSPLINE_H
#define CSPLINE_H

#include "types.h"
#include "vec.h"

/* A curve through a row of points. */
class cSpline
{
public:
    void setBasePoint(cVec *pPoint);  /* the four points around a stretch of the curve */
    void getPoint(cVec &out, f32 rate); /* rate: 0 to 1 along the stretch */

    cMatrix m_Coef; /* 0x00 */
    /* size 0x40 or more */
};

extern cSpline Spline;

#endif
