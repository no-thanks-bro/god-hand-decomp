/* Initialize__5cOl12, also for cOl13 (same code): with the one-byte bool still one instruction off. The last test of the inner loop is `slt` in the game;
   here `sltu`, and `(u32)` only shows the place. Written as `j < m_PartsNum` the compiler uses the result again for the range check of the first getParts: one `slt` is gone (286 of 287).
   The first test is a `bool` function (isBefore stands for it). Excluded with the one-byte bool: both tests plain (301), getGroupEnd(i) (286, 81%), a function for both ends of the group (293),
   both tests through isBefore (294), one bool function for both tests (289). Before that: `m_PartsNum > j`, `!(j >= m_PartsNum)`, `break` in the body, s16 or int getter, s64 casts.
   cOm07::Initialize has the same pair of `slt` behind a plain first test: solve it there. */
static inline bool isBefore(int no, int end) { return no < end; }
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
        for (int j = PartsGroup[i][0]; isBefore(j, PartsGroup[i][0] + PartsGroup[i][1]) && j < (u32)m_PartsNum; j++) {
            bitOn(getParts(j)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
            bitOn(getParts(j)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
        }
    }
    return 1;
}
