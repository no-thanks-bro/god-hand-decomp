/* 95.83%: one `daddu $v0, $v1, $zero` too many (the copy of order for the switch).
   Matches (95 instructions) with no change here when vu0UnitMatrix() in include/vu0.h tells the compiler that it writes the matrix:
   `: "memory"` as clobber, or the matrix as output `"=m"`; see process/leads/mtx.md. Waits for that decision. */
#include "libvu0.h"
#include "mtx.h"

void MtxInitRotVec(cMatrix &mtx, const cVec &rot, u8 order) {
    mtx.setUnit();
    switch (order) {
    case 0:
        sceVu0RotMatrixX(mtx.m, mtx.m, rot.x);
        sceVu0RotMatrixY(mtx.m, mtx.m, rot.y);
        sceVu0RotMatrixZ(mtx.m, mtx.m, rot.z);
        break;
    case 1:
        sceVu0RotMatrixX(mtx.m, mtx.m, rot.x);
        sceVu0RotMatrixZ(mtx.m, mtx.m, rot.z);
        sceVu0RotMatrixY(mtx.m, mtx.m, rot.y);
        break;
    case 2:
        sceVu0RotMatrixY(mtx.m, mtx.m, rot.y);
        sceVu0RotMatrixX(mtx.m, mtx.m, rot.x);
        sceVu0RotMatrixZ(mtx.m, mtx.m, rot.z);
        break;
    case 3:
        sceVu0RotMatrixY(mtx.m, mtx.m, rot.y);
        sceVu0RotMatrixZ(mtx.m, mtx.m, rot.z);
        sceVu0RotMatrixX(mtx.m, mtx.m, rot.x);
        break;
    case 4:
        sceVu0RotMatrixZ(mtx.m, mtx.m, rot.z);
        sceVu0RotMatrixX(mtx.m, mtx.m, rot.x);
        sceVu0RotMatrixY(mtx.m, mtx.m, rot.y);
        break;
    case 5:
        sceVu0RotMatrix(mtx.m, mtx.m, rot);
        break;
    }
}
