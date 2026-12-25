/* 44.44%: ours 27, original 27  [flow] -beql; 2 blocks, the original 3. First version, only one or two forms tried. */
int SdeAngToPan(short ang, short *pan) {
    int val = ang % 360;

    if (val >= 180) {
        val = 360 - val;
    }
    *pan = val * 127.0f / 180.0f + 0.5f;
    return 0;
}
