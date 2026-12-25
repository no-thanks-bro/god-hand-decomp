/* Samples for asm_rare_review.md, compiled with the proposed vu0.h and vec.h of this folder. The classes are stand-ins. */
#include "vec.h"

extern const cMatrix UnitTable;
struct cSys {
    char pad[0x5C0];
    cVec vec;
};
cSys Sys;
cMatrix ZeroMat(UnitTable);
extern const cVec ZeroVec;
const cVec ZeroVec(0.0f, 0.0f, 0.0f);
