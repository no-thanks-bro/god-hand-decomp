/* The two-dimensional parts of the screen: their files, textures and works. */
#ifndef CIDMANAGER_H
#define CIDMANAGER_H

#include "cIDParam.h"
#include "types.h"

/* the files that can be loaded at the same time */
enum eIdData {
    ID_DATA_COMMON = 1,  /* GUESS: it stays when a room ends */
    ID_DATA_BOSS_BAR = 3,
    ID_DATA_MENU = 4,
    ID_DATA_TICKET = 25,
    ID_DATA_LAST_BOSS_BAR = 28,
    ID_DATA_TUTORIAL = 29,
    ID_DATA_JUKE_BOX = 30,
    ID_DATA_GOD_REEL = 6,
    ID_DATA_MAP = 7,
    ID_DATA_OPTION = 8,
    ID_DATA_BONUS = 9,
    ID_DATA_SAVE = 11,
    ID_DATA_COLISEUM = 21,
    ID_DATA_MIDDLE_BOSS = 13,
    ID_DATA_SHOP_ENTRANCE = 22,
    ID_DATA_OPTION_T = 27,
    ID_DATA_NUM = 32,
    ID_DATA_DEFAULT = 33 /* no file: the texture that is always there */
};

/* the number of a group in its file */
enum eIdNo {
    ID_NO_NONE = 0, /* also the bars of the player in the common file */
    /* in the file of ID_DATA_MIDDLE_BOSS */
    ID_NO_MIDDLE_BOSS_BAR = 1,
    /* the texts (cIDBase::setPackedMessData) in the file of ID_DATA_SAVE, ID_DATA_GOD_REEL, ID_DATA_MAP, ID_DATA_TUTORIAL, ID_DATA_JUKE_BOX */
    ID_NO_SAVE_MESS = 1,
    ID_NO_GOD_REEL_MESS = 1,
    ID_NO_MAP_MESS = 1,
    ID_NO_TUTORIAL_MESS = 1,
    ID_NO_JUKE_BOX_MESS = 1,
    /* in those of ID_DATA_OPTION and ID_DATA_OPTION_T */
    ID_NO_OPTION_MESS = 2,
    /* in the file of ID_DATA_COMMON */
    ID_NO_PL_BAR_LEVEL = 1,
    ID_NO_LOADING = 2,
    ID_NO_GAME_OVER = 3,
    ID_NO_ACT_BUTTON = 4,
    ID_NO_ROULETTE = 5,
    ID_NO_EM_BAR_BOSS = 6,
    ID_NO_EM_BAR_NORMAL = 7,
    ID_NO_EM_BAR_DEVIL = 8,
    ID_NO_ALERT = 10,
    ID_NO_PL_BAR_GOD = 12,
    ID_NO_RADER_BACK = 13,
    ID_NO_RADER_ARROW = 14,
    ID_NO_RADER = 15,
    ID_NO_MESS = 17,
    ID_NO_GET_POINT = 18,
    ID_NO_GOLD = 19,
    ID_NO_PL_BAR_DANGER = 20,
    ID_NO_RADER_ARROW_EM = 21,
    ID_NO_GOLD_ADD = 24,
    ID_NO_ROULETTE_CLOCK = 25,
    ID_NO_ROULETTE_CLOCK_FRONT = 26,
    ID_NO_EM_BAR_EM23 = 27,
    ID_NO_EM_BAR_EM09 = 28,
    ID_NO_SCROLL = 29,
    ID_NO_SCROLL_OTHER = 30,
    ID_NO_ITEM = 31,
    ID_NO_GAME_OVER_COLISEUM = 32
};

/* the number of a texture in the file of ID_DATA_COMMON */
enum {
    ID_TEX_ROULETTE_CLOCK = 14, /* the time that is left in cCockRoulette */
    ID_TEX_GAME_LEVEL = 33, /* the way to the next level in cCockPlBar */
    ID_TEX_RADER = 54 /* the marks of cCockRader */
};

class cIDManager {
public:
    enum {
        WORK_NUM = 640,
        RECORD_NUM = 100
    };

    /* Both begin with the number of entries, then their offsets; an entry 0 is empty. */
    struct DATA {
        u32 *pGroup; /* 0x0 */
        u32 *pTex;   /* 0x4 */
    };

    /* works that were taken together */
    struct RECORD {
        eIdData data;   /* 0x0 */
        eIdNo no;       /* 0x4 */
        cIDWork *pWork; /* 0x8 */
        s8 num;         /* 0xC */
        u8 used;        /* 0xD */
    };

    void systemInit(unsigned int *pFile);
    void clearData();
    void setIDData(eIdData data, unsigned int *pFile);
    u32 *getGroupAddr(eIdData data, unsigned int no); /* 0: there is none */
    u32 *getTexAddr(eIdData data, unsigned int no);
    u32 *getCommonTexAddr(unsigned int no);
    cIDWork *allocWork(int num, eIdData data, eIdNo no);
    int releaseWork(cIDWork *pWork, eIdData data, eIdNo no); /* only the ones that were taken last */
    /* language -1: the one that is set. 0: there is no file for it, path is the one for all languages */
    int getLocalFileName(char *path, char *name, signed char language);
    void releaseIDData(eIdData data) { /* GUESS: the name */
        m_Data[data].pTex = 0;
        m_Data[data].pGroup = 0;
    }
    int releaseRoom(); /* gives back all works but the common ones */

private:
    DATA m_Data[ID_DATA_NUM];     /* 0x00000 */
    RECORD m_Record[RECORD_NUM];  /* 0x00100 */
    u32 m_RecordNum;              /* 0x00740 */
    cIDWork m_Work[WORK_NUM];     /* 0x00744 */
    int m_WorkNum;                /* 0x1B544 works in use */
};

/* GUESS: the name of this type; the game has none for it */
struct ID_SYS {
    cIDManager *pManager; /* the one that new groups use */
};

extern ID_SYS *IDSys;
extern cIDManager *IDManager;
inline ID_SYS *&getIDSys() { return IDSys; }
inline cIDManager *&getIDManager() { return IDManager; }

#endif
