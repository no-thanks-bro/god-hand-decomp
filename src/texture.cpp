#include "texture.h"
#include "Sys.h"
#include "bit.h"
#include "cOtManager.h"
#include "moji.h"
#include "mtx.h"
#include "vec.h"

void VecCopy(cVec &dst, const cVec &src) {
    sceVu0CopyVector(dst.v, src.v);
}

void VecSet(cVec &dst, f32 x, f32 y, f32 z) {
    dst.x = x;
    dst.y = y;
    dst.z = z;
    dst.w = 1.0f;
}

void VecAdd(cVec &dst, const cVec &a, const cVec &b) {
    dst.x = a.x + b.x;
    dst.y = a.y + b.y;
    dst.z = a.z + b.z;
    dst.w = 1.0f;
}

void VecSub(cVec &dst, const cVec &a, const cVec &b) {
    dst.x = a.x - b.x;
    dst.y = a.y - b.y;
    dst.z = a.z - b.z;
    dst.w = 1.0f;
}

void VecMul(cVec &dst, const cVec &a, const cVec &b) {
    dst.x = a.x * b.x;
    dst.y = a.y * b.y;
    dst.z = a.z * b.z;
    dst.w = 1.0f;
}

void VecRotVec(cVec &dst, const cVec &src, const cVec &rot, u8 order) {
    cMatrix mtx;
    MtxInitRotVec(mtx, rot, order);
    MtxMulVec(dst, mtx, src);
}

void VecRotY(cVec &dst, const cVec &src, f32 ang) {
    cMatrix mtx;
    MtxInitRotY(mtx, ang);
    MtxMulVec(dst, mtx, src);
}

void MtxMulVec(cVec &dst, const cMatrix &mtx, const cVec &src) {
    sceVu0ApplyMatrix(&dst.x, mtx, &src.x);
}

cVram::cVram() {
    m_StaticTbp = STATIC_TBP;
    m_StaticNum = 0;
    m_StaticClutNum = 0;
    m_StaticNo = 0;
}

inline void IMAGE_TRANS::init() {
    end.dma = DMA_TAG_END | 2;
    end.vif[0] = VIF1_NOP;
    end.vif[1] = VIF1_DIRECT | 2;
    giftag.data = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    giftag.addr = SCE_GIF_PACKED_AD;
    texflush.data = 0xFF;
    texflush.addr = SCE_GS_TEXFLUSH;
    next.vif[0] = VIF1_FLUSH;
    head.bitbltbuf.addr = SCE_GS_BITBLTBUF;
    head.trxpos.data = 0;
    head.trxpos.addr = SCE_GS_TRXPOS;
    head.trxreg.addr = SCE_GS_TRXREG;
    head.giftag.data = SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1);
    head.giftag.addr = SCE_GIF_PACKED_AD;
    head.trxdir.data = 0;
    head.trxdir.addr = SCE_GS_TRXDIR;
    head.imagetag.addr = 0;
    ref.vif[0] = VIF1_NOP;
}

void cVram::roomInit() {
    m_TransNum = 0;
    for (int i = TRANS_MAX; i != 0; i--) {
        IMAGE_TRANS *p = m_Trans[i - 1];
        p[0].init();
        p[1].init();
    }
}

void cVram::beginFrame() {
    printf(80, 88, 0, 5, "TexObj num:%d/%d", m_TexNum, TEX_MAX);
    printf(80, 96, 0, 5, "Textag:%d :: ClutTag:%d :: TotalTAG:%d/%d", m_ImageNum, m_ClutNum, m_ImageNum + m_ClutNum, TRANS_MAX / 2);
    printf(80, 112, 0, 5, "DEF   :T32 0x%08X::CLUT 0x%08X", m_Pos[0].tbp, m_Pos[0].cbp);
    printf(80, 120, 0, 5, "ALPHA :T32 0x%08X::CLUT 0x%08X", m_Pos[2].tbp, m_Pos[2].cbp);
    printf(80, 128, 0, 5, "COKPIT:T32 0x%08X::CLUT 0x%08X", m_Pos[1].tbp, m_Pos[1].cbp);
    m_Tbp = FRAME_TBP;
    m_Cbp = FRAME_CBP;
    m_TexNum = 0;
    m_Pos[0].tbp = FRAME_TBP;
    m_Pos[0].cbp = FRAME_CBP;
    m_Pos[1].tbp = FRAME_TBP;
    m_Pos[1].cbp = FRAME_CBP;
    m_Pos[2].tbp = FRAME_TBP;
    m_Pos[2].cbp = FRAME_CBP;
    m_TransNum = 0;
    const void *none = ENTRY_FREE;
    for (int i = ENTRY_MAX; i != 0; i--) {
        m_Entry[0][i - 1].pFile = none;
        m_Entry[1][i - 1].pFile = none;
        m_Entry[2][i - 1].pFile = none;
    }
    m_ImageNum = 0;
    m_ClutNum = 0;
}

int cVram::loadStatic(void *pFile, int kind) {
    int no = -1;
    if (pFile != 0) {
        if (kind == STATIC_TIM2) {
            Tim2Load(m_StaticNo, (TIM2_FILEHEADER *)pFile, m_StaticTbp, GetClutAddr(m_StaticClutNum));
            no = m_StaticNo;
            m_StaticNum++;
            m_StaticNo += TexWork[no].num;
            m_StaticClutNum += TexWork[no].clutNum;
            m_StaticTbp += TexWork[no].size;
        }
        if (kind == STATIC_PACK) {
            int found = findPack(pFile);
            if (found != -1) {
                no = found;
            } else {
                TexPackLoad(m_StaticNo, (TEX_PACK *)pFile, m_StaticTbp, m_StaticClutNum, 1);
                TexPackSend(m_StaticNo);
                no = m_StaticNo;
                m_StaticNum++;
                TEX_PACK *pLoaded = TexWork[no].pPack;
                m_StaticNo += TexWork[no].num;
                m_StaticClutNum += pLoaded->clutNum;
                m_StaticTbp += TexWork[no].size;
            }
        }
    }
    return no;
}

s16 cVram::findPack(const void *pPack) {
    int num = TEX_WORK_NUM;
    int no = 0;
    if (pPack == 0) {
        return 0;
    }
    do {
        if (TexWork[no].pPack == pPack) {
            return no;
        }
        no++;
        num--;
    } while (num != 0);
    return -1;
}

int cVram::sendPack(const TEX_PACK::TRANS *pTrans, int bp, int flag, int type) {
    if (flag >= 0 && bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_TEX)) {
        return -1;
    }
    if (m_TransNum == TRANS_MAX) {
        return -1;
    }
    IMAGE_TRANS *p = &m_Trans[m_TransNum][Sys.m_FrameNo & 1];
    m_TransNum++;
    const IMAGE_HEAD *pHead = (const IMAGE_HEAD *)pTrans->addr;
    p->next.dma = DMA_TAG_NEXT | 5 | DMA_ADDR(&p->ref);
    p->next.vif[1] = VIF1_DIRECT | 5;
    p->head.bitbltbuf = pHead->bitbltbuf;
    if (!(flag & SEND_CLUT)) {
        p->head.bitbltbuf.part[1] += bp;
    } else {
        p->head.bitbltbuf.part[1] = bp | 1 << 16;
    }
    p->head.trxreg = pHead->trxreg;
    p->ref.dma = ((pHead->imagetag.part[0] & 0x7FFF) + 1) | DMA_TAG_REF | DMA_ADDR(&pHead->imagetag);
    p->ref.vif[1] = ((pHead->imagetag.part[0] & 0x7FFF) + 1) | VIF1_DIRECT;
    if (type == TYPE_DEFAULT || type == TYPE_3) {
        OtManager.add(OT_TYPE_1, 14, p, &p->end);
    } else if (type == TYPE_COCKPIT) {
        OtManager.add(OT_TYPE_6, 8, p, &p->end);
    } else if (type == TYPE_ALPHA) {
        OtManager.add(OT_TYPE_1, 2, p, &p->end);
    }
    return 0;
}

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
    u32 size = pitch * h;
    u32 lines = size / pitch; /* not used */
    /* FAKE: the game divides by pitch twice and uses neither result; that the second one stood in this test, and the size behind it, is a guess */
    if (size % pitch) {
        size = pitch * h;
    }
    u32 qwc = size / 16;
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

int cVram::sendImage32(const void *pImage, int psm, int bp, int bw, int w, int h, int flag, int type) {
    if (flag >= 0 && bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_TEX)) {
        return -1;
    }
    if (m_TransNum == TRANS_MAX) {
        return -1;
    }
    IMAGE_TRANS *p = &m_Trans[m_TransNum][Sys.m_FrameNo & 1];
    m_TransNum++;
    w /= 2;
    if (psm == SCE_GS_PSMT4) {
        h /= 4;
    } else if (psm == SCE_GS_PSMT8) {
        h /= 2;
    }
    u32 qwc = (w * h) >> 2;
    p->next.dma = DMA_TAG_NEXT | 6 | DMA_ADDR(&p->ref);
    p->next.vif[1] = VIF1_DIRECT | 6;
    p->head.bitbltbuf.data = SCE_GS_SET_BITBLTBUF(0, 0, 0, bp, w / 64, SCE_GS_PSMCT32);
    p->head.trxreg.data = SCE_GS_SET_TRXREG(w, h);
    p->head.imagetag.data = SCE_GIF_SET_TAG(qwc, 1, 0, 0, SCE_GIF_IMAGE, 0);
    p->ref.dma = (DMA_TAG_REF | qwc) | DMA_ADDR(pImage);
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

u64 cVram::getTex0(int no) {
    return m_Tex0[no][Sys.m_FrameNo & 1].m_Data;
}

int cVram::load(const void *pTim2, int type) {
    ENTRY *pEntry = &m_Entry[0][ENTRY_MAX - 1];
    int *pTbp;
    int *pCbp;
    if (type == TYPE_COCKPIT) {
        pEntry = &m_Entry[1][ENTRY_MAX - 1];
        while (pEntry->pFile != ENTRY_FREE) {
            if (pEntry->pFile == pTim2) {
                return pEntry->no;
            }
            pEntry--;
        }
        if (pEntry == m_Entry[1]) {
            return 0;
        }
        pTbp = &m_Pos[1].tbp;
        pCbp = &m_Pos[1].cbp;
    } else if (type == TYPE_ALPHA) {
        pEntry = &m_Entry[2][ENTRY_MAX - 1];
        while (pEntry->pFile != ENTRY_FREE) {
            if (pEntry->pFile == pTim2) {
                return pEntry->no;
            }
            pEntry--;
        }
        if (pEntry == m_Entry[2]) {
            return 0;
        }
        pTbp = &m_Pos[2].tbp;
        pCbp = &m_Pos[2].cbp;
    } else {
        while (pEntry->pFile != ENTRY_FREE) {
            if (pEntry->pFile == pTim2) {
                return pEntry->no;
            }
            pEntry--;
        }
        if (pEntry == m_Entry[0]) {
            return 0;
        }
        pTbp = &m_Pos[0].tbp;
        pCbp = &m_Pos[0].cbp;
    }
    int no = m_TexNum;
    pEntry->pFile = pTim2;
    pEntry->tbp = *pTbp;
    pEntry->cbp = *pCbp;
    pEntry->no = m_TexNum;
    switch (getTexFileKind(pTim2)) {
    case TEX_FILE_TIM2:
        loadTim2((TIM2_FILEHEADER *)pTim2, pTbp, pCbp, type);
        break;
    case TEX_FILE_TIM2_32:
        loadTim2As32((TIM2_FILEHEADER *)pTim2, pTbp, pCbp, type);
        break;
    case TEX_FILE_PACK:
        loadPack((TEX_PACK *)pTim2, pTbp, pCbp, type);
        break;
    case TEX_FILE_SET:
        loadSet((TEX_SET *)pTim2, pTbp, pCbp, type);
        break;
    }
    return no;
}

int getTexFileKind(const void *pFile) {
    const char *id = (const char *)pFile;
    if (id[0] == 'T') {
        if (id[3] == '3') {
            if (id[5] == 6) {
                return TEX_FILE_TIM2_32;
            }
            return TEX_FILE_TIM2;
        }
        if (id[3] == '2') {
            return TEX_FILE_TIM2;
        }
        if (id[1] == 'M') {
            return TEX_FILE_SET;
        }
    }
    return TEX_FILE_PACK;
}

/* the place of a palette in the memory of the drawing hardware */
static inline u64 clutAddr(u64 no, const u32 &size) {
    return no * size;
}

void cVram::loadPack(TEX_PACK *pPack, int *pTbp, int *pCbp, int type) {
    u32 tbp = *pTbp;
    u32 cbp = *pCbp;
    TEX_PACK::TEX *pTex = pPack->tex;
    TEX_PACK::TRANS *pImage = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsImage);
    TEX_PACK::TRANS *pClut = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsClut);
    u32 num = pPack->num & ~TEX_PACK::READY;
    *pTbp += pPack->w * pPack->h / 64;
    *pCbp += num * 4;
    int frame = Sys.m_FrameNo & 1;
    for (u32 i = 0; i < num; i++) {
        sceGsTex0 tex0 = pTex->tex0;
        tex0.TBP0 += tbp;
        tex0.CBP = clutAddr(tex0.CBP, 4) + cbp;
        tex0.TCC = 1;
        m_Tex0[m_TexNum][frame].m_Data = *(u64 *)&tex0;
        m_TexNum++;
        pTex++;
    }
    if (!(pPack->num & TEX_PACK::READY)) {
        u32 base = (u32)pImage;
        for (u32 i = 0; i < pPack->imageNum; i++) {
            pImage->addr += base;
            pImage++;
        }
        base = (u32)pClut;
        for (u32 i = 0; i < pPack->clutNum; i++) {
            pClut->addr += base;
            pClut++;
        }
        pPack->num |= TEX_PACK::READY;
    }
    pImage = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsImage);
    pClut = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsClut);
    for (u32 i = 0; i < pPack->imageNum; i++) {
        sendPack(pImage, tbp, 0, type);
        m_ImageNum++;
        pImage++;
    }
    for (u32 i = 0; i < pPack->clutNum; i++) {
        sendPack(pClut, cbp, SEND_CLUT, type);
        cbp += 4;
        m_ClutNum++;
        pClut++;
    }
}

/* The register of a texture whose palette is the first of its place and is loaded anew. GUESS: the name */
static inline void setTex0(sceGsTex0 &tex0, int tbp, int tbw, int cbp) {
    tex0.TBP0 = tbp;
    tex0.TBW = tbw;
    tex0.TCC = 1;
    tex0.CPSM = 0;
    tex0.CSM = 0;
    tex0.CSA = 0;
    tex0.CLD = 1;
    tex0.CBP = cbp;
}

void cVram::loadTim2(TIM2_FILEHEADER *pFile, int *pTbp, int *pCbp, int type) {
    TIM2_PICTUREHEADER *pPh;
    if (pFile->FormatId == 0) {
        pPh = (TIM2_PICTUREHEADER *)((u8 *)pFile + 0x10);
    } else {
        pPh = (TIM2_PICTUREHEADER *)((u8 *)pFile + 0x80);
    }
    u32 num = pFile->Pictures;
    int tbp = *pTbp;
    int cbp = *pCbp;
    for (u32 i = 0; i < num; i++) {
        static const int psmtbl[] = { SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMCT32, SCE_GS_PSMT4, SCE_GS_PSMT8 };
        int psm = psmtbl[pPh->ImageType - 1];
        pPh->GsTex0.PSM = psm;
        int w = pPh->ImageWidth;
        int h = pPh->ImageHeight;
        u8 *pImage = (u8 *)pPh + pPh->HeaderSize;
        sceGsTex0 tex0 = pPh->GsTex0;
        int tbw = Tim2CalcBufWidth(psm, w);
        setTex0(tex0, tbp, tbw, cbp);
        u8 *pClut = (u8 *)pPh + pPh->HeaderSize + pPh->ImageSize;
        m_Tex0[m_TexNum][Sys.m_FrameNo & 1].m_Data = *(u64 *)&tex0;
        m_TexNum++;
        sendImage(pImage, psm, tbp, tbw, w, h, 0, type);
        m_ImageNum++;
        if (pPh->ImageType == TIM2_IDTEX8) {
            sendImage(pClut, SCE_GS_PSMCT32, cbp, 1, 16, 16, 0, type);
        } else if (pPh->ClutSize != 0x40) {
            sendImage(pClut, SCE_GS_PSMCT32, cbp, 1, 16, 16, 0, type);
        } else {
            sendImage(pClut, SCE_GS_PSMCT32, cbp, 1, 8, 2, 0, type);
        }
        cbp += 4;
        m_ClutNum++;
        tbp += pPh->ImageSize / 256;
        pPh++;
    }
    *pTbp = tbp;
    *pCbp = cbp;
}

void cVram::loadTim2As32(TIM2_FILEHEADER *pFile, int *pTbp, int *pCbp, int type) {
    static const int psmtbl[] = { SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMCT32, SCE_GS_PSMT4, SCE_GS_PSMT8 };
    TIM2_PICTUREHEADER *pPh = (TIM2_PICTUREHEADER *)(pFile + 1);
    int tbp = *pTbp;
    int cbp = *pCbp;
    int psm = psmtbl[pPh->ImageType - 1];
    pPh->GsTex0.PSM = psm;
    int w = pPh->ImageWidth;
    int h = pPh->ImageHeight;
    u8 *pImage = (u8 *)pPh + pPh->HeaderSize;
    sceGsTex0 tex0 = pPh->GsTex0;
    int tbw = Tim2CalcBufWidth(psm, w);
    setTex0(tex0, tbp, tbw, cbp);
    u8 *pClut = (u8 *)pPh + pPh->HeaderSize + pPh->ImageSize;
    m_Tex0[m_TexNum][Sys.m_FrameNo & 1].m_Data = *(u64 *)&tex0;
    m_TexNum++;
    sendImage32(pImage, psm, tbp, tbw, w, h, 0, type);
    m_ImageNum++;
    if (pPh->ImageType == TIM2_IDTEX8) {
        sendImage(pClut, SCE_GS_PSMCT32, cbp, 1, 16, 16, 0, type);
    } else if (pPh->ClutSize != 0x40) {
        sendImage(pClut, SCE_GS_PSMCT32, cbp, 1, 16, 16, 0, type);
    } else {
        sendImage(pClut, SCE_GS_PSMCT32, cbp, 1, 8, 2, 0, type);
    }
    m_ClutNum++;
    tbp += pPh->ImageSize / 256;
    cbp += 4;
    *pTbp = tbp;
    *pCbp = cbp;
}

void cVram::loadSet(TEX_SET *pSet, int *pTbp, int *pCbp, int type) {
    u32 *pOfs = pSet->ofs;
    int num = pSet->num;
    TIM2_FILEHEADER *pFile = (TIM2_FILEHEADER *)(pOfs[0] + (u32)pSet);
    u8 *pImage = (u8 *)pFile + num * 0x40;
    int tbp = *pTbp;
    int cbp = *pCbp;
    sendImage32(pImage, SCE_GS_PSMT4, tbp, 2, 128, (pSet->imageSize >> 13) << 7, 0, type);
    m_ImageNum++;
    u8 *pClut = pImage + pSet->imageSize;
    u8 i = 0;
    u8 rest = num;
    do {
        static const int psmtbl[] = { SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMCT32, SCE_GS_PSMT4, SCE_GS_PSMT8 };
        pFile = (TIM2_FILEHEADER *)(pOfs[i] + (u32)pSet);
        TIM2_PICTUREHEADER *pPh = (TIM2_PICTUREHEADER *)(pFile + 1);
        int psm = psmtbl[pPh->ImageType - 1];
        pPh->GsTex0.PSM = psm;
        sceGsTex0 tex0 = pPh->GsTex0;
        int tbw = Tim2CalcBufWidth(psm, pPh->ImageWidth);
        setTex0(tex0, tbp, tbw, cbp);
        u8 *pData = pClut;
        pClut += pPh->ClutSize;
        if (pPh->ImageType == TIM2_IDTEX8) {
            sendImage(pData, SCE_GS_PSMCT32, cbp, 1, 16, 16, 0, type);
        } else {
            sendImage(pData, SCE_GS_PSMCT32, cbp, 1, 8, 8, 0, type);
        }
        m_ClutNum++;
        cbp += 4;
        m_Tex0[m_TexNum][Sys.m_FrameNo & 1].m_Data = *(u64 *)&tex0;
        m_TexNum++;
        tbp += pPh->ImageSize / 256;
        i++;
        rest--;
    } while (rest != 0);
    *pTbp = tbp;
    *pCbp = cbp;
}

const void *cVram::getPicture(const void *pFile, u8 no) {
    if (getTexFileKind(pFile) == TEX_FILE_SET) {
        return (const void *)(((const TEX_SET *)pFile)->ofs[no] + (u32)pFile);
    }
    return pFile;
}

/* the next multiple of align, n itself if it is one. GUESS: the name */
static inline u32 alignUp(const u32 &n, const u32 &align) {
    return n + (align - n % align) % align;
}

int searchTexNo(const u32 *pFile, u64 name) {
    const TEX_SET *pSet = (const TEX_SET *)pFile;
    const u64 *pName = (const u64 *)alignUp((u32)&pSet->ofs[pSet->num], 8);
    if (getTexFileKind(pFile) != TEX_FILE_SET) {
        return -1;
    }
    for (int i = 0; i < pSet->num; i++) {
        if (pName[i] == name) {
            return i;
        }
    }
    return -1;
}

cVram cVram_work;
