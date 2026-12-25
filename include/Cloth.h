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
    f32 m_InvMass;        /* 0x44: 1 / m_Mass */
    u8 m_IsFix;           /* 0x48: 1 = it hangs on the object and does not move by itself */
    u8 field_0x49[0x7];   /* 0x49 */
    /* size 0x50 */
};

struct CLOTH_SPRING {
    CLOTH_POINT *m_pPoint[2]; /* 0x00: its ends */
    u8 field_0x08[0x10];      /* 0x08 */
    /* size 0x18 */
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
    u8 m_Type; /* 0: to a neighbour, 1: slanting, 2: over a point */
};

class Cloth {
public:
    /* divX, divY: the number of points in a row and a column, less one */
    Cloth(int divX, int divY, CLOTH_POINT *point, CLOTH_SPRING *spring, int springNum);
    ~Cloth();
    /* mass: that of the whole cloth; massSum: the sum of all m_Mass in the data */
    void init(u32 massSum, const CLOTH_POINT_DATA *point, int pointNum, const CLOTH_SPRING_DATA *spring, int springNum, f32 mass);
    void move(f32 time);
    /* from pos the wind blows into the direction dir; range: how far it is felt */
    void AddWind(const cVec &pos, f32 range, const cVec &dir, f32 power);
    CLOTH_POINT &getPoint(int x, int y) { return m_pPoint[(m_DivX + 1) * y + x]; }

    int m_DivX;              /* 0x0000 */
    int m_DivY;              /* 0x0004 */
    int m_SpringNum;         /* 0x0008 */
    int field_0x000c;        /* 0x000C */
    CLOTH_POINT *m_pPoint;   /* 0x0010 */
    CLOTH_SPRING *m_pSpring; /* 0x0014 */
    u8 field_0x0018[0x1018]; /* 0x0018 */
    /* size 0x1030 */
} __attribute__((aligned(16)));

#endif
