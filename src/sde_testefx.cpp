#include "sde_testmenu.h"
#include "stageData.h"

SDE_TEST_ITEM Sde_test_item_efx[SDE_SYSTEM_WORK::CORE_MAX][SDE_TEST_EFX_ITEM_MAX] = {
    {
        {&Sde_test_menu.m_Efx[0].m_Type, 0, 2, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 9, 1, 1},
        {&Sde_test_menu.m_Efx[0].m_Flag, 0, 3, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_NONE, 0, 0, 1, 1},
        {&Sde_test_menu.m_Efx[0].m_DepthL, 0, 4, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 128, 1, 10},
        {&Sde_test_menu.m_Efx[0].m_DepthR, 0, 5, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 128, 1, 10},
        {&Sde_test_menu.m_Efx[0].m_Delay, 0, 6, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 127, 1, 10},
        {&Sde_test_menu.m_Efx[0].m_FeedBack, 0, 7, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 127, 1, 10},
    },
    {
        {&Sde_test_menu.m_Efx[1].m_Type, 0, 2, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 9, 1, 1},
        {&Sde_test_menu.m_Efx[1].m_Flag, 0, 3, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 1, 1, 1},
        {&Sde_test_menu.m_Efx[1].m_DepthL, 0, 4, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 128, 1, 10},
        {&Sde_test_menu.m_Efx[1].m_DepthR, 0, 5, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 128, 1, 10},
        {&Sde_test_menu.m_Efx[1].m_Delay, 0, 6, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 127, 1, 10},
        {&Sde_test_menu.m_Efx[1].m_FeedBack, 0, 7, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 127, 1, 10},
    }
};
const char *Sde_test_efx_name[SDE_EFX::TYPE_MAX] = {
    "OFF     ", "ROOM    ", "STUDIO_A", "STUDIO_B", "STUDIO_C",
    "HALL    ", "SPACE   ", "ECHO    ", "DELAY   ", "PIPE    "
};
short Sde_test_efx_frame[4][2] = {{0, 0}};

void SdeTestEfxInit(sdeTestMenu *menu) {
    SdeEfxGet(0, &menu->m_Efx[0]);
    SdeEfxGet(1, &menu->m_Efx[1]);
    menu->m_EfxItem = 0;
    menu->m_EfxChange = 0;
}

void SdeTestEfx(sdeTestMenu *menu) {
    SdeTestEfxMove(menu);
    SdeTestInfoDisp(menu);
    SdeTestEfxDisp(menu);
    SdeTestEfxItemDisp(menu);
}

void SdeTestEfxMove(sdeTestMenu *menu) {
    if (menu->m_KeyRep & sdeTestMenu::KEY_L1) {
        menu->m_EfxItem = 0;
        menu->m_Core ^= 1;
        return;
    }
    if (menu->m_KeyTrg & sdeTestMenu::KEY_TRIANGLE) {
        SdeTestEfxSet(menu);
        return;
    }
    if (menu->m_KeyTrg & sdeTestMenu::KEY_SQUARE) {
        SdeTestEfxOff(menu);
        return;
    }
    if (SdeTestNoMove(menu)) {
        return;
    }
    SdeTestTblGet(menu);
    if (SdeTestPlayMove(menu) == 0 && SdeTestEfxItemMove(menu) == 0) {
        SdeTestEfxEdit(menu);
    }
    SdeTestTblSet(menu);
}

void SdeTestEfxSet(sdeTestMenu *menu) {
    if (menu->m_EfxChange) {
        SdeEfxSet(menu->m_Core, &menu->m_Efx[menu->m_Core]);
        menu->m_EfxChange = 0;
    }
}

void SdeTestEfxOff(sdeTestMenu *menu) {
    SDE_EFX *efx = &menu->m_Efx[menu->m_Core];

    efx->m_Type = 0;
    SdeEfxSet(menu->m_Core, efx);
}

int SdeTestEfxItemMove(sdeTestMenu *menu) {
    signed char old = menu->m_EfxItem;

    if (menu->m_KeyRep & sdeTestMenu::KEY_UP) {
        menu->m_EfxItem--;
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_DOWN) {
        menu->m_EfxItem++;
    }
    if (menu->m_EfxItem < 0) {
        menu->m_EfxItem = SDE_TEST_EFX_ITEM_MAX - 1;
    }
    if (menu->m_EfxItem >= SDE_TEST_EFX_ITEM_MAX) {
        menu->m_EfxItem = 0;
    }
    return menu->m_EfxItem != old;
}

int SdeTestEfxEdit(sdeTestMenu *menu) {
    signed char core = menu->m_Core;
    SDE_TEST_ITEM *item = &Sde_test_item_efx[core][menu->m_EfxItem];
    short add;
    short val;
    short old;

    if (item->m_Edit == SDE_TEST_ITEM::EDIT_NONE) {
        return 0;
    }
    val = *(short *)item->m_pVal;
    old = val;
    if (menu->m_KeyOn & sdeTestMenu::KEY_R1) {
        add = item->m_StepFast;
    } else {
        add = item->m_Step;
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_LEFT) {
        val -= add;
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_RIGHT) {
        val += add;
    }
    if (val < item->m_Min) {
        val = item->m_Max;
    }
    if (val > item->m_Max) {
        val = item->m_Min;
    }
    if (val != old) {
        *(short *)item->m_pVal = val;
        menu->m_EfxChange = 1;
        menu->m_Efx[core].m_Size = SdeEfxSizeGet(menu->m_Efx[core].m_Type);
        return 1;
    }
    return 0;
}

/* the effects that take a delay */
inline int SdeEfxDelayCheck(unsigned short type) {
    return type == SDE_EFX::TYPE_ECHO || type == SDE_EFX::TYPE_DELAY;
}

void SdeTestEfxDisp(sdeTestMenu *menu) {
    SDE_EFX *efx = &menu->m_Efx[0];
    SDE_TEST_ITEM *item;
    int x = 29;
    int y = 3;

    for (int i = 0; i < SDE_SYSTEM_WORK::CORE_MAX; i++, efx++) {
        int color;
        int color2;
        int top;

        color = menu->m_Core == i ? 13 : 8;
        DebugPrintf(x, y, color, "CORE %d   : %s", i, Sde_test_efx_name[efx->m_Type]);
        color = menu->m_Core == i ? 8 : 15;
        DebugPrintf(x, y + 2, color, "EFX TYPE : %3d", efx->m_Type);
        DebugPrintf(x, y + 3, color, "EFX FLAG : %3d", efx->m_Flag);
        DebugPrintf(x, y + 4, color, "DEPTH L  : %3d", efx->m_DepthL);
        DebugPrintf(x, y + 5, color, "DEPTH R  : %3d", efx->m_DepthR);
        color2 = color;
        if (color == 8 && !SdeEfxDelayCheck(efx->m_Type)) {
            color2 = 15;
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
    int line = menu->m_Core * 12 + 3;
    DebugPrintf(27, item->m_Y + line, 12, ">");
    DebugPrintf(44, item->m_Y + line, 12, "<");
    y = (line + item->m_Y) * 8;
    Sde_test_efx_frame[0][0] = 224;
    Sde_test_efx_frame[0][1] = y;
    Sde_test_efx_frame[1][0] = 352;
    Sde_test_efx_frame[1][1] = y;
    Sde_test_efx_frame[2][0] = 224;
    Sde_test_efx_frame[2][1] = y + 8;
    Sde_test_efx_frame[3][0] = 352;
    Sde_test_efx_frame[3][1] = y + 8;
    DrawRect(Sde_test_efx_frame, 0x80006060, 0);
    y = line * 8;
    Sde_test_efx_frame[0][0] = 212;
    Sde_test_efx_frame[0][1] = y - 4;
    Sde_test_efx_frame[1][0] = 404;
    Sde_test_efx_frame[1][1] = y - 4;
    Sde_test_efx_frame[2][0] = 212;
    Sde_test_efx_frame[2][1] = y + 92;
    Sde_test_efx_frame[3][0] = 404;
    Sde_test_efx_frame[3][1] = y + 92;
    DrawRect(Sde_test_efx_frame, 0x80006000, 0);
}

void SdeTestEfxItemDisp(sdeTestMenu *menu) {
    SDE_EFX *efx = &menu->m_Efx[menu->m_Core];
    SDE_TEST_ITEM *item = &Sde_test_item_efx[menu->m_Core][menu->m_EfxItem];
    int x = 3;
    short val;

    DebugPrintf(x, 15, 13, "-- TABLE PARAMETER --");
    switch (item->m_Edit) {
    case SDE_TEST_ITEM::EDIT_NONE:
    case SDE_TEST_ITEM::EDIT_FLAG:
        DebugPrintf(x, 17, 8, "NO-OPERATION");
        break;
    case SDE_TEST_ITEM::EDIT_VAL:
        val = *(short *)item->m_pVal;
        DebugPrintf(x, 17, 8, "NOW    : %5d(%04XH)", val, val);
        DebugPrintf(x, 19, 8, "MIN    : %5d(%04XH)", item->m_Min, item->m_Min);
        DebugPrintf(x, 20, 8, "MAX    : %5d(%04XH)", item->m_Max, item->m_Max);
        break;
    }
    DebugPrintf(x, 22, 8, "STATUS : ");
    if (menu->m_EfxChange == 0) {
        if (efx->m_Type == 0) {
            DebugPrintf(12, 22, 15, "STOP");
        } else {
            DebugPrintf(12, 22, 12, "EXECUTE");
        }
    } else if (menu->m_Cnt & 0x10) {
        DebugPrintf(12, 22, 13, "NOW CHANGING");
    }
    DebugPrintf(x, 24, 8, "|      : EFX SET");
    DebugPrintf(x, 25, 8, "{      : EFX OFF");
}
