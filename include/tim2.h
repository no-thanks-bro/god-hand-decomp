/* Pictures in the TIM2 format and the textures that are made from them. */
#ifndef TIM2_H
#define TIM2_H

#include "types.h"

/* the kinds of pixels in a file (TIM2_PICTUREHEADER::ImageType, ClutType) */
enum {
    TIM2_NONE = 0,
    TIM2_RGB16 = 1,
    TIM2_RGB24 = 2,
    TIM2_RGB32 = 3,
    TIM2_IDTEX4 = 4,
    TIM2_IDTEX8 = 5,
    TIM2_CLUT_MASK = 0x3F,
    TIM2_CLUT_COMPOUND = 0x40, /* bits of ClutType: the palettes of 16 colours lie behind each other */
    TIM2_CLUT_CSM2 = 0x80      /* the colours of a palette are in one line */
};

struct TIM2_FILEHEADER {
    u8 FileId[4];     /* 0x0 "TIM2" */
    u8 FormatVersion; /* 0x4 */
    u8 FormatId;      /* 0x5 0: the headers are aligned to 16 bytes, else to 128 */
    u16 Pictures;     /* 0x6 */
    u8 pad[8];        /* 0x8 */
};

/* the registers TEX0 and TEX1 of the GS */
struct sceGsTex0 {
    u64 TBP0 : 14;
    u64 TBW : 6;
    u64 PSM : 6;
    u64 TW : 4;
    u64 TH : 4;
    u64 TCC : 1;
    u64 TFX : 2;
    u64 CBP : 14;
    u64 CPSM : 4;
    u64 CSM : 1;
    u64 CSA : 5;
    u64 CLD : 3;
};

struct TIM2_PICTUREHEADER {
    u32 TotalSize;     /* 0x00 */
    u32 ClutSize;      /* 0x04 */
    u32 ImageSize;     /* 0x08 */
    u16 HeaderSize;    /* 0x0C */
    u16 ClutColors;    /* 0x0E */
    u8 PictFormat;     /* 0x10 */
    u8 MipMapTextures; /* 0x11 */
    u8 ClutType;       /* 0x12 */
    u8 ImageType;      /* 0x13 */
    u16 ImageWidth;    /* 0x14 */
    u16 ImageHeight;   /* 0x16 */
    sceGsTex0 GsTex0;  /* 0x18 */
    u64 GsTex1;        /* 0x20 */
    u32 GsRegs;        /* 0x28 */
    u32 GsTexClut;     /* 0x2C */
};

struct TIM2_MIPMAPHEADER {
    u64 GsMiptbp1;      /* 0x0 */
    u64 GsMiptbp2;      /* 0x8 */
    u32 MMImageSize[0]; /* 0x10 */
};

/* A tag of the DMA controller; the two last words go to VIF1. */
struct DMA_TAG {
    u64 tag;
    u32 vif[2];
};

/* A file of textures that carries its own packets for the transfer; ofsImage and ofsClut count from the start. */
struct TEX_PACK {
    struct TEX {
        int no;     /* 0x00 counted from the first texture of the file */
        u32 clutNum; /* 0x04 palettes */
        sceGsTex0 tex0; /* 0x08 */
        u64 tex1;   /* 0x10 */
    };

    /* a transfer: qwc and place (from the start of the tags) at first, then a tag */
    struct TRANS {
        u16 qwc;
        u16 pad;
        u32 addr;
        u32 vif[2];
    };

    enum {
        READY = 0x80000000 /* bit of num: the packets are linked */
    };

    int num;       /* 0x00 textures */
    u16 w;         /* 0x04 */
    u16 h;         /* 0x06 */
    int ofsImage;  /* 0x08 */
    int ofsClut;   /* 0x0C */
    u16 imageNum;  /* 0x10 transfers */
    u16 clutNum;   /* 0x12 */
    u8 field_0x14[4]; /* 0x14 */
    TEX tex[0];    /* 0x18 */
};

/* The end of a chain: the texture cache of the GS is emptied. */
struct TEX_FLUSH {
    DMA_TAG next;
    DMA_TAG tag;
    u64 giftag[2];
    u64 data;
    u64 addr;
};

/* A texture that is in the memory of the GS. */
struct TEX_WORK {
    enum {
        TYPE_TIM2 = 0,
        TYPE_PACK = 1,
        TYPE_NONE = 0xFF /* it was never loaded. GUESS: the name */
    };

    u8 used;            /* 0x00 */
    u8 type;            /* 0x01 */
    u8 clutNum;         /* 0x02 palettes */
    u8 clutNo;          /* 0x03 its first palette */
    u16 w;              /* 0x04 */
    u16 h;              /* 0x06 */
    void *pImage;       /* 0x08 the header of the picture, or the transfers */
    void *pClut;        /* 0x0C */
    u16 num;            /* 0x10 textures that were loaded together */
    u16 size;           /* 0x12 in the memory of the GS */
    TEX_PACK *pPack;    /* 0x14 */
    sceGsTex0 tex0;     /* 0x18 */
    u64 tex1;           /* 0x20 */
    u8 field_0x28[8];   /* 0x28 */
    TEX_FLUSH image;    /* 0x30 */
    TEX_FLUSH clut;     /* 0x70 */
} __attribute__((aligned(16)));

enum {
    TEX_WORK_NUM = 256,
    TEX_WORK_DISP = 250 /* from here on: the pictures that lie in the memory of the GS all the time (initDispTex) */
};

extern TEX_WORK TexWork[TEX_WORK_NUM];

/* tbp, cbp: places in the memory of the GS; the ones behind the picture are returned */
void Tim2Load(u8 no, TIM2_FILEHEADER *pFile, u32 tbp, u32 cbp);
int Tim2LoadImage(TIM2_PICTUREHEADER *ph, int tbp);
int Tim2LoadClut(TIM2_PICTUREHEADER *ph, int no);
void Tim2LoadTexture(int psm, u32 tbp, int tbw, int w, int h, void *pImage);
int Tim2CalcBufWidth(int psm, int w);
int Tim2CalcBufSize(int psm, int w, int h);
int Tim2GetLog2(int n); /* rounded up */

/* option 1, 2: GUESS: how the palette is loaded when the texture is used */
void TexPackLoad(int no, TEX_PACK *pPack, u32 tbp, int clutNo, int option);
void TexPackSend(int no);

int GetClutAddr(int no); /* where a palette lies in the memory of the GS */

#endif
