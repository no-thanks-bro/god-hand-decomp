#include <new>
#include "bit.h"
#include "cBgm.h"
#include "cBgmData.h"
#include "cPlBase.h"
#include "cSe.h"
#include "cSeData.h"
#include "cSnd.h"
#include "cTaskManager.h"
#include "include_asm.h"
#include "objId.h"
#include "sde_iss.h"
#include "sde_system.h"
#include "string.h"
#include "Sys.h"

/* the blocks of cSnd for the enemies */
static const int EmDataNo[] = { 1, 7, 8, 9, 10, 11, 12, 13, 16, 17, 18, 19 };
enum {
    EM_DATA_MAX = sizeof(EmDataNo) / sizeof(EmDataNo[0])
};

/* enemies that have the sounds of the first one in their row */
enum {
    SE_ID_END = 0x2FF,
    SE_ID_ROW_MAX = 15
};
extern int *D_003C30C0[SE_ID_ROW_MAX];

INCLUDE_ASM(__4cSnd);

void cSnd::Init() {
    LoadModule();
    InitDriver();
    InitWork();
}

INCLUDE_ASM(LoadModule__4cSnd);

INCLUDE_ASM(InitDriver__4cSnd);

INCLUDE_ASM(InitWork__4cSnd);

INCLUDE_ASM(End__4cSnd);

void cSnd::InitData() {
    int i;
    m_pSeTop = 0;
    for (i = 0; i < SE_MAX; i++) {
        GetSe(i)->Init();
    }
    for (i = 0; i < SE_DATA_MAX; i++) {
        GetSeData(i)->Release();
    }
    m_pBgmTop = 0;
    for (i = 0; i < BGM_MAX; i++) {
        GetBgm(i)->Init();
    }
    for (i = 0; i < BGM_DATA_MAX; i++) {
        GetBgmData(i)->Release();
    }
}

INCLUDE_ASM(InitAdx__4cSnd);

INCLUDE_ASM(SetEfx__4cSndi);

INCLUDE_ASM(MoveDriver__4cSnd);

INCLUDE_ASM(Move__4cSnd);

void cSnd::MoveData() {
    int i;
    for (i = 0; i < SE_DATA_MAX; i++) {
        GetSeData(i)->Move();
    }
    for (i = 0; i < BGM_DATA_MAX; i++) {
        GetBgmData(i)->Move();
    }
}

void cSnd::MoveSe() {
    cSe *p;
    m_SuspendFlag2 &= ~SUSPEND_SE;
    m_SuspendFlag &= ~SUSPEND_SE;
    for (p = m_pSeTop; p; p = p->m_pNext) {
        p->Move();
    }
    if (m_SuspendFlag & SUSPEND_SE) {
        for (p = m_pSeTop; p; p = p->m_pNext) {
            if (flagTest(p->m_Flag, cSe::BIT_REQUEST)) {
                p->Stop();
            }
        }
    }
}

INCLUDE_ASM(func_002CA690);

void cSnd::SeFadeOutScene() {
    for (cSe *p = m_pSeTop; p; p = p->m_pNext) {
        if (flagTest(p->m_Flag, cSe::BIT_SCENE)) {
            SeFadeOut((eSndId)p->m_Id, 10);
        }
    }
}

void cSnd::DieDemoStart() {
    for (cBgm *p = m_pBgmTop; p; p = p->m_pNext) {
        p->m_Flag |= 0x10000;
        p->FadeOut(180.0f);
    }
    m_SuspendFlag2 |= SUSPEND_DIE;
    m_SuspendFlag |= SUSPEND_DIE;
}

void cSnd::LoadCommon() {
    GetSeData(0)->Release();
    SeFileLoad(0, "core");
    while (!SeDataLoadCk(0)) {
        taskSleep(1);
    }
    GetSeData(3)->Release();
    SeFileLoad(3, "pl00");
    while (!SeDataLoadCk(3)) {
        taskSleep(1);
    }
    GetBgmData(0)->Release();
    GetBgmData(0)->Load(0, 0);
    if (GetBgmData(0)->IsFree() == 1) {
        return;
    }
    while (!GetBgmData(0)->IsReady()) {
        taskSleep(1);
    }
}

void cSnd::StartRoom() {
    SetBgmState(BGM_STATE_0);
    m_SuspendFlag2 &= ~SUSPEND_START;
    m_SuspendFlag &= ~SUSPEND_START;
}

INCLUDE_ASM(EndRoom__4cSnd);

INCLUDE_ASM(FadeOutRoom__4cSnd);

int cSnd::IsRoomSilent() {
    int silent = m_pSeTop == 0;
    for (cBgm *p = m_pBgmTop; p; p = p->m_pNext) {
        if (p->isOpen() && !p->isPause()) {
            if (p->m_Flag & cBgm::FLAG_STOP) {
                if (!(p->m_Flag & cBgm::FLAG_SUSPEND)) {
                    silent = 0;
                }
            }
        }
    }
    return silent;
}

INCLUDE_ASM(func_002CABE0);

INCLUDE_ASM(InitRoom__4cSnd);

INCLUDE_ASM(CheckSeArea__4cSndPf);

INCLUDE_ASM(MoveVol__4cSnd);

void cSnd::ClearRoomData() {
    m_pBgmHead = 0;
    m_pSeHead = 0;
    m_pSescrData = 0;
}

INCLUDE_ASM(SetSescr__4cSndPUi);

INCLUDE_ASM(MoveSescr__4cSnd);

INCLUDE_ASM(IsSescrStop__4cSnd);

INCLUDE_ASM(func_002CB200);

void cSnd::EmDataRelease() {
    for (u32 i = 0; i < EM_DATA_MAX; i++) {
        SeDataDelete(EmDataNo[i]);
        GetSeData(EmDataNo[i])->Release();
    }
}

INCLUDE_ASM(SeDataLoad__4cSnd6eObjId);

void cSnd::SeDataRelease(int no) {
    int id = GetSeData(no)->m_Id;
    if (id >= 0x200 && id < 0x300) {
        SeDataDelete(no);
    } else {
        SeDataDelete(no);
    }
}

int cSnd::GetSeId(int id) {
    for (int i = 0; i < SE_ID_ROW_MAX; i++) {
        for (int *p = D_003C30C0[i]; *p != SE_ID_END; p++) {
            if (id == *p) {
                return *D_003C30C0[i];
            }
        }
    }
    return id;
}

INCLUDE_ASM(EmSeCheck__4cSnd6eObjId);

INCLUDE_ASM(GetEmDataNo__4cSndi);

int cSnd::GetFreeEmDataNo() {
    for (u32 i = 0; i < EM_DATA_MAX; i++) {
        if (GetSeData(EmDataNo[i])->m_Id == cSeData::ID_NONE) {
            return EmDataNo[i];
        }
    }
    return -1;
}

int cSnd::SeFileLoad(int no, char *name) {
    char *ext = strchr(name, '.');
    if (ext) {
        *ext = 0;
    }
    return GetSeData(no)->Load(no, name);
}

int cSnd::SeFileLoad(int no, int id) {
    return GetSeData(no)->Load(no, id);
}

int cSnd::SeDataLoad(u32 *data) {
    int no = SearchDataNo(data);
    if (no != -1) {
        return no;
    }
    no = GetFreeDataNo();
    if (no != -1 && !GetSeData(no)->Set(no, data, cSeData::ID_FILE)) {
        return -1;
    }
    return no;
}

INCLUDE_ASM(SeDataLoadCk__4cSndi);

void cSnd::SeDataDelete(int no) {
    SeStopBlk(no, 1);
    GetSeData(no)->SetRelease();
}

INCLUDE_ASM(SeDataReleaseCk__4cSndi);

int cSnd::SeCall(eSeBlk blk, s16 no, s16 a, s16 b, u32 c, int d) {
    if (!GetSeData(blk)->IsAlive()) {
        return 0;
    }
    cSe *p = GetFreeSe();
    if (!p) {
        return 0;
    }
    return p->Call(blk, no, a, b, c, d);
}

INCLUDE_ASM(SeCall__4cSnd6eSeBlksPfUii);

INCLUDE_ASM(SeCall__4cSnd6eSeBlksR4cObjP4cObjP6cPartsUii);

void cSnd::SeStop(eSndId id) {
    if (id == 0) {
        return;
    }
    SdeIssStop(id, 5);
    for (u32 i = 0; i < STOP_MAX; i++) {
        if (m_StopId[i] == 0) {
            m_StopId[i] = id;
            break;
        }
    }
}

int cSnd::SeFadeOut(eSndId id, s16 a) {
    if (id == 0) {
        return -1;
    }
    return SdeIssStop(id, a);
}

INCLUDE_ASM(SeFadeOutBlk__4cSndss);

int cSnd::SeEndCk(eSndId id) {
    return SearchSe(id) == 0;
}

int cSnd::CheckSeLog(s16 blk, s16 no, cObj *pObj, s16 min, s16 max, int num) {
    int n = m_SeLogNo;
    for (int i = 0; i < LOG_MAX; i++, n--) {
        if (n < 0) {
            n += LOG_MAX;
        }
        if (pObj && pObj != m_SeLog[n].m_pObj) {
            continue;
        }
        if (blk != m_SeLog[n].m_Blk) {
            continue;
        }
        if (no == m_SeLog[n].m_No) {
            return 1;
        }
        if (m_SeLog[n].m_No >= min && m_SeLog[n].m_No <= max) {
            if (--num == -1) {
                break;
            }
        }
    }
    return 0;
}

void cSnd::AddSeLog(s16 blk, s16 no, cObj *pObj) {
    m_SeLogNo = (m_SeLogNo + 1) % LOG_MAX;
    m_SeLog[m_SeLogNo].m_Blk = blk;
    m_SeLog[m_SeLogNo].m_No = no;
    m_SeLog[m_SeLogNo].m_pObj = pObj;
}

void cSnd::SeReleaseObj(cObj *pObj) {
    for (cSe *p = m_pSeTop; p; p = p->m_pNext) {
        p->ReleaseObj(pObj);
    }
}

void cSnd::SeStopBlk(int blk, int keep) {
    for (cSe *p = m_pSeTop; p; p = p->m_pNext) {
        p->StopBlk(blk, keep);
    }
}

cSe *cSnd::GetFreeSe() {
    for (int i = 0; i < SE_MAX; i++) {
        if (!GetSe(i)->IsUse()) {
            GetSe(i)->Init();
            return GetSe(i);
        }
    }
    return 0;
}

cSe *cSnd::SearchSe(eSndId id) {
    for (cSe *p = m_pSeTop; p; p = p->m_pNext) {
        if (p->m_Id == id) {
            return p;
        }
    }
    return 0;
}

INCLUDE_ASM(SearchSe__4cSndP3cSessii);

int cSnd::GetFreeDataNo() {
    for (int i = SE_DATA_FREE; i < SE_DATA_MAX; i++) {
        if (m_pSeData[i].IsFree() == 1) {
            return i;
        }
    }
    return -1;
}

INCLUDE_ASM(SearchDataNo__4cSndPUi);

INCLUDE_ASM(MoveListener__4cSnd);

INCLUDE_ASM(func_002CC3B8);

void cSnd::SE_LOG::Clear() {
    m_pObj = 0;
    m_No = -1;
    m_Blk = -1;
}

cSeData *cSnd::GetSeData(int no) {
    return &m_pSeData[no];
}

cSe *cSnd::GetSe(int no) {
    return &m_pSe[no];
}

INCLUDE_ASM(func_002CC4E0);
