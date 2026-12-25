/* 50.00%: ours 34, original 33  [code] +andi. First version, only one or two forms tried. */
void SdePanVolGet(unsigned short ang, float *left, float *right) {
    int turn = ang / 360;

    ang %= 360;
    if (turn & 1) {
        ang = 360 - ang;
        *left = Sde_pan_tbl[ang][0];
        *right = -Sde_pan_tbl[ang][1];
    } else {
        *left = Sde_pan_tbl[ang][0];
        *right = Sde_pan_tbl[ang][1];
    }
}
