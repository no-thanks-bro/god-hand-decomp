/* 73%. Two things are open.
   1. SET_EM_DATA (cEmManage.h): the game copies eight members one by one and nothing between them, so field_0x04[0xC] and field_0x32[0xE]
      are no members but the space before and behind (alignment to 16). Without the two arrays `m_Set = *pSet` gives the game's code; the size stays 0x40.
   2. The nine tests of m_Flag: the game has a branch and a `return 0` of its own for each room (lw, andi 0x4000, beqz); ours are joined into one.
      Bits 8, 7, 6 are read as lbu 0x15 & 1, lbu 0x14 >> 7, lw >> 6 & 1, the last joined with the first.
      Excluded: bitTest, flagTest (both), bitCk, plain masks, one-bit fields, shifts with and without a sign.
      Next: an inline function that returns bool with `if (..) return true; return false;`, or a value `ret` that each case sets. */
int cEmad::setup(const SET_EM_DATA *pSet, cEmBase *pParent) {
    m_Set = *pSet;
    field_0x564 = pSet->field_0x28;
    EspSys.effDataRegist((eEffDataType)EFF_DATA, (void *)(m_pData[4] + (u32)m_pData));

    switch (Sys.m_RoomNo) {
    case 0x105:
        if (bitTest(CoreSave.m_pSave->m_Flag, 14)) return 0;
        break;
    case 0x102:
        if (bitTest(CoreSave.m_pSave->m_Flag, 13)) return 0;
        break;
    case 0x204:
        if (bitTest(CoreSave.m_pSave->m_Flag, 12)) return 0;
        break;
    case 0x300:
        if (bitTest(CoreSave.m_pSave->m_Flag, 11)) return 0;
        break;
    case 0x404:
        if (bitTest(CoreSave.m_pSave->m_Flag, 10)) return 0;
        break;
    case 0x503:
        if (bitTest(CoreSave.m_pSave->m_Flag, 9)) return 0;
        break;
    case 0x607:
        if (bitTest(CoreSave.m_pSave->m_Flag, 8)) return 0;
        break;
    case 0x701:
        if (bitTest(CoreSave.m_pSave->m_Flag, 7)) return 0;
        break;
    case 0x802:
        if (bitTest(CoreSave.m_pSave->m_Flag, 6)) return 0;
        break;
    }

    if (initModel()) {
        cEmBase::setup(pSet, pParent);
        m_Scale.x = m_Scale.y = m_Scale.z = 0.5f;
        SetMotion(this, m_pData[3] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        moveMotion(this);
        calcParts();
        m_IK.InverseKinematics(this);
        calcWorldParts();
        field_0x258 |= 0x80000000;
        setRotationOrder(4);
        field_0x531 = 0;
        KageInit(m_KageWork, HUMAN_SHADOWLIST);
        SetEffect((eEffDataType)EFF_DATA, eEffId_1, this, 0, -1, (cObj *)0xFFFFFFFF);
        m_SeId = (eSndId)0;
        return 1;
    }
    return 0;
}
