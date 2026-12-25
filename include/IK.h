/* Bends the arms and legs so that a hand or a foot reaches its place. */
#ifndef IK_H
#define IK_H

class cObjBase;

class IK {
public:
    void InverseKinematics(cObjBase *obj);

    int field_0x00; /* 0x0 ? */
    /* size 0x4 */
};

#endif
