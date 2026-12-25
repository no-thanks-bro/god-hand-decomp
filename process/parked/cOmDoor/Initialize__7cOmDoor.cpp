/* Initialize__7cOmDoor, 96% (78 of 78 instructions). In front of the loop the game loads m_PartsNum into $v0 and copies it to $v1 ("beq v0,a1; daddu v1,v0"),
   ours loads it into $v1 at once. The same loop with a constant number of pieces is right in cOm01; here the number is the member m_PieceNum.
   Excluded: break in place of the second condition, i != m_PartsNum, a cast to int or u32, a getter for m_PartsNum. Next idea: a getter or a local for m_PieceNum. */
int cOmDoor::Initialize() {
    setMeshDispFromLayer(LAYER_WHOLE, true);
    setMeshDispFromLayer(LAYER_BROKEN, false);
    for (int i = 1; i < m_PieceNum; i++) {
        if (m_PartsNum == i) {
            break;
        }
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    bitOn(m_OmFlag, OM_FLAG_HIDE);
    if (m_pDamageTake) {
        m_pDamageTake->m_Flag |= 1;
    }
    return 1;
}
