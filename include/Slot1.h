/* The larger slot machine of the casino; only what the room uses so far. */
#ifndef SLOT1_H
#define SLOT1_H

#include "types.h"
#include "Slot2.h"

class objScroll;

class Slot1 {
public:
    enum {
        PAYOUT_NUM = 14,
        LAYER_NUM = 35
    };

    Slot1();
    /* atNo: the place in front of the machine; three reels, each with its row of pictures */
    void Initialize(u16 atNo, objScroll *reelL, SlotReelBase::ePattId *pattL, objScroll *reelS, SlotReelBase::ePattId *pattS, objScroll *reelR,
                    SlotReelBase::ePattId *pattR, u16 pattNum, objScroll *stick);
    void SetActBtn();
    void SetSlotLayer(int *layer); /* LAYER_NUM scroll layers */

    u8 field_0x000[0x3C8];    /* 0x000 */
    int m_Payout[PAYOUT_NUM]; /* 0x3C8 GUESS: what each result is worth */
    int m_Layer[LAYER_NUM];   /* 0x400 */
    u16 m_AtNo;               /* 0x48C */
    u8 field_0x48e[0x22];     /* 0x48E */
    objScroll *m_pZfiver;     /* 0x4B0 the names are those of the pieces */
    objScroll *m_pZfiverL;    /* 0x4B4 */
    objScroll *m_pWfiver;     /* 0x4B8 */
    objScroll *m_pWfiverL;    /* 0x4BC */
    u8 field_0x4c0[0x6A0];    /* 0x4C0 */
    /* size 0xB60 */
};

#endif
