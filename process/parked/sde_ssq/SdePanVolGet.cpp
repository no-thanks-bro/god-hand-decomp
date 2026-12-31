/* 97.0%: only in the second arm lwc1 $f0, 0($a0) stands in front of the second addu, in the game behind it. First arm right.
   Cause: pass sched2. Both are ready at the same time; ours takes the load, since both have the same priority. The addu would go first if the store to *right did not have to wait for the one to *left, or if the value for *right had one more step.
   Excluded: all pairs of seven forms of both arms, an inline function by value and by reference, pointers to both numbers, the stores behind the if, 4 minutes of tools/permute.py. */
void SdePanVolGet(unsigned short ang, float *left, float *right) {
    int turn = ang / 360;
    int no = ang % 360;

    if (turn & 1) {
        no = 360 - no;
        float l = Sde_pan_tbl[no][0];
        float r = -Sde_pan_tbl[no][1];
        *left = l;
        *right = r;
    } else {
        float l = Sde_pan_tbl[no][0];
        float r = Sde_pan_tbl[no][1];
        *left = l;
        *right = r;
    }
}
