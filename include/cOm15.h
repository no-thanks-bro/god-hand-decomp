#ifndef COM15_H
#define COM15_H

#include "cOmBase.h"

class cDamageTake;

class cOm15 : public cOmBase {
public:
    enum {
        PIECE_NUM = 10 /* with the joint of the whole object */
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,   /* until something hits it */
        R0_DAMAGE = 1, /* hit, but not broken */
        R0_BREAK = 2,  /* stays broken for a while, then it fades */
        R0_DIE = 3
    };

    /* values of m_Rno1 in R0_damage */
    enum {
        DAMAGE_INIT = 0,
        DAMAGE_WAIT = 1
    };

    /* the layers of the meshes */
    enum {
        LAYER_WHOLE = 0,
        LAYER_BROKEN = 0x40
    };

    /* values of m_Rno1 in R0_break */
    enum {
        BREAK_INIT = 0,
        BREAK_STAY = 1,
        BREAK_FADE = 2,
        BREAK_END = 3
    };

    cOm15();
    virtual ~cOm15();
    void setPiecesDisp(bool disp);
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_damage();
    void R0_break();
    void R0_die();
    void setAllPiece();

    s16 m_Timer;                /* 0x600: frames, of the states damage and break */
    s16 m_Count;                /* 0x602: counted down to 0, one in each frame; nothing reads it */
    cDamageTake *m_pDamageTake; /* 0x604 */
    /* size 0x610 */
};

#endif
