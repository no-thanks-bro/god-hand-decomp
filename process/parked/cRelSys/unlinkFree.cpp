/* 92.3%, one register pair at +0xC: `addu $a0, $a0, $a1`, the game has `addu $a0, $a1, $a0` (offset + this); load and linkNoAlloc
   of the same class have this + offset and match. Excluded: m_Rel[type] in place, a pointer or reference to it, an accessor
   `getRel(int)`, `rel = m_Rel; rel += type`. Next idea: the expression that puts the offset first; or another compiler build (part F2).
   unlinkNoFree differs in the same place only. */
void cRelSys::unlinkFree(eRelType type) {
    if (m_Rel[type].m_Linked == 1) {
        m_Rel[type].unlinkFree();
    }
}

void cRelSys::unlinkNoFree(eRelType type) {
    cRel &rel = m_Rel[type];
    if (rel.m_Linked == 1) {
        rel.unlinkNoFree();
    }
}
