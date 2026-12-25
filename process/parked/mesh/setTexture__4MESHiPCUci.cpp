/* 69% (79% with ppTex counted up beside i). The frame is 0x10 too small: the game keeps func << 35 on the stack in the second and the
   fourth loop, ours in a register. Excluded: int texNo, `? :` for the first texture, one texNo for all loops, first + texNo turned round.
   Next idea: the four bodies share inline functions (the exchanged number of a texture; the store of TEX0 with palette and function). */
void MESH::setTexture(int no, const u8 *pExchange, int func) {
    cMeshData data(m_pData);
    int num = data.getPartNum();
    if (m_Flag & TEX_ONE) {
        int first = func_00151398(&cVram_work, m_pTexFile, no);
        int frame = Sys.m_FrameNo & 1;
        for (int i = 0; i < num; i++) {
            cMeshPart part(data.getPart(i));
            u8 texNo = part.getTexNo();
            if (pExchange && pExchange[texNo] != MESH_DATA::TEX_NONE && !(m_Flag2 & TEX_KEEP)) {
                texNo = pExchange[texNo];
            }
            if (m_Flag & TEX_FIRST) {
                texNo = 0;
            }
            if (texNo != MESH_DATA::TEX_NONE) {
                TEX_PACKET *pTex = m_pTex[frame][i];
                pTex->tex0 = func_00151368(&cVram_work, first + texNo);
                pTex->tex0Bits.CBP += m_ClutOfs;
                pTex->tex0Bits.TFX = func;
            }
        }
    } else if (m_Flag & TEX_PACKED) {
        int frame = Sys.m_FrameNo & 1;
        for (int i = 0; i < num; i++) {
            cMeshPart part(data.getPart(i));
            u8 texNo = part.getTexNo();
            if (pExchange && pExchange[texNo] != MESH_DATA::TEX_NONE && !(m_Flag2 & TEX_KEEP)) {
                texNo = pExchange[texNo];
            }
            if (m_Flag & TEX_FIRST) {
                texNo = 0;
            }
            if (texNo != MESH_DATA::TEX_NONE) {
                TEX_PACKET *pTex = m_pTex[frame][i];
                pTex->tex0 = func_00151368(&cVram_work, func_00151398(&cVram_work, func_001522C0(&cVram_work, m_pTexFile, texNo), no));
                pTex->tex0Bits.CBP += m_ClutOfs;
                pTex->tex0Bits.TFX = func;
            }
        }
    } else if (!(m_Flag & TEX_ARCHIVE)) {
        int first = func_00151398(&cVram_work, m_pTexFile, no);
        int frame = Sys.m_FrameNo & 1;
        for (int i = 0; i < num; i++) {
            cMeshPart part(data.getPart(i));
            u8 texNo = part.getTexNo();
            if (pExchange && pExchange[texNo] != MESH_DATA::TEX_NONE && !(m_Flag2 & TEX_KEEP)) {
                texNo = pExchange[texNo];
            }
            if (m_Flag & TEX_FIRST) {
                texNo = 0;
            }
            if (texNo != MESH_DATA::TEX_NONE) {
                TEX_PACKET *pTex = m_pTex[frame][i];
                pTex->tex0 = func_00151368(&cVram_work, first + texNo);
                pTex->tex0Bits.CBP += m_ClutOfs;
                pTex->tex0Bits.TFX = func;
            }
        }
    } else {
        int frame = Sys.m_FrameNo & 1;
        for (int i = 0; i < num; i++) {
            cMeshPart part(data.getPart(i));
            u8 texNo = part.getTexNo();
            if (pExchange && pExchange[texNo] != MESH_DATA::TEX_NONE && !(m_Flag2 & TEX_KEEP)) {
                texNo = pExchange[texNo];
            }
            if (m_Flag & TEX_FIRST) {
                texNo = 0;
            }
            if (texNo != MESH_DATA::TEX_NONE) {
                TEX_PACKET *pTex = m_pTex[frame][i];
                pTex->tex0 = func_00151368(&cVram_work, func_00151398(&cVram_work, func_0031CDC0(m_pTexFile, "T32", "TM2", texNo), no));
                pTex->tex0Bits.CBP += m_ClutOfs;
                pTex->tex0Bits.TFX = func;
            }
        }
    }
}
