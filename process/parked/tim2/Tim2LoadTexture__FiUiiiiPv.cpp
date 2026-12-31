/* without -mvu0-use-vf0-vf15 this text matches, with it 75.8%. It was fitted to the shorter loops that the compiler takes without the option
   (tools/loops.py: the threshold is 79 now, it was 64), so an odd form in it may be wrong. Earlier texts: git log -p of the source file. */
void Tim2LoadTexture(int psm, u32 tbp, int tbw, int w, int h, void *pImage) {
    int line;
    switch (psm) {
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
        line = w * 4;
        break;
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        line = w * 2;
        break;
    case SCE_GS_PSMT8:
    case SCE_GS_PSMT8H:
        line = w;
        break;
    case SCE_GS_PSMT4:
    case SCE_GS_PSMT4HL:
    case SCE_GS_PSMT4HH:
        line = w / 2;
        break;
    default:
        line = 0;
        return;
    }
    /* no transfer is longer than TRANS_MAX, and each has whole lines */
    u32 rest = line * h;
    u32 max = (u32)(TRANS_MAX - line) / (u32)line * line;
    u32 y = 0;
    while (rest) {
        u32 size;
        u32 lines;
        sceDmaSync(SCE_DMA_GIF, 0, 0);
        if (rest < max) {
            lines = (rest + line - 1) / line;
            size = rest;
            rest = 0;
        } else {
            lines = (max + line - 1) / line;
            size = max;
            rest -= size;
        }
        u32 qwc = (size + 15) >> 4;
        u64 *p = (u64 *)SPR;
        u64 tag = DMA_TAG_CNT | 6;
        p[0] = tag;
        p[1] = 0;
        p += 2;
        p[0] = GIF_TAG(4, 0, 0, 1);
        p[1] = GIF_AD;
        p += 2;
        p[0] = (u64)tbp << 32 | (u64)tbw << 48 | (u64)psm << 56;
        p[1] = SCE_GS_BITBLTBUF;
        p += 2;
        p[0] = (u64)y << 48;
        p[1] = SCE_GS_TRXPOS;
        p += 2;
        p[0] = (u64)w | (u64)lines << 32;
        p[1] = SCE_GS_TRXREG;
        p += 2;
        p[0] = 0;
        p[1] = SCE_GS_TRXDIR;
        p += 2;
        p[0] = GIF_TAG(qwc | 0x8000, 0, 2, 0);
        p[1] = 0;
        p += 2;
        p[0] = (u64)(u32)pImage << 32 | qwc;
        p[1] = 0;
        sceDmaSend(SCE_DMA_GIF, (void *)(SPR | SCE_DMA_SPR));
        y += lines;
        pImage = (u8 *)pImage + size;
    }
}
