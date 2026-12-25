/* Panes of glass: gone at the first blow. */
#ifndef COMGLASS_H
#define COMGLASS_H

#include "types.h"
#include "cOmBase.h"

class cDamageTake;

class cOmGlass : public cOmBase
{
public:
    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,   /* until something hits it */
        R0_DAMAGE = 1, /* not used */
        R0_BREAK = 2,
        R0_DIE = 3
    };

    /* values of m_Rno1 in R0_BREAK */
    enum {
        BREAK_INIT,
        BREAK_WAIT,
        BREAK_FADE,
        BREAK_END
    };

    cOmGlass();
    virtual ~cOmGlass();
    virtual int Initialize();
    virtual void Move();
    virtual void setBreak();
    void R0_wait();
    void R0_damage();
    virtual void callBreakSe();
    void R0_break();
    void R0_die();
    void hide(); /* the pane is gone: no picture and no blow */

    cDamageTake *m_pDamageTake; /* 0x600 */
    s16 m_Timer;                /* 0x604: frames */
    /* size 0x610 */
};

#endif
