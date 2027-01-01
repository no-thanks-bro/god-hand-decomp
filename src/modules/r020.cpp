#include <new>
#include "Sys.h"
#include "bg_mode.h"
#include "bit.h"
#include "cCoreSave.h"
#include "cDvd.h"
#include "cDoor.h"
#include "cE3.h"
#include "cHeap.h"
#include "cIDBase.h"
#include "cIDManager.h"
#include "cMovie.h"
#include "cRoomSave.h"
#include "cSaveLoad.h"
#include "cScenario.h"
#include "cSnd.h"
#include "cSubScr.h"
#include "cTaskManager.h"
#include "capVu0.h"
#include "classFADE.h"
#include "memory.h"
#include "pad.h"
#include "types.h"
#include "vec.h"

/* sounds of SE_BLK_CORE: the title has others than the menus */
enum {
    SE_LOGO = 45,
    SE_TITLE_CANCEL = 0x15E, /* also what cannot be chosen */
    SE_TITLE_DECIDE = 0x160,
    SE_TITLE_CURSOR = 0x161
};

/* and of SE_BLK_ROOM */
enum {
    SE_TITLE_START = 0,
    SE_TITLE_LEVEL = 10, /* one for each level */
    SE_TITLE_LOAD = 15
};

/* the buttons that go on */
#define KEY_TITLE_DECIDE (KEY_MENU_DECIDE | 0x0000008000000000UL)
#define KEY_LOGO_SKIP (KEY_TITLE_DECIDE | KEY_MENU_CANCEL)

/* The start of the game: the logos of the makers, then the title with its two menus. */
class cR020 {
public:
    /* m_Rno0 */
    enum {
        MODE_WAIT,
        MODE_LOGO,
        MODE_DEMO,
        MODE_TITLE,
        MODE_JUMP,
        MODE_END /* the next room is on its way */
    };
    /* m_Rno1 in MODE_TITLE */
    enum {
        TITLE_INIT,
        TITLE_PRESS_WAIT,
        TITLE_GAME_SEL,
        TITLE_LEVEL_SEL,
        TITLE_EXIT,
        TITLE_LOOP
    };
    enum { /* m_Rno1 in MODE_WAIT */
        WAIT_INIT,
        WAIT_TIME
    };
    enum { /* m_Rno1 in MODE_LOGO: three logos, each of them comes, stays and goes */
        LOGO_INIT,
        LOGO_INIT_FADE,
        LOGO_0 = 10,
        LOGO_0_IN,
        LOGO_0_STAY,
        LOGO_0_OUT,
        LOGO_1 = 30,
        LOGO_1_IN,
        LOGO_1_STAY,
        LOGO_1_OUT,
        LOGO_2 = 40,
        LOGO_2_IN,
        LOGO_2_STAY,
        LOGO_2_OUT
    };
    enum { /* m_Rno2 in TITLE_INIT */
        INIT_START,
        INIT_FADE
    };
    enum { /* m_Rno2 in TITLE_PRESS_WAIT */
        PRESS_INIT,
        PRESS_WAIT,
        PRESS_FLASH,
        PRESS_FLASH_WAIT,
        PRESS_LEAVE
    };
    enum { /* m_Rno2 in TITLE_GAME_SEL */
        GAME_SEL_INIT,
        GAME_SEL_WAIT,
        GAME_SEL_MOVE,
        GAME_SEL_MOVE_END,
        GAME_SEL_NEW = 10,
        GAME_SEL_NEW_END,
        GAME_SEL_LOAD = 20,
        GAME_SEL_LOAD_FADE,
        GAME_SEL_LOAD_OPEN,
        GAME_SEL_LOAD_WAIT,
        GAME_SEL_LOAD_BACK,
        GAME_SEL_OPTION = 30,
        GAME_SEL_OPTION_OPEN,
        GAME_SEL_OPTION_WAIT
    };
    enum { /* m_Rno2 in TITLE_LEVEL_SEL */
        LEVEL_SEL_INIT,
        LEVEL_SEL_WAIT,
        LEVEL_SEL_MOVE,
        LEVEL_SEL_MOVE_END,
        LEVEL_SEL_DECIDE = 5
    };
    enum { /* m_Rno2 in TITLE_EXIT */
        EXIT_INIT,
        EXIT_FLASH,
        EXIT_FADE,
        EXIT_END
    };
    enum { /* m_Rno2 in TITLE_LOOP */
        LOOP_INIT,
        LOOP_FADE
    };
    enum { /* m_Rno2 in PlayMovie */
        MOVIE_START,
        MOVIE_WAIT
    };
    enum { /* m_LoopKind */
        LOOP_KIND_LOGO = 1,
        LOOP_KIND_START = 2
    };
    /* m_Mode */
    enum {
        GAME_NEW,
        GAME_LOAD,
        GAME_OPTION,
        GAME_NUM
    };
    enum {
        LEVEL_EASY,
        LEVEL_NORMAL,
        LEVEL_HARD,
        LEVEL_NUM
    };
    /* m_Level, how a line of the menus is drawn */
    enum {
        LINE_NORMAL,
        LINE_LIGHT,
        LINE_MOVE,
        LINE_NUM
    };
    /* m_TitleFlag */
    enum {
        TITLE_FLAG_PRESS_BLINK = 1,
        TITLE_FLAG_PRESS_FLASH = 2
    };
    /* m_Id */
    enum {
        ID_TITLE = 0,
        ID_PRESS = 1,
        ID_LEVEL = 2,
        ID_PRESS_LIGHT = 3,
        ID_PRESS_FLASH = 4,
        ID_PRESS_BLINK = 5,
        ID_TITLE_LIGHT = 6,
        ID_EXIT_AFTER = 7,
        ID_EXIT = 8,
        ID_E3 = 10,
        ID_LEVEL_HARD_CLOSED = 11, /* each level has three parts, LINE_... */
        ID_LOGO = 16,
        ID_LOGO_FIRST = 17,
        ID_LEVEL_EASY = 32,
        ID_LEVEL_NORMAL = 35,
        ID_LEVEL_HARD = 38,
        ID_MODE = 48,
        ID_MODE_LIGHT = 49, /* these three for each line of the menu */
        ID_MODE_NORMAL = 50,
        ID_MODE_MOVE = 51
    };
    enum { /* the textures of ID_LOGO */
        TEX_LOGO_1 = 6,
        TEX_LOGO_2 = 7
    };

    void Initialize();
    void Quit();
    void Move();
    void MoveJump();
    void MoveWait();
    void MoveTitle();
    void TitleID();
    void titleInit();
    void titlePressWait();
    void titleGameSel();
    void titleLevelSel();
    void titleExit();
    void titleLoop();
    void MoveLogo();
    void MoveDemo();
    int PlayMovie(int no); /* 1: it is over */
    void SetPos_ModeID(int no);
    void SetPos_LevelID(int no);

    void setRno(u8 no0, u8 no1, u8 no2, u8 no3) {
        m_Rno0 = no0;
        m_Rno1 = no1;
        m_Rno2 = no2;
        m_Rno3 = no3;
    }
    void setDispId(int no, bool isDisp) { m_Id.getIDWork(no)->setFlag(cIDWork::FLAG_HIDE_FAMILY, !isDisp); }
    cIDWork *getWork(const int &id) { return m_Id.getIDWork(id); }
    void setAng(f32 &ang, f32 value) { ang = value; }
    void setIdScale(int no, f32 scale) { m_Id.getIDWork(no)->m_ScaleX = scale; }
    void setIdAlpha(int no, u8 alpha) { m_Id.getIDWork(no)->setAlpha(alpha); }
    bool isHardOpen() { return bitCk(&Sys.m_Flag584, cSys::FLAG584_CLEAR_NORMAL); }

    u8 m_Rno0;                           /* 0x00 */
    u8 m_Rno1;                           /* 0x01 */
    u8 m_Rno2;                           /* 0x02 */
    u8 m_Rno3;                           /* 0x03 */
    u32 m_TitleFlag;                     /* 0x04 */
    int m_Timer;                         /* 0x08 */
    int m_LoopKind;                      /* 0x0C GUESS: the name; LOOP_KIND_... */
    int m_MovieNo;                       /* 0x10 */
    int m_Mode;                          /* 0x14 the line of the first menu */
    int m_ModeOld;                       /* 0x18 */
    int m_Level;                         /* 0x1C the line of the second one */
    int m_LevelOld;                      /* 0x20 */
    u8 m_IsSkip;                         /* 0x24 a button was pressed while the logo came */
    u8 m_IsFade;                         /* 0x25 */
    f32 m_PressAng;                      /* 0x28 the light of a part is the sine of these angles */
    f32 m_TitleAng;                      /* 0x2C */
    f32 m_LevelAng[LEVEL_NUM];           /* 0x30 */
    f32 m_MoveX;                         /* 0x3C the other lines leave with it */
    f32 m_ModeAng[GAME_NUM];             /* 0x40 */
    int m_Unknown4c;                     /* 0x4C */
    int m_LevelId[LEVEL_NUM * LINE_NUM]; /* 0x50 */
    cIDBase m_Id;                        /* 0x80 */
    u32 *m_pIdFile;                      /* 0xD0 */
    int m_JumpNo;                        /* 0xD4 */
    u16 m_JumpRoom;                      /* 0xD8 */
    cRoomJump m_Jump;                    /* 0xDC */
};

static cR020 *pRoom;

void R020End();

void R020Init() {
    Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
    pRoom = new cR020;
    pRoom->Initialize();
    g_Sce->SetRoomExitFunc((void *)R020End, 0);
}

void R020Move() {
    pRoom->Move();
}

void R020End() {
    pRoom->Quit();
    delete pRoom;
}

void cR020::Initialize() {
    bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_TITLE);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_PL);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_EM);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_OM);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_EFFECT);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_MESSAGE);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_TIME);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_COCKPIT);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_LIGHT);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_MODEL);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_PL);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_EM);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_OM);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_EFFECT);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
    bitOn(Sys.m_StopFlag2, cSys::STOP_PAD2);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_FILTER);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_SCROLL);
    Sys.m_Pad[0].m_StickToCross = 1;

    char path[64];
    IDManager->getLocalFileName(path, "idtitlecore", -1);
    Dvd.CheckWait(Dvd.ReadAlloc(path, (void **)&m_pIdFile, RoomHeap, DVD_ID_NONE, 0, 0, 0));
    IDSys->pManager->setIDData(ID_DATA_TITLE, m_pIdFile);
    m_Id.initialize(ID_DATA_TITLE, ID_NO_NONE);
    m_Id.setDispFamily(ID_TITLE, false);
    m_Id.setDispFamily(ID_PRESS, false);
    m_Id.setDispFamily(ID_LEVEL, false);
    m_Id.setDispFamily(ID_MODE, false);
    setDispId(ID_LOGO, false);
    setDispId(ID_LOGO_FIRST, false);
    CoreSave.gameInit();
    m_LevelOld = m_Level = CoreSave.getGameDifficulty();
    if (flagTest(&Sys.m_Flag584, cSys::FLAG584_MC_FILE)) {
        m_Mode = GAME_LOAD;
    } else {
        m_Mode = GAME_NEW;
    }
    m_ModeOld = m_Mode;
    m_LevelId[LEVEL_EASY * LINE_NUM + LINE_NORMAL] = ID_LEVEL_EASY + LINE_NORMAL;
    m_LevelId[LEVEL_EASY * LINE_NUM + LINE_LIGHT] = ID_LEVEL_EASY + LINE_LIGHT;
    m_LevelId[LEVEL_EASY * LINE_NUM + LINE_MOVE] = ID_LEVEL_EASY + LINE_MOVE;
    m_LevelId[LEVEL_NORMAL * LINE_NUM + LINE_NORMAL] = ID_LEVEL_NORMAL + LINE_NORMAL;
    m_LevelId[LEVEL_NORMAL * LINE_NUM + LINE_LIGHT] = ID_LEVEL_NORMAL + LINE_LIGHT;
    m_LevelId[LEVEL_NORMAL * LINE_NUM + LINE_MOVE] = ID_LEVEL_NORMAL + LINE_MOVE;
    if (isHardOpen()) {
        m_LevelId[LEVEL_HARD * LINE_NUM + LINE_NORMAL] = ID_LEVEL_HARD + LINE_NORMAL;
        m_LevelId[LEVEL_HARD * LINE_NUM + LINE_LIGHT] = ID_LEVEL_HARD + LINE_LIGHT;
        m_LevelId[LEVEL_HARD * LINE_NUM + LINE_MOVE] = ID_LEVEL_HARD + LINE_MOVE;
    } else {
        m_LevelId[LEVEL_HARD * LINE_NUM + LINE_NORMAL] = ID_LEVEL_HARD_CLOSED + LINE_NORMAL;
        m_LevelId[LEVEL_HARD * LINE_NUM + LINE_LIGHT] = ID_LEVEL_HARD_CLOSED + LINE_LIGHT;
        m_LevelId[LEVEL_HARD * LINE_NUM + LINE_MOVE] = ID_LEVEL_HARD_CLOSED + LINE_MOVE;
    }
    Snd.BgmEventSet(BGM_REQ_0, 0, 0);
    m_JumpRoom = 0x100;
    m_LoopKind = LOOP_KIND_START;
    m_JumpNo = 0;
    m_Jump.setTblAddr(Sys.m_pRoomJumpTbl);
    if (!bitCk(&Sys.m_Flag584, cSys::FLAG584_LOGO)) {
        setRno(MODE_LOGO, 0, 0, 0);
        bitOn(Sys.m_Flag584, cSys::FLAG584_LOGO);
    } else {
        setRno(MODE_WAIT, 0, 0, 0);
    }
}

void cR020::Quit() {
    bitOff(Sys.m_Flag5e4[0], cSys::FLAG5E4_TITLE);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_MODEL);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_PL);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_EM);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_OM);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_EFFECT);
    bitOff(Sys.m_StopFlag2, cSys::STOP_PAD2);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_FILTER);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_SCROLL);
    Sys.m_Pad[0].m_StickToCross = 0;
    m_Id.release();
    IDManager->releaseIDData(ID_DATA_TITLE);
    if (m_pIdFile) {
        cHeap::owner(m_pIdFile)->free(m_pIdFile);
    }
}

void cR020::Move() {
    bitOn(Sys.m_StopFlag[0], cSys::STOP_PL);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_EM);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_OM);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_EFFECT);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_MESSAGE);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_TIME);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_COCKPIT);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_LIGHT);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_MODEL);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_PL);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_EM);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_OM);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_EFFECT);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
    bitOn(Sys.m_StopFlag2, cSys::STOP_PAD2);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_FILTER);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_SCROLL);
    switch (m_Rno0) {
    case MODE_WAIT:
        MoveWait();
        break;
    case MODE_LOGO:
        MoveLogo();
        break;
    case MODE_DEMO:
        MoveDemo();
        break;
    case MODE_TITLE:
        MoveTitle();
        break;
    case MODE_JUMP:
        MoveJump();
        break;
    case MODE_END:
        break;
    }
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
        g_E3.menu();
    }
}

void cR020::MoveJump() {
    while (!bitCk(&Sys.m_Flag584, cSys::FLAG584_PL_FILE)) {
        GlobalTask.sleep(1);
    }
    switch (m_Level) {
    case LEVEL_EASY:
        CoreSave.setGameDifficulty(DIFFICULTY_EASY);
        CoreSave.gameInit();
        break;
    case LEVEL_NORMAL:
        CoreSave.setGameDifficulty(DIFFICULTY_NORMAL);
        CoreSave.gameInit();
        break;
    case LEVEL_HARD:
        CoreSave.setGameDifficulty(DIFFICULTY_HARD);
        CoreSave.gameInit();
        break;
    }
    cVec pos;
    m_Jump.setNextPos(m_JumpRoom, m_JumpNo, &pos);
    f32 angY = pos.w;
    Sys.m_Unknown5A8[0] = m_JumpNo;
    Sce()->beginRoomJump(m_JumpRoom, pos, angY, DOOR_JUMP::KIND_DIRECT, 0, 1);
    setRno(MODE_END, 0, 0, 0);
}

void cR020::MoveWait() {
    switch (m_Rno1) {
    case WAIT_INIT:
        if (!bitCk(&Sys.m_Flag584, cSys::FLAG584_LOGO)) {
            setRno(MODE_LOGO, 0, 0, 0);
            bitOn(Sys.m_Flag584, cSys::FLAG584_LOGO);
            break;
        }
        m_Timer = 40;
        setRno(m_Rno0, m_Rno1 + 1, 0, 0);
    case WAIT_TIME:
        if (--m_Timer < 0) {
            setRno(MODE_TITLE, TITLE_INIT, 0, 0);
        }
        break;
    }
}

void cR020::MoveTitle() {
    switch (m_Rno1) {
    case TITLE_INIT:
        titleInit();
        break;
    case TITLE_PRESS_WAIT:
        titlePressWait();
        break;
    case TITLE_GAME_SEL:
        titleGameSel();
        break;
    case TITLE_LEVEL_SEL:
        titleLevelSel();
        break;
    case TITLE_EXIT:
        titleExit();
        break;
    case TITLE_LOOP:
        titleLoop();
        break;
    }
    TitleID();
}

void cR020::TitleID() {
    if (m_TitleFlag & TITLE_FLAG_PRESS_BLINK) {
        m_PressAng += 3.5f;
        if (m_PressAng > 160.0f) {
            m_PressAng = 20.0f;
        }
        m_Id.getIDWork(ID_PRESS_BLINK)->m_Color.c.a = (int)(capVu0Sin(RAD(m_PressAng)) * 96.0f);
    } else if (m_TitleFlag & TITLE_FLAG_PRESS_FLASH) {
        m_Id.getIDWork(ID_PRESS_FLASH)->m_Color.c.a = (int)(capVu0Sin(RAD(m_PressAng)) * 192.0f);
    } else {
        m_Id.getIDWork(ID_PRESS_FLASH)->m_Color.c.a = 255;
    }
    m_Id.getIDWork(ID_EXIT)->m_Color.c.a = (int)(capVu0Sin(RAD(m_PressAng)) * 96.0f);
    m_Id.getIDWork(ID_PRESS_LIGHT)->m_Color.c.a = (int)(capVu0Sin(RAD(m_PressAng)) * 192.0f);
    m_Id.getIDWork(ID_EXIT_AFTER)->m_Color.c.a = (int)(capVu0Sin(RAD(m_PressAng)) * 160.0f);
    m_Id.getIDWork(ID_LEVEL_EASY + LINE_LIGHT)->m_Color.c.a = (int)(capVu0Sin(RAD(m_LevelAng[LEVEL_EASY])) * 128.0f);
    m_Id.getIDWork(ID_LEVEL_NORMAL + LINE_LIGHT)->m_Color.c.a = (int)(capVu0Sin(RAD(m_LevelAng[LEVEL_NORMAL])) * 128.0f);
    m_Id.getIDWork(ID_LEVEL_HARD + LINE_LIGHT)->m_Color.c.a = (int)(capVu0Sin(RAD(m_LevelAng[LEVEL_HARD])) * 128.0f);
    m_Id.getIDWork(ID_LEVEL_HARD_CLOSED + LINE_LIGHT)->m_Color.c.a = (int)(capVu0Sin(RAD(m_LevelAng[LEVEL_HARD])) * 128.0f);
    m_Id.getIDWork(ID_MODE_LIGHT + GAME_NEW * 3)->m_Color.c.a = (int)(capVu0Sin(RAD(m_ModeAng[GAME_NEW])) * 128.0f);
    m_Id.getIDWork(ID_MODE_LIGHT + GAME_LOAD * 3)->m_Color.c.a = (int)(capVu0Sin(RAD(m_ModeAng[GAME_LOAD])) * 128.0f);
    m_Id.getIDWork(ID_MODE_LIGHT + GAME_OPTION * 3)->m_Color.c.a = (int)(capVu0Sin(RAD(m_ModeAng[GAME_OPTION])) * 128.0f);
    if (m_Rno1 != TITLE_EXIT) {
        m_TitleAng += 2.0f;
        if (m_TitleAng > 180.0f) {
            m_TitleAng = 0.0f;
        }
    }
    m_Id.getIDWork(ID_TITLE_LIGHT)->m_Color.c.a = (int)(capVu0Sin(RAD(m_TitleAng)) * 255.0f);
    m_Id.move();
    m_Id.trans();
}

void cR020::titleInit() {
    switch (m_Rno2) {
    case INIT_START:
        m_Timer = 0;
        m_PressAng = 0.0f;
        m_TitleAng = 0.0f;
        m_Id.setDispFamily(ID_TITLE, true);
        m_Id.setDispFamily(ID_PRESS, true);
        setDispId(ID_PRESS_LIGHT, false);
        setDispId(ID_PRESS_FLASH, false);
        setDispId(ID_EXIT_AFTER, false);
        setDispId(ID_EXIT, false);
        m_Id.getIDWork(ID_PRESS_BLINK)->m_Color.c.a = 255;
        m_Id.getIDWork(ID_TITLE_LIGHT)->m_Color.c.a = 255;
        if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
            setDispId(ID_E3, true);
        } else {
            setDispId(ID_E3, false);
        }
        Snd.BgmEventStart(BGM_REQ_0, 0, 0);
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0x80808080, 0, 15);
        setRno(m_Rno0, m_Rno1 + 1, 0, 0);
        m_TitleFlag = 0;
    case INIT_FADE:
        if ((Fade.status() & FADE_ON) && (Fade.status() & FADE_END)) {
            setRno(m_Rno0, m_Rno1, INIT_FADE, 0);
        }
        break;
    }
}

void cR020::titlePressWait() {
    switch (m_Rno2) {
    case PRESS_INIT:
        m_Id.setDispFamily(ID_TITLE, true);
        m_Id.setDispFamily(ID_PRESS, true);
        m_Id.setDispFamily(ID_LEVEL, false);
        setDispId(ID_PRESS_LIGHT, false);
        setDispId(ID_PRESS_FLASH, false);
        setDispId(ID_EXIT_AFTER, false);
        setDispId(ID_EXIT, false);
        if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
            setDispId(ID_E3, true);
        } else {
            setDispId(ID_E3, false);
        }
        m_Id.getIDWork(ID_E3)->m_Layer = 0;
        m_Id.getIDWork(ID_EXIT)->m_Layer = 0;
        m_Id.getIDWork(ID_TITLE_LIGHT)->m_Layer = 0;
        m_Id.getIDWork(ID_EXIT_AFTER)->m_Layer = 0;
        m_TitleFlag |= TITLE_FLAG_PRESS_BLINK;
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case PRESS_WAIT:
        if (Sys.m_Key.m_On) {
            m_Timer = 0;
        }
        if (Sys.m_Key.m_Push & KEY_TITLE_DECIDE) {
            setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
        }
        break;
    case PRESS_FLASH:
        m_Timer = 0;
        m_PressAng = 140.0f;
        m_Id.getIDWork(ID_PRESS_LIGHT)->m_Y = 150.0f;
        setDispId(ID_PRESS_FLASH, true);
        setDispId(ID_PRESS_BLINK, true);
        setDispId(ID_PRESS_LIGHT, false);
        m_Id.getIDWork(ID_PRESS_LIGHT)->m_Color.c.a = (int)(capVu0Sin(RAD(m_PressAng)) * 192.0f);
        m_TitleFlag &= ~TITLE_FLAG_PRESS_BLINK;
        m_TitleFlag |= TITLE_FLAG_PRESS_FLASH;
        Snd.SeCall(SE_BLK_CORE, SE_TITLE_DECIDE, -1, -1, 0, 0);
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case PRESS_FLASH_WAIT:
        if (++m_Timer > 5) {
            m_PressAng = 140.0f;
            setDispId(ID_PRESS_LIGHT, true);
            setDispId(ID_PRESS_FLASH, false);
            setDispId(ID_PRESS_BLINK, false);
            setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
        }
        break;
    case PRESS_LEAVE:
        m_Id.getIDWork(ID_PRESS_LIGHT)->m_Y -= 20.0f;
        m_PressAng += 15.0f;
        if (m_PressAng >= 180.0f) {
            m_PressAng = 0.0f;
            m_TitleFlag &= ~TITLE_FLAG_PRESS_FLASH;
            m_Id.setDispFamily(ID_PRESS, false);
            setRno(m_Rno0, TITLE_GAME_SEL, 0, 0);
        }
        break;
    }
}

void cR020::titleGameSel() {
    int i;

    switch (m_Rno2) {
    case GAME_SEL_INIT:
        SetPos_ModeID(m_Mode);
        m_Id.setDispFamily(ID_MODE, true);
        for (i = 0; i < GAME_NUM; i++) {
            if (i == m_Mode) { /* both branches do the same */
                m_ModeAng[i] = 0.0f;
            } else {
                m_ModeAng[i] = 0.0f;
            }
            setDispId(ID_MODE_NORMAL + i * 3, false);
            setDispId(ID_MODE_LIGHT + i * 3, true);
            setDispId(ID_MODE_MOVE + i * 3, false);
        }
        m_Timer = 0;
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case GAME_SEL_WAIT:
        m_ModeOld = m_Mode;
        for (i = 0; i < GAME_NUM; i++) {
            if (m_Mode == i) {
                m_ModeAng[i] += 3.0f;
                if (m_ModeAng[i] > 160.0f) {
                    m_ModeAng[i] = 15.0f;
                }
            } else {
                m_ModeAng[i] += 1.0f;
                if (m_ModeAng[i] > 15.0f) {
                    m_ModeAng[i] = 15.0f;
                }
            }
        }
        if (Sys.m_Key.m_Onon & KEY_CURSOR_LEFT) {
            m_Mode--;
            if (m_Mode < 0) {
                m_Mode = GAME_NUM - 1;
            }
            Snd.SeCall(SE_BLK_CORE, SE_TITLE_CURSOR, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Onon & KEY_CURSOR_RIGHT) {
            m_Mode++;
            if (m_Mode >= GAME_NUM) {
                m_Mode = 0;
            }
            Snd.SeCall(SE_BLK_CORE, SE_TITLE_CURSOR, -1, -1, 0, 0);
        } else {
            if (++m_Timer > 3 && (Sys.m_Key.m_Push & KEY_TITLE_DECIDE)) {
                if (m_Mode == GAME_NEW) {
                    setRno(m_Rno0, m_Rno1, GAME_SEL_NEW, 0);
                } else if (m_Mode == GAME_LOAD) {
                    setRno(m_Rno0, m_Rno1, GAME_SEL_LOAD, 0);
                } else {
                    setRno(m_Rno0, m_Rno1, GAME_SEL_OPTION, 0);
                }
                Snd.SeCall(SE_BLK_CORE, SE_TITLE_DECIDE, -1, -1, 0, 0);
                break;
            }
            if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
                m_Id.setDispFamily(ID_MODE, false);
                setRno(m_Rno0, TITLE_PRESS_WAIT, 0, 0);
                Snd.SeCall(SE_BLK_CORE, SE_TITLE_CANCEL, -1, -1, 0, 0);
                break;
            }
        }
        if (m_ModeOld != m_Mode) {
            for (i = 0; i < GAME_NUM; i++) {
                setDispId(ID_MODE_NORMAL + i * 3, false);
                setDispId(ID_MODE_LIGHT + i * 3, false);
                setDispId(ID_MODE_MOVE + i * 3, true);
                if (i == m_ModeOld) {
                    setIdAlpha(ID_MODE_MOVE + i * 3, 80);
                    setIdScale(ID_MODE_MOVE + i * 3, 1.0f);
                } else {
                    setIdAlpha(ID_MODE_MOVE + i * 3, 48);
                    setIdScale(ID_MODE_MOVE + i * 3, 0.72f);
                }
            }
            if (m_Id.getIDWork(ID_MODE_LIGHT + m_Mode * 3)->m_X < m_Id.getIDWork(ID_MODE_LIGHT + m_ModeOld * 3)->m_X) {
                m_MoveX = 40.0f;
            } else {
                m_MoveX = -40.0f;
            }
            setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
        }
        break;
    case GAME_SEL_MOVE:
        for (i = 0; i < GAME_NUM; i++) {
            if (i != m_ModeOld) {
                m_Id.getIDWork(ID_MODE_MOVE + i * 3)->m_X += m_MoveX;
            }
        }
        m_Id.getIDWork(ID_MODE_MOVE + m_ModeOld * 3)->m_ScaleX += 0.15f;
        if (m_Id.getIDWork(ID_MODE_MOVE + m_ModeOld * 3)->m_ScaleX > 1.2f) {
            SetPos_ModeID(m_Mode);
            for (i = 0; i < GAME_NUM; i++) {
                if (i == m_Mode) {
                    setDispId(ID_MODE_LIGHT + i * 3, false);
                    setDispId(ID_MODE_MOVE + i * 3, true);
                    setIdScale(ID_MODE_MOVE + i * 3, 1.2f);
                } else {
                    setDispId(ID_MODE_LIGHT + i * 3, true);
                    setDispId(ID_MODE_MOVE + i * 3, false);
                }
            }
            setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
        }
        break;
    case GAME_SEL_MOVE_END:
        m_Id.getIDWork(ID_MODE_MOVE + m_Mode * 3)->m_ScaleX -= 0.15f;
        if (m_Id.getIDWork(ID_MODE_MOVE + m_Mode * 3)->m_ScaleX < 1.0f) {
            setDispId(ID_MODE_LIGHT + m_Mode * 3, true);
            setDispId(ID_MODE_MOVE + m_Mode * 3, false);
            for (i = 0; i < GAME_NUM; i++) {
                setIdScale(ID_MODE_MOVE + i * 3, 1.0f);
            }
            setRno(m_Rno0, m_Rno1, GAME_SEL_WAIT, 0);
        }
        break;
    case GAME_SEL_NEW: {
        int num = 0;
        for (i = 0; i < GAME_NUM; i++) {
            if (m_ModeAng[i] > 90.0f) {
                m_ModeAng[i] += 6.0f;
                if (m_ModeAng[i] >= 180.0f) {
                    m_ModeAng[i] = 180.0f;
                    num++;
                }
            } else {
                m_ModeAng[i] -= 6.0f;
                if (m_ModeAng[i] <= 0.0f) {
                    m_ModeAng[i] = 0.0f;
                    num++;
                }
            }
        }
        if (num >= GAME_NUM) {
            setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
        }
        m_Timer = 0;
        break;
    }
    case GAME_SEL_NEW_END:
        if (++m_Timer > 2) {
            m_Id.setDispFamily(ID_MODE, false);
            for (i = 0; i < GAME_NUM; i++) {
                setDispId(ID_MODE_NORMAL + i * 3, false);
                setDispId(ID_MODE_LIGHT + i * 3, false);
                setDispId(ID_MODE_MOVE + i * 3, false);
            }
            setRno(m_Rno0, TITLE_LEVEL_SEL, 0, 0);
        }
        break;
    case GAME_SEL_LOAD:
        Snd.SeCall(SE_BLK_ROOM, SE_TITLE_LOAD, -1, -1, 0, 0);
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 30);
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case GAME_SEL_LOAD_FADE:
        if (Fade.m_Status != 0 && !Fade.isEnd()) {
            break;
        }
        m_Id.setDispFamily(ID_TITLE, false);
        m_Id.setDispFamily(ID_MODE, false);
        m_Id.setDispFamily(ID_MODE, false);
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case GAME_SEL_LOAD_OPEN:
        SaveLoad->openLoad();
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case GAME_SEL_LOAD_WAIT:
        if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SAVE_LOAD)) {
            break;
        }
        if (flagTest(&Sys.m_Flag584, cSys::FLAG584_LOADED)) {
            setRno(MODE_END, 0, 0, 0);
            Sys.m_Pad[0].m_StickToCross = 0;
            break;
        }
        m_Id.setDispFamily(ID_TITLE, true);
        m_Id.setDispFamily(ID_MODE, true);
        m_Id.setDispFamily(ID_MODE, true);
        setDispId(ID_E3, false);
        for (i = 0; i < GAME_NUM; i++) {
            setDispId(ID_MODE_NORMAL + i * 3, false);
            setDispId(ID_MODE_MOVE + i * 3, false);
        }
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 20);
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case GAME_SEL_LOAD_BACK:
        if (Fade.m_Status == 0 || Fade.isEnd()) {
            setRno(m_Rno0, m_Rno1, GAME_SEL_WAIT, 0);
        }
        break;
    case GAME_SEL_OPTION:
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case GAME_SEL_OPTION_OPEN:
        if (Fade.m_Status != 0 && !Fade.isEnd()) {
            break;
        }
        Sys.m_Pad[0].m_StickToCross = 0;
        getSubScr()->SubScrOn(SUB_SCR_OPTION_T, 0, 0);
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case GAME_SEL_OPTION_WAIT:
        if (!bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SUB_SCR) && (Fade.m_Status == 0 || Fade.isEnd())) {
            Sys.m_Pad[0].m_StickToCross = 1;
            setRno(m_Rno0, m_Rno1, GAME_SEL_WAIT, 0);
        }
        break;
    }
}

void cR020::titleLevelSel() {
    int i;

    switch (m_Rno2) {
    case LEVEL_SEL_INIT:
        SetPos_LevelID(m_Level);
        m_Id.setDispFamily(ID_LEVEL, true);
        for (i = 0; i < LEVEL_NUM; i++) {
            if (i == m_Level) { /* both branches do the same */
                setAng(m_LevelAng[i], 0.0f);
            } else {
                setAng(m_LevelAng[i], 0.0f);
            }
            setDispId(m_LevelId[i * LINE_NUM + LINE_NORMAL], true);
            setDispId(m_LevelId[i * LINE_NUM + LINE_LIGHT], true);
            setDispId(m_LevelId[i * LINE_NUM + LINE_MOVE], false);
        }
        m_Timer = 0;
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case LEVEL_SEL_WAIT:
        m_LevelOld = m_Level;
        for (i = 0; i < LEVEL_NUM; i++) {
            if (!isHardOpen() && m_Level == LEVEL_HARD) {
                m_LevelAng[i] += 1.0f;
                if (m_LevelAng[i] > 15.0f) {
                    m_LevelAng[i] = 15.0f;
                }
            } else if (m_Level == i) {
                m_LevelAng[i] += 3.5f;
                if (m_LevelAng[i] > 160.0f) {
                    m_LevelAng[i] = 15.0f;
                }
            } else {
                m_LevelAng[i] += 1.0f;
                if (m_LevelAng[i] > 15.0f) {
                    m_LevelAng[i] = 15.0f;
                }
            }
        }
        if (Sys.m_Key.m_Onon & KEY_CURSOR_LEFT) {
            m_Level--;
            if (m_Level < 0) {
                m_Level = LEVEL_NUM - 1;
            }
            Snd.SeCall(SE_BLK_CORE, SE_TITLE_CURSOR, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Onon & KEY_CURSOR_RIGHT) {
            m_Level++;
            if (m_Level >= LEVEL_NUM) {
                m_Level = 0;
            }
            Snd.SeCall(SE_BLK_CORE, SE_TITLE_CURSOR, -1, -1, 0, 0);
        } else {
            if (++m_Timer > 3 && (Sys.m_Key.m_Push & KEY_TITLE_DECIDE)) {
                if (!isHardOpen() && m_Level == LEVEL_HARD) {
                    Snd.SeCall(SE_BLK_CORE, SE_TITLE_CANCEL, -1, -1, 0, 0);
                } else {
                    m_LevelAng[m_Level] = 90.0f;
                    setRno(m_Rno0, m_Rno1, LEVEL_SEL_DECIDE, 0);
                }
                break;
            }
            if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
                m_Id.setDispFamily(ID_LEVEL, false);
                setRno(m_Rno0, TITLE_GAME_SEL, 0, 0);
                Snd.SeCall(SE_BLK_CORE, SE_TITLE_CANCEL, -1, -1, 0, 0);
                break;
            }
        }
        if (m_LevelOld != m_Level) {
            for (i = 0; i < LEVEL_NUM; i++) {
                setDispId(m_LevelId[i * LINE_NUM + LINE_NORMAL], false);
                setDispId(m_LevelId[i * LINE_NUM + LINE_LIGHT], false);
                setDispId(m_LevelId[i * LINE_NUM + LINE_MOVE], true);
                if (i == m_LevelOld) {
                    m_Id.getIDWork(m_LevelId[i * LINE_NUM + LINE_MOVE])->m_Color.c.a = 80;
                    m_Id.getIDWork(m_LevelId[i * LINE_NUM + LINE_MOVE])->m_ScaleX = 1.0f;
                } else {
                    m_Id.getIDWork(m_LevelId[i * LINE_NUM + LINE_MOVE])->setAlpha(48);
                    m_Id.getIDWork(m_LevelId[i * LINE_NUM + LINE_MOVE])->m_ScaleX = 0.72f;
                }
            }
            if (m_Id.getIDWork(m_LevelId[m_Level * LINE_NUM + LINE_NORMAL])->m_X < m_Id.getIDWork(m_LevelId[m_LevelOld * LINE_NUM + LINE_NORMAL])->m_X) {
                m_MoveX = 40.0f;
            } else {
                m_MoveX = -40.0f;
            }
            setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
        }
        break;
    case LEVEL_SEL_MOVE:
        for (i = 0; i < LEVEL_NUM; i++) {
            if (i != m_LevelOld) {
                m_Id.getIDWork(m_LevelId[i * LINE_NUM + LINE_MOVE])->m_X += m_MoveX;
            }
        }
        m_Id.getIDWork(m_LevelId[m_LevelOld * LINE_NUM + LINE_MOVE])->m_ScaleX += 0.15f;
        if (m_Id.getIDWork(m_LevelId[m_LevelOld * LINE_NUM + LINE_MOVE])->m_ScaleX > 1.2f) {
            SetPos_LevelID(m_Level);
            for (i = 0; i < LEVEL_NUM; i++) {
                if (i == m_Level) {
                    setDispId(m_LevelId[i * LINE_NUM + LINE_NORMAL], false);
                    setDispId(m_LevelId[i * LINE_NUM + LINE_LIGHT], false);
                    setDispId(m_LevelId[i * LINE_NUM + LINE_MOVE], true);
                    setIdScale(m_LevelId[i * LINE_NUM + LINE_MOVE], 1.2f);
                } else {
                    setDispId(m_LevelId[i * LINE_NUM + LINE_NORMAL], true);
                    setDispId(m_LevelId[i * LINE_NUM + LINE_LIGHT], true);
                    setDispId(m_LevelId[i * LINE_NUM + LINE_MOVE], false);
                }
            }
            setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
        }
        break;
    case LEVEL_SEL_MOVE_END:
        m_Id.getIDWork(m_LevelId[m_Level * LINE_NUM + LINE_MOVE])->m_ScaleX -= 0.15f;
        if (m_Id.getIDWork(m_LevelId[m_Level * LINE_NUM + LINE_MOVE])->m_ScaleX < 1.0f) {
            setDispId(m_LevelId[m_Level * LINE_NUM + LINE_NORMAL], true);
            setDispId(m_LevelId[m_Level * LINE_NUM + LINE_LIGHT], true);
            setDispId(m_LevelId[m_Level * LINE_NUM + LINE_MOVE], false);
            for (i = 0; i < LEVEL_NUM; i++) {
                setIdScale(m_LevelId[i * LINE_NUM + LINE_MOVE], 1.0f);
            }
            setRno(m_Rno0, m_Rno1, LEVEL_SEL_WAIT, 0);
        }
        break;
    case LEVEL_SEL_DECIDE:
        if (++m_Timer > 5) {
            setRno(m_Rno0, TITLE_EXIT, 0, 0);
        }
        break;
    }
    if (isHardOpen()) {
        setDispId(ID_LEVEL_HARD_CLOSED + LINE_NORMAL, false);
        setDispId(ID_LEVEL_HARD_CLOSED + LINE_LIGHT, false);
        setDispId(ID_LEVEL_HARD_CLOSED + LINE_MOVE, false);
    } else {
        setDispId(ID_LEVEL_HARD + LINE_NORMAL, false);
        setDispId(ID_LEVEL_HARD + LINE_LIGHT, false);
        setDispId(ID_LEVEL_HARD + LINE_MOVE, false);
    }
}

void cR020::titleExit() {
    switch (m_Rno2) {
    case EXIT_INIT:
        m_PressAng = 0.0f;
        m_TitleAng = 90.0f;
        setDispId(ID_PRESS_LIGHT, false);
        setDispId(ID_EXIT, true);
        m_Id.getIDWork(ID_EXIT)->m_Color.c.a = 0;
        m_Id.getIDWork(ID_EXIT)->m_Layer = 1;
        m_Id.getIDWork(ID_TITLE_LIGHT)->m_Layer = 1;
        m_Id.getIDWork(ID_EXIT_AFTER)->m_Layer = 1;
        if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
            m_Id.getIDWork(ID_E3)->m_Layer = 1;
        } else {
            m_Id.getIDWork(ID_E3)->m_Layer = 0;
        }
        Snd.SeCall(SE_BLK_ROOM, SE_TITLE_START, -1, -1, 0, 0);
        Snd.BgmEventFade(BGM_REQ_0, 60.0f, 0.0f, -1.0f);
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case EXIT_FLASH:
        m_PressAng += 15.0f;
        if (m_PressAng >= 180.0f) {
            m_IsFade = 0;
            m_PressAng = 0.0f;
            setDispId(ID_EXIT, false);
            setDispId(ID_EXIT_AFTER, true);
            m_Id.getIDWork(ID_EXIT_AFTER)->m_Color.c.a = 0;
            Snd.SeCall(SE_BLK_ROOM, m_Level + SE_TITLE_LEVEL, -1, -1, 0, 0);
            setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
        }
        break;
    case EXIT_FADE:
        m_PressAng += 0.5f;
        if (m_PressAng >= 40.0f && !m_IsFade) {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 37);
            m_IsFade = 1;
        }
        if (m_PressAng >= 70.0f) {
            m_PressAng = 70.0f;
            setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
        }
        break;
    case EXIT_END:
        if ((Fade.status() & FADE_ON) && (Fade.status() & FADE_END)) {
            bitOn(Sys.m_Flag584, cSys::FLAG584_FROM_TITLE);
            m_Id.setDispFamily(ID_TITLE, false);
            m_Id.setDispFamily(ID_PRESS, false);
            m_Id.setDispFamily(ID_LEVEL, false);
            setDispId(ID_LOGO, false);
            setDispId(ID_LOGO_FIRST, false);
            setRno(MODE_JUMP, 0, 0, 0);
        }
        break;
    }
}

void cR020::titleLoop() {
    switch (m_Rno2) {
    case LOOP_INIT:
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
        Snd.BgmEventFade(BGM_REQ_0, 15.0f, 0.0f, -1.0f);
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case LOOP_FADE:
        if ((Fade.status() & FADE_ON) && (Fade.status() & FADE_END)) {
            m_Id.setDispFamily(ID_TITLE, false);
            m_Id.setDispFamily(ID_PRESS, false);
            if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
                if (m_LoopKind == LOOP_KIND_START) {
                    setRno(MODE_LOGO, 0, 0, 0);
                } else {
                    setRno(MODE_DEMO, 0, 0, 0);
                }
            } else {
                setRno(MODE_DEMO, 0, 0, 0);
            }
        }
        break;
    }
}

void cR020::MoveLogo() {
    switch (m_Rno1) {
    case LOGO_INIT:
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0xFF000000, 1);
        setRno(m_Rno0, m_Rno1 + 1, 0, 0);
    case LOGO_INIT_FADE:
        if ((Fade.status() & FADE_ON) && (Fade.status() & FADE_END)) {
            setRno(m_Rno0, LOGO_0, 0, 0);
        }
        break;
    case LOGO_0:
        m_IsSkip = 0;
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
        setDispId(ID_LOGO_FIRST, true);
        setRno(m_Rno0, m_Rno1 + 1, 0, 0);
        break;
    case LOGO_0_IN:
        if (Sys.m_Key.m_Push & KEY_LOGO_SKIP) {
            m_IsSkip = 1;
        }
        if ((Fade.status() & FADE_ON) && (Fade.status() & FADE_END)) {
            Snd.SeCall(SE_BLK_CORE, SE_LOGO, -1, -1, 0, 0);
            m_Timer = 0;
            setRno(m_Rno0, m_Rno1 + 1, 0, 0);
        }
        break;
    case LOGO_0_STAY:
        if (++m_Timer > 120 || (++m_Timer > 1 && ((Sys.m_Key.m_Push & KEY_LOGO_SKIP) || m_IsSkip))) {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 25);
            setRno(m_Rno0, m_Rno1 + 1, 0, 0);
        }
        break;
    case LOGO_0_OUT:
        if ((Fade.status() & FADE_ON) && (Fade.status() & FADE_END)) {
            setDispId(ID_LOGO_FIRST, false);
            setRno(m_Rno0, LOGO_1, 0, 0);
        }
        break;
    case LOGO_1:
        m_IsSkip = 0;
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
        setDispId(ID_LOGO, true);
        m_Id.getIDWork(ID_LOGO)->m_TexNo = TEX_LOGO_1;
        setRno(m_Rno0, m_Rno1 + 1, 0, 0);
        break;
    case LOGO_1_IN:
        if (Sys.m_Key.m_Push & KEY_LOGO_SKIP) {
            m_IsSkip = 1;
        }
        if ((Fade.status() & FADE_ON) && (Fade.status() & FADE_END)) {
            m_Timer = 0;
            setRno(m_Rno0, m_Rno1 + 1, 0, 0);
        }
        break;
    case LOGO_1_STAY:
        if (++m_Timer > 120 || (++m_Timer > 1 && ((Sys.m_Key.m_Push & KEY_LOGO_SKIP) || m_IsSkip))) {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0x80808080, 15);
            setRno(m_Rno0, m_Rno1 + 1, 0, 0);
        }
        break;
    case LOGO_1_OUT:
        if ((Fade.status() & FADE_ON) && (Fade.status() & FADE_END)) {
            setRno(m_Rno0, LOGO_2, 0, 0);
        }
        break;
    case LOGO_2:
        m_IsSkip = 0;
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0x80808080, 0, 15);
        m_Id.getIDWork(ID_LOGO)->m_TexNo = TEX_LOGO_2;
        setRno(m_Rno0, m_Rno1 + 1, 0, 0);
        break;
    case LOGO_2_IN:
        if (Sys.m_Key.m_Push & KEY_LOGO_SKIP) {
            m_IsSkip = 1;
        }
        if ((Fade.status() & FADE_ON) && (Fade.status() & FADE_END)) {
            m_Timer = 0;
            setRno(m_Rno0, m_Rno1 + 1, 0, 0);
        }
        break;
    case LOGO_2_STAY:
        if (++m_Timer > 120 || (++m_Timer > 1 && ((Sys.m_Key.m_Push & KEY_LOGO_SKIP) || m_IsSkip))) {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0x80808080, 15);
            setRno(m_Rno0, m_Rno1 + 1, 0, 0);
        }
        break;
    case LOGO_2_OUT:
        if ((Fade.status() & FADE_ON) && (Fade.status() & FADE_END)) {
            setDispId(ID_LOGO, false);
            setRno(MODE_TITLE, TITLE_INIT, 0, 0);
            m_LoopKind = LOOP_KIND_LOGO;
        }
        break;
    }
    if (m_Rno1 != LOGO_INIT_FADE) {
        m_Id.move();
        m_Id.trans();
    }
}

void cR020::MoveDemo() {
}

int cR020::PlayMovie(int no) {
    switch (m_Rno2) {
    case MOVIE_START:
        m_MovieNo = Movie.Start(no, true);
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case MOVIE_WAIT:
        if (Movie.GetStatus(m_MovieNo) == 0) {
            Movie.Stop(m_MovieNo);
            return 1;
        }
        break;
    }
    return 0;
}

/* the chosen line stands in the middle */
void cR020::SetPos_ModeID(int no) {
    int x[GAME_NUM][GAME_NUM] = {
        {0, -192, 188},
        {188, -2, -192},
        {-192, 188, -2}
    };
    f32 scale[GAME_NUM][GAME_NUM] = {
        {0.8f, 0.6f, 0.6f},
        {0.6f, 0.8f, 0.6f},
        {0.6f, 0.6f, 0.8f}
    };

    for (int i = 0; i < GAME_NUM; i++) {
        m_ModeAng[i] = 15.0f;
        m_Id.getIDWork(ID_MODE_LIGHT + i * 3)->m_X = x[i][no];
        m_Id.getIDWork(ID_MODE_MOVE + i * 3)->m_X = x[i][no];
        m_Id.getIDWork(ID_MODE_LIGHT + i * 3)->m_ScaleX = scale[i][no];
        m_Id.getIDWork(ID_MODE_MOVE + i * 3)->m_ScaleX = scale[i][no];
    }
}

void cR020::SetPos_LevelID(int no) {
    int x[LEVEL_NUM][LEVEL_NUM] = {
        {-3, -192, 188},
        {188, -3, -192},
        {-192, 188, -3}
    };
    f32 scale[LEVEL_NUM][LEVEL_NUM] = {
        {0.8f, 0.6f, 0.6f},
        {0.45f, 0.8f, 0.45f},
        {0.6f, 0.6f, 0.8f}
    };

    for (int i = 0; i < LEVEL_NUM; i++) {
        setAng(m_LevelAng[i], 15.0f);
        getWork(m_LevelId[i * LINE_NUM + LINE_NORMAL])->m_X = x[i][no];
        getWork(m_LevelId[i * LINE_NUM + LINE_LIGHT])->m_X = x[i][no];
        getWork(m_LevelId[i * LINE_NUM + LINE_MOVE])->m_X = x[i][no];
        getWork(m_LevelId[i * LINE_NUM + LINE_NORMAL])->m_ScaleX = scale[i][no];
        getWork(m_LevelId[i * LINE_NUM + LINE_LIGHT])->m_ScaleX = scale[i][no];
        getWork(m_LevelId[i * LINE_NUM + LINE_MOVE])->m_ScaleX = scale[i][no];
    }
}
