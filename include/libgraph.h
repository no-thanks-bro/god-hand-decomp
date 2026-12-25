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

/* the values of the registers ALPHA and TEST */
#define SCE_GS_SET_ALPHA(a, b, c, d, fix) \
    ((u64)(a) | (u64)(b) << 2 | (u64)(c) << 4 | (u64)(d) << 6 | (u64)(fix) << 32)
#define SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst) \
    ((u64)(ate) | (u64)(atst) << 1 | (u64)(aref) << 4 | (u64)(afail) << 12 | (u64)(date) << 14 | (u64)(datm) << 15 | \
     (u64)(zte) << 16 | (u64)(ztst) << 17)

/* the numbers of the registers of the GS */
enum {
    SCE_GS_TEXFLUSH = 0x3F,
    SCE_GS_BITBLTBUF = 0x50,
    SCE_GS_TRXPOS = 0x51,
    SCE_GS_TRXREG = 0x52,
    SCE_GS_TRXDIR = 0x53
};

extern "C" {
int sceGsSyncV(int mode);
int sceGsSyncPath(int mode, u16 timeout);
int sceGsSetDefLoadImage(sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h);
int sceGsExecLoadImage(sceGsLoadImage *lp, u128 *srcaddr);
int sceGsSyncPath(int mode, unsigned short timeout);
}

#endif
