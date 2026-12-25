#include "tim2.h"
#include "include_asm.h"
#include "libdma.h"
#include "libgraph.h"

TEX_WORK TexWork[TEX_WORK_NUM];

enum {
    CLUT_ADDR = 0x1C00, /* the palettes lie from here on in the memory of the GS */
    CLUT_SIZE = 4
};

INCLUDE_ASM(Tim2Load__FUcP15TIM2_FILEHEADERUiUi);

int Tim2LoadImage(TIM2_PICTUREHEADER *ph, int tbp) {
    if (ph->MipMapTextures > 0) {
        static const int psmtbl[] = { SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMCT32, SCE_GS_PSMT4, SCE_GS_PSMT8 };
        int psm = psmtbl[ph->ImageType - 1];
        ph->GsTex0.PSM = psm;
        int w = ph->ImageWidth;
        int h = ph->ImageHeight;
        u8 *pImage = (u8 *)ph + ph->HeaderSize;
        int tbw = Tim2CalcBufWidth(psm, w);
        ph->GsTex0.TBP0 = tbp;
        ph->GsTex0.TBW = tbw;
        ph->GsTex0.TCC = 1;
        Tim2LoadTexture(psm, tbp, tbw, w, h, pImage);
        tbp += Tim2CalcBufSize(psm, w, h);
        if (ph->MipMapTextures > 1) {
            TIM2_MIPMAPHEADER *pm = (TIM2_MIPMAPHEADER *)(ph + 1);
            pImage = (u8 *)ph + ph->HeaderSize;
            for (int i = 1; i < ph->MipMapTextures; i++) {
                w = w / 2;
                h = h / 2;
                pImage += ((u32 *)(pm + 1))[i - 1];
                tbw = Tim2CalcBufWidth(psm, w);
                if (i < 4) {
                    pm->GsMiptbp1 |= (u64)(u32)tbp << ((i - 1) * 20);
                    pm->GsMiptbp1 |= (u64)tbw << ((i - 1) * 20 + 14);
                } else {
                    pm->GsMiptbp2 |= (u64)(u32)tbp << ((i - 4) * 20);
                    pm->GsMiptbp2 |= (u64)tbw << ((i - 4) * 20 + 14);
                }
                Tim2LoadTexture(psm, tbp, tbw, w, h, pImage);
                tbp += Tim2CalcBufSize(psm, w, h);
            }
        }
    }
    return tbp;
}

INCLUDE_ASM(Tim2LoadClut__FP18TIM2_PICTUREHEADERi);

INCLUDE_ASM(Tim2LoadTexture__FiUiiiiPv);

int Tim2CalcBufWidth(int psm, int w) {
    switch (psm) {
    case SCE_GS_PSMT8H:
    case SCE_GS_PSMT4HL:
    case SCE_GS_PSMT4HH:
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        return (w + 63) / 64;
    case SCE_GS_PSMT8:
    case SCE_GS_PSMT4:
        w = (w + 63) / 64;
        if (w & 1) {
            w++;
        }
        return w;
    }
    return 0;
}

int Tim2CalcBufSize(int psm, int w, int h) {
    switch (psm) {
    case SCE_GS_PSMT8H:
    case SCE_GS_PSMT4HL:
    case SCE_GS_PSMT4HH:
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
        return w * h / 64;
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        return w * h / 128;
    case SCE_GS_PSMT8:
        return w * h / 256;
    case SCE_GS_PSMT4:
        return w * h / 512;
    }
    return 0;
}

int Tim2GetLog2(int n) {
    int i;
    for (i = 31; i > 0; i--) {
        if (n & (1 << i)) {
            break;
        }
    }
    if (n > (1 << i)) {
        i++;
    }
    return i;
}

INCLUDE_ASM(TexPackLoad__FiP8TEX_PACKUiii);

void TexPackSend(int no) {
    TEX_WORK *p = &TexWork[no];
    if (p->type == TEX_WORK::TYPE_PACK) {
        sceDmaSync(SCE_DMA_GIF, 0, 0);
        sceDmaSend(SCE_DMA_GIF, p->pImage);
        sceDmaSync(SCE_DMA_GIF, 0, 0);
        sceDmaSend(SCE_DMA_GIF, p->pClut);
    }
}

int GetClutAddr(int no) {
    return CLUT_ADDR + no * CLUT_SIZE;
}
