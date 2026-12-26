/* 39%: COL is built in registers (and, or on an uninitialised one: b, g, r, then a), ours writes its bytes into the stack and copies them with lwl, lwr.
   So COL has the alignment of a word in the game: next idea: a union with u32 in CustomIDWork.h (its owner decides) */
void SlotId::setLight(u8 type) {
    switch (type) {
    case LIGHT_OFF:
        m_Work[WORK_LIGHT].ResetColorAnim();
        setDisp(WORK_LIGHT, false);
        break;
    case LIGHT_ON: {
        COL from;
        COL to;
        from.r = from.g = from.b = 0x80;
        from.a = 0;
        to.r = to.g = to.b = 0x80;
        to.a = 0x48;
        m_Work[WORK_LIGHT].SetColorAnimNormal(from, to, 2);
        setDisp(WORK_LIGHT, true);
        break;
    }
    case LIGHT_FADE: {
        COL to;
        to.r = to.g = to.b = 0x80;
        to.a = 0;
        m_Work[WORK_LIGHT].SetColorAnimNormal(to, 2);
        setDisp(WORK_LIGHT, true);
        break;
    }
    }
}
