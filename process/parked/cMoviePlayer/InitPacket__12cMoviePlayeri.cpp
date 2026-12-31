/* 95.01%, 341 of 341, only order: the load of FILTER_ADDR and the constants of the first tag (VIF1_DIRECT | 3) come later in the game, everything behind the loop is equal.
   Excluded: place of `addr` and `pSrc` (seven forms), s16 / u32 / u64 for w, h, bufW, addr, the tag written out or by a function with (qwc, flush).
   Also excluded (31 December 2026): FilterAddr(), addr and pSrc and size at every place among the first five packet steps (120), six orders and seven helper functions of the first tag,
   a variable of its own for it, empty loops around it, permute.py (6 minutes). In the game the whole first tag is written before the constant of the first SCE_GIF_SET_TAG is loaded. */
void cMoviePlayer::InitPacket(int no) {
    sceVu0FVECTOR pos[2];
    pos[0][0] = m_X;
    pos[0][1] = m_Y;
    pos[0][2] = MOVIE_Z;
    pos[0][3] = 1.0f;
    pos[1][0] = m_DispW + m_X;
    pos[1][1] = m_DispH + m_Y;
    pos[1][2] = MOVIE_Z;
    pos[1][3] = 1.0f;
    PACKET_REG *p = (PACKET_REG *)m_pPacket[no & 1];
    int w = m_W;
    int h = GetPictureH();
    int bufW = Tim2CalcBufWidth(SCE_GS_PSMCT32, w);
    u8 *pSrc = m_pPicture;
    int addr = FILTER_ADDR;

    /* the way of the picture into the memory of the GS */
    ((PACKET_TAG *)p)->set(DMA_TAG_CNT | 3, VIF1_FLUSH, VIF1_DIRECT | 3);
    p++;
    p->set(SCE_GIF_SET_TAG(2, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
    p++;
    p->set(SCE_GS_SET_BITBLTBUF(0, 0, 0, addr, bufW, SCE_GS_PSMCT32), SCE_GS_BITBLTBUF);
    p++;
    p->set(SCE_GS_SET_TRXREG(STRIP_W, h), SCE_GS_TRXREG);
    p++;
    int size = h * STRIP_W * 4;
    for (int i = 0; i < w / STRIP_W; i++) {
        ((PACKET_TAG *)p)->set(DMA_TAG_CNT | 4, VIF1_FLUSH, VIF1_DIRECT | 4);
        p++;
        p->set(SCE_GIF_SET_TAG(2, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
        p++;
        p->set(SCE_GS_SET_TRXPOS(0, 0, (u32)(i * STRIP_W), 0, 0), SCE_GS_TRXPOS);
        p++;
        p->set(0, SCE_GS_TRXDIR);
        p++;
        p->set(SCE_GIF_SET_TAG((u32)size / 16, 1, 0, 0, SCE_GIF_IMAGE, 0), 0);
        p++;
        ((PACKET_TAG *)p)->setRef(pSrc + i * size, (u32)size / 16);
        p++;
    }
    ((PACKET_TAG *)p)->set(DMA_TAG_CNT | 2, VIF1_NOP, VIF1_DIRECT | 2);
    p++;
    p->set(SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
    p++;
    p->set(0xFF, SCE_GS_TEXFLUSH);
    p++;

    /* the picture on the screen */
    ((PACKET_TAG *)p)->set(DMA_TAG_CNT | 14, VIF1_FLUSH, VIF1_DIRECT | 14);
    p++;
    p->set(SCE_GIF_SET_TAG(7, 0, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
    p++;
    p->set(0xFF, SCE_GS_TEXFLUSH);
    p++;
    p->set(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0), SCE_GS_ALPHA_1);
    p++;
    p->set(SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    p++;
    p->set(SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0), SCE_GS_CLAMP_1);
    p++;
    p->set(SCE_GS_SET_TEX0(addr, bufW, SCE_GS_PSMCT32, Tim2GetLog2(w), Tim2GetLog2(h), 1, 0, 0, 0, 0, 0, 0), SCE_GS_TEX0_1);
    p++;
    p->set(SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    p++;
    p->set(SCE_GS_SET_TEXA(0, 1, 0), SCE_GS_TEXA);
    p++;
    sceVu0IVECTOR corner[2];
    for (int i = 2; i != 0; i--) {
        sceVu0FTOI4Vector(corner[i - 1], pos[i - 1]);
        corner[i - 1][0] += (0x800 - DISPLAY_W / 2) * 16;
        corner[i - 1][1] += DISPLAY_TOP * 16;
    }
    p->set(SCE_GIF_SET_TAG(5, 1, 1, 0x156, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
    p++;
    p->set(SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 1), SCE_GS_RGBAQ);
    p++;
    p->set(SCE_GS_SET_UV(0, 0), SCE_GS_UV);
    p++;
    p->set(SCE_GS_SET_XYZ(corner[0][0], corner[0][1], corner[0][2] >> 4), SCE_GS_XYZ3);
    p++;
    p->set(w * 16 | h * 16 << 16, SCE_GS_UV);
    p++;
    p->set(SCE_GS_SET_XYZ(corner[1][0], corner[1][1], corner[1][2] >> 4), SCE_GS_XYZ2);
    p++;
    ((PACKET_TAG *)p)->set(DMA_TAG_END, VIF1_FLUSH, VIF1_NOP);
}

