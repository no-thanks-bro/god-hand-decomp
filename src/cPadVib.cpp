#include "cPadVib.h"
#include "Sys.h"
#include "pad.h"
#include "include_asm.h"

cPadVib PadVib;

void cPadVib::systemInit() {
    m_pFile = (FILE_HEAD *)(Sys.m_pTex[1] + (u32)Sys.m_pTex);
    stopSeq();
    m_IsOn = true;
}

void cPadVib::moveCk() {
    if (!isOff()) {
        move();
    }
}

void cPadVib::move() {
    if (!m_pFile || !m_pSeq) {
        return;
    }
    u8 large = getPower(m_pLarge, m_pSeq->m_LargeNum, m_Frame);
    u8 small = getPower(m_pSmall, m_pSeq->m_SmallNum, m_Frame);
    g_ps2.Pad_act_set((large << 16) | (PAD_ACT::FLAG_LARGE << 24), (1 << Sys.m_FrameShift) << 16);
    m_SmallSum += small;
    if (m_SmallSum >= 0xFF) {
        m_SmallSum -= 0xFF;
        g_ps2.Pad_act_set(PAD_ACT::FLAG_SMALL << 24, (1 << Sys.m_FrameShift) << 16);
    }
    m_Frame += m_Speed;
    int last = getLastFrame();
    if (m_Flag & FLAG_LOOP) {
        if (m_Frame >= last - 1.0f) {
            m_Frame -= last - 1.0f;
        }
    } else if (m_Frame > last - 1.0f) {
        stopSeq();
    }
}

int cPadVib::getLastFrame() {
    int last = 0;

    if (m_pSeq->m_LargeNum) {
        int no = m_pSeq->m_LargeNum - 1;
        last = m_pLarge[no].m_Frame;
    }
    if (m_pSeq->m_SmallNum) {
        int no = m_pSeq->m_SmallNum - 1;
        int frame = m_pSmall[no].m_Frame;
        if (last < frame) {
            last = frame;
        }
    }
    return last;
}

int cPadVib::getPower(KEY *pKey, int num, f32 frame) {
    KEY *pFrom = findKeyBefore(pKey, num, frame);
    KEY *pTo = findKeyBehind(pKey, num, frame);

    if (!pFrom || !pTo) {
        return 0;
    }
    if (pFrom == pTo) {
        return pFrom->m_Power;
    }
    f32 rate = (frame - pFrom->m_Frame) / (pTo->m_Frame - pFrom->m_Frame);
    return (int)(pFrom->m_Power * (1.0f - rate) + pTo->m_Power * rate);
}

cPadVib::KEY *cPadVib::findKeyBefore(KEY *pKey, int num, f32 frame) {
    for (int i = num - 1; i >= 0; i--) {
        if (pKey[i].m_Frame <= frame) {
            return &pKey[i];
        }
    }
    return 0;
}

cPadVib::KEY *cPadVib::findKeyBehind(KEY *pKey, int num, f32 frame) {
    for (int i = 0; i < num; i++) {
        if (pKey[i].m_Frame >= frame) {
            return &pKey[i];
        }
    }
    return 0;
}

void cPadVib::setSeq(int no, u32 flag, f32 speed) {
    SEQ *pSeq = m_pFile->m_Seq;
    int num = m_pFile->m_SeqNum;
    m_pSeq = &pSeq[no];
    m_pLarge = (KEY *)&pSeq[num] + m_pSeq->m_KeyNo;
    m_pSmall = m_pLarge + m_pSeq->m_LargeNum;
    m_SeqNo = no;
    m_Flag = flag;
    m_Speed = speed;
    m_Frame = 0.0f;
    m_SmallSum = 0;
}

void cPadVib::stopSeq() {
    m_pSeq = 0;
}
