/* 81% with swing and pull as locals of a block for each call of calcSwing: they get registers of their own in each block (f22 to f24), the game has the same two (f22, f20) four times, and length[2] at 0(sp), in front of the temporary of getParts. As locals of the function they go into memory, because calcSwing takes them by reference. Next: a macro or the code written out four times. */
inline void cEm00::calcSwing(int no, int from, int to, f32 &swing, f32 &pull) {
    f32 length[2];

    pull = 0.0f;
    swing = 0.0f;
    cParts *pFrom = getParts(from);
    cParts *pTo = getParts(to);
    if (pFrom && pTo) {
        cVec dir;

        dir = pTo->getWorldTranslation() - pFrom->getWorldTranslation();
        swing = capVu0Sin(-capVu0Atan2(dir.y, fpuSqrt(dir.x * dir.x + dir.z * dir.z))) * 0.03f;
        length[0] = capVu0MagnitudeXZ(pTo->getWorldTranslation(), field_0x18a0[no][0]);
        length[1] = capVu0MagnitudeXZ(pFrom->getWorldTranslation(), field_0x18a0[no][1]);
        cVec move;
        dir = field_0x18a0[no][0] - field_0x18a0[no][1];
        move = pTo->getWorldTranslation() - field_0x18a0[no][0];
        f32 rate = (dir.dot(move) - 0.5f) * 2.0f;
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        if (rate < -1.0f) {
            rate = -1.0f;
        }
        pull = -rate * (length[0] * 0.1f);
        field_0x18a0[no][0] = pTo->getWorldTranslation();
        field_0x18a0[no][1] = pFrom->getWorldTranslation();
    }
}

void cEm00::moveSwing() {
    f32 swing;
    f32 pull;

    switch (field_0x564) {
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
        calcSwing(0, 8, 10, swing, pull);
        swingPart(0, swing, pull);
        swingPart(1, swing, pull);
        swingPart(2, swing, pull);
        calcSwing(1, 14, 16, swing, pull);
        swingPart(3, swing, pull);
        swingPart(4, swing, pull);
        swingPart(5, swing, pull);
        calcSwing(2, 7, 8, swing, pull);
        swingPart(6, swing, pull);
        calcSwing(3, 13, 14, swing, pull);
        swingPart(7, swing, pull);
        field_0x1940 = 0.0f;
        break;
    }
}
