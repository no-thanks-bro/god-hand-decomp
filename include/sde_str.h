/* The streams of the sound driver: music and long effects that are read while they play. */
#ifndef SDE_STR_H
#define SDE_STR_H

/* GUESS: the names of the types and of their members; most are those of the sound test menu */
struct SDE_FADE {
    short m_Vol;    /* 0x0 */
    short m_End;    /* 0x2 */
    short m_Spd;    /* 0x4 */
    short m_Time;   /* 0x6 */
};

/* one stream of a block */
struct SDE_STR_TBL {
    enum {
        TYPE_BGM = 0x1 /* m_Type; without it: an effect */
    };
    enum {
        FLAG_EFX = 0x1,
        FLAG_LOOP = 0x2
    };
    enum {
        ATTR_DUMMY = 0x8000 /* an entry without a sound */
    };
    enum {
        FADE_MAX = 4
    };

    short m_BlkNo;                /* 0x00 */
    short m_ReqNo;                /* 0x02 */
    short m_StrNo;                /* 0x04 */
    unsigned char m_Type;         /* 0x06 */
    signed char m_ChNo;           /* 0x07 */
    signed char m_SrdType;        /* 0x08 */
    unsigned char field_0x09;     /* 0x09 */
    unsigned short m_SetFlag;     /* 0x0A what SdeStrParamSet changes: 1 volume, 2 surround volume, 4 pan */
    unsigned short m_Flag;        /* 0x0C */
    unsigned short m_Attr;        /* 0x0E */
    SDE_FADE m_Fade[FADE_MAX];    /* 0x10 for two tracks each */
    unsigned int m_FadeBit;       /* 0x30 */
    short m_SteVol;               /* 0x34 */
    short m_SrdVol;               /* 0x36 */
    short m_StePan[2];            /* 0x38 */
    short m_SrdDir[2];            /* 0x3C */
    unsigned int m_TrkMax;        /* 0x40 */
    int m_SmpRate;                /* 0x44 */
    int m_Ofst;                   /* 0x48 */
    int m_Size;                   /* 0x4C */
    int m_LoopTop;                /* 0x50 */
    int m_LoopEnd;                /* 0x54 */
    signed char m_Free[4];        /* 0x58 */
    int field_0x5c;               /* 0x5C */
};

/* the sound data of a stream in its file */
struct SDE_STR_PCM {
    int m_TrkMax;                 /* 0x00 */
    int m_SmpRate;                /* 0x04 */
    int m_Ofst;                   /* 0x08 */
    int m_Size;                   /* 0x0C */
    int m_LoopTop;                /* 0x10 */
    int m_LoopEnd;                /* 0x14 */
    int field_0x18[2];            /* 0x18 */
};

struct SDE_STR_HED {
    int m_TblMax;                   /* 0x00 */
    SDE_STR_TBL *m_pTbl;            /* 0x04 */
    int field_0x08;                 /* 0x08 */
    SDE_STR_PCM *m_pPcm;            /* 0x0C */
    unsigned char field_0x10[0x10]; /* 0x10 */
};

/* a request to the driver; it works on them once in a frame */
struct SDE_STR_REQ {
    enum {
        TYPE_CTRL = 0x10 /* m_Type: change a stream that plays; else the type of a new one */
    };
    enum {
        CTRL_FADE,
        CTRL_PARAM,
        CTRL_STOP
    };

    unsigned short m_BeFlag;      /* 0x00 in use */
    short m_No;                   /* 0x02 */
    int m_SndId;                  /* 0x04 */
    unsigned char m_Type;         /* 0x08 */
    unsigned char m_Kind;         /* 0x09 */
    short m_Ctrl;                 /* 0x0A */
    short m_StrCh;                /* 0x0C */
    short field_0x0e;             /* 0x0E */
    SDE_STR_TBL m_Tbl;            /* 0x10 */
};

/* a stream that plays */
struct SDE_STR_WORK {
    /* bits of m_BeFlag */
    enum {
        BE_PLAY = 0x2,
        BE_END = 0x4, /* GUESS */
        BE_EMPTY = 0x8, /* GUESS: nothing left to read */
        BE_FADE = 0x10,
        BE_STOP = 0x20,
        BE_ERROR = 0x8000 /* GUESS */
    };
    /* bits of m_SetFlag: what the voices have to take over */
    enum {
        SET_VOL = 0x1,
        SET_PAN = 0x2
    };
    /* m_State */
    enum {
        STATE_INIT,
        STATE_WAIT,
        STATE_PLAY,
        STATE_END
    };
    enum {
        TRK_MAX = 8
    };

    unsigned short m_BeFlag;                  /* 0x00 */
    short m_No;                               /* 0x02 */
    int m_SndId;                              /* 0x04 */
    short m_BlkNo;                            /* 0x08 */
    short m_ReqNo;                            /* 0x0A */
    short m_StrNo;                            /* 0x0C */
    unsigned char m_Type;                     /* 0x0E */
    unsigned char m_Kind;                     /* 0x0F */
    unsigned short m_SetFlag;                 /* 0x10 */
    unsigned short m_Flag;                    /* 0x12 */
    unsigned short m_State;                   /* 0x14 */
    unsigned short m_StopReq;                 /* 0x16 */
    int m_TrkId[TRK_MAX];                     /* 0x18 the number of the sound of each track */
    SDE_FADE m_Fade[SDE_STR_TBL::FADE_MAX];   /* 0x38 for two tracks each */
    unsigned int m_FadeBit;                   /* 0x58 */
    short m_SteVol;                           /* 0x5C */
    short m_SrdVol;                           /* 0x5E */
    short m_OutSteVol[SDE_STR_TBL::FADE_MAX]; /* 0x60 */
    short m_OutSrdVol[SDE_STR_TBL::FADE_MAX]; /* 0x68 */
    short m_StePan[2];                        /* 0x70 */
    short m_SrdDir[2];                        /* 0x74 */
    unsigned int m_TrkMax;                    /* 0x78 */
    int m_SmpRate;                            /* 0x7C */
    int m_Ofst;                               /* 0x80 */
    int m_Size;                               /* 0x84 */
    int m_LoopTop;                            /* 0x88 */
    int m_LoopEnd;                            /* 0x8C */
    int field_0x90[4];                        /* 0x90 */
};

/* what the sound processor tells of a stream */
struct SDE_STR_STAT {
    enum {
        STAT_PLAY = 0x2,
        STAT_EMPTY = 0x8, /* GUESS */
        STAT_FREE = 0x200,
        STAT_ERROR = 0x8000 /* GUESS */
    };

    unsigned short m_Stat;          /* 0x00 */
    unsigned short field_0x02;      /* 0x02 */
    int m_SndId;                    /* 0x04 */
    int field_0x08[2];              /* 0x08 */
    unsigned short m_FuncBit;       /* 0x10 */
    unsigned short m_State;         /* 0x12 */
    int field_0x14[4];              /* 0x14 */
    int m_Ofst;                     /* 0x24 of the sound data in its file */
    int field_0x28;                 /* 0x28 */
    int m_LoopTop;                  /* 0x2C */
    int m_LoopEnd;                  /* 0x30 */
    int field_0x34[12];             /* 0x34 */
    int m_ReadTop;                  /* 0x64 */
    int m_TrnsTop;                  /* 0x68 */
    int m_PlayTop;                  /* 0x6C */
    int m_PlaySpu;                  /* 0x70 */
    int m_PlayTtl;                  /* 0x74 */
    int field_0x78[3];              /* 0x78 */
    signed char m_PlayNow;          /* 0x84 */
    signed char m_PlayOld;          /* 0x85 */
    signed char m_IopMax;           /* 0x86 */
    signed char m_SpuMax;           /* 0x87 */
    signed char field_0x88;         /* 0x88 */
    signed char m_IopEnb;           /* 0x89 */
    signed char m_SpuEnb;           /* 0x8A */
    signed char m_IopDvd;           /* 0x8B */
    signed char m_IopDma;           /* 0x8C */
    signed char m_SpuDma;           /* 0x8D */
    unsigned char field_0x8e[6];    /* 0x8E */
    unsigned short m_DvdBusy;       /* 0x94 */
    unsigned short m_DvdCmp;        /* 0x96 */
    unsigned char field_0x98[0x30]; /* 0x98 */
    unsigned short m_DmaBusy;       /* 0xC8 */
    unsigned short m_DmaCmp;        /* 0xCA */
    unsigned char field_0xcc[0x34]; /* 0xCC */
};

/* what the driver sends to it for a stream */
struct SDE_STR_OUT {
    unsigned short m_BeFlag;        /* 0x00 */
    unsigned char m_Type;           /* 0x02 */
    unsigned char m_Kind;           /* 0x03 */
    int m_SndId;                    /* 0x04 */
    short m_BlkNo;                  /* 0x08 */
    short m_ReqNo;                  /* 0x0A */
    short m_StrNo;                  /* 0x0C */
    unsigned short m_Flag;          /* 0x0E */
    int m_TrkMax;                   /* 0x10 */
    int m_SmpRate;                  /* 0x14 */
    int m_Ofst;                     /* 0x18 */
    int m_Size;                     /* 0x1C */
    int m_LoopTop;                  /* 0x20 */
    int m_LoopEnd;                  /* 0x24 */
    unsigned char field_0x28[0x18]; /* 0x28 */
};

enum {
    SDE_STR_MAX = 2,
    SDE_STR_REQ_MAX = 8,
    SDE_STR_BLK_MAX = 4,
    SDE_STR_ALL = -1 /* a stream number: all of them */
};

/* what SdeStrStatGet returns */
enum {
    SDE_STR_STAT_REQ = 0x1,
    SDE_STR_STAT_USE = 0x2,
    SDE_STR_STAT_PLAY = 0x4,
    SDE_STR_STAT_END = 0x8,
    SDE_STR_STAT_FADE = 0x10,
    SDE_STR_STAT_ERROR = 0x20 /* GUESS */
};

extern "C" {
void SdeStrInit();
void SdeStrMain();
void SdeStrVolReset();
void SdeStrReqMain();
int SdeStrReqPlay(SDE_STR_REQ *req);
int SdeStrTrkPlay(SDE_STR_WORK *work, SDE_STR_TBL *tbl, unsigned int trk);
int SdeStrReqCtrl(SDE_STR_REQ *req);
void SdeStrReqFade(SDE_STR_WORK *work, SDE_STR_REQ *req);
void SdeStrReqParam(SDE_STR_WORK *work, SDE_STR_REQ *req);
void SdeStrWorkMain();
void SdeStrStateInit(SDE_STR_WORK *work);
void SdeStrStateWait(SDE_STR_WORK *work);
void SdeStrStatePlay(SDE_STR_WORK *work);
void SdeStrStateEnd(SDE_STR_WORK *work);
void SdeStrFadeMain(SDE_STR_WORK *work);
void SdeStrFadeTrk(SDE_STR_WORK *work, int no);
void SdeStrOutMain(SDE_STR_WORK *work);
void SdeStrIopStatGet();
void SdeStrOutSet();
void SdeStrWorkEnd(SDE_STR_WORK *work);
void SdeStrVoiceSet(SDE_STR_WORK *work, unsigned short type);

SDE_STR_REQ *SdeStrReqGet();
SDE_STR_REQ *SdeStrReqSearch(short ch);

int SdeStrTblGet(short blk, short req, SDE_STR_TBL *tbl);
void SdeStrTblClear(short blk, short req, SDE_STR_TBL *tbl);
int SdeStrPlay(short ch, SDE_STR_TBL *tbl);
int SdeStrStop(short ch);
int SdeStrParamSet(short ch, SDE_STR_TBL *tbl);
int SdeStrFadeSet(short ch, short end, short time, int bit);
int SdeStrFadeSetCh(short ch, short end, short time, int bit);
int SdeStrStatGet(short ch);
}

#endif
