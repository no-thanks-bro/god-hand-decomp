/* What happens in a motion besides the motion itself: speeds, sounds, flags and effects, each at its frames. GUESS: the names of all but SEQ_DATA_HEADER_1 */
#ifndef SEQDATA_H
#define SEQDATA_H

#include "types.h"

#define SEQ_MAGIC 0x514553 /* "SEQ" */

/* The head of the file; the places of the lists are counted from its start */
struct SEQ_DATA_HEADER_1 {
    u8 m_Magic[4];       /* 0x00: SEQ */
    u8 field_0x04[0x4];  /* 0x04 */
    u16 m_SpdOfs;        /* 0x08 */
    u16 m_SpdNum;        /* 0x0A */
    u16 m_SeOfs;         /* 0x0C */
    u16 m_SeNum;         /* 0x0E */
    u16 m_FlagOfs;       /* 0x10 */
    u16 m_FlagNum;       /* 0x12 */
    u16 m_EffectOfs;     /* 0x14 */
    u16 m_EffectNum;     /* 0x16 */
    u8 field_0x18;       /* 0x18 */
    u8 m_SpdVersion;     /* 0x19: of the lists; only 1 is known */
    u8 m_SeVersion;      /* 0x1A */
    u8 m_FlagVersion;    /* 0x1B */
    u8 m_EffectVersion;  /* 0x1C */
};

/* how fast the motion is played from the frame m_Start up to m_End */
struct SEQ_SPD_DATA {
    u16 m_Start; /* 0x0 */
    u16 m_End;   /* 0x2 */
    f32 m_Speed; /* 0x4 */
};

struct SEQ_SE_DATA {
    enum {
        FLAG_4 = 0x1 /* only while cObjBase::m_MotionEndCnt is 0 */
    };

    u16 m_Frame;      /* 0x0 */
    u16 m_No;         /* 0x2 */
    u16 m_RandNum;    /* 0x4: one of so many sounds from m_No on; 0: always the same */
    u8 m_Flag;        /* 0x6 */
    u8 field_0x7;     /* 0x7 */
    u8 m_Blk;         /* 0x8: eSeBlk; the bits 4 and 5 are the highest ones of the number */
    u8 field_0x9[0x3]; /* 0x9 */
};

struct SEQ_FLAG_DATA {
    u16 m_Start;   /* 0x0 */
    u16 m_End;     /* 0x2 */
    u16 m_Flag;    /* 0x4: for cObjBase::m_SeqFlag */
    u16 field_0x6; /* 0x6 */
};

struct SEQ_EFFECT {
    int m_No;       /* 0x0: -1 = none */
    u16 m_Frame;    /* 0x4 */
    u8 field_0x6;   /* 0x6 */
    u8 m_DataType;  /* 0x7: eEffDataType */
    u8 m_Id;        /* 0x8: eEffId */
    u8 m_PartsNo;   /* 0x9 */
    u8 m_Flag;      /* 0xA: OBJ_SEQ_EFFECT::FLAG_...; 2: ends in another way */
};

class cObjBase;
struct SEQ_DATA_HEADER_1;

int isSeqData(SEQ_DATA_HEADER_1 *pSeq); /* does the file begin as it must? GUESS: the name */
void Motion_seq_ctr(cObjBase *pObj, SEQ_DATA_HEADER_1 *pSeq); /* what the sequence of the motion says for this frame */
SEQ_SPD_DATA Motion_seq_readSpdData(void *pData, u8 version);
SEQ_SE_DATA Motion_seq_readSeData(void *pData, u8 version);
SEQ_FLAG_DATA Motion_seq_readFlagData(void *pData, u8 version);
SEQ_EFFECT Motion_seq_readEffectData(void *pData, u8 version);

#endif
