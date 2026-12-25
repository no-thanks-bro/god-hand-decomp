/* 87.83%, same instructions; the start address of the row of pointers: the game computes (frame << 6) + (this + 0x300) behind the
   test for no parts, ours without 0x300 or in front of the test. Excluded: pointer counted up, index, pointer set before num, i outside of the loop.
   The second loop alone fits this way (setTexture(int, const void *, int) matches with it). Next idea: the part and the loop body as one inline function. */
void MESH::setExtraTexture(int no) {
    if (!Sys.m_pExtraTex) {
        return;
    }
    if (m_Flag & TEX_ARCHIVE) {
        cMeshData data(m_pData);
        int num = data.getPartNum();
        int frame = Sys.m_FrameNo & 1;
        for (int i = 0; i < num; i++) {
            cMeshPart part(data.getPart(i));
            u8 texNo = part.getTexNo();
            if (texNo != MESH_DATA::TEX_NONE) {
                const void *file = func_0031CDC0(Sys.m_pExtraTex, "T32", "TM2", texNo);
                int tex = func_00151398(&cVram_work, file, no);
                TEX_PACKET *pTex = m_pTex[frame][i];
                pTex->tex0 = func_00151368(&cVram_work, tex);
            }
        }
    } else {
        cMeshData data(m_pData);
        int num = data.getPartNum();
        int frame = Sys.m_FrameNo & 1;
        for (int i = 0; i < num; i++) {
            cMeshPart part(data.getPart(i));
            u8 texNo = part.getTexNo();
            if (texNo != MESH_DATA::TEX_NONE) {
                const void *file = func_001522C0(&cVram_work, Sys.m_pExtraTex, texNo);
                int tex = func_00151398(&cVram_work, file, no);
                TEX_PACKET *pTex = m_pTex[frame][i];
                pTex->tex0 = func_00151368(&cVram_work, tex);
            }
        }
    }
}
