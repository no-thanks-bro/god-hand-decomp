/* The data files of the objects and enemies: each one is loaded once, counted while it is in use, and given back when nobody needs it. */
#ifndef CDATAMANAGER_H
#define CDATAMANAGER_H

#include "types.h"
#include "cObj.h"
#include "cDvd.h"

class cHeap;

/* one data file with the sounds that belong to it */
class cDataHolder {
public:
    enum eState {
        STATE_FREE = 0,
        STATE_LOADING = 1,
        STATE_LOADED = 2,
        STATE_USED = 3,
        STATE_UNUSED = 4,
        STATE_RELEASE = 5, /* it is unloaded three frames later */
        STATE_RELEASE_2 = 6,
        STATE_RELEASE_3 = 7,
        STATE_UNLOADED = 8
    };
    enum eFlag { /* the numbers of the bits */
        FLAG_LOADING = 0,   /* the disc is still read */
        FLAG_KEEP = 1,      /* GUESS: it is never unloaded */
        FLAG_SE_RELEASE = 2 /* its sounds are not given back yet */
    };
    enum {
        SE_NUM = 10,
        LINK_NUM = 4,
        REF_LOCKED = -100,    /* in m_RefNum: nobody counts, clear() leaves it alone */
        ID_NONE = 0xFFFF,
        LINK_PARENT = 0xFFFE /* GUESS: in m_LinkId: others go when this one goes */
    };

    cDataHolder() {}

    void systemInit();
    void use();
    void unuse();
    bool isUsed();
    void move();
    void *load(eObjId id, cHeap *pHeap);
    bool isLoaded();
    void release(bool force); /* force: whoever still uses it */
    bool checkUnload();
    void unload();
    void clear();
    void set(eObjId id, void *pData);
    void loadSe(eObjId id);
    bool isSeLoaded();
    void releaseSe();
    bool isSeReleased();
    bool isLinked(u32 id);
    bool unlink(u32 id); /* 1: that was the last one */

    int m_State;            /* 0x00 eState */
    int m_RefNum;           /* 0x04 */
    int m_Flag;             /* 0x08 the bits of eFlag */
    int m_FileNo;           /* 0x0C GUESS: a number made from the id, -1: none */
    void *m_pData;          /* 0x10 */
    cHeap *m_pHeap;         /* 0x14 */
    int m_SeNum;            /* 0x18 */
    eDvdId m_DvdId;         /* 0x1C */
    int m_Id;               /* 0x20 eObjId */
    int m_SeNo[SE_NUM];     /* 0x24 the numbers for cSnd::GetSeData, -1: none */
    u32 m_LinkId[LINK_NUM]; /* 0x4C */
};

class cDataManager {
public:
    cDataManager(cDataHolder *pHolder, int num);

    void systemInit(cHeap *pHeap);
    void move();
    void *loadWait(eObjId id, cHeap &heap, bool use); /* other tasks run meanwhile; use: it counts as used at once */
    int isLoaded(eObjId id);
    void *seeDataAddress(eObjId id); /* 0 when it is not there */
    void *getDataAddress(eObjId id); /* the same, and it counts as used */
    void loadSeWait(eObjId id, eObjId seId, u32 flag);
    int remove(eObjId id);
    int setData(eObjId id, void *pData); /* data that is in memory already */
    void release(eObjId id, bool force);
    int getNo(eObjId id); /* -1: none */
    int getFreeNo();      /* -1: none */
    void clear();
    void initHolder() { /* GUESS: the name */
        cDataHolder *pHolder = m_pHolder;
        if (pHolder) {
            int i = m_Num;
            while (i--) {
                pHolder[i].systemInit();
            }
        }
    }
    int isUnload(eObjId id);

    cHeap *m_pHeap;         /* 0x0 */
    int m_Num;              /* 0x4 */
    cDataHolder *m_pHolder; /* 0x8 */
};

extern cDataManager g_DataManager;
extern cDataManager g_EmdManager; /* the enemies */

#endif
