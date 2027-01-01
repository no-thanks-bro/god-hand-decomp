#include "classCFILTER_TAG.h"
#include "bit.h"
#include "cCamera.h"
#include "cOtManager.h"
#include "display.h"
#include "eekernel.h"
#include "fpu.h"
#include "gp.h"
#include "mesh.h"
#include "moji.h"
#include "packet.h"
#include "stageData.h"
#include "Sys.h"
#include "texture.h"

enum {
    FILTER_CLUT_ADDR = 0x1C04 /* where the palettes of the filters lie in the memory of the GS. GUESS: the name */
};

/* one colour of a palette with the four parts n; eight and 64 of them in a row */
#define CLUT_LEVEL(n) ((n) * 0x01010101u)
#define CLUT_LEVEL_8(n) \
    CLUT_LEVEL(n), CLUT_LEVEL((n) + 1), CLUT_LEVEL((n) + 2), CLUT_LEVEL((n) + 3), \
    CLUT_LEVEL((n) + 4), CLUT_LEVEL((n) + 5), CLUT_LEVEL((n) + 6), CLUT_LEVEL((n) + 7)
#define CLUT_LEVEL_64(n) \
    CLUT_LEVEL_8(n), CLUT_LEVEL_8((n) + 8), CLUT_LEVEL_8((n) + 16), CLUT_LEVEL_8((n) + 24), \
    CLUT_LEVEL_8((n) + 32), CLUT_LEVEL_8((n) + 40), CLUT_LEVEL_8((n) + 48), CLUT_LEVEL_8((n) + 56)
/* the same with every eighth place left out; row n of eight colours, eight rows */
#define CLUT_SKIP_8(n) \
    0, CLUT_LEVEL((n) * 7 + 1), CLUT_LEVEL((n) * 7 + 2), CLUT_LEVEL((n) * 7 + 3), \
    CLUT_LEVEL((n) * 7 + 4), CLUT_LEVEL((n) * 7 + 5), CLUT_LEVEL((n) * 7 + 6), CLUT_LEVEL((n) * 7 + 7)
#define CLUT_SKIP_64(n) \
    CLUT_SKIP_8(n), CLUT_SKIP_8((n) + 1), CLUT_SKIP_8((n) + 2), CLUT_SKIP_8((n) + 3), \
    CLUT_SKIP_8((n) + 4), CLUT_SKIP_8((n) + 5), CLUT_SKIP_8((n) + 6), CLUT_SKIP_8((n) + 7)

int DISPLAY_W = 512;
f32 DISPLAY_WF = 512.0f;
int DISPLAY_TEX_W = 512;
int DISPLAY_H = 448;
f32 DISPLAY_HF = 448.0f;
int DISPLAY_PIC_H = 448;
int DISPLAY_TEX_H = 512;
f32 DISPLAY_TEX_HF = 512.0f;
f32 FILTER_HF = 256.0f;
int DISPLAY_OUT_W = 448;
int DISPLAY_OUT_H = 512;
u32 FILTER_ADDR = 0x2800;
u32 STENCIL_COCKPIT_ADDR = 0x3800;
int FILTER_H = 256;
int DISPLAY_TEX_TW = 9;
int FILTER_TH = 8;
int DISPLAY_TEX_TH = 9;
int DISPLAY_FULL_H = 448;
u32 FILTER_SIZE = 0x400;

/* GUESS: the names. The palettes of the filters of m_Flag */
u32 FilClutGray[FIL_CLUT_NUM] __attribute__((aligned(128))) = {
    CLUT_LEVEL_64(0), CLUT_LEVEL_64(64), CLUT_LEVEL_64(128), CLUT_LEVEL_64(192)
};
int FilUnused0 = 0; /* GUESS: the names of this one and of the others that nothing uses: FilUnused1, FilUnused2, FilNetStrip, FilNetPoint */
/* the palette behind the strength by the distance */
u32 FilClutDepth[FIL_CLUT_NUM] __attribute__((aligned(128))) = {
    CLUT_SKIP_64(0), CLUT_SKIP_64(8), CLUT_SKIP_64(16), CLUT_SKIP_64(24)
};
f32 FilUnused1 = 3.0f;
u32 FilClutAlphaLevel[FIL_CLUT_NUM] __attribute__((aligned(128))) = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    CLUT_LEVEL_64(128), CLUT_LEVEL_64(192)
};
u32 FilClutDepthLevel[FIL_CLUT_NUM] __attribute__((aligned(128))) = {
    CLUT_SKIP_64(0), CLUT_SKIP_64(8), CLUT_SKIP_64(16), CLUT_SKIP_64(24)
};
int FilUnused2 = 0x40;
/* a net of 5 x 5 points in one strip of triangles; 0x80: no triangle ends at this point */
u8 FilNetStrip[40] = {
    0, 5, 1, 6, 2, 7, 3, 8, 4, 9, 0x80 | 8, 14, 13, 19, 18, 24, 23, 0x80 | 18, 22, 17,
    21, 16, 20, 15, 0x80 | 16, 10, 11, 5, 6, 0x80 | 11, 7, 12, 8, 13, 0x80 | 12, 18, 17, 0x80 | 12, 16, 11
};

f32 FilNetPoint[25]; /* GUESS: nothing uses it; for the net of FilNetStrip */
u32 FilClutMade[FIL_CLUT_NUM] __attribute__((aligned(128))); /* the palette that makeClut fills for the filters */

void makeClut(CLUT_COLOR_SET_WORK *pSet, u32 *pClut, int mode, u32 color);

void classCFILTER_TAG::clear() {
    m_Work.m_Flag = 0;
    field_0x140a8 = 0;
    field_0x140ac = 0;
    field_0x140b0 = 0;
    field_0x140a4 = 0;
}

void classCFILTER_TAG::initialize() {
    m_pPacket = (u64 *)((u32)m_Packet | 0x20000000) + 2;
    m_pPacket2 = (u64 *)((u32)m_Packet2 | 0x20000000) + 2;
}

void classCFILTER_TAG::roomInit() {
    FILTER_FILE *pFile = (FILTER_FILE *)SearchData(Sys.m_pRoomData, "FI2", 0);

    field_0x140a8 = 0;
    field_0x140ac = 0;
    field_0x140b0 = 0;
    field_0x140a4 = 0;
    if (pFile) {
        m_File = *pFile;
        setRoomFilter(0);
        m_Work.m_MonoClut.m_ColorNum = 4;
        m_Work.m_MonoClut.m_Color[0].rgba = 0x10101010;
        m_Work.m_MonoClut.m_Color[1].rgba = 0x30303030;
        m_Work.m_MonoClut.m_Color[2].rgba = 0x40404040;
        m_Work.m_MonoClut.m_Color[3].rgba = 0xA0A0A0A0;
        m_Work.m_MonoClut.m_ColorPos[0] = 0;
        m_Work.m_MonoClut.m_ColorPos[1] = 80;
        m_Work.m_MonoClut.m_ColorPos[2] = 110;
        m_Work.m_MonoClut.m_ColorPos[3] = 255;
        m_Work.m_MonoClut.m_AlphaNum = 4;
        m_Work.m_MonoClut.m_Alpha[0].rgba = 0x80808080;
        m_Work.m_MonoClut.m_Alpha[1].rgba = 0x80808080;
        m_Work.m_MonoClut.m_Alpha[2].rgba = 0x80808080;
        m_Work.m_MonoClut.m_Alpha[3].rgba = 0x80808080;
        m_Work.m_MonoClut.m_AlphaPos[0] = 0;
        m_Work.m_MonoClut.m_AlphaPos[1] = 20;
        m_Work.m_MonoClut.m_AlphaPos[2] = 200;
        m_Work.m_MonoClut.m_AlphaPos[3] = 255;
        return;
    }
    m_Flag |= FLAG_NO_FILE;
    m_Work.m_AfterImageAlpha = 0x10;
    m_Work.field_0x011 = 0x20;
    m_Work.field_0x012 = 0x18;
    m_Work.m_DepthBlurNear = -2100.0f;
    m_Work.m_DepthBlurFar = 3000.0f;
    m_Work.m_BlurClut.m_ColorNum = 3;
    m_Work.m_BlurClut.m_Color[0].rgba = 0;
    m_Work.m_BlurClut.m_Color[1].rgba = 0;
    m_Work.m_BlurClut.m_Color[2].rgba = 0x90909090;
    m_Work.m_BlurClut.m_ColorPos[0] = 0;
    m_Work.m_BlurClut.m_ColorPos[1] = 120;
    m_Work.m_BlurClut.m_ColorPos[2] = 255;
    m_Work.m_BlurClut.m_AlphaNum = 3;
    m_Work.m_BlurClut.m_Alpha[0].rgba = 0;
    m_Work.m_BlurClut.m_Alpha[1].rgba = 0;
    m_Work.m_BlurClut.m_Alpha[2].rgba = 0x90909090;
    m_Work.m_BlurClut.m_AlphaPos[0] = 0;
    m_Work.m_BlurClut.m_AlphaPos[1] = 120;
    m_Work.m_BlurClut.m_AlphaPos[2] = 255;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG].m_ColorNum = 3;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG].m_Color[0].rgba = 0x80808080;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG].m_Color[1].rgba = 0x80808080;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG].m_Color[2].rgba = 0x80808080;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG].m_ColorPos[0] = 0;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG].m_ColorPos[1] = 100;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG].m_ColorPos[2] = 255;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG].m_AlphaNum = 3;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG].m_Alpha[0].rgba = 0;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG].m_Alpha[1].rgba = 0;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG].m_Alpha[2].rgba = 0x60606060;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG].m_AlphaPos[0] = 0;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG].m_AlphaPos[1] = 100;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG].m_AlphaPos[2] = 255;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_ColorNum = 5;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_Color[0].rgba = 0x80808080;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_Color[4].rgba = 0x80808080;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_Color[2].rgba = 0x8080F080;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_Color[3].rgba = 0x80808080;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_Color[1].rgba = 0x808080F0;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_ColorPos[0] = 0;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_ColorPos[4] = 100;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_ColorPos[2] = 150;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_ColorPos[3] = 200;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_ColorPos[1] = 255;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_AlphaNum = 4;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_Alpha[0].rgba = 0;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_Alpha[1].rgba = 0xFFFFFFFF;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_Alpha[2].rgba = 0x80808080;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_Alpha[3].rgba = 0xC0C0C0C0;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_AlphaPos[0] = 0;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_AlphaPos[1] = 50;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_AlphaPos[2] = 150;
    m_Work.m_Clut[FILTER_WORK::CLUT_COLOR].m_AlphaPos[3] = 255;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_ColorNum = 5;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_Color[0].rgba = 0x80808080;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_Color[1].rgba = 0x80808080;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_Color[2].rgba = 0x8080F080;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_Color[3].rgba = 0x80808080;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_Color[4].rgba = 0x80F08000;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_ColorPos[0] = 0;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_ColorPos[1] = 100;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_ColorPos[2] = 150;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_ColorPos[3] = 200;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_ColorPos[4] = 255;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_AlphaNum = 4;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_Alpha[0].rgba = 0;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_Alpha[1].rgba = 0xFFFFFFFF;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_Alpha[2].rgba = 0x80808080;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_Alpha[3].rgba = 0xC0C0C0C0;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_AlphaPos[0] = 0;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_AlphaPos[1] = 50;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_AlphaPos[2] = 150;
    m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR].m_AlphaPos[3] = 255;
    m_Work.m_Flag |= FILTER_WORK::FLAG_SEPIA | FILTER_WORK::FLAG_0x800;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_ColorNum = 4;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_Color[0].rgba = 0xFFFFFFFF;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_Color[1].rgba = 0xFFFFFFFF;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_Color[2].rgba = 0;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_Color[3].rgba = 0;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_ColorPos[0] = 0;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_ColorPos[1] = 7;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_ColorPos[2] = 25;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_ColorPos[3] = 255;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_AlphaNum = 4;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_Alpha[0].rgba = 0xFFFFFFFF;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_Alpha[1].rgba = 0xFFFFFFFF;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_Alpha[2].rgba = 0;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_Alpha[3].rgba = 0;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_AlphaPos[0] = 0;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_AlphaPos[1] = 7;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_AlphaPos[2] = 25;
    m_Work.m_Clut[FILTER_WORK::CLUT_3].m_AlphaPos[3] = 255;
    m_Work.m_MonoClut.m_ColorNum = 4;
    m_Work.m_MonoClut.m_Color[0].rgba = 0x20202B2B;
    m_Work.m_MonoClut.m_Color[1].rgba = 0x30203240;
    m_Work.m_MonoClut.m_Color[2].rgba = 0x806080A0;
    m_Work.m_MonoClut.m_Color[3].rgba = 0xFF608098;
    m_Work.m_MonoClut.m_ColorPos[0] = 0;
    m_Work.m_MonoClut.m_ColorPos[1] = 20;
    m_Work.m_MonoClut.m_ColorPos[2] = 200;
    m_Work.m_MonoClut.m_ColorPos[3] = 255;
    m_Work.m_MonoClut.m_AlphaNum = 4;
    m_Work.m_MonoClut.m_Alpha[0].rgba = 0x80808080;
    m_Work.m_MonoClut.m_Alpha[1].rgba = 0x80808080;
    m_Work.m_MonoClut.m_Alpha[2].rgba = 0x80808080;
    m_Work.m_MonoClut.m_Alpha[3].rgba = 0x80808080;
    m_Work.m_MonoClut.m_AlphaPos[0] = 0;
    m_Work.m_MonoClut.m_AlphaPos[1] = 20;
    m_Work.m_MonoClut.m_AlphaPos[2] = 200;
    m_Work.m_MonoClut.m_AlphaPos[3] = 255;
    m_Work.field_0x26c = 0x40;
    m_Work.m_DepthBlur2Near = 0;
    m_Work.m_DepthBlur2Far = 0;
    m_Work.m_BlurNum = 0;
    m_Work.m_BlurDist = 8;
    m_Work.field_0x274.m_ColorNum = 0;
    m_Work.field_0x274.m_AlphaNum = 3;
    m_Work.field_0x274.m_Alpha[0].rgba = 0x00FFFFFF;
    m_Work.field_0x274.m_Alpha[1].rgba = 0x70FFFFFF;
    m_Work.field_0x274.m_Alpha[2].rgba = 0xFF000000;
    m_Work.field_0x274.m_AlphaPos[0] = 0;
    m_Work.field_0x274.m_AlphaPos[1] = 120;
    m_Work.field_0x274.m_AlphaPos[2] = 255;
    for (u8 i = FILTER_FILE::ROOM_FILTER_NUM; i; i--) {
        saveFilter(&m_File.m_RoomFilter[i - 1], &m_Work);
    }
    saveFilter(&m_File.m_DefaultFilter, &m_Work);
}

void classCFILTER_TAG::onRoomInit() {
}

void classCFILTER_TAG::addReg(int no, u64 data) {
    m_pPacket[0] = data;
    m_pPacket[1] = no;
    m_pPacket += 2;
    m_RegNum++;
}

void classCFILTER_TAG::addSt(int no, f32 s, f32 t) {
    f32 *p = (f32 *)m_pPacket;

    p[0] = s;
    p[1] = t;
    m_pPacket[1] = no;
    m_pPacket += 2;
    m_RegNum++;
}

void classCFILTER_TAG::beginGif(u8 eop, u64 regs) {
    m_pGifTag = m_pPacket;
    m_GifEop = eop;
    m_GifRegs = regs;
    m_pPacket += 2;
    m_RegNum = 0;
}

void classCFILTER_TAG::endGif() {
    m_pGifTag[0] = SCE_GIF_SET_TAG(m_RegNum, m_GifEop, 0, 0, SCE_GIF_PACKED, 1);
    m_pGifTag[1] = m_GifRegs;
}

void classCFILTER_TAG::flush() {
    PACKET_TAG *pTag = (PACKET_TAG *)m_Packet;
    u32 qwc = ((((u32)m_pPacket & 0xFFFFFFF) - (u32)this) >> 4) - 1;

    u32 *pVif = pTag->vif;

    pTag->dma = DMA_TAG_END | qwc;
    pVif[0] = VIF1_FLUSH;
    pVif[1] = VIF1_NOP;
    if (qwc) {
        pVif[1] = VIF1_DIRECT | qwc;
    }
    OtManager.add(OT_TYPE_4, 4, this);
}

void classCFILTER_TAG::addReg2(int no, u64 data) {
    m_pPacket2[0] = data;
    m_pPacket2[1] = no;
    m_pPacket2 += 2;
    m_RegNum2++;
}

void classCFILTER_TAG::loadClut(int addr, u32 *pClut) {
    int num = 256;
    for (int i = 0; num; i++, num--) {
        FilClutCsm[i] = pClut[ClutCsmTbl[i]];
    }
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_BITBLTBUF, SCE_GS_SET_BITBLTBUF(0, 0, 0, addr, 1, 0));
    addReg(SCE_GS_TRXPOS, 0);
    addReg(SCE_GS_TRXREG, SCE_GS_SET_TRXREG(16, 16));
    addReg(SCE_GS_TRXDIR, 0);
    endGif();
    m_pPacket[0] = SCE_GIF_SET_TAG(64, 0, 0, 0, SCE_GIF_IMAGE, 0);
    m_pPacket[1] = 0;
    m_pPacket += 2;
    num = 128;
    for (int j = 0; num; j++, num--) {
        *m_pPacket = ((u64 *)FilClutCsm)[j];
        m_pPacket++;
    }
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    endGif();
}

/* color: the one of red, green and blue that becomes the strength */
void classCFILTER_TAG::loadClutAlpha(int addr, u32 *pClut, int color) {
    int num = 256;
    for (int i = 0; num; i++, num--) {
        FilClutCsm[i] = pClut[ClutCsmTbl[i]];
    }
    if (color == 0) {
        num = 256;
        for (int i = 0; num; i++, num--) {
            u32 rgb = FilClutCsm[i] & 0xFFFFFF;
            FilClutCsm[i] = rgb | (rgb & 0xFF) << 24;
        }
    }
    if (color == 1) {
        num = 256;
        for (int i = 0; num; i++, num--) {
            u32 rgb = FilClutCsm[i] & 0xFFFFFF;
            FilClutCsm[i] = rgb | (rgb & 0xFF00) << 16;
        }
    }
    if (color == 2) {
        num = 256;
        for (int i = 0; num; i++, num--) {
            u32 rgb = FilClutCsm[i] & 0xFFFFFF;
            FilClutCsm[i] = rgb | (rgb & 0xFF0000) << 8;
        }
    }
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_BITBLTBUF, SCE_GS_SET_BITBLTBUF(0, 0, 0, (u32)addr, 1, 0));
    addReg(SCE_GS_TRXPOS, 0);
    addReg(SCE_GS_TRXREG, SCE_GS_SET_TRXREG(16, 16));
    addReg(SCE_GS_TRXDIR, 0);
    endGif();
    m_pPacket[0] = SCE_GIF_SET_TAG(64, 0, 0, 0, SCE_GIF_IMAGE, 0);
    m_pPacket[1] = 0;
    m_pPacket += 2;
    num = 128;
    for (int j = 0; num; j++, num--) {
        *m_pPacket = ((u64 *)FilClutCsm)[j];
        m_pPacket++;
    }
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    endGif();
}

void classCFILTER_TAG::drawDepthAlpha() {
    cSys *pSys = &Sys;
    u32 frame;
    u32 disp;

    if (pSys->m_FrameNo & 1) { /* both branches do the same */
        frame = DISP_TEX_ADDR;
        disp = 0;
    } else {
        frame = DISP_TEX_ADDR;
        disp = 0;
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_COLCLAMP, 1);
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0));
    addReg(SCE_GS_TEXA, SCE_GS_SET_TEXA(0, 0, 0x80));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(2, 2, 2, 0, 0));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 1));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 0, DISPLAY_H));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(DISP_DEPTH_ADDR, DISPLAY_W / 64, SCE_GS_PSMZ16S, 9, DISPLAY_TEX_TW, 1, 1, 0, 0, 0, 0, 0));
    addReg(SCE_GS_TEX1_2, 0);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16 + 9, DISPLAY_H * 16 + 9));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 64, SCE_GS_PSMCT16, 0x3FFF));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 0, DISPLAY_H * 2));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 64, SCE_GS_PSMCT16, 9, DISPLAY_TEX_TW + 1, 1, 1, 0, 0, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H * 2));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + 8) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16 + 9, DISPLAY_H * 2 * 16 + 9));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W + 8) * 16, (DISPLAY_TOP + DISPLAY_H + DISPLAY_H) * 16, 0xFFFF));
    }
    int num;
    u32 no;
    for (no = 0, num = 0; no < FIL_CLUT_NUM; no++) {
        FilClutLevel[num] = no;
        FilClutWork[no] = num;
        if (no & 7) {
            num++;
        }
    }
    for (u32 i = 0; i < FIL_CLUT_NUM; i++) {
        FilClut[i] = FilClutLevel[(~i >> 3) & 0x1F] << 24;
    }
    for (int i = 0; i < FIL_CLUT_NUM; i++) {
        printf(8, 8, i / 32 * 0x70 + 0x20, (i % 32 + 5) * 8, 2, 0x80FFFFFF, "%02x:%08x", i, FilClut);
    }
    endGif();
    loadClut(FILTER_CLUT_ADDR, FilClut);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 1));
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFFFFFF));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 0, DISPLAY_H));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 64, SCE_GS_PSMT8H, 9, DISPLAY_TEX_TW, 1, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0x1BFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16 + 9, DISPLAY_H * 16 + 9));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0x1BFF));
    }
    for (u32 i = 0; i < FIL_CLUT_NUM; i++) {
        FilClutLow[i] = FilClutLevel[(FilClutWork[i] + 0x20) & 0xFF] << 24;
    }
    endGif();
    loadClut(FILTER_CLUT_ADDR, FilClutLow);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 64, SCE_GS_PSMT8H, 9, DISPLAY_TEX_TW, 1, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    for (int j = 1; j < 7; j++) {
        for (int i = 0; i < DISPLAY_W / 64; i++) {
            addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H - 1));
            addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
            addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, j * 0x400 - 1));
            addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16 + 9, DISPLAY_H * 16 + 9));
            addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, j * 0x400 - 1));
        }
    }
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(disp / 32, DISPLAY_TEX_W / 64, SCE_GS_PSMCT32, 0xFFFFFF));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 64, SCE_GS_PSMCT32, 9, DISPLAY_TEX_TW, 1, 1, 0, 0, 0, 0, 1));
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_TEX_W / 2) * 16, (0x800 - DISPLAY_PIC_H / 2) * 16));
    for (int i = 0; i < DISPLAY_TEX_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_PIC_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_TEX_W / 2) * 16, (0x800 - DISPLAY_PIC_H / 2) * 16, 0x1BFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16 + 9, DISPLAY_H * 16 + 9));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 + DISPLAY_TEX_W / 2) * 16, (0x800 + DISPLAY_PIC_H / 2) * 16, 0x1BFF));
    }
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
}

void classCFILTER_TAG::drawBlur() {
    cSys *pSys = &Sys;
    u32 frame;

    if (pSys->m_FrameNo & 1) { /* both branches do the same */
        frame = DISP_TEX_ADDR;
    } else {
        frame = DISP_TEX_ADDR;
    }
    f32 q = 1.0f;
    m_IsLarge = 0;
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 128, SCE_GS_PSMCT32, 0));
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(2, 2, 2, 0, 0));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 1));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 1, DISPLAY_H - 1));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(frame, DISPLAY_W / 64, SCE_GS_PSMCT32, 9, DISPLAY_TEX_TW, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    addReg(SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(0, 0, 0, 0, *(u32 *)&q));
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W * 16 + m_IsLarge * 18), (u32)(DISPLAY_H * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + DISPLAY_H / 2) * 16, 0xFFFF));
    }
    m_IsLarge ^= 1;
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((FILTER_ADDR + FILTER_SIZE) / 32, DISPLAY_W / 128, SCE_GS_PSMCT16, 0x3FFF));
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, 0x1FF, 0, 0x1FE));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 0, DISPLAY_H * 2));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 128, SCE_GS_PSMCT16, 8, FILTER_TH + 1, 1, 1, 0, 0, 0, 0, 0));
    addReg(SCE_GS_TEX1_2, 0);
    for (int i = 0; i < DISPLAY_W / 128; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, FILTER_H * 2 - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + 8) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W / 2 * 16 + 9, FILTER_H * 2 * 16 + 9));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 + 8) * 16, (DISPLAY_TOP + FILTER_H + FILTER_H) * 16, 0xFFFF));
    }
    makeClut(&m_Work.m_BlurClut, FilClutMade, 0, 0x80808080);
    endGif();
    loadClut(FILTER_CLUT_ADDR, FilClutMade);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 128, SCE_GS_PSMCT32, 0));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W / 2 - 1, 0, FILTER_H - 1));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(1, 2, 0, 2, 0));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W / 2 - 1, 0, DISPLAY_H / 2 - 1));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR + FILTER_SIZE, DISPLAY_W / 128, SCE_GS_PSMT8H, 8, FILTER_TH, 1, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W / 2 * 16 + m_IsLarge * 18), (u32)(DISPLAY_H / 2 * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + DISPLAY_H / 2) * 16, 0xFFFF));
    }
    m_IsLarge ^= 1;
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 1, DisplayW() / 2 - 1, 1, DisplayH() / 2 - 1));
    u16 dist = m_Work.m_BlurDist;
    copySmall(0, 2);
    clearSmall(1);
    copySmall(2, 1, dist, dist);
    m_IsLarge ^= 1;
    blendSmall(2, 1, -dist, dist, 0x40);
    m_IsLarge ^= 1;
    blendSmall(2, 1, -dist, -dist, 0x30);
    m_IsLarge ^= 1;
    blendSmall(2, 1, dist, -dist, 0x20);
    u32 num = m_Work.m_BlurNum;
    while (num--) {
        dist *= 2;
        copySmall(1, 2);
        clearSmall(1);
        copySmall(2, 1, dist, dist);
        m_IsLarge ^= 1;
        blendSmall(2, 1, -dist, dist, 0x40);
        m_IsLarge ^= 1;
        blendSmall(2, 1, -dist, -dist, 0x30);
        m_IsLarge ^= 1;
        blendSmall(2, 1, dist, -dist, 0x20);
    }
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR + FILTER_SIZE, DISPLAY_W / 128, SCE_GS_PSMCT32, 8, FILTER_TH, 0, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 32; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W / 2 * 16 + m_IsLarge * 18), (u32)((DISPLAY_H / 2 - 1) * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
    m_IsLarge ^= 1;
}

/* GUESS: the name. A small picture over itself, moved by x and y and weaker with the distance */
#define SPREAD_SMALL(from, to, x, y, dist) \
    copySmall(from, to); \
    alpha = (u32)(powf(0.95f, dist) * 128.0f); \
    m_IsLarge ^= 1; \
    addSmall(from, to, x, y, alpha)

void classCFILTER_TAG::drawCrossBlur() {
    CLUT_COLOR_SET_WORK set;
    cSys *pSys = &Sys;
    u32 frame;

    if (pSys->m_FrameNo & 1) { /* both branches do the same */
        frame = DISP_TEX_ADDR;
    } else {
        frame = DISP_TEX_ADDR;
    }
    f32 q = 1.0f;
    m_IsLarge = 0;
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 128, SCE_GS_PSMCT32, 0));
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(2, 2, 2, 0, 0));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 1));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 1, DISPLAY_H - 1));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(frame, DISPLAY_W / 64, SCE_GS_PSMCT32, 9, DISPLAY_TEX_TW, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    addReg(SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(0, 0, 0, 0, *(u32 *)&q));
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    for (int i = 0; i < DISPLAY_W / 128; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, FILTER_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W * 16 + m_IsLarge * 18), (u32)(DISPLAY_H * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + DISPLAY_H / 2) * 16, 0xFFFF));
    }
    m_IsLarge ^= 1;
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((FILTER_ADDR + FILTER_SIZE) / 32, DISPLAY_W / 128, SCE_GS_PSMCT16, 0x3FFF));
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, 0x1FF, 0, 0x1FE));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 0, DISPLAY_H * 2));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 128, SCE_GS_PSMCT16, 8, FILTER_TH + 1, 1, 1, 0, 0, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H * 2 - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + 8) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W / 2 * 16 + 9, FILTER_H * 2 * 16 + 9));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 + 8) * 16, (DISPLAY_TOP + FILTER_H + FILTER_H) * 16, 0xFFFF));
    }
    set.m_ColorNum = 3;
    set.m_Color[0].rgba = 0;
    set.m_Color[1].rgba = 0;
    set.m_Color[2].rgba = 0xFFFFFFFF;
    set.m_ColorPos[0] = 0;
    set.m_ColorPos[1] = 200;
    set.m_ColorPos[2] = 255;
    set.m_AlphaNum = 3;
    set.m_Alpha[0].rgba = 0;
    set.m_Alpha[1].rgba = 0;
    set.m_Alpha[2].rgba = 0xFFFFFFFF;
    set.m_AlphaPos[0] = 0;
    set.m_AlphaPos[1] = 200;
    set.m_AlphaPos[2] = 255;
    makeClut(&set, FilClutMade, 0, 0x80808080);
    endGif();
    loadClut(FILTER_CLUT_ADDR, FilClutMade);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 128, SCE_GS_PSMCT32, 0));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W / 2 - 1, 0, FILTER_H - 1));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(1, 2, 0, 2, 0));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W / 2 - 1, 0, DISPLAY_H / 2 - 1));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR + FILTER_SIZE, DISPLAY_W / 128, SCE_GS_PSMT8H, 8, FILTER_TH, 1, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 128; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, FILTER_H - 1));
        addSt(SCE_GS_ST, 0.0f, 0.0f);
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addSt(SCE_GS_ST, 1.0f, DISPLAY_HF / DISPLAY_TEX_HF);
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + DISPLAY_H / 2) * 16, 0xFFFF));
    }
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 1, DISPLAY_W / 2 - 1, 1, DISPLAY_H / 2 - 1));
    m_IsLarge ^= 1;
    u32 alpha;
    SPREAD_SMALL(0, 2, 0x40, 0, 4.0f);
    SPREAD_SMALL(2, 1, 0x80, 0, 8.0f);
    SPREAD_SMALL(1, 2, 0xC0, 0, 12.0f);
    SPREAD_SMALL(2, 1, 0x100, 0, 16.0f);
    SPREAD_SMALL(1, 2, 0x140, 0, 20.0f);
    copySmall(2, 3);
    SPREAD_SMALL(0, 2, 0, 0x40, 4.0f);
    SPREAD_SMALL(2, 1, 0, 0x80, 8.0f);
    SPREAD_SMALL(1, 2, 0, 0xC0, 12.0f);
    SPREAD_SMALL(2, 1, 0, 0x100, 16.0f);
    SPREAD_SMALL(1, 2, 0, 0x140, 20.0f);
    addSmall(2, 3, 0, 0, 0x80);
    SPREAD_SMALL(0, 2, -0x40, 0, 4.0f);
    SPREAD_SMALL(2, 1, -0x80, 0, 8.0f);
    SPREAD_SMALL(1, 2, -0xC0, 0, 12.0f);
    SPREAD_SMALL(2, 1, -0x100, 0, 16.0f);
    SPREAD_SMALL(1, 2, -0x140, 0, 20.0f);
    addSmall(2, 3, 0, 0, 0x80);
    SPREAD_SMALL(0, 2, 0, -0x40, 4.0f);
    SPREAD_SMALL(2, 1, 0, -0x80, 8.0f);
    SPREAD_SMALL(1, 2, 0, -0xC0, 12.0f);
    SPREAD_SMALL(2, 1, 0, -0x100, 16.0f);
    SPREAD_SMALL(1, 2, 0, -0x140, 20.0f);
    addSmall(2, 3, 0, 0, 0x80);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR + FILTER_SIZE * 3, DISPLAY_W / 128, SCE_GS_PSMCT32, 8, 8, 0, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W / 2 * 16 + m_IsLarge * 18), (u32)(DISPLAY_H / 2 * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
    m_IsLarge ^= 1;
}

void classCFILTER_TAG::drawColorClut() {
    cSys *pSys = &Sys;
    u32 frame;

    if (pSys->m_FrameNo & 1) { /* both branches do the same */
        frame = DISP_TEX_ADDR;
    } else {
        frame = DISP_TEX_ADDR;
    }
    m_IsLarge = 0;
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 64, SCE_GS_PSMCT16, 0x3FFF));
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 0, DISPLAY_H * 2));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(frame, DISPLAY_W / 64, SCE_GS_PSMCT16, 9, DISPLAY_TEX_TW + 1, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, 1));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H * 2 - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + 8) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16 + 9, DISPLAY_H * 2 * 16 + 9));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W + 8) * 16, (DISPLAY_TOP + DISPLAY_H + DISPLAY_H) * 16, 0xFFFF));
    }
    m_IsLarge ^= 1;
    makeClut(&m_Work.m_Clut[FILTER_WORK::CLUT_COLOR], FilClutMade, 0, 0x80808080);
    endGif();
    loadClutAlpha(FILTER_CLUT_ADDR, FilClutMade, 0);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFFFFFF00));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(1, 2, 0, 2, 0));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 64, SCE_GS_PSMT8H, 9, DISPLAY_TEX_TW, 1, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W * 16 + m_IsLarge * 18), (u32)(DISPLAY_H * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
    endGif();
    loadClutAlpha(FILTER_CLUT_ADDR, FilClutMade, 1);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFFFF00FF));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(1, 2, 0, 2, 0));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 64, SCE_GS_PSMT8H, 9, DISPLAY_TEX_TW, 1, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W * 16 + m_IsLarge * 18), (u32)(DISPLAY_H * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
    endGif();
    loadClutAlpha(FILTER_CLUT_ADDR, FilClutMade, 2);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF00FFFF));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(1, 2, 0, 2, 0));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 64, SCE_GS_PSMT8H, 9, DISPLAY_TEX_TW, 1, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W * 16 + m_IsLarge * 18), (u32)(DISPLAY_H * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
    m_IsLarge ^= 1;
}

void classCFILTER_TAG::drawColorClut2() {
    cSys *pSys = &Sys;
    u32 frame;
    u32 disp;

    if (pSys->m_FrameNo & 1) { /* both branches do the same */
        frame = DISP_TEX_ADDR;
        disp = 0;
    } else {
        frame = DISP_TEX_ADDR;
        disp = 0;
    }
    m_IsLarge = 0;
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    makeClut(&m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR], FilClutMade, 1, 0x80808080);
    endGif();
    loadClutAlpha(FILTER_CLUT_ADDR, FilClutMade, 0);
    beginGif(0, SCE_GIF_PACKED_AD);
    f32 q = 1.0f;
    addReg(SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, *(u32 *)&q));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 1));
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFFFFFF00));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(1, 2, 0, 2, 0));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(disp, DISPLAY_TEX_W / 64, SCE_GS_PSMT8H, 9, DISPLAY_TEX_TW, 1, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    addReg(SCE_GS_TEX1_2, 0);
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_TEX_W * 16 + 9, DISPLAY_PIC_H * 16 + 9));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
    endGif();
    loadClutAlpha(FILTER_CLUT_ADDR, FilClutMade, 1);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFFFF00FF));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(disp, DISPLAY_TEX_W / 64, SCE_GS_PSMT8H, 9, DISPLAY_TEX_TW, 1, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_TEX_W * 16 + 9, DISPLAY_PIC_H * 16 + 9));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
    endGif();
    loadClutAlpha(FILTER_CLUT_ADDR, FilClutMade, 2);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF00FFFF));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(disp, DISPLAY_TEX_W / 64, SCE_GS_PSMT8H, 9, DISPLAY_TEX_TW, 1, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_TEX_W * 16 + 9, DISPLAY_PIC_H * 16 + 9));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
    m_IsLarge ^= 1;
}

void classCFILTER_TAG::drawAlphaClut() {
    cSys *pSys = &Sys;
    u32 frame;
    u32 disp;

    if (pSys->m_FrameNo & 1) { /* both branches do the same */
        frame = DISP_TEX_ADDR;
        disp = 0;
    } else {
        frame = DISP_TEX_ADDR;
        disp = 0;
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0));
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(2, 2, 2, 0, 0));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 1));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(disp, DISPLAY_TEX_W / 64, SCE_GS_PSMCT32, 9, DISPLAY_TEX_TW, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, 0);
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H - 1));
        addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_TEX_W * 16 + 9, DISPLAY_PIC_H * 16 + 9));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
    makeClut(&m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG], FilClutMade, 1, 0);
    endGif();
    loadClut(FILTER_CLUT_ADDR, FilClutMade);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_TEXA, SCE_GS_SET_TEXA(0, 0, 0x80));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 64, SCE_GS_PSMT8H, 9, DISPLAY_TEX_TW, 1, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    for (int i = 0; i < DISPLAY_W / 32; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(0, 0));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16, DISPLAY_H * 16));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
}

/* GUESS: the name. The distance from the camera that belongs to a depth of the Z buffer */
static inline f32 calcDepthDist(const cCamera *pCam, int z) {
    f32 zMax = 2031585.0f / (2.0f * pCam->m_Fov) * 2.0f;
    f32 zMin = 1.0f;
    f32 a = -(zMax * 0.1f - zMin * 600.0f) / (600.0f - 0.1f);
    f32 b = (zMax - zMin) * 600.0f * 0.1f / (600.0f - 0.1f);
    return b / (z - a);
}

/* GUESS: the name. A number below zero gives 0 */
static inline u32 ftou(f32 x) {
    return x < 0.0f ? 0 : ftoi(x);
}

void classCFILTER_TAG::drawDepthBlur() {
    u32 clut[256];
    cSys *pSys = &Sys;
    u32 frame;
    u32 disp;
    int half; /* GUESS: the name; moves the picture for the second half picture, now it never does */

    if (pSys->m_FrameNo & 1) { /* both branches do the same */
        frame = DISP_TEX_ADDR;
        disp = 0;
    } else {
        frame = DISP_TEX_ADDR;
        disp = 0;
    }
    if (pSys->m_Field) { /* both branches do the same */
        half = 0;
    } else {
        half = 0;
    }
    for (int i = 256; i; i--) {
        u32 alpha = (FilClutDepth[i - 1] >> 24) / 2;
        f32 rate;
        /* GUESS: the formula; the game still reads alpha for it, but the result is thrown away */
        rate = 1.0f - alpha / 255.0f;
        alpha = (u32)((1.0f - rate * rate * rate) * 255.0f);
        alpha = 0;
        f32 dist = calcDepthDist(CamWork(), (0xE0 - (FilClutDepth[i - 1] >> 24)) << 5);
        f32 nearDist = m_Work.m_DepthBlurNear;
        f32 farDist = m_Work.m_DepthBlurFar;
        if (nearDist < dist) {
            alpha = ftou((dist - nearDist) * (128.0f / (farDist - nearDist))) + 1;
            if (alpha > 0x80) {
                alpha = 0x80;
            }
        }
        clut[i - 1] = (FilClutDepth[i - 1] & 0xFFFFFF) | alpha << 24;
    }
    endGif();
    loadClut(FILTER_CLUT_ADDR, clut);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(1, 1, 0x3F0, 0, 0x3F0, 0));
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 128, SCE_GS_PSMCT32, 0xFFFFFF));
    addReg(SCE_GS_TEXA, SCE_GS_SET_TEXA(0, 0, 0x80));
    addReg(SCE_GS_TEX1_2, 0);
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(disp, DISPLAY_TEX_W / 64, SCE_GS_PSMT8H, 9, DISPLAY_TEX_TW, 1, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    for (int i = 0; i < DISPLAY_W / 128; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, FILTER_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_TEX_W * 16 + 8, DISPLAY_PIC_H * 16 + 8));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + FILTER_H) * 16, 0xFFFF));
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 128, SCE_GS_PSMCT32, 0xFF000000));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 1));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(frame, DISPLAY_W / 64, SCE_GS_PSMCT32, 9, DISPLAY_TEX_TW, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16 + 8, DISPLAY_H * 16 + 8));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + FILTER_H) * 16, 0xFFFF));
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((FILTER_ADDR + FILTER_SIZE) / 32, DISPLAY_W / 128, SCE_GS_PSMCT32, 0));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 1));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 128, SCE_GS_PSMCT32, 8, FILTER_TH, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
        addReg(SCE_GS_UV, SCE_GS_SET_UV(0, 0));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W / 2 * 16, FILTER_H * 16));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + FILTER_H) * 16, 0xFFFF));
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16 + half));
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 128, SCE_GS_PSMCT32, 0));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 1));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR + FILTER_SIZE, DISPLAY_W / 128, SCE_GS_PSMCT32, 8, FILTER_TH, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
        addReg(SCE_GS_UV, SCE_GS_SET_UV(0, 0));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W / 2 * 16, FILTER_H * 16));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + FILTER_H) * 16, 0xFFFF));
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 128, SCE_GS_PSMCT32, 8, FILTER_TH, 1, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    for (int i = 0; i < DISPLAY_W / 32; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(16, 16));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W / 2 * 16 + 16, FILTER_H * 16 + 16));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
}

void classCFILTER_TAG::drawAfterImage() {
    cSys *pSys = &Sys;
    u32 frame;

    if (pSys->m_FrameNo & 1) { /* both branches do the same */
        frame = DISP_TEX_ADDR;
    } else {
        frame = DISP_TEX_ADDR;
    }

    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 1, 2, 1, m_Work.m_AfterImageAlpha));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(DISPLAY_PAGE, DISPLAY_TEX_W / 64, DISPLAY_PSM, 9, DISPLAY_TEX_TH, 0, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_TEX_W - 1, 0, DISPLAY_PIC_H - 1));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 1));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    for (int i = 0; i < DISPLAY_W / 32; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(0, 0));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_TEX_W * 16, DISPLAY_PIC_H * 16));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
}

void classCFILTER_TAG::copySmall(int from, int to) {
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((FILTER_ADDR + FILTER_SIZE * to) / 32, DISPLAY_W / 128, SCE_GS_PSMCT32, 0));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR + FILTER_SIZE * from, DISPLAY_W / 128, SCE_GS_PSMCT32, 8, FILTER_TH, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W / 2 * 16 + m_IsLarge * 18), (u32)(DISPLAY_H / 2 * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + DISPLAY_H / 2) * 16, 0xFFFF));
    }
    m_IsLarge ^= 1;
}

void classCFILTER_TAG::clearSmall(int to) {
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((FILTER_ADDR + FILTER_SIZE * to) / 32, DISPLAY_W / 128, SCE_GS_PSMCT32, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + FILTER_H) * 16, 0xFFFF));
    }
}

void classCFILTER_TAG::copySmall(int from, int to, int x, int y) {
    y >>= 1;
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((FILTER_ADDR + FILTER_SIZE * to) / 32, DISPLAY_W / 128, SCE_GS_PSMCT32, 0));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR + FILTER_SIZE * from, DISPLAY_W / 128, SCE_GS_PSMCT32, 8, FILTER_TH, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 128; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, FILTER_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16 + x, DISPLAY_TOP * 16 + y, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W / 2 * 16 + m_IsLarge * 18), (u32)(DISPLAY_H / 2 * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16 + x, (DISPLAY_TOP + DISPLAY_H / 2) * 16 + y, 0xFFFF));
    }
    m_IsLarge ^= 1;
}

void classCFILTER_TAG::blendSmall(int from, int to, int x, int y, int alpha) {
    y >>= 1;
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((FILTER_ADDR + FILTER_SIZE * to) / 32, DISPLAY_W / 128, SCE_GS_PSMCT32, 0));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 1, 2, 1, alpha));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR + FILTER_SIZE * from, DISPLAY_W / 128, SCE_GS_PSMCT32, 8, FILTER_TH, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16 + x, DISPLAY_TOP * 16 + y, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W / 2 * 16 + m_IsLarge * 18), (u32)(DISPLAY_H / 2 * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16 + x, (DISPLAY_TOP + DISPLAY_H / 2) * 16 + y, 0xFFFF));
    }
    m_IsLarge ^= 1;
}

void classCFILTER_TAG::addSmall(int from, int to, int x, int y, int alpha) {
    y >>= 1;
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((FILTER_ADDR + FILTER_SIZE * to) / 32, DISPLAY_W / 128, SCE_GS_PSMCT32, 0));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 2, 2, 1, alpha));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR + FILTER_SIZE * from, DISPLAY_W / 128, SCE_GS_PSMCT32, 8, FILTER_TH, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 128; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, FILTER_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16 + x, DISPLAY_TOP * 16 + y, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W / 2 * 16 + m_IsLarge * 18), (u32)(DISPLAY_H / 2 * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16 + x, (DISPLAY_TOP + DISPLAY_H / 2) * 16 + y, 0xFFFF));
    }
    m_IsLarge ^= 1;
}

void classCFILTER_TAG::Filter_main() {
    if (isFlag(Sys.m_StopFlag2, cSys::STOPFLAG2_FILTER)) {
        return;
    }
    cSys *pSys = &Sys;
    u32 frame;
    if (pSys->m_FrameNo & 1) { /* both branches do the same */
        frame = DISP_TEX_ADDR;
    } else {
        frame = DISP_TEX_ADDR;
    }
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_TEXA, SCE_GS_SET_TEXA(0, 0, 0x80));
    if (!(m_Work.m_Flag & FILTER_WORK::FLAG_MONO) && ((m_Work.m_Flag & FILTER_WORK::FLAG_DEPTH_COLOR) || (m_Flag & FLAG_DEPTH_LEVEL) ||
        (m_Work.m_Flag & (FILTER_WORK::FLAG_DEPTH_BLUR2 | FILTER_WORK::FLAG_DEPTH_FOG | FILTER_WORK::FLAG_DEPTH_BLUR)))) {
        drawDepthAlpha();
    }
    if (m_Work.m_Flag & FILTER_WORK::FLAG_AFTER_IMAGE) {
        drawAfterImage();
    }
    if (m_Work.m_Flag & FILTER_WORK::FLAG_BLUR) {
        drawBlur();
    }
    if (m_Work.m_Flag & FILTER_WORK::FLAG_CROSS_BLUR) {
        drawCrossBlur();
    }
    if ((m_Work.m_Flag & FILTER_WORK::FLAG_COLOR) && !(m_Work.m_Flag & FILTER_WORK::FLAG_MONO)) {
        drawColorClut();
    }
    if ((m_Work.m_Flag & FILTER_WORK::FLAG_DEPTH_COLOR) && !(m_Work.m_Flag & FILTER_WORK::FLAG_MONO)) {
        drawColorClut2();
    }
    if ((m_Work.m_Flag & FILTER_WORK::FLAG_DEPTH_BLUR) && !(m_Work.m_Flag & FILTER_WORK::FLAG_MONO)) {
        drawDepthBlur();
    }
    if ((m_Work.m_Flag & FILTER_WORK::FLAG_DEPTH_BLUR2) && !(m_Work.m_Flag & FILTER_WORK::FLAG_MONO)) {
        drawDepthBlur2();
    }
    if ((m_Work.m_Flag & FILTER_WORK::FLAG_DEPTH_FOG) && !(m_Work.m_Flag & FILTER_WORK::FLAG_MONO)) {
        drawAlphaClut();
    }
    if (m_Flag & FLAG_ALPHA_LEVEL) {
        drawAlphaLevel();
    }
    if (m_Flag & FLAG_DEPTH_LEVEL) {
        drawDepthLevel();
    }
    if ((m_Flag & FLAG_GRAY) || flagTest(Sys.m_Flag584, cSys::FLAG584_GRAY)) {
        drawGray();
    }
    if ((m_Work.m_Flag & FILTER_WORK::FLAG_SEPIA) || (Sys.m_Flag584 & cSys::MASK584_SEPIA) || (m_Work.m_Flag & FILTER_WORK::FLAG_MONO)) {
        drawMonoClut();
    } else {
        m_MonoAlpha = 0;
        m_MonoW = 0;
    }
    endGif();
    beginGif(1, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_XYOFFSET_2, *(u64 *)&pSys->m_DBuff.draw12.xyoffset);
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 0));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0));
    endGif();
    flush();
}

void classCFILTER_TAG::drawAlphaLevel() {
    cSys *pSys = &Sys;
    u32 frame;

    if (pSys->m_FrameNo & 1) { /* both branches do the same */
        frame = DISP_TEX_ADDR;
    } else {
        frame = DISP_TEX_ADDR;
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0));
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(2, 2, 2, 0, 0));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 1));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(frame, DISPLAY_W / 64, SCE_GS_PSMCT32, 9, DISPLAY_TEX_TW, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, 0);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
    addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
    addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16 + 9, DISPLAY_H * 16 + 9));
    addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    endGif();
    loadClut(FILTER_CLUT_ADDR, FilClutAlphaLevel);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_TEXA, SCE_GS_SET_TEXA(0, 0, 0x80));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 64, SCE_GS_PSMT8H, 9, DISPLAY_TEX_TW, 0, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
    addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
    addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16 + 9, DISPLAY_H * 16 + 9));
    addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
}

void classCFILTER_TAG::drawDepthLevel() {
    u32 clut[256]; /* made, but not used */
    cSys *pSys = &Sys;
    u32 frame;
    u32 disp;

    if (pSys->m_FrameNo & 1) { /* both branches do the same */
        frame = DISP_TEX_ADDR;
        disp = 0;
    } else {
        frame = DISP_TEX_ADDR;
        disp = 0;
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0));
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(2, 2, 2, 0, 0));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 1));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(disp, DISPLAY_TEX_W / 64, SCE_GS_PSMCT32, 9, DISPLAY_TEX_TW, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, 0);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
    addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
    addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_TEX_W * 16 + 9, DISPLAY_PIC_H * 16 + 9));
    addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    for (int i = 256; i; i--) {
        u32 color = FilClutDepthLevel[i - 1];
        u32 alpha = (color >> 24) / 2;
        clut[i - 1] = (color & 0xFFFFFF) | alpha << 24;
    }
    endGif();
    loadClut(FILTER_CLUT_ADDR, FilClutDepthLevel);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_TEXA, SCE_GS_SET_TEXA(0, 0, 0x80));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 64, SCE_GS_PSMT8H, 9, DISPLAY_TEX_TW, 1, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
    addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
    addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16 + 9, DISPLAY_H * 16 + 9));
    addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
}

void classCFILTER_TAG::drawGray() {
    cSys *pSys = &Sys;
    u32 frame;

    if (pSys->m_FrameNo & 1) { /* both branches do the same */
        frame = DISP_TEX_ADDR;
    } else {
        frame = DISP_TEX_ADDR;
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 64, SCE_GS_PSMCT16, 0x3FFF));
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, 0x1FF, 0, 0x1FE));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 0, DISPLAY_H * 2));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(frame, DISPLAY_W / 64, SCE_GS_PSMCT16, 9, DISPLAY_TEX_TW + 1, 1, 1, 0, 0, 0, 0, 0));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 1));
    addReg2(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H * 2 - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + 8) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16 + 9, DISPLAY_H * 2 * 16 + 9));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W + 8) * 16, (DISPLAY_TOP + DISPLAY_H + DISPLAY_H) * 16, 0xFFFF));
    }
    endGif();
    loadClut(FILTER_CLUT_ADDR, FilClutGray);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_TEXA, SCE_GS_SET_TEXA(0, 0, 0x80));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 64, SCE_GS_PSMT8H, 9, DISPLAY_TEX_TW, 0, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16 + 9, DISPLAY_H * 16 + 9));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
}

void classCFILTER_TAG::drawMonoClut() {
    cSys *pSys = &Sys;
    u32 frame;

    if ((m_Work.m_Flag & FILTER_WORK::FLAG_SEPIA) || (Sys.m_Flag584 & cSys::MASK584_SEPIA)) {
        m_Work.m_MonoClut.m_ColorNum = 4;
        m_Work.m_MonoClut.m_ColorPos[0] = 0;
        m_Work.m_MonoClut.m_ColorPos[1] = 20;
        m_Work.m_MonoClut.m_ColorPos[2] = 200;
        m_Work.m_MonoClut.m_ColorPos[3] = 255;
        m_Work.m_MonoClut.m_Color[0].rgba = 0x20202B2B;
        m_Work.m_MonoClut.m_Color[1].rgba = 0x30203240;
        m_Work.m_MonoClut.m_Color[2].rgba = 0x806080A0;
        m_Work.m_MonoClut.m_Color[3].rgba = 0xFF608098;
        m_Work.m_MonoClut.m_AlphaNum = 4;
        m_Work.m_MonoClut.m_Alpha[0].rgba = 0x60606060;
        m_Work.m_MonoClut.m_Alpha[1].rgba = 0x60606060;
        m_Work.m_MonoClut.m_Alpha[2].rgba = 0x60606060;
        m_Work.m_MonoClut.m_Alpha[3].rgba = 0x60606060;
        m_Work.m_MonoClut.m_AlphaPos[0] = 0;
        m_Work.m_MonoClut.m_AlphaPos[1] = 20;
        m_Work.m_MonoClut.m_AlphaPos[2] = 200;
        m_Work.m_MonoClut.m_AlphaPos[3] = 255;
    }
    if (m_Work.m_Flag & FILTER_WORK::FLAG_MONO) {
        m_Work.m_MonoClut.m_ColorNum = 4;
        m_Work.m_MonoClut.m_ColorPos[0] = 0;
        m_Work.m_MonoClut.m_ColorPos[1] = 80;
        m_Work.m_MonoClut.m_ColorPos[2] = 110;
        m_Work.m_MonoClut.m_ColorPos[3] = 255;
        m_Work.m_MonoClut.m_Color[0].rgba = 0x10101010;
        m_Work.m_MonoClut.m_Color[1].rgba = 0x30303030;
        m_Work.m_MonoClut.m_Color[2].rgba = 0x40404040;
        m_Work.m_MonoClut.m_Color[3].rgba = 0xA0A0A0A0;
        m_Work.m_MonoClut.m_AlphaNum = 4;
        m_Work.m_MonoClut.m_Alpha[0].rgba = 0x80808080;
        m_Work.m_MonoClut.m_Alpha[1].rgba = 0x80808080;
        m_Work.m_MonoClut.m_Alpha[2].rgba = 0x80808080;
        m_Work.m_MonoClut.m_Alpha[3].rgba = 0x80808080;
        m_Work.m_MonoClut.m_AlphaPos[0] = 0;
        m_Work.m_MonoClut.m_AlphaPos[1] = 80;
        m_Work.m_MonoClut.m_AlphaPos[2] = 110;
        m_Work.m_MonoClut.m_AlphaPos[3] = 255;
    }
    if (pSys->m_FrameNo & 1) { /* both branches do the same */
        frame = DISP_TEX_ADDR;
    } else {
        frame = DISP_TEX_ADDR;
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 64, SCE_GS_PSMCT16, 0x3FFF));
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, 0x1FF, 0, 0x1FE));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 0, DISPLAY_H * 2));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(frame, DISPLAY_W / 64, SCE_GS_PSMCT16, 9, DISPLAY_TEX_TW + 1, 1, 1, 0, 0, 0, 0, 0));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 1));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H * 2 - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + 8) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16 + 9, DISPLAY_H * 2 * 16 + 9));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W + 8) * 16, (DISPLAY_TOP + DISPLAY_H + DISPLAY_H) * 16, 0xFFFF));
    }
    makeClut(&m_Work.m_MonoClut, FilClutMade, 0, 0x80808080);
    endGif();
    loadClut(FILTER_CLUT_ADDR, FilClutMade);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_TEXA, SCE_GS_SET_TEXA(0, 0, 0x80));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 1, 0, 1, m_MonoAlpha));
    m_MonoAlpha = 0x80;
    m_MonoW = DISPLAY_W;
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FilterAddr(), DisplayW() / 64, SCE_GS_PSMT8H, 9, DisplayTexTw(), 1, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(m_MonoW * 16 + 9, DISPLAY_H * 16 + 9));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + m_MonoW) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
}

void classCFILTER_TAG::saveFilter(ROOM_FILTER_DATA *pData, const FILTER_WORK *pWork) {
    pData->m_Flag = pWork->m_Flag;
    pData->m_Clut[FILTER_WORK::CLUT_DEPTH_FOG] = pWork->m_Clut[FILTER_WORK::CLUT_DEPTH_FOG];
    pData->m_Clut[FILTER_WORK::CLUT_COLOR] = pWork->m_Clut[FILTER_WORK::CLUT_COLOR];
    pData->m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR] = pWork->m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR];
    pData->m_Clut[FILTER_WORK::CLUT_3] = pWork->m_Clut[FILTER_WORK::CLUT_3];
    pData->m_BlurClut = pWork->m_BlurClut;
    pData->field_0x274 = pWork->field_0x274;
    pData->m_DepthBlurNear = 0.0f;
    pData->m_DepthBlurFar = 255.0f;
    pData->field_0x26c = pWork->field_0x26c;
    pData->m_BlurNum = pWork->m_BlurNum;
    pData->m_AfterImageAlpha = pWork->m_AfterImageAlpha;
    pData->field_0x26b = 0;
    pData->m_DepthBlur2Near = pWork->m_DepthBlur2Near;
    pData->m_DepthBlur2Far = pWork->m_DepthBlur2Far;
    pData->m_BlurDist = pWork->m_BlurDist;
    pData->field_0x272b = 0;
}

ROOM_FILTER_DATA *classCFILTER_TAG::setRoomFilter(int no) {
    FILTER_WORK *pWork = &cFilter_tag.m_Work;
    ROOM_FILTER_DATA *pData = 0;

    switch (no) {
    case 0:
        pData = &cFilter_tag.m_File.m_RoomFilter[0];
        break;
    case 1:
        pData = &cFilter_tag.m_File.m_RoomFilter[1];
        break;
    case 2:
        pData = &cFilter_tag.m_File.m_RoomFilter[2];
        break;
    case 3:
        pData = &cFilter_tag.m_File.m_RoomFilter[3];
        break;
    case 4:
        pData = &cFilter_tag.m_File.m_RoomFilter[4];
        break;
    case 5:
        pData = &cFilter_tag.m_File.m_DefaultFilter;
        break;
    }
    pWork->m_Flag = pData->m_Flag;
    pWork->m_Clut[FILTER_WORK::CLUT_DEPTH_FOG] = pData->m_Clut[FILTER_WORK::CLUT_DEPTH_FOG];
    pWork->m_Clut[FILTER_WORK::CLUT_COLOR] = pData->m_Clut[FILTER_WORK::CLUT_COLOR];
    pWork->m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR] = pData->m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR];
    pWork->m_Clut[FILTER_WORK::CLUT_3] = pData->m_Clut[FILTER_WORK::CLUT_3];
    pWork->field_0x274 = pData->field_0x274;
    pWork->m_BlurClut = pData->m_BlurClut;
    pWork->field_0x26c = pData->field_0x26c;
    pWork->m_AfterImageAlpha = pData->m_AfterImageAlpha;
    pWork->m_BlurNum = pData->m_BlurNum;
    pWork->m_DepthBlurNear = pData->m_DepthBlurNear;
    pWork->m_DepthBlurFar = pData->m_DepthBlurFar;
    pWork->m_DepthBlur2Near = pData->m_DepthBlur2Near;
    pWork->m_DepthBlur2Far = pData->m_DepthBlur2Far;
    pWork->m_BlurDist = pData->m_BlurDist;
    return pData;
}

/* Shows the number of a size of a texture on the screen. GUESS: nothing calls this function, all that is left of it in the game are its text and the size of its frame */
void dispMip(int x, int y, int mip) {
    char text[0xA0]; /* not used */

    DebugPrintf(x, y, 0, "MIP %d", mip);
}

/* sorts the points of a palette by their place */
static void sortPoint(s16 *pPos, u32 *pColor, int left, int right) {
    int i = left;
    int j = right;
    s16 mid = pPos[(left + right) / 2];

    for (;;) {
        while (pPos[i] < mid) {
            i++;
        }
        while (mid < pPos[j]) {
            j--;
        }
        if (i >= j) {
            break;
        }
        s16 pos = pPos[i];
        pPos[i] = pPos[j];
        pPos[j] = pos;
        u32 color = pColor[i];
        pColor[i] = pColor[j];
        pColor[j] = color;
        i++;
        j--;
    }
    if (left < i - 1) {
        sortPoint(pPos, pColor, left, i - 1);
    }
    if (j + 1 < right) {
        sortPoint(pPos, pColor, j + 1, right);
    }
}

/* Fills the 256 colours of pClut with the runs between the points of pSet. mode: every 8th place gets color, and with 1 the places follow the angle of the camera */
void makeClut(CLUT_COLOR_SET_WORK *pSet, u32 *pClut, int mode, u32 color) {
    int colorNum = pSet->m_ColorNum;
    int alphaNum = pSet->m_AlphaNum;
    int i = 0;
    CLUT_COLOR_SET_WORK set = *pSet;
    f32 power = 1.0f;

    if (mode == 1) {
        f32 fov = CamWork()->m_Fov;
        power = 31.0f / (2.0f * fov) * 2.0f;
    }
    for (int j = 255; j >= 0; j--) {
        pClut[j] = 0x80FFFFFF;
    }
    if (colorNum) {
        sortPoint((s16 *)set.m_ColorPos, &set.m_Color[0].rgba, 0, colorNum - 1);
        colorNum--;
        do {
            u32 num = (u32)(powf(set.m_ColorPos[i + 1] / 255.0f, power) * 255.0f) - (u32)(powf(set.m_ColorPos[i] / 255.0f, power) * 255.0f) + 1;
            u32 j = 0;
            u32 pos = (u32)(powf(set.m_ColorPos[i] / 255.0f, power) * 255.0f);
            u32 from = set.m_Color[i].rgba;
            u32 to = set.m_Color[i + 1].rgba;
            if (mode) {
                num -= num >> 3;
            }
            f32 numFloat = num;
            int r = (to & 0xFF) - (from & 0xFF);
            int g = ((to & 0xFF00) >> 8) - ((from & 0xFF00) >> 8);
            int b = ((to & 0xFF0000) >> 16) - ((from & 0xFF0000) >> 16);
            f32 stepR = r / numFloat;
            f32 stepG = g / numFloat;
            f32 stepB = b / numFloat;
            do {
                if (mode && !(pos & 7)) {
                    pClut[pos] = color;
                    pos++;
                }
                r = (int)((f32)(from & 0xFF) + stepR * (f32)j);
                g = (int)((f32)((from & 0xFF00) >> 8) + stepG * (f32)j);
                b = (int)((f32)((from & 0xFF0000) >> 16) + stepB * (f32)j);
                g <<= 8;
                b <<= 16;
                r &= 0xFF;
                g &= 0xFF00;
                b &= 0xFF0000;
                pClut[pos] = r | g | b | 0x80000000;
                j++;
                pos++;
                num--;
            } while (num);
            i++;
            colorNum--;
        } while (colorNum);
    }
    i = 0;
    if (alphaNum) {
        sortPoint((s16 *)set.m_AlphaPos, &set.m_Alpha[0].rgba, 0, alphaNum - 1);
        alphaNum--;
        do {
            u32 pos = set.m_AlphaPos[i];
            u32 num = set.m_AlphaPos[i + 1] - pos + 1;
            u32 j = 0;
            u32 from = set.m_Alpha[i].rgba;
            u32 to = set.m_Alpha[i + 1].rgba;
            if (mode) {
                num -= num >> 3;
            }
            f32 numFloat = num;
            int a = ((to & 0xFF000000) >> 24) - ((from & 0xFF000000) >> 24);
            f32 step = a / numFloat;
            do {
                if (mode && !(pos & 7)) {
                    pClut[pos] = color;
                    pos++;
                }
                a = (int)((f32)((from & 0xFF000000) >> 24) + step * (f32)j);
                pClut[pos] = (pClut[pos] & 0xFFFFFF) | a << 24;
                j++;
                pos++;
                num--;
            } while (num);
            i++;
            alphaNum--;
        } while (alphaNum);
    }
}

void Fil_clut_set(u32 type) {
    switch (type) {
    case FIL_CLUT_BLUR:
        makeClut(&cFilter_tag.m_Work.m_BlurClut, FilClut, 0, 0x80808080);
        break;
    case FIL_CLUT_COLOR:
        makeClut(&cFilter_tag.m_Work.m_Clut[FILTER_WORK::CLUT_COLOR], FilClut, 0, 0x80808080);
        break;
    case FIL_CLUT_DEPTH_COLOR:
        makeClut(&cFilter_tag.m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR], FilClut, 1, 0x80808080);
        break;
    case FIL_CLUT_DEPTH_FOG:
        makeClut(&cFilter_tag.m_Work.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG], FilClut, 1, 0);
        break;
    case FIL_CLUT_5:
        makeClut(&cFilter_tag.m_Work.m_Clut[FILTER_WORK::CLUT_3], FilClut, 0, 0x80808080);
        break;
    case FIL_CLUT_MONO:
        makeClut(&cFilter_tag.m_Work.m_MonoClut, FilClut, 0, 0x80808080);
        break;
    case FIL_CLUT_DEPTH_BLUR: {
        cCamera *pCam = CamWork();
        for (int i = 256; i; i--) {
            u32 alpha = (FilClutDepth[i - 1] >> 24) / 2;
            f32 rate;
            /* GUESS: the formula; the game still reads alpha for it, but the result is thrown away */
            rate = 1.0f - alpha / 255.0f;
            alpha = (u32)((1.0f - rate * rate * rate) * 255.0f);
            alpha = 0;
            f32 dist = calcDepthDist(pCam, (0xE0 - (FilClutDepth[i - 1] >> 24)) << 5);
            f32 nearDist = cFilter_tag.m_Work.m_DepthBlurNear;
            f32 farDist = cFilter_tag.m_Work.m_DepthBlurFar;
            if (nearDist < dist) {
                rate = (dist - nearDist) * (128.0f / (farDist - nearDist));
                alpha = (u32)rate;
                if (alpha > 0x80) {
                    alpha = 0x80;
                }
            }
            FilClut[i - 1] = (FilClutDepth[i - 1] & 0xFFFFFF) | alpha << 24;
        }
        break;
    }
    }
    FlushCache(0);
    int num = 256;
    for (int i = 0; num; i++, num--) {
        FilClutCsm[i] = FilClut[ClutCsmTbl[i]];
    }
    FlushCache(0);
}

u32 ApplyMatrixClip(f32 *dst, const f32 (*mtx)[4], const f32 *src) {
    u32 flag;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%2)\n"
        "lqc2 $vf5, 16(%2)\n"
        "lqc2 $vf6, 32(%2)\n"
        "lqc2 $vf7, 48(%2)\n"
        "lqc2 $vf8, 0(%3)\n"
        "vmulax.xyzw ACC, $vf4, $vf8x\n"
        "vmadday.xyzw ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf12, $vf7, $vf0w\n"
        "vclipw.xyz $vf12, $vf12w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "sqc2 $vf12, 0(%1)\n"
        "vnop\n"
        "cfc2 %0, $vi18"
        : "=r"(flag)
        : "r"(dst), "r"(mtx), "r"(src));
    return flag;
}

/* the matrix is still in the registers of the vector unit */
u32 ApplyMatrixClipNext(f32 *dst, const f32 *src) {
    u32 flag;
    __asm__ __volatile__(
        "lqc2 $vf8, 0(%2)\n"
        "vmulax.xyzw ACC, $vf4, $vf8x\n"
        "vmadday.xyzw ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf12, $vf7, $vf0w\n"
        "vclipw.xyz $vf12, $vf12w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "sqc2 $vf12, 0(%1)\n"
        "vnop\n"
        "cfc2 %0, $vi18"
        : "=r"(flag)
        : "r"(dst), "r"(src));
    return flag;
}

void classCFILTER_TAG::drawDepthBlur2() {
    u32 clut[256];
    cSys *pSys = &Sys;
    u32 frame;
    u32 disp;
    int half; /* GUESS: the name; moves the picture for the second half picture, now it never does */

    if (!(pSys->m_Flag5e4[0] & cSys::MASK5E4_EVENT)) {
        return;
    }
    if (pSys->m_FrameNo & 1) { /* both branches do the same */
        frame = DISP_TEX_ADDR;
        disp = 0;
    } else {
        frame = DISP_TEX_ADDR;
        disp = 0;
    }
    if (pSys->m_Field) { /* both branches do the same */
        half = 0;
    } else {
        half = 0;
    }
    for (int i = 256; i; i--) {
        u32 alpha = (FilClutDepth[i - 1] >> 24) / 2;
        f32 rate;
        /* GUESS: the formula; the game still reads alpha for it, but the result is thrown away */
        rate = 1.0f - alpha / 255.0f;
        alpha = (u32)((1.0f - rate * rate * rate) * 255.0f);
        alpha = 0;
        f32 dist = calcDepthDist(CamWork(), (0xE0 - (FilClutDepth[i - 1] >> 24)) << 5);
        f32 nearDist = m_Work.m_DepthBlur2Near / 100.0f;
        f32 farDist = m_Work.m_DepthBlur2Far / 100.0f;
        if (nearDist < dist) {
            alpha = ftou((dist - nearDist) * (128.0f / (farDist - nearDist))) + 1;
            if (alpha > 0x80) {
                alpha = 0x80;
            }
        }
        if (farDist < dist) {
            alpha = 0;
        }
        clut[i - 1] = (FilClutDepth[i - 1] & 0xFFFFFF) | alpha << 24;
    }
    endGif();
    loadClut(FILTER_CLUT_ADDR, clut);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(1, 1, 0x3F0, 0, 0x3F0, 0));
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 128, SCE_GS_PSMCT32, 0xFFFFFF));
    addReg(SCE_GS_TEXA, SCE_GS_SET_TEXA(0, 0, 0x80));
    addReg(SCE_GS_TEX1_2, 0);
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(disp, DISPLAY_TEX_W / 64, SCE_GS_PSMT8H, 9, DISPLAY_TEX_TW, 1, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    for (int i = 0; i < DISPLAY_W / 128; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, FILTER_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_TEX_W * 16 + 8, DISPLAY_PIC_H * 16 + 8));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + FILTER_H) * 16, 0xFFFF));
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 128, SCE_GS_PSMCT32, 0xFF000000));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(frame, DISPLAY_W / 64, SCE_GS_PSMCT32, 9, DISPLAY_TEX_TW, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16 + 8, DISPLAY_H * 16 + 8));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + FILTER_H) * 16, 0xFFFF));
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((FILTER_ADDR + FILTER_SIZE) / 32, DISPLAY_W / 128, SCE_GS_PSMCT32, 0));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 128, SCE_GS_PSMCT32, 8, FILTER_TH, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
        addReg(SCE_GS_UV, SCE_GS_SET_UV(0, 0));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W / 2 * 16, FILTER_H * 16));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + FILTER_H) * 16, 0xFFFF));
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16 + half));
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 128, SCE_GS_PSMCT32, 0));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR + FILTER_SIZE, DISPLAY_W / 128, SCE_GS_PSMCT32, 8, FILTER_TH, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
        addReg(SCE_GS_UV, SCE_GS_SET_UV(0, 0));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W / 2 * 16, FILTER_H * 16));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + FILTER_H) * 16, 0xFFFF));
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 128, SCE_GS_PSMCT32, 8, FILTER_TH, 1, 1, FILTER_CLUT_ADDR, 0, 0, 0, 1));
    for (int i = 0; i < DISPLAY_W / 32; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(16, 16));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W / 2 * 16 + 16, FILTER_H * 16 + 16));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
}

int DISPLAY_TOP = 0x800 - DISPLAY_H / 2;
f32 DISPLAY_TOPF = 2048.0f - DISPLAY_HF * 0.5f;
f32 DISPLAY_SCALE_Y = DISPLAY_H / 480.0f;
classCFILTER_TAG cFilter_tag __attribute__((aligned(128)));
