/* Which parts of an object throw a shadow: size, number of the part, how many pictures from the part before up to this one, how dark.
   GUESS: that these tables are a file of their own; they stand between the data of two others, and many files use them */
#include <new>
#include "cEm00.h"
#include "cObjBase.h"
#include "cOl40.h"
#include "manParts.h"

/* one picture below the first part */
_COBJBASE_SHADOWDATA PlShadowList[] = {
    { 1.0f, 0, 1, 0x48 },
    { 0.0f, _COBJBASE_SHADOWDATA::PARTS_END, 1, 0xFF }
};

/* the two legs, from the hip to the toes */
_COBJBASE_SHADOWDATA HUMAN_SHADOWLIST[] = {
    { 0.6f, MAN_HIP_R, 1, 0x70 },
    { 0.5f, MAN_KNEE_R, 2, 0x3C },
    { 0.4f, MAN_FOOT_R, 2, 0x40 },
    { 0.3f, MAN_TOE_R, 1, 0x30 },
    { 0.6f, MAN_HIP_L, 1, 0x70 },
    { 0.5f, MAN_KNEE_L, 2, 0x3C },
    { 0.4f, MAN_FOOT_L, 2, 0x40 },
    { 0.3f, MAN_TOE_L, 1, 0x30 },
    { 0.0f, _COBJBASE_SHADOWDATA::PARTS_END, 1, 0xFF }
};

/* the two front legs */
_COBJBASE_SHADOWDATA Em64ShadowList[] = {
    { 1.2f, 19, 2, 0x38 },
    { 0.9f, 20, 2, 0x3C },
    { 0.7f, cEm00::PARTS_EM64_FOREARM_R, 2, 0x40 },
    { 0.6f, 22, 1, 0x40 },
    { 1.2f, 29, 2, 0x38 },
    { 0.9f, 30, 2, 0x3C },
    { 0.7f, cEm00::PARTS_EM64_FOREARM_L, 2, 0x40 },
    { 0.6f, 32, 1, 0x40 },
    { 0.0f, _COBJBASE_SHADOWDATA::PARTS_END, 1, 0xFF }
};

/* two rows of three parts */
_COBJBASE_SHADOWDATA Ol40ShadowList[] = {
    { 1.2f, 36, 1, 0x80 },
    { 1.2f, 37, 2, 0x80 },
    { 1.2f, 38, 2, 0x80 },
    { 1.2f, 39, 1, 0x80 },
    { 1.2f, 40, 2, 0x80 },
    { 1.2f, 41, 2, 0x80 },
    { 0.0f, _COBJBASE_SHADOWDATA::PARTS_END, 1, 0xFF }
};
