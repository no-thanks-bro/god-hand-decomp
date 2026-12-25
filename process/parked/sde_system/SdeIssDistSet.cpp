/* 82.46%, order and registers: the original widens dist first ("sll $a1, $a1, 16"), ours loads Sde_iss_hed first. Next: SDE_ISS_HED * as a local, or the test of m_Attr in another form. */
int SdeIssDistSet(SDE_ISS_TBL *tbl, short dist) {
    short val;
    int ret;

    if (Sde_iss_hed[tbl->m_BlkNo].m_pCurve == 0) {
        return 0;
    }
    if (tbl->m_Attr & SDE_ISS_TBL::ATTR_NO_DIST) {
        return 0;
    }
    ret = SdeCurveVolGet(dist, tbl, &val);
    if (ret == -1) {
        return -1;
    }
    if (ret == 0) {
        tbl->m_SteVol = tbl->m_SrdVol = tbl->m_SteVol * val / 127;
    }
    ret = SdeCurvePitchGet(dist, tbl, &val);
    if (ret == -1) {
        return -1;
    }
    if (ret == 0) {
        tbl->m_PitchAdd = val;
    }
    return 0;
}
