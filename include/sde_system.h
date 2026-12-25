/* The sound driver: its work and what its parts share. */
#ifndef SDE_SYSTEM_H
#define SDE_SYSTEM_H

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

struct SDE_SYSTEM_WORK {
    /* bits of m_ResetFlag */
    enum {
        ISS_VOL = 0x1,
        ISS_PAN = 0x2,
        STR_VOL = 0x4,
        STR_PAN = 0x8,
        SSQ_VOL = 0x10,
        SSQ_PAN = 0x20
    };

    unsigned char field_0x00[0x10]; /* 0x00 */
    int m_FrameCnt;                 /* 0x10 */
    int m_OutMode;                  /* 0x14 */
    int m_SndId;                    /* 0x18: the last number given to a sound */
    unsigned char field_0x1c[6];    /* 0x1C */
    unsigned short m_ResetFlag;     /* 0x22: what the voices that play have to take over */
    unsigned char field_0x24[4];    /* 0x24 */
    SDE_SYSTEM_VOL m_Vol;           /* 0x28 */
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

extern SDE_SYSTEM_WORK Sde_system;

extern "C" {
int SdeSndIdGet();
void SdeVoiceReset(unsigned char kind, unsigned short type);
void SdeIssReqMain();
void SdeIssMain();
void SdeIssVolReset();
}

#endif
