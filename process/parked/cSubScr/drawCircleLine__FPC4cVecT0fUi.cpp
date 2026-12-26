/* 86%: the places on the stack fit. The game takes mtx[3] (0xA0($sp)) as "addiu $a0, $sp, 0xA0" at the call and &mtx anew in the loop; ours calculates 0xA0 at the
   top of the function and keeps it, which moves all other saved addresses. The last loop counts 8 down to 1 there (bnel), 7 down to 0 here.
   Excluded: f32 mtx[4][4], mtx.m, a reference, row(3), locals for the angles, loops with two pointers. Next: an inline function that builds the matrix. */
void drawCircleLine(const cVec *pStart, const cVec *pEnd, f32 radius, u32 color) {
    cVec line[5];
    cVec dir = *pEnd - *pStart;
    f32 lenXZ = fpuSqrt(dir.x * dir.x + dir.z * dir.z);
    f32 len = fpuSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    cMatrix mtx;
    mtx.setUnit();
    sceVu0RotMatrixX(mtx, mtx, -capVu0Atan2(dir.y, lenXZ));
    sceVu0RotMatrixY(mtx, mtx, capVu0Atan2(dir.x, dir.z));
    sceVu0CopyVector(mtx[3], pStart->v);
    cVec pos[18] = {
        cVec(-radius, 0.0f, 0.0f),
        cVec(-radius / 1.414f, radius / 1.414f, 0.0f),
        cVec(0.0f, radius, 0.0f),
        cVec(radius / 1.414f, radius / 1.414f, 0.0f),
        cVec(radius, 0.0f, 0.0f),
        cVec(radius / 1.414f, -radius / 1.414f, 0.0f),
        cVec(0.0f, -radius, 0.0f),
        cVec(-radius / 1.414f, -radius / 1.414f, 0.0f),
        cVec(-radius, 0.0f, 0.0f),
        cVec(-radius, 0.0f, len),
        cVec(-radius / 1.414f, radius / 1.414f, len),
        cVec(0.0f, radius, len),
        cVec(radius / 1.414f, radius / 1.414f, len),
        cVec(radius, 0.0f, len),
        cVec(radius / 1.414f, -radius / 1.414f, len),
        cVec(0.0f, -radius, len),
        cVec(-radius / 1.414f, -radius / 1.414f, len),
        cVec(-radius, 0.0f, len),
    };
    for (int i = 0; i < 18; i++) {
        pos[i] *= mtx;
    }
    Draw_Line2(&pos[0], 9, color, true);
    Draw_Line2(&pos[9], 9, color, true);
    for (int i = 0; i < 8; i++) {
        line[0].x = pos[i].x;
        line[0].y = pos[i].y;
        line[0].z = pos[i].z;
        line[1].x = pos[i + 9].x;
        line[1].y = pos[i + 9].y;
        line[1].z = pos[i + 9].z;
        Draw_Line2(line, 2, color, true);
    }
}
