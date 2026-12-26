#include "motion_math.h"
#include "fpu.h"

f32 RoundFloat(f32 x, f32 unit) {
    x *= 1.0f / unit;
    f32 rest = fpuFraction(x);
    f32 whole = fpuTruncate(x);
    if (rest >= 0.5f) {
        return (whole + 1.0f) * unit;
    }
    return whole * unit;
}
