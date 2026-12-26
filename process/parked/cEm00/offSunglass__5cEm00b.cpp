/* 71.2% (58 for 59). 300.0f is kept in $f20 over getGameLevel(); the original loads it again in the case. Excluded: six orders of the cases and
   stores, int constant. Next: another way to set the two timers first (a setter that is not inline in the same block). */
void cEm00::offSunglass(bool a) {
    if (isKind(OBJ_ID_EM56)) {
        MESH *pMesh = getMeshPtr("z_05");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        m_Flag2 |= FLAG2_SUNGLASS_OFF;
        field_0x174c = 0.0f;
        field_0x1750 = 300.0f;
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            field_0x1750 = 300.0f;
            break;
        case 2:
            field_0x1750 = 450.0f;
            break;
        case 3:
        case 4:
        case 5:
            field_0x1750 = 600.0f;
            break;
        }
        m_Rno0 = 0;
        m_Rno1 = ACT_SUNGLASS;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}
