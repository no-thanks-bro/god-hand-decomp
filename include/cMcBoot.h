/* What is shown while the memory card is checked at the start of the game. */
#ifndef CMCBOOT_H
#define CMCBOOT_H

#include "cMcSys.h"

class cMcBoot : public cMcSys {
public:
    /* m_Step, what Control() does */
    enum {
        STEP_SLOT_CHECK = 0,
        STEP_FILE_CHECK = 1,
        STEP_FILE_LOAD = 2,
        STEP_ERROR = 3
    };

    enum { /* m_SubStep of STEP_FILE_CHECK */
        SEARCH_START,
        SEARCH_FILE,
        SEARCH_FILE_WAIT
    };

    enum {
        CHECK_FRAMES = 30 /* the window of the check stays at least so long */
    };

    cMcBoot() {}
    virtual ~cMcBoot() {}

    void Initialize();
    void End();
    void workInit();
    void Main();
    void Control();
    void slotCheck();
    void fileCheck();
    void fileLoad();
    void errorProc();
    int ASyncCommandCheck(int ret);
    int GetInfoCheck(int ret);
    int SearchFileCheck(int ret);
    int ReadOpenCheck(int ret);
    int ReadFileCheck(int ret);
    int ReadFileCloseCheck(int ret);

    /* GUESS: the names of the next three */
    void setStep(int step) {
        m_Step = step;
        m_SubStep = 0; /* the first one of each step */
        m_Count = 0;
    }
    void setError(int error) {
        m_Error = error;
        setStep(STEP_ERROR);
    }
    void waitCheck() {
        if (m_Count < CHECK_FRAMES) {
            Sleep(CHECK_FRAMES - m_Count);
        }
    }

    int m_Step;    /* 0xF0 STEP_... */
    int m_SubStep; /* 0xF4 SLOT_START ... */
    u8 m_IsFree;   /* 0xF8 there is place for a new saved game */
};

extern cMcBoot McBoot;

#endif
