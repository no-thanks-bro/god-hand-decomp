#include <new>
#include "cCockRader.h"
#include "cPlBase.h"
#include "include_asm.h"

void cCockRader::systemInit() {
    field_0x090 = 0;
    m_ID.initialize(ID_DATA_COMMON, ID_NO_RADER);
    m_ArrowID.initialize(ID_DATA_COMMON, ID_NO_RADER_ARROW);
    m_ArrowEmID.initialize(ID_DATA_COMMON, ID_NO_RADER_ARROW_EM);
    m_BackID.initialize(ID_DATA_COMMON, ID_NO_RADER_BACK);
    m_pTex = IDManager->getCommonTexAddr(ID_TEX_RADER);
}

void cCockRader::roomInit() {
    field_0x090 = 0;
    m_pPlayer = Getplayer();
    m_Range = 20.0f;
    m_ID.startAnim();
    m_ArrowID.startAnim();
    m_ArrowID.move();
    m_ArrowEmID.startAnim();
    m_ArrowEmID.move();
    m_BackID.startAnim();
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_ID.getIDWork(i);
    }
    m_pArrowWork = m_ArrowID.getIDWork(0);
    m_pArrowEmWork = m_ArrowEmID.getIDWork(0);
    m_pBackWork = m_BackID.getIDWork(0);
    m_MarkColor.rgba = ID_COLOR_DEFAULT;
    field_0x5dd = 0;
    m_AnimCount = 0;
}

INCLUDE_ASM(move__10cCockRader);

INCLUDE_ASM(trans__10cCockRader);
