/* The window that explains one of the moves. */
#ifndef CCOCKTUTORIAL_H
#define CCOCKTUTORIAL_H

#include "types.h"
#include "cCockBase.h"
#include "cDvd.h"

class cCockTutorial : public cCockBase {
public:
    /* values of m_Step. GUESS: the names */
    enum {
        STEP_OFF = 0,
        STEP_START = 1,
        STEP_GROW = 2,
        STEP_ON = 3,
        STEP_END = 4,
        STEP_CLOSE = 5
    };
    /* the parts of the picture */
    enum {
        WORK_WINDOW = 0, /* grows from nothing */
        WORK_TEXT0 = 1,
        WORK_TEXT1 = 2,
        WORK_BUTTON_TEXT0 = 3,
        WORK_BUTTON_TEXT1 = 4,
        WORK_BUTTON0 = 5,
        WORK_BUTTON1 = 6,
        WORK_NUM = 7
    };
    /* values of m_MessNo and of the texts of the buttons */
    enum {
        MESS_MOVE0 = 0x2000,
        MESS_MOVE1 = 0x2001,
        MESS_MOVE2 = 0x2002,
        MESS_MOVE3 = 0x2003,
        MESS_MOVE4 = 0x2004,
        MESS_MOVE5 = 0x2005,
        MESS_BUTTON0 = 0x2006, /* one for each move */
        MESS_BUTTON1 = 0x2007,
        MESS_BUTTON2 = 0x2008,
        MESS_BUTTON3 = 0x2009,
        MESS_BUTTON4 = 0x200A,
        MESS_BUTTON5 = 0x200B,
        MESS_EMPTY = 0x200C,
        MESS_NONE = 0xFFFF
    };

    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();
    void roomExit();           /* GUESS: the name */
    void TutorialON(u16 mess); /* 0x2000 and the number of the text */
    /* GUESS: the names of these two */
    void TutorialOFF() {
        if (m_Step == STEP_GROW || m_Step == STEP_ON) {
            m_Step = STEP_END;
        }
    }
    bool isOn() const { return m_Step != STEP_OFF; }

    cIDWork *m_pWork[WORK_NUM]; /* 0x90 */
    u16 m_MessNo;               /* 0xAC MESS_NONE: none */
    void *m_pIDData;            /* 0xB0 0: the pictures are not there */
    eDvdId m_DvdId;             /* 0xB4 */
    s8 m_Step;                  /* 0xB8 */
    /* size 0xC0 */
};

#endif
