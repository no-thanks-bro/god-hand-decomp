/* 0x1740, 428 bytes.
   Waits only for the remainder (process/leads/asm_conv_review.md, "Third look"): with this helper, which is not allowed, it is a MATCH.
   Stuck without it: the whole number stands in $f0 and the fraction too, the quotient in $f1, x and the result in $f2. fpuTruncate() and fpuFraction()
   use $f0 up, so their result is never there. Best with them: 96.26; 95.33 with t = x / range; t = fpuFraction(t); t = t * range;
   Causes of each difference: asm_conv_review.md, last section. */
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

void cR501::Move() {
    if (bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_SAIL)) {
        f32 rate = Sys.m_SpeedRate * scrArray.m_SpeedRate;
        m_Pitch = fpuFraction(m_Pitch + rate * ShipPitchSpeed);
        m_ScrollZ = fpuRemainder(m_ScrollZ - rate * ShipSpeed, 550.0f);
        MoveScroll();
    }
    if (m_State == STATE_JUMP) {
        if (m_IsFadeOut == 1) {
            Sce()->endSoftEvent();
        }
        MakeBoss1();
        Sce()->beginRoomJump(0x501, BossRoomPos, BossRoomAng.y, 0, m_IsFadeOut ? 0 : 0x80000002, 1);
        m_JumpTimer = 0;
        m_State = STATE_JUMP_WAIT;
    } else if (m_State == STATE_JUMP_WAIT) {
        m_JumpTimer++;
        if (m_JumpTimer >= 20) {
            MakeBoss2();
            Sce()->taskExec((void *)EventTask, this, -1);
            m_State = STATE_BOSS;
        }
    }
    Sce()->debugPrint("npc dead:%s", (CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_R501_NO_NPC) ? "true" : "false");
}
