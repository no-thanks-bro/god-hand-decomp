/* 28%, 142 of 149 instructions. Open: the game loads the address of every quadword of the scratchpad anew into $t2 (lui, ori) and keeps the
   BITBLTBUF value on the stack; it divides once in each arm of the test (ours: once behind it). Next: a pointer that is set for each quadword */
#define GIF_TAG(nloop, eop, flg, nreg) ((u64)(nloop) | (u64)(eop) << 15 | (u64)(flg) << 58 | (u64)(nreg) << 60)
#define GIF_AD 0xE /* the register that takes data with the number of a register */

#define SPR ((u64 *)0x70000000)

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
        return;
    }
    u32 rest = line * h;
    u32 max = (u32)(TRANS_MAX - line) / (u32)line * line;
    u64 y = 0;
    while (rest) {
        u32 size;
        u32 lines;
        sceDmaSync(SCE_DMA_GIF, 0, 0);
        if (rest < max) {
            size = rest;
            lines = (rest + line - 1) / line;
            rest = 0;
        } else {
            size = max;
            lines = (max + line - 1) / line;
            rest -= size;
        }
        u32 qwc = (size + 15) >> 4;
        SPR[0] = DMA_REF_NEXT | 6;
        SPR[1] = 0;
        SPR[2] = GIF_TAG(4, 0, 0, 1);
        SPR[3] = GIF_AD;
        SPR[4] = (u64)tbp << 32 | (u64)tbw << 48 | (u64)psm << 56;
        SPR[5] = SCE_GS_BITBLTBUF;
        SPR[6] = y << 48;
        SPR[7] = SCE_GS_TRXPOS;
        SPR[8] = (u64)w | (u64)lines << 32;
        SPR[9] = SCE_GS_TRXREG;
        SPR[10] = 0;
        SPR[11] = SCE_GS_TRXDIR;
        SPR[12] = GIF_TAG(qwc | 0x8000, 0, 2, 0);
        SPR[13] = 0;
        SPR[14] = (u64)(u32)pImage << 32 | qwc;
        SPR[15] = 0;
        y += lines;
        pImage = (u8 *)pImage + size;
        sceDmaSend(SCE_DMA_GIF, (void *)(0x70000000 | SCE_DMA_SPR));
    }
}
