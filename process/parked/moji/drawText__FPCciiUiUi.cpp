/* drawText: 98.75%, 240 instructions for 240. Open: `s_Work.m_Count++` has its value in $v0, the game in $v1 (3 instructions), as if $v0 was alive behind Gp_draw_sprite,
   or the load of m_Width for `x +=` stood in the same block. Excluded: ++, = + 1, `x +=` in both arms, with `continue`; permute.py (3 minutes). Next idea: s_Work as a class whose
   functions count and move on.
   Needs: static u32 s_Color[8] = {0x80808080, 0x80800000, 0x80000080, 0x80800080, 0x80008000, 0x80808000, 0x80008080, 0x80404040}; MOJI_MAX = 0x800; includes bit, gp, libgraph. */
void drawText(const char *pText, int x, int y, u32 color, u32 z) {
    u32 width = s_Work.m_Width;
    u32 height = s_Work.m_Height;
    bool isDepth;
    if (color < 16) {
        isDepth = isFlagClear(color, 8);
        color = s_Color[color & 7];
    } else {
        isDepth = true;
    }
    u32 depth = 0xFFFF - z;
    for (; *pText; pText++) {
        if (s_Work.m_Count > MOJI_MAX) {
            return;
        }
        if (*pText == '\n') {
            x = s_Work.m_X = s_Work.m_StartX;
            y = s_Work.m_Y += MOJI_SIZE;
        } else {
            if (*pText != ' ') {
                u32 no = getPicNo(*pText) - ' ';
                u32 u = (no & 0x1F) * MOJI_SIZE;
                u32 v = (no & 0xE0) >> 2;
                f32 pos[2][4];
                GP_INFO info;
                pos[0][0] = x;
                pos[0][1] = y;
                pos[0][2] = depth;
                pos[0][3] = 1.0f;
                pos[1][0] = x + width;
                pos[1][1] = y + height;
                pos[1][2] = depth;
                pos[1][3] = 1.0f;
                info.m_Uv[0] = u / 256.0f;
                info.m_Uv[1] = v / 32.0f;
                info.m_Uv[2] = (u + MOJI_SIZE) / 256.0f;
                info.m_Uv[3] = (v + MOJI_SIZE) / 32.0f;
                info.m_Flag = GP_INFO::UV_RECT;
                if (isDepth) {
                    info.m_Flag = GP_INFO::UV_RECT | GP_INFO::TEST;
                    info.m_Test = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2);
                }
                Gp_draw_sprite(pos, color, 0, &info, (eOtType)8, 1);
                s_Work.m_Count++;
            }
            x += s_Work.m_Width;
        }
    }
    s_Work.m_X = x;
}

