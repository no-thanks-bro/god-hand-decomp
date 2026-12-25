/* R0_break__5cOl12: 81.0% with the minimum as a parameter of isInRange, 79.1% without. The steps and all calls are there.
   Common to the family (cOl12, cOl13, cOm07, cOm22, cOm23, cOm11, cOm46, cOm47): the draft is the whole function, only the inline functions are open.
   isInRange (include/cModel.h): the game keeps `andi 0xFF` on its result, and tests `no >= 0` with slti + bnez where the number comes from the table. Here the andi is gone.
   Next: isInRange first, then look again. */
#include <new>
#include "cOl12.h"
#include "cDamageUnit.h"
#include "cSnd.h"
#include "rnd.h"

/* the first joint of a group and the number of joints */
static const u8 PartsGroup[cOl12::GROUP_NUM][2] = {
    { 0, 1 }, { 1, 1 }, { 2, 1 }, { 3, 5 }, { 8, 5 }, { 13, 6 }
};

void cOl12::R0_break() {
    switch (m_Rno1) {
    case BREAK_POST: {
        Snd.SeCall(SE_BLK_2, 4, *this, 0, 0, 0, 0);
        switch (m_BreakPost) {
        case 0:
            breakGroup(GROUP_POST_0, GROUP_POST_0_PIECES);
            break;
        case 1:
            breakGroup(GROUP_POST_1, GROUP_POST_1_PIECES);
            break;
        }
        breakPost(m_BreakPost);
        int broken = 0;
        for (u32 i = 0; i < POST_NUM; i++) {
            if (bitCkTop(m_BrokenFlag, i)) {
                broken++;
            }
        }
        if (broken == 0) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
            break;
        }
        breakCommon();
        cVec speed(0.0f, 0.0f, 0.0f);
        cVec rotSpeed;
        rotSpeed.x += fRand1_1() * 0.01f;
        rotSpeed.y += fRand1_1() * 0.01f;
        rotSpeed.z += fRand1_1() * 0.01f;
        for (u32 i = 0; i < POST_NUM; i++) {
            if (!bitCkTop(m_BrokenFlag, i)) {
                bitOn(getParts(PartsGroup[i][0])->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
                bitOn(getParts(PartsGroup[i][0])->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
                m_Piece[PartsGroup[i][0]].start(&getParts(PartsGroup[i][0])->m_Mtx, speed, rotSpeed, cVec(1.0f, 1.0f, 1.0f), -0.02f);
            }
        }
        bitOn(getParts(PartsGroup[GROUP_BOARD][0])->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOn(getParts(PartsGroup[GROUP_BOARD][0])->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
        m_Piece[PartsGroup[GROUP_BOARD][0]].start(&getParts(PartsGroup[GROUP_BOARD][0])->m_Mtx, speed, rotSpeed, cVec(1.0f, 1.0f, 1.0f), -0.02f);
        if (m_BreakEffId) {
            SetEffect(m_BreakEffType, m_BreakEffId, this, 0, -1, (cObj *)-1);
        }
        Snd.SeCall(SE_BLK_2, 4, *this, 0, 0, 0, 0);
        m_BreakSpeed.set(0.0f, 12.0f, 0.0f);
        m_Timer = 20;
        if (m_pDamageGive) {
            m_pDamageGive->SetDamageCollActive(true);
        }
        m_Rno1 = BREAK_FALL;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case BREAK_FALL:
        if (--m_Timer <= 0) {
            m_Rno1 = BREAK_BOARD;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_BOARD: {
        for (u32 i = 0; i < POST_NUM; i++) {
            if (!bitCkTop(m_BrokenFlag, i)) {
                switch (i) {
                case 0:
                    breakGroup(GROUP_POST_0, GROUP_POST_0_PIECES);
                    break;
                case 1:
                    breakGroup(GROUP_POST_1, GROUP_POST_1_PIECES);
                    break;
                }
            }
        }
        cMatrix &board = getParts(PartsGroup[GROUP_BOARD][0])->m_Mtx;
        for (u32 i = PartsGroup[GROUP_BOARD_PIECES][0]; i < PartsGroup[GROUP_BOARD_PIECES][0] + PartsGroup[GROUP_BOARD_PIECES][1]; i++) {
            MtxMultiply(getParts(i)->m_Mtx, board, getParts(i)->field_0x00);
        }
        breakGroup(GROUP_BOARD, GROUP_BOARD_PIECES);
        m_Timer = 25;
        m_Rno1 = BREAK_STAY;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    }
    case BREAK_STAY:
        if (--m_Timer <= 0) {
            m_Timer = 15;
            m_Rno1 = BREAK_FADE;
            m_Rno2 = 0;
            m_Rno3 = 0;
            if (m_pDamageGive) {
                m_pDamageGive->SetDamageCollActive(false);
            }
        }
        break;
    case BREAK_FADE:
        m_Timer--;
        m_Color.w = m_Timer / 15.0f;
        if (m_Timer <= 0) {
            m_Rno1 = BREAK_END;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_END:
        m_Rno0 = R0_DIE;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    }
}
