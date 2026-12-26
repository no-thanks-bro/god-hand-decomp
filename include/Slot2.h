/* The slot machine of the casino with three reels and a stick; only what the room uses so far. */
#ifndef SLOT2_H
#define SLOT2_H

#include "types.h"

class objScroll;

class SlotReelBase {
public:
    /* GUESS: PATT_NONE closes the row; what the others show is not known */
    enum ePattId {
        PATT_NONE,
        PATT_1,
        PATT_2,
        PATT_3,
        PATT_4,
        PATT_5,
        PATT_6,
        PATT_7,
        PATT_8
    };
};

class Slot2 {
public:
    enum {
        PAYOUT_NUM = 14,
        LAYER_NUM = 12
    };

    Slot2();
    /* atNo: the place in front of the machine; three reels, each with its row of pictures */
    void Initialize(u16 atNo, objScroll *reelL, SlotReelBase::ePattId *pattL, objScroll *reelS, SlotReelBase::ePattId *pattS, objScroll *reelR,
                    SlotReelBase::ePattId *pattR, u16 pattNum, objScroll *stick);
    void SetActBtn();
    void SetSlotLayer(int *layer); /* LAYER_NUM scroll layers */

    u8 field_0x000[0x368];    /* 0x000 */
    int m_Payout[PAYOUT_NUM]; /* 0x368 GUESS: what each result is worth */
    int m_Layer[LAYER_NUM];   /* 0x3A0 */
    u16 m_AtNo;               /* 0x3D0 */
    u8 field_0x3d2[0x6BE];    /* 0x3D2 */
    /* size 0xA90 */
};

#endif
