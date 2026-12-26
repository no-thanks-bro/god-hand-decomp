#ifndef COBJ_H
#define COBJ_H

#include "types.h"
#include "cModel.h"
#include "objId.h"

class cObj : public cModel {
public:
    enum eModelFlag {
        MODEL_FADE = 0x10,     /* m_Color.w is between 0 and 1: the model is half transparent */
        MODEL_SUSPEND = 0x8000, /* in m_ModelFlag */
        MODEL_RELEASED = 0x80000000 /* GUESS: the name; cEmManage forgets such an enemy */
    };

    enum { /* in field_0x2f0; GUESS: the names, for cloth and hair that hang on another object */
        CLOTH_RESET = 0x1, /* it begins again to swing */
        CLOTH_FOLLOW = 0x2 /* it is moved to its parent as a whole */
    };

    cObj();
    virtual ~cObj();
    void setId(eObjId id);
    int isId(eObjId id) const { return m_Id == id; } /* GUESS: the name */
    u16 getId() const { return m_Id; } /* GUESS: the name */
    void turnTo(const cVec &pos, f32 speed); /* m_Rot.y towards a place, at most by speed. GUESS: the name */
    void setTestReg(u64 test); /* for both frames: the register TEST of the drawing hardware, for all meshes */
    virtual int Initialize() = 0;
    virtual void Release() {}
    virtual void Move() = 0;
    virtual void R0_scenario();
    virtual void setSuspend(bool suspend) {
        if (suspend == true) {
            m_ModelFlag |= MODEL_SUSPEND;
        } else {
            m_ModelFlag &= ~MODEL_SUSPEND;
        }
    }

    bool isSuspend() const {
        if (m_ModelFlag & MODEL_SUSPEND) {
            return true;
        }
        return false;
    }

    u32 m_IdFlag;          /* 0x2D0: the group of m_Id as one bit */
    u8 field_0x2d4[0x1C];  /* 0x2D4 */
    int field_0x2f0;       /* 0x2F0 */
    u8 m_Rno0;             /* 0x2F4: the state (R0_scenario); the next three are the steps in it */
    u8 m_Rno1;             /* 0x2F5 */
    u8 m_Rno2;             /* 0x2F6 */
    u8 m_Rno3;             /* 0x2F7 */
    int field_0x2f8;       /* 0x2F8 ? */
    u8 field_0x2fc;        /* 0x2FC */
    u8 field_0x2fd;        /* 0x2FD */
    u16 m_Id;              /* 0x2FE: eObjId */
    u16 field_0x300;       /* 0x300 ? */
    u8 field_0x302[0x2];   /* 0x302 */
    u32 *m_pData;          /* 0x304: the data file; it begins with the offsets of its parts */
    u8 field_0x308[0x8];   /* 0x308 */
    /* size 0x310 */
};

#endif
