/* 98.45%, ours 129, original 129.
   Next: the store of the virtual table stands behind the call of memset in the game: the order inside clearTouch or of the base constructor. */
cCollisionScrollBoard::cCollisionScrollBoard(cObj *obj, const cMatrix *mtx, const cVec &ofs, const cVec &rot, f32 width, f32 height, const AK_HIT_INFO &attr) {
    m_pMtx = mtx;
    m_Type = TYPE_BOARD;
    m_pObj = obj;
    m_ObjPos = *obj->m_pPos;
    m_Offset = ofs;
    m_ObjRot = obj->m_Rot;
    m_Rot = rot;
    m_Width = getAbs(width);
    m_Height = getAbs(height);
    m_Attr = attr;
    m_Attr.field_0x8 = 0xFFFF;
    m_Attr.field_0xb = 0;
    m_Attr.field_0xa = 0;
    bitOn(m_Flag, FLAG_ACTIVE);
    bitOn(m_Flag, FLAG_MTX);
}
