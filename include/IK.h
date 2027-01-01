/* Bends the arms and legs so that a hand or a foot reaches its place. */
#ifndef IK_H
#define IK_H

#include "types.h"
#include "vec.h"

class cObjBase;
struct MOTION_DATA;

class IK {
public:
    void InverseKinematics(cObjBase *pObj);

    void setMotion(cObjBase *pObj, MOTION_DATA *pMotion); /* GUESS: the name */

    f32 m_GroundReach; /* 0x0: 1.0f; times the size of the part: how far below the foot the ground is looked for */
    /* size 0x4 */
};

#endif
