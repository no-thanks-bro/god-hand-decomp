#include <new>
#include "Sys.h"
#include "cBgm.h"
#include "cBgmData.h"
#include "cCamera.h"
#include "bit.h"
#include "cDoor.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cEvent.h"
#include "cHeatSys.h"
#include "cPlBase.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "cSndTransfer.h"
#include "cSubScr.h"
#include "fpu.h"
#include "motion_math.h"
#include "objId.h"
#include "string.h"

/* pieces of music. GUESS: the names */
enum {
    BGM_NO_EM_1 = 1,     /* of the enemies 0x220 to 0x222 */
    BGM_NO_HEAT = 0xA,   /* while the power of the God Hand is on */
    BGM_NO_EM_1B = 0x1B, /* of the enemy 0x209 */
    BGM_NO_BATTLE = 0x26, /* of the rooms 0x604 and 0x606 */
    BGM_NO_EM_2E = 0x2E  /* of the enemy 0x223 */
};

/* the music of a room, one piece for each state. GUESS: the name */
struct BGM_ROOM {
    u16 m_RoomNo;
    int m_BgmNo[BGM_STATE_NUM];
};

/* 0: the data is that of the music areas. GUESS: the name */
inline int compareHeadName(const BGM_HEAD *pHead) { return strcmp(pHead->m_Name, "BMH"); }

SDE_LONG_HED *cBgmData::GetHeadPtr() {
    if (!IsReady()) {
        return 0;
    }
    return m_pHead;
}

SDE_LONG_TBL *cBgmData::GetTblPtr(int no) {
    if (!IsReady()) {
        return 0;
    }
    return &m_pTbl[no];
}

BGM_LEVEL *cSnd::GetBgmLevel(int no) {
    if (!m_pBgmTbl) {
        return 0;
    }
    return &m_pBgmTbl->m_pLevel[no];
}

BGM_TRACK *cSnd::GetBgmTrack(int no) {
    if (!m_pBgmTbl) {
        return 0;
    }
    return &m_pBgmTbl->m_pTrack[no];
}

s16 *cSnd::GetBgmTrackVol(int no) {
    if (!m_pBgmTbl) {
        return 0;
    }
    return &m_pBgmTbl->m_pTrackVol[no];
}

BGM_ROOM_ATTR *cSnd::GetBgmRoomAttr(int no, int *pNum) {
    if (!m_pBgmTbl) {
        return 0;
    }
    BGM_ROOM_ATTR_LIST *list = m_pBgmTbl->m_pList;
    list += no;
    if (list->m_Num == 0) {
        return 0;
    }
    *pNum = list->m_Num;
    return &m_pBgmTbl->m_pRoomAttr[list->m_Top];
}

void cSnd::SetBgmTblNo(u32 attr, int no) {
    SetBgmRoomAttr(attr, no, 0.0f);
}

void cSnd::SetBgmRoomAttr(u32 attr, int no, f32 time) {
    int num;

    if (!m_pBgmTbl) {
        return;
    }
    if (attr == 0) {
        attr = 0x80000000;
    }
    BGM_ROOM_ATTR *pRoom = GetBgmRoomAttr(no >> 8, &num);
    if (!pRoom) {
        return;
    }
    SetBgmOutTime(time);
    for (int i = 0; i < num; i++, pRoom++) {
        if (pRoom->m_RoomNo == no) {
            pRoom->m_Attr = attr;
            if (no == Sys.m_RoomNo) {
                m_BgmDefAttr = attr;
            }
            return;
        }
    }
}

void cSnd::SetBgmAttr(u32 attr, f32 time) {
    m_BgmAttr = attr;
    SetBgmOutTime(time);
}

void cSnd::AddBgmAttr(u32 attr) {
    m_BgmAttr |= attr;
}

void cSnd::ClearBgmAttr(u32 attr) {
    m_BgmAttr &= ~attr;
}

u32 cSnd::GetBgmAttr() {
    return m_BgmAttr;
}

void cSnd::SetBgmDefAttr(u32 attr, f32 time) {
    m_BgmDefAttr = attr;
    SetBgmAttr(attr, time);
}

void cSnd::AddBgmDefAttr(u32 attr) {
    m_BgmDefAttr |= attr;
    AddBgmAttr(attr);
}

void cSnd::ClearBgmDefAttr(u32 attr) {
    m_BgmDefAttr &= ~attr;
    ClearBgmAttr(attr);
}

void cSnd::SetBgmOutTime(f32 time) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        bgm->m_OutTime = time;
        bgm->m_Flag |= cBgm::FLAG_OUT_TIME;
    }
}

void cSnd::ChangeRoomBgm() {
    int no = GetRoomBgmNo(Sys.m_RoomNo);
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if (bgm->m_Step != cBgm::STEP_FADE_OUT && bgm->m_BgmNo != no) {
            bgm->FadeOut(15.0f);
        }
    }
    if (Sys.m_RoomNo != ROOM_TITLE && Sys.m_RoomNo != ROOM_ENDING) {
        m_RoomBgmNo = BGM_REQ_ROOM;
        m_SuspendFlag2 |= SUSPEND_ROOM_BGM;
        m_SuspendFlag |= SUSPEND_ROOM_BGM;
    }
    m_RoomBgmWait = 3;
    field_0x044 = 0;
    field_0x048 = 0;
}

void cSnd::BgmControl() {
    cBgm *bgm;

    for (bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        bgm->Move();
    }
    if (m_SuspendFlag & SUSPEND_EVENT_BGM) {
        int found = 0;
        for (cBgm *p = m_pBgmTop; p; p = p->m_pNext) {
            if (p->m_Kind == cBgm::KIND_EVENT_2) {
                found = 1;
                break;
            }
        }
        if (!found) {
            BgmEventStop(false);
        }
    }
    if (isFlag(Sys.m_Flag5e4[0], cSys::MASK5E4_EVENT) || isFlag(Sys.m_Flag5e4[0], cSys::MASK5E4_SOFT_EVENT_PLAY)) {
        for (bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
            if (bgm->m_Step != cBgm::STEP_FADE_OUT && bgm->GetUser(4) && !bgm->isFadeOut()) {
                bgm->FadeOut(30.0f);
            }
        }
        m_RoomBgmNo = BGM_REQ_ROOM;
        m_RoomBgmWait = 3;
    }
    if (isFlag(m_SuspendFlag, SUSPEND_ROOM_BGM) && !isFlag(m_SuspendFlag, SUSPEND_DIE)) {
        if (!isFlag(Sys.m_Flag5e4[0], cSys::MASK5E4_EVENT) && !isFlag(Sys.m_Flag5e4[0], cSys::MASK5E4_SOFT_EVENT_PLAY)) {
            MoveRoomBgm();
        }
    }
}

void cSnd::SetBgmState(eBgmState state) {
    m_BgmState = state;
}

/* for a room that is not in the table */
static BGM_ROOM BgmRoomDef = { 0x100, { 2, 2, 2, 0, 0 } };

static BGM_ROOM BgmRoomTbl[] = {
    { 0x000, { 31, 31, 35, 36, 37 } },
    { 0x001, { 47, 31, 31, 31, 31 } },
    { 0x005, { 47, 31, 49, 31, 31 } },
    { 0x006, { 47, 31, 49, 31, 31 } },
    { 0x007, { 39, 31, 42, 43, 31 } },
    { 0x021, { 2, 2, 2, 2, 2 } },
    { 0x022, { 2, 2, 2, 2, 2 } },
    { 0x040, { 32, 32, 32, 32, 32 } },
    { 0x041, { 32, 32, 32, 32, 32 } },
    { 0x042, { 32, 32, 32, 32, 32 } },
    { 0x043, { 32, 32, 32, 32, 32 } },
    { 0x044, { 32, 32, 32, 32, 32 } },
    { 0x045, { 32, 32, 32, 32, 32 } },
    { 0x04C, { 32, 32, 32, 32, 32 } },
    { 0x04D, { 32, 32, 32, 32, 32 } },
    { 0x04E, { 32, 32, 32, 32, 32 } },
    { 0x04F, { 32, 32, 32, 32, 32 } },
    { 0x103, { 2, 12, 11, 2, 2 } },
    { 0x104, { 2, 13, 2, 2, 2 } },
    { 0x202, { 3, 13, 3, 3, 3 } },
    { 0x203, { 3, 14, 3, 3, 3 } },
    { 0x204, { 3, 3, 29, 3, 3 } },
    { 0x301, { 4, 16, 33, 34, 4 } },
    { 0x302, { 4, 17, 4, 4, 4 } },
    { 0x303, { 4, 15, 4, 4, 4 } },
    { 0x401, { 5, 19, 5, 5, 5 } },
    { 0x403, { 5, 14, 5, 5, 5 } },
    { 0x406, { 5, 18, 5, 5, 5 } },
    { 0x501, { 6, 20, 26, 33, 6 } },
    { 0x504, { 6, 21, 6, 6, 6 } },
    { 0x506, { 6, 20, 6, 6, 6 } },
    { 0x602, { 7, 23, 7, 7, 7 } },
    { 0x603, { 7, 16, 7, 7, 7 } },
    { 0x604, { 7, 38, 7, 7, 7 } },
    { 0x605, { 7, 22, 7, 7, 7 } },
    { 0x606, { 7, 38, 7, 7, 7 } },
    { 0x700, { 8, 30, 8, 8, 8 } },
    { 0x703, { 8, 28, 8, 8, 8 } },
    { 0x704, { 8, 24, 8, 8, 8 } },
    { 0x801, { 9, 25, 9, 9, 9 } },
    { 0x803, { 9, 48, 9, 9, 9 } },
    { 0x804, { 9, 15, 9, 9, 9 } },
    { 0x805, { 9, 28, 9, 9, 9 } },
    { 0x806, { 9, 18, 44, 9, 9 } }
};
enum {
    BGM_ROOM_NUM = sizeof(BgmRoomTbl) / sizeof(BgmRoomTbl[0])
};

/* 0: the room is not in the table */
inline BGM_ROOM *SearchBgmRoom(u16 roomNo) {
    BGM_ROOM *pRet = 0;
    for (u32 i = 0; i < BGM_ROOM_NUM; i++) {
        if (BgmRoomTbl[i].m_RoomNo == roomNo) {
            pRet = &BgmRoomTbl[i];
        }
    }
    return pRet;
}

void SetBgmTbl(u16 roomNo, eBgmReqNo no, eBgmState state) {
    BGM_ROOM *pRoom = SearchBgmRoom(roomNo);
    if (!pRoom) {
        return;
    }
    Snd.SetBgmState(state);
    switch (state) {
    case BGM_STATE_0:
    default:
        pRoom->m_BgmNo[BGM_STATE_0] = no;
        break;
    case BGM_STATE_1:
        pRoom->m_BgmNo[BGM_STATE_1] = no;
        break;
    case BGM_STATE_2:
        pRoom->m_BgmNo[BGM_STATE_2] = no;
        break;
    case BGM_STATE_3:
        pRoom->m_BgmNo[BGM_STATE_3] = no;
        break;
    case BGM_STATE_4:
        pRoom->m_BgmNo[BGM_STATE_4] = no;
        break;
    }
}

static BGM_ROOM *GetBgmRoom(u16 roomNo) {
    BGM_ROOM *pRoom = 0;
    for (u32 i = 0; i < BGM_ROOM_NUM; i++) {
        if (BgmRoomTbl[i].m_RoomNo == roomNo) {
            pRoom = &BgmRoomTbl[i];
        }
    }
    if (!pRoom) {
        int no = 2;
        u8 stage = roomNo >> 8;
        if (stage >= 1 && stage <= 8) {
            no = stage + 1;
        }
        BgmRoomDef.m_RoomNo = roomNo;
        BgmRoomDef.m_BgmNo[BGM_STATE_0] = no;
        BgmRoomDef.m_BgmNo[BGM_STATE_1] = no;
        BgmRoomDef.m_BgmNo[BGM_STATE_2] = no;
        BgmRoomDef.m_BgmNo[BGM_STATE_3] = no;
        BgmRoomDef.m_BgmNo[BGM_STATE_4] = no;
        pRoom = &BgmRoomDef;
    }
    return pRoom;
}

int cSnd::IsEmThere(int id) {
    for (EM_NODE *pNode = g_EmManage.m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (!pEm) {
            continue;
        }
        if (!isIdInRange(pEm->m_Id, OBJ_ID_EM00, OBJ_ID_OM00) || isIdInRange(pEm->m_Id, OBJ_ID_EMA0, OBJ_ID_OM00)) {
            continue;
        }
        if (pEm->checkDeadFlag()) {
            continue;
        }
        if (pEm->m_Id == id) {
            return 1;
        }
    }
    return 0;
}

int cSnd::GetEmBgmNo() {
    int no = BGM_REQ_ROOM;

    if (IsEmThere(0x209)) {
        no = BGM_NO_EM_1B;
    } else if (IsEmThere(0x223)) {
        no = BGM_NO_EM_2E;
    } else if (IsEmThere(0x220) || IsEmThere(0x221) || IsEmThere(0x222)) {
        no = BGM_NO_EM_1;
    }
    return no;
}

int cSnd::GetRoomBgmNo(u16 roomNo) {
    if ((SubScr->m_Id == SUB_SCR_MAP || SubScr->m_Id == SUB_SCR_SAVE) && !SubScr->isFirst()) {
        u16 next;
        if (Event.m_pReserve->m_Flag & 1) {
            next = Event.m_pReserve->m_RoomNo;
        } else {
            next = Door.m_CasinoJump.m_RoomNo;
        }
        if (roomNo == 0x21) {
            next = 0x100;
        }
        return GetBgmRoom(next)->m_BgmNo[BGM_STATE_0];
    }
    if (g_HeatSys.isHeatMode()) {
        return BGM_NO_HEAT;
    }
    BGM_ROOM *pRoom = GetBgmRoom(roomNo);
    if (m_BgmState == BGM_STATE_1) {
        return pRoom->m_BgmNo[BGM_STATE_1];
    }
    int no = GetEmBgmNo();
    if (no != BGM_REQ_ROOM) {
        return no;
    }
    switch (m_BgmState) {
    case BGM_STATE_0:
    default:
        return pRoom->m_BgmNo[BGM_STATE_0];
    case BGM_STATE_2:
        return pRoom->m_BgmNo[BGM_STATE_2];
    case BGM_STATE_3:
        return pRoom->m_BgmNo[BGM_STATE_3];
    case BGM_STATE_4:
        return pRoom->m_BgmNo[BGM_STATE_4];
    }
}

/* GUESS: the name */
inline u32 checkFlag(const cBgm *bgm, u32 flag) { return bgm->m_Flag & flag; }

/* fades to the music that the room has now */
void cSnd::MoveRoomBgm() {
    cBgm *bgm;

    m_RoomBgmWait--;
    if (m_RoomBgmWait > 0) {
        return;
    }
    m_RoomBgmWait = -1;
    int no = GetRoomBgmNo(Sys.m_RoomNo);
    if (no != BGM_REQ_ROOM && no != m_RoomBgmNo) {
        for (bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
            f32 time = 30.0f;
            if (bgm->m_Step == cBgm::STEP_FADE_OUT || bgm->m_BgmNo == no) {
                continue;
            }
            if (Sys.getStage() == 8 && no != BGM_NO_HEAT && no != BGM_NO_EM_1 && bgm->m_BgmNo != BGM_NO_EM_2E && no != BGM_NO_EM_1B) {
                bgm->FadeOut(10.0f);
                continue;
            }
            if (checkFlag(bgm, cBgm::FLAG_SUSPEND) || bgm->isFadeOut()) {
                continue;
            }
            if (bgm->m_BgmNo == BGM_NO_EM_1 || bgm->m_BgmNo == BGM_NO_EM_2E) {
                bgm->FadeOut(30.0f);
                continue;
            }
            if (bgm->GetUser(3)) {
                time = 70.0f;
                m_ChangeWait = 50;
            } else if (bgm->GetUser(5)) {
                m_ChangeWait = 30;
                bgm->FadeOut(40.0f);
                continue;
            } else {
                m_ChangeWait = 0;
            }
            if (no == BGM_NO_HEAT) {
                bgm->Suspend(cBgm::FLAG_SUSPEND_0, time);
            } else if (no == BGM_NO_EM_1) {
                bgm->Suspend(cBgm::FLAG_SUSPEND_0, time);
            } else if (bgm->m_BgmNo == BGM_NO_EM_2E) {
                bgm->Suspend(cBgm::FLAG_SUSPEND_0, time);
            } else if (no == BGM_NO_EM_1B) {
                bgm->Suspend(cBgm::FLAG_SUSPEND_0, time);
            } else {
                bgm->FadeOut(time);
            }
        }
        m_ChangeWait--;
        if (m_ChangeWait <= 0) {
            int found = 0;
            m_ChangeWait = 0;
            m_RoomBgmNo = no;
            for (bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
                if (bgm->m_Step != cBgm::STEP_FADE_OUT && bgm->m_BgmNo == m_RoomBgmNo && !bgm->GetUser(5)) {
                    if (bgm->m_Flag & cBgm::FLAG_SUSPEND) {
                        found = 1;
                        if (bgm->m_Flag & cBgm::FLAG_SUSPEND_1) {
                            bgm->Resume(cBgm::FLAG_RESUME_1, cBgm::FLAG_SUSPEND_1, 15.0f);
                        }
                        if (bgm->m_Flag & cBgm::FLAG_SUSPEND_0) {
                            bgm->Resume(cBgm::FLAG_RESUME_0, cBgm::FLAG_SUSPEND_0, 40.0f);
                        }
                    }
                }
            }
            if (!found) {
                bgm = GetFreeBgm();
                if (bgm) {
                    bgm->Start(0, m_RoomBgmNo, cBgm::KIND_EVENT, 0xFFFFFFFF, 0, 0);
                    bgm->setOutVol(0.0f, -1);
                    bgm->FadeIn(40.0f);
                }
            }
        }
    }
    if (Sys.m_RoomNo != 0) {
        if (!g_HeatSys.isHeatMode()) {
            for (bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
                if (bgm->m_Step != cBgm::STEP_FADE_OUT && bgm->m_BgmNo == BGM_NO_HEAT && !bgm->isFadeOut()) {
                    bgm->FadeOut(60.0f);
                }
            }
        }
        if (GetEmBgmNo() == BGM_REQ_ROOM || (m_BgmState == BGM_STATE_1 && (Sys.m_RoomNo == 0x604 || Sys.m_RoomNo == 0x606))) {
            for (bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
                if (bgm->m_Step != cBgm::STEP_FADE_OUT && !bgm->isFadeOut()) {
                    if (bgm->m_BgmNo == BGM_NO_EM_1 || bgm->m_BgmNo == BGM_NO_EM_2E || bgm->m_BgmNo == BGM_NO_EM_1B) {
                        bgm->FadeOut(20.0f);
                    }
                }
            }
        }
        if (m_BgmState != BGM_STATE_1 && (Sys.m_RoomNo == 0x604 || Sys.m_RoomNo == 0x606)) {
            for (bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
                if (bgm->m_Step != cBgm::STEP_FADE_OUT && !bgm->isFadeOut() && bgm->m_BgmNo == BGM_NO_BATTLE) {
                    bgm->FadeOut(20.0f);
                }
            }
        }
    }
    if (m_SuspendFlag & SUSPEND_START) {
        for (bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
            if (bgm->m_Step != cBgm::STEP_FADE_OUT && bgm->m_BgmNo == m_RoomBgmNo) {
                if (!checkFlag(bgm, cBgm::FLAG_SUSPEND_0) && !checkFlag(bgm, cBgm::FLAG_LOW)) {
                    bgm->Fade(0.2f, 10.0f);
                    bgm->m_Flag |= cBgm::FLAG_LOW;
                    bgm->ClearFlag(cBgm::FLAG_LOW_END);
                }
            }
        }
    } else {
        for (bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
            if (bgm->m_Step != cBgm::STEP_FADE_OUT && bgm->m_BgmNo == m_RoomBgmNo) {
                if (!checkFlag(bgm, cBgm::FLAG_SUSPEND_0) && !checkFlag(bgm, cBgm::FLAG_LOW_END)) {
                    bgm->Fade(1.0f, 10.0f);
                    bgm->m_Flag |= cBgm::FLAG_LOW_END;
                    bgm->ClearFlag(cBgm::FLAG_LOW);
                }
            }
        }
    }
}

void cSnd::BattleBgmAllPause(f32 time) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if (bgm->m_Step != cBgm::STEP_FADE_OUT) {
            bgm->Suspend(cBgm::FLAG_SUSPEND_1, time);
        }
    }
}

void cSnd::BattleBgmAllPauseOff(f32 time) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if (bgm->m_Step != cBgm::STEP_FADE_OUT && (bgm->m_Flag & cBgm::FLAG_SUSPEND_1)) {
            bgm->Resume(cBgm::FLAG_RESUME_1, cBgm::FLAG_SUSPEND_1, time);
        }
    }
}

int cSnd::BgmEventCheck(eBgmReqNo no) {
    return Snd.SearchBgm(0, no) != 0;
}

void cSnd::BgmEventSet(eBgmReqNo no, int prm0, int prm1) {
    cBgm *bgm = GetFreeBgm();
    if (bgm) {
        bgm->Standby(0, no, cBgm::KIND_EVENT_2, 0xFFFFFFFF, prm0, prm1);
    }
}

void cSnd::BgmEventStart(eBgmReqNo no, int prm0, int prm1) {
    cBgm *bgm = SearchBgm(0, no);
    if (bgm && (bgm->m_Flag & cBgm::FLAG_STANDBY)) {
        bgm->Signal();
    } else {
        bgm = GetFreeBgm();
        if (!bgm) {
            BgmEventStop(false);
            return;
        }
        bgm->Start(0, no, cBgm::KIND_EVENT_2, 0xFFFFFFFF, prm0, prm1);
    }
    m_SuspendFlag2 |= SUSPEND_EVENT_BGM;
    m_SuspendFlag |= SUSPEND_EVENT_BGM;
    if (bgm->GetUser(2) == 0) {
        for (cBgm *p = m_pBgmTop; p; p = p->m_pNext) {
            if (p->m_Flag & cBgm::FLAG_SUSPEND) {
                continue;
            }
            if (p != bgm && checkFlag(p, cBgm::FLAG_STANDBY) != 1) {
                p->m_Flag |= cBgm::FLAG_OFF_EVENT;
                if (p->m_Step != cBgm::STEP_FADE_OUT) {
                    p->FadeOut(10.0f);
                }
            }
        }
    }
}

void cSnd::BgmEventFade(eBgmReqNo no, f32 time, f32 vol, f32 outRate) {
    cBgm *bgm = SearchBgm(0, no);
    if (bgm) {
        if (outRate >= 0.0f) {
            bgm->setOutVol(bgm->getVol(0) * outRate, -1);
        }
        bgm->Fade(vol, time);
    }
}

void cSnd::BgmEventStop(bool isKeepEvent) {
    m_SuspendFlag2 &= ~SUSPEND_EVENT_BGM;
    m_SuspendFlag &= ~SUSPEND_EVENT_BGM;
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if (bgm->m_Kind == cBgm::KIND_EVENT_2) {
            if (isKeepEvent != true) {
                bgm->FadeOut(0.0f);
            }
        } else if (bgm->m_Flag & cBgm::FLAG_OFF_EVENT) {
            bgm->ClearFlag(cBgm::FLAG_OFF_EVENT);
            if (!(bgm->m_Flag & cBgm::FLAG_HOLD) && bgm->m_Step != cBgm::STEP_FADE_OUT) {
                bgm->FadeIn(15.0f);
            }
        }
    }
}

void cSnd::BgmEvDataInit(u32 no) {
    GetBgmData(1)->Release();
    GetBgmData(1)->Load(1, (int)no);
}

void cSnd::BgmEvDataEnd() {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if (bgm->GetBlk() == 1) {
            bgm->FadeOut(10.0f);
        }
    }
    GetBgmData(1)->Release();
}

int cSnd::BgmEvDataCheck() {
    if (GetBgmData(1)->IsFree() == 1) {
        return 1;
    }
    return GetBgmData(1)->IsReady();
}

void cSnd::BgmEvCutSet(int cut) {
    if (!GetBgmData(1)->IsReady()) {
        return;
    }
    SDE_LONG_HED *pHead = GetBgmData(1)->GetHeadPtr();
    for (u32 i = 0; i < pHead->m_Num; i++) {
        SDE_LONG_TBL *pTbl = GetBgmData(1)->GetTblPtr(i);
        if (!pTbl || pTbl->m_Kind == 0x80) {
            continue;
        }
        if (pTbl->m_User[0] == cut) {
            BgmEvStart(BGM_PT_1, (eBgmReqNo)i, 0);
        } else if (pTbl->m_User[1] == 0) {
            if (pTbl->m_User[0] == cut + 1) {
                BgmEvSet(BGM_PT_1, (eBgmReqNo)i);
            }
        } else if (pTbl->m_User[1] == cut) {
            BgmEvSet(BGM_PT_1, (eBgmReqNo)i);
        }
    }
}

int cSnd::BgmEvCutCheck(int cut) {
    if (!GetBgmData(1)->IsReady()) {
        return 1;
    }
    SDE_LONG_HED *pHead = GetBgmData(1)->GetHeadPtr();
    for (u32 i = 0; i < pHead->m_Num; i++) {
        SDE_LONG_TBL *pTbl = GetBgmData(1)->GetTblPtr(i);
        if (!pTbl || pTbl->m_Kind == 0x80) {
            continue;
        }
        if (pTbl->m_User[0] == cut && BgmEvIsReady(BGM_PT_1, (eBgmReqNo)i) != 1) {
            return 0;
        }
    }
    return 1;
}

int cSnd::BgmEvSet(eBgmPt pt, eBgmReqNo no) {
    cBgm *bgm = SearchBgm(pt, no);
    if (bgm) {
        bgm->Stop();
    }
    bgm = GetFreeBgm();
    if (!bgm) {
        return 0;
    }
    if (!bgm->Standby(pt, no, cBgm::KIND_ONE_SHOT, 0xFFFFFFFF, 0, 0)) {
        return 0;
    }
    return 1;
}

int cSnd::BgmEvStart(eBgmPt pt, eBgmReqNo no, int wait) {
    cBgm *bgm = SearchBgm(pt, no);
    if (bgm) {
        if (bgm->m_Flag & cBgm::FLAG_STANDBY) {
            bgm->Signal();
        }
        return 1;
    }
    bgm = GetFreeBgm();
    if (!bgm) {
        return 0;
    }
    if (!bgm->Start(pt, no, cBgm::KIND_ONE_SHOT, 0xFFFFFFFF, 0, 0)) {
        return 0;
    }
    bgm->setWait(wait);
    return 1;
}

int cSnd::BgmEvIsReady(eBgmPt pt, eBgmReqNo no) {
    cBgm *bgm = SearchBgm(pt, no);
    if (bgm && !bgm->IsReady()) {
        return 0;
    }
    return 1;
}

void cSnd::BgmEvFadeOut(eBgmPt pt, eBgmReqNo no) {
    BgmEvFadeSet(pt, no, 0.0f, 15.0f, -1.0f);
}

void cSnd::BgmEvPause(eBgmPt pt, eBgmReqNo no) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if ((no == BGM_REQ_NONE || (bgm->GetBlk() == pt && bgm->m_BgmNo == no)) && bgm->m_Kind == cBgm::KIND_ONE_SHOT) {
            bgm->pause();
        }
    }
}

void cSnd::BgmEvReStart(eBgmPt pt, eBgmReqNo no, int wait) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if ((no == BGM_REQ_NONE || (bgm->GetBlk() == pt && bgm->m_BgmNo == no)) && bgm->m_Kind == cBgm::KIND_ONE_SHOT) {
            bgm->Signal();
            if (wait >= 0) {
                bgm->setWait(wait);
            }
        }
    }
}

void cSnd::BgmEvFadeSet(eBgmPt pt, eBgmReqNo no, f32 vol, f32 time, f32 outRate) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if (no == BGM_REQ_NONE || (bgm->GetBlk() == pt && bgm->m_BgmNo == no)) {
            if (outRate >= 0.0f) {
                bgm->setOutVol(bgm->getVol(0) * outRate, -1);
            }
            bgm->Fade(vol, time);
        }
    }
}

void cSnd::BgmEvAllSuspend(f32 time) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        bgm->m_Flag |= cBgm::FLAG_OFF_ALL;
        bgm->FadeOut(time);
    }
}

void cSnd::BgmEvAllSignal(f32 time) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if (bgm->m_Flag & cBgm::FLAG_OFF_ALL) {
            bgm->ClearFlag(cBgm::FLAG_OFF_ALL);
            if (!(bgm->m_Flag & cBgm::FLAG_HOLD) && bgm->m_Step != cBgm::STEP_FADE_OUT) {
                bgm->FadeIn(time);
            }
        }
    }
}

void cSnd::BgmFadeOutAll(f32 time, eBgmPt pt, eBgmReqNo except) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if (bgm->GetBlk() == pt && bgm->m_BgmNo != except) {
            if (bgm->isPause() == 1) {
                bgm->FadeOut(3.0f);
            } else {
                bgm->FadeOut(time);
            }
        }
    }
}

cBgm *cSnd::GetFreeBgm() {
    for (int i = 0; i < BGM_MAX; i++) {
        if (!GetBgm(i)->IsUse()) {
            GetBgm(i)->Init();
            return GetBgm(i);
        }
    }
    return 0;
}

cBgm *cSnd::SearchBgm(int blk, int no) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if (bgm->GetBlk() == blk && bgm->m_BgmNo == no) {
            return bgm;
        }
    }
    return 0;
}

void cSnd::MoveBgmHit() {
    m_OldBgmAttr = m_BgmAttr;
    m_SuspendFlag = m_SuspendFlag2;
    m_BgmAttr = m_BgmDefAttr;
    m_VolEnd[0] = m_DefVol;
    m_VolAdd[0] = m_DefVolAdd;
    if (!m_pBgmHead) {
        return;
    }
    if (compareHeadName(m_pBgmHead) != 0) {
        m_pBgmHead = 0;
        return;
    }
    if (m_pBgmHead->m_Version != 1.3f) {
        m_pBgmHead = 0;
        return;
    }
    if (Sys.m_Flag5e4[0] & cSys::MASK5E4_EVENT) {
        return;
    }
    cPlBase *pPl = Getplayer();
    if (!pPl) {
        return;
    }
    BGM_HIT *pHit = m_pBgmHead->m_Hit;
    int num = m_pBgmHead->m_HitNum;
    if (num == 0) {
        return;
    }
    int group = 0; /* the bits of those where the player is */
    int i;
    for (i = 0; i < num; pHit++, i++) {
        if (!pHit->HitCheck(*pPl->m_pPos, 1)) {
            if (pHit->isIn()) {
                pHit->m_State = BGM_HIT::STATE_LEAVE;
            } else {
                pHit->m_State = 0;
            }
        } else {
            if (pHit->isIn()) {
                pHit->m_State = BGM_HIT::STATE_IN;
            } else {
                pHit->m_State = BGM_HIT::STATE_IN | BGM_HIT::STATE_ENTER;
            }
            if (pHit->m_Kind == BGM_HIT::KIND_DISTANCE && pHit->m_Group) {
                group |= 1 << pHit->m_Group;
            }
        }
    }
    pHit = m_pBgmHead->m_Hit;
    for (i = 0; i < num; pHit++, i++) {
        switch (pHit->m_Kind) {
        case BGM_HIT::KIND_ATTR:
            if (!pHit->isOut()) {
                switch (pHit->m_BgmNo) {
                case BGM_HIT::ATTR_SET:
                    SetBgmAttr(1 << pHit->m_Blk, 0.0f);
                    break;
                case BGM_HIT::ATTR_ADD:
                    AddBgmAttr(1 << pHit->m_Blk);
                    break;
                case BGM_HIT::ATTR_CLEAR:
                    ClearBgmAttr(1 << pHit->m_Blk);
                    break;
                }
            }
            break;
        case BGM_HIT::KIND_DEF_ATTR:
            if (!pHit->isOut()) {
                switch (pHit->m_BgmNo) {
                case BGM_HIT::ATTR_SET:
                    SetBgmDefAttr(1 << pHit->m_Blk, 0.0f);
                    break;
                case BGM_HIT::ATTR_ADD:
                    AddBgmDefAttr(1 << pHit->m_Blk);
                    break;
                case BGM_HIT::ATTR_CLEAR:
                    ClearBgmDefAttr(1 << pHit->m_Blk);
                    break;
                }
                SetBgmAttr(m_BgmDefAttr, 0.0f);
            }
            break;
        case BGM_HIT::KIND_VOL:
            if (!pHit->isOut()) {
                SetVol(0, pHit->m_Vol, pHit->m_VolAdd);
            }
            break;
        case BGM_HIT::KIND_LEVEL:
            if (pHit->m_State & BGM_HIT::STATE_ENTER) {
                SetBgmLevel(pHit->m_Blk, (eBgmReqNo)pHit->m_BgmNo, pHit->m_Level, pHit->m_LevelTime);
            } else if (pHit->m_State & BGM_HIT::STATE_LEAVE) {
                SetBgmLevel(-1, BGM_REQ_ROOM, -1, 0.0f);
            }
            break;
        case BGM_HIT::KIND_START:
            if (pHit->m_State & BGM_HIT::STATE_ENTER) {
                cBgm *bgm = GetFreeBgm();
                if (bgm) {
                    bgm->Start(pHit->m_Blk, pHit->m_BgmNo, cBgm::KIND_EVENT, 0xFFFFFFFF, 0, 0);
                }
            }
            break;
        case BGM_HIT::KIND_HIT:
            if (pHit->m_State & BGM_HIT::STATE_ENTER) {
                BgmHitBeSet(pHit->m_On, pHit->m_Blk);
            }
            break;
        case BGM_HIT::KIND_DISTANCE: {
            cBgm *bgm = SearchBgm(pHit->m_Blk, pHit->m_BgmNo);
            if (pHit->isInOrEnter()) {
                int now = 0;
                if (!bgm) {
                    bgm = GetFreeBgm();
                    bgm->Start(pHit->m_Blk, pHit->m_BgmNo, cBgm::KIND_EVENT, 0xFFFFFFFF, 1, 0);
                    bgm->setOutVol(0.0f, -1);
                }
                if (pHit->m_State & BGM_HIT::STATE_ENTER) {
                    if (pHit->m_IsAlone) {
                        for (cBgm *p = m_pBgmTop; p; p = p->m_pNext) {
                            if (p != bgm) {
                                p->m_Flag |= cBgm::FLAG_OFF_AREA;
                                if (p->m_Step != cBgm::STEP_FADE_OUT) {
                                    p->FadeOut(pHit->m_FadeTime);
                                }
                            }
                        }
                    }
                    bgm->FadeIn(pHit->m_FadeTime);
                    now = 1;
                }
                f32 dist = 1000000.0f;
                cVec pos0;
                cVec pos1;
                cVec ear;
                int shape = pHit->m_Shape;
                if (shape == BGM_HIT::SHAPE_AREA) {
                    switch (pHit->m_Flag & cSceHitArea::KIND_MASK) {
                    case cSceHitArea::KIND_QUAD: {
                        shape = BGM_HIT::SHAPE_LINE;
                        f32 x = 0.0f;
                        f32 z = 0.0f;
                        for (int j = 0; j < 4; j++) {
                            x += pHit->m_Corner[j].x;
                            z += pHit->m_Corner[j].z;
                        }
                        pos0.set(x, pHit->m_Low, z, 1.0f);
                        pos1.set(x, pHit->m_High, z, 1.0f);
                        break;
                    }
                    case cSceHitArea::KIND_CIRCLE:
                        shape = BGM_HIT::SHAPE_LINE;
                        pos0.set(pHit->m_Center.x, pHit->m_Low, pHit->m_Center.z, 1.0f);
                        pos1.set(pHit->m_Center.x, pHit->m_High, pHit->m_Center.z, 1.0f);
                        break;
                    case cSceHitArea::KIND_SPHERE:
                        shape = BGM_HIT::SHAPE_POINT;
                        pos0.set(pHit->m_Center.x, pHit->m_Low, pHit->m_Center.z, 1.0f);
                        break;
                    }
                } else {
                    pos0.set(pHit->m_Pos0[0], pHit->m_Pos0[1], pHit->m_Pos0[2], 1.0f);
                    pos1.set(pHit->m_Pos1[0], pHit->m_Pos1[1], pHit->m_Pos1[2], 1.0f);
                }
                switch (pHit->m_Ear) {
                case BGM_HIT::EAR_CAMERA:
                    ear = CamWork()->m_Pos;
                    break;
                case BGM_HIT::EAR_PLAYER:
                    ear = *pPl->m_pPos;
                    break;
                }
                switch (shape) {
                case BGM_HIT::SHAPE_LINE:
                    dist = GetDistCalcPointSegment(pos0, pos1, ear, 0);
                    break;
                case BGM_HIT::SHAPE_POINT:
                    pos0 = pos0 - ear;
                    dist = fpuSqrt(pos0.magnitudeSq());
                    break;
                }
                f32 vol = 1.0f - dist / pHit->m_Radius + pHit->m_AddVol;
                if (vol <= 0.0f) {
                    vol = 0.01f;
                }
                if (vol > 1.0f) {
                    vol = 1.0f;
                }
                bgm->setMasterVol(vol, now);
            } else if (pHit->m_State & BGM_HIT::STATE_LEAVE) {
                int bit = 1 << pHit->m_Group;
                if (group & bit) {
                    break;
                }
                if (pHit->m_IsAlone) {
                    for (cBgm *p = m_pBgmTop; p; p = p->m_pNext) {
                        if (p != bgm && (p->m_Flag & cBgm::FLAG_OFF_AREA)) {
                            p->ClearFlag(cBgm::FLAG_OFF_AREA);
                            if (!(p->m_Flag & cBgm::FLAG_HOLD) && p->m_Step != cBgm::STEP_FADE_OUT) {
                                p->FadeIn(pHit->m_FadeTime);
                            }
                        }
                    }
                }
                if (bgm) {
                    bgm->clearFlag(cBgm::FLAG_LEVEL_SET);
                    bgm->FadeOut(pHit->m_FadeTime);
                }
            }
            break;
        }
        case BGM_HIT::KIND_SUSPEND:
            if (!pHit->isOut()) {
                if (pHit->m_On == true) {
                    bitOnTop(&m_SuspendFlag, pHit->m_Blk);
                } else {
                    bitOffTop(&m_SuspendFlag, pHit->m_Blk);
                }
            }
            break;
        }
    }
}

void cSnd::BgmHitBeSet(bool on, u16 no) {
    if (!m_pBgmHead || compareHeadName(m_pBgmHead) != 0 || m_pBgmHead->m_Version != 1.3f) {
        return;
    }
    if (m_pBgmHead->m_HitNum == 0) {
        return;
    }
    BGM_HIT *pHit = m_pBgmHead->m_Hit;
    for (u32 i = 0; i < m_pBgmHead->m_HitNum; i++, pHit++) {
        if (pHit->m_No == no) {
            if (on == true) {
                pHit->m_Flag |= cSceHitArea::FLAG_ENABLE;
            } else {
                pHit->m_Flag &= ~cSceHitArea::FLAG_ENABLE;
            }
        }
    }
}

f32 cSnd::GetBgmVolAdd() {
    if (m_pBgmHead && compareHeadName(m_pBgmHead) == 0 && m_pBgmHead->m_Version == 1.3f) {
        return m_pBgmHead->m_VolAdd;
    }
    return 0.018f;
}

void cSnd::SetBgmLevel(int blk, eBgmReqNo no, int level, f32 time) {
    m_LevelBlk = blk;
    m_LevelNo = no;
    m_Level = level;
    m_LevelTime = time;
}

cBgmData *cSnd::GetBgmData(int no) {
    return &m_pBgmData[no];
}

cBgm *cSnd::GetBgm(int no) {
    return &m_pBgm[no];
}

cSndTransferList SndTransferList;

cSndTransferList::cSndTransferList() : m_pNow(0), m_LastId(1) {
}

/* works on m_pNow; when that is done, on the next one that waits. 1: something is still on its way */
inline int cSndTransferList::moveNow() {
    m_pNow->move();
    if (m_pNow->isUse()) {
        return 1;
    }
    for (int i = 1; i < TRANSFER_MAX; i++) {
        m_pNow++;
        if (m_pNow >= &m_Transfer[TRANSFER_MAX]) {
            m_pNow = m_Transfer;
        }
        if (m_pNow->isUse() == 1) {
            return moveNow();
        }
    }
    m_pNow = 0;
    return 0;
}

void cSndTransferList::Move() {
    if (!m_pNow) {
        return;
    }
    moveNow();
}

int cSndTransferList::IsEnd(int id) {
    if (id == 0) {
        return 1;
    }
    if (!m_pNow) {
        return 1;
    }
    if (m_pNow->m_Id == id) {
        return 0;
    }
    cSndTransfer *transfer = m_Transfer;
    for (int i = 0; i < TRANSFER_MAX; i++, transfer++) {
        if (transfer->isUse() && transfer->m_Id == id) {
            return 0;
        }
    }
    return 1;
}

int cSndTransferList::Send(int mode, u8 *pSrc, u32 dst, u32 size) {
    cSndTransfer *transfer = GetFree();
    if (!transfer) {
        return 0;
    }
    int id = GetNewId();
    transfer->start(mode, pSrc, dst, size, id);
    if (!m_pNow) {
        m_pNow = transfer;
    }
    return id;
}

int cSndTransferList::SendIop(u8 *pSrc, u32 dst, u32 size) {
    return Send(cSndTransfer::MODE_IOP, pSrc, dst, size);
}

int cSndTransferList::SendIop(u8 *pSrc, void **ppIop, u32 size) {
    *ppIop = 0;
    void *iop = sceSifAllocIopHeap(size);
    if (iop) {
        int id = SendIop(pSrc, (u32)iop, size);
        if (id) {
            *ppIop = iop;
            return id;
        }
        sceSifFreeIopHeap(iop);
    }
    return 0;
}

int cSndTransferList::SendSpu(u8 *pSrc, u32 dst, u32 size) {
    return Send(cSndTransfer::MODE_SPU, pSrc, dst, size);
}

cSndTransfer *cSndTransferList::GetFree() {
    cSndTransfer *transfer = m_Transfer;
    if (m_pNow) {
        transfer = m_pNow;
        for (int i = 1; i < TRANSFER_MAX; i++) {
            transfer++;
            if (transfer >= &m_Transfer[TRANSFER_MAX]) {
                transfer = m_Transfer;
            }
            if (!transfer->isUse()) {
                break;
            }
        }
    }
    return transfer;
}

int cSndTransferList::GetNewId() {
    m_LastId++;
    if (m_LastId == 0) {
        m_LastId = 1;
    }
    return m_LastId;
}
