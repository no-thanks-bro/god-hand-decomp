/* Cloth and hair: joints of a model that hang from each other and swing. */
#ifndef EMCLOTH_H
#define EMCLOTH_H

#include "types.h"
#include "objId.h"
#include "vec.h"

class cObj;
class cParts;

/* a ball that the cloth does not go into; it lies between two joints of the body.
   GUESS: the names of this type and of its members */
struct CLOTH_COLLISION {
    u16 field_0x00;     /* 0x00 */
    u8 m_PartsA;        /* 0x02 */
    u8 m_PartsB;        /* 0x03 */
    f32 m_Rate;         /* 0x04: 1.0f: at the first joint, 0.0f: at the second */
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
        NO_LINK_DIAGONAL = 0x4, /* m_pLink[2] and m_pLink[3] */
        NO_ANGLE_LIMIT = 0x10, /* m_pAngleLimit */
        NO_FOLLOW = 0x20,     /* the movement of the body */
        NO_WIND = 0x40,       /* the wind of the room */
        NO_FLOOR = 0x100,
        OWN_WIND = 0x400      /* m_Wind blows */
    };

    int m_Num;                       /* 0x00: joints */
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
    int m_CollisionNum;              /* 0x38 */
    f32 m_Gravity;                   /* 0x3C */
    f32 m_Damping;                   /* 0x40: what is left of the speed in the next frame */
    int m_LengthLoop;                /* 0x44: how often the distances are corrected in a frame */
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
    cVec field_0x00;     /* 0x00 */
    cVec field_0x10;     /* 0x10 */
    u8 field_0x20[0x10]; /* 0x20 */
    cVec m_Speed;        /* 0x30 */
    cVec m_Pos;          /* 0x40 */
    cVec m_PosOld;       /* 0x50 */
    u8 field_0x60[0x20]; /* 0x60 */
    cVec field_0x80;     /* 0x80 */
    u8 field_0x90[0x10]; /* 0x90 */
};

void ClothInit(cObj *obj, CLOTH_INFO *cloth, PEN_INFO *pen, f32 length, f32 radius);
void ClothMove(cObj *obj, CLOTH_INFO *cloth, PEN_INFO *pen);
void ClothReset(cObj *obj, CLOTH_INFO *cloth, PEN_INFO *pen); /* to the places that the model has now */

void EmClothInit(eObjId id, cObj *obj, PEN_INFO *pen, CLOTH_INFO *cloth);
void EmClothMove(eObjId id, cObj *obj, PEN_INFO *pen, CLOTH_INFO *cloth);

#endif
