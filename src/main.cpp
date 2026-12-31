#include <new>
#include "main.h"
#include "Sys.h"
#include "bg_mode.h"
#include "cCollisionScroll.h"
#include "cCollisionUnit.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cDir.h"
#include "cDvd.h"
#include "cE3.h"
#include "cEvent.h"
#include "cFont.h"
#include "cGame.h"
#include "cIDManager.h"
#include "cMc.h"
#include "cMessage.h"
#include "cMovie.h"
#include "cNowLoading.h"
#include "cOtManager.h"
#include "cPadVib.h"
#include "cParts.h"
#include "cRelSys.h"
#include "cRoomSave.h"
#include "cScenario.h"
#include "cSnd.h"
#include "cSubScr.h"
#include "cTaskManager.h"
#include "classCFILTER_TAG.h"
#include "classFADE.h"
#include "dbObj.h"
#include "display.h"
#include "eekernel.h"
#include "gp.h"
#include "include_asm.h"
#include "libdma.h"
#include "libgraph.h"
#include "memory.h"
#include "mesh.h"
#include "packet.h"
#include "pad.h"
#include "rnd.h"
#include "stageData.h"
#include "stdio.h"
#include "string.h"
#include "texture.h"
#include "tim2.h"
#include "worldLight.h"

enum {
    SOFT_RESET_KEYS = 0x90F, /* L1, L2, R1, R2, START and SELECT together */
    ROOM_TITLE = 0x20
};

enum {
    DISP_TEX_ADDR = 0xE00, /* where the picture that is drawn lies in the memory of the GS, as a texture */
    DISP_DEPTH_ADDR = 0x1F00 /* and its depths */
};

/* a value and the number of its register, p goes on behind them */
#define PUT_REG(p, value, no) \
    *(p)++ = (value); \
    *(p)++ = (no)

static const PL_FILE_TBL PlFileData[] = {
    {OBJ_ID_OM61, 26},
    {OBJ_ID_OM62, 27},
    {OBJ_ID_OM63, 28},
    {OBJ_ID_OM64, 29},
    {OBJ_ID_OM65, 30},
    {OBJ_ID_OM66, 31},
    {OBJ_ID_OM68, 32},
    {OBJ_ID_OM76, 34},
    {OBJ_ID_OM77, 35},
    {OBJ_ID_OMB7, 33},
    {OBJ_ID_OM79, 36},
    {OBJ_ID_OM7B, 37},
    {OBJ_ID_OM7C, 38},
    {OBJ_ID_OM80, 39},
    {OBJ_ID_OM6D, 40},
    {OBJ_ID_OM75, 41},
    {OBJ_ID_OMBE, 2},
    {OBJ_ID_ITEM_3C1, 4},
    {OBJ_ID_OMC6, 23},
    {OBJ_ID_OMC7, 24},
    {OBJ_ID_ITEM_LIFE_3C8, 3},
    {OBJ_ID_ITEM_LIFE_3D0, 10},
    {OBJ_ID_ITEM_3D1, 11},
    {OBJ_ID_ITEM_GOLD_3D2, 25},
    {OBJ_ID_ITEM_GOLD_3D6, 12},
    {OBJ_ID_ITEM_GOLD_1000_3D7, 13},
    {OBJ_ID_ITEM_GOLD_2000, 14},
    {OBJ_ID_ITEM_KEY, 16},
    {OBJ_ID_ITEM_3DA, 17},
    {OBJ_ID_ITEM_3DB, 18},
    {OBJ_ID_ITEM_3DC, 19},
    {OBJ_ID_ITEM_GOLD_1000, 20},
    {OBJ_ID_ITEM_GOLD_500, 21},
    {OBJ_ID_ITEM_GOLD_200, 22},
    {OBJ_ID_ITEM_3DF, 9},
    {OBJ_ID_ITEM_3E0, 5},
    {OBJ_ID_ITEM_3E1, 6},
    {OBJ_ID_ITEM_3DE, 7},
    {OBJ_ID_ITEM_3E2, 8},
    {OBJ_ID_ITEM_KEY_CARD, 15},
    {OBJ_ID_EM3F, 42},
    {OBJ_ID_NONE, 43}
};

const PL_FILE_TBL *PlFileTbl = PlFileData;
u8 DISPLAY_PAGE = 0;
u8 DISPLAY_PSM = SCE_GS_PSMCT32;
u8 D_003C3CCA = 1; /* not used */
u32 FLICKER_RATE = 0x40; /* how much of a line is its own colour, 0x80: all; the rest comes from its neighbours */
u32 FLICKER_OFS = 16;    /* the distance of the neighbours in sixteenths of a line */
volatile int TimerReset = 0; /* 1: the interrupt of the picture sets the counter of timer 0 to 0, once */
u8 FIELD_OFS = 8;        /* how much lower the second half picture lies, in sixteenths of a line */

cTaskManager GlobalTask;
u32 *PlFile[PL_FILE_NUM];
int SyncTime;
int UnusedTime1[2];
int FrameTime;
int UnusedTime2;
int ObjTime;
int CollisionTime;
int EffectTime;
int UnusedTime3;
u32 FilterTime;
int UnusedTime4[11];
int D_00752D3C;
int UnusedTime5;
int MoveTime;
u128 DispPacket[0x100] __attribute__((aligned(128))); /* draws the finished picture into the one that is shown */
volatile u32 VSyncCount;         /* pictures of the television since the last frame */
volatile int DispPacketReady;    /* DispPacket waits to be sent */
volatile u32 TimerCount;         /* the same as VSyncCount from timer 0 */
static u8 ClearImage[0x400] __attribute__((aligned(64)));

int VSyncHandler(int cause);
int TimerHandler(int cause);
void systemInit();
void taskInit();
void gameInit();
void checkSoftReset();
void softReset();
void makeDispPacket(int isHalf);
void swapDisplay();
void setDispEnv();
void initDispTex();
void initTimer();
void clearVram();
void LoadCoreTask();
void LoadPlayerTask();
void drawScaledPicture();
void initMoji();
void gameTask();

void swapDisplayEnd(); /* GUESS: the name; it does nothing */
/* GUESS: the names of the five; they do nothing */
void bootStep1();
void bootStep2();
void bootStep3();
void bootStep4();
void bootStep5();
void execFilter();
void checkEsp19Light();
bool isEsp19Used();

int main() {
    cSys *pSys;

    bootStep1();
    bootStep2();
    bootStep3();
    bootStep4();
    bootStep5();
    systemInit();
    *GS_CSR |= 8;
    *T1_MODE = 0x8B;
    taskInit();
restart:
    gameInit();
    pSys = &Sys;
    pSys->m_Field = sceGsSyncV(0);
    while (1) {
        memset(Sys.m_Flag58c, 0, sizeof(Sys.m_Flag58c));
        SyncTime -= *T1_COUNT;
        DispPacketReady = 0;
        while (sceGsSyncPath(1, 0) != 0) {
        }
        if (!Sys.isPal()) {
            DispPacketReady = 1;
            if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_EVENT)) {
                while (VSyncCount < pSys->m_EventFrame) {
                    Movie.ExecServer();
                }
            } else {
                pSys->m_EventFrame = pSys->m_FrameRate;
                while (VSyncCount < pSys->m_FrameRate) {
                    Movie.ExecServer();
                }
            }
            if (DispPacketReady) {
                sceGsSyncV(0);
            }
        } else {
            DispPacketReady = 1;
            if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_EVENT)) {
                while (TimerCount < pSys->m_EventFrame) {
                    Movie.ExecServer();
                }
            } else {
                pSys->m_EventFrame = pSys->m_FrameRate;
                while (TimerCount < pSys->m_FrameRate) {
                    Movie.ExecServer();
                }
            }
            if (DispPacketReady && sceDmaSync(SCE_DMA_GIF, 1, 0) == 0 && VSyncCount >= 0) {
                sceDmaSend(SCE_DMA_GIF, DispPacket);
                DispPacketReady = 0;
            }
        }
        pSys->m_FrameStep = 1.0f;
        pSys->m_Unknown560 = 4;
        pSys->m_FramesPerSec = 30;
        pSys->m_FrameShift = 0;
        if (pSys->m_FrameRate == 1) {
            pSys->m_FrameStep = 0.5f;
            pSys->m_FramesPerSec = 60;
            pSys->m_Unknown560 = 2;
            pSys->m_FrameShift = 1;
        }
        markTime("MAIN"); /* GUESS: the place */
        Movie.Move();
        VSyncCount = 0;
        TimerCount = 0;
        swapDisplay();
        swapDisplayEnd();
        OtManager.send();
        pSys->m_FrameNo++;
        Gp_reset();
        resetEspPacket();
        OtManager.reset();
        checkSoftReset();
        if (bitCk(&Sys.m_Flag584, cSys::FLAG584_SOFT_RESET) && !bitCk(&Sys.m_Flag584, cSys::FLAG584_LOADING)) {
            softReset();
            goto restart; /* FAKE: the jump out of two loops; the outer one written as a loop gives other code */
        }
        cVram_work.beginFrame();
        PadVib.moveCk();
        g_ps2.update();
        if (Sys.isPal() && !bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_PICTURE)) {
            drawScaledPicture();
        }
        Font->move();
        irand();
        Sys.m_Rand = fRand1_1();
        GlobalTask.move();
        Fade.move();
        Dvd.Move();
        Snd.MoveDriver();
        if (pSys->m_FrameRate >= 2) {
            Movie.ExecServer();
        }
        execFilter();
        if (isEsp19Used()) {
            checkEsp19Light();
        }
    }
    return 0;
}

void checkSoftReset() {
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_RESET_OK) && !bitCk(&Sys.m_Flag584, cSys::FLAG584_SOFT_RESET)) {
        u32 keys = SOFT_RESET_KEYS;
        if (bitCk(&Sys.m_Flag584, cSys::FLAG584_LOADING)) {
            Sys.m_SoftResetTime = 0;
        }
        if ((Sys.m_Pad[0].m_On & keys) == keys) {
            Sys.m_SoftResetTime++;
            if (Sys.m_SoftResetTime >= 15.0f && !bitCk(&Sys.m_Flag584, cSys::FLAG584_RESET_KEY)) {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_SOFT_RESET);
                Sys.m_SoftResetTime = 0;
                bitOn(&Sys.m_Flag584, cSys::FLAG584_RESET_KEY);
            }
        } else {
            bitOff(&Sys.m_Flag584, cSys::FLAG584_RESET_KEY);
            Sys.m_SoftResetTime = 0;
        }
    }
}

int VSyncHandler(int cause) {
    VSyncCount++;
    if (!Sys.isPal()) {
        if (DispPacketReady && !sceDmaSync(SCE_DMA_GIF, 1, 0) && VSyncCount >= Sys.m_FrameRate) {
            sceDmaSend(SCE_DMA_GIF, DispPacket);
            DispPacketReady = 0;
        }
        Snd.execIntr();
    } else {
        /* the number of the pictures does not count here */
        if (DispPacketReady && !sceDmaSync(SCE_DMA_GIF, 1, 0) && VSyncCount >= 0) {
            sceDmaSend(SCE_DMA_GIF, DispPacket);
            DispPacketReady = 0;
        }
        if (TimerReset) {
            TimerReset = 0;
            *T0_COUNT = 0;
        }
    }
    Sys.m_Field = *GS_CSR >> 13 & 1;
    ExitHandler();
    return 1;
}

void systemInit() {
    clearVram();
    MemoryInit(0);
    Gp_init();
    RndInit();
    cSys *sys = &Sys;
    memset(sys, 0, sizeof(cSys));
    Sys.m_Language = cSys::LANGUAGE_US;
    Sys.m_IsPal = 0;
    bitOff(Sys.m_Flag58c, cSys::FLAG58C_RESET_OK);
    if (!bitCk(Sys.m_Flag58c, cSys::FLAG58C_START_ROOM) || bitCk(Sys.m_Flag58c, cSys::FLAG58C_START_TITLE)) {
        Sys.m_RoomNo = ROOM_TITLE;
    } else {
        bitOn(&Sys.m_Flag584, cSys::FLAG584_FROM_TITLE);
    }
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
        Sys.m_Language = cSys::LANGUAGE_US;
    }
    Sys.m_DispX = 0;
    Sys.m_DispY = 0;
    if (!Sys.isPal()) {
        FLICKER_RATE = 0x40;
    } else {
        FLICKER_RATE = 0x50;
    }
    g_ps2.systemInit();
    setDispEnv();
    if (Sys.isPal()) {
        sceGsResetGraph(0, 1, 3, 0);
        sceGsSyncV(0);
    }
    sceGsSyncVCallback(VSyncHandler);
    initTimer();
    Dir.init("host0:d:/GodHand/data");
    sys->m_FrameRate = 2;
    D_00752D3C = 0;
    RelSys.init();
}

void softReset() {
    printf("SOFT RESET START\n");
    sceGsSyncV(0);
    sceGsSyncV(0);
    releaseObjAll();
    releasePartsPool();
    releaseMeshPool();
    Set_bg_mode(1, 0, 0, 0);
    GlobalTask.m_pWork[0].kill();
    GlobalTask.m_pWork[1].kill();
    GlobalTask.m_pWork[2].kill();
    GlobalTask.m_pWork[3].kill();
    Movie.StopAll();
    while (Movie.MoveEndCk() == 0) {
        sceGsSyncV(0);
    }
    Movie.Finish();
    bitOff(&Sys.m_Flag584, cSys::FLAG584_NO_SCENE);
    bitOff(&Sys.m_Flag584, cSys::FLAG584_LOAD_DATA);
    bitOff(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
    bitOff(&Sys.m_Flag584, cSys::FLAG584_PL_DATA);
    bitOff(&Sys.m_Flag584, cSys::FLAG584_BATTLE_GAME);
    Fade.kill();
    Snd.End();
    Dvd.CancelAll();
    sceGsSyncV(0);
    sceGsSyncV(0);
    Mc.DllRelease();
    sceGsSyncV(0);
    Snd.InitWork();
    Dvd.Init();
    Movie.Init();
    RelSys.unlinkRoom();
    Event.release();
    Sce()->init();
    CollScr().clearData();
    g_DmgManage.releaseAll();
    g_CollisionManager.releaseAll();
    g_CollisionManager.free();
    World_light_work.roomExit();
    Dir.loadPartition("_DATA.AFS");
    MemoryInit(1);
    VSyncCount = 0;
    sceGsSyncV(0);
    bitOff(&Sys.m_Flag584, cSys::FLAG584_SOFT_RESET);
    bitOn(&Sys.m_Flag584, cSys::FLAG584_AFTER_RESET);
    Sys.m_SoftResetTime = 0;
    Sys.m_RoomNo = ROOM_TITLE;
    g_ps2.update();
}

void taskInit() {
    bitOn(&Sys.m_Flag584, cSys::FLAG584_LOADING);
    OtManager.init();
    Sce()->systemInit();
    GlobalTask.init(4, 0x3000, 32);
    GlobalTask.setStackSize(0, 0x8000);
    GlobalTask.setStackSize(1, 0x8000);
    GlobalTask.allocStack();
    initMoji();
}

void gameInit() {
    printf("GAME INITIALIZE START\n");
    memset(&Sys.m_pRoomData, 0, 0x68);
    Sys.m_RoomNo = ROOM_TITLE;
    Sys.m_SpeedRate = 1.0f;
    cFilter_tag.clear();
    OtManager.reset();
    resetEspPacket();
    initDispTex();
    Fade.init();
    SubScr->init();
    CoreSave.systemInit();
    g_RoomSave.systemInit();
    initStageData();
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
        g_E3.init();
    }
    printf("GAME START\n");
    if (!bitCk(&Sys.m_Flag584, cSys::FLAG584_CORE_FILE)) {
        GlobalTask.execute(LoadCoreTask, 3);
    } else {
        GlobalTask.execute(gameTask, 0);
        GlobalTask.execute(LoadPlayerTask, 3);
    }
    NowLoading->init();
}

/* isHalf: the game draws half pictures of 224 lines, they are stretched to the whole height */
void makeDispPacket(int isHalf) {
    u64 *p = (u64 *)DispPacket;

    if (isHalf == 0) {
        DISPLAY_W = 512;
        DISPLAY_WF = 512.0f;
        DISPLAY_H = 448;
        DISPLAY_HF = 448.0f;
        DISPLAY_FULL_H = 448;
        DISPLAY_TEX_H = 512;
        DISPLAY_TEX_HF = 512.0f;
        FILTER_HF = 256.0f;
        DISPLAY_TOP = 0x800 - 448 / 2;
        DISPLAY_TOPF = 0x800 - 448 / 2;
        FILTER_H = 256;
        DISPLAY_TEX_TW = 9;
        FILTER_TH = 8;
        DISPLAY_SCALE_Y = 448.0f / 480.0f;
        FILTER_SIZE = 0x400;
        FILTER_ADDR = 0x2800;
        u32 uncached = 0x30000000; /* the same place, past the cache */
        if (Sys.m_Field & 1) {
            sceGsSetHalfOffset((sceGsDrawEnv *)((u32)&Sys.m_DBuff.draw11 | uncached), 0x800, 0x800, 0);
            sceGsSetHalfOffset2((sceGsDrawEnv *)((u32)&Sys.m_DBuff.draw12 | uncached), 0x800, 0x800, 0);
        } else {
            sceGsSetHalfOffset((sceGsDrawEnv *)(uncached | (u32)&Sys.m_DBuff.draw01), 0x800, 0x800, 0);
            sceGsSetHalfOffset2((sceGsDrawEnv *)(uncached | (u32)&Sys.m_DBuff.draw02), 0x800, 0x800, 0);
        }
        int h;
        int w;
        int num;
        if (!Sys.isPal()) {
            w = DISPLAY_W;
            num = w / w;
            h = DISPLAY_H;
        } else {
            w = DISPLAY_OUT_W;
            num = w / w;
            h = DISPLAY_OUT_H;
        }
        DISPLAY_TEX_W = w;
        DISPLAY_PIC_H = h;
        u64 *pDma;
        u64 *pGif;
        if (!bitCk(Sys.m_StopFlag, cSys::STOP_PICTURE)) {
            pDma = p++;
            *p++ = 0;
            pGif = p++;
            *p++ = SCE_GIF_PACKED_AD;
            PUT_REG(p, SCE_GS_SET_FRAME(DISPLAY_PAGE, w / 64, DISPLAY_PSM, 0), SCE_GS_FRAME_2);
            PUT_REG(p, 0, SCE_GS_TEXFLUSH);
            PUT_REG(p, 0, SCE_GS_TEX1_2);
            PUT_REG(p, 0, SCE_GS_PABE);
            PUT_REG(p, SCE_GS_SET_ALPHA(1, 2, 2, 0, 0x80), SCE_GS_ALPHA_2);
            PUT_REG(p, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
            PUT_REG(p, SCE_GS_SET_TEX0(DISP_TEX_ADDR, w / 64, SCE_GS_PSMCT32, 9, 9, 1, 0, 0, 0, 0, 0, 0), SCE_GS_TEX0_2);
            PUT_REG(p, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2, SCE_GS_PRIM);
            if (!Sys.isPal()) {
                *p++ = SCE_GS_SET_RGBAQ(FLICKER_RATE, FLICKER_RATE, FLICKER_RATE, 0x80, 0);
            } else {
                *p++ = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0);
            }
            *p++ = SCE_GS_RGBAQ;
            PUT_REG(p, SCE_GS_SET_XYOFFSET((0x800 - w / 2) * 16, (0x800 - h / 2) * 16), SCE_GS_XYOFFSET_2);
            for (int i = 0; i < num; i++) {
                PUT_REG(p, SCE_GS_SET_SCISSOR(i * w, i * w + w - 1, 0, h - 1), SCE_GS_SCISSOR_2);
                PUT_REG(p, SCE_GS_SET_UV(i * w * 16 + 8, 8), SCE_GS_UV);
                PUT_REG(p, SCE_GS_SET_XYZ((0x800 - w / 2 + i * w) * 16, (0x800 - h / 2) * 16, 0x100), SCE_GS_XYZF2);
                PUT_REG(p, SCE_GS_SET_UV((i + 1) * w * 16 + 8, h * 16 + 8), SCE_GS_UV);
                PUT_REG(p, SCE_GS_SET_XYZ((0x800 - w / 2 + (i + 1) * w) * 16, (0x800 + h / 2) * 16, 0x100), SCE_GS_XYZF2);
            }
            if (!Sys.isPal()) {
                PUT_REG(p, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2, SCE_GS_PRIM);
                PUT_REG(p, SCE_GS_SET_RGBAQ((0x80 - FLICKER_RATE) / 2, (0x80 - FLICKER_RATE) / 2, (0x80 - FLICKER_RATE) / 2, 0x80, 0), SCE_GS_RGBAQ);
                for (int i = 0; i < num; i++) {
                    PUT_REG(p, SCE_GS_SET_SCISSOR(i * w, i * w + w - 1, 0, h - 1), SCE_GS_SCISSOR_2);
                    PUT_REG(p, SCE_GS_SET_UV(i * w * 16 + 8, 8), SCE_GS_UV);
                    PUT_REG(p, SCE_GS_SET_XYZ((0x800 - w / 2 + i * w) * 16, (0x800 - h / 2) * 16 - FLICKER_OFS, 0x100), SCE_GS_XYZF2);
                    PUT_REG(p, SCE_GS_SET_UV((i + 1) * w * 16 + 8, DISPLAY_H * 16 + 8), SCE_GS_UV);
                    PUT_REG(p, SCE_GS_SET_XYZ((0x800 - w / 2 + (i + 1) * w) * 16, (0x800 + h / 2) * 16 - FLICKER_OFS, 0x100), SCE_GS_XYZF2);
                }
                for (int i = 0; i < num; i++) {
                    PUT_REG(p, SCE_GS_SET_SCISSOR(i * w, i * w + w - 1, 0, h - 1), SCE_GS_SCISSOR_2);
                    PUT_REG(p, SCE_GS_SET_UV(i * w * 16 + 8, 8), SCE_GS_UV);
                    PUT_REG(p, SCE_GS_SET_XYZ((0x800 - w / 2 + i * w) * 16, (0x800 - h / 2) * 16 + FLICKER_OFS, 0x100), SCE_GS_XYZF2);
                    PUT_REG(p, SCE_GS_SET_UV((i + 1) * w * 16 + 8, DISPLAY_H * 16 + 8), SCE_GS_UV);
                    PUT_REG(p, SCE_GS_SET_XYZ((0x800 - w / 2 + (i + 1) * w) * 16, (0x800 + h / 2) * 16 + FLICKER_OFS, 0x100), SCE_GS_XYZF2);
                }
            }
        } else {
            pDma = p++;
            *p++ = 0;
            pGif = p++;
            *p++ = SCE_GIF_PACKED_AD;
            PUT_REG(p, SCE_GS_SET_FRAME(DISPLAY_PAGE, w / 64, DISPLAY_PSM, 0), SCE_GS_FRAME_2);
            PUT_REG(p, 0, SCE_GS_TEXFLUSH);
            PUT_REG(p, 0, SCE_GS_TEX1_2);
            PUT_REG(p, 0, SCE_GS_PABE);
            PUT_REG(p, SCE_GS_SET_ALPHA(1, 2, 2, 0, 0x80), SCE_GS_ALPHA_2);
            PUT_REG(p, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
            PUT_REG(p, SCE_GS_SET_TEX0(DISP_TEX_ADDR, w / 64, SCE_GS_PSMCT32, 9, 9, 1, 0, 0, 0, 0, 0, 0), SCE_GS_TEX0_2);
            PUT_REG(p, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2, SCE_GS_PRIM);
            PUT_REG(p, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0), SCE_GS_RGBAQ);
            for (int i = 0; i < num; i++) {
                PUT_REG(p, SCE_GS_SET_SCISSOR(i * w, i * w + w - 1, 0, h - 1), SCE_GS_SCISSOR_2);
                PUT_REG(p, SCE_GS_SET_UV(i * w * 16 + 8, 8), SCE_GS_UV);
                PUT_REG(p, SCE_GS_SET_XYZ((0x800 - w / 2 + i * w) * 16, (0x800 - h / 2) * 16, 0x100), SCE_GS_XYZF2);
                PUT_REG(p, SCE_GS_SET_UV((i + 1) * w * 16 + 8, h * 16 + 8), SCE_GS_UV);
                PUT_REG(p, SCE_GS_SET_XYZ((0x800 - w / 2 + (i + 1) * w) * 16, (0x800 + h / 2) * 16, 0x100), SCE_GS_XYZF2);
            }
        }
        PUT_REG(p, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2), SCE_GS_TEST_2);
        int qwc = ((u32)p - (u32)pDma) / 16;
        *pDma = DMA_TAG_END | qwc;
        *pGif = SCE_GIF_SET_TAG(qwc - 1, 1, 0, 0, SCE_GIF_PACKED, 1);
    } else {
        DISPLAY_H = 224;
        DISPLAY_HF = 224.0f;
        DISPLAY_TEX_H = 256;
        DISPLAY_TEX_HF = 256.0f;
        FILTER_HF = 128.0f;
        DISPLAY_TOP = 0x800 - 224 / 2;
        DISPLAY_TOPF = 0x800 - 224 / 2;
        FILTER_H = 128;
        DISPLAY_TEX_TW = 8;
        FILTER_TH = 7;
        DISPLAY_SCALE_Y = 224.0f / 480.0f;
        FILTER_SIZE = 0x200;
        FILTER_ADDR = 0x1500;
        u32 uncached = 0x30000000; /* the same place, past the cache */
        if (Sys.m_FrameNo & 1) {
            sceGsSetHalfOffset((sceGsDrawEnv *)((u32)&Sys.m_DBuff.draw11 | uncached), 0x800, 0x800, Sys.m_Field);
            sceGsSetHalfOffset2((sceGsDrawEnv *)((u32)&Sys.m_DBuff.draw12 | uncached), 0x800, 0x800, Sys.m_Field);
        } else {
            sceGsSetHalfOffset((sceGsDrawEnv *)(uncached | (u32)&Sys.m_DBuff.draw01), 0x800, 0x800, Sys.m_Field);
            sceGsSetHalfOffset2((sceGsDrawEnv *)(uncached | (u32)&Sys.m_DBuff.draw02), 0x800, 0x800, Sys.m_Field);
        }
        *p++ = DMA_TAG_END | 0xFD;
        *p++ = 0;
        *p++ = SCE_GIF_SET_TAG(0xFC, 1, 0, 0, SCE_GIF_PACKED, 1);
        *p++ = SCE_GIF_PACKED_AD;
        PUT_REG(p, SCE_GS_SET_FRAME(DISPLAY_PAGE, DISPLAY_W / 64, DISPLAY_PSM, 0), SCE_GS_FRAME_2);
        PUT_REG(p, 0, SCE_GS_TEXFLUSH);
        PUT_REG(p, 0, SCE_GS_TEX1_2);
        PUT_REG(p, 0, SCE_GS_PABE);
        PUT_REG(p, SCE_GS_SET_ALPHA(1, 2, 2, 0, 0x80), SCE_GS_ALPHA_2);
        PUT_REG(p, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
        PUT_REG(p, SCE_GS_SET_TEX0(DISP_TEX_ADDR, DISPLAY_W / 64, SCE_GS_PSMCT32, 9, 8, 1, 0, 0, 0, 0, 0, 0), SCE_GS_TEX0_2);
        PUT_REG(p, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2, SCE_GS_PRIM);
        PUT_REG(p, SCE_GS_SET_RGBAQ(FLICKER_RATE, FLICKER_RATE, FLICKER_RATE, 0x80, 0), SCE_GS_RGBAQ);
        u32 field = getSys()->m_Field;
        for (int i = 0; i < DISPLAY_W; i += 32) {
            int top = 0x870 - DISPLAY_H / 2;
            PUT_REG(p, SCE_GS_SET_SCISSOR(i, i + 31, 0, DISPLAY_H - 1), SCE_GS_SCISSOR_2);
            PUT_REG(p, SCE_GS_SET_UV(8, FIELD_OFS * field + 16), SCE_GS_UV);
            PUT_REG(p, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, top * 16, 0x100), SCE_GS_XYZF2);
            PUT_REG(p, SCE_GS_SET_UV(DISPLAY_W * 16 | 8, (DISPLAY_H + 1) * 8 + FIELD_OFS * field + 8), SCE_GS_UV);
            PUT_REG(p, SCE_GS_SET_XYZ((0x800 + DISPLAY_W / 2) * 16, (0x870 + DISPLAY_H / 2) * 16, 0x100), SCE_GS_XYZF2);
        }
        PUT_REG(p, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2, SCE_GS_PRIM);
        PUT_REG(p, SCE_GS_SET_RGBAQ((0x80 - FLICKER_RATE) / 2, (0x80 - FLICKER_RATE) / 2, (0x80 - FLICKER_RATE) / 2, 0x80, 0), SCE_GS_RGBAQ);
        for (int i = 0; i < DISPLAY_W; i += 32) {
            int top = 0x870 - DISPLAY_H / 2;
            PUT_REG(p, SCE_GS_SET_SCISSOR(i, i + 31, 0, DISPLAY_H - 1), SCE_GS_SCISSOR_2);
            PUT_REG(p, SCE_GS_SET_UV(8, FIELD_OFS * field + 16), SCE_GS_UV);
            PUT_REG(p, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, top * 16 - FLICKER_OFS, 0x100), SCE_GS_XYZF2);
            PUT_REG(p, SCE_GS_SET_UV(DISPLAY_W * 16 | 8, (DISPLAY_H + 1) * 8 + FIELD_OFS * field + 8), SCE_GS_UV);
            PUT_REG(p, SCE_GS_SET_XYZ((0x800 + DISPLAY_W / 2) * 16, (0x870 + DISPLAY_H / 2) * 16 - FLICKER_OFS, 0x100), SCE_GS_XYZF2);
        }
        for (int i = 0; i < DISPLAY_W; i += 32) {
            int top = 0x870 - DISPLAY_H / 2;
            PUT_REG(p, SCE_GS_SET_SCISSOR(i, i + 31, 0, DISPLAY_H - 1), SCE_GS_SCISSOR_2);
            PUT_REG(p, SCE_GS_SET_UV(8, FIELD_OFS * field + 16), SCE_GS_UV);
            PUT_REG(p, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, top * 16 + FLICKER_OFS, 0x100), SCE_GS_XYZF2);
            PUT_REG(p, SCE_GS_SET_UV(DISPLAY_W * 16 | 8, (DISPLAY_H + 1) * 8 + FIELD_OFS * field + 8), SCE_GS_UV);
            PUT_REG(p, SCE_GS_SET_XYZ((0x800 + DISPLAY_W / 2) * 16, (0x870 + DISPLAY_H / 2) * 16 + FLICKER_OFS, 0x100), SCE_GS_XYZF2);
        }
        PUT_REG(p, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2), SCE_GS_TEST_2);
    }
}

void swapDisplay() {
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_HALF)) {
        makeDispPacket(1);
    } else {
        makeDispPacket(0);
    }
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_INTERRUPT)) {
        iFlushCache(WRITEBACK_DCACHE);
    } else {
        FlushCache(WRITEBACK_DCACHE);
    }
    sceGsSwapDBuffDc(&Sys.m_DBuff, Sys.m_FrameNo);
    setDispEnv();
}

void setDispEnv() {
    sceGsDBuffDc *db = &Sys.m_DBuff;

    sceGsSetDefDBuffDc(db, SCE_GS_PSMCT32, DISPLAY_W, DISPLAY_H, 2, SCE_GS_PSMZ16S, 1);
    db->disp[0].smode2.FFMD = 0;
    db->disp[1].smode2.FFMD = 0;
    u64 rgbaq = SCE_GS_SET_RGBAQ(Sys.m_BgColor & 0xFF, (Sys.m_BgColor & 0xFF00) >> 8, (Sys.m_BgColor >> 16) & 0xFF, 0, PACKET_Q_ONE);
    db->clear0.rgbaq.data = rgbaq;
    db->clear1.rgbaq.data = rgbaq;
    db->disp[0].dispfb.FBP = 0;
    db->disp[0].dispfb.PSM = DISPLAY_PSM;
    db->draw01.frame.FBP = DISP_TEX_ADDR / 32;
    db->draw01.frame.PSM = SCE_GS_PSMCT32;
    db->draw01.zbuf.ZBP = DISP_DEPTH_ADDR / 32;
    db->draw02.frame.FBP = DISP_TEX_ADDR / 32;
    db->draw02.frame.PSM = SCE_GS_PSMCT32;
    db->draw02.zbuf.ZBP = DISP_DEPTH_ADDR / 32;

    db->disp[1].dispfb.FBP = 0;
    db->disp[1].dispfb.PSM = DISPLAY_PSM;
    db->draw11.frame.FBP = DISP_TEX_ADDR / 32;
    db->draw11.frame.PSM = SCE_GS_PSMCT32;
    db->draw11.zbuf.ZBP = DISP_DEPTH_ADDR / 32;
    db->draw12.frame.FBP = DISP_TEX_ADDR / 32;
    db->draw12.frame.PSM = SCE_GS_PSMCT32;
    db->draw12.zbuf.ZBP = DISP_DEPTH_ADDR / 32;

    db->disp[0].display.DX += Sys.m_DispX;
    db->disp[1].display.DX += Sys.m_DispX;
    db->disp[0].display.DY += Sys.m_DispY;
    db->disp[1].display.DY += Sys.m_DispY;
    if (Sys.isPal()) {
        db->disp[0].display.MAGH = db->disp[1].display.MAGH = 5;
        db->disp[0].dispfb.FBW = db->disp[1].dispfb.FBW = DISPLAY_OUT_W / 64;
        db->disp[0].display.DW = db->disp[1].display.DW = DISPLAY_OUT_W * 6 - 1;
        db->disp[0].display.DH = db->disp[1].display.DH = DISPLAY_OUT_H - 1;
        db->disp[0].display.DX -= 50;
        db->disp[1].display.DX -= 50;
    }
}

/* a picture of the GS memory in the list, as large as the picture on the screen */
#define SET_DISP_TEX(p, addr, psm, th) \
    (p)->used = 1; \
    (p)->type = TEX_WORK::TYPE_NONE; \
    (p)->clutNum = 0; \
    (p)->w = DisplayW(); \
    (p)->h = DisplayH(); \
    (p)->pImage = NULL; \
    *(u64 *)&(p)->tex0 = SCE_GS_SET_TEX0(addr, (DisplayW() + 63) / 64, psm, Tim2GetLog2(DisplayW()), th, 1, 0, 0, 0, 0, 0, 0); \
    (p)->tex1 = 0

void initDispTex() {
    TEX_WORK *p = &TexWork[TEX_WORK_DISP];
    SET_DISP_TEX(p, 0, SCE_GS_PSMCT32, 8);
    p++;
    SET_DISP_TEX(p, DISP_TEX_ADDR, SCE_GS_PSMCT32, 8);
    p++;
    SET_DISP_TEX(p, DISP_DEPTH_ADDR, SCE_GS_PSMCT16S, 4);
    p++;
    SET_DISP_TEX(p, FILTER_ADDR, SCE_GS_PSMCT32, 8);
    p++;
    SET_DISP_TEX(p, 0x1B00, SCE_GS_PSMCT32, 8);
}

void SetEventFrame(int frame) {
    if (frame < 2) {
        Sys.m_EventFrame = 2;
    } else {
        Sys.m_EventFrame = frame;
    }
}

int TimerHandler(int cause) {
    TimerCount++;
    if (Sys.isPal()) {
        Snd.execIntr();
    }
    *T0_MODE |= 0x400;
    ExitHandler();
    return 0;
}

void initTimer() {
    *T0_COUNT = 0;
    *T0_COMP = 9609;
    *T0_MODE |= 0x1C2;
    AddIntcHandler(INTC_TIM0, TimerHandler, 0);
    EnableIntc(INTC_TIM0);
}

/* the whole memory of the GS, in blocks of 16 * 16 points */
void clearVram() {
    sceGsLoadImage image;
    int i;
    s64 addr = 0;
    s64 size = 0x400000;

    for (i = 0; i < (int)sizeof(ClearImage); i++) {
        ClearImage[i] = 0;
    }
    int width = 4;
    int w = 16;
    int h = 16;
    u8 *pImage = ClearImage;
    for (i = 0; i < size >> 8; i++) {
        sceGsSetDefLoadImage(&image, (addr >> 8) + i * 4, width, SCE_GS_PSMCT32, 0, 0, w, h);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&image, (u128 *)pImage);
        sceGsSyncPath(0, 0);
    }
}

/* what every room needs */
void LoadCoreTask() {
    eDvdId id;

    bitOn(&Sys.m_Flag584, cSys::FLAG584_LOADING);
    bitOn(&Sys.m_Flag584, cSys::FLAG584_COMMON_SE);
    Snd.LoadCommon();
    id = Dvd.ReadAlloc(SysFileName[SYS_FILE_CORE], (void **)&getSys()->m_pTex, SystemHeap, DVD_ID_NONE, 0, 0, 0);
    Dvd.CheckSleep(id);
    switch (Sys.m_Language) {
    case cSys::LANGUAGE_JP:
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_CORE_JPN], (void **)&getSys()->m_pSysData, SystemHeap, DVD_ID_NONE, 0, 0, 0);
        break;
    case cSys::LANGUAGE_US:
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_CORE_USA], (void **)&getSys()->m_pSysData, SystemHeap, DVD_ID_NONE, 0, 0, 0);
        break;
    case cSys::LANGUAGE_EN:
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_CORE_ENG], (void **)&getSys()->m_pSysData, SystemHeap, DVD_ID_NONE, 0, 0, 0);
        break;
    case cSys::LANGUAGE_FR:
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_CORE_FRA], (void **)&getSys()->m_pSysData, SystemHeap, DVD_ID_NONE, 0, 0, 0);
        break;
    case cSys::LANGUAGE_GE:
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_CORE_GER], (void **)&getSys()->m_pSysData, SystemHeap, DVD_ID_NONE, 0, 0, 0);
        break;
    case cSys::LANGUAGE_IT:
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_CORE_ITA], (void **)&getSys()->m_pSysData, SystemHeap, DVD_ID_NONE, 0, 0, 0);
        break;
    case cSys::LANGUAGE_SP:
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_CORE_SPA], (void **)&getSys()->m_pSysData, SystemHeap, DVD_ID_NONE, 0, 0, 0);
        break;
    }
    Dvd.CheckSleep(id);
    Font->systemInit();
    Message->systemInit();
    IDSys->pManager = IDManager;
    IDManager->systemInit(SearchData(getSys()->m_pSysData, "IDD", 0));
    bitOn(&Sys.m_Flag584, cSys::FLAG584_CORE_FILE);
        if (!bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_SAVE)) {
        GlobalTask.execute(BootTask, 2);
    } else {
        GlobalTask.execute(gameTask, 0);
        GlobalTask.execute(LoadPlayerTask, 2);
    }
    GlobalTask.m_pTask->exit();
}

/* the player and what he can hold */
void LoadPlayerTask() {
    char name[12];
    eDvdId id;

    bitOn(&Sys.m_Flag584, cSys::FLAG584_LOADING);
    if (!bitCk(&Sys.m_Flag584, cSys::FLAG584_COMMON_SE)) {
        Snd.LoadCommon();
    }
    bitOff(&Sys.m_Flag584, cSys::FLAG584_COMMON_SE);
    id = DVD_ID_NONE;
    if (!bitCk(&Sys.m_Flag584, cSys::FLAG584_TEX_FILE)) {
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_TEX], (void **)&Sys.m_pRoomHead, SystemHeap, id, 0, 0, 0);
        Dvd.CheckSleep(id);
        Dvd.CheckSleep(id);
        id = Dvd.ReadAlloc(SysFileName[SYS_FILE_ROOM_JUMP], (void **)&Sys.m_pRoomJumpTbl, SystemHeap, id, 0, 0, 0);
    }
    bitOn(&Sys.m_Flag584, cSys::FLAG584_TEX_FILE);
    if (!bitCk(&Sys.m_Flag584, cSys::FLAG584_PL_FILE)) {
        int i = 0;
        for (const PL_FILE_TBL *pTbl = PlFileTbl; pTbl->m_Id != OBJ_ID_NONE; pTbl = &PlFileTbl[i]) {
            i++;
            Dvd.CheckSleep(id);
            FileNameFromObjId(name, pTbl->m_Id);
            id = Dvd.ReadAlloc(name, (void **)&PlFile[pTbl->m_No], SystemHeap, id, 0, 0, 0);
        }
        Dvd.CheckSleep(id);
    }
    if (!bitCk(&Sys.m_Flag584, cSys::FLAG584_PL_BODY)) {
        PlFile[PL_FILE_BODY] = (u32 *)_MemoryAlloc(0x1E6800, 64, SystemHeap);
        PlFile[PL_FILE_HAIR] = (u32 *)_MemoryAlloc(0x19800, 64, SystemHeap);
        switch (CoreSave.getCostumeNo()) {
        case 0:
        default:
            loadPlayer(OBJ_ID_PL00);
            break;
        case 1:
            loadPlayer(OBJ_ID_PL02);
            break;
        case 2:
            loadPlayer(OBJ_ID_PL05);
            break;
        case 3:
            loadPlayer(OBJ_ID_PL0F);
            break;
        case 4:
            loadPlayer(OBJ_ID_PL07);
            break;
        case 5:
            loadPlayer(OBJ_ID_PL10);
            break;
        case 6:
            loadPlayer(OBJ_ID_PL0E);
            break;
        case 7:
            loadPlayer(OBJ_ID_PL11);
            break;
        }
    }
    bitOn(&Sys.m_Flag584, cSys::FLAG584_PL_FILE);
    bitOn(&Sys.m_Flag584, cSys::FLAG584_PL_BODY);
    bitOff(&Sys.m_Flag584, cSys::FLAG584_LOADING);
    GlobalTask.m_pTask->exit();
}

void loadPlayer(eObjId id) {
    char name[12];
    eObjId hairId = OBJ_ID_PL01;
    eDvdId dvdId;

    switch (id) {
    case OBJ_ID_PL00:
        break;
    case OBJ_ID_PL09:
        hairId = OBJ_ID_PL0A;
        break;
    case OBJ_ID_PL05:
    case OBJ_ID_PL0F:
        hairId = OBJ_ID_PL06;
        break;
    case OBJ_ID_PL07:
    case OBJ_ID_PL10:
        hairId = OBJ_ID_PL08;
        break;
    case OBJ_ID_PL0E:
    case OBJ_ID_PL11:
        hairId = OBJ_ID_PL12;
        break;
    }
    FileNameFromObjId(name, id);
    Dir.getFileSize(name);
    dvdId = Dvd.Read(name, PlFile[PL_FILE_BODY], DVD_ID_NONE, 0, 0, 0);
    Dvd.CheckSleep(dvdId);
    FileNameFromObjId(name, hairId);
    Dir.getFileSize(name);
    Dvd.Read(name, PlFile[PL_FILE_HAIR], dvdId, 0, 0, 0);
    Dvd.CheckSleep(dvdId);
}

void BootMovieTask() {
    int no = Movie.Start(0, true);

    while (Movie.GetStatus(no) != 0) {
        GlobalTask.sleep(1);
    }
    Movie.Stop(no);
    GlobalTask.execute(gameTask, 0);
    GlobalTask.execute(LoadPlayerTask, 3);
    GlobalTask.m_pTask->exit();
}

void drawScaledPicture() {
    u64 *pPacket = (u64 *)Gp_alloc(0xA10);
    if (pPacket == NULL) {
        return;
    }
    u64 *p = pPacket;
    int centerX = 0x800;

    *p++ = DMA_TAG_CNT | 0xA0;
    *p++ = (u64)(VIF1_DIRECT | 0xA0) << 32;
    *p++ = SCE_GIF_SET_TAG(0x9F, 1, 0, 0, SCE_GIF_PACKED, 1);
    *p++ = SCE_GIF_PACKED_AD;
    PUT_REG(p, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_2);
    PUT_REG(p, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2, SCE_GS_PRIM);
    PUT_REG(p, 0xFF, SCE_GS_TEXFLUSH);
    PUT_REG(p, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_OUT_W / 64, SCE_GS_PSMCT32, 0), SCE_GS_FRAME_2);
    PUT_REG(p, SCE_GS_SET_TEX0(DISP_TEX_ADDR, DISPLAY_W / 64, SCE_GS_PSMCT32, 9, DISPLAY_TEX_TW, 0, 1, 0, 0, 1, 0, 2), SCE_GS_TEX0_2);
    PUT_REG(p, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_2);
    PUT_REG(p, SCE_GS_SET_CLAMP(2, 2, 1, DISPLAY_W - 1, 0, DISPLAY_H - 1), SCE_GS_CLAMP_2);
    PUT_REG(p, SCE_GS_SET_ALPHA(2, 2, 2, 0, 0x80), SCE_GS_ALPHA_2);
    PUT_REG(p, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, PACKET_Q_ONE), SCE_GS_RGBAQ);
    for (int i = 0; i < DISPLAY_OUT_W / 64; i++) {
        PUT_REG(p, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_OUT_H - 1), SCE_GS_SCISSOR_2);
        PUT_REG(p, SCE_GS_SET_UV(i * (DISPLAY_W << 4) / DISPLAY_OUT_W * 64 + 8, 8), SCE_GS_UV);
        PUT_REG(p, SCE_GS_SET_XYZ((i * 64 + centerX - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF), SCE_GS_XYZ3);
        PUT_REG(p, SCE_GS_SET_UV((i + 1) * (DISPLAY_W << 4) / DISPLAY_OUT_W * 64 + 8, DISPLAY_H * 16 + 8), SCE_GS_UV);
        PUT_REG(p, SCE_GS_SET_XYZ(((i + 1) * 64 + centerX - DISPLAY_W / 2) * 16, (DISPLAY_TOP + DISPLAY_OUT_H) * 16, 0xFFFF), SCE_GS_XYZ2);
    }
    PUT_REG(p, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2, SCE_GS_PRIM);
    PUT_REG(p, 0xFF, SCE_GS_TEXFLUSH);
    PUT_REG(p, SCE_GS_SET_FRAME(DISP_TEX_ADDR / 32, DISPLAY_OUT_W / 64, SCE_GS_PSMCT32, 0), SCE_GS_FRAME_2);
    PUT_REG(p, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_OUT_W / 64, SCE_GS_PSMCT32, 9, DISPLAY_TEX_TW, 0, 0, 0, 0, 1, 0, 2), SCE_GS_TEX0_2);
    PUT_REG(p, 0, SCE_GS_TEX1_2);
    PUT_REG(p, SCE_GS_SET_CLAMP(2, 2, 1, DISPLAY_OUT_W - 1, 0, DISPLAY_OUT_H - 1), SCE_GS_CLAMP_2);
    PUT_REG(p, SCE_GS_SET_RGBAQ(FLICKER_RATE, FLICKER_RATE, FLICKER_RATE, 0x80, PACKET_Q_ONE), SCE_GS_RGBAQ);
    PUT_REG(p, SCE_GS_SET_ALPHA(0, 1, 2, 1, 0x80), SCE_GS_ALPHA_2);
    for (int i = 0; i < DISPLAY_OUT_W / 64; i++) {
        PUT_REG(p, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_OUT_H - 1), SCE_GS_SCISSOR_2);
        PUT_REG(p, SCE_GS_SET_UV(i * 64 * 16 + 8, 8), SCE_GS_UV);
        PUT_REG(p, SCE_GS_SET_XYZ((i * 64 + centerX - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF), SCE_GS_XYZ3);
        PUT_REG(p, SCE_GS_SET_UV((i + 1) * 64 * 16 + 8, DISPLAY_OUT_H * 16 + 8), SCE_GS_UV);
        PUT_REG(p, SCE_GS_SET_XYZ(((i + 1) * 64 + centerX - DISPLAY_W / 2) * 16, (DISPLAY_TOP + DISPLAY_OUT_H) * 16, 0xFFFF), SCE_GS_XYZ2);
    }
    PUT_REG(p, SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80), SCE_GS_ALPHA_2);
    PUT_REG(p, SCE_GS_SET_RGBAQ((0x80 - FLICKER_RATE) / 2, (0x80 - FLICKER_RATE) / 2, (0x80 - FLICKER_RATE) / 2, 0x80, PACKET_Q_ONE), SCE_GS_RGBAQ);
    for (int i = 0; i < DISPLAY_OUT_W / 64; i++) {
        PUT_REG(p, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_OUT_H - 1), SCE_GS_SCISSOR_2);
        PUT_REG(p, SCE_GS_SET_UV(i * 64 * 16 + 8, 8), SCE_GS_UV);
        PUT_REG(p, SCE_GS_SET_XYZ((i * 64 + centerX - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16 - FLICKER_OFS, 0xFFFF), SCE_GS_XYZ3);
        PUT_REG(p, SCE_GS_SET_UV((i + 1) * 64 * 16 + 8, DISPLAY_OUT_H * 16 + 8), SCE_GS_UV);
        PUT_REG(p, SCE_GS_SET_XYZ(((i + 1) * 64 + centerX - DISPLAY_W / 2) * 16, (DISPLAY_TOP + DISPLAY_OUT_H) * 16 - FLICKER_OFS, 0xFFFF), SCE_GS_XYZ2);
    }
    for (int i = 0; i < DISPLAY_OUT_W / 64; i++) {
        PUT_REG(p, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_OUT_H - 1), SCE_GS_SCISSOR_2);
        PUT_REG(p, SCE_GS_SET_UV(i * 64 * 16 + 8, 8), SCE_GS_UV);
        PUT_REG(p, SCE_GS_SET_XYZ((i * 64 + centerX - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16 + FLICKER_OFS, 0xFFFF), SCE_GS_XYZ3);
        PUT_REG(p, SCE_GS_SET_UV((i + 1) * 64 * 16 + 8, DISPLAY_OUT_H * 16 + 8), SCE_GS_UV);
        PUT_REG(p, SCE_GS_SET_XYZ(((i + 1) * 64 + centerX - DISPLAY_W / 2) * 16, (DISPLAY_TOP + DISPLAY_OUT_H) * 16 + FLICKER_OFS, 0xFFFF), SCE_GS_XYZ2);
    }
    OtManager.add((eOtType)9, 1, pPacket);
}

void bootStep1() {
}

void bootStep2() {
}

void bootStep3() {
}

void bootStep4() {
}

void bootStep5() {
}
