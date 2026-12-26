#include <new>
#include <math.h>
#include "cBgm.h"
#include "cBgmData.h"
#include "cSnd.h"
#include "include_asm.h"
#include "string.h"

cBgm::cBgm() {
    Init();
}

cBgm::~cBgm() {
}

int cBgm::IsUse() {
    return m_Kind != KIND_NONE;
}

void cBgm::Init() {
    memset(this, 0, sizeof(*this));
    m_BgmNo = -1;
    m_BlkAfsNo = -1;
    m_Kind = KIND_NONE;
    m_Level = 0;
    m_OldLevel = 0;
    m_SuspendTime = 0.0f;
}

void cBgm::Link() {
    m_pNext = Snd.m_pBgmTop;
    if (Snd.m_pBgmTop) {
        Snd.m_pBgmTop->m_pPrev = this;
    }
    Snd.m_pBgmTop = this;
}

void cBgm::Unlink() {
    if (m_pPrev) {
        m_pPrev->m_pNext = m_pNext;
    } else {
        Snd.m_pBgmTop = m_pNext;
    }
    if (m_pNext) {
        m_pNext->m_pPrev = m_pPrev;
    }
    m_Kind = KIND_NONE;
}

void cBgm::Move() {
    if (!IsUse()) {
        return;
    }
    if (isOpen() == 1) {
        for (int i = 0; i < getTrkNum(); i++) {
            setMasterVol(Snd.m_Vol[cSnd::VOL_BGM], 0);
        }
    }
    switch (m_Kind) {
    case KIND_LEVEL:
        MoveLevel();
        break;
    case KIND_TRACK:
        MoveTrack();
        break;
    case KIND_EVENT:
    case KIND_EVENT_2:
        MoveEvent();
        break;
    case KIND_ONE_SHOT:
        MoveOneShot();
        break;
    case KIND_NONE:
        break;
    }
    m_Flag &= ~FLAG_OUT_TIME;
    move();
}

int cBgm::Set(int blk, BGM_PARAM *pParam, u32 flag) {
    m_BlkAfsNo = blk + AFS_NO;
    m_pData = Snd.GetBgmData(blk);
    m_BgmNo = pParam->no;
    m_Kind = pParam->kind;
    m_Attr = pParam->attr;
    m_Flag = flag;
    switch (m_Kind) {
    case KIND_LEVEL:
        m_PlayLevel = pParam->prm0;
        m_pLevel = Snd.GetBgmLevel(pParam->prm1);
        break;
    case KIND_TRACK:
        m_pTrack = Snd.GetBgmTrack(pParam->prm0);
        m_pLevel = Snd.GetBgmLevel(pParam->prm1);
        break;
    case KIND_EVENT:
    case KIND_ONE_SHOT:
    case KIND_EVENT_2:
        m_Prm0 = pParam->prm0;
        m_Prm1 = pParam->prm1;
        break;
    case KIND_NONE:
        m_Kind = KIND_NONE;
        return 0;
    }
    Move();
    Link();
    return 1;
}

int cBgm::Change(BGM_PARAM *pParam, u32 flag) {
    m_Attr = pParam->attr;
    m_Flag = flag;
    switch (m_Kind) {
    case KIND_LEVEL:
        m_PlayLevel = pParam->prm0;
        m_pLevel = Snd.GetBgmLevel(pParam->prm1);
        break;
    case KIND_TRACK:
        m_pTrack = Snd.GetBgmTrack(pParam->prm0);
        m_pLevel = Snd.GetBgmLevel(pParam->prm1);
        break;
    case KIND_EVENT:
    case KIND_ONE_SHOT:
    case KIND_EVENT_2:
        m_Prm0 = pParam->prm0;
        m_Prm1 = pParam->prm1;
        break;
    case KIND_NONE:
        m_Kind = KIND_NONE;
        return 0;
    }
    return 1;
}

int cBgm::Start(int blk, int no, int kind, u32 attr, int prm0, int prm1) {
    if (!Snd.GetBgmData(blk)->IsReady()) {
        return 0;
    }
    if (no >= NO_MAX) {
        return 0;
    }
    BGM_PARAM param;
    param.no = no;
    param.kind = kind;
    param.attr = attr;
    param.prm0 = prm0;
    param.prm1 = prm1;
    return Set(blk, &param, 0);
}

int cBgm::Standby(int blk, int no, int kind, u32 attr, int prm0, int prm1) {
    if (!Snd.GetBgmData(blk)->IsReady()) {
        return 0;
    }
    BGM_PARAM param;
    param.no = no;
    param.kind = kind;
    param.attr = attr;
    param.prm0 = prm0;
    param.prm1 = prm1;
    return Set(blk, &param, FLAG_STANDBY);
}

int cBgm::IsReady() {
    if (!IsUse() || (m_Flag & FLAG_STANDBY)) {
        return 1;
    }
    if (getStat() > 2) {
        return 1;
    }
    return 0;
}

void cBgm::Signal() {
    if (IsUse()) {
        m_Flag &= ~FLAG_STANDBY;
        pauseOff();
    }
}

void cBgm::Stop() {
    if (IsUse()) {
        stop();
        release();
        Unlink();
    }
}

/* FAKE: 64 bits; the game's code has the copy that the change of the width leaves behind */
inline bool isSameNo(s64 a, s64 b) { return a == b; }

/* GUESS: the name; the level is set for this piece of music */
inline int isLevelSet(const cSnd &snd, int blk, int no) {
    bool set = false;
    if (blk == snd.m_LevelBlk) {
        set = isSameNo(no, snd.m_LevelNo);
    }
    return set;
}

int cBgm::UpdateLevel() {
    int set = 0;
    m_OldLevel = m_Level;
    if (isLevelSet(Snd, GetBlk(), m_BgmNo) == 1) {
        m_Level = Snd.m_Level;
        m_Flag |= FLAG_LEVEL_SET;
        set = 1;
    } else {
        if (m_Flag & FLAG_LEVEL_SET) {
            set = 1;
        }
        m_Flag &= ~FLAG_LEVEL_SET;
        if (!m_pLevel) {
            return set;
        }
        do {
        } while (0); /* FAKE: the last line of the game's function is aligned like one behind a loop, but there is no loop */
        m_Level = m_pLevel->m_Level;
    }
    return set;
}

void cBgm::MoveLevel() {
    UpdateLevel();
    switch (m_Step) {
    case STEP_WAIT:
        if (m_Level != m_PlayLevel) {
            break;
        }
        if (!(Snd.GetBgmAttr() & m_Attr)) {
            break;
        }
        if (m_Flag & FLAG_HOLD) {
            break;
        }
        if (!Play()) {
            break;
        }
        setFlag(FLAG_FADE_PAUSE);
        m_Step = STEP_PLAY;
    case STEP_PLAY:
        if (m_Level != m_PlayLevel || !(Snd.GetBgmAttr() & m_Attr)) {
            FadeOut(0.0f);
            m_Wait = END_WAIT;
            m_Step = STEP_FADE_OUT;
        }
        break;
    case STEP_FADE_OUT:
        if (isPause() == 1) {
            if (m_Wait == 0) {
                clearFlag(FLAG_FADE_PAUSE);
                m_Step = STEP_WAIT;
            } else {
                m_Wait--;
            }
        }
        if ((Snd.GetBgmAttr() & m_Attr) && m_Level == m_PlayLevel) {
            FadeIn(60.0f);
            m_Step = STEP_PLAY;
            m_Wait = 0;
        }
        break;
    }
}

void cBgm::MoveTrack() {
    int set = UpdateLevel();
    s16 *pVol = Snd.GetBgmTrackVol(m_pTrack->m_Top + m_pTrack->m_TrkNum * m_Level);
    f32 time;
    int i;
    switch (m_Step) {
    case STEP_WAIT:
        if (m_Level == 0) {
            break;
        }
        if (!(Snd.GetBgmAttr() & m_Attr)) {
            break;
        }
        if (m_Flag & FLAG_HOLD) {
            break;
        }
        if (!Play()) {
            break;
        }
        setFlag(FLAG_FADE_PAUSE);
        if (m_Flag & FLAG_VOL_AT_ONCE) {
            for (i = 0; i < getTrkNum(); i++) {
                setVol(pVol[i], i);
            }
            m_Flag &= ~FLAG_VOL_AT_ONCE;
            time = m_Aix.m_UpTime;
        } else {
            for (i = 0; i < getTrkNum(); i++) {
                setVol(0.0f, i);
            }
            if (set == 1) {
                time = Snd.m_LevelTime;
            } else if (m_OldLevel == 0) {
                time = m_pTrack->m_Time;
            } else {
                time = 60.0f;
            }
        }
        for (i = 0; i < getTrkNum(); i++) {
            m_VolEnd[i] = pVol[i];
            m_VolAdd[i] = (m_VolEnd[i] - getVol(i)) / time;
        }
        m_Step = STEP_PLAY;
        m_PlayLevel = m_Level;
    case STEP_PLAY:
        if (m_Level != m_PlayLevel) {
            if (set == 1) {
                time = Snd.m_LevelTime;
            } else {
                time = m_pTrack->m_Time;
            }
            for (i = 0; i < getTrkNum(); i++) {
                m_VolEnd[i] = pVol[i];
                m_VolAdd[i] = (m_VolEnd[i] - getVol(i)) / time;
            }
            if (m_Level == 0) {
                FadeOut(time);
                m_Step = STEP_FADE_OUT;
            }
            m_PlayLevel = m_Level;
        }
        for (i = 0; i < getTrkNum(); i++) {
            if (getVol(i) != m_VolEnd[i]) {
                if (fabsf(m_VolEnd[i] - getVol(i)) < fabsf(m_VolAdd[i])) {
                    setVol(m_VolEnd[i], i);
                } else {
                    setVol(getVol(i) + m_VolAdd[i], i);
                }
            }
        }
        if (!(Snd.GetBgmAttr() & m_Attr)) {
            FadeOut(0.0f);
            m_Wait = END_WAIT;
            m_Step = STEP_FADE_OUT;
        }
        break;
    case STEP_FADE_OUT:
        if (isPause() == 1) {
            if (m_Wait == 0) {
                clearFlag(FLAG_FADE_PAUSE);
                m_Step = STEP_WAIT;
                break;
            }
            m_Wait--;
        }
        if ((Snd.GetBgmAttr() & m_Attr) && m_Level != 0) {
            FadeIn(60.0f);
            m_PlayLevel = -1;
            m_Step = STEP_PLAY;
            m_Wait = 0;
        }
        break;
    }
}

void cBgm::MoveEvent() {
    switch (m_Step) {
    case STEP_WAIT:
        if (!Play()) {
            break;
        }
        if (m_Prm0 & 1) {
            setFlag(FLAG_FADE_PAUSE);
            m_Wait = m_Prm1;
        }
        m_Step = STEP_PLAY;
    case STEP_PLAY:
        if (!(Snd.GetBgmAttr() & m_Attr)) {
            clearFlag(FLAG_FADE_PAUSE);
            FadeOut(0.0f);
            m_Step = STEP_FADE_OUT;
        }
        if ((m_Flag & FLAG_SUSPEND) && !isPause()) {
            m_SuspendTime -= 1.0f;
            if (m_SuspendTime < 0.0f) {
                m_SuspendTime = 0.0f;
                pause();
            }
        }
    case STEP_FADE_OUT:
        if (getStat() == STAT_NONE) {
            Unlink();
        }
        break;
    }
}

void cBgm::MoveOneShot() {
    if (m_Step == STEP_WAIT) {
        if (!Play()) {
            return;
        }
        if (m_Prm0 == 0) {
            clearFlag(FLAG_FADE_PAUSE);
        }
        m_Step = STEP_PLAY;
    }
    if (!checkFlag(FLAG_FADE_PAUSE) && getStat() == STAT_NONE) {
        Unlink();
    }
}

int cBgm::Play() {
    if (m_Flag & FLAG_STOP) {
        return 0;
    }
    if (isOpen() == 1) {
        stop();
        release();
    }
    if (!setFile(m_BlkAfsNo, m_pData->GetHeadPtr(), 0)) {
        return 0;
    }
    if (m_Flag & FLAG_STANDBY) {
        if (!standby(m_BgmNo)) {
            return 0;
        }
    } else {
        if (!play(m_BgmNo)) {
            return 0;
        }
    }
    setOutVol(0.0f, CH_ALL);
    FadeIn(0.0f);
    m_Wait = 0;
    return 1;
}

void cBgm::FadeIn(f32 time) {
    if (!(m_Flag & FLAG_STOP)) {
        setFade(1.0f, time, CH_ALL);
    }
}

void cBgm::FadeOut(f32 time) {
    if (m_Flag & FLAG_OUT_TIME) {
        time = m_OutTime;
    }
    setFade(0.0f, time, CH_ALL);
}

void cBgm::Fade(f32 vol, f32 time) {
    setFade(vol, time, CH_ALL);
}

void cBgm::Suspend(f32 time, u32 flag) {
    m_SuspendTime = time;
    m_Flag |= flag;
    setFade(0.01f, time, CH_ALL);
}

void cBgm::Resume(f32 time, u32 set, u32 clear) {
    m_SuspendTime = time;
    m_Flag = (m_Flag | set) & ~clear;
    if (isPause() == 1) {
        pauseOff();
    }
    setFade(1.0f, time, CH_ALL);
}
