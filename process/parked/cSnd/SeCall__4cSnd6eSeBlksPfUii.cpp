/* SeCall__4cSnd6eSeBlksPfUii: 82%, one version tried. The call with pos stands first in the game, the one without it behind it: turn the condition round. */
int cSnd::SeCall(eSeBlk blk, s16 no, f32 *pos, u32 a, int b) {
    if (!GetSeData(blk)->IsAlive()) {
        return 0;
    }
    cSe *p = GetFreeSe();
    if (!p) {
        return 0;
    }
    if (pos) {
        return p->Call(blk, no, pos, a, b);
    }
    return p->Call(blk, no, (s16)a, (s16)b, 0, 0);
}
