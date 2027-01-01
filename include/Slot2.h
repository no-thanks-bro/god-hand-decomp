/* The smaller slot machine of the casino: the reels stop by themselves. */
#ifndef SLOT2_H
#define SLOT2_H

#include "cSceAtManager.h"
#include "slot_reel.h"
#include "types.h"
#include "vec.h"

/* its own buttons, in m_Push of KEY_INFO; the others are those of slot_reel.h */
#define KEY_SLOT2_CANCEL 0x0000000020000000UL /* takes a coin back, or ends the game */
#define KEY_SLOT2_START 0x0002200012000000UL

class cCamera;
class objScroll;

class Slot2 : public SlotMachine {
public:
    enum {
        LAYER_NUM = 12,
        HIT_NUM = 9   /* two more than there are pictures: the last two are those of PATT_777 again */
    };

    /* m_Line. The rows have the names of SlotReelBase, a diagonal that of its left and its right end */
    enum {
        LINE_NOW,
        LINE_NEXT,
        LINE_LAST,
        LINE_NEXT_LAST,
        LINE_LAST_NEXT
    };

    /* m_SubStep of STEP_ROT */
    enum {
        ROT_INIT, /* draws the picture and the line */
        ROT_STOP_L,
        ROT_STOP_S,
        ROT_STOP_R,
        ROT_WAIT,
        ROT_END
    };

    /* m_SubStep of STEP_PRIZE */
    enum {
        PRIZE_CHECK,
        PRIZE_777,
        PRIZE_TREASURE,
        PRIZE_BAR,
        PRIZE_SMALL,
        PRIZE_NONE,
        PRIZE_NUM
    };

    /* number of the bit of m_Flag */
    enum {
        FLAG_END = 0
    };

    /* m_Layer. GUESS: what the pieces show, from when they are switched on */
    enum {
        LAYER_ON = 0, /* also the three behind LAYER_OFF */
        LAYER_OFF = 1,
        LAYER_LINE_NOW = 5,
        LAYER_LINE_NEXT = 6,
        LAYER_LINE_NEXT_LAST = 7,
        LAYER_LINE_LAST = 8,
        LAYER_LINE_LAST_NEXT = 9,
        LAYER_PRIZE = 10,
        LAYER_777 = 11
    };

    Slot2();
    /* atNo: the place in front of the machine; three reels, each with its row of pictures */
    void Initialize(u16 atNo, objScroll *reelL, SlotReelBase::ePattId *pPattL, objScroll *reelS, SlotReelBase::ePattId *pPattS, objScroll *reelR,
                    SlotReelBase::ePattId *pPattR, u16 pattNum, objScroll *stick);
    /* GUESS: the name */
    bool isInFront() { return g_SceAt.isHit(m_AtNo, SCE_HIT_IN); }
    void SetActBtn();
    static int startTask(Slot2 *pSlot);
    static void mainTask(Slot2 *pSlot);
    void move();
    void moveBet();
    void moveStart();
    void moveRot();
    void movePrize();
    void movePrizeCheck();
    void movePrize777();
    void movePrizeTreasure();
    void movePrizeBar();
    void movePrizeSmall();
    void movePrizeNone();
    void moveEnd();
    void SetSlotLayer(int *layer); /* LAYER_NUM scroll layers */
    void setDisp(int isPlay);
    void clearDisp();
    void setCamera(const cVec &pos, const cVec &target);
    void resetCamera();
    void moveTestMenu();
    void dispBet();
    void set777(bool isDisp, bool isBlink);
    void move777();
    void setBar(bool isDisp, bool isBlink);
    void moveBar();
    void setTreasure(bool isDisp, bool isBlink);
    void moveTreasure();
    void setPrize(bool isDisp, bool isBlink);
    void movePrizeLight();
    void setLine(bool isDisp, bool isBlink);
    void moveLine();

    bool isDrawn() { return m_NextPatt != SlotReelBase::PATT_ANY; }

    u32 m_Flag;                       /* 0x054 */
    SlotReel2 m_Reel[REEL_NUM];       /* 0x058 */
    SlotStick m_Stick;                /* 0x310 */
    int m_Payout[PAYOUT_NUM];         /* 0x368 */
    int m_Layer[LAYER_NUM];           /* 0x3A0 */
    u16 m_AtNo;                       /* 0x3D0 */
    u16 m_BetNum;                     /* 0x3D2 */
    SlotReelBase::ePattId m_NextPatt; /* 0x3D4 the picture that was drawn, PATT_ANY: none */
    u8 m_Line;                        /* 0x3D8 the line where it comes to stand */
    cCamera *m_pCamera;               /* 0x3DC */
    u16 m_777Blink;                   /* 0x3E0 */
    u16 m_BarBlink;                   /* 0x3E2 */
    u16 m_TreasureBlink;              /* 0x3E4 */
    u16 m_PrizeBlink;                 /* 0x3E6 */
    u16 m_LineBlink;                  /* 0x3E8 */
    int m_RotSe;                      /* 0x3EC */
    int m_PrizeSe;                    /* 0x3F0 */
    SlotId m_Id;                      /* 0x400 */
    s16 m_TestPatt;                   /* 0xA80 */
    /* size 0xA90 */
};

#endif
