/* InitDriver__4cSnd: 78%, one version tried. Registers only: the constants 127 and 90 and the two volumes read back as unsigned get other ones. */
void cSnd::InitDriver() {
    SDE_SYSTEM_VOL vol;
    SdeSystemOutModeSet(1);
    vol.m_MasterBgm = 127;
    vol.m_MasterSe = 127;
    vol.field_0x04 = 0;
    vol.m_AdjIssSe = 90;
    vol.m_AdjStrBgm = 90;
    vol.m_AdjStrSe = 127;
    vol.m_AdjSsqBgm = 127;
    vol.m_AdjSsqSe = 127;
    SdeSystemVolSet(&vol);
    SdePlayVolReset(7);
    m_OutVol[2] = vol.m_MasterBgm;
    m_OutVol2[2] = vol.m_AdjStrBgm;
    m_OutVol[1] = vol.m_MasterSe;
    m_OutVol2[1] = vol.m_AdjStrSe;
    m_OutVol[0] = m_OutVol[2];
    m_OutVol2[0] = m_OutVol2[2];
    SdeSystemMain();
    SdeSystemSend();
}
