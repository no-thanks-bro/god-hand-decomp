#ifndef ESP25_H
#define ESP25_H

#include "types.h"
#include "cObjTestSet.h"
#include "espWork.h"

/* A model, still or with a motion. */
class esp25 : public espBase
{
public:
    esp25();
    virtual ~esp25();
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();
    int createModel(); /* 0: there is no such model */

    cObjTestSet *m_pModel; /* 0x2B0 */
    int m_ModelNo;         /* 0x2B4 for cEspModel::getModel */
    int m_MotionNo;        /* 0x2B8 1 more than for cEspModel::getMotion, 0: none */
    u8 field_0x2bc[0x4];   /* 0x2BC */
    f32 m_MotionSpeed;     /* 0x2C0 of m_MotionPos in a frame */
    f32 m_MotionAccel;     /* 0x2C4 */
    f32 m_MotionStart;     /* 0x2C8 */
    f32 m_AddSpeed;        /* 0x2CC added to m_MotionSpeed at the start */
    f32 m_AddAccel;        /* 0x2D0 the same for m_MotionAccel */
    f32 m_StartRange;      /* 0x2D4 m_MotionStart is changed at random by up to so much */
    f32 m_MotionPos;       /* 0x2D8 0 to 1: the whole motion */
    u8 m_EffGroup;         /* 0x2DC an effect that stays with the model, tagEFF_PARAM::m_Group, 0: none */
    f32 m_ParamScale;      /* 0x2E0 tagEFF_PARAM::field_0x40 */
    /* size 0x2F0 */
};

#endif
