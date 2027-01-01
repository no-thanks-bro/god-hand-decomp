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
        /* ReleaseObj sets the first one, the next two follow frame by frame, then the object goes. GUESS: the names */
        MODEL_RELEASED = 0x80000000,
        MODEL_RELEASE_WAIT1 = 0x40000000,
        MODEL_RELEASE_WAIT2 = 0x20000000,
        MODEL_RELEASE_ANY = 0xE0000000
    };

    enum { /* in m_ObjFlag; GUESS: the names, the first three for cloth and hair that hang on another object */
        CLOTH_RESET = 0x1, /* it begins again to swing */
        CLOTH_FOLLOW = 0x2, /* it is moved to its parent as a whole */
        CLOTH_READY = 0x40, /* its model is there */
        OBJ_NO_HP_BAR = 0x1000 /* cCockMiddleBoss does not show it */
    };

    enum {
        R0_SCENARIO = 4 /* m_Rno0 while a scene moves it, in all classes of figures: R0_scenario */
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

    int m_ObjFlag;         /* 0x2F0: CLOTH_..., OBJ_... */
    u8 m_Rno0;             /* 0x2F4: the state (R0_scenario); the next three are the steps in it */
    u8 m_Rno1;             /* 0x2F5 */
    u8 m_Rno2;             /* 0x2F6 */
    u8 m_Rno3;             /* 0x2F7 */
    int m_Arg;             /* 0x2F8: GUESS: what the one who makes it wants of it: the number of the piece (createScroll), ARG_... (cObjTestSet) */
    u8 m_NewNo;            /* 0x2FC: goes up by one with each new object */
    u8 m_Layer;            /* 0x2FD: the part of the room it belongs to, see cSceAtManager::isDisp */
    u16 m_Id;              /* 0x2FE: eObjId */
    u16 m_NewId;           /* 0x300: eObjId with which it was made, setId can change m_Id */
    u32 *m_pData;          /* 0x304: the data file; it begins with the offsets of its parts */
    /* size 0x310 */
};

/* the address of a part of m_pData, in the functions of an object. GUESS: a macro, and its name */
#define DATA(no) (m_pData[no] + (u32)m_pData)

/* the state and its steps. GUESS: the name */
inline void setRno(cObj *pObj, u8 no0, u8 no1, u8 no2, u8 no3) {
    pObj->m_Rno0 = no0;
    pObj->m_Rno1 = no1;
    pObj->m_Rno2 = no2;
    pObj->m_Rno3 = no3;
}

#endif
