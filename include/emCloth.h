/* Cloth and hair: joints of a model that hang from each other and swing. */
#ifndef EMCLOTH_H
#define EMCLOTH_H

#include "types.h"
#include "objId.h"
#include "vec.h"

class cObj;
class cParts;

/* a shape that the cloth does not go into: a ball between two joints of the body, or a capsule from the one to the other.
   GUESS: the names of this type and of its members */
struct CLOTH_COLLISION {
    enum { BALL, CAPSULE }; /* m_Type */

    u16 m_Type;         /* 0x00 */
    u8 m_PartsA;        /* 0x02 */
    u8 m_PartsB;        /* 0x03 */
    f32 m_Rate;         /* 0x04: 0.0f: at the first joint, 1.0f: at the second */
    f32 m_Radius;       /* 0x08 */
    cVec m_OfsA;        /* 0x10: from the first joint */
    cVec m_OfsB;        /* 0x20: from the second joint */
};

/* what a cloth is made of. A list has one entry for each of its joints; 0xFF: none, a null pointer: no such list.
   GUESS: the names of the members */
struct CLOTH_INFO {
    /* m_Flag; what is not done */
    enum {
        NO_COLLISION = 0x1,   /* m_pCollision */
        NO_LENGTH = 0x2,      /* the joints keep their distance */
        NO_LINK = 0x4,        /* m_pLink */
        NO_LENGTH_FIX = 0x8,  /* the length of the joints at the end of the frame */
        NO_ANGLE_LIMIT = 0x10, /* m_pAngleLimit */
        NO_FOLLOW = 0x20,     /* the movement of the body */
        NO_WIND = 0x40,       /* the wind of the room */
        COLLISION_LINE = 0x80, /* the whole joint is kept out of the body, not its end only */
        NO_FLOOR = 0x100,
        OWN_WIND = 0x400      /* m_Wind blows */
    };

    u32 m_Num;                       /* 0x00: joints */
    const u8 *m_pParts;              /* 0x04: their numbers */
    const u8 *m_pLink[4];            /* 0x08: joints beside this one that keep their distance to it */
    const u8 *m_pParent;             /* 0x18 */
    const u8 *m_pChild;              /* 0x1C */
    const f32 *m_pGravity;           /* 0x20: in place of m_Gravity */
    const f32 *m_pDamping;           /* 0x24: in place of m_Damping */
    const f32 *m_pAngleLimit;        /* 0x28 */
    const f32 *m_pWindPhase;         /* 0x2C */
    const f32 *m_pWindScale;         /* 0x30 */
    CLOTH_COLLISION *m_pCollision;   /* 0x34 */
    u32 m_CollisionNum;              /* 0x38 */
    f32 m_Gravity;                   /* 0x3C */
    f32 m_Damping;                   /* 0x40: what is left of the speed in the next frame */
    u32 m_LengthLoop;                /* 0x44: how often the distances are corrected in a frame */
    f32 m_WindAng;                   /* 0x48 */
    f32 m_LengthRate;                /* 0x4C: how much of an error is corrected at once */
    f32 field_0x50;                  /* 0x50: is never read */
    cParts **m_ppParts;              /* 0x54: in place of the joints of the model */
    cObj *m_pBody;                   /* 0x58: whose joints m_pCollision means; 0: the model itself */
    u32 m_Flag;                      /* 0x5C */
    cVec m_Wind;                     /* 0x60 */
    f32 m_WindAngSpeed;              /* 0x70 */
};

/* one joint of a cloth.
   GUESS: the names of the members */
struct PEN_INFO {
    /* m_Fix */
    enum {
        FIX = 0x1 /* m_Pos is m_FixPos in each frame */
    };

    cVec m_Ofs;          /* 0x00: from this joint to the next one, not turned */
    cVec m_Dir;          /* 0x10: the same with the length 1 */
    f32 m_LinkLength[4]; /* 0x20: half the distance to the joints of CLOTH_INFO::m_pLink */
    cVec m_Speed;        /* 0x30 */
    cVec m_Pos;          /* 0x40: the end of the joint, where the next one begins */
    cVec m_PosOld;       /* 0x50 */
    f32 m_Length[6];     /* 0x60: of the joint; only the first one is used */
    f32 m_Radius;        /* 0x78: distance to the floor */
    cVec m_FixPos;       /* 0x80 */
    u8 m_IsHit;          /* 0x90: 1: touches the body */
    u8 m_Fix;            /* 0x91 */

    void setPos(const cVec &pos) { m_Pos = pos; } /* GUESS: the name */
};

void ClothInit(cObj *pObj, CLOTH_INFO *pCloth, PEN_INFO *pPen, f32 length, f32 radius);
void ClothMove(cObj *pObj, CLOTH_INFO *pCloth, PEN_INFO *pPen);
void ClothReset(cObj *pObj, CLOTH_INFO *pCloth, PEN_INFO *pPen); /* to the places that the model has now */

void EmClothInit(eObjId id, cObj *pObj, PEN_INFO *pPen, CLOTH_INFO *pCloth);
void EmClothMove(eObjId id, cObj *pObj, PEN_INFO *pPen, CLOTH_INFO *pCloth);
/* GUESS: the name; m_pBody */
void EmClothSetBody(cObj *pBody, CLOTH_INFO *pCloth);

#endif
