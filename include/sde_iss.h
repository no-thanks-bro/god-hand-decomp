/* The one shot sounds of the sound driver and the voices that play them and the sequences. */
#ifndef SDE_ISS_H
#define SDE_ISS_H

#include "sde_str.h"

/* GUESS: the names of the types and of their members */
struct SDE_ISS_TBL {
    enum {
        FLAG_EFX = 0x1 /* m_Flag */
    };
    enum {
        ATTR_NO_DIST = 0x1,    /* the distance changes nothing */
        ATTR_NO_SRD = 0x2,     /* m_Attr: a long sound is not put into the room with stereo output */
        ATTR_NO_SRD_DPL = 0x4, /* the same with surround output */
        ATTR_PRIO_F = 0x10,    /* GUESS: m_Attr: among sounds of one priority the first wins */
        ATTR_CHANGE = 0x20,    /* takes the channel of a sound with the same priority */
        ATTR_DUMMY = 0x8000    /* an entry without a sound */
    };
    enum {
        LONG_NONE = 0xFFFF /* m_LongNo */
    };
    /* bits of m_SetFlag: what a request changes. GUESS: the names */
    enum {
        CHANGE_STE_VOL = 0x1,
        CHANGE_SRD_VOL = 0x2,
        CHANGE_PAN = 0x4,
        CHANGE_PITCH = 0x8
    };

    short m_BlkNo;                /* 0x00 */
    short m_ReqNo;                /* 0x02 */
    short m_SmpNo;                /* 0x04 */
    signed char m_ChNo;           /* 0x06: the first channel */
    signed char m_ChMax;          /* 0x07: the last one, counted from the first */
    signed char m_Prio;           /* 0x08 */
    signed char m_SrdType;        /* 0x09 */
    unsigned short m_SetFlag;     /* 0x0A: CHANGE_... */
    unsigned short m_Flag;        /* 0x0C */
    unsigned short m_Attr;        /* 0x0E */
    short m_SteVol;               /* 0x10 */
    short m_SrdVol;               /* 0x12 */
    short m_StePan;               /* 0x14 */
    short m_SrdDir;               /* 0x16 */
    short m_PitchMin;             /* 0x18 */
    short m_PitchMax;             /* 0x1A */
    unsigned short m_PitchAdd;    /* 0x1C */
    signed char m_Curve;          /* 0x1E: the curves for the distance, in m_pCurve of the block */
    signed char field_0x1f;       /* 0x1F */
    signed char m_Free[4];        /* 0x20 */
    unsigned char m_Free2[4];     /* 0x24 */
    unsigned short m_LongNo;      /* 0x28: a long sound: its number in the block */
    unsigned short field_0x2a[3]; /* 0x2A */
};

/* the curves of a block; places are counted from its top */
struct SDE_CURVE_HED {
    int field_0x00;               /* 0x00 */
    int m_SetOfs;                 /* 0x04: of the SDE_CURVE_SET */
    int m_VolOfs;                 /* 0x08: of the SDE_CURVE for the volume */
    int m_PitchOfs;               /* 0x0C: and for the pitch */
};

/* the curves a sound uses; below 0: none */
struct SDE_CURVE_SET {
    signed char m_SteVol;         /* 0x0 */
    signed char m_StePitch;       /* 0x1 */
    signed char m_SrdVol;         /* 0x2 */
    signed char m_SrdPitch;       /* 0x3 */
};

struct SDE_CURVE {
    int m_PointOfs;               /* 0x0 */
    unsigned short field_0x04;    /* 0x4 */
    unsigned short m_PointMax;    /* 0x6 */
};

struct SDE_CURVE_POINT {
    short m_Dist;                 /* 0x0 */
    short m_Val;                  /* 0x2 */
};

/* the sounds of a block */
struct SDE_ISS_HED {
    int m_TblMax;                 /* 0x00 */
    SDE_ISS_TBL *m_pTbl;          /* 0x04 */
    int m_IopAdrs;                /* 0x08: the head of the sounds in the memory of the IOP */
    int m_SpuAdrs;                /* 0x0C: the sounds in the memory of the SPU */
    SDE_CURVE_HED *m_pCurve;      /* 0x10: how the distance changes volume and pitch */
    int m_SsqMax;                 /* 0x14: the sequences of the file, as in SDE_SSQ_HED */
    void *m_pSsq;                 /* 0x18 */
    void *m_pSeq;                 /* 0x1C */
};

/* the same in the file: places are counted from its top */
struct SDE_ISS_FILE {
    int m_TblMax;                 /* 0x00 */
    int m_TblOfs;                 /* 0x04 */
    int field_0x08[2];            /* 0x08 */
    int m_CurveOfs;               /* 0x10 */
    int m_SsqMax;                 /* 0x14: the sequences */
    int m_SsqOfs;                 /* 0x18: of their SDE_SSQ_TBL */
    int m_SeqOfs;                 /* 0x1C: of SDE_SSQ_HED::m_pSeq */
};

/* a request to the driver; it works on them once in a frame */
struct SDE_ISS_REQ {
    enum {
        TYPE_CTRL = 0x10 /* m_Type: change a sound that plays; else the type of a new one */
    };

    unsigned short m_BeFlag;      /* 0x00: in use */
    short m_No;                   /* 0x02 */
    int m_SndId;                  /* 0x04 */
    int m_OwnerId;                /* 0x08: the sequence or stream it belongs to */
    unsigned char m_Type;         /* 0x0C */
    unsigned char m_Kind;         /* 0x0D */
    short m_Ctrl;                 /* 0x0E: 0 stop */
    short m_Time;                 /* 0x10: of the fade before the end */
    short m_OwnerNo;              /* 0x12 */
    unsigned short m_OwnerTrk;    /* 0x14 */
    unsigned short m_SsqFlag;     /* 0x16 */
    unsigned short m_SteVol;      /* 0x18 */
    unsigned short m_SrdVol;      /* 0x1A */
    unsigned short m_Pan;         /* 0x1C */
    unsigned short m_Pitch;       /* 0x1E */
    SDE_ISS_TBL m_Tbl;            /* 0x20 */
};

struct SDE_VOICE;

/* one channel: a sound of the game that has a voice */
struct SDE_CHANNEL {
    unsigned short m_BeFlag;      /* 0x00 */
    short m_No;                   /* 0x02 */
    unsigned char m_Type;         /* 0x04 */
    unsigned char m_Kind;         /* 0x05 */
    unsigned short m_LongNo;      /* 0x06 */
    SDE_VOICE *m_pVoice;          /* 0x08 */
    unsigned int m_FrameCnt;      /* 0x0C */
    int m_SndId;                  /* 0x10 */
    int m_OwnerId;                /* 0x14: the sequence or stream it belongs to */
    unsigned short m_OwnerNo;     /* 0x18 */
    short m_BlkNo;                /* 0x1A */
    unsigned short m_ReqNo;       /* 0x1C */
    signed char m_Prio;           /* 0x1E */
    unsigned char field_0x1f;     /* 0x1F */
};

/* one voice of the hardware, or one of the three players for long sounds */
struct SDE_VOICE {
    /* bits of m_BeFlag */
    enum {
        BE_PLAY = 0x2,
        BE_STOP = 0x10,
        BE_FADE_END = 0x20,
        BE_FADE = 0x40,
        BE_WAIT = 0x8000 /* GUESS */
    };
    /* bits of m_SetFlag: what has to be calculated anew */
    enum {
        SET_VOL = 0x1,
        SET_PAN = 0x2,
        SET_PITCH = 0x4,
        SET_OUT = 0x8
    };
    /* bits of m_SsqFlag */
    enum {
        SSQ_OWN_PAN = 0x2 /* the pan of the sound itself, not the one of the sequence */
    };

    unsigned short m_BeFlag;      /* 0x00 */
    short m_No;                   /* 0x02 */
    unsigned char m_Type;         /* 0x04 */
    unsigned char m_Kind;         /* 0x05 */
    unsigned short m_SetFlag;     /* 0x06 */
    SDE_CHANNEL *m_pChannel;      /* 0x08 */
    int m_FrameCnt;               /* 0x0C */
    int m_SndId;                  /* 0x10 */
    int m_OwnerId;                /* 0x14: the sequence or stream it belongs to */
    unsigned short m_OwnerNo;     /* 0x18 */
    unsigned short m_OwnerTrk;    /* 0x1A */
    unsigned short m_BlkNo;       /* 0x1C */
    unsigned short m_ReqNo;       /* 0x1E */
    unsigned short m_SmpNo;       /* 0x20 */
    unsigned short m_Flag;        /* 0x22 */
    unsigned short m_SsqFlag;     /* 0x24 */
    short m_ReqSteVol;            /* 0x26 */
    short m_ReqSrdVol;            /* 0x28 */
    short m_ReqVol;               /* 0x2A: the one of the two that the sound output needs */
    short m_ReqPan;               /* 0x2C */
    unsigned short m_ReqPitch;    /* 0x2E */
    SDE_FADE m_Fade;              /* 0x30 */
    short m_SteVol;               /* 0x38 */
    short m_SrdVol;               /* 0x3A */
    short m_Vol;                  /* 0x3C */
    unsigned short m_OutVol;      /* 0x3E */
    short m_StePan;               /* 0x40 */
    short m_SrdDir;               /* 0x42 */
    short m_OutPan;               /* 0x44 */
    unsigned short m_PitchRnd;    /* 0x46 */
    unsigned short m_PitchAdd;    /* 0x48 */
    unsigned short m_OutPitch;    /* 0x4A */
    unsigned short m_OutVolL;     /* 0x4C */
    unsigned short m_OutVolR;     /* 0x4E */
};

/* what the sound processor tells of a voice */
struct SDE_VOICE_STAT {
    enum {
        STAT_PLAY = 0x2,
        STAT_STOP = 0x10,
        STAT_END = 0x80,
        STAT_WAIT = 0x8000 /* GUESS */
    };

    unsigned short m_Stat;        /* 0x0 */
    unsigned short field_0x02;    /* 0x2 */
    int m_SndId;                  /* 0x4 */
};

/* what the driver sends to it for a voice */
struct SDE_VOICE_OUT {
    unsigned short m_BeFlag;      /* 0x00 */
    unsigned char m_Type;         /* 0x02 */
    unsigned char m_Kind;         /* 0x03 */
    int m_SndId;                  /* 0x04 */
    int m_OwnerId;                /* 0x08 */
    unsigned short m_BlkNo;       /* 0x0C */
    unsigned short m_ReqNo;       /* 0x0E */
    unsigned short m_SmpNo;       /* 0x10 */
    unsigned short m_OwnerNo;     /* 0x12 */
    unsigned short m_OwnerTrk;    /* 0x14 */
    unsigned short m_Flag;        /* 0x16 */
    unsigned short m_Pitch;       /* 0x18 */
    unsigned short m_VolL;        /* 0x1A */
    unsigned short m_VolR;        /* 0x1C */
    unsigned short field_0x1e;    /* 0x1E */
};

enum {
    SDE_ISS_BLK_MAX = 48,
    SDE_ISS_REQ_MAX = 48,
    SDE_VOICE_HARD = 48,   /* the voices of the hardware */
    SDE_VOICE_CORE = 24,   /* those of one of its two halves */
    SDE_VOICE_LONG = 3,    /* the players for long sounds behind them */
    SDE_VOICE_MAX = SDE_VOICE_HARD + SDE_VOICE_LONG,
    SDE_VOICE_KIND_LONG = 0x8, /* m_Kind: played by one of those three */
    SDE_FADE_VOL_MAX = 0x7F00
};

/* what SdeIssStatGet returns */
enum {
    SDE_ISS_STAT_STOP,
    SDE_ISS_STAT_REQ,
    SDE_ISS_STAT_PLAY
};

struct SDE_LONG_HED;

extern "C" {
void SdeIssDataSet(short blk, SDE_ISS_FILE *file, int iopAdrs, int spuAdrs, SDE_LONG_HED *hed);
int SdeIssTblGet(short blk, short req, SDE_ISS_TBL *tbl);
void SdeIssTblClear(short blk, short req, SDE_ISS_TBL *tbl);
int SdeIssPlay(SDE_ISS_TBL *tbl, int id); /* id 0: a new number; returns the number, 0: no sound */
int SdeIssParamSet(int id, SDE_ISS_TBL *tbl);
int SdeIssStop(int id, short time);
int SdeIssStatGet(int id);
int SdeIssBlkStatGet(short blk);
int SdeIssIsUse(); /* one shot sounds wait or play */
int SdeIssDistSet(SDE_ISS_TBL *tbl, short dist);
int SdeCurveVolGet(short dist, SDE_ISS_TBL *tbl, short *vol); /* -1: no such curve, 1: the volume is 0 for it */
int SdeCurvePitchGet(short dist, SDE_ISS_TBL *tbl, short *pitch);
int SdeAngToPan(short ang, short *pan);
int SdeIssDirSet(SDE_ISS_TBL *tbl, short ang);
void SdeIssInit();
void SdeIssReqMain();
int SdeIssReqPlay(SDE_ISS_REQ *req);
void SdeChannelInit(SDE_CHANNEL *ch, SDE_ISS_REQ *req);
void SdeVoiceInit(SDE_VOICE *voice, SDE_ISS_REQ *req);
void SdeVoiceInitVol(SDE_VOICE *voice, SDE_ISS_REQ *req);
void SdeVoiceInitPan(SDE_VOICE *voice, SDE_ISS_REQ *req);
void SdeVoiceInitPitch(SDE_VOICE *voice, SDE_ISS_REQ *req);
int SdeIssReqCtrl(SDE_ISS_REQ *req);
void SdeIssReqStop(SDE_ISS_REQ *req);
void SdeIssReqFadeOut(SDE_ISS_REQ *req);
void SdeIssReqParam(SDE_ISS_REQ *req);
void SdeVoiceSetVol(SDE_VOICE *voice, SDE_ISS_REQ *req, unsigned short bit);
void SdeVoiceSetPan(SDE_VOICE *voice, SDE_ISS_REQ *req, unsigned short bit);
void SdeVoiceSetPitch(SDE_VOICE *voice, SDE_ISS_REQ *req, unsigned short bit);
int SdeIssReqSrdGet(SDE_ISS_REQ *req);
void SdeVoiceLongVol(SDE_VOICE *voice);
void SdeVoiceLongPan(SDE_VOICE *voice);
void SdeVoiceStatGet();
void SdeChannelCount();
void SdeVoiceMain();
void SdeVoiceFade(SDE_VOICE *voice);
void SdeVoiceCalc(SDE_VOICE *voice);
void SdeVoiceOutSet();
void SdeVoiceWorkInit();
SDE_CHANNEL *SdeChannelGet(SDE_ISS_TBL *tbl);
SDE_CHANNEL *SdeChannelGetPrio(SDE_ISS_TBL *tbl);
SDE_CHANNEL *SdeChannelSearchId(int id);
SDE_CHANNEL *SdeChannelSearchSub(int id);
SDE_CHANNEL *SdeChannelSearchBlk(unsigned short blk);
void SdeChannelFree(SDE_VOICE *voice);
SDE_ISS_REQ *SdeIssReqGet();
SDE_ISS_REQ *SdeIssReqSearchId(unsigned char kind, int id);
SDE_ISS_REQ *SdeIssReqSearchBlk(unsigned char kind, short blk);
SDE_VOICE *SdeVoiceGet(signed char ch);
SDE_VOICE *SdeVoiceGetAny(signed char ch);
SDE_VOICE *SdeVoiceGetCore(signed char ch);
SDE_VOICE *SdeVoiceGetCh(signed char ch);
void SdeVoiceClear(SDE_VOICE *voice);
void SdeVoiceCalcVol(SDE_VOICE *voice);
void SdeVoiceCalcOut(SDE_VOICE *voice);
void SdeVoiceCalcPan(SDE_VOICE *voice);
void SdeVoiceCalcPitch(SDE_VOICE *voice);
short SdePitchRand(SDE_ISS_TBL *tbl);
void SdeVoiceStop(SDE_VOICE *voice);
void SdeVoiceFadeOut(SDE_VOICE *voice, short time);
void SdeFadeSpdSet(SDE_FADE *fade);
void SdeFadeStep(SDE_FADE *fade);
}

#endif
