#ifndef ESP20_H
#define ESP20_H

#include "types.h"
#include "cObjTestSet.h"
#include "espWork.h"

/* A model whose picture moves over it. */
class esp20 : public espBase {
public:
    enum eType
    {
        TYPE_MODEL,    /* with the textures of the model */
        TYPE_EFF_TEX,  /* with a texture of the effects */
        TYPE_2,
        TYPE_NUM
    };

    esp20() { m_pModel = 0; }
    virtual ~esp20();
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();
    int createModel(); /* 0: there is no such model */

    cObjTestSet *m_pModel; /* 0x2B0 */
    int m_ModelNo;         /* 0x2B4 for cEspModel::getModel */
    int m_MotionNo;        /* 0x2B8 1 more than for cEspModel::getMotion, 0: none */
    f32 m_ScrollU;         /* 0x2BC so far the picture moves in a frame */
    f32 m_ScrollV;         /* 0x2C0 */
    f32 m_SwingU;          /* 0x2C4 so far it swings besides */
    f32 m_SwingV;          /* 0x2C8 */
    f32 m_SwingSpeedU;     /* 0x2CC of m_SwingAngU in a frame, 0: it does not swing */
    f32 m_SwingSpeedV;     /* 0x2D0 */
    f32 m_SwingAngU;       /* 0x2D4 */
    f32 m_SwingAngV;       /* 0x2D8 */
    u32 m_Type;            /* 0x2DC eType */
    int m_TexNo;           /* 0x2E0 for espSys::getEffT32Addr */
    u8 field_0x2e4[0x4];   /* 0x2E4 */
    u8 m_EffGroup;         /* 0x2E8 an effect that stays with the model, tagEFF_PARAM::m_Group, 0: none */
    u8 m_IsTexMtx;         /* 0x2E9 1: the picture is scaled or turned */
    f32 m_TexScaleU;       /* 0x2EC */
    f32 m_TexScaleV;       /* 0x2F0 */
    f32 m_TexAng;          /* 0x2F4 */
    f32 m_TexAngSpeed;     /* 0x2F8 */
    u8 field_0x2fc[0x4];   /* 0x2FC */
    f32 m_ParamScale;      /* 0x300 tagEFF_PARAM::m_SizeRate */
    /* size 0x310 */
};

#endif
