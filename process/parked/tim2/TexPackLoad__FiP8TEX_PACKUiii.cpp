/* first draft, 24%, 292 of 286 instructions; the meaning is complete. Open: the test of PSM (two beq, 0x13 first) and the order of the
   changes of tex0; the registers follow from them. Compared before TEX_WORK::image
   got its right place (0x30): measure again first */
#define GIF_TAG(nloop, eop, flg, nreg) ((u64)(nloop) | (u64)(eop) << 15 | (u64)(flg) << 58 | (u64)(nreg) << 60)
#define GIF_AD 0xE /* the register that takes data with the number of a register */

/* the start of a transfer, behind its tag */
struct TRANS_HEAD {
    u64 giftag[2];
    union {
        struct {
            u32 src;
            u32 dbp; /* the place, and the width and kind of pixels above it */
        } f;
        struct {
            u16 sbp;
            u16 sbw;
            u16 dbp;
            u16 dbw;
        } s;
    } bitbltbuf;
};

static inline void setNext(DMA_TAG *pTag, void *pNext) {
    pTag->tag = (u64)((u32)pNext & 0x0FFFFFFF) << 32 | DMA_NEXT;
    pTag->vif[0] = 0;
    pTag->vif[1] = 0;
}

static inline void setFlush(TEX_FLUSH *p) {
    p->tag.tag = DMA_END | 2;
    p->tag.vif[0] = 0;
    p->tag.vif[1] = VIF_DIRECT | 2;
    p->giftag[0] = GIF_TAG(1, 1, 0, 1);
    p->giftag[1] = GIF_AD;
    p->data = 0xFF;
    p->addr = SCE_GS_TEXFLUSH;
}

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
        sceGsTex0 tex0 = pTex->tex0;
        if (pTex->clutNum != 0) {
            if (tex0.PSM == SCE_GS_PSMT8 || tex0.PSM == SCE_GS_PSMT4) {
                p->clutNum = pTex->clutNum;
            } else {
                p->clutNum = 0;
            }
        }
        p->w = 1 << tex0.TW;
        p->h = 1 << tex0.TH;
        tex0.TBP0 = tex0.TBP0 + tbp;
        u16 clut = tex0.CBP;
        p->clutNo = clut + clutNo;
        p->num = num;
        p->size = pPack->w * pPack->h / 64;
        p->pImage = pImage;
        p->pClut = pClut;
        p->pPack = pPack;
        tex0.CBP = GetClutAddr(clutNo + clut);
        setClutLoad(tex0, option == 1);
        tex0.TCC = 1;
        p->tex0 = tex0;
        p->tex1 = pTex->tex1;
        pTex++;
    }
    if (!(pPack->num & TEX_PACK::READY)) {
        u8 *pBase = (u8 *)pImage;
        setNext(&pFirst->image.next, pImage);
        for (i = 0; i < pPack->imageNum; i++) {
            pImage->addr += (u32)pBase;
            pImage->vif[0] = VIF_FLUSH;
            pImage->vif[1] = pImage->qwc | VIF_DIRECT;
            ((TRANS_HEAD *)pImage->addr)->bitbltbuf.f.dbp += tbp;
            pImage++;
        }
        setNext((DMA_TAG *)pImage, &pFirst->image.tag);
        setFlush(&pFirst->image);
        pBase = (u8 *)pClut;
        setNext(&pFirst->clut.next, pClut);
        for (i = 0; i < pPack->clutNum; i++) {
            pClut->addr += (u32)pBase;
            pClut->vif[0] = VIF_FLUSH;
            pClut->vif[1] = pClut->qwc | VIF_DIRECT;
            TRANS_HEAD *pHead = (TRANS_HEAD *)pClut->addr;
            pHead->bitbltbuf.s.dbp = GetClutAddr(clutNo + pHead->bitbltbuf.s.dbp);
            pClut++;
        }
        setNext((DMA_TAG *)pClut, &pFirst->clut.tag);
        setFlush(&pFirst->clut);
        pPack->num |= TEX_PACK::READY;
    }
    FlushCache(0);
}
