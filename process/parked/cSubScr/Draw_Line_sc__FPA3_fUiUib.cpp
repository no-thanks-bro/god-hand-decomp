/* 99.16%: only the order of two addresses in front of the loop: "lui $fp, %hi(DISPLAY_TOP)" stands before "addiu $s4, $sp, 0x50" (&v), ours after it.
   Excluded: cVec for v (91%), order of the four stores, locals for x and y, i against a moved pointer, types of out. Next: where &v is first needed. */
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
