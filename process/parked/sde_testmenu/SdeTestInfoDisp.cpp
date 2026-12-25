/* 95.3%, 3 forms. 7 registers: the address of Sde_test_stat_disp stands in $a1 in the game, the index in $v1, the function in $v0.
   Next: another way to write the call through the table (a second argument, a return value). */
void SdeTestInfoDisp(sdeTestMenu *menu) {
    short blk;
    short req;
    short max = 0;
    SDE_SYSTEM_WORK *sys = &Sde_system;
    int x = 3;

    DebugPrintf(x, 3, 8, "TABLE  : %s", Sde_test_kind_name[menu->m_Kind]);
    Sde_test_stat_disp[menu->m_Kind](menu);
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
        DebugPrintf(x, 13, 8, "I.S.S. : %4d / %4d", sys->m_Vol.field_0x04, sys->m_Vol.m_AdjIssSe);
        break;
    case sdeTestMenu::KIND_STR:
        DebugPrintf(x, 13, 8, "STREAM : %4d / %4d", sys->m_Vol.m_AdjStrBgm, sys->m_Vol.m_AdjStrSe);
        break;
    case sdeTestMenu::KIND_SSQ:
        DebugPrintf(x, 13, 8, "S.SEQ  : %4d / %4d", sys->m_Vol.m_AdjSsqBgm, sys->m_Vol.m_AdjSsqSe);
        break;
    }
}
