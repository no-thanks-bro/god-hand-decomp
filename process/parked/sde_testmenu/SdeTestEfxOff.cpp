/* MATCH. It waits only for the literals: with it the file is complete and its .rodata has to fit (process/leads/sound.md, "sde_testmenu is three files"). */
void SdeTestEfxOff(sdeTestMenu *menu) {
    SDE_EFX *efx = &menu->m_Efx[menu->m_Core];

    efx->m_Type = 0;
    SdeEfxSet(menu->m_Core, efx);
}
