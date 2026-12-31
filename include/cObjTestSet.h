#ifndef COBJTESTSET_H
#define COBJTESTSET_H

#include "types.h"
#include "cObjBase.h"
#include "motion.h"
#include "Sys.h"

/* An object that only shows a model and perhaps a motion: OBJ_ID_EF. */
class cObjTestSet : public cObjBase {
public:
    enum { ARG_BILLBOARD = 1 }; /* m_Arg: it turns to the camera. GUESS: the name */

    virtual int Initialize();
    virtual void Move();
    virtual bool isClip() const { return stopCk(cSys::NOSTOP2_EFFECT); }

    MOTION_DATA *m_pMotion; /* 0x4D0 may be 0 */
    u8 m_IsMotionSet;       /* 0x4D4: m_pMotion has begun */
    /* size 0x4E0 */
};

#endif
