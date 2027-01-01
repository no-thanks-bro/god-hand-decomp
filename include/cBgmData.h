/* A block of music: the file with its headers. */
#ifndef CBGMDATA_H
#define CBGMDATA_H

#include "types.h"
#include "cHeap.h"

struct SDE_LONG_HED;
struct SDE_LONG_TBL;

class cBgmData {
public:
    /* GUESS: the names of the functions, but GetHeadPtr */

    /* m_Flag: what is done */
    enum {
        FLAG_READ = 0x1,
        FLAG_HEAD = 0x2,
        FLAG_AFS = 0x4, /* the file with the music is asked for */
        FLAG_AFS_END = 0x8,
        FLAG_ALL = 0xF
    };
    /* m_PtId */
    enum {
        PT_BGM = 0x80,
        PT_EVENT = 0x81
    };

    cBgmData();
    int IsReady();
    int IsFree();
    void Release();
    void Move();
    int Load(int blk, int no);    /* 0: it could not begin */
    int Load(int blk, char *name); /* a scene */
    int IsReadEnd();
    void SetFlag(int flag);
    void SetHead();
    int CkFlag(int flag); /* 1: all of these bits are set */
    int LoadAfs();
    SDE_LONG_HED *GetHeadPtr(); /* 0: not there yet */
    SDE_LONG_TBL *GetTblPtr(int no);

    u8 field_0x00;         /* 0x00 */
    u8 field_0x01;         /* 0x01 */
    int m_Flag;            /* 0x04 */
    cHeap *m_pHeap;        /* 0x08 */
    SDE_LONG_HED *m_pHead; /* 0x0C */
    SDE_LONG_TBL *m_pTbl;  /* 0x10 */
    void *m_pPtInfo;       /* 0x14 what the ADX library keeps of the file with the music */
    int m_PtId;            /* 0x18 */
    int m_DvdId;           /* 0x1C eDvdId */
    int m_No;              /* 0x20; -1: m_Name counts */
    char m_Name[0x20];     /* 0x24 */
};

#endif
