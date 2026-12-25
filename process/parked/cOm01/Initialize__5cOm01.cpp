/* Initialize__5cOm01: MATCH with include/range.h, cModel.h and cScrPiece.h as they are now (needs rnd.h). Ready to go into src/cOm01.cpp and, with tools/sisters.py, into its 14 near-copies. */
int cOm01::Initialize() {
    cOmBase::Initialize();

    cVec size(1.02f, 1.288f, 1.02f);
    {
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollCylinder(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box.y, box.x * 0.5f);
    }
    }
    initHp(1);
    setMeshDispFromLayer(LAYER_WHOLE, true);
    setMeshDispFromLayer(LAYER_BROKEN, false);
    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    return 1;
}
