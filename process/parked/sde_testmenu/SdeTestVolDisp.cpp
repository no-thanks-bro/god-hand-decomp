/* 88.9%, 4 forms. The game keeps one more register over the calls: $s3 = 0x14, the size of an entry of the list, is loaded before the second call.
   Tried: Sde_system behind a pointer (better), y as int and short. Next: a pointer to the list, or the item at the top. */
void SdeTestVolDisp(sdeTestMenu *menu) {
    SDE_SYSTEM_VOL *vol = &menu->m_Vol;
    SDE_SYSTEM_WORK *sys = &Sde_system;
    int x = 27;
    int y;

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
    DebugPrintf(x, 20, 8, "OUT STR BGM VOL : %04XH", sys->m_VolNow.m_StrBgm);
    DebugPrintf(x, 21, 8, "OUT STR SE  VOL : %04XH", sys->m_VolNow.m_StrSe);
    DebugPrintf(x, 23, 8, "OUT SSQ BGM VOL : %04XH", sys->m_VolNow.m_SsqBgm);
    DebugPrintf(x, 24, 8, "OUT SSQ SE  VOL : %04XH", sys->m_VolNow.m_SsqSe);
    y = Sde_test_item_vol[menu->m_VolItem].m_Y + 3;
    DebugPrintf(25, y, 12, ">");
    DebugPrintf(49, y, 12, "<");
}
