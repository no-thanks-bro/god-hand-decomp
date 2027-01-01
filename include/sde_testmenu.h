/* The test menu of the sound system. */
#ifndef SDE_TESTMENU_H
#define SDE_TESTMENU_H

#include "sde_iss.h"
#include "sde_ssq.h"
#include "sde_system.h"

/* GUESS: the names of the types and of their members */
struct sdeTestMenu {
    enum {
        KEY_L2 = 0x1,
        KEY_R2 = 0x2,
        KEY_L1 = 0x4,
        KEY_R1 = 0x8,
        KEY_TRIANGLE = 0x10,
        KEY_CIRCLE = 0x20,
        KEY_CROSS = 0x40,
        KEY_SQUARE = 0x80,
        KEY_ACTION = 0xF0, /* one of the four above */
        KEY_SELECT = 0x100,
        KEY_START = 0x800,
        KEY_UP = 0x1000,
        KEY_RIGHT = 0x2000,
        KEY_DOWN = 0x4000,
        KEY_LEFT = 0x8000,
        KEY_ARROW = 0xF000, /* one of the four above */
        KEY_LSTICK_RIGHT = 0x10000000, /* GUESS: a stick */
        KEY_LSTICK_LEFT = 0x20000000,  /* GUESS: a stick */
        KEY_LSTICK = 0x0F000000,       /* GUESS: a stick */
        KEY_ANALOG_RIGHT = 0x40000000, /* GUESS: a stick */
        KEY_ANALOG_LEFT = 0x80000000   /* GUESS: a stick */
    };
    /* m_Mode: the lines of the menu */
    enum {
        MODE_ISS,
        MODE_STR,
        MODE_SSQ,
        MODE_EFX,
        MODE_VOL,
        MODE_ADX,
        MODE_MAX
    };
    /* m_Kind */
    enum {
        KIND_ISS,
        KIND_STR,
        KIND_SSQ,
        KIND_MAX
    };
    enum {
        VOL_ITEM_MAX = 7,
        PATH_SIZE = 0x100
    };

    int m_Cnt;                                /* 0x00 */
    signed char m_End;                        /* 0x04 the test in work is finished */
    signed char m_Mode;                       /* 0x05 */
    signed char m_StrPage;                    /* 0x06 0 the table entry, 1 the stream that plays */
    signed char m_Kind;                       /* 0x07 of the sound */
    signed char field_0x08;                   /* 0x08 */
    int m_SndId;                              /* 0x0C the last sound played */
    short m_BlkMax[KIND_MAX];                 /* 0x10 */
    short m_BlkNo[KIND_MAX];                  /* 0x16 */
    short m_ReqNo[KIND_MAX];                  /* 0x1C */
    signed char m_ItemSave[KIND_MAX];         /* 0x22 m_Item of each kind */
    signed char m_Item;                       /* 0x25 the line of the table entry */
    signed char m_VolItem;                    /* 0x26 */
    signed char m_Core;                       /* 0x27 of the effect */
    signed char m_EfxItem;                    /* 0x28 */
    signed char m_EfxChange;                  /* 0x29 changed, not set yet */
    unsigned int m_KeyOn;                     /* 0x2C held down */
    unsigned int field_0x30;                  /* 0x30 */
    unsigned int m_KeyTrg;                    /* 0x34 pressed in this frame */
    unsigned int m_KeyRep;                    /* 0x38 the same, repeated while held down */
    unsigned char field_0x3c[0x20];           /* 0x3C */
    unsigned char field_0x5c[2][0x20];        /* 0x5C */
    SDE_ISS_TBL m_Iss;                        /* 0x9C */
    SDE_STR_TBL m_Str;                        /* 0xCC */
    SDE_SSQ_TBL m_Ssq;                        /* 0x12C */
    SDE_SYSTEM_VOL m_Vol;                     /* 0x15C */
    SDE_EFX m_Efx[SDE_SYSTEM_WORK::CORE_MAX]; /* 0x16C */
    unsigned char field_0x1ac[6];             /* 0x1AC */
    char m_Path[3][PATH_SIZE];                /* 0x1B2 */
    unsigned char field_0x4b2[0x86AA];        /* 0x4B2 */
};

/* a value that the menu changes */
struct SDE_TEST_ITEM {
    /* m_Type: its size, or which bits it is made of */
    enum {
        TYPE_CHAR,
        TYPE_SHORT,
        TYPE_ISS_PRIO,
        TYPE_STR_TYPE,
        TYPE_STR_LOOP,
        TYPE_SSQ_TYPE,
        TYPE_SSQ_PRIO,
        TYPE_SSQ_PAN,
        TYPE_SSQ_EFX
    };
    /* m_Edit */
    enum {
        EDIT_NONE,
        EDIT_VAL,
        EDIT_FLAG
    };

    void *m_pVal;                  /* 0x00 */
    short field_0x04;              /* 0x04 */
    short m_Y;                     /* 0x06 its line */
    signed char m_Type;            /* 0x08 */
    signed char m_Edit;            /* 0x09 */
    short m_Min;                   /* 0x0A */
    short m_Max;                   /* 0x0C */
    short m_Step;                  /* 0x0E */
    short m_StepFast;              /* 0x10 with R1 */
};

/* lines of the lists: m_Item */
enum {
    SDE_TEST_ISS_CURVE = 1,
    SDE_TEST_ISS_PITCH_MIN = 7,
    SDE_TEST_ISS_PITCH_MAX = 8,
    SDE_TEST_ISS_CH_NO = 9,
    SDE_TEST_ISS_CH_MAX = 10,
    SDE_TEST_STR_STE_VOL = 7,
    SDE_TEST_SSQ_STE_VOL = 3,
    SDE_TEST_SSQ_CURVE = 10,
    SDE_TEST_EFX_ITEM_MAX = 6
};

extern sdeTestMenu Sde_test_menu;

extern "C" {
void SdeTestMenuInit();
void SdeTestMenuSelect(sdeTestMenu *menu);
void SdeTestMenuMain(sdeTestMenu *menu); /* once in a frame, while a test runs */
void SdeTestMenuDisp(sdeTestMenu *menu);
void SdeTestIss(sdeTestMenu *menu);
void SdeTestSndMove(sdeTestMenu *menu);
int SdeTestKindChange(sdeTestMenu *menu);
void SdeTestStr(sdeTestMenu *menu);
void SdeTestStrMove(sdeTestMenu *menu);
void SdeTestSsq(sdeTestMenu *menu);
void SdeTestIssDisp(sdeTestMenu *menu);
void SdeTestStrDisp(sdeTestMenu *menu);
void SdeTestSsqDisp(sdeTestMenu *menu);
void SdeTestCursorDisp(sdeTestMenu *menu);
void SdeTestItemDisp(sdeTestMenu *menu);
void SdeTestStrWorkDisp(sdeTestMenu *menu);
int SdeTestNoMove(sdeTestMenu *menu);
int SdeTestReqNoMove(sdeTestMenu *menu);
int SdeTestBlkNoMove(sdeTestMenu *menu);
short SdeTestBlkSearch(sdeTestMenu *menu, short blk, short add); /* the next block with data; -1: none */
void SdeTestTblGet(sdeTestMenu *menu);
void SdeTestTblSet(sdeTestMenu *menu);
int SdeTestPlayMove(sdeTestMenu *menu);
void SdeTestStrPlay(sdeTestMenu *menu);
void SdeTestSsqPlay(sdeTestMenu *menu);
int SdeTestItemMove(sdeTestMenu *menu);
int SdeTestItemEdit(sdeTestMenu *menu);
void SdeTestEditNone(sdeTestMenu *menu, SDE_TEST_ITEM *item);
void SdeTestEditVal(sdeTestMenu *menu, SDE_TEST_ITEM *item);
short SdeTestValCalc(sdeTestMenu *menu, SDE_TEST_ITEM *item, short val);
void SdeTestIssAdjust(sdeTestMenu *menu, SDE_TEST_ITEM *item);
void SdeTestStrAdjust(sdeTestMenu *menu, SDE_TEST_ITEM *item);
void SdeTestSsqAdjust(sdeTestMenu *menu, SDE_TEST_ITEM *item);
void SdeTestEditFlag(sdeTestMenu *menu, SDE_TEST_ITEM *item);
void SdeTestVol(sdeTestMenu *menu);
void SdeTestVolMove(sdeTestMenu *menu);
int SdeTestVolItemMove(sdeTestMenu *menu);
int SdeTestVolEdit(sdeTestMenu *menu);
void SdeTestVolDisp(sdeTestMenu *menu);
void SdeTestInfoDisp(sdeTestMenu *menu);
void SdeTestIssStatDisp(sdeTestMenu *menu);
void SdeTestStrStatDisp(sdeTestMenu *menu);
void SdeTestSsqStatDisp(sdeTestMenu *menu);
void SdeTestEfxInit(sdeTestMenu *menu);
void SdeTestEfx(sdeTestMenu *menu);
void SdeTestEfxMove(sdeTestMenu *menu);
void SdeTestEfxSet(sdeTestMenu *menu);
void SdeTestEfxOff(sdeTestMenu *menu);
int SdeTestEfxItemMove(sdeTestMenu *menu);
int SdeTestEfxEdit(sdeTestMenu *menu);
void SdeTestEfxDisp(sdeTestMenu *menu);
void SdeTestEfxItemDisp(sdeTestMenu *menu);
}

void DebugPrintf(short x, short y, int color, const char *fmt, ...);

#endif
