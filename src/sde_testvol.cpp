#include "sde_testmenu.h"
#include "sde_work.h"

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

void SdeTestVolDisp(sdeTestMenu *menu) {
    SDE_SYSTEM_VOL *vol = &menu->m_Vol;
    SDE_SYSTEM_WORK *sys = &Sde_system;
    int x = 27;
    int y;
    int strY = 20;

    DebugPrintf(x, 3, 13, "- SYSTEM VOLUME TEST -");
    DebugPrintf(x, 5, 8, "MASTER  BGM VOL : %3d", vol->m_MasterBgm);
    DebugPrintf(x, 6, 8, "MASTER  SE  VOL : %3d", vol->m_MasterSe);
    DebugPrintf(x, 8, 8, "ADJ ISS SE  VOL : %3d", vol->m_AdjIssSe);
    DebugPrintf(x, 10, 8, "ADJ STR BGM VOL : %3d", vol->m_AdjStrBgm);
    DebugPrintf(x, 11, 8, "ADJ STR SE  VOL : %3d", vol->m_AdjStrSe);
    DebugPrintf(x, 13, 8, "ADJ SSQ BGM VOL : %3d", vol->m_AdjSsqBgm);
    DebugPrintf(x, 14, 8, "ADJ SSQ SE  VOL : %3d", vol->m_AdjSsqSe);
    DebugPrintf(x, 16, 13, "-----------------------");
    DebugPrintf(x, 18, 8, "OUT ISS SE  VOL : %04XH", sys->m_VolNow.m_IssSe);
    DebugPrintf(x, strY, 8, "OUT STR BGM VOL : %04XH", sys->m_VolNow.m_StrBgm);
    DebugPrintf(x, 21, 8, "OUT STR SE  VOL : %04XH", sys->m_VolNow.m_StrSe);
    DebugPrintf(x, 23, 8, "OUT SSQ BGM VOL : %04XH", sys->m_VolNow.m_SsqBgm);
    DebugPrintf(x, 24, 8, "OUT SSQ SE  VOL : %04XH", sys->m_VolNow.m_SsqSe);
    y = Sde_test_item_vol[menu->m_VolItem].m_Y + 3;
    DebugPrintf(25, y, 12, ">");
    DebugPrintf(49, y, 12, "<");
}

const char *Sde_test_kind_name[] = {"I.S.S.", "STREAM", "S.SEQ "};
void (*Sde_test_stat_disp[])(sdeTestMenu *) = {SdeTestIssStatDisp, SdeTestStrStatDisp, SdeTestSsqStatDisp};

void SdeTestInfoDisp(sdeTestMenu *menu) {
    short blk;
    short req;
    short max;
    SDE_SYSTEM_WORK *sys = &Sde_system;
    int x = 3;

    DebugPrintf(x, 3, 8, "TABLE  : %s", Sde_test_kind_name[menu->m_Kind]);
    Sde_test_stat_disp[menu->m_Kind](menu);
    max = 0;
    blk = menu->m_BlkNo[menu->m_Kind];
    req = menu->m_ReqNo[menu->m_Kind];
    switch (menu->m_Kind) {
    case sdeTestMenu::KIND_ISS:
        max = Sde_iss_hed[blk].m_TblMax - 1;
        break;
    case sdeTestMenu::KIND_STR:
        max = Sde_str_hed[blk].m_TblMax - 1;
        break;
    case sdeTestMenu::KIND_SSQ:
        max = Sde_ssq_hed[blk].m_TblMax - 1;
        break;
    }
    DebugPrintf(x, 6, 8, "BLK_NO : %4d", blk);
    DebugPrintf(x, 7, 8, "REQ_NO : %4d / %4d", req, max);
    DebugPrintf(x, 8, 8, "SND_ID :   %08XH", menu->m_SndId);
    DebugPrintf(x, 10, 13, "--  SYSTEM VOLUME  --");
    DebugPrintf(x, 12, 8, "MASTER : %4d / %4d", sys->m_Vol.m_MasterBgm, sys->m_Vol.m_MasterSe);
    switch (menu->m_Kind) {
    case sdeTestMenu::KIND_ISS:
        DebugPrintf(x, 13, 8, "I.S.S. : %4d / %4d", sys->m_Vol.m_AdjIssBgm, sys->m_Vol.m_AdjIssSe);
        break;
    case sdeTestMenu::KIND_STR:
        DebugPrintf(x, 13, 8, "STREAM : %4d / %4d", sys->m_Vol.m_AdjStrBgm, sys->m_Vol.m_AdjStrSe);
        break;
    case sdeTestMenu::KIND_SSQ:
        DebugPrintf(x, 13, 8, "S.SEQ  : %4d / %4d", sys->m_Vol.m_AdjSsqBgm, sys->m_Vol.m_AdjSsqSe);
        break;
    }
}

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
