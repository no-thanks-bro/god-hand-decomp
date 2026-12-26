/* The parts of Sony's graphics library that the game uses. */
#ifndef LIBGRAPH_H
#define LIBGRAPH_H

#include "types.h"

struct sceGifTag {
    u64 NLOOP : 15;
    u64 EOP : 1;
    u64 pad16 : 16;
    u64 id : 14;
    u64 PRE : 1;
    u64 PRIM : 11;
    u64 FLG : 2;
    u64 NREG : 4;
    u64 REGS;
};

struct sceGsDispEnv {
    u64 pmode;
    u64 smode2;
    u64 dispfb;
    u64 display;
    u64 bgcolor;
};

/* a register of the GS and its number, as a packet has them */
struct sceGsAddrData {
    u64 data;
    u64 addr;
};

struct sceGsDrawEnv {
    sceGsAddrData frame;
    sceGsAddrData zbuf;
    sceGsAddrData xyoffset;
    sceGsAddrData scissor;
    sceGsAddrData prmodecont;
    sceGsAddrData colclamp;
    sceGsAddrData dthe;
    sceGsAddrData test;
};

struct sceGsClear {
    sceGsAddrData testa;
    sceGsAddrData prim;
    sceGsAddrData rgbaq;
    sceGsAddrData xyz2a;
    sceGsAddrData xyz2b;
    sceGsAddrData testb;
};

/* two pictures that take turns, each drawn in both contexts */
struct sceGsDBuffDc {
    sceGsDispEnv disp[2];
    sceGifTag giftag0;
    sceGsDrawEnv draw01;
    sceGsDrawEnv draw02;
    sceGsClear clear0;
    sceGifTag giftag1;
    sceGsDrawEnv draw11;
    sceGsDrawEnv draw12;
    sceGsClear clear1;
};

/* a picture on its way to the memory of the GS */
struct sceGsLoadImage {
    sceGifTag giftag0;
    sceGsAddrData bitbltbuf;
    sceGsAddrData trxpos;
    sceGsAddrData trxreg;
    sceGsAddrData trxdir;
    sceGifTag giftag1;
};

/* the kinds of pixels in the memory of the GS */
enum {
    SCE_GS_PSMCT32 = 0x00,
    SCE_GS_PSMCT24 = 0x01,
    SCE_GS_PSMCT16 = 0x02,
    SCE_GS_PSMCT16S = 0x0A,
    SCE_GS_PSMT8 = 0x13,
    SCE_GS_PSMT4 = 0x14,
    SCE_GS_PSMT8H = 0x1B,
    SCE_GS_PSMT4HL = 0x24,
    SCE_GS_PSMT4HH = 0x2C,
    SCE_GS_PSMZ32 = 0x30,
    SCE_GS_PSMZ24 = 0x31,
    SCE_GS_PSMZ16 = 0x32,
    SCE_GS_PSMZ16S = 0x3A
};

/* the values of the registers */
#define SCE_GS_SET_ALPHA(a, b, c, d, fix) \
    ((u64)(a) | (u64)(b) << 2 | (u64)(c) << 4 | (u64)(d) << 6 | (u64)(fix) << 32)
#define SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst) \
    ((u64)(ate) | (u64)(atst) << 1 | (u64)(aref) << 4 | (u64)(afail) << 12 | (u64)(date) << 14 | (u64)(datm) << 15 | \
     (u64)(zte) << 16 | (u64)(ztst) << 17)

#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((u64)(r) | (u64)(g) << 8 | (u64)(b) << 16 | (u64)(a) << 24 | (u64)(q) << 32)
#define SCE_GS_SET_XYZ(x, y, z) ((u64)(x) | (u64)(y) << 16 | (u64)(z) << 32)
#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u64)(tbp) | (u64)(tbw) << 14 | (u64)(psm) << 20 | (u64)(tw) << 26 | (u64)(th) << 30 | (u64)(tcc) << 34 | \
     (u64)(tfx) << 35 | (u64)(cbp) << 37 | (u64)(cpsm) << 51 | (u64)(csm) << 55 | (u64)(csa) << 56 | (u64)(cld) << 61)
#define SCE_GS_SET_TEX1(lcm, mxl, mmag, mmin, mtba, l, k) \
    ((u64)(lcm) | (u64)(mxl) << 2 | (u64)(mmag) << 5 | (u64)(mmin) << 6 | (u64)(mtba) << 9 | (u64)(l) << 19 | (u64)(k) << 32)
#define SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u64)(wms) | (u64)(wmt) << 2 | (u64)(minu) << 4 | (u64)(maxu) << 14 | (u64)(minv) << 24 | (u64)(maxv) << 34)
#define SCE_GS_SET_TEXA(ta0, aem, ta1) ((u64)(ta0) | (u64)(aem) << 15 | (u64)(ta1) << 32)
#define SCE_GS_SET_FRAME(fbp, fbw, psm, fbmsk) ((u64)(fbp) | (u64)(fbw) << 16 | (u64)(psm) << 24 | (u64)(fbmsk) << 32)
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) ((u64)(zbp) | (u64)(psm) << 24 | (u64)(zmsk) << 32)

/* the numbers of the registers of the GS, as they stand in a packet */
enum {
    SCE_GS_PRIM = 0x00,
    SCE_GS_RGBAQ = 0x01,
    SCE_GS_ST = 0x02,
    SCE_GS_UV = 0x03,
    SCE_GS_XYZF2 = 0x04,
    SCE_GS_XYZ2 = 0x05,
    SCE_GS_TEX0_1 = 0x06,
    SCE_GS_TEX0_2 = 0x07,
    SCE_GS_CLAMP_1 = 0x08,
    SCE_GS_CLAMP_2 = 0x09,
    SCE_GS_XYZF3 = 0x0C,
    SCE_GS_XYZ3 = 0x0D,
    SCE_GS_TEX1_1 = 0x14,
    SCE_GS_TEX1_2 = 0x15,
    SCE_GS_XYOFFSET_1 = 0x18,
    SCE_GS_XYOFFSET_2 = 0x19,
    SCE_GS_TEXA = 0x3B,
    SCE_GS_TEXFLUSH = 0x3F,
    SCE_GS_SCISSOR_1 = 0x40,
    SCE_GS_SCISSOR_2 = 0x41,
    SCE_GS_ALPHA_1 = 0x42,
    SCE_GS_ALPHA_2 = 0x43,
    SCE_GS_TEST_1 = 0x47,
    SCE_GS_TEST_2 = 0x48,
    SCE_GS_FRAME_1 = 0x4C,
    SCE_GS_FRAME_2 = 0x4D,
    SCE_GS_ZBUF_1 = 0x4E,
    SCE_GS_ZBUF_2 = 0x4F,
    SCE_GS_BITBLTBUF = 0x50,
    SCE_GS_TRXPOS = 0x51,
    SCE_GS_TRXREG = 0x52,
    SCE_GS_TRXDIR = 0x53
};

/* what is drawn (PRIM) */
enum {
    SCE_GS_PRIM_POINT = 0,
    SCE_GS_PRIM_LINE = 1,
    SCE_GS_PRIM_LINESTRIP = 2,
    SCE_GS_PRIM_TRI = 3,
    SCE_GS_PRIM_TRISTRIP = 4,
    SCE_GS_PRIM_TRIFAN = 5,
    SCE_GS_PRIM_SPRITE = 6,
    SCE_GS_PRIM_IIP = 1 << 3,
    SCE_GS_PRIM_TME = 1 << 4,
    SCE_GS_PRIM_FGE = 1 << 5,
    SCE_GS_PRIM_ABE = 1 << 6,
    SCE_GS_PRIM_FST = 1 << 8
};

/* the first half of a GIF tag; its second half are the registers, four bits for each */
#define SCE_GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((u64)(nloop) | (u64)(eop) << 15 | (u64)(pre) << 46 | (u64)(prim) << 47 | (u64)(flg) << 58 | (u64)(nreg) << 60)

enum {
    SCE_GIF_PACKED = 0,
    SCE_GIF_PACKED_AD = 0x0E /* a value and the number of its register */
};

extern "C" {
int sceGsSyncV(int mode);
int sceGsSyncPath(int mode, u16 timeout);
int sceGsSetDefLoadImage(sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h);
int sceGsExecLoadImage(sceGsLoadImage *lp, u128 *srcaddr);
int sceGsSyncPath(int mode, unsigned short timeout);
}

#endif
