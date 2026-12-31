/* MATCHES as it stands. It waits for the order of the files: with it cSubScr is complete, and then its places in memory are checked. Gp_init_kage (0x15eac8) and setKageQuad (0x15ec60) do not
   belong to it: Corner and its flag lie at 0x4a6dc0 and 0x4a6e00, in front of the memory of Quaternion_2 (0x4a6e10), so both functions are the end of Quaternion_2.cpp (literals_41f080 is its bad_alloc).
   To do: move the two there, config/units.csv (cSubScr begins at 0x15eedc or later), config/sections.csv (Quaternion_2 .bss 0x4a6dc0; cSubScr .data 0x3bd930, .bss stays 0x566e30),
   #include <new> in cSubScr.cpp, then put this text in. */
/* MATCH with the option -mvu0-use-vf0-vf15 (process/leads/vu0_option.md): goes into the source as soon as the option is in the build. */
void Draw_Line_sc(f32 (*pos)[4], u32 num, u32 color, bool zTest) {
    if (bitCkTop(Sys.m_Flag58c, 1)) {
        return;
    }
    GP_INFO info;
    if (!zTest) {
        info.m_Flag = GP_INFO::TEST;
        info.m_Test = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1);
    }
    num++;
    u32 lastOut = 0;
    for (u32 i = 0; i < num; i++) {
        sceVu0FVECTOR v;
        v[0] = pos[i][0] + (0x800 - DISPLAY_W / 2);
        v[1] = pos[i][1] + DISPLAY_TOP;
        v[2] = pos[i][2];
        v[3] = 1.0f;
        sceVu0DivVector(v, v, 1.0f);
        u32 out = 0;
        if (v[0] < 0.0f || v[0] > 4095.9f || v[1] < 0.0f || v[1] > 4095.9f) {
            out = 0x80;
        }
        if (i != 0 && out == 0 && lastOut == 0) {
            Gp_draw_line(&pos[i - 1], color, 1, OT_TYPE_8, 2, &info);
        }
        lastOut = out;
    }
}
