#include <new>
#include "adxf.h"
#include "adxt.h"
#include "bit.h"
#include "cBgm.h"
#include "cBgmData.h"
#include "cPlBase.h"
#include "cSe.h"
#include "cSeData.h"
#include "cSescr.h"
#include "cSnd.h"
#include "cSpuHeap.h"
#include "cSubScr.h"
#include "cTaskManager.h"
#include "include_asm.h"
#include "libgraph.h"
#include "libvu0.h"
#include "objId.h"
#include "pad.h"
#include "sde_iss.h"
#include "sde_system.h"
#include "stageData.h"
#include "stdio.h"
#include "string.h"
#include "Sys.h"

/* a line of effects: one for each half of the sound processor */
struct SND_EFX {
    s16 m_Type;     /* 0x0 */
    u16 m_Flag;     /* 0x2 */
    s16 m_DepthL;   /* 0x4 */
    s16 m_DepthR;   /* 0x6 */
    s16 m_Delay;    /* 0x8 */
    s16 m_FeedBack; /* 0xA */
};
extern const SND_EFX SndEfxTbl[][SDE_SYSTEM_WORK::CORE_MAX];

/* the ends of their memory */
extern const int SndEfxEnd[SDE_SYSTEM_WORK::CORE_MAX];

cSnd Snd;
static cSeData SndSeData[cSnd::SE_DATA_MAX];
static cBgmData SndBgmData[cSnd::BGM_DATA_MAX];
static cSe SndSe[cSnd::SE_MAX];
static cBgm SndBgm[cSnd::BGM_MAX];

extern "C" {
int func_002BE240(classPAD_WORK *pWork, const char *name, int argLen, const char *arg);
int func_003A11F8();
void func_00325DD8();
void func_002D2E38(void *p);
void func_0032D250();
void func_00324AC8();
void ADXM_ShutdownThrd();
void func_002D22F0(cSnd *pSnd);
void func_002CB200(cSnd *pSnd);
int func_002C0A98(SE_AREA *pArea, cVec *pPos, int a);
extern u8 D_00603A40[];
}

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
static int SeIdRow0[] = { 0x201, 0x228, SE_ID_END };
static int SeIdRow1[] = { 0x202, 0x229, SE_ID_END };
static int SeIdRow2[] = { 0x214, 0x215, SE_ID_END };
static int SeIdRow3[] = { 0x216, 0x24B, SE_ID_END };
static int SeIdRow4[] = { 0x248, 0x24C, SE_ID_END };
static int SeIdRow5[] = { 0x278, 0x279, SE_ID_END };
static int SeIdRow6[] = { 0x21E, 0x22F, SE_ID_END };
static int SeIdRow7[] = { 0x220, 0x221, 0x222, SE_ID_END };
static int SeIdRow8[] = { 0x250, 0x251, SE_ID_END };
static int SeIdRow9[] = { 0x265, 0x254, 0x266, SE_ID_END };
static int SeIdRow10[] = { 0x270, 0x271, 0x272, 0x273, SE_ID_END };
static int SeIdRow11[] = { 0x275, 0x276, SE_ID_END };
static int SeIdRow12[] = { 0x2A2, 0x2A3, 0x2A4, 0x2A5, 0x2A6, 0x2A9, SE_ID_END };
static int SeIdRow13[] = { 0x2A7, 0x2A8, 0x2AB, SE_ID_END };
static int SeIdRow14[] = { 0x26A, 0x26B, 0x26C, SE_ID_END };
static int *SeIdTbl[SE_ID_ROW_MAX] = {
    SeIdRow0, SeIdRow1, SeIdRow2, SeIdRow3, SeIdRow4,
    SeIdRow5, SeIdRow6, SeIdRow7, SeIdRow8, SeIdRow9,
    SeIdRow10, SeIdRow11, SeIdRow12, SeIdRow13, SeIdRow14,
};

cSnd::cSnd()
    : m_pBgmTop(0), m_pSeTop(0), m_pSe(SndSe), m_pBgm(SndBgm), m_pSeData(SndSeData), m_pBgmData(SndBgmData) {
}

void cSnd::Init() {
    LoadModule();
    InitDriver();
    InitWork();
}

void cSnd::LoadModule() {
    while (func_002BE240(&g_ps2, "cdrom0:\\MODULES\\LIBSD.IRX;1", 0, 0) < 0) {
    }
    while (func_002BE240(&g_ps2, "cdrom0:\\MODULES\\SDRDRV.IRX;1", 0, 0) < 0) {
    }
    while (func_002BE240(&g_ps2, "cdrom0:\\MODULES\\SDHD.IRX;1", 0, 0) < 0) {
    }
    while (func_002BE240(&g_ps2, "cdrom0:\\MODULES\\SNDDRV.IRX;1", 7, "dmach=0") < 0) {
    }
    SdeSystemInit();
    func_003A11F8();
    while (func_002BE240(&g_ps2, "cdrom0:\\MODULES\\CRI_ADXI.IRX;1", 0x13, "sdinit=0") < 0) {
    }
}

INCLUDE_ASM(InitDriver__4cSnd);

void cSnd::InitWork() {
    m_pSe = SndSe;
    m_pBgm = SndBgm;
    m_pSeData = SndSeData;
    m_pBgmData = SndBgmData;
    field_0x044 = 0;
    field_0x05c = 0x80000000;
    field_0x058 = 0x80000000;
    m_BgmAttr = 0x80000000;
    field_0x12c = 0;
    field_0x128 = -2;
    m_ListenerPos[0] = m_ListenerPos[1] = m_ListenerPos[2] = 0.0f;
    m_ListenerPos[3] = 1.0f;
    sceVu0UnitMatrix(m_ListenerMtx);
    m_ListenerKind = 0;
    for (int i = 0; i < LOG_MAX; i++) {
        SE_LOG *p = &m_SeLog[i];
        p->m_No = -1;
        p->m_Blk = -1;
        p->m_pObj = 0;
    }
    m_SeLogNo = 0;
    SpuHeapInit();
    InitAdx();
    m_EfxNo = -1;
    SetEfx(0);
}

void cSnd::End() {
    for (cSe *p = m_pSeTop; p; p = p->m_pNext) {
        p->Stop();
    }
    for (cBgm *p = m_pBgmTop; p; p = p->m_pNext) {
        p->Stop();
    }
    m_SuspendFlag = 0;
    m_SuspendFlag2 = 0;
    field_0x030 = 0;
    field_0x0a8 = 0;
    ClearRoomData();
    SdeIssStop(0, 0);
    while (SdeIssIsUse() == 1) {
        MoveDriver();
        sceGsSyncV(0);
    }
    InitData();
    SpuHeapRoom.Release();
    SpuHeapHigh.Release();
    SpuHeap.Release();
    func_0032D250();
    func_00324AC8();
    ADXM_ShutdownThrd();
}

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

void cSnd::SetEfx(int no) {
    if (m_EfxNo == no) {
        return;
    }
    for (int i = 0; i < SDE_SYSTEM_WORK::CORE_MAX; i++) {
        SDE_EFX efx;
        const SND_EFX *p = &SndEfxTbl[no][i];
        efx.m_Type = p->m_Type;
        efx.m_Flag = p->m_Flag;
        efx.m_DepthL = p->m_DepthL;
        efx.m_DepthR = p->m_DepthR;
        efx.m_Delay = p->m_Delay;
        efx.m_FeedBack = p->m_FeedBack;
        efx.m_EndAdrs = SndEfxEnd[i];
        if (SdeEfxSet(i, &efx) == -1) {
            return;
        }
    }
    m_EfxNo = no;
}

void cSnd::MoveDriver() {
    MoveVol();
    BgmControl();
    func_00325DD8();
    MoveSe();
    SdeSystemMain();
    SdeSystemSend();
    MoveData();
    func_002D2E38(D_00603A40);
    for (u32 i = 0; i < STOP_MAX; i++) {
        if (m_StopId[i]) {
            SeFadeOut((eSndId)m_StopId[i], 5);
            m_StopId[i] = 0;
        }
    }
}

void cSnd::Move() {
    MoveListener();
    func_002D22F0(this);
    MoveSescr();
    func_002CB200(this);
}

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

void cSnd::EndRoom() {
    m_SuspendFlag2 &= ~SUSPEND_FADE_OUT;
    m_SuspendFlag &= ~SUSPEND_FADE_OUT;
    GetSeData(2)->Release();
    EmDataRelease();
    SpuHeapRoom.Release();
    SpuHeapHigh.Release();
    for (cBgm *p = m_pBgmTop; p; p = p->m_pNext) {
        if (!(p->m_Flag & cBgm::FLAG_STOP)) {
            if (p->m_Flag & cBgm::FLAG_HOLD) {
                p->ClearFlag(cBgm::FLAG_HOLD);
                p->FadeIn(30.0f);
            }
        } else {
            p->Stop();
        }
    }
    field_0x0a4 = 0;
}

void cSnd::FadeOutRoom() {
    m_SuspendFlag2 |= SUSPEND_FADE_OUT;
    m_SuspendFlag |= SUSPEND_FADE_OUT;
    m_SuspendFlag2 &= ~0x200000;
    m_SuspendFlag &= ~0x200000;
    m_SuspendFlag2 &= ~SUSPEND_DIE;
    m_SuspendFlag &= ~SUSPEND_DIE;
    m_SuspendFlag2 &= ~0x80000;
    m_SuspendFlag &= ~0x80000;
    for (s16 i = 0; i < SE_DATA_MAX; i++) {
        SeFadeOutBlk(i, 10);
    }
    for (cSe *p = m_pSeTop; p; p = p->m_pNext) {
        if (p->m_Flag & cSe::FLAG_PLAY) {
            continue;
        }
        p->Stop();
    }
    for (cBgm *p = m_pBgmTop; p; p = p->m_pNext) {
        if (p->GetUser(3) || p->GetUser(5) || (p->m_Flag & 0x10000)) {
            p->FadeOut(20.0f);
            p->m_Flag |= cBgm::FLAG_STOP;
        } else {
            p->Suspend(20.0f, cBgm::FLAG_SUSPEND_1);
        }
    }
    field_0x128 = -2;
    ClearRoomData();
}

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

INCLUDE_ASM(InitStage__4cSnd);

INCLUDE_ASM(InitRoom__4cSnd);

int cSnd::CheckSeArea(f32 *pos) {
    if (!m_pSeHead) {
        return 0;
    }
    if (m_pSeHead->m_Version != 1.1f) {
        m_pSeHead = 0;
        return 0;
    }
    int out = m_pSeHead->m_AreaOut != 0;
    if (m_pSeHead->m_AreaNum == 0) {
        return out;
    }
    cVec v(pos[0], pos[1], pos[2]);
    SE_AREA *p = m_pSeHead->m_Area + m_pSeHead->m_AreaNum - 1;
    for (int i = 0; i < m_pSeHead->m_AreaNum; i++, p--) {
        if (!p->m_Off && func_002C0A98(p, &v, 1)) {
            return p->m_In != 0;
        }
    }
    return out;
}

void cSnd::MoveVol() {
    if (Sys.m_Flag5e4[0] & 0x8000000) {
        SetVol(1, 0.0f, 0.1f);
        SetVol(2, 0.45f, 0.1f);
        if (getSubScr()->isFirst()) {
            SetVol(VOL_BGM, 0.45f, 0.1f);
        } else {
            SetVol(VOL_BGM, 1.0f, 0.1f);
        }
    } else {
        SetVol(1, 1.0f, 0.1f);
        SetVol(2, 1.0f, 0.1f);
        SetVol(VOL_BGM, 1.0f, 0.1f);
    }
    for (int i = 0; i < VOL_NUM; i++) {
        if (m_Vol[i] != m_VolEnd[i]) {
            if (m_Vol[i] > m_VolEnd[i]) {
                m_Vol[i] -= m_VolAdd[i];
                if (m_Vol[i] < m_VolEnd[i]) {
                    m_Vol[i] = m_VolEnd[i];
                }
            } else {
                m_Vol[i] += m_VolAdd[i];
                if (m_Vol[i] > m_VolEnd[i]) {
                    m_Vol[i] = m_VolEnd[i];
                }
            }
        }
    }
}

void cSnd::ClearRoomData() {
    m_pBgmHead = 0;
    m_pSeHead = 0;
    m_pSescrData = 0;
}

void cSnd::SetSescr(u32 *data) {
    bitOff(Sys.m_Flag5e4[0], 11);
    m_pSescrTop = 0;
    if (!data) {
        return;
    }
    SESCR_HEAD *pHead = (SESCR_HEAD *)data;
    cSescr *p = (cSescr *)((u8 *)data + pHead->m_Ofs);
    if (pHead->m_Version == 0.0f) {
        return;
    }
    if (pHead->m_Version == 1.1f && pHead->m_Num == 0) {
        return;
    }
    do {
        cSescr *next = p->m_pNext;
        p->m_pNext = 0;
        cSescr *top = m_pSescrTop;
        m_pSescrTop = p;
        p->m_pNext = top;
        p->field_0x12 = 0;
        p->field_0x13 = 0;
        p->field_0x14 = 0;
        if (!next) {
            break;
        }
        p = p->GetNext();
    } while (p);
}

void cSnd::MoveSescr() {
    if (Sys.m_Flag58c[0] & 0x80000000) {
        return;
    }
    if (!m_pSescrData || !m_pSescrTop || !Getplayer()) {
        return;
    }
    cSescr *p = m_pSescrTop;
    do {
        p->Move();
        p = p->m_pNext;
    } while (p);
}

int cSnd::IsSescrStop() {
    if (bitCk(Sys.m_Flag5e4, 11) || bitCk(Sys.m_Flag5e4, 29) || flagTest(Sys.m_Flag5e4[0], 7)) {
        return 1;
    }
    if (flagTest(Sys.m_Flag584, 3)) {
        return 1;
    }
    return bitCk(Sys.m_Flag58c, 24);
}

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
        for (int *p = SeIdTbl[i]; *p != SE_ID_END; p++) {
            if (id == *p) {
                return *SeIdTbl[i];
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

inline void cSnd::SE_LOG::Clear() {
    m_pObj = 0;
    m_No = -1;
    m_Blk = -1;
}

inline cSeData *cSnd::GetSeData(int no) {
    return &m_pSeData[no];
}

inline cSe *cSnd::GetSe(int no) {
    return &m_pSe[no];
}
