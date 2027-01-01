#include "sde_testmenu.h"
#include "sde_work.h"
#include "cAdx.h"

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
    {&Sde_test_menu.m_Iss.m_Free[3], 0, 23, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, -128, 127, 1, 10}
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
    {&Sde_test_menu.m_Str.m_Free[3], 0, 20, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, -128, 127, 1, 10}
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
    {&Sde_test_menu.m_Ssq.m_Free[3], 0, 17, SDE_TEST_ITEM::TYPE_CHAR, SDE_TEST_ITEM::EDIT_VAL, -128, 127, 1, 10}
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

void SdeTestItemDisp(sdeTestMenu *menu) {
    SDE_TEST_ITEM *item = 0;
    short val16 = 0;
    signed char val8 = 0;
    int x = 3;
    int y = 15;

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
    DebugPrintf(x, y, 13, "-- TABLE PARAMETER --");
    switch (item->m_Edit) {
    case SDE_TEST_ITEM::EDIT_NONE:
        DebugPrintf(x, 17, 8, "NO-OPERATION");
        break;
    case SDE_TEST_ITEM::EDIT_VAL:
        if (item->m_Type == SDE_TEST_ITEM::TYPE_CHAR) {
            val8 = *(signed char *)item->m_pVal;
        } else {
            val16 = *(short *)item->m_pVal;
        }
        if (item->m_Type == SDE_TEST_ITEM::TYPE_CHAR) {
            DebugPrintf(x, 17, 8, "NOW    : %5d(%04XH)", val8, val8);
        } else {
            DebugPrintf(x, 17, 8, "NOW    : %5d(%04XH)", val16, val16);
        }
        DebugPrintf(x, 19, 8, "MIN    : %5d(%04XH)", item->m_Min, item->m_Min);
        DebugPrintf(x, 20, 8, "MAX    : %5d(%04XH)", item->m_Max, item->m_Max);
        DebugPrintf(x, 22, 13, "----- CONTROLER -----");
        DebugPrintf(x, 24, 8, "LR     : %5d(%04XH)", item->m_Step, item->m_Step);
        DebugPrintf(x, 25, 8, "LR + R1: %5d(%04XH)", item->m_StepFast, item->m_StepFast);
        DebugPrintf(x, 26, 8, "LR + { :   MIN / MAX");
        break;
    case SDE_TEST_ITEM::EDIT_FLAG:
        switch (item->m_Type) {
        case SDE_TEST_ITEM::TYPE_STR_TYPE:
        case SDE_TEST_ITEM::TYPE_SSQ_TYPE:
            DebugPrintf(x, 17, 8, "FLAG   :         %02XH", *(unsigned char *)item->m_pVal);
            break;
        default:
            DebugPrintf(x, 17, 8, "FLAG   :       %04XH", *(unsigned short *)item->m_pVal);
            break;
        }
        break;
    }
}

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

short SdeTestBlkSearch(sdeTestMenu *menu, short blk, short add) {
    short max = menu->m_BlkMax[menu->m_Kind];
    SDE_ISS_HED *iss;
    SDE_STR_HED *str;
    SDE_SSQ_HED *ssq;

    for (short i = 0; i < max; i++) {
        if (blk < 0) {
            blk = max - 1;
        }
        if (blk >= max) {
            blk = 0;
        }
        switch (menu->m_Kind) {
        case sdeTestMenu::KIND_ISS:
            iss = &Sde_iss_hed[blk];
            if (iss->m_TblMax) {
                return blk;
            }
            break;
        case sdeTestMenu::KIND_STR:
            str = &Sde_str_hed[blk];
            if (str->m_TblMax) {
                return blk;
            }
            break;
        case sdeTestMenu::KIND_SSQ:
            ssq = &Sde_ssq_hed[blk];
            if (ssq->m_TblMax) {
                return blk;
            }
            break;
        }
        blk += add;
    }
    return -1;
}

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

void SdeTestTblSet(sdeTestMenu *menu) {
    short blk = menu->m_BlkNo[menu->m_Kind];
    short req = menu->m_ReqNo[menu->m_Kind];
    SDE_ISS_HED *iss;
    SDE_ISS_TBL *issTbl;
    SDE_STR_HED *str;
    SDE_STR_TBL *strTbl;
    SDE_SSQ_HED *ssq;
    SDE_SSQ_TBL *ssqTbl;

    switch (menu->m_Kind) {
    case sdeTestMenu::KIND_ISS:
        iss = &Sde_iss_hed[blk];
        issTbl = &iss->m_pTbl[req];
        *issTbl = menu->m_Iss;
        break;
    case sdeTestMenu::KIND_STR:
        str = &Sde_str_hed[blk];
        strTbl = &str->m_pTbl[req];
        *strTbl = menu->m_Str;
        break;
    case sdeTestMenu::KIND_SSQ:
        ssq = &Sde_ssq_hed[blk];
        ssqTbl = &ssq->m_pTbl[req];
        *ssqTbl = menu->m_Ssq;
        break;
    }
    menu->m_ItemSave[menu->m_Kind] = menu->m_Item;
}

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
            if (flag & SDE_ISS_TBL::ATTR_PRIO_F) {
                flag &= ~SDE_ISS_TBL::ATTR_PRIO_F;
                flag |= SDE_ISS_TBL::ATTR_CHANGE;
            } else {
                flag &= ~SDE_ISS_TBL::ATTR_CHANGE;
                flag |= SDE_ISS_TBL::ATTR_PRIO_F;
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
            if (flag & SDE_ISS_TBL::ATTR_PRIO_F) {
                flag &= ~SDE_ISS_TBL::ATTR_PRIO_F;
                flag |= SDE_ISS_TBL::ATTR_CHANGE;
            } else {
                flag &= ~SDE_ISS_TBL::ATTR_CHANGE;
                flag |= SDE_ISS_TBL::ATTR_PRIO_F;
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
