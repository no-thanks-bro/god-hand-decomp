/* What an enemy holds in its hand and throws: it burns down, bounces off the ground and the walls and blows up. */
#ifndef COM60_H
#define COM60_H

#include "types.h"
#include "cOmBase.h"
#include "cSnd.h"
#include "espSys.h"
#include "vec.h"

class cDamageGive;

/* frames until it blows up, when the thrower gives no other number */
#define OM60_BURN_TIME 150.0f

class cOm60 : public cOmBase {
public:
    enum {
        R0_MOVE,
        R0_DAMAGE,
        R0_BREAK,
        R0_DIE
    };
    enum { EFFECT_FUSE = 7 }; /* the number of the effect of the fuse */

    cOm60();
    virtual ~cOm60();
    virtual int Initialize();
    virtual void Move();
    void R0_move();
    void R0_damage(); /* GUESS: the names of these two, they do nothing */
    void R0_break();
    void R0_die();
    void clearDamage();
    void setDamage(); /* it blows up */
    void moveFuse();
    void moveParent(); /* it follows the hand that holds it */
    void calcReflectMtx(cMatrix &mtx, const cVec &normal); /* what turns a speed around at a wall */
    void startFuse() {
        if (!m_IsFuse) {
            m_IsFuse = 1;
            SetEffect(eEffDataType_Em00, eEffId_5, this, 0, EFFECT_FUSE, EFF_OWNER_SAME);
            m_SeId = (eSndId)Snd.SeCall(SE_BLK_CORE, 279, *this, 0, 0, 0, 0);
        }
    }
    int ckParent(); /* 1 while somebody holds it */
    int ckTime();   /* the time runs on; 1: it is over. GUESS: the name */
    void setThrow(const cVec &speed, f32 time);
    void setParent(cObj *pParent, int parts, const cVec &pos, const cVec &rot); /* on that part of it. GUESS: the names of these two */
    void setBounceSe(eSeBlk blk, s16 no);

    cObj *m_pParent;           /* 0x600: who holds it; 0 = thrown */
    int m_ParentParts;         /* 0x604: the number of the part of m_pParent that it hangs on */
    cVec m_ParentPos;          /* 0x610: its place on that part */
    cVec m_ParentRot;          /* 0x620: GUESS: the angle on that part, stored only */
    f32 m_Time;                /* 0x630: frames until it blows up */
    cVec m_Speed;              /* 0x640 */
    cVec m_RotSpeed;           /* 0x650 */
    int field_0x660;           /* 0x660: 1, stored only */
    s16 field_0x664;           /* 0x664: GUESS: the number of a sound, GetSeqSEBase of the holder + 0x11; stored only */
    u8 m_IsBounceSe;           /* 0x666: the sound of the first bounce was played */
    u8 m_IsFuse;               /* 0x667: the effect and the sound of the fuse were started */
    eSndId m_SeId;             /* 0x668: the sound of the fuse */
    cDamageGive *m_pDamage[2]; /* 0x66C: the blows of the explosion */
    int m_DamageCollNo[2];     /* 0x674: what AddDamageCollSphere returns for the two */
    /* size 0x680 */
};

#endif
