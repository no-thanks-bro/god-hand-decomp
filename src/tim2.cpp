#include "tim2.h"
#include "eeregs.h"
#include "eekernel.h"
#include "libdma.h"
#include "libgraph.h"
#include "packet.h"
#include "Sys.h"

TEX_WORK TexWork[TEX_WORK_NUM];

enum {
    CLUT_ADDR = 0x1C00, /* the palettes lie from here on in the memory of the GS */
    CLUT_SIZE = 4,
    TRANS_MAX = 0x80000 /* bytes in one transfer */
};

void Tim2Load(u8 no, TIM2_FILEHEADER *pFile, u32 tbp, u32 cbp) {
    TIM2_PICTUREHEADER *ph = pFile->FormatId == 0 ? (TIM2_PICTUREHEADER *)((u8 *)pFile + 0x10) : (TIM2_PICTUREHEADER *)((u8 *)pFile + 0x80);
    int clutNo;
    if (cbp < CLUT_ADDR) {
        clutNo = (cbp - CLUT_ADDR) / 32;
        clutNo += ((cbp - CLUT_ADDR) % 32 - 4) / 8;
    } else {
        clutNo = (cbp - CLUT_ADDR) / 4 + 32;
    }
    for (u32 i = 0; i < pFile->Pictures; i++) {
        int start = tbp;
        tbp = Tim2LoadImage(ph, start);
        TexWork[no].clutNo = clutNo;
        clutNo = Tim2LoadClut(ph, clutNo);
        TexWork[no].used = 1;
        TexWork[no].type = TEX_WORK::TYPE_TIM2;
        TexWork[no].clutNum = 0;
        if (ph->ClutColors) {
            switch (ph->ImageType) {
            case TIM2_IDTEX4:
                TexWork[no].clutNum = (ph->ClutColors + 15) / 16;
                break;
            case TIM2_IDTEX8:
                TexWork[no].clutNum = (ph->ClutColors + 255) / 256;
                break;
            }
        }
        TexWork[no].size = tbp - start;
        TexWork[no].pImage = ph;
        TexWork[no].num = 1;
        TexWork[no].w = ph->ImageWidth;
        TexWork[no].h = ph->ImageHeight;
        *(u64 *)&TexWork[no].tex0 = *(u64 *)&ph->GsTex0;
        *(sceGsTex0 *)&TexWork[no].tex1 = *(sceGsTex0 *)&ph->GsTex1;
        no++;
        ph = (TIM2_PICTUREHEADER *)((u8 *)ph + ph->TotalSize);
    }
}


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

int Tim2LoadClut(TIM2_PICTUREHEADER *ph, int no) {
    if (ph->ClutType == TIM2_NONE) {
        return no;
    }
    int psm;
    if ((ph->ClutType & TIM2_CLUT_MASK) == TIM2_RGB16) {
        psm = SCE_GS_PSMCT16;
    } else if ((ph->ClutType & TIM2_CLUT_MASK) == TIM2_RGB24) {
        psm = SCE_GS_PSMCT24;
    } else {
        psm = SCE_GS_PSMCT32;
    }
    ph->GsTex0.CPSM = psm;
    ph->GsTex0.CSM = 0;
    ph->GsTex0.CSA = 0;
    ph->GsTex0.CLD = 1;
    ph->GsTex0.CBP = GetClutAddr(no);
    u128 *pClut = (u128 *)((u8 *)ph + ph->HeaderSize + ph->ImageSize);
    sceGsLoadImage image;
    int i;
    switch (ph->ClutType << 8 | ph->ImageType) {
    case (TIM2_RGB16 | TIM2_CLUT_COMPOUND) << 8 | TIM2_IDTEX4:
    case (TIM2_RGB24 | TIM2_CLUT_COMPOUND) << 8 | TIM2_IDTEX4:
    case (TIM2_RGB32 | TIM2_CLUT_COMPOUND) << 8 | TIM2_IDTEX4:
    case TIM2_RGB16 << 8 | TIM2_IDTEX8:
    case TIM2_RGB24 << 8 | TIM2_IDTEX8:
    case TIM2_RGB32 << 8 | TIM2_IDTEX8: {
        int size;
        switch (psm) {
        case SCE_GS_PSMCT32:
            size = 256 * 4;
            break;
        case SCE_GS_PSMCT16:
        case SCE_GS_PSMCT16S:
            size = 256 * 2;
            break;
        default:
            return no;
        }
        for (i = 0; i < ph->ClutColors; i += 256) {
            int h = ph->ClutColors - i < 256 ? (ph->ClutColors - i) / 16 : 16;
            sceGsSetDefLoadImage(&image, GetClutAddr(no), 1, psm, 0, 0, 16, h);
            if (!isFlag(Sys.m_Flag584, cSys::MASK584_INTERRUPT)) {
                FlushCache(0);
            } else {
                iFlushCache(0);
            }
            sceGsExecLoadImage(&image, pClut);
            sceGsSyncPath(0, 0);
            no++;
            pClut += size / 16;
        }
        return no;
    }
    case TIM2_RGB16 << 8 | TIM2_IDTEX4:
    case TIM2_RGB24 << 8 | TIM2_IDTEX4:
    case TIM2_RGB32 << 8 | TIM2_IDTEX4:
    case (TIM2_RGB16 | TIM2_CLUT_CSM2) << 8 | TIM2_IDTEX4:
    case (TIM2_RGB24 | TIM2_CLUT_CSM2) << 8 | TIM2_IDTEX4:
    case (TIM2_RGB32 | TIM2_CLUT_CSM2) << 8 | TIM2_IDTEX4:
    case (TIM2_RGB16 | TIM2_CLUT_CSM2) << 8 | TIM2_IDTEX8:
    case (TIM2_RGB24 | TIM2_CLUT_CSM2) << 8 | TIM2_IDTEX8:
    case (TIM2_RGB32 | TIM2_CLUT_CSM2) << 8 | TIM2_IDTEX8:
        for (i = 0; i < ph->ClutColors / 16; i++) {
            int row = i & 15;
            sceGsSetDefLoadImage(&image, GetClutAddr(no + i / 16), 1, psm, (i & 1) * 8, row >> 1 << 1, 8, 2);
            FlushCache(0);
            sceGsExecLoadImage(&image, pClut);
            sceGsSyncPath(0, 0);
            if ((ph->ClutType & TIM2_CLUT_MASK) == TIM2_RGB16) {
                pClut += 2; /* 16 colours */
            } else if ((ph->ClutType & TIM2_CLUT_MASK) == TIM2_RGB24) {
                pClut += 3;
            } else {
                pClut += 4;
            }
        }
        no += (ph->ClutColors + 255) / 256;
        break;
    }
    return no;
}

/* GUESS: the name. The part of the scratchpad that holds the packet */
#define GIF_TAG(nloop, eop, flg, nreg) ((u64)(nloop) | (u64)(eop) << 15 | (u64)(flg) << 58 | (u64)(nreg) << 60)
#define GIF_AD 0xE /* the register that takes data with the number of a register */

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
        p[0] = DMA_TAG_CNT | 6;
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
        p += 2;
        sceDmaSend(SCE_DMA_GIF, (void *)(SPR | SCE_DMA_SPR));
        y += lines;
        pImage = (u8 *)pImage + size;
    }
}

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

/* what a transfer begins with behind its giftag: the register BITBLTBUF */
union TRANS_REG {
    struct {
        u32 src;
        u32 dbp; /* the place, and the width and kind of pixels above it */
    } word;
    struct {
        u16 sbp;
        u16 sbw;
        u16 dbp;
        u16 dbw;
    } half;
};

/* mode 1, 2: the palette is loaded when it is not in the buffer 0, 1 already */
static inline void setClutLoad(sceGsTex0 &tex0, int mode) {
    switch (mode) {
    case 1:
        tex0.CLD = 4;
        break;
    case 2:
        tex0.CLD = 5;
        break;
    }
}

void TexPackLoad(int no, TEX_PACK *pPack, u32 tbp, int clutNo, int option) {
    TEX_WORK *pFirst = &TexWork[no + pPack->tex[0].no];
    TEX_PACK::TRANS *pImage = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsImage);
    TEX_PACK::TRANS *pClut = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsClut);
    u32 num = pPack->num & ~TEX_PACK::READY;
    TEX_PACK::TEX *pTex = pPack->tex;
    u32 i;
    for (i = 0; i < num; i++) {
        TEX_WORK *p = &TexWork[no + pTex->no];
        p->used = 1;
        p->type = TEX_WORK::TYPE_PACK;
        sceGsTex0 tex0;
        tex0 = pTex->tex0;
        if (pTex->clutNum != 0) {
            switch (tex0.PSM) {
            case SCE_GS_PSMT8:
                p->clutNum = pTex->clutNum;
                break;
            case SCE_GS_PSMT4:
                p->clutNum = pTex->clutNum;
                break;
            default:
                p->clutNum = 0;
                break;
            }
        }
        p->size = pPack->w * pPack->h / 64;
        p->w = 1 << tex0.TW;
        p->h = 1 << tex0.TH;
        tex0.TBP0 += tbp;
        p->clutNo = tex0.CBP + clutNo;
        p->num = num;
        p->pImage = pImage;
        p->pClut = pClut;
        p->pPack = pPack;
        tex0.CBP = GetClutAddr(clutNo + tex0.CBP);
        setClutLoad(tex0, option == 1);
        tex0.TCC = 1;
        p->tex0 = tex0;
        p->tex1 = pTex->tex1;
        pTex++;
    }
    if (!(pPack->num & TEX_PACK::READY)) {
        TRANS_REG *pReg;
        u8 *pBase;
        pFirst->image.next.tag = DMA_ADDR(pImage) | DMA_TAG_NEXT;
        pFirst->image.next.vif[0] = 0;
        pFirst->image.next.vif[1] = 0;
        pBase = (u8 *)pImage;
        for (i = 0; i < pPack->imageNum; i++) {
            pImage->addr += (u32)pBase;
            pImage->vif[0] = VIF1_FLUSH;
            pImage->vif[1] = pImage->qwc | VIF1_DIRECT;
            pReg = (TRANS_REG *)(pImage->addr + 0x10);
            pReg->word.dbp += tbp;
            pImage++;
        }
        ((DMA_TAG *)pImage)->tag = DMA_ADDR(&pFirst->image.tag) | DMA_TAG_NEXT;
        ((DMA_TAG *)pImage)->vif[0] = 0;
        ((DMA_TAG *)pImage)->vif[1] = 0;
        pFirst->image.tag.tag = DMA_TAG_END | 2;
        pFirst->image.tag.vif[0] = 0;
        pFirst->image.tag.vif[1] = VIF1_DIRECT | 2;
        pFirst->image.giftag[0] = GIF_TAG(1, 1, 0, 1);
        pFirst->image.giftag[1] = GIF_AD;
        pFirst->image.data = 0xFF;
        pFirst->image.addr = SCE_GS_TEXFLUSH;
        pBase = (u8 *)pClut;
        pFirst->clut.next.tag = DMA_ADDR(pClut) | DMA_TAG_NEXT;
        pFirst->clut.next.vif[0] = 0;
        pFirst->clut.next.vif[1] = 0;
        for (i = 0; i < pPack->clutNum; i++) {
            pClut->addr += (u32)pBase;
            pClut->vif[0] = VIF1_FLUSH;
            pClut->vif[1] = pClut->qwc | VIF1_DIRECT;
            pReg = (TRANS_REG *)(pClut->addr + 0x10);
            pReg->half.dbp = GetClutAddr(clutNo + pReg->half.dbp);
            pClut++;
        }
        ((DMA_TAG *)pClut)->tag = DMA_ADDR(&pFirst->clut.tag) | DMA_TAG_NEXT;
        ((DMA_TAG *)pClut)->vif[0] = 0;
        ((DMA_TAG *)pClut)->vif[1] = 0;
        pFirst->clut.tag.tag = DMA_TAG_END | 2;
        pFirst->clut.tag.vif[0] = 0;
        pFirst->clut.tag.vif[1] = VIF1_DIRECT | 2;
        pFirst->clut.giftag[0] = GIF_TAG(1, 1, 0, 1);
        pFirst->clut.giftag[1] = GIF_AD;
        pFirst->clut.data = 0xFF;
        pFirst->clut.addr = SCE_GS_TEXFLUSH;
        pPack->num |= TEX_PACK::READY;
    }
    FlushCache(0);
}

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
