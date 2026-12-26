/* What an enemy holds in its hand and throws: it burns down, bounces off the ground and the walls and blows up. */
#ifndef COM60_H
#define COM60_H

#include "types.h"
#include "cOmBase.h"
#include "cSnd.h"
#include "vec.h"

class cDamageGive;

class cOm60 : public cOmBase {
public:
    cOm60();
    virtual ~cOm60();
    virtual int Initialize();
    virtual void Move();
    int ckParent(); /* 1 while somebody holds it */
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
    int field_0x674[2];        /* 0x674: what AddDamageCollSphere returns for the two */
    /* size 0x680 */
};

#endif
