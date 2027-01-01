/* The textures that are in the memory of the GS. */
#ifndef TEXTURE_H
#define TEXTURE_H

#include "packet.h"
#include "tim2.h"
#include "types.h"

/* A value of the register TEX0. GUESS: the name of the class */
class cTex0 {
public:
    cTex0();

    union {
        u64 m_Data;
        sceGsTex0 m_Bits;
    };
};

/* The registers and the tag in front of the data of a picture. */
struct IMAGE_HEAD {
    PACKET_REG giftag;    /* 0x00 */
    PACKET_REG bitbltbuf; /* 0x10 */
    PACKET_REG trxpos;    /* 0x20 */
    PACKET_REG trxreg;    /* 0x30 */
    PACKET_REG trxdir;    /* 0x40 */
    PACKET_REG imagetag;  /* 0x50 */
};

/* The packets that bring a picture into the memory of the GS. */
struct IMAGE_TRANS {
    enum {
        HEAD_QWC = sizeof(IMAGE_HEAD) / 16
    };

    PACKET_TAG next;     /* 0x00 */
    IMAGE_HEAD head;     /* 0x10 */
    PACKET_TAG ref;      /* 0x70 the data */
    PACKET_TAG end;      /* 0x80 the texture cache is emptied */
    PACKET_REG giftag;   /* 0x90 */
    PACKET_REG texflush; /* 0xA0 */
    u8 field_0xB0[0x10]; /* 0xB0 */

    void init();
};

/* Pictures in one file: num offsets of TIM2 files, behind them their names, 8 bytes each; the pictures share one image. */
struct TEX_SET {
    u8 id[4];      /* 0x00 "TM" */
    int num;       /* 0x04 */
    int unk8;      /* 0x08 */
    u32 imageSize; /* 0x0C */
    u32 ofs[0];    /* 0x10 */
};

/* the kinds of files with textures */
enum {
    TEX_FILE_TIM2 = 0,
    TEX_FILE_TIM2_32 = 1, /* the image goes over as pixels of 32 bits */
    TEX_FILE_PACK = 2,
    TEX_FILE_SET = 3
};

int getTexFileKind(const void *pFile);

/* GUESS: the name of the class; the variable has its name from the game */
class cVram {
public:
    enum {
        TRANS_MAX = 640,
        TEX_MAX = 450,
        ENTRY_MAX = 150,
        STATIC_TBP = 0x2600, /* the pictures that stay */
        FRAME_TBP = 0x2800, /* the pictures of a frame, and their palettes */
        FRAME_CBP = 0x1C20
    };

    /* the kinds of textures in a frame, by the time when they are drawn. GUESS: the names */
    enum {
        TYPE_DEFAULT = 0,
        TYPE_ALPHA = 1,
        TYPE_COCKPIT = 2,
        TYPE_3 = 3
    };

    /* what loadStatic gets */
    enum {
        STATIC_TIM2 = 0,
        STATIC_PACK = 1
    };

    /* flags of sendPack, sendImage and sendImage32 */
    enum {
        SEND_CLUT = 1,
        SEND_ALWAYS = 0x80000000
    };

    /* a file that is loaded in this frame */
#define ENTRY_FREE ((const void *)-1)
    struct ENTRY {
        const void *pFile; /* 0x0 ENTRY_FREE: none */
        int tbp;           /* 0x4 */
        int cbp;           /* 0x8 */
        int no;            /* 0xC its first texture */
    };

    /* where the next picture goes */
    struct POS {
        int tbp;  /* 0x0 */
        int cbp;  /* 0x4 */
        int unk8; /* 0x8 */
    };

    cVram();
    void roomInit();
    void beginFrame(); /* prints the state and forgets the pictures of the last frame */
    int loadStatic(void *pFile, int kind); /* a file that stays; the number in TexWork */
    s16 findPack(const void *pPack);
    int sendPack(const TEX_PACK::TRANS *pTrans, int bp, int flag, int type);
    int sendImage(const void *pImage, int psm, int bp, int bw, int w, int h, int flag, int type);
    int sendImage32(const void *pImage, int psm, int bp, int bw, int w, int h, int flag, int type);
    u64 getTex0(int no);             /* the register TEX0 of a picture for this frame. GUESS: the name */
    int load(const void *pTim2, int type); /* the number of the picture, it is loaded if it is not there. GUESS: the name */
    void loadPack(TEX_PACK *pPack, int *pTbp, int *pCbp, int type);
    void loadTim2(TIM2_FILEHEADER *pFile, int *pTbp, int *pCbp, int type);
    void loadTim2As32(TIM2_FILEHEADER *pFile, int *pTbp, int *pCbp, int type);
    void loadSet(TEX_SET *pSet, int *pTbp, int *pCbp, int type);
    const void *getPicture(const void *pFile, u8 no); /* the TIM2 file of a number, if it is a TEX_SET */

    int m_StaticNum;                   /* 0x00000 */
    int m_StaticNo;                    /* 0x00004 the next number in TexWork */
    int m_StaticTbp;                   /* 0x00008 */
    int m_StaticClutNum;               /* 0x0000C */
    u8 field_0x10[0x24];               /* 0x00010 */
    int m_Tbp;                         /* 0x00034 */
    int m_Cbp;                         /* 0x00038 */
    int m_TransNum;                    /* 0x0003C */
    IMAGE_TRANS m_Trans[TRANS_MAX][2]; /* 0x00040 for even and odd frames */
    ENTRY m_Entry[3][ENTRY_MAX];       /* 0x3C040 by type, filled from the end; the first one is never used */
    POS m_Pos[3];                      /* 0x3DC60 */
    cTex0 m_Tex0[TEX_MAX][2];          /* 0x3DC88 for even and odd frames */
    u16 m_TexNum;                      /* 0x3F8A8 */
    u8 m_ImageNum;                     /* 0x3F8AA transfers in this frame */
    u8 m_ClutNum;                      /* 0x3F8AB */
};
extern cVram cVram_work;

/* the number of the picture with this name in a TEX_SET, -1: there is none. GUESS: the name */
int searchTexNo(const u32 *pFile, u64 name);
void getTex0Size(const u64 *pTex0, int *pWidth, int *pHeight);

extern u32 FilClutCsm[256]; /* a palette in the order of ClutCsmTbl, before it is sent. GUESS: the name */

#endif
