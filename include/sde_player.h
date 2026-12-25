/* A player for a long sound of the sound driver: an ADX or AIX file inside of an AFS file. */
#ifndef SDE_PLAYER_H
#define SDE_PLAYER_H

/* GUESS: the names of the types, of their members and of the methods */

/* one long sound of a block */
struct SDE_LONG_TBL {
    enum {
        SRD_MAX = 2 /* m_SrdType: from here on never in surround */
    };

    unsigned char field_0x00[0xA]; /* 0x00 */
    unsigned char m_TrkMax;        /* 0x0A */
    unsigned char m_OutType : 2;   /* 0x0B */
    unsigned char m_SrdType : 2;
    unsigned char field_0x0b_4 : 4;
    unsigned char m_Vol;           /* 0x0C: 0 to 127 */
    unsigned char field_0x0d[0x13]; /* 0x0D */
};

struct SDE_LONG_HED {
    int field_0x00;                /* 0x0 */
    SDE_LONG_TBL *m_pTbl;          /* 0x4 */
    int field_0x08;                /* 0x8 */
};

enum {
    SDE_LONG_AFS = 0x82 /* number of the AFS file with the long sounds of block 0 */
};

class SDE_PLAYER {
public:
    /* what getStat returns */
    enum {
        STAT_NONE = 0,
        STAT_ERROR = 6 /* GUESS */
    };
    enum {
        CH_ALL = -1,
        PAN_LEFT = -15,
        PAN_RIGHT = 15,
        POS_MAX = 127
    };

    int setFile(int afs, SDE_LONG_HED *hed, int srd);
    int play(int no);
    void release();
    void stop();
    void setOutVol(float vol, int ch);
    void setPitch(float a, float b, int ch);
    void setPan(int pan, int ch);
    void setPos(int x, int y);
    int getStat();
    void setVol(float vol, int ch);
    int isSrd();
    int getChNum();

private:
    unsigned char field_0x00[0x84]; /* 0x00 */
};

extern SDE_PLAYER Sde_player[];
extern SDE_LONG_HED *Sde_long_hed[]; /* one for each block */

#endif
