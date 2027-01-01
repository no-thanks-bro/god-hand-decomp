#include "types.h"

/* stands in front of the text of <new> in the game */
extern const f32 SubScrItemScale[7][10] = {
    {0.75f, 0.8f, 0.7f, 0.8f, 0.45f, 0.5f, 0.75f, 0.7f, 0.7f, 0.6f},
    {0.7f, 0.8f, 0.7f, 0.7f, 0.45f, 0.5f, 0.7f, 0.7f, 0.7f, 0.6f},
    {0.75f, 0.8f, 0.7f, 0.8f, 0.45f, 0.5f, 0.75f, 0.7f, 0.7f, 0.6f},
    {0.75f, 0.8f, 0.7f, 0.8f, 0.45f, 0.5f, 0.75f, 0.7f, 0.7f, 0.6f},
    {0.75f, 0.8f, 0.7f, 0.8f, 0.45f, 0.5f, 0.75f, 0.7f, 0.7f, 0.6f},
    {0.75f, 0.8f, 0.7f, 0.8f, 0.45f, 0.5f, 0.75f, 0.7f, 0.7f, 0.6f},
    {0.75f, 0.8f, 0.7f, 0.8f, 0.45f, 0.5f, 0.75f, 0.7f, 0.7f, 0.6f}
};

#include <new>
#include "cSubScrGodReel.h"
#include "cIDManager.h"
#include "cMessage.h"
#include "cSnd.h"
#include "Sys.h"

/* the texts of the file */
enum {
    TEXT_EMPTY = 0x2000,
    TEXT_HELP = 0x2085,       /* what each blow does, eCommandNo is added */
    TEXT_KEY_SELECT = 0x20BB, /* "Select a technique to exchange." */
    TEXT_KEY_NONE = 0x20BC    /* "There are no techniques to exchange." */
};

/* the blows in the order of the list */
static eCommandNo CommandTable[cSubScrGodReel::COMMAND_NUM] = {
    COMMAND_GOD_CHARGE, COMMAND_DIVINE_SMASH, COMMAND_GOD_STOMP, COMMAND_LA_BOMBA, COMMAND_DAISY_CUTTER, COMMAND_DRAGON_KICK, COMMAND_SHAOLIN_BLAST,
    COMMAND_BALL_BUSTER, COMMAND_ZEN_REVIVAL, COMMAND_ENLIGHTENMENT, COMMAND_100_FISTS, COMMAND_CRESCENT_KICK, COMMAND_HEAD_SLICER, COMMAND_SHOCKWAVE,
    COMMAND_ONE_INCH_PUNCH, COMMAND_HOME_RUN_GOD, COMMAND_KUNG_FU_SAMBA, COMMAND_KUNG_FU_TANGO, COMMAND_DISCOMBOBULATOR, COMMAND_FACE_RUNNER, COMMAND_TYPHOON_KICK,
    COMMAND_WILD_PITCH, COMMAND_CHAIN_YANKER, COMMAND_DIVINE_SMASH_2, COMMAND_GOD_STOMP_2, COMMAND_LA_BOMBA_2, COMMAND_SHOCKWAVE_2, COMMAND_SPIRIT_OF_GOD
};

/* the places of the cursors in the picture */
static const f32 PlaceY[] = {132.0f, 178.0f, 225.0f, 270.0f, 317.0f};
static const f32 PlaceX[cSubScrGodReel::COLUMN_NUM] = {96.0f, 254.0f};
static const f32 LineY[cSubScrGodReel::LINE_NUM] = {37.0f, 78.0f, 118.0f, 159.0f, 200.0f, 240.0f};

void cSubScrGodReel::init() {
    cSubScrBase::init();
}

void cSubScrGodReel::open() {
    cSubScrBase::open();
    if (load("idsubscrgodreel")) {
        IDSys->pManager->setIDData(ID_DATA_GOD_REEL, (u32 *)m_pData);
        m_IdBase.initialize(ID_DATA_GOD_REEL, ID_NO_NONE);
        m_IdBase.resetAnim();
        m_IdBase.m_IsAnim = 1;
        m_IdBase.setPackedMessData(ID_DATA_GOD_REEL, ID_NO_GOD_REEL_MESS);
        m_NextId = SUB_SCR_GOD_REEL;
        m_Cursor = 0;
        m_Cursor2 = 0;
        m_Cursor3 = 0;
        m_Unknown5D = 0;
    }
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_IdBase.getIDWork(i);
    }
    m_Row = 0;
    m_Column = 0;
    m_Line = 0;
    m_LineTop = 0;
}

void cSubScrGodReel::close() {
    cSubScrBase::close();
    m_IdBase.release();
    IDSys->pManager->releaseIDData(ID_DATA_GOD_REEL);
    release();
}

void cSubScrGodReel::move() {
    m_pWork[WORK_PLACE_CURSOR]->m_X = PlaceX[m_Column];
    if (m_Row != ROW_BACK) {
        m_pWork[WORK_PLACE_CURSOR]->m_Y = PlaceY[m_Row];
    }
    m_pWork[WORK_LINE_CURSOR]->m_Y = LineY[m_Line];
    m_pWork[WORK_KEY_HELP]->m_MessageNo = TEXT_KEY_SELECT;
    m_pWork[WORK_KEY_HELP + 1]->m_MessageNo = TEXT_KEY_SELECT;
    m_CommandNum = 0;
    for (u32 i = 0; i < COMMAND_NUM; i++) {
        if (CoreSave.ckGodReel(CommandTable[i])) {
            bool used = false;
            for (u32 j = 0; j < PLACE_NUM; j++) {
                if (CoreSave.getReelCommand(j) == CommandTable[i]) {
                    used = true;
                    break;
                }
            }
            if (!used) {
                m_Command[m_CommandNum] = i;
                m_CommandNum++;
            }
        }
    }
    for (u32 i = 0; i < PLACE_NUM; i++) {
        if (CoreSave.getReelCommand(i) != COMMAND_NO_NUM) {
            m_pWork[WORK_PLACE + i]->m_TexNo = TEX_COMMAND;
            m_pWork[WORK_PLACE + i]->m_MessageNo = CoreSave.getReelCommand(i) + cMessage::TEXT_COMMAND;
        } else {
            m_pWork[WORK_PLACE + i]->m_TexNo = TEX_EMPTY;
            m_pWork[WORK_PLACE + i]->m_MessageNo = cMessage::TEXT_LINE_EMPTY;
        }
    }
    for (u32 i = 0; i < LINE_NUM; i++) {
        if (i + m_LineTop >= m_CommandNum) {
            m_pWork[WORK_LINE + i]->m_TexNo = TEX_EMPTY;
            m_pWork[WORK_LINE + i]->m_MessageNo = cMessage::TEXT_LINE_EMPTY;
        } else {
            m_pWork[WORK_LINE + i]->m_MessageNo = CommandTable[m_Command[i + m_LineTop]] + cMessage::TEXT_COMMAND;
            m_pWork[WORK_LINE + i]->m_TexNo = TEX_COMMAND;
        }
    }
    if (m_Row == ROW_BACK) {
        m_pWork[WORK_BACK]->m_Flag &= ~cIDWork::HIDE;
        m_pWork[WORK_PLACE_CURSOR]->m_Flag |= cIDWork::HIDE;
        bitOn(m_pWork[WORK_PLACE_CURSOR]->m_Flag, cIDWork::NO_3);
        m_pWork[WORK_LINE_CURSOR]->m_Flag |= cIDWork::HIDE;
    } else {
        m_pWork[WORK_BACK]->m_Flag |= cIDWork::HIDE;
        bitOff(m_pWork[WORK_PLACE_CURSOR]->m_Flag, cIDWork::NO_3);
        switch (m_Cursor) {
        case STATE_PLACE:
            m_pWork[WORK_PLACE_CURSOR]->m_Flag &= ~cIDWork::HIDE;
            bitOff(m_pWork[WORK_21]->m_Flag, cIDWork::NO_3);
            m_pWork[WORK_LINE_CURSOR]->m_Flag |= cIDWork::HIDE;
            break;
        case STATE_COMMAND:
            m_pWork[WORK_PLACE_CURSOR]->m_Flag |= cIDWork::HIDE;
            bitOff(m_pWork[WORK_21]->m_Flag, cIDWork::NO_3);
            m_pWork[WORK_LINE_CURSOR]->m_Flag &= ~cIDWork::HIDE;
            if (m_pWork[WORK_LINE + m_Line]->m_TexNo == TEX_COMMAND) {
                m_pWork[WORK_KEY_HELP]->m_MessageNo = TEXT_KEY_SELECT;
                m_pWork[WORK_KEY_HELP + 1]->m_MessageNo = TEXT_KEY_SELECT;
            } else {
                m_pWork[WORK_KEY_HELP]->m_MessageNo = TEXT_KEY_NONE;
                m_pWork[WORK_KEY_HELP + 1]->m_MessageNo = TEXT_KEY_NONE;
            }
            break;
        }
    }
    if (m_CommandNum > LINE_NUM) {
        m_pWork[WORK_BAR]->m_ScaleY = 6.0f / m_CommandNum;
        m_pWork[WORK_BAR]->m_Y = m_pWork[WORK_BAR]->m_pParam->m_Y + m_pWork[WORK_BAR]->m_pParam->m_H * (1.0f - m_pWork[WORK_BAR]->m_ScaleY) * (m_LineTop / (m_CommandNum - 6.0f));
    } else {
        m_pWork[WORK_BAR]->m_ScaleY = 1.0f;
        m_pWork[WORK_BAR]->m_Y = m_pWork[WORK_BAR]->m_pParam->m_Y;
    }
    if (m_Row == ROW_BACK) {
        m_pWork[WORK_HELP]->m_MessageNo = TEXT_EMPTY;
        m_pWork[WORK_HELP + 1]->m_MessageNo = TEXT_EMPTY;
    } else {
        u16 command = CoreSave.getReelCommand(m_Row + m_Column * ROW_NUM);
        switch (m_Cursor) {
        case STATE_PLACE:
            if (command != COMMAND_NO_NUM) {
                m_pWork[WORK_HELP]->m_MessageNo = command + TEXT_HELP;
                m_pWork[WORK_HELP + 1]->m_MessageNo = command + TEXT_HELP;
            } else {
                m_pWork[WORK_HELP]->m_MessageNo = TEXT_EMPTY;
                m_pWork[WORK_HELP + 1]->m_MessageNo = TEXT_EMPTY;
            }
            break;
        case STATE_COMMAND:
            if (m_CommandNum != 0 && m_Line + m_LineTop < m_CommandNum) {
                m_pWork[WORK_HELP]->m_MessageNo = CommandTable[m_Command[m_Line + m_LineTop]] + TEXT_HELP;
                m_pWork[WORK_HELP + 1]->m_MessageNo = CommandTable[m_Command[m_Line + m_LineTop]] + TEXT_HELP;
            } else {
                m_pWork[WORK_HELP]->m_MessageNo = TEXT_EMPTY;
                m_pWork[WORK_HELP + 1]->m_MessageNo = TEXT_EMPTY;
            }
            break;
        }
    }
    m_IdBase.move();
}

void cSubScrGodReel::trans() {
    m_IdBase.trans();
}

void cSubScrGodReel::control() {
    switch (m_Cursor) {
    case STATE_PLACE:
        if (Sys.m_Key.m_Onon & KEY_MENU_UP) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Row--;
        }
        if (Sys.m_Key.m_Onon & KEY_MENU_DOWN) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Row++;
        }
        if ((Sys.m_Key.m_Onon & (KEY_MENU_LEFT | KEY_MENU_RIGHT)) && m_Row != ROW_BACK) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Column ^= 1;
        }
        m_Row = LOOP_NO(m_Row, ROW_BACK, ROW_NUM - 1);
        if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            if (m_Row != ROW_BACK) {
                m_Cursor = STATE_COMMAND;
            } else {
                back();
            }
        }
        if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            back();
        }
        break;
    case STATE_COMMAND:
        if (Sys.m_Key.m_Onon & KEY_MENU_UP) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Line--;
            if (m_Line < 0) {
                m_Line = 0;
                m_LineTop--;
                if (m_LineTop < 0) {
                    m_LineTop = m_CommandNum - LINE_NUM;
                    m_Line = LINE_NUM - 1;
                    if (m_LineTop < 0) {
                        m_LineTop = 0;
                        m_Line = LINE_NUM - 1; /* GUESS: set a second time */
                    }
                }
            }
        }
        if (Sys.m_Key.m_Onon & KEY_MENU_DOWN) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Line++;
            if (m_Line >= LINE_NUM) {
                m_Line = LINE_NUM - 1;
                m_LineTop++;
                if (m_LineTop + LINE_NUM - 1 >= m_CommandNum) {
                    m_Line = 0;
                    m_LineTop = 0;
                }
            }
        }
        if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            if (m_pWork[WORK_LINE + m_Line]->m_TexNo == TEX_COMMAND) {
                Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
                CoreSave.setReelCommand(m_Row + m_Column * ROW_NUM, CommandTable[m_Command[m_Line + m_LineTop]]);
            } else {
                Snd.SeCall(SE_BLK_CORE, SE_NO_BEEP, -1, -1, 0, 0);
            }
        }
        if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            m_Cursor = STATE_PLACE;
        }
        break;
    }
    if (Sys.m_Key.m_Push & KEY_MENU_START) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
        m_NextId = SUB_SCR_NONE;
    }
}

void cSubScrGodReel::back() {
    switch (m_Mode) {
    case MODE_HISTORY:
        m_NextId = SUB_SCR_BACK;
        break;
    case MODE_ALONE:
        m_NextId = SUB_SCR_NONE;
        break;
    }
}
