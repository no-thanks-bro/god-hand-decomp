/* 42.6% (61 for 60). `to` gets a saved register, the original makes its address again (addiu $a0, $sp, 0x40) for each call; so the prologue differs.
   Excluded: from *= mtx, sceVu0ApplyMatrix called directly, five forms of the return. Next: order of the declarations, set() against single stores. */
int cEm00::ckFrontWall(f32 length) {
    cVec from;
    cVec to;
    cMatrix mtx;
    MtxInitRotY(mtx, m_Rot.y);
    MtxSetTrans(mtx, *m_pPos);
    from.set(0.0f, 0.5f, 0.0f);
    to.set(0.0f, 0.5f, length);
    sceVu0ApplyMatrix(from, mtx, from);
    sceVu0ApplyMatrix(to, mtx, to);
    if (ChkLine(from, to, 0, 0, 1, 0x124, 0, 1, 0, 0, 0, 0, true)) {
        return 1;
    }
    return 0;
}
