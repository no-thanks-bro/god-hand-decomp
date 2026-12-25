/* Fixed objects of the scenery that break into pieces: walls, fences, boxes. */
#ifndef COMSCRFIX_H
#define COMSCRFIX_H

#include "types.h"
#include "cOmBase.h"
#include "cScrPiece.h"
#include "vec.h"

class cDamageGive;
class cDamageTake;

class cOmScrfix : public cOmBase
{
public:
    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,   /* until something hits it */
        R0_DAMAGE = 1, /* hit, but not broken */
        R0_BREAK = 2,  /* the pieces fly, then they fade */
        R0_DIE = 3
    };

    cOmScrfix();
    virtual ~cOmScrfix();
    virtual int Initialize();
    virtual void Move();
    virtual void setPos(const cVec &);
    virtual void setRot(const cVec &);
    virtual void setBreak();
    virtual void setDamageEffect();
    virtual void setBreakEffect();
    virtual void callDamageSe();
    virtual void callBreakSe();

    cDamageTake *m_pDamageTake; /* 0x600 */
    cDamageGive *m_pDamageGive; /* 0x604 */
    cScrPiece *m_pPiece;        /* 0x608: in the derived class */
    s8 m_PieceNum;              /* 0x60C */
    u8 field_0x60d;             /* 0x60D */
    s16 m_BreakTimer;           /* 0x60E: frames */
    s16 field_0x610;            /* 0x610: 30 at the start, counts down to 0 */
    u8 field_0x612[0xE];        /* 0x612 */
    /* size 0x620 */
};

#endif
