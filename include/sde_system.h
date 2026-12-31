/* The sound driver: its work and what its parts share. */
#ifndef SDE_SYSTEM_H
#define SDE_SYSTEM_H

#include "sifrpc.h"

/* GUESS: the names of the types and of their members */
struct SDE_SYSTEM_VOL {
    short m_MasterBgm;      /* 0x0 */
    short m_MasterSe;       /* 0x2 */
    short field_0x04;       /* 0x4 */
    short m_AdjIssSe;       /* 0x6 */
    short m_AdjStrBgm;      /* 0x8 */
    short m_AdjStrSe;       /* 0xA */
    short m_AdjSsqBgm;      /* 0xC */
    short m_AdjSsqSe;       /* 0xE */
};

/* the volumes that count now */
struct SDE_SYSTEM_NOW {
    short field_0x00;       /* 0x0 */
    short m_IssSe;          /* 0x2 */
    short m_StrBgm;         /* 0x4 */
    short m_StrSe;          /* 0x6 */
    short m_SsqBgm;         /* 0x8 */
    short m_SsqSe;          /* 0xA */
};

/* the effect of one half of the sound processor */
struct SDE_EFX {
    enum {
        TYPE_ECHO = 7,
        TYPE_DELAY = 8,
        TYPE_MAX = 10,
        DEPTH_MAX = 128,
        PARAM_MAX = 127
    };

    short m_Type;          /* 0x00 */
    unsigned short m_Flag;          /* 0x02 */
    short m_DepthL;        /* 0x04 */
    short m_DepthR;        /* 0x06 */
    short m_Delay;         /* 0x08 */
    short m_FeedBack;      /* 0x0A */
    int m_EndAdrs;                  /* 0x0C: of its memory */
    int m_Size;                     /* 0x10 */
    short m_No;                     /* 0x14 */
    int field_0x18[2];              /* 0x18 */
};

struct SDE_SYSTEM_WORK {
    /* m_OutMode */
    enum {
        OUT_MONO,
        OUT_STEREO,
        OUT_SURROUND
    };
    /* m_VoiceNum */
    enum {
        NUM_ISS,
        NUM_STR,
        NUM_SSQ,
        NUM_ALL,
        NUM_MAX
    };
    /* bits of m_ResetFlag */
    enum {
        ISS_VOL = 0x1,
        ISS_PAN = 0x2,
        STR_VOL = 0x4,
        STR_PAN = 0x8,
        SSQ_VOL = 0x10,
        SSQ_PAN = 0x20
    };
    enum {
        CORE_MAX = 2,
        IOP_STAT_MAX = 7
    };

    char m_Version[0x10];           /* 0x00 */
    int m_FrameCnt;                 /* 0x10 */
    int m_OutMode;                  /* 0x14 */
    int m_SndId;                    /* 0x18: the last number given to a sound */
    int m_VoiceGet;                 /* 0x1C: how a free voice is looked for */
    unsigned short m_Rnd;           /* 0x20 */
    unsigned short m_ResetFlag;     /* 0x22: what the voices that play have to take over */
    unsigned char m_VoiceNum[NUM_MAX]; /* 0x24: voices that play */
    SDE_SYSTEM_VOL m_Vol;           /* 0x28 */
    SDE_SYSTEM_NOW m_VolNow;        /* 0x38 */
    SDE_EFX m_Efx[CORE_MAX];        /* 0x44 */
    int m_SendFlag;                 /* 0x84: the orders have to be sent */
    int field_0x88;                 /* 0x88 */
    unsigned int m_MainTime;        /* 0x8C: how long SdeSystemMain takes, in steps of timer 1 */
    unsigned int m_MainTimeMax;     /* 0x90 */
    unsigned int m_SendTime;        /* 0x94: and the call of the sound processor */
    unsigned int m_SendTimeMax;     /* 0x98 */
    unsigned int m_SendUsec;        /* 0x9C */
    unsigned int m_SendUsecMax;     /* 0xA0 */
    int m_IopOrder;                 /* 0xA4 */
    unsigned int m_IopStat[IOP_STAT_MAX]; /* 0xA8 */
};

/* what a call of the driver's other half, on the IOP, takes and returns */
struct SDE_RPC {
    enum {
        CMD_INIT_0,   /* GUESS */
        CMD_INIT_1,   /* GUESS */
        CMD_FRAME,
        CMD_ISS_DATA,
        CMD_SSQ_DATA = 6
    };

    int m_Send[16];                 /* 0x00 */
    int m_Recv[16];                 /* 0x40 */
    int field_0x80[0x17];           /* 0x80 */
    sceSifClientData m_Client;      /* 0xDC */
};

/* the kinds of sound a voice belongs to */
enum {
    SDE_KIND_ISS = 1,
    SDE_KIND_STR = 2,
    SDE_KIND_SSQ = 4
};

/* what SdeVoiceReset sets anew */
enum {
    SDE_RESET_VOL = 1,
    SDE_RESET_PAN = 2 /* GUESS */
};

enum {
    SDE_IOP_BUF_SIZE = 0x800 /* of the orders and of the states */
};

extern SDE_SYSTEM_WORK Sde_system;
extern SDE_RPC Sde_rpc;
extern float Sde_pan_tbl[361][2]; /* volume of the left and the right side, in steps of half a degree */
extern short deciBelTbl[128];      /* the volume 0 to 127 in tenths of a decibel */
extern SDE_EFX Sde_efx_out[SDE_SYSTEM_WORK::CORE_MAX]; /* behind the orders for the voices */
extern int Sde_iop_order;
extern int Sde_iop_stat[SDE_SYSTEM_WORK::IOP_STAT_MAX];

extern "C" {
int SdeSndIdGet();
void SdeRpcBind();
int SdeRpcCall(int cmd);
void SdeWorkInit();
void SdeSystemInit();
void SdeSystemMain(); /* once in a frame */
void SdeSystemStatGet(SDE_SYSTEM_WORK *sys);
void SdeSystemOrderSet(SDE_SYSTEM_WORK *sys);
void SdeSystemSend();
void SdeSystemVolGet(SDE_SYSTEM_VOL *vol);
void SdeSystemVolSet(SDE_SYSTEM_VOL *vol);
int SdeSystemOutModeGet();
void SdeSystemOutModeSet(int mode);
void SdePlayVolReset(unsigned char kind);
void SdeEfxGet(short core, SDE_EFX *efx);
int SdeEfxSet(short core, SDE_EFX *efx); /* -1: a value is not allowed */
int SdeEfxSizeGet(short type);
void SdeEfxOutSet();
void SdeEfxInit();
short SdeVolMul(short vol, short adj);
unsigned char SdeRnd();
void SdePanVolGet(unsigned short ang, float *left, float *right);
void SdeVoiceReset(unsigned char kind, unsigned short type);
void SdeIssReqMain();
void SdeIssMain();
void SdeIssVolReset();
}

#endif
