#ifndef COM04_H
#define COM04_H

#include "cOmBase.h"
#include "cScrPiece.h"

class cDamageGive;
class cDamageTake;

class cOm04 : public cOmBase {
public:
    enum {
        PIECE_NUM = 6
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,   /* until something hits it */
        R0_DAMAGE = 1, /* hit, but not broken */
        R0_BREAK = 2,  /* the pieces fly, then they fade */
        R0_DIE = 3
    };

    /* values of m_Rno1 in R0_damage */
    enum {
        DAMAGE_INIT = 0,
        DAMAGE_WAIT = 1
    };

    /* the meshes of the model */
    enum eMesh {
        MESH_BROKEN = 0,
        MESH_WHOLE = 1
    };

    /* values of m_Rno1 in R0_break */
    enum {
        BREAK_INIT = 0,
        BREAK_FLY = 1,
        BREAK_FADE = 2,
        BREAK_END = 3
    };

    cOm04();
    virtual ~cOm04();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_damage();
    void R0_break();
    void R0_die();
    void setPiece(int no, const cVec &speed, const cVec &rotSpeed);
    void setAllPiece();
    virtual void setBreak();

    s16 m_Timer;                   /* 0x600: frames, of the states damage and break */
    s16 m_Count;                   /* 0x602: counted down to 0, one in each frame; nothing reads it */
    cDamageTake *m_pDamageTake;    /* 0x604 */
    cDamageGive *m_pDamageGive;    /* 0x608: the blow of the breaking object */
    cScrPiece m_Piece[PIECE_NUM];  /* 0x610: one for each joint */
    /* size 0x850 */
};

#endif
