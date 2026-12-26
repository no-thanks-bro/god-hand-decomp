/* The larger slot machine of the casino. */
#ifndef SLOT1_H
#define SLOT1_H

#include "vec.h"
#include "types.h"
#include "Slot2.h"

class cCamera;
class objScroll;

class Slot1 : public SlotParts {
public:
    enum {
        REEL_NUM = 3,
        PAYOUT_NUM = 14,
        LAYER_NUM = 35,
        BET_MAX = 3,  /* one coin: the line in the middle, two: the three rows, three: all lines */
        LINE_NUM = 5, /* the upper row, the middle one, the lower one, the two diagonals */
        LINE_NONE = -1,
        HIT_NUM = 9,
        CHANCE_NUM = 10 /* so many games a chance lasts */
    };

    /* m_Step */
    enum {
        STEP_BET,
        STEP_START,
        STEP_ROT, /* the reels turn until they are stopped */
        STEP_PRIZE,
        STEP_END,
        STEP_NUM
    };

    /* m_SubStep of STEP_BET */
    enum {
        BET_INIT,
        BET_WAIT,
        BET_HELP_OPEN,
        BET_HELP,
        BET_HELP_CLOSE
    };

    /* m_SubStep of STEP_PRIZE */
    enum {
        PRIZE_CHECK,
        PRIZE_HIT, /* from here one for each picture */
        PRIZE_NONE = PRIZE_HIT + HIT_NUM,
        PRIZE_NUM
    };

    /* numbers of the bits of m_Flag */
    enum {
        FLAG_END = 0,
        FLAG_SLOW = 4, /* test menu; nothing asks for it */
        FLAG_STOP_L = 5,
        FLAG_STOP_S = 6,
        FLAG_STOP_R = 7,
        FLAG_CHANCE = 8, /* the pictures come twice as often */
        FLAG_ZFIVER = 9  /* the picture over the machine moves */
    };

    /* m_Payout: the price of a coin, what the pictures bring, how seldom they are drawn */
    enum {
        PAYOUT_PRICE = 0,
        PAYOUT_777 = 1,
        PAYOUT_BAR = 2,
        PAYOUT_BELZE = 3,
        PAYOUT_SHANNON = 4,
        PAYOUT_ELVIS = 5,
        PAYOUT_ZAKO = 6,
        PAYOUT_RATE_777 = 7,
        PAYOUT_RATE_TREASURE = 8,
        PAYOUT_RATE_BAR = 9,
        PAYOUT_RATE_OTHER = 10
    };

    /* m_Layer. GUESS: what the pieces show, from when they are switched on */
    enum {
        LAYER_ON = 0,
        LAYER_OFF = 1,
        LAYER_WINDOW = 2, /* three rows of three */
        LAYER_WINDOW_BACK = 11,
        LAYER_PRIZE = 12,
        LAYER_LINE = 13, /* the lines in the order in which the coins switch them on: that in the middle first */
        LAYER_BUTTON_L = 18,
        LAYER_BUTTON_S = 19,
        LAYER_BUTTON_R = 20,
        LAYER_ZFIVER = 21,
        LAYER_ZFIVER_L = 22,
        LAYER_WFIVER = 23,
        LAYER_WFIVER_L = 24,
        LAYER_777 = 25,
        LAYER_777_OFF = 26,
        LAYER_BAR = 27,
        LAYER_BAR_OFF = 28,
        LAYER_TREASURE = 29,
        LAYER_TREASURE_OFF = 30,
        LAYER_PRIZE_BACK = 31,
        LAYER_CHANCE = 32,
        LAYER_ZFIVER_BACK = 33,
        LAYER_ZFIVER_L_BACK = 34
    };

    /* the lights that blink: a counter with these bits */
    enum {
        BLINK_MOVE = 0x8000,
        BLINK_DISP = 0x4000,
        BLINK_COUNT = 0x3FFF,
        BLINK_NO_SHIFT = 11, /* those with several places: the number of the place */
        BLINK_NO = 7,
        BLINK_NO_COUNT = 0x3FF
    };

    /* setZfiver */
    enum {
        ZFIVER_OFF,
        ZFIVER_ON,
        ZFIVER_NUM
    };

    Slot1();
    /* atNo: the place in front of the machine; three reels, each with its row of pictures */
    void Initialize(u16 atNo, objScroll *reelL, SlotReelBase::ePattId *pattL, objScroll *reelS, SlotReelBase::ePattId *pattS, objScroll *reelR,
                    SlotReelBase::ePattId *pattR, u16 pattNum, objScroll *stick);
    void SetActBtn();
    static int startTask(Slot1 *pSlot);
    static void mainTask(Slot1 *pSlot);
    void move();
    void moveBet();
    void moveStart();
    void moveRot();
    void movePrize();
    void movePrizeCheck();
    void movePrize777();
    void movePrizeTreasure();
    void movePrizeBar();
    void movePrizeBelze();
    void movePrizeShannon();
    void movePrizeElvis();
    void movePrizeZako();
    void movePrizeChance();
    void movePrizeChanceEnd();
    void movePrizeNone();
    void moveEnd();
    void SetSlotLayer(int *layer); /* LAYER_NUM scroll layers */
    void setDisp(int isPlay);
    void clearDisp();
    void setCamera(const cVec &pos, const cVec &target);
    static void resetCamera();
    void moveTestMenu();
    void dispBet();
    void setButton(u16 no, bool isDisp, bool isBlink);
    void moveButton();
    void set777(bool isDisp, bool isBlink);
    void move777();
    void setBar(bool isDisp, bool isBlink);
    void moveBar();
    void setTreasure(bool isDisp, bool isBlink);
    void moveTreasure();
    void setPrize(bool isDisp, bool isBlink);
    void movePrizeLight();
    void setWindow(u16 line, bool isDisp, bool isBlink);
    void moveWindow();
    void setLine(u16 line, bool isDisp, bool isBlink);
    void moveLine();
    void setChance(u16 no, bool isDisp);
    void moveChance();
    void setZfiver(u8 type);
    void moveZfiver();

    /* a picture that brings something by itself, not one of the chance */
    static bool isChance(SlotReelBase::ePattId patt) { return patt == SlotReelBase::PATT_CHANCE; }
    static bool isChanceEnd(SlotReelBase::ePattId patt) { return patt == SlotReelBase::PATT_CHANCE_END; }
    static bool isPrizePatt(SlotReelBase::ePattId patt) { return !isChance(patt) && !isChanceEnd(patt); }
    static bool isSamePatt(SlotReelBase::ePattId a, SlotReelBase::ePattId b) { return !isChance(a) && !isChanceEnd(a) && !isChance(b) && !isChanceEnd(b) && a == b; }

    u32 m_Flag;                      /* 0x054 */
    SlotReel1 m_Reel[REEL_NUM];      /* 0x058 */
    SlotStick m_Stick;               /* 0x370 */
    int m_Payout[PAYOUT_NUM];        /* 0x3C8 */
    int m_Layer[LAYER_NUM];          /* 0x400 */
    u16 m_AtNo;                      /* 0x48C */
    u16 m_BetNum;                    /* 0x48E */
    SlotReelBase::ePattId m_NextPatt; /* 0x490 the picture that was drawn, PATT_ANY: none yet */
    int m_HitLine;                   /* 0x494 LINE_NONE: none */
    cCamera *m_pCamera;              /* 0x498 */
    u16 m_ButtonBlink[REEL_NUM];     /* 0x49C */
    u16 m_777Blink;                  /* 0x4A2 */
    u16 m_BarBlink;                  /* 0x4A4 */
    u16 m_TreasureBlink;             /* 0x4A6 */
    u16 m_PrizeBlink;                /* 0x4A8 */
    u16 m_WindowBlink;               /* 0x4AA */
    u16 m_LineBlink;                 /* 0x4AC */
    objScroll *m_pZfiver;            /* 0x4B0 the names are those of the pieces */
    objScroll *m_pZfiverL;           /* 0x4B4 */
    objScroll *m_pWfiver;            /* 0x4B8 */
    objScroll *m_pWfiverL;           /* 0x4BC */
    u16 m_ChanceBlink;               /* 0x4C0 */
    u16 m_ChanceNum;                 /* 0x4C2 games that are left of the chance */
    int m_RotSe;                     /* 0x4C4 */
    int m_PrizeSe;                   /* 0x4C8 */
    SlotId m_Id;                     /* 0x4D0 */
    s16 m_TestLine;                  /* 0xB50 the line of the test menu */
    s16 m_TestPatt;                  /* 0xB52 */
    /* size 0xB60 */
};

#endif
