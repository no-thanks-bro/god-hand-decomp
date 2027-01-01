/* A piece of cloth that hangs on an object and moves in the wind: a grid of points with springs between them. */
#ifndef CLOTH_H
#define CLOTH_H

#include "types.h"
#include "vec.h"

/* One point of the grid. GUESS: the names of this type and of its members; so for the next three types */
struct CLOTH_POINT {
    cVec m_Pos;           /* 0x00 */
    cVec m_Speed;         /* 0x10 */
    cVec m_Acc;           /* 0x20 */
    cVec m_Force;         /* 0x30 */
    f32 m_Mass;           /* 0x40 */
    f32 m_InvMass;        /* 0x44 1 / m_Mass */
    u8 m_IsFix;           /* 0x48 1 = it hangs on the object and does not move by itself */
    /* size 0x50 */
};

struct CLOTH_SPRING {
    CLOTH_POINT *m_pPoint[2]; /* 0x00 its ends */
    f32 m_Power;              /* 0x08 the force for each unit that it is too long */
    f32 m_Damping;            /* 0x0C the force against the speed of the ends */
    f32 m_Length;             /* 0x10 without a force */
    u8 m_IsHit;               /* 0x14 1 = the shapes of the objects are tested against it: only those of m_Type 1 */
    /* size 0x18 */
};

/* a point that stands in a shape, and the way out */
struct CLOTH_PUSH {
    CLOTH_POINT *m_pPoint; /* 0x00 */
    cVec m_Move;           /* 0x10 */
    /* size 0x20 */
};

/* the data that a point is made from */
struct CLOTH_POINT_DATA {
    u8 m_X;
    u8 m_Y;
    u8 m_Mass; /* its part of the sum of all */
    u8 m_IsFix;
};

struct CLOTH_SPRING_DATA {
    u8 m_X0;
    u8 m_Y0;
    u8 m_X1;
    u8 m_Y1;
    u8 m_Type; /* SPRING_... */
};

class Cloth {
public:
    /* CLOTH_SPRING_DATA::m_Type */
    enum {
        SPRING_NEAR,  /* to a neighbour */
        SPRING_SLANT, /* slanting */
        SPRING_FAR    /* over a point */
    };

    enum { PUSH_MAX = 128 };

    /* divX, divY: the number of points in a row and a column, less one */
    Cloth(int divX, int divY, CLOTH_POINT *pPoint, CLOTH_SPRING *pSpring, int springNum);
    ~Cloth();
    /* mass: that of the whole cloth; massSum: the sum of all m_Mass in the data */
    void init(u32 massSum, const CLOTH_POINT_DATA *pPoint, int pointNum, const CLOTH_SPRING_DATA *pSpring, int springNum, f32 mass);
    void move(f32 time);
    void calcForce();
    /* these two find the springs that go through a shape: a line of this height above pos with a radius, and a ball */
    void hitCapsule(const cVec &pos, f32 radius, f32 height);
    void hitBall(const cVec &pos, f32 radius);
    void moveOut(); /* the points that the two have found */
    /* from pos the wind blows into the direction dir; range: how far it is felt */
    void AddWind(const cVec &pos, f32 range, const cVec &dir, f32 power);
    CLOTH_POINT &getPoint(int x, int y) { return m_pPoint[y * (m_DivX + 1) + x]; }

    int m_DivX;                  /* 0x0000 */
    int m_DivY;                  /* 0x0004 */
    int m_SpringNum;             /* 0x0008 */
    int m_PushNum;               /* 0x000C */
    CLOTH_POINT *m_pPoint;       /* 0x0010 */
    CLOTH_SPRING *m_pSpring;     /* 0x0014 */
    CLOTH_PUSH m_Push[PUSH_MAX]; /* 0x0020 */
    u8 field_0x1020[0x10];       /* 0x1020 */
    /* size 0x1030 */
} __attribute__((aligned(16)));

#endif
