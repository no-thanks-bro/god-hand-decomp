/* The sub screen where the blows of the player are chosen. */
#ifndef CSUBSCRWAZA_H
#define CSUBSCRWAZA_H

#include "cSubScrBase.h"
#include "cCamera.h"
#include "pl00.h"

class cSubScrWaza : public cSubScrBase {
public:
    /* m_Mode */
    enum {
        MODE_MENU = 0,
        MODE_SHOP = 1 /* opened by the shop, which comes again when it ends */
    };
    /* m_Cursor */
    enum {
        STEP_COMBO = 0, /* a place for a blow is chosen */
        STEP_LIST = 1,  /* the blow for it is chosen */
        STEP_END = 2
    };
    /* m_Page */
    enum {
        PAGE_COMBO = 0, /* the blows of the combination */
        PAGE_KEY = 1    /* those of the other buttons */
    };
    enum { SELECT_BACK = -1 }; /* m_Select: the way out */
    /* places in m_pWork */
    enum {
        WORK_CURSOR = 1,
        WORK_COMBO = 2,        /* for each blow of the combination: its name, the arrow to the next one, the button */
        WORK_COMBO_ARROW = 8,
        WORK_COMBO_BUTTON = 13,
        WORK_KEY = 19,         /* the same for the other buttons */
        WORK_BACK = 24,        /* the cursor on the way out */
        WORK_PAGE_COMBO = 25,  /* one of the two halves */
        WORK_KEY_BUTTON = 26,
        WORK_HELP = 31,        /* a text and its shadow */
        WORK_HELP_CANCEL = 33,
        WORK_USED = 35,        /* the blow stands somewhere already: the text, its shadow, the name of the blow, two more parts */
        WORK_USED_NAME = 37,
        WORK_USED_KEY = 38,
        WORK_USED_BUTTON = 39,
        WORK_PAGE_KEY = 40,
        WORK_KIND_BACK = 41,
        WORK_KIND = 43,
        WORK_COMBO_SHOP = 45,  /* the mark of a blow that is not his */
        WORK_KEY_SHOP = 51,
        WORK_SHOP_HELP = 56,
        WORK_HELP_CLEAR = 57,
        WORK_NUM = 59
    };
    enum {
        WORK_NO_HIDE = 27 /* the number of the bit cIDWork::HIDE */
    };
    /* places in m_pListWork */
    enum {
        LIST_ALL = 0, /* all others hang on it */
        LIST_NO = 1,  /* for each line */
        LIST_NAME = 9,
        LIST_CURSOR = 17,
        LIST_SLIDER = 18,
        LIST_SLIDER_SIZE = 19,
        LIST_KIND = 21,
        LIST_NEW = 22,
        LIST_SHOP = 30,
        LIST_SHOP_HELP = 38,
        LIST_NUM = 39
    };
    enum {
        COMBO_NUM = 6, /* the longest combination */
        KEY_NUM = 5,
        LINE_NUM = 8,
        LIST_KIND_NUM = 11,
        KIND_NUM = 2,
        POWER_NUM = 5,
        POWER_TIME = 20,
        ID_DATA_WAZA = 5
    };

    virtual void init();
    virtual void open();
    virtual void close();
    virtual void move();
    virtual void control();
    virtual void trans();

    void setNext();
    void setSkillKind(u16 skill);

    cIDWork *m_pWork[59];         /* 0x080 */
    cIDBase m_ListId;             /* 0x170 */
    cIDWork *m_pListWork[39];     /* 0x1C0 */
    s8 m_Select;                  /* 0x25C a place of the page, SELECT_BACK */
    s8 m_ComboST;                 /* 0x25D the length of the combination */
    s16 m_Line;                   /* 0x25E the cursor, from the first line that is seen */
    s16 m_Top;                    /* 0x260 the first line that is seen */
    s8 m_ListKind;                /* 0x262 which blows the list shows, 0 to 10 */
    pl00 *m_pPl;                  /* 0x264 */
    cVec m_PlPos;                 /* 0x270 where the player stood before */
    cCamera *m_pCam;              /* 0x280 */
    s8 m_Page;                    /* 0x284 */
    cIDBase m_PowerId;            /* 0x290 */
    s16 m_PowerTime[5];           /* 0x2E0 the numbers of the damage that rise */
    int m_Power[5];               /* 0x2EC */
    s16 m_SkillNo;                /* 0x300 the blow that he shows */
    u16 m_PlFlagOld;              /* 0x302 */
    u16 m_PowerNo;                /* 0x304 */
    u32 m_IsBack;                 /* 0x308 GUESS: bit 0: the cursor goes to the way out */
    /* size 0x310 */
};

#endif
