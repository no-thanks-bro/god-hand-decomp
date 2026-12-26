/* waitDisc__5cGame: 33%; drawShade: all 16 numbers are single f32 loads and pos stands at 0x0, info at 0x40 */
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

void cGame::waitDisc() {
    while (Dvd.CheckDisc() == 1) {
        drawShade();
        GlobalTask.sleep(1);
    }
}
