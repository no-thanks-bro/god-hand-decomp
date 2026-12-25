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
    unsigned char m_ChNo;         /* 0x07 */
    unsigned char m_SrdType;      /* 0x08 */
    unsigned char field_0x09;     /* 0x09 */
    unsigned short m_SetFlag;     /* 0x0A: what SdeStrParamSet changes: 1 volume, 2 surround volume, 4 pan */
    unsigned short m_Flag;        /* 0x0C */
    unsigned short m_Attr;        /* 0x0E */
    SDE_FADE m_Fade[FADE_MAX];    /* 0x10: for two tracks each */
    unsigned int m_FadeBit;       /* 0x30 */
    short m_SteVol;               /* 0x34 */
    short m_SrdVol;               /* 0x36 */
    short m_StePan[2];            /* 0x38 */
    short m_SrdDir[2];            /* 0x3C */
    int m_TrkMax;                 /* 0x40 */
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
    short m_TblMax;               /* 0x00 */
    SDE_STR_TBL *m_pTbl;          /* 0x04 */
    int field_0x08;               /* 0x08 */
    SDE_STR_PCM *m_pPcm;          /* 0x0C */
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

    unsigned short m_BeFlag;      /* 0x00: in use */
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
        BE_FADE = 0x10,
        BE_ERROR = 0x8000 /* GUESS */
    };

    unsigned short m_BeFlag;      /* 0x00 */
    short m_No;                   /* 0x02 */
    int m_SndId;                  /* 0x04 */
    unsigned char field_0x08[0x98]; /* 0x08 */
};

enum {
    SDE_STR_MAX = 2,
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

extern SDE_STR_HED Sde_str_hed[];
extern SDE_STR_WORK Sde_str_work[];

extern "C" {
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
