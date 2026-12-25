/* 24.14%, 18 of 29 instructions. Stuck: the game compares the number with 6, 11, 46 and 47 and does the same for all; ours drops an empty switch.
   Tried: cases with only break. Next: bodies whose result nobody uses. */
int MessScript::codeBgm() {
    int no = m_pScript[1];
    Snd.BgmEventStart((eBgmReqNo)no, 0, 0);
    switch (no) {
    case 6:
    case 11:
    case 46:
    case 47:
        break;
    }
    m_Wait = 30;
    return CODE_NEXT;
}
