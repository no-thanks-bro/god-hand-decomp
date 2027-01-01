/* What the screens of the memory card have in common: the picture, the list of the saved games and the way through the steps. */
#ifndef CMCSYS_H
#define CMCSYS_H

#include "cCoreSave.h"
#include "cIDBase.h"
#include "cRoomSave.h"
#include "cSaveLoad.h"
#include "cMc.h"
#include "cSaveManager.h"
#include "string.h"
#include "types.h"

/* the clock of the machine, each number written in decimal digits of four bits */
struct sceCdCLOCK {
    u8 stat, second, minute, hour, pad, day, month, year;
};

extern "C" int sceCdReadClock(sceCdCLOCK *pClock); /* 0: it has failed */

/* a saved game; of each file only the first 0x400 bytes are read for the list */
struct GH_SAVE_WORK {
    enum {
        CHECK_SIZE = 0xB108 /* so much goes into m_CheckSum */
    };
    enum { /* m_OmakeFlag: the FLAG584_ bits of cSys with the same names; 0x2 stands for the bit 62, which nothing asks for */
        OMAKE_CLEAR = 0x1,
        OMAKE_ALL_PAPER = 0x4,
        OMAKE_CLEAR_HARD = 0x8,
        OMAKE_JUKE_BOX_0 = 0x10,
        OMAKE_JUKE_BOX_1 = 0x20,
        OMAKE_JUKE_BOX_2 = 0x40,
        OMAKE_JUKE_BOX_3 = 0x80,
        OMAKE_BONUS_MOVIE = 0x100,
        OMAKE_CLEAR_NORMAL = 0x200
    };

    f32 m_Version;            /* 0x0000 0.1 */
    int m_SavePoint;          /* 0x0004 eSavePoint */
    u32 m_OmakeFlag;          /* 0x0008 what this game has opened */
    u16 m_RoomNo;             /* 0x000C */
    u16 m_ClearNum;           /* 0x000E */
    s8 m_GameLevel;           /* 0x0010 */
    u8 field_0x11;            /* 0x0011 */
    sceCdCLOCK m_Clock;       /* 0x0012 when it was saved */
    CORE_SAVE m_Core;         /* 0x0020 */
    ROOM_SAVE_WORK m_Room;    /* 0x14C0 */
    CHECK_POINT m_CheckPoint; /* 0xB0F0 */
    u64 m_CheckSum;           /* 0xB110 */
};

/* GUESS: the name. A part of the state of the game, copied as sixteen bytes at a time */
template <class T>
struct SAVE_BLOCK {
    u128 m_Data[sizeof(T) / 16];
};

/* GUESS: the name. A bit for each saved game */
class cMcFileFlag {
public:
    enum {
        BIT_NUM = 20,
        WORD_NUM = 1
    };

    void clear() {
        for (int i = 0; i < WORD_NUM; i++) {
            m_Flag[i] = 0;
        }
    }
    void on(int no) { m_Flag[no / 32] |= 1 << no; }
    void off(int no) { m_Flag[no / 32] &= ~(1 << (no % 32)); }

    u32 m_Flag[WORD_NUM]; /* 0x0 */
};

class cMcSys {
public:
    /* the parts of the picture. GUESS: all names */
    enum eMcIdMarkNo {
        MARK_ARROW_UP = 0,
        MARK_ARROW_DOWN = 1,
        MARK_HELP0 = 2,
        MARK_HELP1 = 3,
        MARK_HELP2 = 4,
        MARK_ROW_CURSOR = 5,
        MARK_ROW_POS = 6,      /* and 7, 8 */
        MARK_HELP3 = 9,
        MARK_TITLE_SAVE = 10,
        MARK_TITLE_LOAD = 11,
        MARK_LIST = 12,
        MARK_FILTER = 13,
        MARK_14 = 14,
        MARK_ROW = 0x10,       /* these for each of the three rows */
        MARK_ROW_NO = 0x14,
        MARK_ROW_PLACE = 0x18,
        MARK_ROW_HOUR = 0x24,
        MARK_ROW_MINUTE = 0x28,
        MARK_ROW_SECOND = 0x2C,
        MARK_ROW_LEVEL = 0x30,
        MARK_ROW_CLEAR_NUM = 0x34,
        MARK_ROW_NO_DATA = 0x60,
        MARK_ROW_CLEAR = 0x76,
        MARK_WINDOW = 0x40,
        MARK_WINDOW_TEXT = 0x41,
        MARK_SMALL = 0x42,     /* the small window */
        MARK_SMALL_TEXT = 0x43,
        MARK_SMALL_TEXT2 = 0x71,
        MARK_CHOICE_CURSOR = 0x50,
        MARK_YES_POS = 0x51,
        MARK_NO_POS = 0x52,
        MARK_SMALL_YES_POS = 0x53,
        MARK_SMALL_NO_POS = 0x54,
        MARK_YES = 0x55,
        MARK_NO = 0x56,
        MARK_SMALL_YES = 0x57,
        MARK_SMALL_NO = 0x58,
        MARK_SMALL_YES2 = 0x74,
        MARK_SMALL_NO2 = 0x75
    };

    /* m_Flag */
    enum {
        FLAG_ACTIVE = 0x80000000,    /* GUESS */
        FLAG_DISP = 0x40000000,      /* the parts of the picture are there */
        FLAG_GAME_MOVE_ON = 0x20000000, /* GUESS: sets the next one */
        FLAG_GAME_MOVE = 0x10000000, /* the room moves on behind the screen */
        FLAG_STICK = 0x08000000,     /* this screen has set PAD_INFO::m_StickToCross */
        FLAG_FILTER = 0x02000000,    /* the list gets dark */
        FLAG_BOOT = 0x01000000,
        FLAG_SAVE = 0x00800000,
        FLAG_LOAD = 0x00400000
    };

    /* m_Mess, the texts of the windows. GUESS: the names */
    enum {
        MESS_NONE = 0,          /* the list */
        MESS_CHECK = 1,
        MESS_CHECK_BOOT = 2,
        MESS_SAVE = 3,
        MESS_LOAD = 4,
        MESS_FORMAT = 5,
        MESS_FORMAT_CHOICE = 6,
        MESS_OVER_WRITE_CHOICE = 7,
        MESS_SAVE_CHOICE = 8,
        MESS_LOAD_CHOICE = 9,
        MESS_SAVE_END = 10,
        MESS_LOAD_END = 11,
        MESS_FORMAT_END = 12,
        MESS_SAVE_ERROR = 13,
        MESS_LOAD_ERROR = 14,
        MESS_FORMAT_ERROR = 15,
        MESS_NO_CARD_SAVE = 16,
        MESS_NO_CARD = 17,
        MESS_NO_CARD_BOOT = 18,
        MESS_FULL = 19,
        MESS_FULL_BOOT = 20,
        MESS_CANCEL_SAVE = 21,
        MESS_CANCEL = 22,
        MESS_CANCEL_BOOT = 23,
        MESS_NO_FILE = 24,
        MESS_FULL_FILE_BOOT = 25
    };

    /* the texts of the file with the parts of the picture */
    enum {
        TEXT_LEVEL = 0x2000,         /* for each level of the game */
        TEXT_YES = 0x2003,
        TEXT_NO = 0x2004,
        TEXT_EMPTY = 0x2005,
        TEXT_NO_DATA = 0x2006,
        TEXT_CHECK = 0x2007,
        TEXT_NO_FILE = 0x2008,
        TEXT_FULL = 0x200A,
        TEXT_NO_CARD_SAVE = 0x200B,
        TEXT_NO_CARD = 0x200C,
        TEXT_SAVE_CHOICE = 0x200E,
        TEXT_LOAD_CHOICE = 0x200F,
        TEXT_OVER_WRITE_CHOICE = 0x2010,
        TEXT_FORMAT_CHOICE = 0x2011,
        TEXT_FORMAT = 0x2012,
        TEXT_FORMAT_ERROR = 0x2013,
        TEXT_FORMAT_END = 0x2014,
        TEXT_SAVE = 0x2015,
        TEXT_LOAD = 0x2016,
        TEXT_SAVE_ERROR = 0x2017,
        TEXT_LOAD_ERROR = 0x2018,
        TEXT_SAVE_END = 0x2019,
        TEXT_LOAD_END = 0x201A,
        TEXT_CANCEL_SAVE = 0x201B,
        TEXT_CANCEL_LOAD_TITLE = 0x201C,
        TEXT_CANCEL_LOAD = 0x201D,
        TEXT_CANCEL_BOOT = 0x201E,
        TEXT_NO_CARD_BOOT = 0x201F,
        TEXT_FULL_BOOT = 0x2020,
        TEXT_FULL_FILE_BOOT = 0x2021,
        TEXT_PLACE = 0x2023,         /* 16 for each part of the game, one for each room */
        TEXT_PLACE_CASINO = 0x20A3,  /* also for a room that has none */
        TEXT_HELP_DECIDE = 0x20A4,
        TEXT_HELP_CANCEL = 0x20A5,
        TEXT_CLEARED = 0x20A6,
        TEXT_CANCEL_SAVE_TITLE = 0x20A7
    };

    /* for which screen DispInit() makes the picture */
    enum {
        DISP_SAVE = 0,
        DISP_LOAD = 1,
        DISP_BOOT = 2           /* only the windows */
    };

    /* m_SubStep of the steps that several screens have; ..._WAIT: until the card has answered */
    enum { /* STEP_SLOT_CHECK */
        SLOT_START,
        SLOT_INFO,
        SLOT_INFO_WAIT
    };
    enum { /* STEP_FILE_CHECK */
        FILE_SEARCH,
        FILE_SEARCH_WAIT,
        FILE_SIZE_WAIT
    };
    enum { /* reads a file */
        READ_OPEN,
        READ_OPEN_WAIT,
        READ_WAIT,
        READ_CLOSE_WAIT
    };
    enum { /* a menu or a question; meanwhile it is asked again and again whether the card is still the same */
        MENU_START,
        MENU_CONNECT,
        MENU_CONNECT_WAIT,
        MENU_CARD_CHANGED,
        MENU_DECIDED,
        MENU_CANCELED
    };
    enum { /* STEP_COMPLETE */
        COMPLETE_START,
        COMPLETE_WAIT
    };
    enum { /* STEP_ERROR */
        ASK_START,
        ASK_TEXT,
        ASK_ANSWER, /* whether to go on without the card */
        ASK_RETRY,
        ASK_RETRY_WAIT
    };
    /* m_Error. GUESS: the names */
    enum {
        ERROR_NONE = -1,
        ERROR_NO_CARD = 1,
        ERROR_FULL = 2,
        ERROR_READ = 5,
        ERROR_WRITE = 6,
        ERROR_FORMAT = 7,
        ERROR_NO_FILE = 8,      /* no saved game, or the card is not formatted */
        ERROR_COMMAND = 9,      /* the library has not taken the command */
        ERROR_FULL_FILE = 10    /* no place for a new saved game, but there are some already */
    };

    /* what the functions ...Check() say about the result of a command. GUESS: the names */
    enum {
        CHECK_ERROR = 0,        /* m_Error says which */
        CHECK_OK = 1,
        CHECK_NO_FILE = 2,
        CHECK_CHANGED = 3,      /* there is another card */
        CHECK_NO_FORMAT = 4
    };

    /* the sounds of the menus, of SE_BLK_CORE */
    enum {
        SE_BEEP = 0x122,        /* that cannot be chosen */
        SE_CANCEL = 0x15E,
        SE_DECIDE = 0x160,
        SE_CURSOR = 0x161
    };

    enum {
        FILE_NUM = 20,
        ROW_NUM = 3,
        PROGRESS_NUM = 6,
        INFO_SIZE = 0x400,
        SAVE_SIZE = 0xB400,
        ICON_SYS_SIZE = 0x3C4,
        RETRY_NUM = 3,
        FILE_CLUSTER = 150 /* so much must be free for a new saved game */
    };

    cMcSys() {}
    virtual ~cMcSys() {}

    void Initialize();
    void End();
    void SetDisp();
    void CursorAnim();
    void FilterAnim();
    void ClearProgressCnt();
    void AddProgressCnt(int no);
    void setProgressSave();
    void setProgressTime(f32 frames);
    void setProgressCheck();
    void setProgress(f32 progress);
    void setChoise(eMcIdMarkNo window);
    void SetPrintSaveData(int top, int move);
    void SetPrintSaveDataSub(int row, int no, int savePoint, int hour, int minute, int second, s8 level, u16 room, u16 clearNum);
    int SetIdData(const char *path, bool unused);
    void ReleseIdData();
    int DispInit(u32 kind);
    void SetIdMess(eMcIdMarkNo no, u32 mess);
    void SetIdWinMessSmall(u32 mess, int unused);
    void SetIdWinMess(u32 mess, bool isFilter);
    void SetIdNumber(eMcIdMarkNo no, int num);
    void SetIdDisp(eMcIdMarkNo no, bool isDisp);
    void CopyIdWorldPos(eMcIdMarkNo to, eMcIdMarkNo from);
    void SetIdColor(eMcIdMarkNo no, u32 color);
    void SetIdScale(eMcIdMarkNo no, f32 x, f32 y);
    void DispSet();
    void DispReset();
    void StopSet();
    void StopReset();
    void Sleep(int frames);
    void Move();
    void Trans();
    void GameTaskSuspend();
    void GameTaskSignal();
    u64 MakeCheckSum(GH_SAVE_WORK *pSave);
    void ClockTimeInit();
    int GetNewFile();
    int ClockTimeCheck();
    GH_SAVE_WORK *GetInfoDataAddr(int no);
    int GetInfoSavePoint(int no);
    void SetInfoSavePoint(int no, eSavePoint point);
    void GetInfoPlayTime(int no, int &hour, int &minute, int &second);
    void GetInfoPlayTime(GH_SAVE_WORK *pSave, int &hour, int &minute, int &second);
    void omakeStatusSet();
    void CheckOmakeFlag(int no);
    void CheckOmakeFlag(GH_SAVE_WORK *pSave);
    void SetOmakeFlag(GH_SAVE_WORK *pSave);
    s8 GetInfoGameLevel(int no);
    void SetInfoGameLevel(int no, s8 level);
    u16 GetInfoRoomNum(int no);
    void SetInfoRoomNum(int no, u16 room);
    u16 GetInfoClearNum(int no);
    void SetInfoClearNum(int no, u16 num);
    int GetSaveFileIndex();
    int isNewSave();

    /* GUESS: the names of the next five */
    void setMess(int mess) {
        ClearProgressCnt();
        m_Mess = mess;
    }
    void clearInfoData() {
        if (m_pInfo) {
            memset(m_pInfo, 0, INFO_SIZE * FILE_NUM);
            for (int i = 0; i < FILE_NUM; i++) {
                SetInfoSavePoint(i, SAVE_POINT_NONE);
            }
        }
    }
    void clearInfo() {
        m_CheckNo = 0;
        m_LoadNo = 0;
        m_IsFile.clear();
        clearInfoData();
        ClockTimeInit();
    }
    /* no -1: any */
    bool isFile(int no) {
        no %= FILE_NUM;
        if (no < 0) {
            for (int i = 0; i < cMcFileFlag::WORD_NUM; i++) {
                if (m_IsFile.m_Flag[i]) {
                    return true;
                }
            }
            return false;
        }
        u32 bit = 1;
        u32 flag = m_IsFile.m_Flag[no / 32];
        return (flag & (bit << (no % 32))) != 0;
    }
    int getFileNo() { return (m_TopNo + m_CursorNo) % FILE_NUM; } /* where the cursor stands */
    void clearLastNo() {
        Mc.m_TopNo = -1;
        Mc.m_CursorNo = -1;
    }
    /* FAKE: the 64 bits for a flag of one byte. In cMcBoot::fileLoad the game keeps its 1 apart from the 1 of isFile(). GUESS: the name, and where it is used */
    void setEnd(const u64 &isEnd) { m_IsEnd = isEnd; }

    u8 m_IsEnd;                      /* 0x00 */
    int m_CheckNo;                   /* 0x04 the file that is looked for */
    int m_LoadNo;                    /* 0x08 the file whose head is read */
    u8 m_IsYes;                      /* 0x0C */
    u8 field_0x0d;                   /* 0x0D */
    int m_Fd;                        /* 0x10 */
    u8 field_0x14[0xC];              /* 0x14 */
    cIDBase m_Id;                    /* 0x20 */
    void *m_pIdData;                 /* 0x70 */
    u32 m_Flag;                      /* 0x74 FLAG_... */
    int m_Mess;                      /* 0x78 which window SetDisp() shows, 0: none */
    int m_Error;                     /* 0x7C */
    u8 *m_pInfo;                     /* 0x80 INFO_SIZE bytes of each saved game */
    int m_Retry;                     /* 0x84 */
    cMcFileFlag m_IsFile;            /* 0x88 */
    u8 field_0x8c[0xC];              /* 0x8C */
    int m_ProgressCnt[PROGRESS_NUM]; /* 0x98 */
    f32 m_Progress;                  /* 0xB0 */
    f32 m_ProgressAdd;               /* 0xB4 */
    int m_ProgressNo;                /* 0xB8 */
    int field_0xbc;                  /* 0xBC */
    int field_0xc0;                  /* 0xC0 */
    int field_0xc4;                  /* 0xC4 */
    int field_0xc8;                  /* 0xC8 */
    int field_0xcc;                  /* 0xCC */
    int field_0xd0;                  /* 0xD0 */
    int m_TopNo;                     /* 0xD4 the first row of the list */
    int m_CursorNo;                  /* 0xD8 0 to 2 */
    int m_FrameRate;                 /* 0xDC */
    sceCdCLOCK m_NewClock;           /* 0xE0 the latest of all saved games */
    int m_Count;                     /* 0xE8 frames */
};

#endif
