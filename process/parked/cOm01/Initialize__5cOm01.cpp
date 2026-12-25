/* Initialize__5cOm01, 81% (115 of 117 instructions). All that differs is the inline function getParts (both are not in include/cModel.h yet):
       inline u8 isInRange(int no, const int &num) { return no >= 0 && no < num; }
       cParts *getParts(int no) { if (isInRange(no, m_PartsNum)) { return m_ppParts[no]; } return 0; }    (cModel)
   The reference to the number is right: the game stores it on the stack. Missing: the "andi 0xFF" of the result, which the compiler leaves out here
   because it knows that it is 0 or 1; in a loop the game compares with a 0 kept in a register ("slt v0,a3,t0; bnez", a3 a second copy of i), ours is "bltz".
   Excluded: result bool, int, s8; no as s64 (setPiece gets worse); the number as s64, u32; min as a last parameter (int, s64) or a local; if / ?: / a flag; a cast at the call.
   Two nested functions (inR(no, 0, num) with "if (no < min) return false; return no < num;", min a const int &, results u8) give Initialize 85% and setPiece 88%.
   Next idea: the test as a function that returns u8 through a variable or a pointer; the order of the parameters; a class around the row of joints.
   In Initialize the number lies at 0x10(sp), where box was: the vectors stand in a block of their own ({ }) or in an inline function. */
int cOm01::Initialize() {
    cOmBase::Initialize();

    cVec size(1.02f, 1.288f, 1.02f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollCylinder(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box.y, box.x * 0.5f);
    }
    initHp(1);
    setMeshDispFromLayer(LAYER_WHOLE, true);
    setMeshDispFromLayer(LAYER_BROKEN, false);
    for (int i = 1; i < PIECE_NUM && i != m_PartsNum; i++) {
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    return 1;
}
