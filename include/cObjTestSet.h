#ifndef COBJTESTSET_H
#define COBJTESTSET_H

#include "types.h"
#include "cObjBase.h"
#include "motion.h"

/* An object that only shows a model and perhaps a motion: OBJ_ID_EF. */
class cObjTestSet : public cObjBase {
public:
    virtual ~cObjTestSet();
    virtual int Initialize();
    virtual void Move();
    virtual bool isClip() const;

    MOTION_DATA *m_pMotion; /* 0x4D0 may be 0 */
    u8 field_0x4d4;         /* 0x4D4 1 with a motion of an effect, for Move */
    /* size 0x4E0 */
};

#endif
