/* Brings sound data from the main memory to the sound processor. */
#ifndef CSNDTRANSFER_H
#define CSNDTRANSFER_H

#include "types.h"
#include "sif.h"

/* One order: to the memory of the I/O processor, or through two buffers there on to the memory of the sound processor.
   GUESS: the name of this class; the game has none for it */
class cSndTransfer {
public:
    enum {
        BUF_NUM = 2,
        BLOCK_SIZE = 0x20000 /* of the first try; half of it when there is no memory */
    };
    enum eFlag {
        FLAG_USE = 0x1,
        FLAG_BUSY = 0x2 /* the first piece is on its way */
    };
    enum eMode {
        MODE_IOP = 0,
        MODE_SPU = 1
    };
    /* of a buffer */
    enum eState {
        STATE_FREE = 0,
        STATE_TO_IOP = 1,
        STATE_TO_SPU = 2,
        STATE_END = 3
    };

    cSndTransfer() { init(); }

    void *init();
    int isUse();
    void clear();
    void start(int mode, u8 *pSrc, u32 dst, u32 size, int id);
    void sendToIop(int no);
    void startSpu(); /* takes the two buffers */
    void move();

    u32 m_Flag;                   /* 0x00 eFlag */
    int m_Mode;                   /* 0x04 eMode */
    u8 *m_pSrc;                   /* 0x08 */
    u32 m_IopAddr;                /* 0x0C */
    int m_State[BUF_NUM];         /* 0x10 eState */
    int pad[10];                  /* 0x18 */
    sceSifDmaData m_Dma[BUF_NUM]; /* 0x40 */
    int m_DmaId[BUF_NUM];         /* 0x60 */
    u32 m_BlockSize;              /* 0x68 */
    u32 m_SpuAddr;                /* 0x6C */
    u32 m_Ofst;                   /* 0x70 what has left the main memory */
    u32 m_Rest;                   /* 0x74 */
    u32 m_SpuOfst;                /* 0x78 what has reached the sound processor */
    u32 m_SpuRest;                /* 0x7C */
    int m_Id;                     /* 0x80 */
    void *m_pIopBuf[BUF_NUM];     /* 0x84 */
    int m_SpuState;               /* 0x8C eState of the only way there */
    u32 m_SpuSize;                /* 0x90 of the piece that is on that way */
} __attribute__((aligned(64)));

/* The orders that wait, one after the other.
   GUESS: the names of this class and of all in it */
class cSndTransferList {
public:
    enum {
        TRANSFER_MAX = 16
    };

    cSndTransferList();
    void Move();
    int moveNow(); /* GUESS: the name */
    int IsEnd(int id); /* id: what the functions below returned */
    /* all return the number of the order, 0: no room */
    int Send(int mode, u8 *pSrc, u32 dst, u32 size);
    int SendIop(u8 *pSrc, u32 dst, u32 size);
    int SendIop(u8 *pSrc, void **ppIop, u32 size); /* gets the memory there, too */
    int SendSpu(u8 *pSrc, u32 dst, u32 size);
    cSndTransfer *GetFree(); /* the next one behind m_pNow */
    int GetNewId();

    cSndTransfer *m_pNow;                  /* 0x000 0: there is nothing to do */
    cSndTransfer m_Transfer[TRANSFER_MAX]; /* 0x040 */
    int m_LastId;                          /* 0xC40 */
};

extern cSndTransferList SndTransferList;

#endif
