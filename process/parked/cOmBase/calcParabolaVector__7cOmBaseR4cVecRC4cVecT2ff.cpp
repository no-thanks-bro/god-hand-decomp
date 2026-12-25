/* 40%: the game has only `sqrt.s`; ours has a call of sqrtf behind it for a negative number, so everything else is in other registers.
   Find the form of the square root first; then compare the rest again.
   cVec needs operator*(f32), see checkDamage__7cOmBaseP11cDamageTake.cpp. */
#include "cOmBase.h"

void cOmBase::calcParabolaVector(cVec &speed, const cVec &from, const cVec &to, f32 height, f32 gravity) {
    if (height <= 0.0f) {
        speed = to - from;
        return;
    }
    if (to.y < from.y) {
        height += from.y;
    } else {
        height += to.y;
    }
    f32 time = sqrtf((height - from.y) * -2.0f / gravity) + sqrtf((height - to.y) * -2.0f / gravity);
    speed = to - from;
    speed = speed * 1.0f * (1.0f / time);
    speed.y = sqrtf(gravity * -2.0f * (height - from.y));
}
