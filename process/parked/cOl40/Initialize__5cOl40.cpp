/* 92.8% (95.4% with `int hp = 0; if (i < PART_NUM) { hp = PartHp[i]; }` in the loop, but then its code is another one), two instructions short: only the loop that fills the parts from PartHp differs, and the saved registers that follow from it.
   The plain loop (as here) has the game's loop, two things are missing in front of it:
   1. a dead `li $a0, 0` in the register of the value: the value has a 0 from outside of the loop and still lives into it when the registers are given;
   2. a second `lui %hi(PartHp)`: in ours the pass cse2 joins the one of the loop with the one of initHp, so the pseudo has 4 references and gets $s6. With 3 it would lose
      against Ol40ShadowList (as in the game). So something (a label that goes away later) stands between initHp and the loop.
   Excluded: a getter with `int hp = 0` (all types of result, number, local; the counter goes away or the test stands twice), hp outside of the loop, a pointer to the table, switch, do, int i,
   the count in a local at the top (alone 94.6%, with the forms of hp 94.0 to 95.4%: the code stays the same), a getter with `return 0;` or `? :` (95.2%), a getter for initHp only, permute.py for 6 minutes (95.35%).
   Also tried (31 December 2026, 160 mixtures): a getter for the value with `const u32 &` / `int` numbers, with the count as `const int &`, with `return 0;`, `? :`, a pointer; for the loop alone or for initHp too: 95.2 to 96.1%, the test then stands twice.
   Next idea: what brought r300 taskMachines, an inline function with ONE `const int &` whose test is no part of the loop's own, or initHp in an own block of `cse`.
   Calculated: the game has one address of PartHp without a register of its own (made again at each use), so no second one is needed: it only has to lose against Ol40ShadowList. */
int cOl40::Initialize() {
    cOmBase::Initialize();

    cVec size(2.2f, 1.8f, 5.0f);
    {
        cVec box(size.x, size.y, size.z);
        cVec ofs(0.0f, 0.0f, 0.0f);

        m_pDamageTake[PART_ALL] = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        if (m_pDamageTake[PART_ALL]) {
            m_pDamageTake[PART_ALL]->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
            m_pDamageTake[PART_ALL]->m_Flag |= 1;
        }
    }
    {
        cVec box(size.x, size.y, 1.5f);
        cVec ofs(0.0f, 0.0f, 1.75f);
        m_pDamageTake[PART_FRONT] = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        if (m_pDamageTake[PART_FRONT]) {
            m_pDamageTake[PART_FRONT]->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
            m_pDamageTake[PART_FRONT]->m_Flag |= 1;
        }
    }
    {
        cVec box(size.x, size.y, 1.2f);
        cVec ofs(0.0f, 0.0f, -1.9f);
        m_pDamageTake[PART_BACK] = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        if (m_pDamageTake[PART_BACK]) {
            m_pDamageTake[PART_BACK]->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
            m_pDamageTake[PART_BACK]->m_Flag |= 1;
        }
    }
    {
        cVec box(0.5f, size.y, 2.3f);
        cVec ofs(-0.85f, 0.0f, -0.15f);
        m_pDamageTake[PART_LEFT] = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        if (m_pDamageTake[PART_LEFT]) {
            m_pDamageTake[PART_LEFT]->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
            m_pDamageTake[PART_LEFT]->m_Flag |= 1;
        }
    }
    {
        cVec box(0.5f, size.y, 2.3f);
        cVec ofs(0.85f, 0.0f, -0.15f);
        m_pDamageTake[PART_RIGHT] = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        if (m_pDamageTake[PART_RIGHT]) {
            m_pDamageTake[PART_RIGHT]->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
            m_pDamageTake[PART_RIGHT]->m_Flag |= 1;
        }
    }
    {
        cVec box(size.x - 0.2f, 1.0f, 1.2f);
        cVec ofs(0.0f, 1.0f, 0.9f);
        m_pDamageTake[PART_TOP_FRONT] = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        if (m_pDamageTake[PART_TOP_FRONT]) {
            m_pDamageTake[PART_TOP_FRONT]->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
            m_pDamageTake[PART_TOP_FRONT]->m_Flag |= 1;
        }
    }
    {
        cVec box(size.x - 0.2f, 1.0f, 1.7f);
        cVec ofs(0.0f, 1.0f, -0.5f);
        m_pDamageTake[PART_TOP_BACK] = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        if (m_pDamageTake[PART_TOP_BACK]) {
            m_pDamageTake[PART_TOP_BACK]->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
            m_pDamageTake[PART_TOP_BACK]->m_Flag |= 1;
        }
    }
    {
        cVec box(size.x, 20.0f, size.z);
        box += 0.1f;
        cVec ofs(0.0f, 10.0f, 0.0f);
        cVec rot(0.0f, 0.0f, 0.0f);
        AK_HIT_INFO attr[] = {
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_FLOOR, 0x10 },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_CEILING, 0x10 },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, 0x10 },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, 0x10 },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, 0x10 },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, 0x10 }
        };
        const cMatrix *mtx = &m_Mtx;
        g_CollScr.createBox(this, mtx, ofs, rot, box, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
    }
    m_ModelFlag |= 0x10000;
    m_OmFlag |= 0x1588;
    KageInit(m_Kage, Ol40ShadowList);
    initHp(this, PartHp[PART_ALL]);
    m_BaseFlag |= BASE_SHADOW_PARTS;
    for (u32 i = 0; i < PART_NUM; i++) {
        setPartHp(i, PartHp[i]);
    }
    setBodyLook(LOOK_WHOLE);
    setFrontLook(LOOK_WHOLE);
    setBackLook(LOOK_WHOLE);
    setLeftLook(LOOK_WHOLE);
    setRightLook(LOOK_WHOLE);
    setTopFrontLook(LOOK_WHOLE);
    setBackGlassLook(LOOK_WHOLE);
    setLeftGlassLook(LOOK_WHOLE);
    setRightGlassLook(LOOK_WHOLE);
    setTopBackLook(LOOK_WHOLE);
    for (u32 i = 0; i < PART_NUM; i++) {
        m_PartStep[i] = 0;
        m_IsBroken[i] = 0;
    }
    EspSys.effDataRegist(eEffDataType_Ol40, (void *)(m_pData[3] + (u32)m_pData));
    if (getParts(PARTS_BODY)) {
        m_BodyPos = getParts(PARTS_BODY)->getLocalTranslation();
        m_BodyRot = cVec(getParts(PARTS_BODY)->m_Rot);
    }
    return 1;
}
