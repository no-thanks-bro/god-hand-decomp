/* 94.4%: the plain C++ text; with the block of asm_ceil.md in place of the three lines behind `no = 0` it matches completely (tried, 31 December 2026).
   Left: the number rounded up. The game: cvt.w.s f0,x; cvt.s.w f1,f0; mfc1 s1,f0; c.eq.s f1,x; nop; bc1tl +2 with a nop in its slot; addiu s1,1.
   A branch of the kind "likely" with an empty slot stands once in the game (996 others have it filled): no text gives it. The rest of the function is right:
   hermite() gets its four values by reference, so they are loaded behind the factors. */
f32 getMotionCurve(MOTION_CURVE *curve, void *pMotion, MOTION_TRACK *track, f32 frame) {
    if (curve->m_Type == TRACK_CONST) {
        return curve->m_From;
    }
    bool isNew = false;
    u32 no = 0;
    if (!(frame < 0.0f)) {
        no = (int)frame;
        if ((int)no != frame) {
            no++;
        }
    }
    if (frame < curve->m_FrameFrom) {
        initMotionCurve(curve, pMotion, track);
    }
    switch (curve->m_Type) {
    case TRACK_KEY_8:
        while (curve->m_FrameTo < no) {
            TRACK_KEY8 *key = (TRACK_KEY8 *)curve->m_pKey;
            isNew = true;
            curve->m_FrameFrom = curve->m_FrameTo;
            curve->m_pKey = &key[1];
            curve->m_FrameTo += key[1].m_Frame;
        }
        break;
    case TRACK_KEY_16:
        while (curve->m_FrameTo < no) {
            TRACK_KEY16 *key = (TRACK_KEY16 *)curve->m_pKey;
            isNew = true;
            curve->m_pKey = &key[1];
            curve->m_FrameFrom = curve->m_FrameTo;
            curve->m_FrameTo = key[1].m_Frame;
        }
        break;
    case TRACK_KEY_F:
        while (curve->m_FrameTo < no) {
            TRACK_KEY_FLOAT *key = (TRACK_KEY_FLOAT *)curve->m_pKey;
            isNew = true;
            curve->m_pKey = &key[1];
            curve->m_FrameFrom = curve->m_FrameTo;
            curve->m_FrameTo = key[1].m_Frame;
        }
        break;
    }
    if (isNew) {
        readMotionCurveKeys(curve);
    }
    if (curve->m_FrameFrom == frame) {
        return curve->m_From;
    }
    if (curve->m_FrameTo == frame) {
        return curve->m_To;
    }
    switch (curve->m_Type) {
    case TRACK_KEY_8:
    case TRACK_KEY_16:
    case TRACK_KEY_F:
        return hermite((frame - curve->m_FrameFrom) / (curve->m_FrameTo - curve->m_FrameFrom), curve->m_From, curve->m_To, curve->m_SpeedFrom, curve->m_SpeedTo);
    }
    return curve->m_From;
}
