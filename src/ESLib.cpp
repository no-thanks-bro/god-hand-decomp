#include "ESLib.h"
#include "libvu0.h"

cVec ESHermiteVec(cVec &dst, const cVec &from, const cVec &to, f32 t, f32 fromSpeed, f32 toSpeed) {
    dst.x = ESLib::ESHermite(t, from.x, to.x, 0.0f, 0.0f);
    dst.y = ESLib::ESHermite(t, from.y, to.y, 0.0f, 0.0f);
    dst.z = ESLib::ESHermite(t, from.z, to.z, 0.0f, 0.0f);
    return dst;
}

f32 ESLib::ESHermite(f32 t, f32 from, f32 to, f32 fromSpeed, f32 toSpeed) {
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    return from * (2.0f * t3 - 3.0f * t2 + 1.0f) + to * (-(2.0f * t3) + 3.0f * t2) + fromSpeed * (t3 - t2 - t2 + t) + toSpeed * (t3 - t2);
}

f32 ESLib::ESCatMullRom(f32 t, f32 before, f32 from, f32 to, f32 after) {
    f32 basis[4][4] = {
        {-0.5f, 1.5f, -1.5f, 0.5f},
        {1.0f, -2.5f, 2.0f, -0.5f},
        {-0.5f, 0.0f, 0.5f, 0.0f},
        {0.0f, 1.0f, 0.0f, 0.0f},
    };
    cVec power(t * t * t, t * t, t);
    sceVu0ApplyMatrix(power, basis, power);
    return before * power.x + from * power.y + to * power.z + after * power.w;
}
