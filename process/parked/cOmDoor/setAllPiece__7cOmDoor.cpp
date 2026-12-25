/* setAllPiece__7cOmDoor, 94% (144 of 144). The same copy of m_PartsNum in front of the first loop as in Initialize; nothing else. */
void cOmDoor::setAllPiece() {
    if (m_pDamageTake) {
        m_pDamageTake->SetDamageCollActive(false);
    }
    getMeshPtr(MESH_BROKEN)->m_Flag |= MESH::NO_DISP;
    getMeshPtr(MESH_WHOLE)->m_Flag &= ~MESH::NO_DISP;
    getMeshPtr(MESH_WHOLE)->m_Flag |= MESH::NO_TRANS;
    getMeshPtr(MESH_BROKEN)->m_Flag |= MESH::NO_TRANS;
    m_ModelFlag |= 0x10000;
    for (int i = 1; i < m_PieceNum; i++) {
        if (m_PartsNum == i) {
            break;
        }
        bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    calcParts();

    cVec speed = m_BreakSpeed;
    cVec rotSpeed(0.0f, 0.0f, 0.0f);
    speed *= 0.01f;
    speed.y += 0.02f;
    for (u32 i = 1; i < m_PieceNum; i++) {
        if (m_PartsNum == i) {
            break;
        }
        setPiece(i, speed, rotSpeed);
    }
}
