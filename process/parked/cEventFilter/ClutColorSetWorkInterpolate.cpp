/* ClutColorSetWorkInterpolate, Event:0x7b48: 96.5%, 17 places with other registers.
   First loop: the pointers get $s6, $s5, $s4 in the order position of pFrom, colour of pWork, position of pTo; ours give the colour the first place.
   (Two unused f32 locals with both positions in front of the store give 97.3%: more references to the position in the loop.)
   Second loop: the game keeps 3($s1) with $s1 = m_Alpha + 0; ours fold it to m_Alpha + 3: another reference to the first byte existed when the loop was optimised.
   Tried: pointers, references, copies, u8 *, one inline function per colour or per component, int / u8 / f32 locals.
   Next: one inline function or macro for both loops that takes colour and position; tools/permute.py was not run. */
void ClutColorSetWorkInterpolate(CLUT_COLOR_SET_WORK *pWork, const CLUT_COLOR_SET_WORK *pFrom, const CLUT_COLOR_SET_WORK *pTo, f32 rate) {
    if (pTo == 0 || rate == 0.0f) {
        *pWork = *pFrom;
        return;
    }
    if (rate == 1.0f) {
        *pWork = *pTo;
        return;
    }
    if (pFrom->m_ColorNum != pTo->m_ColorNum || pFrom->m_AlphaNum != pTo->m_AlphaNum) {
        *pWork = *pFrom;
        return;
    }

    f32 rest = 1.0f - rate;

    *pWork = *pFrom;
    for (int i = 0; i < pFrom->m_ColorNum; i++) {
        const CLUT_COLOR_SET_WORK::COLOR *pA = &pFrom->m_Color[i];
        const CLUT_COLOR_SET_WORK::COLOR *pB = &pTo->m_Color[i];
        f32 r0 = pA->c.r;
        f32 g0 = pA->c.g;
        f32 b0 = pA->c.b;
        f32 a0 = pA->c.a;
        f32 r1 = pB->c.r;
        f32 g1 = pB->c.g;
        f32 b1 = pB->c.b;
        f32 a1 = pB->c.a;
        pWork->m_Color[i].rgba = (u8)(r0 * rest + r1 * rate) | ((u8)(g0 * rest + g1 * rate) << 8) | ((u8)(b0 * rest + b1 * rate) << 16);
        pWork->m_ColorPos[i] = (int)EventInterpolateFloat(pFrom->m_ColorPos[i], pTo->m_ColorPos[i], rate);
    }
    pWork->m_ColorPos[pFrom->m_ColorNum - 1] = CLUT_COLOR_SET_WORK::POS_LAST;
    for (int i = 0; i < pFrom->m_AlphaNum; i++) {
        const CLUT_COLOR_SET_WORK::COLOR *pA = &pFrom->m_Alpha[i];
        const CLUT_COLOR_SET_WORK::COLOR *pB = &pTo->m_Alpha[i];
        f32 r0 = pA->c.r;
        f32 g0 = pA->c.g;
        f32 b0 = pA->c.b;
        f32 a0 = pA->c.a;
        f32 r1 = pB->c.r;
        f32 g1 = pB->c.g;
        f32 b1 = pB->c.b;
        f32 a1 = pB->c.a;
        pWork->m_Alpha[i].rgba = (int)(a0 * rest + a1 * rate) << 24;
        pWork->m_AlphaPos[i] = (int)EventInterpolateFloat(pFrom->m_AlphaPos[i], rest + pTo->m_AlphaPos[i], rate);
    }
    pWork->m_AlphaPos[pFrom->m_AlphaNum - 1] = CLUT_COLOR_SET_WORK::POS_LAST;
}
