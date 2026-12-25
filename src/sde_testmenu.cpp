#include "sde_testmenu.h"
#include "cAdxTest.h"
#include "cAdx.h"
#include "include_asm.h"
#include <string.h>

cAdxTest *Sde_adx_test = 0;

void SdeTestMenuInit() {
    sdeTestMenu *menu = &Sde_test_menu;

    memset(&Sde_test_menu, 0, sizeof(sdeTestMenu));
    menu->m_End = 1;
    menu->m_Mode = sdeTestMenu::MODE_ISS;
    menu->m_StrPage = 0;
    menu->m_Kind = sdeTestMenu::KIND_ISS;
    menu->field_0x08 = 0;
    strcpy(menu->m_Path[0], "D:/PS2/");
    strcpy(menu->m_Path[1], "D:/PS2/");
    strcpy(menu->m_Path[2], "D:/PS2/");
    menu->m_BlkMax[sdeTestMenu::KIND_ISS] = SDE_ISS_BLK_MAX;
    menu->m_BlkMax[sdeTestMenu::KIND_STR] = SDE_STR_BLK_MAX;
    menu->m_BlkMax[sdeTestMenu::KIND_SSQ] = SDE_SSQ_BLK_MAX;
    for (int i = 0; i < 32; i++) {
        menu->field_0x5c[0][i] = 4;
        menu->field_0x5c[1][i] = 4;
    }
}

void SdeTestMenuSelect(sdeTestMenu *menu) {
    if (menu->m_KeyTrg & (sdeTestMenu::KEY_SELECT | sdeTestMenu::KEY_CIRCLE)) {
        switch (menu->m_Mode) {
        case sdeTestMenu::MODE_ISS:
            menu->m_Kind = sdeTestMenu::KIND_ISS;
            break;
        case sdeTestMenu::MODE_STR:
            menu->m_Kind = sdeTestMenu::KIND_STR;
            break;
        case sdeTestMenu::MODE_SSQ:
            menu->m_Kind = sdeTestMenu::KIND_SSQ;
            break;
        case sdeTestMenu::MODE_EFX:
            SdeTestEfxInit(menu);
            break;
        case sdeTestMenu::MODE_VOL:
            break;
        case sdeTestMenu::MODE_ADX:
            if (Sde_adx_test == 0) {
                Sde_adx_test = new cAdxTest;
                if (Sde_adx_test) {
                    menu->m_End = 0;
                }
            }
            return;
        }
        if (SdeTestBlkSearch(menu, menu->m_BlkNo[menu->m_Kind], 1) >= 0) {
            menu->m_End = 0;
        }
    } else {
        if (menu->m_KeyRep & sdeTestMenu::KEY_UP) {
            menu->m_Mode--;
        }
        if (menu->m_KeyRep & sdeTestMenu::KEY_DOWN) {
            menu->m_Mode++;
        }
        if (menu->m_Mode < 0) {
            menu->m_Mode = sdeTestMenu::MODE_MAX - 1;
        }
        if (menu->m_Mode >= sdeTestMenu::MODE_MAX) {
            menu->m_Mode = 0;
        }
        SdeTestMenuDisp(menu);
    }
}

void SdeTestMenuMain(sdeTestMenu *menu) {
    if (menu->m_KeyTrg & sdeTestMenu::KEY_START) {
        menu->m_End = 1;
        if (Sde_adx_test) {
            delete Sde_adx_test;
            Sde_adx_test = 0;
        }
        return;
    }
    switch (menu->m_Mode) {
    case sdeTestMenu::MODE_ISS:
        SdeTestIss(menu);
        break;
    case sdeTestMenu::MODE_STR:
        SdeTestStr(menu);
        break;
    case sdeTestMenu::MODE_SSQ:
        SdeTestSsq(menu);
        break;
    case sdeTestMenu::MODE_EFX:
        SdeTestEfx(menu);
        break;
    case sdeTestMenu::MODE_VOL:
        SdeTestVol(menu);
        break;
    case sdeTestMenu::MODE_ADX:
        Sde_adx_test->move(menu);
        break;
    }
    if (menu->m_End) {
        if (Sde_adx_test) {
            delete Sde_adx_test;
            Sde_adx_test = 0;
        }
    }
}

signed char Sde_test_menu_line[] = {2, 3, 4, 5, 6, 7, 8, 9, 10};
short Sde_test_menu_frame[][2] = {{160, 130}, {376, 130}, {376, 156}, {160, 156}, {160, 130}};

void SdeTestMenuDisp(sdeTestMenu *menu) {
    short pos[4][2] = {{176, 44}, {360, 44}, {176, 108}, {360, 108}};
    int y;

    DebugPrintf(21, 4, 8, "- SOUND TEST MODE MENU -");
    DebugPrintf(21, 6, 8, "  ISS  - I.S.S. PLAY");
    DebugPrintf(21, 7, 8, "  STR  - STREAM PLAY");
    DebugPrintf(21, 8, 8, "  SSQ  - S.SEQ  PLAY");
    DebugPrintf(21, 9, 8, "  EFX  - EFFECT EDIT");
    DebugPrintf(21, 10, 8, "  VOL  - SYSTEM VOLUME");
    DebugPrintf(21, 11, 8, "  ADX  - ADX PLAY");
    DebugPrintf(21, 17, 8, " ENTER -> } or SELECT");
    DebugPrintf(21, 18, 8, " EXIT  -> START");
    DebugPrintf(21, 21, 8, "RD9 SOUND DRIVER PROGRAM");
    DebugPrintf(31, 22, 8, "%s", "Version 1.100");
    DebugPrintf(21, 24, 8, "LAST UPDATE : %s", "2004/04/22");
    y = Sde_test_menu_line[menu->m_Mode] + 4;
    DebugPrintf(21, y, 12, ">");
    DebugPrintf(45, y, 12, "<");
    DrawLine(160, 28, 376, 28, 0x805C0000, 0);
    DrawLine(160, 42, 376, 42, 0x805C0000, 0);
    y *= 8;
    pos[1][1] = pos[0][1] = y;
    pos[3][1] = pos[2][1] = y + 8;
    DrawRect(pos, 0x80006060, 0);
    DrawLines(Sde_test_menu_frame, 5, 0x80808080, 0);
}

void SdeTestIss(sdeTestMenu *menu) {
    SdeTestSndMove(menu);
    SdeTestInfoDisp(menu);
    SdeTestIssDisp(menu);
}

void SdeTestSndMove(sdeTestMenu *menu) {
    if (SdeTestKindChange(menu)) {
        return;
    }
    if (SdeTestNoMove(menu)) {
        return;
    }
    SdeTestTblGet(menu);
    if (SdeTestPlayMove(menu) == 0 && SdeTestItemMove(menu) == 0) {
        SdeTestItemEdit(menu);
    }
    SdeTestTblSet(menu);
}

int SdeTestKindChange(sdeTestMenu *menu) {
    signed char mode;
    signed char kind;

    if (!(menu->m_KeyTrg & sdeTestMenu::KEY_LSTICK)) {
        return 0;
    }
    mode = menu->m_Mode;
    kind = menu->m_Kind;
    if (mode == sdeTestMenu::MODE_ISS) {
        menu->m_Mode = sdeTestMenu::MODE_SSQ;
        menu->m_Kind = sdeTestMenu::KIND_SSQ;
    } else {
        menu->m_Mode = sdeTestMenu::MODE_ISS;
        menu->m_Kind = sdeTestMenu::KIND_ISS;
    }
    if (SdeTestBlkSearch(menu, menu->m_BlkNo[menu->m_Kind], 1) < 0) {
        menu->m_Mode = mode;
        menu->m_Kind = kind;
        return 0;
    }
    return 1;
}

void SdeTestStr(sdeTestMenu *menu) {
    SdeTestStrMove(menu);
    SdeTestInfoDisp(menu);
    if (menu->m_StrPage == 0) {
        SdeTestStrDisp(menu);
    } else {
        SdeTestStrWorkDisp(menu);
    }
}

void SdeTestStrMove(sdeTestMenu *menu) {
    int ret;

    if (SdeTestNoMove(menu)) {
        return;
    }
    if (menu->m_KeyTrg & sdeTestMenu::KEY_L1) {
        menu->m_StrPage ^= 1;
        return;
    }
    SdeTestTblGet(menu);
    ret = SdeTestPlayMove(menu);
    if (menu->m_StrPage == 0 && ret == 0) {
        if (SdeTestItemMove(menu) == 0) {
            SdeTestItemEdit(menu);
        }
    }
    SdeTestTblSet(menu);
}

void SdeTestSsq(sdeTestMenu *menu) {
    SdeTestSndMove(menu);
    SdeTestInfoDisp(menu);
    SdeTestSsqDisp(menu);
}

SDE_TEST_ITEM Sde_test_item_iss[] = {
    {&Sde_test_menu.m_Iss.m_SmpNo, 0, 0, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 1023, 1, 10},
    {&Sde_test_menu.m_Iss.m_Curve, 0, 1, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, -1, 127, 1, 10},
    {&Sde_test_menu.m_Iss.m_SteVol, 0, 3, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 128, 1, 10},
    {&Sde_test_menu.m_Iss.m_SrdVol, 0, 4, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 128, 1, 10},
    {&Sde_test_menu.m_Iss.m_StePan, 0, 5, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 127, 1, 10},
    {&Sde_test_menu.m_Iss.m_Attr, 0, 6, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_FLAG, 0, 0, 1, 1},
    {&Sde_test_menu.m_Iss.m_Flag, 0, 7, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_FLAG, 0, 0, 1, 1},
    {&Sde_test_menu.m_Iss.m_PitchMin, 0, 9, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, -3072, 3072, 1, 128},
    {&Sde_test_menu.m_Iss.m_PitchMax, 0, 10, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, -3072, 3072, 1, 128},
    {&Sde_test_menu.m_Iss.m_ChNo, 0, 12, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, 0, 47, 1, 10},
    {&Sde_test_menu.m_Iss.m_ChMax, 0, 13, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, 0, 47, 1, 10},
    {&Sde_test_menu.m_Iss.m_Prio, 0, 14, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, 0, 127, 1, 10},
    {&Sde_test_menu.m_Iss.m_Attr, 0, 15, SDE_TEST_ITEM::TYPE_ISS_PRIO, SDE_TEST_ITEM::EDIT_FLAG, 0, 0, 1, 1},
    {&Sde_test_menu.m_Iss.m_SrdDir, 0, 17, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 720, 1, 10},
    {&Sde_test_menu.m_Iss.m_SrdType, 0, 18, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, 0, 3, 1, 1},
    {&Sde_test_menu.m_Iss.m_Free[0], 0, 20, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, -128, 127, 1, 10},
    {&Sde_test_menu.m_Iss.m_Free[1], 0, 21, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, -128, 127, 1, 10},
    {&Sde_test_menu.m_Iss.m_Free[2], 0, 22, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, -128, 127, 1, 10},
    {&Sde_test_menu.m_Iss.m_Free[3], 0, 23, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, -128, 127, 1, 10},
};

SDE_TEST_ITEM Sde_test_item_str[] = {
    {&Sde_test_menu.m_Str.m_StrNo, 0, 0, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_NONE, 0, 0, 1, 1},
    {&Sde_test_menu.m_Str.m_Type, 0, 1, SDE_TEST_ITEM::TYPE_STR_TYPE, SDE_TEST_ITEM::EDIT_FLAG, 0, 0, 1, 1},
    {&Sde_test_menu.m_Str.m_ChNo, 0, 2, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, 0, 47, 1, 10},
    {&Sde_test_menu.m_Str.m_Flag, 0, 3, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_NONE, 0, 0, 1, 1},
    {&Sde_test_menu.m_Str.m_Flag, 0, 4, SDE_TEST_ITEM::TYPE_STR_LOOP, SDE_TEST_ITEM::EDIT_FLAG, 0, 0, 1, 1},
    {&Sde_test_menu.m_Str.m_TrkMax, 0, 5, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_NONE, 0, 0, 1, 1},
    {&Sde_test_menu.m_Str.m_SmpRate, 0, 6, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_NONE, 0, 0, 1, 1},
    {&Sde_test_menu.m_Str.m_SteVol, 0, 8, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 128, 1, 10},
    {&Sde_test_menu.m_Str.m_SrdVol, 0, 9, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 128, 1, 10},
    {&Sde_test_menu.m_Str.m_StePan[0], 0, 10, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 127, 1, 10},
    {&Sde_test_menu.m_Str.m_StePan[1], 0, 11, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 127, 1, 10},
    {&Sde_test_menu.m_Str.m_SrdType, 0, 13, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, 0, 3, 1, 1},
    {&Sde_test_menu.m_Str.m_SrdDir[0], 0, 14, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_NONE, 0, 0, 1, 1},
    {&Sde_test_menu.m_Str.m_SrdDir[1], 0, 15, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_NONE, 0, 0, 1, 1},
    {&Sde_test_menu.m_Str.m_Free[0], 0, 17, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, -128, 127, 1, 10},
    {&Sde_test_menu.m_Str.m_Free[1], 0, 18, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, -128, 127, 1, 10},
    {&Sde_test_menu.m_Str.m_Free[2], 0, 19, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, -128, 127, 1, 10},
    {&Sde_test_menu.m_Str.m_Free[3], 0, 20, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, -128, 127, 1, 10},
};

SDE_TEST_ITEM Sde_test_item_ssq[] = {
    {&Sde_test_menu.m_Ssq.m_SsqNo, 0, 0, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 1023, 1, 10},
    {&Sde_test_menu.m_Ssq.m_Type, 0, 1, SDE_TEST_ITEM::TYPE_SSQ_TYPE, SDE_TEST_ITEM::EDIT_FLAG, 0, 0, 1, 1},
    {&Sde_test_menu.m_Ssq.m_WorkNo, 0, 2, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, 0, 7, 1, 1},
    {&Sde_test_menu.m_Ssq.m_SteVol, 0, 4, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 128, 1, 10},
    {&Sde_test_menu.m_Ssq.m_StePan, 0, 5, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 127, 1, 10},
    {&Sde_test_menu.m_Ssq.m_ChNo, 0, 7, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, 0, 47, 1, 10},
    {&Sde_test_menu.m_Ssq.m_Prio, 0, 8, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, 0, 127, 1, 10},
    {&Sde_test_menu.m_Ssq.m_Attr, 0, 9, SDE_TEST_ITEM::TYPE_SSQ_PRIO, SDE_TEST_ITEM::EDIT_FLAG, 0, 0, 1, 1},
    {&Sde_test_menu.m_Ssq.m_Attr, 0, 10, SDE_TEST_ITEM::TYPE_SSQ_PAN, SDE_TEST_ITEM::EDIT_FLAG, 0, 0, 1, 1},
    {&Sde_test_menu.m_Ssq.m_Flag, 0, 11, SDE_TEST_ITEM::TYPE_SSQ_EFX, SDE_TEST_ITEM::EDIT_FLAG, 0, 0, 1, 1},
    {&Sde_test_menu.m_Ssq.m_Curve, 0, 12, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, -1, 127, 1, 10},
    {&Sde_test_menu.m_Ssq.m_Free[0], 0, 14, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, -128, 127, 1, 10},
    {&Sde_test_menu.m_Ssq.m_Free[1], 0, 15, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, -128, 127, 1, 10},
    {&Sde_test_menu.m_Ssq.m_Free[2], 0, 16, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, -128, 127, 1, 10},
    {&Sde_test_menu.m_Ssq.m_Free[3], 0, 17, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, -128, 127, 1, 10},
};

const char *Sde_test_srd_type_iss[] = {"   OFF", "DIRECT", "UPDATE", "  ONCE"};
const char *Sde_test_srd_type_str[] = {"   OFF", "DIRECT", "UPDATE", "  ONCE"};

void SdeTestIssDisp(sdeTestMenu *menu) {
    SDE_ISS_TBL *tbl = &menu->m_Iss;
    int x = 27;

    if (tbl->m_Attr & SDE_ISS_TBL::ATTR_DUMMY) {
        DebugPrintf(x, 3, 13, "--------------");
        DebugPrintf(x, 4, 13, "- DUMMY DATA -");
        DebugPrintf(x, 5, 13, "--------------");
        return;
    }
    DebugPrintf(x, 3, 8, "SMP_NO    :  %5d", tbl->m_SmpNo);
    if (tbl->m_Curve == -1) {
        DebugPrintf(x, 4, 8, "TBL_IDX   :    FIX");
    } else {
        DebugPrintf(x, 4, 8, "TBL_IDX   :  %5d", tbl->m_Curve);
    }
    if (tbl->m_LongNo != SDE_ISS_TBL::LONG_NONE) {
        SDE_LONG_HED *hed = Sde_long_hed[tbl->m_BlkNo];
        SDE_LONG_TBL *lng;
        int ste;
        int srd;

        if (hed == 0) {
            return;
        }
        lng = &hed->m_pTbl[tbl->m_LongNo];
        ste = lng->m_Vol * tbl->m_SteVol / 127;
        srd = lng->m_SrdVol * tbl->m_SrdVol / 127;
        DebugPrintf(x, 6, 8, "STE_VOL   :  %5d(%4d)", tbl->m_SteVol, deciBelTbl[ste]);
        DebugPrintf(x, 7, 8, "SRD_VOL   :  %5d(%4d)", tbl->m_SrdVol, deciBelTbl[srd]);
    } else {
        DebugPrintf(x, 6, 8, "STE_VOL   :  %5d", tbl->m_SteVol);
        DebugPrintf(x, 7, 8, "SRD_VOL   :  %5d", tbl->m_SrdVol);
    }
    DebugPrintf(x, 8, 8, "STE_PAN   :  %5d", tbl->m_StePan);
    if (tbl->m_Attr & SDE_ISS_TBL::ATTR_NO_SRD) {
        DebugPrintf(x, 9, 8, "PAN_FLAG  :    FIX");
    } else {
        DebugPrintf(x, 9, 8, "PAN_FLAG  :   SOFT");
    }
    if (tbl->m_Flag & SDE_ISS_TBL::FLAG_EFX) {
        DebugPrintf(x, 10, 8, "EFX_FLAG  :     ON");
    } else {
        DebugPrintf(x, 10, 8, "EFX_FLAG  :    OFF");
    }
    DebugPrintf(x, 12, 8, "RND_PCH_L :  %5d", tbl->m_PitchMin);
    DebugPrintf(x, 13, 8, "RND_PCH_H :  %5d", tbl->m_PitchMax);
    DebugPrintf(x, 15, 8, "CH_NO     :  %5d", tbl->m_ChNo);
    DebugPrintf(x, 16, 8, "POLY      :  %5d", tbl->m_ChMax);
    DebugPrintf(x, 17, 8, "PRIO_NO   :  %5d", tbl->m_Prio);
    if (tbl->m_Attr & SDE_ISS_TBL::ATTR_PRIO_F) {
        DebugPrintf(x, 18, 8, "PRIO_MODE :      F");
    } else {
        DebugPrintf(x, 18, 8, "PRIO_MODE :      B");
    }
    DebugPrintf(x, 20, 8, "SRD_DIR   :  %5d", tbl->m_SrdDir);
    DebugPrintf(x, 21, 8, "SRD_TYPE  : %s", Sde_test_srd_type_iss[tbl->m_SrdType]);
    DebugPrintf(x, 23, 8, "FREE[0]   :  %5d", tbl->m_Free[0]);
    DebugPrintf(x, 24, 8, "FREE[1]   :  %5d", tbl->m_Free[1]);
    DebugPrintf(x, 25, 8, "FREE[2]   :  %5d", tbl->m_Free[2]);
    DebugPrintf(x, 26, 8, "FREE[3]   :  %5d", tbl->m_Free[3]);
    SdeTestCursorDisp(menu);
    SdeTestItemDisp(menu);
}

void SdeTestStrDisp(sdeTestMenu *menu) {
    SDE_STR_TBL *tbl = &menu->m_Str;
    int x = 27;

    if (tbl->m_Attr & SDE_STR_TBL::ATTR_DUMMY) {
        DebugPrintf(x, 3, 13, "--------------");
        DebugPrintf(x, 4, 13, "- DUMMY DATA -");
        DebugPrintf(x, 5, 13, "--------------");
        return;
    }
    DebugPrintf(x, 3, 8, "STR_NO    :  %5d", tbl->m_StrNo);
    if (tbl->m_Type & SDE_STR_TBL::TYPE_BGM) {
        DebugPrintf(x, 4, 8, "STR_TYPE  :    BGM");
    } else {
        DebugPrintf(x, 4, 8, "STR_TYPE  :     SE");
    }
    DebugPrintf(x, 5, 8, "CH_NO     :  %5d", tbl->m_ChNo);
    if (tbl->m_Flag & SDE_STR_TBL::FLAG_LOOP) {
        DebugPrintf(x, 6, 8, "LOOP      :     ON");
    } else {
        DebugPrintf(x, 6, 8, "LOOP      :    OFF");
    }
    if (tbl->m_Flag & SDE_STR_TBL::FLAG_EFX) {
        DebugPrintf(x, 7, 8, "EFX_FLAG  :     ON");
    } else {
        DebugPrintf(x, 7, 8, "EFX_FLAG  :    OFF");
    }
    DebugPrintf(x, 8, 8, "TRK_MAX   :  %5d", tbl->m_TrkMax);
    DebugPrintf(x, 9, 8, "SMP_RATE  :  %5d", tbl->m_SmpRate);
    DebugPrintf(x, 11, 8, "STE_VOL   :  %5d", tbl->m_SteVol);
    DebugPrintf(x, 12, 8, "SRD_VOL   :  %5d", tbl->m_SrdVol);
    DebugPrintf(x, 13, 8, "STE_PAN_L :  %5d", tbl->m_StePan[0]);
    DebugPrintf(x, 14, 8, "STE_PAN_R :  %5d", tbl->m_StePan[1]);
    DebugPrintf(x, 16, 8, "SRD_TYPE  : %s", Sde_test_srd_type_str[tbl->m_SrdType]);
    DebugPrintf(x, 17, 8, "SRD_DIR_L :  %5d", tbl->m_SrdDir[0]);
    DebugPrintf(x, 18, 8, "SRD_DIR_R :  %5d", tbl->m_SrdDir[1]);
    DebugPrintf(x, 20, 8, "FREE[0]   :  %5d", tbl->m_Free[0]);
    DebugPrintf(x, 21, 8, "FREE[1]   :  %5d", tbl->m_Free[1]);
    DebugPrintf(x, 22, 8, "FREE[2]   :  %5d", tbl->m_Free[2]);
    DebugPrintf(x, 23, 8, "FREE[3]   :  %5d", tbl->m_Free[3]);
    SdeTestCursorDisp(menu);
    SdeTestItemDisp(menu);
}

void SdeTestSsqDisp(sdeTestMenu *menu) {
    SDE_SSQ_TBL *tbl = &menu->m_Ssq;
    int x = 27;

    if (tbl->m_Attr & SDE_SSQ_TBL::ATTR_DUMMY) {
        DebugPrintf(x, 3, 13, "--------------");
        DebugPrintf(x, 4, 13, "- DUMMY DATA -");
        DebugPrintf(x, 5, 13, "--------------");
        return;
    }
    DebugPrintf(x, 3, 8, "SSQ_NO    :  %5d", tbl->m_SsqNo);
    if (tbl->m_Type & SDE_SSQ_TBL::TYPE_BGM) {
        DebugPrintf(x, 4, 8, "SSQ_TYPE  :    BGM");
    } else {
        DebugPrintf(x, 4, 8, "SSQ_TYPE  :     SE");
    }
    DebugPrintf(x, 5, 8, "PL_ID     :  %5d", tbl->m_WorkNo);
    DebugPrintf(x, 7, 8, "STE_VOL   :  %5d", tbl->m_SteVol);
    DebugPrintf(x, 8, 8, "STE_PAN   :  %5d", tbl->m_StePan);
    DebugPrintf(x, 10, 8, "CH_NO     :");
    if (tbl->m_ChNo > SDE_VOICE_HARD - SDE_SSQ_WORK::NOTE_MAX) {
        DebugPrintf(x + 13, 10, 10, "%5d", tbl->m_ChNo);
    } else {
        DebugPrintf(x + 13, 10, 8, "%5d", tbl->m_ChNo);
    }
    DebugPrintf(x, 11, 8, "PRIO_NO   :  %5d", tbl->m_Prio);
    if (tbl->m_Attr & SDE_SSQ_TBL::ATTR_PRIO_F) {
        DebugPrintf(x, 12, 8, "PRIO_MODE :      F");
    } else {
        DebugPrintf(x, 12, 8, "PRIO_MODE :      B");
    }
    if (tbl->m_Attr & SDE_SSQ_TBL::ATTR_PAN_SSQ) {
        DebugPrintf(x, 13, 8, "PAN_FLAG  :    SSQ");
    } else {
        DebugPrintf(x, 13, 8, "PAN_FLAG  :   SOFT");
    }
    if (tbl->m_Flag & SDE_SSQ_TBL::FLAG_EFX) {
        DebugPrintf(x, 14, 8, "EFX_FLAG  :     ON");
    } else {
        DebugPrintf(x, 14, 8, "EFX_FLAG  :    OFF");
    }
    if (tbl->m_Curve == -1) {
        DebugPrintf(x, 15, 8, "TBL_IDX   :    FIX");
    } else {
        DebugPrintf(x, 15, 8, "TBL_IDX   :  %5d", tbl->m_Curve);
    }
    DebugPrintf(x, 17, 8, "FREE[0]   :  %5d", tbl->m_Free[0]);
    DebugPrintf(x, 18, 8, "FREE[1]   :  %5d", tbl->m_Free[1]);
    DebugPrintf(x, 19, 8, "FREE[2]   :  %5d", tbl->m_Free[2]);
    DebugPrintf(x, 20, 8, "FREE[3]   :  %5d", tbl->m_Free[3]);
    SdeTestCursorDisp(menu);
    SdeTestItemDisp(menu);
}

void SdeTestCursorDisp(sdeTestMenu *menu) {
    int y = 3;

    switch (menu->m_Kind) {
    case sdeTestMenu::KIND_ISS:
        y = Sde_test_item_iss[menu->m_Item].m_Y + 3;
        break;
    case sdeTestMenu::KIND_STR:
        y = Sde_test_item_str[menu->m_Item].m_Y + 3;
        break;
    case sdeTestMenu::KIND_SSQ:
        y = Sde_test_item_ssq[menu->m_Item].m_Y + 3;
        break;
    }
    DebugPrintf(25, y, 12, ">");
    DebugPrintf(46, y, 12, "<");
}

INCLUDE_ASM(SdeTestItemDisp);

void SdeTestStrWorkDisp(sdeTestMenu *menu) {
    SDE_STR_WORK *work = &Sde_str_work[0];
    SDE_STR_STAT *stat = &Sde_str_stat[0];

    DebugPrintf(25, 3, 8, "EE  - BE/RNO  : %04XH / %d", work->m_BeFlag, work->m_State);
    DebugPrintf(25, 4, 8, "IOP - BE/RNO  : %04XH / %d", stat->m_Stat, stat->m_State);
    DebugPrintf(25, 6, 8, "PCM FILE OFST : %08XH", stat->m_Ofst);
    DebugPrintf(25, 7, 8, "LOOP TOP ADRS : %08XH", stat->m_LoopTop);
    DebugPrintf(25, 8, 8, "LOOP END ADRS : %08XH", stat->m_LoopEnd);
    DebugPrintf(25, 10, 8, "READ TOP ADRS : %08XH", stat->m_ReadTop);
    DebugPrintf(25, 11, 8, "TRNS TOP ADRS : %08XH", stat->m_TrnsTop);
    DebugPrintf(25, 12, 8, "PLAY TOP ADRS : %08XH", stat->m_PlayTop);
    DebugPrintf(25, 13, 8, "PLAY TTL ADRS : %08XH", stat->m_PlayTtl);
    DebugPrintf(25, 14, 8, "PLAY SPU ADRS : %08XH", stat->m_PlaySpu);
    DebugPrintf(25, 16, 8, "PLAY NOW/OLD  : %2d / %2d", stat->m_PlayNow, stat->m_PlayOld);
    DebugPrintf(25, 17, 8, "DVD  BUSY/CMP : %02X / %2d", stat->m_DvdBusy, stat->m_DvdCmp);
    DebugPrintf(25, 18, 8, "DMA  BUSY/CMP : %02X / %2d", stat->m_DmaBusy, stat->m_DmaCmp);
    DebugPrintf(25, 20, 8, "IOP MAX/ENB   : %2d / %2d", stat->m_IopMax, stat->m_IopEnb);
    DebugPrintf(25, 21, 8, "SPU MAX/ENB   : %2d / %2d", stat->m_SpuMax, stat->m_SpuEnb);
    DebugPrintf(25, 23, 8, "IOP DVD/DMA   : %2d / %2d", stat->m_IopDvd, stat->m_IopDma);
    DebugPrintf(25, 24, 8, "SPU DMA       : %2d", stat->m_SpuDma);
    DebugPrintf(3, 16, 8, "FADE VOL : %04XH", work->m_Fade[0].m_Vol);
    DebugPrintf(3, 17, 8, "FADE END : %04XH", work->m_Fade[0].m_End);
    DebugPrintf(3, 18, 8, "FADE SPD : %04XH", work->m_Fade[0].m_Spd);
    DebugPrintf(3, 19, 8, "FADE_BIT : %04XH", work->m_FadeBit);
    DebugPrintf(3, 21, 8, "STE  VOL : %04XH", work->m_SteVol);
    DebugPrintf(3, 22, 8, "PLSTEVOL : %04XH", work->m_OutSteVol[0]);
    DebugPrintf(3, 24, 8, "FUNC_BIT : %04XH", stat->m_FuncBit);
}

int SdeTestNoMove(sdeTestMenu *menu) {
    if (SdeTestReqNoMove(menu)) {
        return 1;
    }
    return SdeTestBlkNoMove(menu);
}

int SdeTestReqNoMove(sdeTestMenu *menu) {
    short max = 0;
    short blk = menu->m_BlkNo[menu->m_Kind];
    short req;
    short old;
    int add;

    switch (menu->m_Kind) {
    case sdeTestMenu::KIND_ISS:
        max = Sde_iss_hed[blk].m_TblMax;
        break;
    case sdeTestMenu::KIND_STR:
        max = Sde_str_hed[blk].m_TblMax;
        break;
    case sdeTestMenu::KIND_SSQ:
        max = Sde_ssq_hed[blk].m_TblMax;
        break;
    }
    req = menu->m_ReqNo[menu->m_Kind];
    old = req;
    add = (menu->m_KeyOn & sdeTestMenu::KEY_R1) ? 10 : 1;
    if (menu->m_KeyRep & (sdeTestMenu::KEY_ANALOG_LEFT | sdeTestMenu::KEY_L2)) {
        req -= add;
    }
    if (menu->m_KeyRep & (sdeTestMenu::KEY_ANALOG_RIGHT | sdeTestMenu::KEY_R2)) {
        req += add;
    }
    if (req < 0) {
        req = max - 1;
    }
    if (req >= max) {
        req = 0;
    }
    if (req != old) {
        menu->m_ReqNo[menu->m_Kind] = req;
        return 1;
    }
    return 0;
}

int SdeTestBlkNoMove(sdeTestMenu *menu) {
    short blk = menu->m_BlkNo[menu->m_Kind];
    short old = blk;

    if (menu->m_KeyTrg & sdeTestMenu::KEY_LSTICK_LEFT) {
        blk = SdeTestBlkSearch(menu, blk - 1, -1);
    }
    if (menu->m_KeyTrg & sdeTestMenu::KEY_LSTICK_RIGHT) {
        blk = SdeTestBlkSearch(menu, old + 1, 1);
    }
    if (blk != old) {
        menu->m_BlkNo[menu->m_Kind] = blk;
        menu->m_ReqNo[menu->m_Kind] = 0;
        return 1;
    }
    return 0;
}

INCLUDE_ASM(SdeTestBlkSearch);

void SdeTestTblGet(sdeTestMenu *menu) {
    short blk = menu->m_BlkNo[menu->m_Kind];
    short req = menu->m_ReqNo[menu->m_Kind];

    switch (menu->m_Kind) {
    case sdeTestMenu::KIND_ISS:
        SdeIssTblGet(blk, req, &menu->m_Iss);
        break;
    case sdeTestMenu::KIND_STR:
        SdeStrTblGet(blk, req, &menu->m_Str);
        break;
    case sdeTestMenu::KIND_SSQ:
        SdeSsqTblGet(blk, req, &menu->m_Ssq);
        break;
    }
    menu->m_Item = menu->m_ItemSave[menu->m_Kind];
}

INCLUDE_ASM(SdeTestTblSet);

int SdeTestPlayMove(sdeTestMenu *menu) {
    if (menu->m_KeyTrg & sdeTestMenu::KEY_CROSS) {
        switch (menu->m_Kind) {
        case sdeTestMenu::KIND_ISS:
            SdeIssStop(0, -1);
            break;
        case sdeTestMenu::KIND_STR:
            SdeStrFadeSet(SDE_STR_ALL, 0, -1, 0xF);
            break;
        case sdeTestMenu::KIND_SSQ:
            SdeSsqFadeSet(0, 0, -1);
            break;
        }
        return 1;
    }
    if (menu->m_KeyTrg & sdeTestMenu::KEY_CIRCLE) {
        switch (menu->m_Kind) {
        case sdeTestMenu::KIND_ISS:
            menu->m_SndId = SdeIssPlay(&menu->m_Iss, 0);
            break;
        case sdeTestMenu::KIND_STR:
            SdeTestStrPlay(menu);
            break;
        case sdeTestMenu::KIND_SSQ:
            SdeTestSsqPlay(menu);
            break;
        }
        return 1;
    }
    return 0;
}

void SdeTestStrPlay(sdeTestMenu *menu) {
    SDE_STR_TBL *tbl = &menu->m_Str;

    if (SdeStrStatGet(0)) {
        return;
    }
    if (tbl->m_TrkMax == 2 && tbl->m_ChNo == SDE_VOICE_HARD - 1) {
        return;
    }
    menu->m_SndId = SdeStrPlay(0, tbl);
    if (menu->m_SndId) {
        SdeStrStop(0);
    }
}

void SdeTestSsqPlay(sdeTestMenu *menu) {
    SDE_SSQ_TBL *tbl = &menu->m_Ssq;

    if (tbl->m_ChNo <= SDE_VOICE_HARD - SDE_SSQ_WORK::NOTE_MAX) {
        menu->m_SndId = SdeSsqPlay(tbl);
    }
}

signed char Sde_test_item_max[] = {19, 18, 15};

int SdeTestItemMove(sdeTestMenu *menu) {
    signed char max = Sde_test_item_max[menu->m_Kind];
    signed char old = menu->m_Item;

    if (menu->m_KeyOn & sdeTestMenu::KEY_SQUARE) {
        return 0;
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_UP) {
        menu->m_Item--;
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_DOWN) {
        menu->m_Item++;
    }
    if (menu->m_Item < 0) {
        menu->m_Item = max - 1;
    }
    if (menu->m_Item >= max) {
        menu->m_Item = 0;
    }
    return menu->m_Item != old;
}

void (*Sde_test_edit[])(sdeTestMenu *, SDE_TEST_ITEM *) = {SdeTestEditNone, SdeTestEditVal, SdeTestEditFlag};

int SdeTestItemEdit(sdeTestMenu *menu) {
    SDE_TEST_ITEM *item = 0;
    int ret;

    switch (menu->m_Kind) {
    case sdeTestMenu::KIND_ISS:
        item = &Sde_test_item_iss[menu->m_Item];
        break;
    case sdeTestMenu::KIND_STR:
        item = &Sde_test_item_str[menu->m_Item];
        break;
    case sdeTestMenu::KIND_SSQ:
        item = &Sde_test_item_ssq[menu->m_Item];
        break;
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_ARROW) {
        Sde_test_edit[item->m_Edit](menu, item);
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

void SdeTestEditNone(sdeTestMenu *menu, SDE_TEST_ITEM *item) {
}

void SdeTestEditVal(sdeTestMenu *menu, SDE_TEST_ITEM *item) {
    if (item->m_Type == SDE_TEST_ITEM::TYPE_CHAR) {
        *(signed char *)item->m_pVal = SdeTestValCalc(menu, item, *(signed char *)item->m_pVal);
    }
    if (item->m_Type == SDE_TEST_ITEM::TYPE_SHORT) {
        *(short *)item->m_pVal = SdeTestValCalc(menu, item, *(short *)item->m_pVal);
    }
    switch (menu->m_Kind) {
    case sdeTestMenu::KIND_ISS:
        SdeTestIssAdjust(menu, item);
        break;
    case sdeTestMenu::KIND_STR:
        SdeTestStrAdjust(menu, item);
        break;
    case sdeTestMenu::KIND_SSQ:
        SdeTestSsqAdjust(menu, item);
        break;
    }
}

short SdeTestValCalc(sdeTestMenu *menu, SDE_TEST_ITEM *item, short val) {
    short add;

    if (menu->m_KeyOn & sdeTestMenu::KEY_R1) {
        add = item->m_StepFast;
    } else {
        add = item->m_Step;
    }
    if (menu->m_KeyOn & sdeTestMenu::KEY_SQUARE) {
        if (menu->m_KeyTrg & sdeTestMenu::KEY_LEFT) {
            val = item->m_Min;
        }
        if (menu->m_KeyTrg & sdeTestMenu::KEY_RIGHT) {
            val = item->m_Max;
        }
        if (menu->m_KeyTrg & sdeTestMenu::KEY_UP) {
            val = 0;
        }
        if (menu->m_KeyTrg & sdeTestMenu::KEY_DOWN) {
            val = 0;
        }
    } else {
        if (menu->m_KeyRep & sdeTestMenu::KEY_LEFT) {
            val -= add;
        }
        if (menu->m_KeyRep & sdeTestMenu::KEY_RIGHT) {
            val += add;
        }
    }
    if (val < item->m_Min) {
        val = item->m_Max;
    }
    if (val > item->m_Max) {
        val = item->m_Min;
    }
    return val;
}

void SdeTestIssAdjust(sdeTestMenu *menu, SDE_TEST_ITEM *item) {
    SDE_ISS_TBL *tbl = &menu->m_Iss;

    switch (menu->m_Item) {
    case SDE_TEST_ISS_CURVE:
        if (tbl->m_Curve == -1) {
            tbl->m_Attr |= SDE_ISS_TBL::ATTR_NO_DIST;
        } else {
            tbl->m_Attr &= ~SDE_ISS_TBL::ATTR_NO_DIST;
        }
        break;
    case SDE_TEST_ISS_PITCH_MIN:
        if (tbl->m_PitchMin > tbl->m_PitchMax) {
            tbl->m_PitchMax = tbl->m_PitchMin;
        }
        break;
    case SDE_TEST_ISS_PITCH_MAX:
        if (tbl->m_PitchMax < tbl->m_PitchMin) {
            tbl->m_PitchMin = tbl->m_PitchMax;
        }
        break;
    case SDE_TEST_ISS_CH_NO:
        if (tbl->m_ChNo + tbl->m_ChMax >= SDE_VOICE_HARD) {
            tbl->m_ChMax = SDE_VOICE_HARD - 1 - tbl->m_ChNo;
        }
    case SDE_TEST_ISS_CH_MAX:
        if (tbl->m_ChNo + tbl->m_ChMax >= SDE_VOICE_HARD) {
            tbl->m_ChNo = SDE_VOICE_HARD - 1 - tbl->m_ChMax;
        }
        break;
    }
}

void SdeTestStrAdjust(sdeTestMenu *menu, SDE_TEST_ITEM *item) {
    SDE_STR_TBL *tbl = &menu->m_Str;

    switch (menu->m_Item) {
    case SDE_TEST_STR_STE_VOL:
        if (SdeStrStatGet(0) & SDE_STR_STAT_END) {
            tbl->m_SetFlag = 1;
            SdeStrParamSet(0, tbl);
        }
        break;
    }
}

void SdeTestSsqAdjust(sdeTestMenu *menu, SDE_TEST_ITEM *item) {
    SDE_SSQ_TBL *tbl = &menu->m_Ssq;

    switch (menu->m_Item) {
    case SDE_TEST_SSQ_STE_VOL:
        if (menu->m_SndId && SdeSsqStatGet(menu->m_SndId)) {
            tbl->m_SetFlag = 1;
            SdeSsqParamSet(menu->m_SndId, tbl);
        }
        break;
    case SDE_TEST_SSQ_CURVE:
        if (tbl->m_Curve == -1) {
            tbl->m_Attr |= SDE_ISS_TBL::ATTR_NO_DIST;
        } else {
            tbl->m_Attr &= ~SDE_ISS_TBL::ATTR_NO_DIST;
        }
        break;
    }
}

void SdeTestEditFlag(sdeTestMenu *menu, SDE_TEST_ITEM *item) {
    unsigned short flag;

    if (menu->m_KeyRep & (sdeTestMenu::KEY_LEFT | sdeTestMenu::KEY_RIGHT)) {
        flag = *(unsigned short *)item->m_pVal;
        switch (item->m_Type) {
        case SDE_TEST_ITEM::TYPE_ISS_PRIO:
            if (flag & 0x10) {
                flag &= ~0x10;
                flag |= 0x20;
            } else {
                flag &= ~0x20;
                flag |= 0x10;
            }
            break;
        case SDE_TEST_ITEM::TYPE_STR_TYPE:
            if (flag & 1) {
                flag &= ~1;
                flag |= 2;
            } else {
                flag &= ~2;
                flag |= 1;
            }
            break;
        case SDE_TEST_ITEM::TYPE_SSQ_TYPE:
            if (flag & 1) {
                flag &= ~1;
                flag |= 2;
            } else {
                flag &= ~2;
                flag |= 1;
            }
            break;
        case SDE_TEST_ITEM::TYPE_SSQ_PRIO:
            if (flag & 0x10) {
                flag &= ~0x10;
                flag |= 0x20;
            } else {
                flag &= ~0x20;
                flag |= 0x10;
            }
            break;
        case SDE_TEST_ITEM::TYPE_CHAR:
        case SDE_TEST_ITEM::TYPE_SSQ_PAN:
            flag ^= 2;
            break;
        case SDE_TEST_ITEM::TYPE_SHORT:
        case SDE_TEST_ITEM::TYPE_STR_LOOP:
        case SDE_TEST_ITEM::TYPE_SSQ_EFX:
            flag ^= 1;
            break;
        }
        *(unsigned short *)item->m_pVal = flag;
    }
}

SDE_TEST_ITEM Sde_test_item_vol[] = {
    {&Sde_test_menu.m_Vol.m_MasterBgm, 0, 2, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 127, 1, 10},
    {&Sde_test_menu.m_Vol.m_MasterSe, 0, 3, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 127, 1, 10},
    {&Sde_test_menu.m_Vol.m_AdjIssSe, 0, 5, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 127, 1, 10},
    {&Sde_test_menu.m_Vol.m_AdjStrBgm, 0, 7, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 127, 1, 10},
    {&Sde_test_menu.m_Vol.m_AdjStrSe, 0, 8, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 127, 1, 10},
    {&Sde_test_menu.m_Vol.m_AdjSsqBgm, 0, 10, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 127, 1, 10},
    {&Sde_test_menu.m_Vol.m_AdjSsqSe, 0, 11, SDE_TEST_ITEM::TYPE_SHORT, SDE_TEST_ITEM::EDIT_VAL, 0, 127, 1, 10},
};

void SdeTestVol(sdeTestMenu *menu) {
    SdeTestVolMove(menu);
    SdeTestInfoDisp(menu);
    SdeTestVolDisp(menu);
}

void SdeTestVolMove(sdeTestMenu *menu) {
    if (SdeTestNoMove(menu)) {
        return;
    }
    SdeTestTblGet(menu);
    if (SdeTestPlayMove(menu) == 0 && SdeTestVolItemMove(menu) == 0) {
        SdeTestVolEdit(menu);
    }
    SdeTestTblSet(menu);
}

int SdeTestVolItemMove(sdeTestMenu *menu) {
    signed char old = menu->m_VolItem;

    if (menu->m_KeyOn & sdeTestMenu::KEY_SQUARE) {
        return 0;
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_UP) {
        menu->m_VolItem--;
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_DOWN) {
        menu->m_VolItem++;
    }
    if (menu->m_VolItem < 0) {
        menu->m_VolItem = sdeTestMenu::VOL_ITEM_MAX - 1;
    }
    if (menu->m_VolItem >= sdeTestMenu::VOL_ITEM_MAX) {
        menu->m_VolItem = 0;
    }
    return menu->m_VolItem != old;
}

int SdeTestVolEdit(sdeTestMenu *menu) {
    SDE_TEST_ITEM *item = &Sde_test_item_vol[menu->m_VolItem];
    short add;
    short val;
    short old;

    SdeSystemVolGet(&menu->m_Vol);
    val = *(short *)item->m_pVal;
    old = val;
    if (menu->m_KeyOn & sdeTestMenu::KEY_R1) {
        add = item->m_StepFast;
    } else {
        add = item->m_Step;
    }
    if (menu->m_KeyOn & sdeTestMenu::KEY_SQUARE) {
        if (menu->m_KeyTrg & sdeTestMenu::KEY_LEFT) {
            val = item->m_Min;
        }
        if (menu->m_KeyTrg & sdeTestMenu::KEY_RIGHT) {
            val = item->m_Max;
        }
        if (menu->m_KeyTrg & sdeTestMenu::KEY_UP) {
            val = 0;
        }
        if (menu->m_KeyTrg & sdeTestMenu::KEY_DOWN) {
            val = 0;
        }
    } else {
        if (menu->m_KeyRep & sdeTestMenu::KEY_LEFT) {
            val -= add;
        }
        if (menu->m_KeyRep & sdeTestMenu::KEY_RIGHT) {
            val += add;
        }
    }
    if (val < item->m_Min) {
        val = item->m_Max;
    }
    if (val > item->m_Max) {
        val = item->m_Min;
    }
    if (val != old) {
        *(short *)item->m_pVal = val;
        SdeSystemVolSet(&menu->m_Vol);
        SdePlayVolReset(SDE_KIND_ISS | SDE_KIND_STR | SDE_KIND_SSQ);
        return 1;
    }
    return 0;
}

INCLUDE_ASM(SdeTestVolDisp);

const char *Sde_test_kind_name[] = {"I.S.S.", "STREAM", "S.SEQ "};
void (*Sde_test_stat_disp[])(sdeTestMenu *) = {SdeTestIssStatDisp, SdeTestStrStatDisp, SdeTestSsqStatDisp};

INCLUDE_ASM(SdeTestInfoDisp);

void SdeTestIssStatDisp(sdeTestMenu *menu) {
    int stat;

    DebugPrintf(3, 4, 8, "STATUS :");
    if (menu->m_SndId == 0 || (stat = SdeIssStatGet(menu->m_SndId)) == 0) {
        DebugPrintf(12, 4, 15, "STOP");
        return;
    }
    if (stat & SDE_ISS_STAT_REQ) {
        DebugPrintf(12, 4, 13, "STAND-BY");
    }
    if (stat & SDE_ISS_STAT_PLAY) {
        DebugPrintf(12, 4, 12, "PLAY");
    }
}

void SdeTestStrStatDisp(sdeTestMenu *menu) {
    int stat;

    DebugPrintf(3, 4, 8, "STATUS :");
    stat = SdeStrStatGet(0);
    if (stat == 0) {
        DebugPrintf(12, 4, 15, "STOP");
        return;
    }
    if (stat & SDE_STR_STAT_REQ) {
        DebugPrintf(12, 4, 13, "STAND-BY");
    }
    if (stat & SDE_STR_STAT_USE) {
        DebugPrintf(12, 4, 8, "MV");
    }
    if (stat & SDE_STR_STAT_PLAY) {
        DebugPrintf(15, 4, 8, "RD");
    }
    if (stat & SDE_STR_STAT_END) {
        DebugPrintf(18, 4, 12, "PL");
    }
    if (stat & SDE_STR_STAT_FADE) {
        DebugPrintf(21, 4, 13, "FD");
    }
    if (stat & SDE_STR_STAT_ERROR) {
        DebugPrintf(24, 4, 10, "ER");
    }
}

void SdeTestSsqStatDisp(sdeTestMenu *menu) {
    int stat;

    DebugPrintf(3, 4, 8, "STATUS :");
    stat = SdeSsqStatGet(menu->m_SndId);
    if (stat == 0) {
        DebugPrintf(12, 4, 15, "STOP");
        return;
    }
    if (stat & SDE_SSQ_STAT_REQ) {
        DebugPrintf(12, 4, 13, "STAND-BY");
    }
    if (stat & SDE_SSQ_STAT_PLAY) {
        DebugPrintf(12, 4, 12, "PLAY");
    }
    if (stat & SDE_SSQ_STAT_FADE) {
        DebugPrintf(16, 4, 13, "FADE");
    }
}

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

INCLUDE_ASM(SdeTestEfxDisp);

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
