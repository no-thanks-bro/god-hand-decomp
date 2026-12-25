/* Not compared in this form. With if / else if in place of limit(): 77%, the result stays in $f0 and is not copied to $f1.
   The game has -speed in $f1 and goes on with it: an inline function with three returns, as here. */
#include "capVu0.h"
/* GUESS: the name; the game only shows the code */
inline f32 limit(f32 value, f32 min, f32 max) {
    if (value < min) {
        return min;
    }
    if (value > max) {
        return max;
    }
    return value;
}

void cObj::turnTo(const cVec &pos, f32 speed) {
    cVec dir(pos - *m_pPos);
    f32 ang = Adjust_theta(capVu0Atan2(dir.x, dir.z) - m_Rot.y);
    m_Rot.y += limit(ang, -speed, speed);
    m_Rot.y = Adjust_theta(m_Rot.y);
}
