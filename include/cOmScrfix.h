/* Fixed objects of the scenery that break into pieces: walls, fences, boxes. */
#ifndef COMSCRFIX_H
#define COMSCRFIX_H

#include "types.h"
#include "cOmBase.h"
#include "cScrPiece.h"
#include "vec.h"

class cDamageGive;
class cDamageTake;

class cOmScrfix : public cOmBase {
public:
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
    /* values of m_Rno1 in R0_BREAK */
    enum {
        BREAK_INIT,
        BREAK_FLY,
        BREAK_FADE,
        BREAK_END
    };
    enum {
        LAYER_PIECES = 0x40 /* the meshes of the broken object; those of the whole one are in layer 0 */
    };

    cOmScrfix();
    virtual ~cOmScrfix();
    virtual int Initialize();
    virtual void Move();
    virtual void setPos(const cVec &pos);
    virtual void setRot(const cVec &rot);
    virtual void setBreak();
    virtual void setDamageEffect();
    virtual void setBreakEffect();
    virtual void callDamageSe();
    virtual void callBreakSe();
    void R0_wait();
    void R0_damage();
    void R0_break();
    void R0_die();
    void setPiece(int no, const cVec &speed, const cVec &rotSpeed); /* one piece starts to fly */
    void setAllPiece();
    /* the pieces of the derived class. GUESS: the name */
    void setPieceList(cScrPiece *pPiece, int num) {
        m_pPiece = pPiece;
        m_PieceNum = num;
    }

    cDamageTake *m_pDamageTake; /* 0x600 */
    cDamageGive *m_pDamageGive; /* 0x604 */
    cScrPiece *m_pPiece;        /* 0x608: in the derived class */
    s8 m_PieceNum;              /* 0x60C */
    s16 m_BreakTimer;           /* 0x60E: frames */
    s16 m_StartTime;            /* 0x610: 30 at the start, counts down to 0 */
    /* size 0x620 */
};

#endif
