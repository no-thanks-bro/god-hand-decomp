/* 97.2%, 144 of 145 instructions: the 2.0f of the height test is loaded before the subtraction, in the game behind `abs.s`.
   Excluded: fabsf in a local, in an inline function, 2.0f on the left, `x < 0 ? -x : x`, nested ifs. See process/leads/asm_abs.md. */
void cEmad::checkEnter() {
    if (Sce()->m_IsExtraGame == 1) {
        return;
    }
    if (checkDeadFlag() == 1) {
        return;
    }
    cVec dist = *Getplayer()->getPos() - *getPos();
    if (fabsf(Getplayer()->getPos()->y - getPos()->y) < 2.0f && capVu0LengthSq(dist) < 3.0f * 3.0f
        && Dest_ck(*Getplayer()->getPos(), Getplayer()->getRot()->y, *getPos(), 110.0f * PI / 180.0f)
        && !ChkLine(*Getplayer()->getPos(), *getPos(), 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, true)) {
        g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_14, ACT_BTN_TYPE_0, (void *)enter, this, ACT_FUNC_CALL);
    }
}
