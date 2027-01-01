/* An object of a room with three joints that opens, closes and burns. */
#ifndef COL2B_H
#define COL2B_H

#include "types.h"
#include "cOmBase.h"
#include "cOmSub.h"
#include "vec.h"

class cOl2b : public cOmBase {
public:
    /* values of m_Rno0 */
    enum {
        R0_WAIT,
        R0_OPEN,
        R0_CLOSE,
        R0_INIT,
        R0_DIE
    };
    /* values of m_Rno1 in R0_open, R0_close and R0_init */
    enum {
        TURN_INIT = 0,
        TURN_MOVE = 1 /* until all joints have their angle */
    };
    /* values of m_State */
    enum {
        STATE_INIT, /* neither open nor closed */
        STATE_OPEN,
        STATE_CLOSE
    };
    enum {
        JOINT_NUM = 3
    };

    cOl2b();
    virtual ~cOl2b();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_die();
    void R0_open();
    void R0_close();
    void R0_init();
    void setOpen();
    void setClose();
    void setInit();
    void setOpenFix(); /* ...Fix: at once */
    void setCloseFix();
    void setInitFix();
    void setFire();
    void clearFire();
    int getState();
    int isActive(); /* it moves */

    cOmSub m_Sub[JOINT_NUM]; /* 0x600 */
    u8 field_0xa20[0x4];     /* 0xA20 */
    int m_State;             /* 0xA24 */
    u8 m_IsActive;           /* 0xA28 */
    u8 m_IsFire;             /* 0xA29 */
    /* size 0xA30 */
};

#endif
