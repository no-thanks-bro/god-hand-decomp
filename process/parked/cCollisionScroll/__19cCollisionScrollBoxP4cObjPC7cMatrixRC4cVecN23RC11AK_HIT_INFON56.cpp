/* 98.98%, ours 197, original 197.
   Next: as the constructor of cCollisionScrollBoard. */
cCollisionScrollBox::cCollisionScrollBox(cObj *obj, const cMatrix *mtx, const cVec &ofs, const cVec &rot, const cVec &size, const AK_HIT_INFO &attr0,
                                         const AK_HIT_INFO &attr1, const AK_HIT_INFO &attr2, const AK_HIT_INFO &attr3, const AK_HIT_INFO &attr4,
                                         const AK_HIT_INFO &attr5) {
    m_pMtx = mtx;
    m_Type = TYPE_BOX;
    m_pObj = obj;
    m_ObjPos = *obj->m_pPos;
    m_Offset = ofs;
    m_ObjRot = obj->m_Rot;
    m_Rot = rot;
    m_Size.x = getAbs(size.x);
    m_Size.y = getAbs(size.y);
    m_Size.z = getAbs(size.z);
    m_Attr[0] = attr0;
    m_Attr[0].field_0x8 = 0xFFFF;
    m_Attr[0].field_0xb = 0;
    m_Attr[0].field_0xa = 0;
    m_Attr[1] = attr1;
    m_Attr[1].field_0x8 = 0xFFFF;
    m_Attr[1].field_0xb = 0;
    m_Attr[1].field_0xa = 0;
    m_Attr[2] = attr2;
    m_Attr[2].field_0x8 = 0xFFFF;
    m_Attr[2].field_0xb = 0;
    m_Attr[2].field_0xa = 0;
    m_Attr[3] = attr3;
    m_Attr[3].field_0x8 = 0xFFFF;
    m_Attr[3].field_0xb = 0;
    m_Attr[3].field_0xa = 0;
    m_Attr[4] = attr4;
    m_Attr[4].field_0x8 = 0xFFFF;
    m_Attr[4].field_0xb = 0;
    m_Attr[4].field_0xa = 0;
    m_Attr[5] = attr5;
    m_Attr[5].field_0x8 = 0xFFFF;
    m_Attr[5].field_0xb = 0;
    m_Attr[5].field_0xa = 0;
    bitOn(m_Flag, FLAG_ACTIVE);
    bitOn(m_Flag, FLAG_MTX);
}
