#ifndef COL1C_H
#define COL1C_H

#include "types.h"
#include "Cloth.h"
#include "cOmBase.h"

/* A flag that hangs in a room. */
class cOl1c : public cOmBase {
public:
    enum {
        GRID_X = 3, /* points in a row */
        GRID_Y = 5, /* and in a column */
        STEP_X = 2, /* every so many columns have joints of the model, the others stand between them */
        STEP_Y = 1, /* the same for the rows */
        POINT_NUM = GRID_X * GRID_Y,
        SPRING_NUM = 30
    };

    cOl1c();
    virtual ~cOl1c();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_die();
    void SetInitialPosition(const cVec &pos, const cVec &rot);
    virtual void setPos(const cVec &pos);
    virtual void setRot(const cVec &rot);

    CLOTH_POINT m_Point[POINT_NUM];    /* 0x0600 */
    CLOTH_SPRING m_Spring[SPRING_NUM]; /* 0x0AB0 */
    Cloth m_Cloth;                     /* 0x0D80 */
    /* size 0x1DB0 */
};

#endif
