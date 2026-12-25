/* R0_open__5cOl2c, 62% (191 of 188 instructions). Most of it is the stack: the game has the numbers of getParts(1) and getParts(2) at 0x10(sp) and 0x20(sp),
   behind the vector at 0x0(sp) (frame 0x60); ours puts them into the place of the vector (frame 0x40), and "this" gets $s0 in place of $s1.
   The same stack place is wrong in cOm01::Initialize: it hangs on the inline range check of getParts. Next idea: compile it again when that is found;
   then look at the address of Snd (kept in a register over the first call in ours, over the second and third in the game) and the angle -10 degrees
   (0xBE32B8C2; -10.0f * PI / 180.0f gives ..C3). */
void cOl2c::R0_open() {
    switch (m_Rno1) {
    case OPEN_INIT:
        bitOff(m_OmFlag, OM_FLAG_TARGET);
        m_Timer = 10;
        m_IsFireStart = true;
        m_Rno1 = OPEN_WAIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case OPEN_WAIT:
        if (m_Timer < 0) {
            m_Sub.initMove1_ang(this, 1, 10, cVec(0.0f, 0.0f, 120.0f * PI / 180.0f), 0.0f, 0.0f, 0);
            Snd.SeCall(SE_BLK_2, 0xDC, *this, 0, getParts(1), 0, 0);
            m_Rno1 = OPEN_TURN;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        m_Timer--;
        break;
    case OPEN_TURN:
        if (!m_Sub.move()) {
            m_Sub.initMove1_ang(this, 1, 2, cVec(0.0f, 0.0f, -10.0f * (PI / 180.0f)), 0.0f, 0.0f, 0);
            m_Rno1 = OPEN_BACK;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case OPEN_BACK:
        if (!m_Sub.move()) {
            m_Sub.initMove1_ang(this, 2, 6, cVec(0.0f, 0.0f, -90.0f * PI / 180.0f), 0.0f, 0.0f, 0);
            Snd.SeCall(SE_BLK_2, 0xDD, *this, 0, getParts(2), 0, 0);
            Snd.SeCall(SE_BLK_2, 0xDE, *this, 0, getParts(2), 0, 0);
            SetEffect((eEffDataType)1, eEffId_1, this, 0, -1, (cObj *)-1);
            m_Rno1 = OPEN_SECOND;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        m_Timer--;
        break;
    case OPEN_SECOND:
        if (!m_Sub.move()) {
            m_IsFire = true;
            m_Rno1 = OPEN_END;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case OPEN_END:
        m_Rno0 = 2;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    }
}
