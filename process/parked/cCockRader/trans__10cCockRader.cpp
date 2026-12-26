/* 73%, 465 of 474 instructions; the drawing half matches. Stuck: which reads of m_AnimCount are joined in the two searches of the tables.
   The game reads it in front of the first loop (lb, as a float), again behind it (lb $a1, copied to $t0, which the second loop compares), and as a byte
   (lbu, copied to $t7) in front of the second loop; $t7 gives the rate and the step at the end.
   Proven: the exit test stays at the top only when the exit leaves by another label (goto here, or return in an inline function: then i is copied and i * 8
   is worked out again); i is one variable for the function ($s3); the four steps are s16 locals; min.v = V0001 is the loop with -1.
   The tables are static const outside of the function (they lie behind the virtual table). Next: one inline function for a table that gets &i and the count. */
/* where each mark lies in the picture: left, top, right, bottom */
static const f32 s_MarkUv[cCockRader::MARK_NUM][4] = {
    {0.875f, 0.125f, 0.99f, 0.1875f},
    {0.87f, 0.5574f, 0.99f, 0.6164f},
    {0.875f, 0.1875f, 0.99f, 0.25f},
    {0.875f, 0.0f, 0.99f, 0.0625f},
    {0.855f, 0.3166f, 0.99f, 0.3949f},
    {0.875f, 0.0625f, 0.99f, 0.125f},
    {0.875f, 0.25f, 0.99f, 0.3125f},
};

/* the size of MARK_EM: the frame, the factor */
static const f32 s_ScaleKey[5][2] = {
    {0.0f, 0.0f}, {2.0f, 1.0f}, {3.0f, 1.0f}, {12.0f, 0.0f}, {16.0f, 0.0f},
};

/* the colour of MARK_EM: the frame, alpha, red, green, blue */
static const u8 s_ColorKey[5][5] = {
    {0, 0, 48, 3, 48}, {3, 128, 208, 208, 208}, {4, 128, 208, 208, 208}, {6, 0, 48, 48, 48}, {16, 0, 48, 48, 48},
};

/* GUESS: the names of the inline functions of this file */
inline bool isArrow(u8 type) { return type >= cCockRader::MARK_ARROW && type <= cCockRader::MARK_ARROW_EM; }

void cCockRader::trans() {
    static u8 s_FlashAlpha;
    GP_INFO info;
    info.m_Flag = GP_INFO::UV_RECT;

    s_FlashAlpha += 5;
    if (s_FlashAlpha > 0x80) {
        s_FlashAlpha = 0;
    }
    int i;
    f32 count = m_AnimCount;
    i = 1;
    while (1) {
        if (count < s_ScaleKey[i][0]) {
            goto next;
        }
        i++;
    }
next:
    f32 rate = (m_AnimCount - s_ScaleKey[i - 1][0]) / (s_ScaleKey[i][0] - s_ScaleKey[i - 1][0]);
    m_MarkScale = s_ScaleKey[i - 1][1] + (s_ScaleKey[i][1] - s_ScaleKey[i - 1][1]) * rate;
    s8 count2 = m_AnimCount;
    i = 1;
    while (1) {
        if (m_AnimCount < s_ColorKey[i][0]) {
            goto next2;
        }
        i++;
    }
next2:
    rate = ((f32)count2 - s_ColorKey[i - 1][0]) / (s_ColorKey[i][0] - s_ColorKey[i - 1][0]);
    s16 a = (s16)((s_ColorKey[i][1] - s_ColorKey[i - 1][1]) * rate);
    s16 r = (s16)((s_ColorKey[i][2] - s_ColorKey[i - 1][2]) * rate);
    s16 g = (s16)((s_ColorKey[i][3] - s_ColorKey[i - 1][3]) * rate);
    s16 b = (s16)((s_ColorKey[i][4] - s_ColorKey[i - 1][4]) * rate);
    m_MarkColor.c.a = s_ColorKey[i - 1][1] + a;
    m_MarkColor.c.r = s_ColorKey[i - 1][2] + r;
    m_MarkColor.c.g = s_ColorKey[i - 1][3] + g;
    m_MarkColor.c.b = s_ColorKey[i - 1][4] + b;
    count2++;
    m_AnimCount = count2;
    if (count2 >= ANIM_FRAMES) {
        m_AnimCount = 0;
    }
    m_BackID.trans();
    for (int no = 1; no < MARK_NUM; no++) {
        for (i = 0; i < m_MarkNum; i++) {
            if (m_Mark[i].type == no || isArrow(m_Mark[i].type)) {
                continue;
            }
            cVec pos[4];
            cVec min;
            cVec max;
            min.v = V0001;
            max.v = V0001;
            u32 color = m_Mark[i].color;
            switch (m_Mark[i].type) {
            case MARK_6:
                max.x = m_Mark[i].x + 4.3f;
                max.y = m_Mark[i].y + 4.3f;
                min.x = m_Mark[i].x - 4.3f;
                min.y = m_Mark[i].y - 4.3f;
                break;
            case MARK_5:
                max.x = m_Mark[i].x + 3.5f;
                max.y = m_Mark[i].y + 3.5f;
                min.x = m_Mark[i].x - 3.5f;
                min.y = m_Mark[i].y - 3.5f;
                break;
            case MARK_FLASH:
                max.x = m_Mark[i].x + 10.0f;
                max.y = m_Mark[i].y + 10.0f;
                min.x = m_Mark[i].x - 10.0f;
                min.y = m_Mark[i].y - 10.0f;
                color = s_FlashAlpha << 24 | 0x808080;
                break;
            case MARK_EM:
                max.x = m_Mark[i].x + m_MarkScale * 7.0f;
                max.y = m_Mark[i].y + m_MarkScale * 7.0f;
                min.x = m_Mark[i].x - m_MarkScale * 7.0f;
                min.y = m_Mark[i].y - m_MarkScale * 7.0f;
                color = m_MarkColor.rgba;
                break;
            default:
                max.x = m_Mark[i].x + 2.0f;
                max.y = m_Mark[i].y + 2.0f;
                min.x = m_Mark[i].x - 2.0f;
                min.y = m_Mark[i].y - 2.0f;
                break;
            }
            pos[0].set(min.x, min.y, 0.0f, 1.0f);
            pos[1].set(max.x, min.y, 0.0f, 1.0f);
            pos[2].set(min.x, max.y, 0.0f, 1.0f);
            pos[3].set(max.x, max.y, 0.0f, 1.0f);
            info.m_Uv[0] = s_MarkUv[m_Mark[i].type][0];
            info.m_Uv[1] = s_MarkUv[m_Mark[i].type][1];
            info.m_Uv[2] = s_MarkUv[m_Mark[i].type][2];
            info.m_Uv[3] = s_MarkUv[m_Mark[i].type][3];
            u8 *packet = (u8 *)Gp_draw_polyFT4((const f32 (*)[4])pos, color, 1, m_pTex, STENCIL_COCKPIT_ADDR, 0x1CF0, &info, OT_TYPE_6, 5);
            if (packet) {
                *(u64 *)(packet + 0x1A0) = 0x3001D;
            }
            if (m_Mark[i].type == MARK_FLASH) {
                m_Mark[i].type = MARK_EM_NEXT;
                i--;
            }
        }
    }
    for (i = 0; i < m_MarkNum; i++) {
        if (!isArrow(m_Mark[i].type)) {
            continue;
        }
        switch (m_Mark[i].type) {
        case MARK_ARROW:
            m_pArrowWork->m_Rot = m_Mark[i].x;
            m_ArrowID.move();
            m_ArrowID.trans();
            break;
        case MARK_ARROW_EM:
            m_pArrowEmWork->m_Rot = m_Mark[i].x;
            m_ArrowEmID.move();
            m_ArrowEmID.trans();
            break;
        }
    }
    m_ID.trans();
}
