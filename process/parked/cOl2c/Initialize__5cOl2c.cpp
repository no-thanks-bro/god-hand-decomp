/* Initialize__5cOl2c: MATCH, but only with the block for adding a scalar to a vector (vaddx.xyz, process/leads/asm_vec.md), which include/vu0.h does not have.
   Tried with vu0AddScalarXYZ(box.v, 0.1f), a copy of vu0ScaleVectorXYZ with vaddx. When it is there: cVec::operator+=(f32), then this goes into src/cOl2c.cpp (needs cCollisionScroll.h). */
int cOl2c::Initialize() {
    cOmBase::Initialize();

    cVec size(2.0f, 3.5f, 1.6f);
    {
        cVec ofs(0.0f, 1.5f, 0.5f);
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        if (m_pDamageTake) {
            m_pDamageTake->AddDamageCollSphere(getParts(0)->m_Mtx, ofs, 0.7f);
            m_pDamageTake->m_Flag |= 1;
            m_pDamageTake->SetDamageCollActive(true);
        }
    }
    initHp(this, 297);

    cVec box(size.x, size.y, size.z);
    box += 0.1f;
    cVec ofs(0.0f, size.y * 0.5f, 0.0f);
    cVec rot(0.0f, 0.0f, 0.0f);
    SCROLL_ATTR attr[6] = {
        { 0x20000 },
        { 0x40000 },
        { 0x10000 },
        { 0x10000 },
        { 0x10000 },
        { 0x10000 }
    };
    const cMatrix *mtx = &m_Mtx;
    g_CollScr.createBox(this, mtx, ofs, rot, box, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
    m_ShakeTimer = 0;
    m_IsFireStart = false;
    m_IsFire = false;
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    bitOn(m_OmFlag, 7);
    bitOn(m_OmFlag, OM_FLAG_TARGET);
    bitOn(m_GameObjFlag, 4);
    return 1;
}
