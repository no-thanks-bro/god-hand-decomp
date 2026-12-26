/* 85.42%, 48 instructions, the original 45.
   Stuck: the game shares `jal start; $t2 = 15` between the two arms (cross jumping), ours has two calls.
   Excluded: default in front of or behind case FADE_IN; case FADE_OUT with and without break.
   Next idea: an inline function with (from, to) that calls Fade.start, or case FADE_IN and default as two arms with the same call. */
void ColiseumEmSelect::StartFade(u8 type) {
    if (bitTest(m_Flag, 1)) {
        Fade.kill();
        bitOff(m_Flag, 1);
    }
    switch (type) {
    default:
    case FADE_IN:
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
        break;
    case FADE_OUT:
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
    }
    m_Flag |= FLAG_FADE;
}
