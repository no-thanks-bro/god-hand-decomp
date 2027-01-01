#include <new>
#include "adxf.h"
#include "adxt.h"
#include "aixp.h"
#include "bit.h"
#include "cBgm.h"
#include "cBgmData.h"
#include "cCamera.h"
#include "cPlBase.h"
#include "cSe.h"
#include "cSeData.h"
#include "cSescr.h"
#include "cSnd.h"
#include "cSndTransfer.h"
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
#include "sif.h"
#include "stageData.h"
#include "stdio.h"
#include "string.h"
#include "Sys.h"

inline void cSnd::SetSeHead() {
    m_pSeHead = (SE_HEAD *)SearchData(Sys.m_pRoomData, "SEH", 0);
}

inline void cSnd::SetBgmHead() {
    m_pBgmHead = (BGM_HEAD *)SearchData(Sys.m_pRoomData, "BMH", 0);
}

/* a line of effects: one for each half of the sound processor */
struct SND_EFX {
    s16 m_Type;     /* 0x0 */
    u16 m_Flag;     /* 0x2 */
    s16 m_DepthL;   /* 0x4 */
    s16 m_DepthR;   /* 0x6 */
    s16 m_Delay;    /* 0x8 */
    s16 m_FeedBack; /* 0xA */
};
extern const SND_EFX SndEfxTbl[][SDE_SYSTEM_WORK::CORE_MAX] = {
    { { 3, 0, 20, 20, 0, 0 }, { 0, 0, 0, 0, 0, 0 } },
    { { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 } },
    { { 1, 0, 45, 45, 0, 0 }, { 1, 0, 45, 45, 0, 0 } },
    { { 4, 0, 25, 25, 0, 0 }, { 4, 0, 25, 25, 0, 0 } }
};

/* the ends of their memory */
static const int SndEfxEnd[SDE_SYSTEM_WORK::CORE_MAX] = { 0x1FFFFF, 0x1DFFFF };

cSnd Snd;
static cSeData SndSeData[cSnd::SE_DATA_MAX];
static cBgmData SndBgmData[cSnd::BGM_DATA_MAX];
static cSe SndSe[cSnd::SE_MAX];
static cBgm SndBgm[cSnd::BGM_MAX];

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
    SeIdRow10, SeIdRow11, SeIdRow12, SeIdRow13, SeIdRow14
};

/* the list of the files on the disc */
enum {
    FCACHE_DIR_MAX = 40,
    FCACHE_FILE_MAX = 32, /* in one directory */
    FCACHE_SIZE = FCACHE_DIR_MAX * (FCACHE_FILE_MAX + 9)
};
static u8 SndFcache[FCACHE_SIZE] __attribute__((aligned(128)));

cSnd::cSnd()
    : m_pBgmTop(0), m_pSeTop(0), m_pSe(SndSe), m_pBgm(SndBgm), m_pSeData(SndSeData), m_pBgmData(SndBgmData) {
}

void cSnd::Init() {
    LoadModule();
    InitDriver();
    InitWork();
}

void cSnd::LoadModule() {
    while (g_ps2.loadModule("cdrom0:\\MODULES\\LIBSD.IRX;1", 0, 0) < 0) {
    }
    while (g_ps2.loadModule("cdrom0:\\MODULES\\SDRDRV.IRX;1", 0, 0) < 0) {
    }
    while (g_ps2.loadModule("cdrom0:\\MODULES\\SDHD.IRX;1", 0, 0) < 0) {
    }
    while (g_ps2.loadModule("cdrom0:\\MODULES\\SNDDRV.IRX;1", 7, "dmach=0") < 0) {
    }
    SdeSystemInit();
    sceSdRemoteInit();
    while (g_ps2.loadModule("cdrom0:\\MODULES\\CRI_ADXI.IRX;1", 0x13, "sdinit=0\0spucore=1") < 0) {
    }
}

void cSnd::InitDriver() {
    SDE_SYSTEM_VOL vol;
    SdeSystemOutModeSet(1);
    vol.m_MasterBgm = 127;
    vol.m_MasterSe = 127;
    vol.m_AdjIssBgm = 0;
    vol.m_AdjIssSe = 90;
    vol.m_AdjStrBgm = 90;
    vol.m_AdjStrSe = 127;
    vol.m_AdjSsqBgm = 127;
    vol.m_AdjSsqSe = 127;
    SdeSystemVolSet(&vol);
    SdePlayVolReset(7);
    m_OutVol[0] = vol.m_MasterBgm;
    m_OutVol[1] = vol.m_MasterSe;
    m_OutVol[2] = vol.m_MasterBgm;
    m_OutVol2[0] = vol.m_AdjStrBgm;
    m_OutVol2[1] = vol.m_AdjStrSe;
    m_OutVol2[2] = vol.m_AdjStrBgm;
    SdeSystemMain();
    SdeSystemSend();
}

void cSnd::InitWork() {
    m_pSe = SndSe;
    m_pBgm = SndBgm;
    m_pSeData = SndSeData;
    m_pBgmData = SndBgmData;
    field_0x044 = 0;
    field_0x05c = 0x80000000;
    m_BgmDefAttr = 0x80000000;
    m_BgmAttr = 0x80000000;
    field_0x12c = 0;
    m_RoomBgmNo = -2;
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
    m_pBgmTbl = 0;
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
    AIXP_Finish();
    ADXT_Finish();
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

void cSnd::InitAdx() {
    ADXPS2_SetOutputDebugLevel(2);
    printf("Setup HOST file system.\n");
    ADX_HOST_PRM host;
    memset(&host, 0, sizeof(host));
    host.m_pRootDir = "d:/GodHand/data";
    host.m_OpenMode = 0;
    ADXPS2_SetupHostFs(&host);
    ADX_DVD_PRM dvd;
    memset(&dvd, 0, sizeof(dvd));
    dvd.m_pRootDir = 0;
    dvd.m_IsSync = 0;
    dvd.m_TryCount = 0;
    dvd.m_SpindleCtrl = 0;
    dvd.m_DataPattern = 0;
    ADXPS2_SetupDvdFs(&dvd);
    ADX_FCACHE_PRM fcache;
    memset(&fcache, 0, sizeof(fcache));
    fcache.m_pName = "0flistdv.dir";
    fcache.m_FileMax = FCACHE_FILE_MAX;
    fcache.m_WorkSize = FCACHE_SIZE;
    fcache.m_pWork = SndFcache;
    ADXPS2_LoadFcacheDvd(&fcache);
    ADX_THRD_PRM thrd;
    memset(&thrd, 0, sizeof(thrd));
    thrd.m_Lock = 1;
    thrd.m_Thread[0] = 8;
    thrd.m_Thread[1] = 0x10;
    thrd.m_Thread[2] = 0x12;
    thrd.m_Main = 0x18;
    thrd.m_Idle = 0x60;
    ADXM_SetupThrd(&thrd);
    ADXPS2_SetupVoice(10, 0);
    ADXT_Init();
    AIXP_Init();
    func_00329260(1);
    ADXT_SetKeyString("karaage");
    func_00329278(1);
    if (SdeSystemOutModeGet() == 0) {
        ADXT_SetOutputMono(1);
    }
}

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
    ADXM_ExecMain();
    MoveSe();
    SdeSystemMain();
    SdeSystemSend();
    MoveData();
    SndTransferList.Move();
    for (u32 i = 0; i < STOP_MAX; i++) {
        if (m_StopId[i]) {
            SeFadeOut((eSndId)m_StopId[i], 5);
            m_StopId[i] = 0;
        }
    }
}

void cSnd::Move() {
    MoveListener();
    MoveBgmHit();
    MoveSescr();
    endMove();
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

void cSnd::execIntr() {
    ADXM_ExecVint(0);
}

void cSnd::SeFadeOutScene() {
    for (cSe *p = m_pSeTop; p; p = p->m_pNext) {
        if (flagTest(p->m_Flag, cSe::BIT_SCENE)) {
            SeFadeOut((eSndId)p->m_Id, 10);
        }
    }
}

void cSnd::DieDemoStart() {
    for (cBgm *p = m_pBgmTop; p; p = p->m_pNext) {
        p->m_Flag |= cBgm::FLAG_OFF_DIE;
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
    m_SuspendFlag2 &= ~SUSPEND_ROOM_BGM;
    m_SuspendFlag &= ~SUSPEND_ROOM_BGM;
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
        if (p->GetUser(3) || p->GetUser(5) || (p->m_Flag & cBgm::FLAG_OFF_DIE)) {
            p->FadeOut(20.0f);
            p->m_Flag |= cBgm::FLAG_STOP;
        } else {
            p->Suspend(cBgm::FLAG_SUSPEND_1, 20.0f);
        }
    }
    m_RoomBgmNo = -2;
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

void cSnd::InitStage() {
}

void cSnd::InitRoom() {
    int memSize = 0xC8000;
    SetBgmHead();
    SetSeHead();
    int efxNo = 0;
    if (m_pSeHead) {
        if (m_pSeHead->m_Version == 1.1f) {
            memSize = m_pSeHead->m_MemSize;
            efxNo = m_pSeHead->m_EfxNo;
        } else {
            m_pSeHead = 0;
        }
    }
    SetEfx(efxNo);
    int size = 0xFFFC0;
    if (SndEfxTbl[m_EfxNo][1].m_Type != 0) {
        size = 0xDFFC0 - SdeEfxSizeGet(SndEfxTbl[m_EfxNo][1].m_Type);
    } else {
        size -= SdeEfxSizeGet(SndEfxTbl[m_EfxNo][0].m_Type);
    }
    SpuHeapHigh.Create(0x100000, size);
    SpuHeapRoom.Create(&SpuHeapHigh, memSize);
    if (!SeFileLoad(2, Sys.m_RoomNo)) {
        SeFileLoad(2, 0x100);
    }
    while (!SeDataLoadCk(2)) {
        taskSleep(1);
    }
    u32 *data = SearchData(Sys.m_pRoomData, "TS", 0);
    m_pSescrData = data;
    SetSescr(data);
    m_DefVol = 1.0f;
    m_DefVolAdd = this->GetBgmVolAdd();
    for (int i = 0; i < VOL_NUM; i++) {
        m_Vol[i] = m_VolEnd[i] = m_DefVol;
        m_VolAdd[i] = m_DefVolAdd;
    }
    m_LevelBlk = -1;
    m_LevelNo = -2;
    m_Level = -1;
}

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
        if (!p->m_Off && p->HitCheck(v, 1)) {
            return p->m_In != 0;
        }
    }
    return out;
}

void cSnd::MoveVol() {
    if (Sys.m_Flag5e4[0] & cSys::MASK5E4_SUB_SCR) {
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
    bitOff(Sys.m_Flag5e4[0], cSys::FLAG5E4_NO_SESCR);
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
        cSescr *pNext = p->m_pNext;
        p->m_pNext = 0;
        cSescr *pTop = m_pSescrTop;
        m_pSescrTop = p;
        p->m_pNext = pTop;
        p->m_IsPause = 0;
        p->m_State = cSescr::STATE_WAIT;
        p->m_SeId = 0;
        if (!pNext) {
            break;
        }
        p = p->GetNext();
    } while (p);
}

void cSnd::MoveSescr() {
    if (Sys.m_Flag58c[0] & cSys::MASK58C_NO_GAME) {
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
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_NO_SESCR) || bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_EVENT) || flagTest(Sys.m_Flag5e4[0], 7)) {
        return 1;
    }
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER)) {
        return 1;
    }
    return bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_SESCR);
}

void cSnd::endMove() { /* does nothing */
}

void cSnd::EmDataRelease() {
    for (u32 i = 0; i < EM_DATA_MAX; i++) {
        SeDataDelete(EmDataNo[i]);
        GetSeData(EmDataNo[i])->Release();
    }
}

int cSnd::SeDataLoad(eObjId id) {
    if (Sys.m_Flag5e4[0] & cSys::MASK5E4_EVENT) {
        return -1;
    }
    if ((u32)(id - 0x200) < 0xFF) {
        int no = GetEmDataNo(id);
        if (no == -1) {
            no = GetFreeEmDataNo();
            if (no != -1) {
                int seId = GetSeId(id);
                if (GetSeData(no)->Load(no, seId)) {
                    return no;
                }
                return -1;
            }
        }
    }
    return -1;
}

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

int cSnd::EmSeCheck(eObjId id) {
    int seId = GetSeId(id);
    if (seId <= 0) {
        seId = id;
    }
    for (u32 i = 0; i < EM_DATA_MAX; i++) {
        if (GetSeData(EmDataNo[i])->IsAlive() && GetSeData(EmDataNo[i])->m_Id == seId && GetSeData(EmDataNo[i])->IsRelease() != 1) {
            return EmDataNo[i];
        }
    }
    return -1;
}

int cSnd::GetEmDataNo(int id) {
    int seId = GetSeId(id);
    if (seId <= 0) {
        seId = id;
    }
    for (u32 i = 0; i < EM_DATA_MAX; i++) {
        if (GetSeData(EmDataNo[i])->IsFree() != 1 && GetSeData(EmDataNo[i])->m_Id == seId && GetSeData(EmDataNo[i])->IsRelease() != 1) {
            return EmDataNo[i];
        }
    }
    return -1;
}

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

int cSnd::SeDataLoadCk(int no) {
    if (no == -1) {
        return 1;
    }
    if (GetSeData(no)->m_Id == cSeData::ID_NONE) {
        return 1;
    }
    return GetSeData(no)->IsAlive();
}

void cSnd::SeDataDelete(int no) {
    SeStopBlk(no, 1);
    GetSeData(no)->SetRelease();
}

int cSnd::SeDataReleaseCk(int no) {
    if (GetSeData(no)->IsFree() == 1) {
        return 1;
    }
    int isGone = 1;
    if (GetSeData(no)->IsRelease()) {
        isGone = 0;
    }
    return isGone;
}

int cSnd::SeCall(eSeBlk blk, s16 no, s16 vol, s16 pan, u32 attr, int wait) {
    if (!GetSeData(blk)->IsAlive()) {
        return 0;
    }
    cSe *p = GetFreeSe();
    if (!p) {
        return 0;
    }
    return p->Call(blk, no, vol, pan, attr, wait);
}

int cSnd::SeCall(eSeBlk blk, s16 no, f32 *pos, u32 attr, int wait) {
    if (!GetSeData(blk)->IsAlive()) {
        return 0;
    }
    cSe *p = GetFreeSe();
    if (!p) {
        return 0;
    }
    if (!pos) {
        return p->Call(blk, no, (s16)attr, (s16)wait, 0, 0);
    }
    return p->Call(blk, no, pos, attr, wait);
}

int cSnd::SeCall(eSeBlk blk, s16 no, cObj &obj, cObj *pOwner, cParts *pParts, u32 attr, int wait) {
    s16 dataNo = blk;

    if (dataNo == SE_BLK_EM) {
        int id;
        if (pOwner) {
            id = GetSeId(((cGameObj *)pOwner)->m_EmKind);
            if (id <= 0) {
                id = pOwner->m_NewId;
            }
        } else {
            id = GetSeId(((cGameObj &)obj).m_EmKind);
            if (id <= 0) {
                id = obj.m_NewId;
            }
        }
        for (u32 i = 0; i < EM_DATA_MAX; i++) {
            if (GetSeData(EmDataNo[i])->m_Id == id) {
                dataNo = EmDataNo[i];
            }
        }
    }
    if (!GetSeData(dataNo)->IsAlive()) {
        return 0;
    }
    cSe *p = GetFreeSe();
    if (!p) {
        return 0;
    }
    return p->Call(dataNo, no, obj, pParts, attr, wait);
}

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

int cSnd::SeFadeOut(eSndId id, s16 time) {
    if (id == 0) {
        return -1;
    }
    return SdeIssStop(id, time);
}

void cSnd::SeFadeOutBlk(s16 blk, s16 time) {
    for (cSe *p = m_pSeTop; p; p = p->m_pNext) {
        if (p->m_Blk == blk) {
            if (p->IsPlay() == 1) {
                SdeIssStop(p->m_Id, time);
            } else {
                p->Stop();
            }
        }
    }
}

int cSnd::SeEndCk(eSndId id) {
    return SearchSe(id) == 0;
}

int cSnd::CheckSeLog(s16 blk, s16 no, cObj *pObj, s16 min, s16 max, int num) {
    int logNo = m_SeLogNo;
    for (int i = 0; i < LOG_MAX; i++, logNo--) {
        if (logNo < 0) {
            logNo += LOG_MAX;
        }
        if (pObj && pObj != m_SeLog[logNo].m_pObj) {
            continue;
        }
        if (blk != m_SeLog[logNo].m_Blk) {
            continue;
        }
        if (no == m_SeLog[logNo].m_No) {
            return 1;
        }
        if (m_SeLog[logNo].m_No >= min && m_SeLog[logNo].m_No <= max) {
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

cSe *cSnd::SearchSe(cSe *pExcept, s16 blk, s16 no, int how, int time) {
    cSe *pOldest = 0;
    for (cSe *p = m_pSeTop; p; p = p->m_pNext) {
        if (p->m_Blk == blk && p->m_No == no && p != pExcept) {
            switch (how) {
            case SEARCH_WAIT:
                if (p->IsPlay() != 1) {
                    return p;
                }
                break;
            case SEARCH_PLAY:
                if (p->IsPlay()) {
                    return p;
                }
                break;
            case SEARCH_OLDEST:
                if (p->m_Time <= time) {
                    if (!pOldest || p->m_Time < pOldest->m_Time) {
                        pOldest = p;
                    }
                }
                break;
            }
        }
    }
    return pOldest;
}

int cSnd::GetFreeDataNo() {
    for (int i = SE_DATA_FREE; i < SE_DATA_MAX; i++) {
        if (m_pSeData[i].IsFree() == 1) {
            return i;
        }
    }
    return -1;
}

int cSnd::SearchDataNo(u32 *data) {
    for (int i = SE_DATA_FREE; i < SE_DATA_MAX; i++) {
        if (m_pSeData[i].IsAlive() == 1) {
            cSeData *p = m_pSeData + i;
            if (p->m_pData == (SES_FILE *)data) {
                return i;
            }
        }
    }
    return -1;
}

void cSnd::MoveListener() {
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_EVENT) || bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SOFT_EVENT_PLAY) || flagTest(Sys.m_Flag5e4[0], cSys::FLAG5E4_SOFT_EVENT)) {
        m_ListenerKind = LISTENER_CAMERA;
    } else {
        m_ListenerKind = LISTENER_PLAYER;
    }

    cPlBase *pPl = Getplayer();
    int kind = m_ListenerKind;
    if (!pPl) {
        kind = LISTENER_CAMERA;
    }
    switch (kind) {
    case LISTENER_CAMERA:
        memcpy(&m_ListenerPos, &CamWork()->m_Pos, sizeof(m_ListenerPos));
        sceVu0CopyMatrix(m_ListenerMtx, CamWork()->m_ViewMtx);
        break;
    case LISTENER_PLAYER: {
        cVec pos(0.0f, 1.5f, -0.1f);
        sceVu0ApplyMatrix(pos, pPl->m_Mtx, pos);
        memcpy(&m_ListenerPos, &pos, sizeof(m_ListenerPos));
        sceVu0FVECTOR eye;
        eye[0] = pos.x;
        eye[1] = pos.y;
        eye[2] = pos.z;
        eye[3] = 1.0f;
        cMatrix unit;
        cVec head(*pPl->m_pPos);
        head.y += 1.5f;
        cVec target;
        unit.setUnit();
        sceVu0ApplyMatrix(eye, unit, eye);
        sceVu0ApplyMatrix(target, unit, head);
        cVec diff = target - pos;
        sceVu0FVECTOR dir;
        dir[0] = diff.x;
        dir[1] = diff.y;
        dir[2] = diff.z;
        dir[3] = 1.0f;
        sceVu0FVECTOR up;
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
        up[3] = 1.0f;
        sceVu0CameraMatrix(m_ListenerMtx, eye, dir, up);
        break;
    }
    case LISTENER_MIDDLE:
        sceVu0AddVector(m_ListenerPos, CamWork()->m_Pos, *pPl->m_pPos);
        sceVu0ScaleVectorXYZ(m_ListenerPos, m_ListenerPos, 0.5f);
        sceVu0CopyMatrix(m_ListenerMtx, CamWork()->m_ViewMtx);
        break;
    }
}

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
