/* 92.50%: ours 40, original 40  [order] same operations, other order at 5 places. First version, only one or two forms tried. */
void SdeEfxInit() {
    int adrs = 0x1FFFFF;

    for (int i = 0; i < SDE_SYSTEM_WORK::CORE_MAX; i++) {
        SDE_EFX *efx = &Sde_system.m_Efx[i];

        efx->m_Type = 1;
        efx->m_DepthL = SDE_EFX::DEPTH_MAX;
        efx->m_DepthR = SDE_EFX::DEPTH_MAX;
        efx->m_Delay = 0;
        efx->m_FeedBack = 0;
        efx->m_EndAdrs = adrs;
        efx->m_Size = SdeEfxSizeGet(1);
        efx->m_No = i;
        adrs -= 0x20000;
    }
}
