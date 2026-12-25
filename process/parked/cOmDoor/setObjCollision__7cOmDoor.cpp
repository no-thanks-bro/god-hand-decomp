/* Matches as soon as include/vu0.h has a helper that adds a number to x, y and z (vaddx.xyz, process/leads/asm_vec.md);
   vu0AddScalarXYZ is a name of ours for it. Without the helper it cannot land. */
void cOmDoor::setObjCollision() {
    cVec size(m_Size.x, m_Size.y, m_Size.z);
    vu0AddScalarXYZ(size.v, 0.1f);
    cVec ofs(m_Size.x * -0.5f, m_Size.y * 0.5f, 0.0f);
    cVec rot(0.0f, 0.0f, 0.0f);
    SCROLL_ATTR attr[6] = {
        { 0x20000, 0x40 },
        { 0x40000, 0x40 },
        { 0x10000, 0x40 },
        { 0x10000, 0x40 },
        { 0x10000, 0x40 },
        { 0x10000, 0x40 }
    };
    const cMatrix *mtx = &m_Mtx;
    m_pObjColl = g_CollScr.createBox(this, mtx, ofs, rot, size, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
}
