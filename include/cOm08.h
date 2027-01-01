#ifndef COM08_H
#define COM08_H

#include "cOmBase.h"
#include "cScrPiece.h"

class cDamageTake;

class cOm08 : public cOmBase {
public:
    enum {
        PIECE_NUM = 8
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

    cOm08();
    virtual ~cOm08();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_damage();
    void R0_break();
    void R0_die();
    void setPiece(int no, const cVec &speed, const cVec &rotSpeed);
    void setAllPiece();

    cDamageTake *m_pDamageTake;    /* 0x600 */
    s16 m_Timer;                   /* 0x604: frames, of the states damage and break */
    cScrPiece m_Piece[PIECE_NUM];  /* 0x610: one for each joint */
    /* size 0x910 */
};

#endif
