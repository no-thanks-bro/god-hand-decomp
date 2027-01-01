/* A camera that looks from one part of a model at another one. */
#ifndef CPARTSCAMERA_H
#define CPARTSCAMERA_H

#include "types.h"
#include "cCamera.h"

class cParts;

class cPartsCamera : public cCamera {
public:
    cPartsCamera();
    virtual void reset();
    virtual void calc();
    void SetParts(cParts *pParent, cParts *pEye, cParts *pTarget);

    cParts *m_pParent; /* 0x360 the places of the other two are against this one */
    cParts *m_pEye;    /* 0x364 its rotation around y is the angle of view */
    cParts *m_pTarget; /* 0x368 its rotation around y tilts the picture */
    /* size 0x370 */
};

#endif
