/* The window that explains one of the moves. */
#ifndef CCOCKTUTORIAL_H
#define CCOCKTUTORIAL_H

#include "types.h"
#include "cCockBase.h"

class cIDWork;

class cCockTutorial : public cCockBase {
public:
    /* values of m_Step. GUESS: the names */
    enum {
        STEP_OFF = 0,
        STEP_START = 1,
        STEP_GROW = 2,
        STEP_ON = 3,
        STEP_END = 4
    };

    virtual ~cCockTutorial();
    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();
    void TutorialON(u16 mess); /* 0x2000 and the number of the text */
    /* GUESS: the names of these two */
    void TutorialOFF() {
        if (m_Step == STEP_GROW || m_Step == STEP_ON) {
            m_Step = STEP_END;
        }
    }
    bool isOn() const { return m_Step != STEP_OFF; }

    cIDWork *m_pWindow;  /* 0x90 grows from nothing */
    void *field_0x94[6]; /* 0x94 */
    u16 m_MessNo;        /* 0xAC 0xFFFF: none */
    void *field_0xb0;    /* 0xB0 0: the pictures are not there */
    int field_0xb4;      /* 0xB4 */
    s8 m_Step;           /* 0xB8 */
    /* size 0xC0 */
};

#endif
