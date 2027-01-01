/* The screen where the game is saved. */
#ifndef CMCSAVE_H
#define CMCSAVE_H

#include "cMcLoad.h"
#include "cMcSys.h"

class cMcSave : public cMcSys {
public:
    /* m_Step, what Control() does */
    enum {
        STEP_SLOT_CHECK = 0,
        STEP_FILE_CHECK = 1,
        STEP_FILE_LOAD = 2,
        STEP_FORMAT_MENU = 3,
        STEP_FORMAT_PROC = 4,
        STEP_FORMAT_COMPLETE = 5,
        STEP_SAVE_MENU = 6,
        STEP_WRITE_CHOISE = 7,
        STEP_OVER_WRITE_CHOISE = 8,
        STEP_DELETE_FILE = 9,
        STEP_WRITE_FILE = 10,
        STEP_WRITE_ICON_DATA = 11,
        STEP_WRITE_CHECK = 12,
        STEP_WRITE_ICON_SYS = 13,
        STEP_COMPLETE = 14,
        STEP_ERROR = 15
    };

    /* m_SubStep of the steps that only this screen has */
    enum { /* STEP_FORMAT_PROC */
        FORMAT_START,
        FORMAT_WAIT,
        FORMAT_INFO_WAIT
    };
    enum { /* STEP_DELETE_FILE */
        DELETE_START,
        DELETE_WAIT
    };
    enum { /* STEP_WRITE_FILE */
        WRITE_SEARCH,
        WRITE_SEARCH_WAIT,
        WRITE_DIR_WAIT,
        WRITE_OPEN_WAIT,
        WRITE_WAIT,
        WRITE_CLOSE_WAIT
    };
    enum { /* STEP_WRITE_ICON_DATA */
        ICON_DATA_START,
        ICON_DATA_OPEN,
        ICON_DATA_OPEN_WAIT,
        ICON_DATA_WRITE_WAIT,
        ICON_DATA_CLOSE_WAIT
    };
    enum { /* STEP_WRITE_ICON_SYS */
        ICON_SYS_OPEN,
        ICON_SYS_OPEN_WAIT,
        ICON_SYS_WRITE_WAIT,
        ICON_SYS_CLOSE_WAIT
    };

    /* m_Mode */
    enum {
        MODE_INIT = 0,
        MODE_FADE_IN_WAIT = 1,
        MODE_MAIN = 2,
        MODE_FADE_OUT_WAIT = 3,
        MODE_EXIT = 4
    };

    enum {
        ICON_NUM = 1,
        ICON_SIZE = 0x18EA8,
        ICON_SYS_TITLE = 0xC0 /* where the title stands in icon.sys */
    };

    cMcSave() {}
    virtual ~cMcSave() {}

    void Initialize();
    void End();
    void workInit();
    int iconDataLoad();
    void Main();
    void modeInit();
    void modeFadeInWait();
    void modeMain();
    void modeFadeOutWait();
    void modeExit();
    void Control();
    void slotCheck();
    void fileCheck();
    void fileLoad();
    void formatMenu();
    void formatProc();
    void formatComplete();
    void saveMenu();
    void writeChoise();
    void overWriteChoise();
    void deleteFile();
    void writeFile();
    void writeIconData();
    void writeCheck();
    void writeIconSys();
    void complete();
    void errorProc();
    void makeSaveData();
    void makeIconSys();
    int saveDataCheck(void *pData0, void *pData1, u32 size);
    int ASyncCommandCheck(int ret);
    int GetInfoCheck(int ret);
    int SearchFileCheck(int ret);
    int ReadOpenCheck(int ret);
    int WriteOpenCheck(int ret);
    int ReadFileCloseCheck(int ret);
    int WriteFileCloseCheck(int ret);
    int ReadFileCheck(int ret);
    int FormatCheck(int ret);
    int MkdirCheck(int ret);
    int WriteFileCheck(int ret);
    int DeleteFileCheck(int ret);

    /* GUESS: the names of the next two */
    void setStep(int step) {
        m_Step = step;
        m_SubStep = 0;
        m_Count = 0;
    }
    void setError(int error) {
        m_Error = error;
        setStep(STEP_ERROR);
    }

    int m_Step;               /* 0xF0 STEP_... */
    int m_SubStep;            /* 0xF4 SLOT_START ... */
    GH_SAVE_WORK *m_pSave;    /* 0xF8 */
    GH_SAVE_WORK *m_pCheck;   /* 0xFC what was written, read again */
    u32 *m_pMcFile;           /* 0x100 etc/McFile.dat: a count, then the places of its parts */
    int m_SaveRetry;          /* 0x104 */
    int m_IconNo;             /* 0x108 */
    u8 *m_pIcon[ICON_NUM];    /* 0x10C */
    int m_IconSize[ICON_NUM]; /* 0x110 */
    u8 *m_pIconSys;           /* 0x114 ICON_SYS_SIZE bytes */
    int m_Mode;               /* 0x118 MODE_... */
    int field_0x11c;          /* 0x11C */
    int m_Hour;               /* 0x120 */
    int m_Minute;             /* 0x124 */
    int m_Second;             /* 0x128 */
};

extern cMcSave McSave;

#endif
