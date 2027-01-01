#include <new>
#include "cCamera.h"
#include "cEvent.h"
#include "cFont.h"
#include "cMessage.h"
#include "cScenario.h"
#include "cSnd.h"
#include "espSys.h"
#include "messScript.h"
#include "objFind.h"
#include "range.h"
#include "stageData.h"
#include "string.h"
#include "Sys.h"

static int WaitKeyCount = 0;
static cCamera SaveCam; /* the camera of the game while the message has its own */
MessScript MessScriptEmpty; /* what a script is set to before its use */

void MessScript::move() {
    switch (m_State) {
    case STATE_START:
        if (!moveStart()) {
            break;
        }
    case STATE_OPEN:
        moveOpen();
        break;
    case STATE_TEXT:
        moveText();
        break;
    case STATE_WAIT_KEY:
        moveWaitKey();
        break;
    case STATE_SELECT:
        moveSelect();
        break;
    case STATE_SELECT2:
        moveSelect2();
        break;
    case STATE_CLOSE:
        moveClose();
        break;
    case STATE_END:
        break;
    }
    if (m_Wait != 0) {
        m_Wait--;
    }
    pauseCamera();
}

int MessScript::moveStart() {
    switch (m_Step) {
    case 0:
        initStart();
        m_Step++;
    case 1:
        if (readStart()) {
            beginPage();
            setState(STATE_OPEN);
            return 1;
        }
        return 0;
    }
}

void MessScript::initStart() {
}

/* 1: the text begins */
int MessScript::readStart() {
    if (Message->getWorkNum(m_Group) >= 2) {
        return 0;
    }
    while (1) {
        if (!(*m_pScript >> 15)) {
            return 1;
        }
        switch (runStartCode()) {
        case CODE_NEXT:
            nextCode(&m_ScriptTime, &m_pScript);
            break;
        case CODE_WAIT:
            return 0;
        case CODE_BREAK:
            return 1;
        }
    }
}

int MessScript::runStartCode() {
    switch (*m_pScript & MESS_CODE_MASK) {
    default:
        return CODE_BREAK;
    case MESS_CODE_SPEAKER:
        return startSpeaker();
    case MESS_CODE_SPEAKER_NO_SE:
        return startSpeakerNoSe();
    case MESS_CODE_FREE:
        return startKind2();
    case MESS_CODE_BALLOON:
        return startPos();
    case MESS_CODE_SELECT:
        return startSelect();
    case MESS_CODE_SELECT2:
        return startSelect2();
    case MESS_CODE_WAIT_KEY:
        return startWaitKey();
    case MESS_CODE_NO_KEY:
        return startNoKey();
    case MESS_CODE_NEW_PAGE:
    case 0xA500:
        return CODE_NEXT;
    case MESS_CODE_SPEED:
        return codeSpeed();
    case 0xE100:
        return codeE100();
    case 0xE000:
        return codeE000();
    case 0xE200:
        return codeE200();
    case MESS_CODE_CUT:
        return startCut();
    case MESS_CODE_WAIT_CUT_FRAME:
        return waitCutFrame();
    case 0xD300:
        return codeD300();
    case 0x8800:
        return code8800();
    case 0x8B00:
        return code8B00();
    case 0xD500:
        return codeD500();
    case 0xAC00:
        return codeAC00();
    case 0xD600:
        return codeD600();
    case 0xD700:
        return codeD700();
    case 0xD800:
        return codeD800();
    case 0x8C00:
        return code8C00();
    case 0x8E00:
        return code8E00();
    case MESS_CODE_WAIT:
        return startWait();
    case 0x8F00:
        return code8F00();
    case MESS_CODE_CAMERA:
        return codeCamera();
    case MESS_CODE_CUT_FRAME:
        return startCutFrame();
    }
}

int MessScript::startSpeaker() {
    m_VoiceKind = VOICE_OBJ;
    m_Kind = KIND_NORMAL;
    setSpeaker();
    return CODE_NEXT;
}

int MessScript::startSpeakerNoSe() {
    m_VoiceKind = VOICE_NO_OBJ;
    m_Kind = KIND_NORMAL;
    setSpeaker();
    return CODE_NEXT;
}

void MessScript::setSpeaker() {
    setObj(getSpeaker((const char *)&m_pScript[1]));
    field_0x3c = 0;
    if (m_pObj != NULL && m_pObj->m_Id == OBJ_ID_PL02) {
        m_Kind = KIND_NONE;
    }
}

int MessScript::startKind2() {
    m_VoiceKind = VOICE_FREE;
    m_pObj = NULL;
    m_Kind = KIND_FREE;
    field_0x3c = 0;
    return CODE_NEXT;
}

int MessScript::startPos() {
    m_VoiceKind = VOICE_FREE;
    m_Kind = KIND_BALLOON;
    m_pObj = NULL;
    field_0x3c = 0;
    if (m_pScript[1] != 0xFFFF) {
        m_Arrow = m_pScript[1];
    } else {
        m_Arrow = 0;
    }
    if (m_pScript[2] != 0xFFFF) {
        m_PosX = m_pScript[2];
    } else {
        m_PosX = 256;
    }
    if (m_pScript[3] != 0xFFFF) {
        m_PosY = m_pScript[3];
    } else {
        m_PosY = 224;
    }
    return CODE_NEXT;
}

int MessScript::startSelect() {
    m_VoiceKind = VOICE_FREE;
    m_pObj = NULL;
    m_Kind = KIND_HIGH;
    m_Select = m_pScript[1];
    m_SelectNum = 0;
    field_0x3c = 0;
    return CODE_NEXT;
}

int MessScript::startSelect2() {
    m_VoiceKind = VOICE_FREE;
    m_pObj = NULL;
    m_Kind = KIND_HIGHER;
    m_Select = m_pScript[1];
    m_SelectNum = 0;
    field_0x3c = 0;
    return CODE_NEXT;
}

int MessScript::startCut() {
    if (!(Sys.m_Flag5e4[0] & cSys::MASK5E4_EVENT)) {
        return CODE_NEXT;
    }
    m_StartCut = m_pScript[1] == 0xFF ? Event.getCutNo() : m_pScript[1];
    m_EndCut = m_pScript[2] == 0xFF ? Event.getCutNo() : m_pScript[2];
    Event.setCutSyncMess(m_EndCut);
    return Event.getCutNo() < m_StartCut;
}

int MessScript::waitCutFrame() {
    if (!(Sys.m_Flag5e4[0] & cSys::MASK5E4_EVENT)) {
        return CODE_NEXT;
    }
    if (Event.getCutFrame() >= m_pScript[1]) {
        return CODE_NEXT;
    }
    return CODE_WAIT;
}

int MessScript::startWaitKey() {
    m_KeyMode = 1;
    return CODE_NEXT;
}

int MessScript::startNoKey() {
    m_KeyMode = 2;
    return CODE_NEXT;
}

int MessScript::startWait() {
    if (!(m_Flag & FLAG_WAIT)) {
        m_WaitTime = m_pScript[1];
        m_Flag |= FLAG_WAIT;
    }
    if (m_WaitTime != 0) {
        m_WaitTime--;
        return CODE_WAIT;
    }
    m_Flag &= ~FLAG_WAIT;
    return CODE_NEXT;
}

int MessScript::startCutFrame() {
    if (!(Sys.m_Flag5e4[0] & cSys::MASK5E4_EVENT)) {
        return CODE_NEXT;
    }
    m_StartCut = m_pScript[1] == 0xFF ? Event.getCutNo() : m_pScript[1];
    m_StartFrame = m_pScript[2];
    m_EndCut = m_pScript[3] == 0xFF ? Event.getCutNo() : m_pScript[3];
    m_EndFrame = m_pScript[4];
    if (Event.getCutNo() < m_StartCut) {
        return CODE_WAIT;
    }
    if (Event.getCutFrame() >= m_StartFrame) {
        return CODE_NEXT;
    }
    return CODE_WAIT;
}

void MessScript::beginPage() {
    u32 *data;
    if (m_pObj == NULL) {
        data = NULL;
    } else {
        data = SearchData(m_pObj->m_pData, "SES", 0);
    }
    if (data != m_pVoiceData) {
        if (m_pVoiceData != NULL) {
            Snd.SeDataDelete(m_VoiceId);
        }
        if (data != NULL) {
            m_VoiceId = Snd.SeDataLoad(data);
        }
        m_pVoiceData = data;
    }
    /* GUESS: with an object or without; the game still reads m_pObj here, but the number is the same */
    if (m_pObj != NULL) {
        field_0x88 = 0xFFFF;
    } else {
        field_0x88 = 0xFFFF;
    }
    m_PageTime = m_ScriptTime;
    m_pPage = m_pScript;
    m_Page++;
}

int MessScript::codeSpeed() {
    m_Speed = m_pScript[1] / 100.0f;
    return CODE_NEXT;
}

int MessScript::codeE100() {
    return CODE_NEXT;
}

int MessScript::codeE000() {
    return CODE_NEXT;
}

int MessScript::codeE200() {
    return CODE_NEXT;
}

int MessScript::codeD300() {
    execD300(m_pScript[1]);
    return CODE_NEXT;
}

int MessScript::code8800() {
    return CODE_NEXT;
}

int MessScript::code8B00() {
    field_0x31 = m_pScript[1];
    m_Flag |= FLAG_200;
    return CODE_NEXT;
}

int MessScript::codeD500() {
    return CODE_NEXT;
}

int MessScript::codeAC00() {
    field_0x38 = m_pScript[1];
    return CODE_NEXT;
}

int MessScript::codeD600() {
    return CODE_NEXT;
}

int MessScript::codeD700() {
    return CODE_NEXT;
}

int MessScript::codeD800() {
    return CODE_NEXT;
}

int MessScript::code8C00() {
    field_0x3c = m_pScript[1];
    return CODE_NEXT;
}

int MessScript::code8E00() {
    m_Flag |= FLAG_4000;
    return CODE_NEXT;
}

int MessScript::code8F00() {
    m_Flag |= FLAG_NO_VOICE;
    return CODE_NEXT;
}

int MessScript::codeCamera() {
    setCameraName((const char *)&m_pScript[1]);
    return CODE_NEXT;
}

void MessScript::moveOpen() {
    switch (m_Step) {
    case 0:
        initOpen();
        switch (m_Kind) {
        case KIND_BALLOON:
            m_Step = 1;
            break;
        case KIND_NONE:
            break;
        case KIND_NORMAL:
        case KIND_FREE:
        case KIND_HIGH:
        case KIND_HIGHER:
            m_Step = 2;
            break;
        }
    case 1:
        if (!open()) {
            break;
        }
        m_Step++;
    case 2:
        if (isVoiceReady()) {
            endOpen();
            setState(STATE_TEXT);
        }
        break;
    }
}

void MessScript::initOpen() {
    m_Frame = 0;
    m_Flag |= FLAG_OPEN;
    m_ScaleX = 0.0f;
    m_ScaleY = 0.0f;
    m_Rate = 0.0f;
    onOpen();
}

int MessScript::open() {
    m_Frame++;
    m_Rate = m_Frame * m_Frame / 36.0f;
    f32 t = m_Frame / 6.0f;
    m_ScaleY = m_ScaleX = t * 2.0f - m_Rate;
    return m_Frame == OPEN_FRAMES;
}

int MessScript::isVoiceReady() {
    if (m_pVoiceData != NULL) {
        return Snd.SeDataLoadCk(m_VoiceId);
    }
    return 1;
}

void MessScript::endOpen() {
    m_Flag |= FLAG_OPENED;
}

void MessScript::moveText() {
    switch (m_Step) {
    case 0:
        onTextStart();
        m_Step++;
    case 1:
        onTextMove();
        break;
    }
    int time = (s16)(Message->m_Speed * m_Speed);
    if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
        m_Flag |= FLAG_SKIP;
    }
    if (m_KeyMode == 0) {
        if ((m_Flag & FLAG_SKIP) || (Sys.m_Key.m_On & KeyMask2)) {
            time *= 10;
        }
    }
    m_Time += time;
    readText();
}

void MessScript::readText() {
    while (m_ScriptTime <= m_Time && m_State == STATE_TEXT) {
        if (!(*m_pScript >> 15)) {
            readLetter();
        } else if (runCode()) {
            m_Time = m_ScriptTime;
            break;
        }
        nextCode(&m_ScriptTime, &m_pScript);
    }
}

void MessScript::readLetter() {
    if (m_pVoiceData != NULL) {
        u8 attr = Font->getAttr(*m_pScript);
        if (!flagTest(m_Flag, 1) || flagTest(m_Flag, 2) || (attr & 1)) {
            m_Flag |= FLAG_SPEAK;
        } else {
            playVoice();
        }
    }
}

/* GUESS: the name; the last voice gets the number, the others move up */
inline void pushVoice(MessScript *mess, int no) {
    for (u32 i = 0; i < MessScript::VOICE_NUM - 1; i++) {
        mess->m_VoiceQueue[i] = mess->m_VoiceQueue[i + 1];
    }
    mess->m_VoiceQueue[MessScript::VOICE_NUM - 1] = no;
}

void MessScript::playVoice() {
    cObj *obj = NULL;
    int id = m_VoiceId;
    if (m_VoiceKind == VOICE_OBJ) {
        obj = m_pObj;
    }
    playSe(id, 0, obj);
    pushVoice(this, 0);
    m_Flag &= ~FLAG_SPEAK;
}

/* not 0: the text stops here for this frame */
int MessScript::runCode() {
    switch (*m_pScript & MESS_CODE_MASK) {
    default:
        return CODE_NEXT;
    case MESS_CODE_END:
        return codeEnd();
    case MESS_CODE_SPEAKER:
        return codeEnd();
    case MESS_CODE_SPEAKER_NO_SE:
        return codeEnd();
    case MESS_CODE_FREE:
        return codeEnd();
    case MESS_CODE_BALLOON:
        return codeEnd();
    case MESS_CODE_SELECT:
        return codeEnd();
    case MESS_CODE_SELECT2:
        return codeEnd();
    case MESS_CODE_END2:
        return codeEnd();
    case MESS_CODE_NEXT_MESS:
        return codeEnd();
    case MESS_CODE_CUT_FRAME:
        return codeEnd();
    case MESS_CODE_NEW_PAGE:
        return codeNewPage();
    case MESS_CODE_SPEED:
        return codeSpeed();
    case MESS_CODE_WAIT_BUTTON:
        return codeWait();
    case MESS_CODE_WAIT_TIME:
    case MESS_CODE_WAIT_TIME2:
        return CODE_NEXT;
    case 0xAA00:
        return CODE_WAIT;
    case MESS_CODE_STOP:
        return codeStop();
    case 0xA500:
        return codeEnd();
    case MESS_CODE_SE:
        return codeSe();
    case 0xE100:
        return codeE100();
    case 0xE000:
        return codeE000();
    case 0xE200:
        return codeE200();
    case MESS_CODE_CUT:
        return codeEnd();
    case MESS_CODE_WAIT_CUT_FRAME:
        return codeEnd();
    case MESS_CODE_ANSWER:
        return codeSelect();
    case MESS_CODE_EFFECT:
        return codeEffect();
    case 0xD300:
        return codeD300();
    case MESS_CODE_BGM:
        return codeBgm();
    case 0x8800:
        return code8800();
    case 0x8B00:
        return code8B00();
    case 0xD500:
        return codeD500();
    case 0xAC00:
        return codeAC00();
    case 0xD600:
        return codeD600();
    case 0xD700:
        return codeD700();
    case 0xD800:
        return codeD800();
    case 0x8C00:
        return code8C00();
    case 0x8E00:
        return code8E00();
    case 0x8F00:
        return code8F00();
    case MESS_CODE_CAMERA:
        return codeCamera();
    case MESS_CODE_WAIT_CUT_FRAME2:
        return codeWaitCutFrame();
    }
}

int MessScript::codeSe() {
    int blk;
    switch (m_pScript[1]) {
    case 0:
    case 5:
    default:
        blk = 0;
        break;
    case 1:
        blk = 1;
        break;
    case 2:
        blk = 6;
        break;
    case 3:
        blk = 2;
        break;
    case 4:
        blk = 3;
        break;
    case 6:
        blk = m_VoiceId;
        break;
    }
    playSe(blk, m_pScript[2], m_pObj);
    return CODE_NEXT;
}

int MessScript::codeNewPage() {
    int time = m_ScriptTime + cMessCommon::getCodeTime(m_pScript);
    int size = cMessCommon::getCodeSize(*m_pScript);
    m_Time = time;
    m_PageTime = time;
    m_pPage = m_pScript + size;
    m_Page++;
    m_Flag &= ~FLAG_SPEAK;
    m_Flag &= ~FLAG_NO_VOICE;
    clearCamera();
    onPageEnd();
    return CODE_NEXT;
}

int MessScript::codeWait() {
    switch (m_Kind) {
    case KIND_NORMAL:
    default:
        setState(STATE_WAIT_KEY);
        break;
    case KIND_NONE:
        setState(STATE_WAIT_KEY);
        break;
    case KIND_FREE:
        setState(STATE_WAIT_KEY);
        break;
    case KIND_BALLOON:
        setState(STATE_WAIT_KEY);
        break;
    case KIND_HIGH:
        setState(STATE_SELECT);
        break;
    case KIND_HIGHER:
        setState(STATE_SELECT2);
        break;
    }
    return CODE_BREAK;
}

/* the number of an answer */
int MessScript::codeSelect() {
    int n = (s16)(m_pScript[1] + 1);
    if (m_SelectNum < n) {
        m_SelectNum = n;
    }
    return CODE_NEXT;
}

int MessScript::codeEnd() {
    if (!Message->isCamKeep() || !isCodeAhead(m_pScript, MESS_CODE_END)) {
        clearCamera();
    }
    onPageEnd();
    setState(STATE_CLOSE);
    return CODE_BREAK;
}

int MessScript::codeStop() {
    m_Flag |= FLAG_STOP;
    if (m_Flag & FLAG_GO) {
        m_Flag &= ~FLAG_STOP;
        m_Flag &= ~FLAG_GO;
        return CODE_NEXT;
    }
    return CODE_WAIT;
}

int MessScript::codeEffect() {
    cObj *obj = getSpeaker((const char *)&m_pScript[4]);
    eEffId id = (eEffId)(m_pScript[3] + 1);
    switch ((u32)((m_pScript[2] << 16) | m_pScript[1])) {
    case 0x45524F43: /* "CORE" */
    case 0x65726F63: /* "core" */
        SetEffect(eEffDataType_0, id, obj, NULL, -1, (cObj *)0xFFFFFFFF);
        break;
    case 0x4D4F4F52: /* "ROOM" */
    case 0x6D6F6F72: /* "room" */
        SetEffect(eEffDataType_1, id, obj, NULL, -1, (cObj *)0xFFFFFFFF);
        break;
    }
    return CODE_NEXT;
}

int MessScript::codeBgm() {
    int no = m_pScript[1];
    Snd.BgmEventStart((eBgmReqNo)no, 0, 0);
    switch (no) {
    case 6:
        m_Wait = 30;
        break;
    case 11:
        m_Wait = 30;
        break;
    case 46:
        m_Wait = 30;
        break;
    case 47:
        m_Wait = 30;
        break;
    default:
        m_Wait = 30;
        break;
    }
    return CODE_NEXT;
}

/* how long the text has waited for the player */
static inline int &waitKeyCount() { return WaitKeyCount; }

void MessScript::moveWaitKey() {
    switch (m_Step) {
    case 0:
        if (m_Wait != 0) {
            break;
        }
        m_Flag |= FLAG_WAIT_KEY;
        m_WaitCount = 0;
        m_Step++;
    case 1:
        m_WaitCount++;
        waitKeyCount()++;
        if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SKIP)) {
            break;
        }
        if (m_KeyMode == 1) {
            if (waitKeyCount() < 90) {
                break;
            }
        } else {
            if (!(Sys.m_Key.m_On & KeyMask2) && !(Sys.m_Key.m_Push & KEY_MENU_DECIDE)) {
                break;
            }
        }
        waitKeyCount() = 0;
        m_Flag &= ~FLAG_WAIT_KEY;
        m_Flag &= ~FLAG_SKIP;
        nextCode(&m_ScriptTime, &m_pScript);
        setState(STATE_TEXT);
        if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_EVENT)) {
            Event.clearCutSync();
        }
        break;
    }
}

void MessScript::moveSelect() {
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SUB_SCR)) {
        return;
    }
    m_Flag |= FLAG_SELECT;
    s16 old = m_Select;
    if (Sys.m_Key.m_Push & ((1UL << 50) | (1UL << 27))) {
        m_Select--;
    }
    if (Sys.m_Key.m_Push & ((1UL << 51) | (1UL << 26))) {
        m_Select++;
    }
    m_Select = m_Select < 0 ? 0 : (m_Select > m_SelectNum - 1 ? m_SelectNum - 1 : m_Select);
    if (m_Select != old) {
        playSe(0, 0x15F, NULL);
    }
    if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
        int answer = m_Select;
        Message->m_Answer = answer;
        playSe(0, 0x15E, NULL);
        m_Flag &= ~FLAG_SKIP;
        m_Flag &= ~FLAG_SELECT;
        m_Flag |= FLAG_SELECTED;
        nextCode(&m_ScriptTime, &m_pScript);
        setState(STATE_TEXT);
    }
}

void MessScript::moveSelect2() {
    m_Flag |= FLAG_SELECT;
    s16 old = m_Select;
    if (Sys.m_Key.m_Push & ((1UL << 48) | (1UL << 24))) {
        m_Select--;
    }
    if (Sys.m_Key.m_Push & ((1UL << 49) | (1UL << 25))) {
        m_Select++;
    }
    if (m_Select != old) {
        playSe(0, 0x15F, NULL);
    }
    /* behind the last answer comes the first */
    m_Select = LOOP_NO(m_Select, 0, m_SelectNum - 1);
    if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
        Message->m_Answer = m_Select;
        playSe(0, 0x15E, NULL);
        m_Flag &= ~FLAG_SKIP;
        m_Flag &= ~FLAG_SELECT;
        m_Flag |= FLAG_SELECTED;
        nextCode(&m_ScriptTime, &m_pScript);
        setState(STATE_TEXT);
    }
}

void MessScript::moveClose() {
    switch (m_Step) {
    case 0:
        initClose();
        m_Step++;
    case 1:
        if (close()) {
            endClose();
        }
        break;
    }
}

void MessScript::initClose() {
    onClose();
    m_Frame = 0;
    m_Flag &= ~FLAG_OPENED;
}

int MessScript::close() {
    m_Frame++;
    u32 left = OPEN_FRAMES - m_Frame;
    f32 t = left / 6.0f;
    m_Rate = left * left / 36.0f;
    m_ScaleY = m_ScaleX = t * 2.0f - m_Rate;
    return m_Frame == OPEN_FRAMES;
}

void MessScript::endClose() {
    int flag = m_Flag;
    m_Flag = flag & ~FLAG_OPEN;
    if (flagTest(flag, 6)) {
        setState(STATE_END);
        return;
    }
    switch (*m_pScript & MESS_CODE_MASK) {
    case MESS_CODE_END:
        setState(STATE_END);
        break;
    case MESS_CODE_NEXT_MESS:
        setMessage(m_pScript[1]);
        setState(STATE_START);
        break;
    default:
        setState(STATE_START);
        break;
    }
}

void MessScript::pauseCamera() {
    stopCameraMove();
}

void MessScript::clearCamera() {
    if (!isCodeAhead(m_pScript, 0xD200) && !isCodeAhead(m_pScript, 0xD900) && !isCodeAhead(m_pScript, MESS_CODE_CAMERA)) {
        setCamera(0, NULL);
    }
}

int MessScript::setCamera(int kind, u32 *data) {
    if (m_CamKind == kind && m_pCamData == data) {
        return 0;
    }
    if (Sys.m_Flag5e4[0] & cSys::MASK5E4_EVENT) {
        return 0;
    }
    if (kind == 0) {
        startCamera();
        memcpy(CamWork(), &SaveCam, sizeof(cCamera));
    } else if (m_CamKind == 0) {
        memcpy(&SaveCam, CamWork(), sizeof(cCamera));
    }
    m_pCamData = data;
    m_CamKind = kind;
    return 1;
}

int MessScript::isCamera(int kind) {
    return m_CamKind == kind;
}

void MessScript::setCameraName(const char *name) {
    setCamera(1, SearchCameraData(name));
}

void MessScript::stopCameraMove() {
    if (isCamera(1)) {
        stopCamera();
    }
}

void MessScript::stopCamera() {
    if (m_CamStop != 1) {
        m_CamStop = 1;
    }
}

void MessScript::startCamera() {
    if (m_CamStop == 1) {
        m_CamStop = 0;
    }
}

void MessScript::onOpen() {
}

void MessScript::onTextStart() {
}

void MessScript::onTextMove() {
}

void MessScript::execD300(int no) {
}

void MessScript::onPageEnd() {
}

void MessScript::onClose() {
}

int MessScript::isCodeAhead(const u16 *script, u16 code) {
    while (cMessCommon::getCodeTime(script) == 0) {
        u16 word = *script;
        if (word >> 15) {
            if ((word & MESS_CODE_MASK) == code) {
                return 1;
            }
            if ((word & MESS_CODE_MASK) == MESS_CODE_END) {
                return 0;
            }
        }
        script += cMessCommon::getCodeSize(*script);
    }
    return 0;
}

cObj *MessScript::getSpeaker(const char *name) {
    int id = Sce()->getObjIdFromStr(name);
    if (id == 0xFFFF) {
        return NULL;
    }
    cVec pos(CamWork()->m_Pos);
    return getNearestObj(id, &pos, -1.0f);
}

void MessScript::playSe(int blk, s16 no, cObj *obj) {
    if (!flagTest(Sys.m_Flag58c, cSys::FLAG58C_NO_MESSAGE)) {
        if (obj != NULL) {
            Snd.SeCall((eSeBlk)blk, no, *obj, NULL, NULL, 0, 0);
        } else {
            Snd.SeCall((eSeBlk)blk, no, -1, -1, 0, 0);
        }
    }
}

void MessScript::nextCode(int *time, const u16 **script) {
    *time += cMessCommon::getCodeTime(*script);
    *script += cMessCommon::getCodeSize(**script);
}

int MessScript::codeWaitCutFrame() {
    if (Event.getCutNo() < m_StartCut) {
        return CODE_NEXT;
    }
    if (Event.getCutNo() < m_EndCut) {
        return CODE_WAIT;
    }
    if (Event.getCutFrame() > m_EndFrame) {
        return CODE_NEXT;
    }
    return CODE_WAIT;
}
