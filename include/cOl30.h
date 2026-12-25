#ifndef COL30_H
#define COL30_H

#include "types.h"
#include "Cloth.h"
#include "cOmBase.h"

/* A piece of cloth. */
class cOl30 : public cOmBase {
public:
    enum {
        GRID_X = 7, /* points in a row */
        GRID_Y = 2, /* and in a column */
        STEP_X = 1, /* every so many columns have joints of the model, the others stand between them */
        STEP_Y = 1, /* the same for the rows */
        POINT_NUM = GRID_X * GRID_Y,
        SPRING_NUM = 7
    };

    cOl30();
    virtual ~cOl30();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_die();
    void SetInitialPosition(const cVec &pos, const cVec &rot);
    virtual void setPos(const cVec &pos);
    virtual void setRot(const cVec &rot);

    CLOTH_POINT m_Point[POINT_NUM];    /* 0x0600 */
    CLOTH_SPRING m_Spring[SPRING_NUM]; /* 0x0A60 */
    Cloth m_Cloth;                     /* 0x0B10 */
    /* size 0x1B40 */
};

#endif
