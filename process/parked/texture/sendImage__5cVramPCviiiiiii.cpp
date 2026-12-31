/* 79.23%, 130 instructions for 128. The test for 0 (beql; break 7) shows a division by pitch whose result nobody reads.
   Found: the product lies in LO (mult $0; mflo $a2) as soon as `size = pitch * h` stands in both arms of an `if` that is gone at the end (any condition: 13 tried). So size is worked out at two places in the source, which are joined later.
   Open: only pImage ($s0, in the game $t4). this gets $t4 here and $t6 in the game, so something is dealt out in front of this (priority 285: 4 uses, length 28) and takes $t4; pImage has 41.7 (2 uses, length 48).
   Next: pImage used in both arms too (its test, a copy), so that more uses count; which condition a person would write there (32-bit pictures, a picture of several transfers). */
int cVram::sendImage(const void *pImage, int psm, int bp, int bw, int w, int h, int flag, int type) {
    if (flag >= 0 && bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_TEX)) {
        return -1;
    }
    if (m_TransNum == TRANS_MAX) {
        return -1;
    }
    IMAGE_TRANS *p = &m_Trans[m_TransNum][Sys.m_FrameNo & 1];
    m_TransNum++;
    int pitch;
    switch (psm) {
    case SCE_GS_PSMCT32:
        pitch = w * 4;
        break;
    case SCE_GS_PSMT8:
        pitch = w;
        break;
    case SCE_GS_PSMT4:
        pitch = w / 2;
        break;
    default:
        return 0;
    }
    u32 size;
    u32 lines;
    u32 qwc;
    if (type) {
        size = pitch * h;
    } else {
        size = pitch * h;
    }
        lines = size / pitch;
        qwc = size / 16;
    p->next.dma = DMA_TAG_NEXT | 6 | DMA_ADDR(&p->ref);
    p->next.vif[1] = VIF1_DIRECT | 6;
    p->head.bitbltbuf.data = SCE_GS_SET_BITBLTBUF(0, 0, 0, bp, bw, psm);
    p->head.trxreg.data = SCE_GS_SET_TRXREG(w, h);
    p->head.imagetag.data = SCE_GIF_SET_TAG(qwc, 1, 0, 0, SCE_GIF_IMAGE, 0);
    p->ref.dma = DMA_TAG_REF | qwc | DMA_ADDR(pImage);
    p->ref.vif[1] = VIF1_DIRECT | qwc;
    if (type == TYPE_DEFAULT || type == TYPE_3) {
        OtManager.add(OT_TYPE_1, 14, p, &p->end);
    } else if (type == TYPE_COCKPIT) {
        OtManager.add(OT_TYPE_6, 8, p, &p->end);
    } else if (type == TYPE_ALPHA) {
        OtManager.add(OT_TYPE_1, 2, p, &p->end);
    }
    return 0;
}
