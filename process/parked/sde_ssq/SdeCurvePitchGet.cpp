/* 46.23%: ours 106, original 104  [flow] +bnez -beql; 15 blocks, the original 17. First version, only one or two forms tried. */
int SdeCurvePitchGet(short dist, SDE_ISS_TBL *tbl, short *pitch) {
    if (dist < 0) {
        *pitch = 0;
        return -1;
    }
    SDE_CURVE_HED *hed = Sde_iss_hed[tbl->m_BlkNo].m_pCurve;
    SDE_CURVE_SET *set = (SDE_CURVE_SET *)((char *)hed + hed->m_SetOfs) + tbl->m_Curve;
    int no;
    if (SdeSystemOutModeGet() == SDE_SYSTEM_WORK::OUT_SURROUND) {
        no = set->m_SrdPitch;
    } else {
        no = set->m_StePitch;
    }
    if (no < 0) {
        *pitch = 0;
        return 1;
    }
    SDE_CURVE *curve = (SDE_CURVE *)((char *)hed + hed->m_PitchOfs) + no;
    SDE_CURVE_POINT *top = (SDE_CURVE_POINT *)((char *)hed + curve->m_PointOfs);
    SDE_CURVE_POINT *point = &top[curve->m_PointMax - 1];
    if (dist >= point->m_Dist) {
        *pitch = point->m_Val;
        return 0;
    }
    for (short i = 0; i < curve->m_PointMax; i++) {
        point = &top[i];
        if (dist == point->m_Dist) {
            *pitch = point->m_Val;
            return 0;
        }
        if (dist < point->m_Dist) {
            short x = point->m_Dist - point[-1].m_Dist;
            short y = point[-1].m_Val - point->m_Val;
            *pitch = point[-1].m_Val - (int)((float)y / (float)x * (float)(dist - point[-1].m_Dist));
            return 0;
        }
    }
    *pitch = 0;
    return -1;
}
