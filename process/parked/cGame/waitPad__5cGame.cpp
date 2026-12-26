/* waitPad__5cGame: 37%, uses drawShade too */
/* GUESS: the name; the picture behind gets darker */
static inline void drawShade() {
    f32 pos[4][4];
    GP_INFO info;
    memset(&info, 0, sizeof(info));
    info.m_Flag |= GP_INFO::TEST;
    info.m_Test = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1);
    pos[0][0] = 0.0f;
    pos[0][1] = 0.0f;
    pos[0][2] = 65535.0f;
    pos[0][3] = 1.0f;
    pos[1][0] = 0.0f;
    pos[1][1] = DISPLAY_HF;
    pos[1][2] = 65535.0f;
    pos[1][3] = 1.0f;
    pos[2][0] = DISPLAY_WF;
    pos[2][1] = 0.0f;
    pos[2][2] = 65535.0f;
    pos[2][3] = 1.0f;
    pos[3][0] = DISPLAY_WF;
    pos[3][1] = DISPLAY_HF;
    pos[3][2] = 65535.0f;
    pos[3][3] = 1.0f;
    Gp_draw_poly4(pos, 0x80000000, 1, &info, OT_TYPE_6, 5);
}

void cGame::waitPad() {
    if (flagTest(Sys.m_Flag584, 3) || bitCk(Sys.m_Flag5e4, 27) || bitCk(Sys.m_Flag5e4, 29) || bitCk(Sys.m_Flag5e4, 30) ||
        bitCk(Sys.m_Flag5e4, 25) || bitCk(Sys.m_Flag5e4, 62)) {
        return;
    }
    if (Sys.m_RoomNo == 0x20 || Game.m_Step != STEP_LOOP || Sys.m_Pad[0].m_Connected) {
        return;
    }
    Cockpit->m_Mess.SetMessNo(0x3007, 256.0f, 220.0f, 0);
    u32 stop = Sys.m_StopFlag2;
    bitOn(&Sys.m_StopFlag2, 25);
    bitOn(&Sys.m_StopFlag2, 17);
    while (Sys.m_Language == cSys::LANGUAGE_JP ? !(Sys.m_Pad[0].m_Push & 0x20) : !(Sys.m_Pad[0].m_Push & 0x40)) {
        Cockpit->move();
        Cockpit->trans();
        drawShade();
        GlobalTask.sleep(1);
    }
    Sys.m_StopFlag2 = stop;
    Cockpit->m_Mess.m_MessNo = cCockMess::MESS_NONE;
    GlobalTask.sleep(1);
}
