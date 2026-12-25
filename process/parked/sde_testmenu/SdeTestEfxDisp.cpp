/* 75.8%, 4 forms. The first loop block: the constant 8 of the first colour stands in $s2 in the game, the register of `color` behind it (ours: a temporary),
   and the test for ECHO / DELAY is a direct `sltiu type - 7, 2` with `movn` (ours masks with 0xFFFF and has `movz`).
   Next: one variable for both colours, set to 8 in front of the first call; the test as an inline function or on an int copy of m_Type. Tried: y as int (better than short), both orders of the size test. */
void SdeTestEfxDisp(sdeTestMenu *menu) {
    SDE_EFX *efx = &menu->m_Efx[0];
    SDE_TEST_ITEM *item;
    int x = 29;
    int y = 3;

    for (int i = 0; i < SDE_SYSTEM_WORK::CORE_MAX; i++, efx++) {
        int color;
        int color2;
        int top;

        DebugPrintf(x, y, menu->m_Core == i ? 13 : 8, "CORE %d   : %s", i, Sde_test_efx_name[efx->m_Type]);
        color = menu->m_Core == i ? 8 : 15;
        color2 = color;
        DebugPrintf(x, y + 2, color, "EFX TYPE : %3d", efx->m_Type);
        DebugPrintf(x, y + 3, color, "EFX FLAG : %3d", efx->m_Flag);
        DebugPrintf(x, y + 4, color, "DEPTH L  : %3d", efx->m_DepthL);
        DebugPrintf(x, y + 5, color, "DEPTH R  : %3d", efx->m_DepthR);
        if (color == 8) {
            color2 = (efx->m_Type == 7 || efx->m_Type == 8) ? color : 15;
        }
        DebugPrintf(x, y + 6, color2, "DELAY    : %3d", efx->m_Delay);
        DebugPrintf(x, y + 7, color2, "FEEDBACK : %3d", efx->m_FeedBack);
        if (efx->m_Size == 0) {
            top = efx->m_EndAdrs;
        } else {
            top = efx->m_EndAdrs - efx->m_Size + 1;
        }
        DebugPrintf(x, y + 8, color, "EFX SIZE : %08XH", efx->m_Size);
        DebugPrintf(x, y + 9, color, "TOP ADRS : %08XH", top);
        DebugPrintf(x, y + 10, color, "END ADRS : %08XH", efx->m_EndAdrs);
        y += 12;
    }
    item = &Sde_test_item_efx[menu->m_Core][menu->m_EfxItem];
    y = menu->m_Core * 12 + 3;
    DebugPrintf(27, item->m_Y + y, 12, ">");
    DebugPrintf(44, item->m_Y + y, 12, "<");
    x = (y + item->m_Y) * 8;
    Sde_test_efx_frame[0][0] = Sde_test_efx_frame[2][0] = 224;
    Sde_test_efx_frame[1][0] = Sde_test_efx_frame[3][0] = 352;
    Sde_test_efx_frame[0][1] = Sde_test_efx_frame[1][1] = x;
    Sde_test_efx_frame[2][1] = Sde_test_efx_frame[3][1] = x + 8;
    DrawRect(Sde_test_efx_frame, 0x80006060, 0);
    y *= 8;
    Sde_test_efx_frame[0][0] = Sde_test_efx_frame[2][0] = 212;
    Sde_test_efx_frame[1][0] = Sde_test_efx_frame[3][0] = 404;
    Sde_test_efx_frame[0][1] = Sde_test_efx_frame[1][1] = y - 4;
    Sde_test_efx_frame[2][1] = Sde_test_efx_frame[3][1] = y + 92;
    DrawRect(Sde_test_efx_frame, 0x80006000, 0);
}
