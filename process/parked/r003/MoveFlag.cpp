/* without -mvu0-use-vf0-vf15 this text matches, with it 96.4%. It was fitted to the shorter loops that the compiler takes without the option
   (tools/loops.py: the threshold is 79 now, it was 64), so an odd form in it may be wrong. Earlier texts: git log -p of the source file.
   `const int &num` is the odd form. Its helpers stand in the source file. */
/* MoveFlag__45_GLOBAL_$N$D__GodHand_prog_st0_r003.cpp46baaav */
void MoveFlag() {
    const int &num = FLAG_NUM;
    for (int i = 0; i < FLAG_NUM; i++) {
        cOl1c *flag = (cOl1c *)objbaseArray.SearchOM(FlagName[i]);
        if (flag) {
            cVec move;
            cVec dir;
            VecRotVec(move, cVec(frand(-0.5f, 0.5f), frand(0.0f, 1.0f), 0.2f) * 1.0f, flag->m_Rot, 0);
            dir = cVec(0.0f, 0.0f, -1.0f);
            if (Rnd() < 8) {
                cVec pos = *flag->m_pPos + move;
                f32 power = frand(0.05f, 0.15f);
                addWind(flag, pos, 0.7f, dir, power);
            }
            f32 time = Room()->m_WindTime - i * 0.5f;
            f32 wind = getWind(time, Room()->m_WindWidth);
            if (wind < 0.0f) {
                wind = 0.0f;
            }
            f32 power = wind < Room()->m_WindWidth ? wind : Room()->m_WindWidth;
            addWind(flag, *flag->m_pPos, 3.0f, dir, power);
            f32 delay = num * 0.5f;
            Room()->m_WindTime += Room()->m_WindSpeed;
            if (Room()->m_WindWidth * 2.0f + delay < Room()->m_WindTime) {
                Room()->m_WindTime = 0.0f;
                Room()->m_WindWidth = frand(0.2f, 0.5f);
                Room()->m_WindSpeed = frand(0.0001f, 0.05f);
            }
        }
    }
}
