/* Initialize__5cOl12: 99.65% (286 of 287), [code]: the last test of the inner loop is `slt` in the game, here `sltu`. Also for cOl13 (same code).
   The test is `j < m_PartsNum` with a sign, but written like that the compiler uses it again for the range check of the first getParts and one `slt` is gone (286 instructions);
   `(u32)` only shows the place. Excluded with the same result: `m_PartsNum > j`, `!(j >= m_PartsNum)`, a `break` in the body, s16 or int getter, s64 casts, the test through toFlag or an inline function with references.
   Next: a type or a function for the number that keeps the two tests apart; whether the first bound (now with toFlag) and this one are one inline function, the same as in breakGroup (getGroupEnd). */
int cOl12::Initialize() {
    cOmBase::Initialize();

    {
    cVec boardSize(7.5f, 0.4f, 2.0f);
    cVec boardOfs(0.0f, -0.2f, 0.0f);
    m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_2, this);
    if (m_pDamageGive) {
        m_pDamageGive->AddDamageCollBox(getParts(PartsGroup[GROUP_BOARD][0])->m_Mtx, boardOfs, cVec(0.0f, 0.0f, 0.0f), boardSize);
        m_pDamageGive->field_0x46 = 0x53;
        m_pDamageGive->m_Damage = 10;
        m_pDamageGive->SetDamageCollActive(false);
    }

    cVec postSize(0.3f, 3.0f, 0.3f);
    cVec postOfs0(0.0f, 0.0f, 0.0f);
    cVec postOfs1(0.0f, 0.0f, 0.0f);
    m_pDamageTake[0] = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    m_pDamageTake[1] = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake[0]) {
        m_pDamageTake[0]->AddDamageCollBox(getParts(PartsGroup[GROUP_POST_0][0])->m_Mtx, postOfs0, cVec(0.0f, 0.0f, 0.0f), postSize);
        m_pDamageTake[0]->m_Flag |= 1;
    }
    if (m_pDamageTake[1]) {
        m_pDamageTake[1]->AddDamageCollBox(getParts(PartsGroup[GROUP_POST_1][0])->m_Mtx, postOfs1, cVec(0.0f, 0.0f, 0.0f), postSize);
        m_pDamageTake[1]->m_Flag |= 1;
    }
    }
    m_PostHp[1] = m_PostHp[0] = 1;

    setMeshDispFromLayer(GROUP_POST_0, true);
    setMeshDispFromLayer(GROUP_POST_1, true);
    setMeshDispFromLayer(GROUP_BOARD, true);
    setMeshDispFromLayer(GROUP_POST_0 | LAYER_PIECES, false);
    setMeshDispFromLayer(GROUP_POST_1 | LAYER_PIECES, false);
    setMeshDispFromLayer(GROUP_BOARD | LAYER_PIECES, false);
    calcParts();
    for (int i = GROUP_POST_0_PIECES; i < GROUP_NUM; i++) {
        for (int j = PartsGroup[i][0]; toFlag(j < PartsGroup[i][0] + PartsGroup[i][1]) && j < (u32)m_PartsNum; j++) {
            bitOn(getParts(j)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
            bitOn(getParts(j)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
        }
    }
    return 1;
}

