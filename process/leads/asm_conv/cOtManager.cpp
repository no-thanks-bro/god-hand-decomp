#include "cOtManager.h"
#include "cCamera.h"
#include "libvu0.h"
#include "fpu.h"
/* getNo, 92%: only the register of the converted value differs (the game converts $f0 into $f0, ours $f1 into $f0 or the reverse).
   Excluded: 300 forms of toNo() (types of result and parameter, reference, product inside or outside, casts, one or two returns). Next: permute.py */

inline u32 toNo(f32 z) {
    if (z < 0.0f) {
        return 0;
    }
    return ftoi(z);
}

u32 cOtManager::getNo(const cVec &pos) {
    f32 v[4] __attribute__((aligned(16)));
    sceVu0ApplyMatrix(v, CamWork()->m_ScreenMtx, pos.v);
    return toNo(v[3] * 10.0f) >> m_Shift;
}
