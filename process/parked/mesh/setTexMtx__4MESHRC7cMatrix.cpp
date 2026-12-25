/* This text matches, but nobody writes such pointer arithmetic: this + frame * 0xD0 is made first, the place of the matrix stands in
   each store. Excluded: m_Vu[frame] in each line, a pointer or reference to m_Vu[frame], a pointer to its matrix, u8 or int for frame.
   Next idea: an inline function of a class of 0xD0 bytes. */
void MESH::setTexMtx(const cMatrix &mtx) {
    MESH *pMesh = (MESH *)((u8 *)this + sizeof(VU_PACKET) * (u8)(Sys.m_FrameNo & 1));
    pMesh->m_Vu[0].texMtx[0][0] = mtx.m[0][0];
    pMesh->m_Vu[0].texMtx[0][1] = mtx.m[0][1];
    pMesh->m_Vu[0].texMtx[1][0] = mtx.m[1][0];
    pMesh->m_Vu[0].texMtx[1][1] = mtx.m[1][1];
    pMesh->m_Vu[0].texMtx[2][0] = mtx.m[2][0];
    pMesh->m_Vu[0].texMtx[2][1] = mtx.m[2][1];
}

