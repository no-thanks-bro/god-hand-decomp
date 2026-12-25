/* A platform that floats between two places; only what other files use so far. */
#ifndef COL21_H
#define COL21_H

#include "types.h"
#include "cOmBase.h"
#include "vec.h"

class cOl21 : public cOmBase {
public:
    void initMove(const cVec &from, const cVec &to, f32 time);
    void setCollisionActive(bool on, f32 time);
};

#endif
