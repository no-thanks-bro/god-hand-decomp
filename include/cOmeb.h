#ifndef COMEB_H
#define COMEB_H

#include "cOmBase.h"

/* a sign that turns; the player can read a text about the moves at it */
class cOmeb : public cOmBase
{
public:
    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_DIE = 1
    };

    /* values of m_Rno1 in R0_wait */
    enum {
        WAIT_READY = 0,
        WAIT_READ = 1, /* taskTutorial runs */
        WAIT_PAUSE = 2 /* it cannot be read again at once */
    };

    cOmeb();
    virtual ~cOmeb();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    static void startTutorial(void *arg); /* the function of the action button */
    static void taskTutorial(void *arg);
    void R0_die();

    s8 m_TutorialNo; /* 0x600: which text, -1 = none */
    s16 m_Timer;     /* 0x602: frames, for WAIT_PAUSE */
    /* size 0x610 */
};

#endif
