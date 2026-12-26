/* 95.65%, 46 instructions for 46. Needs mtx.h.
   Open: the test of place[0] jumps to the `return -1` that the test of place[2] uses; ours has a copy of the -1 in front of the last test and jumps behind it.
   Excluded: all tests in one `if` with ||, the last two in one, `else if`, three nested ifs with the good case inside (71 to 95%).
   Next: a result variable that is -1 at first, or an inline function for the two limits. calcDepthOffset (0x2fde60) begins with the same test. */
int calcDepth(const cMatrix &mtx, int *pZ) {
    sceVu0FVECTOR point;
    sceVu0FVECTOR pos = {0.0f, 0.0f, 0.0f, 1.0f};
    sceVu0IVECTOR place;
    sceVu0ApplyMatrix(point, mtx, pos);
    *pZ = (int)(point[3] * 10.0f) + 50;
    sceVu0DivVector(point, point, point[3]);
    sceVu0FTOI4Vector(place, point);
    if (place[2] < 0) {
        return -1;
    }
    if (place[0] < 0xA0 || place[0] > 0xFF60) {
        return -1;
    }
    if (place[1] < 0xA0 || place[1] > 0xFF60) {
        return -1;
    }
    return 0;
}
