#include "fpu.h"

extern f32 D_00741DC0, D_00747A14;

void func_002FA350(f32 *p) {
    *p *= 100.0f;
    int i = ftoi(*p);
    if (*p - itof(i) != 0.0f) {
        i++;
    }
    *p = itof(i + ftoi(D_00741DC0 * D_00747A14 * 100.0f)) / 100.0f;
}

void func_002FA3E0(f32 *p) {
    *p *= 100.0f;
    int i = ftoi(*p);
    if (*p - itof(i) != 0.0f) {
        i++;
    }
    *p = itof(i - ftoi(D_00741DC0 * D_00747A14 * 100.0f)) / 100.0f;
}
