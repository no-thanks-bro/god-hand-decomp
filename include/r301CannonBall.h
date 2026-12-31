/* A ball of the cannons in the room r301. */
#ifndef R301CANNONBALL_H
#define R301CANNONBALL_H

#include "types.h"
#include "bit.h"
#include "cOmb2.h"
#include "vec.h"

/* the middle of the ship, where the kicked balls fly to */
#define MAST_POS_X -6.0f
#define MAST_POS_Y 4.78f
#define MAST_POS_Z 0.0f

class cR301CannonBall {
public:
    /* the numbers of the bits in m_Flag */
    enum {
        BIT_USED = 0,
        BIT_KICK = 1,   /* the player pushed the right button in time */
        BIT_MISS = 2,   /* and here not */
        BIT_LEG = 3,    /* the leg of the player goes up */
        BIT_REFLECT = 4 /* flies back to the mast */
    };

    cR301CannonBall();
    ~cR301CannonBall();
    int Create(const cVec &pos, const cVec &rot, f32 scale, const cVec &move, f32 gravity, u16 cannon); /* 0: there is no room for it */
    void Delete();
    void Main();
    void ScaleCtrl();
    void SetReflect();

    /* GUESS: the names of these three */
    bool IsFlag(int no) const { return ((s64)m_Flag >> no) & 1; }
    void GetPos(cVec &pos) const {
        if (m_pObj) {
            pos = *m_pObj->m_pPos;
        } else {
            pos = cVec(0.0f, 0.0f, 0.0f);
        }
    }
    void SetColor(f32 r, f32 g, f32 b) {
        if (m_pObj) {
            m_pObj->setMeshColorFromLayer(0, r, g, b);
        }
    }

    cOmb2 *m_pObj; /* 0x0 */
    u32 m_Flag;    /* 0x4 */
    u16 m_Cannon;  /* 0x8 the number of its cannon */
    /* size 0xC */
};

#endif
