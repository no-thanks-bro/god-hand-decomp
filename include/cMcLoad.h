/* The screen where a saved game is chosen and loaded. */
#ifndef CMCLOAD_H
#define CMCLOAD_H

#include "cMcSys.h"

class cMcLoad : public cMcSys {
public:
    /* m_Step, what Control() does */
    enum {
        STEP_SLOT_CHECK = 0,
        STEP_FILE_CHECK = 1,
        STEP_FILE_LOAD = 2,
        STEP_LOAD_MENU = 3,
        STEP_READ_CHOISE = 4,
        STEP_READ_FILE = 5,
        STEP_COMPLETE = 6,
        STEP_ERROR = 7
    };

    /* m_Mode */
    enum {
        MODE_INIT = 0,
        MODE_FADE_IN_WAIT = 1,
        MODE_MAIN = 2,
        MODE_FADE_OUT_WAIT = 3,
        MODE_EXIT = 4
    };

    cMcLoad() {}
    virtual ~cMcLoad() {}

    void Initialize();
    void End();
    void workInit();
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
    void loadMenu();
    void readChoise();
    void readFile();
    void complete();
    void errorProc();
    void setLoadData();
    int ASyncCommandCheck(int ret);
    int GetInfoCheck(int ret);
    int SearchFileCheck(int ret);
    int ReadOpenCheck(int ret);
    int ReadFileCloseCheck(int ret);
    int ReadFileCheck(int ret);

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

    int m_Step;             /* 0xF0 STEP_... */
    int m_SubStep;          /* 0xF4 SLOT_START ... */
    GH_SAVE_WORK *m_pSave;  /* 0xF8 */
    int field_0xfc;         /* 0xFC */
    int m_Mode;             /* 0x100 MODE_... */
};

extern cMcLoad McLoad;

#endif
