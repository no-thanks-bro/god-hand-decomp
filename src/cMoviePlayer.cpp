#include <new>
#include "cMoviePlayer.h"
#include "Sys.h"
#include "cDir.h"
#include "cOtManager.h"
#include "display.h"
#include "eekernel.h"
#include "eeregs.h"
#include "libvu0.h"
#include "memory.h"
#include "moji.h"
#include "packet.h"
#include "sde_system.h"
#include "string.h"
#include "tim2.h"

/* the depth of a film */
#define MOVIE_Z 65500.0f

cMoviePlayer::cMoviePlayer() {
    m_Ply = 0;
    m_pWork = 0;
    m_pFrame = 0;
    m_pBuf = 0;
    m_pPicture = 0;
    m_pWork2 = 0;
}

void cMoviePlayer::Release() {
    if (m_Ply) {
        mwPlyStop(m_Ply);
    }
    Free();
}

void cMoviePlayer::Move() {
    if (!isUse()) {
        return;
    }
    if ((m_Flag & MOVIE_SET::FLAG_CAN_SKIP) && GetFrameNo() > FRAME_SKIP && (Sys.m_Key.m_Push & KEY_EVENT_SKIP)) {
        Stop();
    }
    m_Stat = mwPlyGetStat(m_Ply);
    if (m_Stat == STAT_PLAYEND) {
        m_Step = STEP_STOP;
    }
    if (m_pFrame == 0) {
        printf(32, 32, 0, 2, "pObj NULL");
    } else if (m_pFrame->bufadr) {
        printf(32, 32, 0, 2, "OK");
    } else {
        printf(32, 32, 0, 2, "bufadr NULL");
    }
    switch (m_Step) {
    case STEP_PLAY:
        GetFrame();
        if (m_pFrame->bufadr) {
            if (m_Flag & MOVIE_SET::FLAG_TIM2) {
                m_pPicture = m_pBuf + sizeof(TIM2_FILEHEADER) + sizeof(TIM2_PICTUREHEADER);
            } else {
                m_pPicture = m_pBuf;
            }
            switch (m_Compo) {
            case MWPLY_COMPO_AUTO:
            case MWPLY_COMPO_OPAQUE:
                if (m_Flag & MOVIE_SET::FLAG_CONVERT) {
                    if (m_BufFmt == MWPLY_BUF_LINE) {
                        mwPlyFxSetOutBufPitchHeight(m_Ply, m_pFrame->width * 4, m_pFrame->height);
                        mwPlyFxCnvFrmLine(m_Ply, m_pFrame, m_pPicture);
                    } else {
                        CopyPicture(m_pFrame->bufadr, m_pFrame->width, m_pFrame->height, m_pPicture, m_pFrame->width * 4, m_pFrame->height);
                    }
                } else {
                    m_pPicture = m_pFrame->bufadr;
                }
                break;
            case MWPLY_COMPO_ALPHA:
                if (m_Flag & MOVIE_SET::FLAG_CONVERT) {
                    mwPlyFxCnvFrmLine(m_Ply, m_pFrame, m_pPicture);
                } else {
                    mwPlyFxCnvFrmStrip(m_Ply, m_pFrame, m_pPicture);
                    u8 *pSrc = m_pFrame->bufadr;
                    u8 *pDst = (u8 *)((u32)m_pPicture | 0x30000000);
                    for (int i = 0; i < m_W / STRIP_W; i++) {
                        memcpy(pDst, pSrc, m_H * STRIP_W * 2);
                        pDst += m_H * STRIP_W * 2;
                        pSrc += m_H * STRIP_W * 4;
                    }
                }
                break;
            case MWPLY_COMPO_LUMI:
            case MWPLY_COMPO_41:
                if (m_Flag & MOVIE_SET::FLAG_CONVERT) {
                    mwPlyFxCnvFrmLine(m_Ply, m_pFrame, m_pPicture);
                } else {
                    mwPlyFxCnvFrmStrip(m_Ply, m_pFrame, m_pPicture);
                }
                break;
            case MWPLY_COMPO_101:
                memcpy((u8 *)((u32)m_pPicture | 0x30000000), m_pFrame->bufadr, m_W * m_H * 4);
                break;
            }
        }
        if (m_Flag & MOVIE_SET::FLAG_DRAW) {
            SetPicture();
        }
        if (m_Stat == STAT_DECEND && m_pFrame->bufadr == 0) {
            m_Step = STEP_STOP;
        }
        break;
    case STEP_STOP:
        if (m_Ply) {
            mwPlyStop(m_Ply);
        }
        m_Step = STEP_FREE;
    case STEP_FREE:
        Free();
        return;
    }
    if (m_VolTime > 0.0f) {
        m_Vol -= (m_Vol - m_VolStart * m_VolRate) / m_VolTime;
        m_VolTime -= 1.0f;
    } else {
        m_Vol = m_VolStart * m_VolRate;
    }
    if (m_Ply) {
        mwPlySetOutVol(m_Ply, deciBelTbl[(int)m_Vol]);
    }
}

int cMoviePlayer::Start(const MOVIE_SET *pSet) {
    if (isUse() == 1) {
        return 0;
    }
    strcpy(m_Path, pSet->path);
    if (Setup(pSet) == 0) {
        Release();
        return 0;
    }
    int file = Dir.getFileNo(m_Path, 0, 0);
    if (m_Flag & MOVIE_SET::FLAG_LOOP) {
        mwPlyStartAfsLp(m_Ply, 0, file);
    } else {
        mwPlyStartAfs(m_Ply, 0, file);
    }
    return 1;
}

int cMoviePlayer::Setup(const MOVIE_SET *pSet) {
    m_W = pSet->w;
    m_H = pSet->h;
    m_X = pSet->x;
    m_Y = pSet->y;
    m_DispW = pSet->dispW;
    m_DispH = pSet->dispH;
    m_Compo = pSet->compo;
    m_FileType = pSet->ftype;
    m_BufFmt = pSet->bufFmt;
    m_Bps = pSet->bps;
    m_FramePool = pSet->framePool;
    if (SdeSystemOutModeGet() == 2) {
        m_Vol = m_VolStart = pSet->volSurround;
    } else {
        m_Vol = m_VolStart = pSet->vol;
    }
    m_Flag = pSet->flag;
    m_FrameNo = -1;
    m_LastFrameNo = -1;
    m_VolRate = 1.0f;
    m_VolTime = 0.0f;
    if (Create() == 0) {
        return 0;
    }
    m_Step = STEP_PLAY;
    if (!(m_Flag & MOVIE_SET::FLAG_NO_PAUSE)) {
        mwPlyPause(m_Ply, 1);
    }
    return 1;
}

int cMoviePlayer::Create() {
    MWS_PLY_CPRM_SFD prm;
    memset(&prm, 0, sizeof(prm));
    prm.compo_mode = m_Compo;
    prm.ftype = m_FileType;
    prm.max_bps = m_Bps;
    prm.max_width = m_W;
    prm.max_height = m_H;
    prm.nfrm_pool_wk = m_FramePool;
    prm.max_stm = 1;
    prm.buffmt = m_BufFmt;
    prm.wksize = mwPlyCalcWorkCprmSfd(&prm);
    prm.work = 0;
    m_pFrame = (MWPLY_FRAME *)_MemoryAlloc(sizeof(MWPLY_FRAME), 128, *DefalutHeap());
    if (m_pFrame == 0) {
        Free();
        return 0;
    }
    memset(m_pFrame, 0, sizeof(MWPLY_FRAME));
    if (m_Flag & MOVIE_SET::FLAG_DRAW) {
        u32 size = ((m_W * 6 / STRIP_W + 38) / 16) << 8;
        for (int i = 0; i < PACKET_NUM; i++) {
            m_pPacket[i] = (u64 *)_MemoryAlloc(size, 128, *DefalutHeap());
            if (m_pPacket[i] == 0) {
                Free();
                return 0;
            }
            InvalidDCache(m_pPacket[i], (u8 *)m_pPacket[i] + size - 1);
        }
        InitPacket(0);
        InitPacket(1);
    }
    if (m_Flag & MOVIE_SET::FLAG_TIM2) {
        TIM2_FILEHEADER *pFile = (TIM2_FILEHEADER *)_MemoryAlloc(m_W * m_H * 4 + sizeof(TIM2_FILEHEADER) + sizeof(TIM2_PICTUREHEADER), 128, *DefalutHeap());
        m_pBuf = (u8 *)pFile;
        strncpy((char *)pFile->FileId, "TIM2", 4);
        pFile->FormatVersion = 4;
        pFile->FormatId = 0;
        pFile->Pictures = 1;
        TIM2_PICTUREHEADER *pPicture = (TIM2_PICTUREHEADER *)(pFile + 1);
        pPicture->TotalSize = m_W * m_H * 4 + sizeof(TIM2_PICTUREHEADER);
        pPicture->ClutSize = 0;
        pPicture->ImageSize = m_W * m_H * 4;
        pPicture->HeaderSize = sizeof(TIM2_PICTUREHEADER);
        pPicture->ClutColors = 0;
        pPicture->PictFormat = 0;
        pPicture->MipMapTextures = 1;
        pPicture->ClutType = TIM2_NONE;
        pPicture->ImageType = TIM2_RGB32;
        pPicture->ImageWidth = m_W;
        pPicture->ImageHeight = m_H;
        *(u64 *)&pPicture->GsTex0 = SCE_GS_SET_TEX0(0, Tim2CalcBufWidth(SCE_GS_PSMCT32, m_W), SCE_GS_PSMCT32, Tim2GetLog2(m_W), Tim2GetLog2(m_H), 1, 0, 0, 0, 0, 0, 0);
        pPicture->GsTex1 = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
        pPicture->GsRegs = 0;
        pPicture->GsTexClut = 0;
    } else if ((m_Flag & MOVIE_SET::FLAG_CONVERT) || m_BufFmt == MWPLY_BUF_LINE) {
        m_pBuf = (u8 *)_MemoryAlloc(m_W * m_H * 4, 128, *DefalutHeap());
    } else {
        m_pBuf = 0;
    }
    m_pPicture = 0;
    m_Ply = mwPlyCreateSofdec(&prm);
    if (m_Ply == 0) {
        Free();
        return 0;
    }
    if (m_Compo == MWPLY_COMPO_LUMI) {
        mwPlyFxSetLumiPrm(m_Ply, m_LumiMin, m_LumiMax, (m_Flag >> 4) & 1);
    }
    if (m_Flag & MOVIE_SET::FLAG_WORK) {
        func_003261F0();
        u32 size = mwPlyCalcWorkSst();
        m_pWork2 = _MemoryAlloc(size, 128, *DefalutHeap());
        if (m_pWork2 == 0) {
            return 1;
        }
        mwPlyAttachSst(m_Ply, m_pWork2, size);
    }
    return 1;
}

void cMoviePlayer::Free() {
    if (m_Flag & MOVIE_SET::FLAG_WORK) {
        if (m_Ply) {
            mwPlyDetachSst(m_Ply);
        }
        if (m_pWork2) {
            cHeap::owner(m_pWork2)->free(m_pWork2);
        }
        m_pWork2 = 0;
        func_00326208();
    }
    if (m_Ply) {
        mwPlyDestroy(m_Ply);
    }
    if (m_pWork) {
        cHeap::owner(m_pWork)->free(m_pWork);
    }
    if (m_pFrame) {
        cHeap::owner(m_pFrame)->free(m_pFrame);
    }
    if (m_pPacket[0]) {
        cHeap::owner(m_pPacket[0])->free(m_pPacket[0]);
    }
    if (m_pPacket[1]) {
        cHeap::owner(m_pPacket[1])->free(m_pPacket[1]);
    }
    if (m_pBuf) {
        cHeap::owner(m_pBuf)->free(m_pBuf);
    }
    m_Ply = 0;
    m_pWork = 0;
    m_pFrame = 0;
    m_pPacket[0] = 0;
    m_pPacket[1] = 0;
    m_pBuf = 0;
    m_pPicture = 0;
    memset(this, 0, sizeof(*this));
    m_LumiMin = 31;
    m_LumiMax = 100;
    m_FrameNo = -1;
    m_LastFrameNo = -1;
}

int cMoviePlayer::GetStat() {
    if (m_Ply == 0) {
        return 0;
    }
    m_Stat = mwPlyGetStat(m_Ply);
    return m_Stat;
}

int cMoviePlayer::GetFrame() {
    if (mwPlyGetFrm(m_Ply, &m_FrameNo, m_pFrame) == 1) {
        if (m_FrameNo != m_LastFrameNo) {
            if (m_LastFrameNo >= 0) {
                mwPlyRelFrm(m_Ply, m_LastFrameNo);
            }
            m_LastFrameNo = m_FrameNo;
        }
        return 1;
    }
    return 0;
}

int cMoviePlayer::GetFrameNo() {
    if (m_Ply == 0) {
        return 0;
    }
    return m_pFrame->fno;
}

void cMoviePlayer::Stop() {
    if (m_Ply) {
        m_Step = STEP_STOP;
    }
}

void cMoviePlayer::PauseOff() {
    if (m_Ply && mwPlyIsPause(m_Ply)) {
        mwPlyPause(m_Ply, 0);
    }
}

void cMoviePlayer::SetPicture() {
    if (m_pPicture == 0) {
        return;
    }
    int num = m_W / STRIP_W;
    PACKET_REG *p = (PACKET_REG *)m_pPacket[Sys.m_FrameNo & 1];
    int size = GetPictureH() * STRIP_W * 4;
    u8 *pSrc = m_pPicture;
    p += 4;
    for (int i = 0; i < num; i++) {
        p += 5;
        ((PACKET_TAG *)p)->setRef(pSrc + i * size, (u32)size / 16);
        p++;
    }
    p += 18;
    sceVu0FVECTOR pos[2];
    pos[0][0] = m_X;
    pos[0][1] = m_Y;
    pos[0][2] = MOVIE_Z;
    pos[0][3] = 1.0f;
    pos[1][0] = m_DispW + m_X;
    pos[1][1] = m_DispH + m_Y;
    pos[1][2] = MOVIE_Z;
    pos[1][3] = 1.0f;
    sceVu0IVECTOR corner[2];
    for (int i = ARRAY_NUM(pos); i != 0; i--) {
        sceVu0FTOI4Vector(corner[i - 1], pos[i - 1]);
        corner[i - 1][0] += (0x800 - DISPLAY_W / 2) * 16;
        corner[i - 1][1] += DISPLAY_TOP * 16;
    }
    OtManager.add(OT_TYPE_6, (0x400 - (corner[0][2] >> 8)) & 0xFFF, m_pPacket[Sys.m_FrameNo & 1], p);
}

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
    int num = w / STRIP_W;
    u8 *pSrc = m_pPicture;
    int addr = FILTER_ADDR;
    int size = h * STRIP_W * 4;

    /* the way of the picture into the memory of the GS */
    ((PACKET_TAG *)p)->set(DMA_TAG_CNT | 3, VIF1_FLUSH, VIF1_DIRECT | 3);
    p++;
    p->set(SCE_GIF_SET_TAG(2, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
    p++;
    p->set(SCE_GS_SET_BITBLTBUF(0, 0, 0, addr, bufW, SCE_GS_PSMCT32), SCE_GS_BITBLTBUF);
    p++;
    p->set(SCE_GS_SET_TRXREG(STRIP_W, h), SCE_GS_TRXREG);
    p++;
    for (int i = 0; i < num; i++) {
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
    p->set(SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS), SCE_GS_TEST_1);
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
    for (int i = ARRAY_NUM(pos); i != 0; i--) {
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

void cMoviePlayer::CopyPicture(u8 *pSrc, int w, int h, u8 *pDst, int pitch, int unused) {
    int numX = w / 16;
    int numY = h / 16;
    for (int x = 0; x < numX; x++) {
        u8 *pTo = pDst + x * 16 * 4;
        u8 *pFrom = pSrc + h * 16 * 4 * x;
        for (int y = 0; y < numY; y++) {
            CopyBlock(pTo, pFrom, w);
            pFrom += 16 * 16 * 4;
            pTo += pitch * 16;
        }
    }
}

/* 16 lines of 16 points, over the scratchpad */
void cMoviePlayer::CopyBlock(u8 *pDst, u8 *pSrc, int w) {
    *D_PCR = ~0x3FF;
    *D_STAT = 0x200;
    *D9_MADR = (u32)pSrc;
    *D9_QWC = 16 * 16 * 4 / 16;
    *D9_SADR = SPR;
    *D_PCR |= 0x200;
    *D9_CHCR = 0x101;
    WaitDma();
    for (int i = 0; i < 16; i++) {
        *D_PCR = ~0x3FF;
        *D_STAT = 0x100;
        *D8_MADR = (u32)(pDst + i * (w * 4));
        *D8_QWC = 16 * 4 / 16;
        *D8_SADR = SPR + i * 16 * 4;
        *D_PCR |= 0x100;
        *D8_CHCR = 0x100;
        WaitDma();
    }
}

void cMoviePlayer::WaitDma() {
    __asm__ __volatile__(
        "sync\n"
        "0:\n"
        "bc0f 0b\n"
        "nop");
}
