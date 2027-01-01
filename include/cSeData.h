/* A block of sounds: a file with its headers and samples. cSnd has 52 of them. */
#ifndef CSEDATA_H
#define CSEDATA_H

#include "types.h"
#include "cHeap.h"
#include "cSpuHeap.h"

struct SDE_ISS_FILE;
struct SDE_LONG_HED;

/* the file se/<name>.ses; places are counted from its top. GUESS: the names */
struct SES_FILE {
    char m_Name[4];         /* 0x00 "SES" */
    f32 m_Version;          /* 0x04 */
    int m_Id;               /* 0x08 */
    u8 m_SetFlag;           /* 0x0C: the places are pointers already */
    SDE_ISS_FILE *m_pIss;   /* 0x10 */
    int field_0x14;         /* 0x14 */
    SDE_LONG_HED *m_pLong;  /* 0x18: 0: no long sounds */
    int field_0x1c;         /* 0x1C */
    u8 *m_pIop;             /* 0x20: what goes to the second processor; at the top: nothing */
    int m_IopSize;          /* 0x24 */
    u8 *m_pSpu;             /* 0x28: the samples; at the top: none */
    int m_SpuSize;          /* 0x2C */
    int m_AfsName;          /* 0x30: the file with the long sounds; 0: none */
};

class cSeData {
public:
    /* m_State. GUESS: the names */
    enum {
        STATE_FREE,
        STATE_LOAD,
        STATE_ALIVE,
        STATE_RELEASE
    };
    enum {
        ID_NONE = -1,
        ID_FILE = 0x7FFFFFFF /* the data has no number of its own */
    };
    /* m_Flag: what is done. GUESS: the names */
    enum {
        FLAG_READ = 0x1,
        FLAG_HEAD = 0x2,
        FLAG_AFS = 0x4,         /* the file with the long sounds is asked for */
        FLAG_AFS_END = 0x8,
        FLAG_IOP = 0x10,
        FLAG_SPU = 0x20,
        FLAG_DRIVER = 0x40,     /* the sound driver knows the block */
        FLAG_ALL = 0x7F,
        FLAG_SHRINK = 0x80,     /* the samples are no longer in main memory */
        FLAG_NOT_OWN = 0x100    /* the file was in memory already */
    };
    enum {
        PT_NO = 0x82 /* m_PtId of the first block */
    };

    /* GUESS: the names, but that of IsAlive */
    cSeData();
    void Release();
    void Move();
    int Load(int no, char *name); /* se/<name>.ses; 0: it could not begin */
    int Load(int no, int id);
    int Set(int no, u32 *data, int id);
    int IsReadEnd();
    int IsBlkFree(); /* the driver does not use the block */
    int SendIop();
    int SendSpu();
    int IsSendEnd();
    int SetHead();
    void SetDriver();
    int LoadAfs();
    int IsAlive();
    int IsFree();
    int IsRelease();
    void SetRelease();
    void SetFlag(int flag);
    int CkFlag(int flag); /* 1: all of these bits are set */
    void SetHeap();
    int SpuAlloc(int size);
    void SpuFree(int adrs);
    void GetName(int no, int id, char *name);

    int m_State;           /* 0x00 */
    int m_Flag;            /* 0x04 */
    cHeap *m_pHeap;        /* 0x08 */
    cSpuHeap *m_pSpuHeap;  /* 0x0C */
    SES_FILE *m_pData;     /* 0x10 */
    SDE_ISS_FILE *m_pIss;  /* 0x14 */
    void *m_pIop;          /* 0x18 */
    int m_SpuAdrs;         /* 0x1C */
    SDE_LONG_HED *m_pLong; /* 0x20 */
    void *m_pPtInfo;       /* 0x24: what the ADX library keeps of the file with the long sounds */
    int m_PtId;            /* 0x28 */
    int m_No;              /* 0x2C: its number in cSnd */
    int m_IopSendId;       /* 0x30 */
    int m_SpuSendId;       /* 0x34 */
    int m_DvdId;           /* 0x38 eDvdId */
    int m_Id;              /* 0x3C: of the enemy or the room */
};

#endif
