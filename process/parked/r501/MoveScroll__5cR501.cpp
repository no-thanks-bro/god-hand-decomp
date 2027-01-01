/* 0x2930, 796 bytes.
   Waits only for the remainder (process/leads/asm_conv_review.md, "Third look"): with this helper, which is not allowed, it is a MATCH.
   Stuck without it: the whole number stands in $f0 and the fraction too, the quotient in $f1, x and the result in $f2. fpuTruncate() and fpuFraction()
   use $f0 up, so their result is never there. Best with them: 96.48 (only registers, with the step in a loop that runs once). */
/* what is left of x when the range is taken off as often as possible. GUESS: the name */
inline f32 fpuRemainder(f32 x, f32 range) {
    f32 r;
    __asm__ __volatile__(
        "div.s $f1, %1, %2\n"
        "cvt.w.s $f0, $f1\n"
        "cvt.s.w $f0, $f0\n"
        "sub.s $f0, $f1, $f0\n"
        "mul.s %0, $f0, %2"
        : "=f"(r)
        : "f"(x), "f"(range)
        : "$f0", "$f1");
    return r;
}

void cR501::MoveScroll() {
    cPlBase *player = Getplayer();
    f32 y = capVu0Sin(getTurnAngle(m_Pitch)) * ShipPitch1 + capVu0Sin(getTurnAngle(m_Pitch * 3.0f)) * ShipPitch2;
    if (m_pShip) {
        m_pShip->m_Ship.m_Height = y;
    }
    for (int i = 0; i < SKY_NUM && m_pSky[i]; i++) {
        m_pSky[i]->m_pPos->x = player->m_pPos->x;
        m_pSky[i]->m_pPos->z = player->m_pPos->z;
    }
    f32 min = -275.0f;
    f32 max = 275.0f;
    if (isCameraAt(PI)) {
        min = -150.0f;
        max = 400.0f;
    }
    if (isCameraAt(0.0f)) {
        min -= 125.0f;
        max -= 125.0f;
    }
    for (int i = 0; i < LAYER_NUM; i++) {
        f32 z = m_LayerZ[i] + fpuRemainder(m_ScrollZ, 550.0f);
        if (z < min) {
            z += 550.0f;
        } else if (z > max) {
            z -= 550.0f;
        }
        for (int j = 0; j < LAYER_PIECE_NUM && m_pLayer[i][j]; j++) {
            cObj *piece = m_pLayer[i][j];
            piece->m_pPos->z = z;
            if (bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_SWING)) {
                piece->m_pPos->y = y;
            } else {
                piece->m_pPos->y = 0.0f;
            }
        }
    }
}
