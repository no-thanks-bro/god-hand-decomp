/* The vector and the matrix of the game. */
#ifndef VEC_H
#define VEC_H

#include "types.h"
#include "capVu0.h"
#include "vu0.h"

#define PI 3.1415927f
#define RAD(deg) ((deg) * (PI / 180.0f)) /* an angle in degrees */

class cMatrix;

/* a position, a direction or three angles; w is 1 and only counts in products with a matrix */
class cVec {
public:
    union {
        struct {
            f32 x; /* 0x0 */
            f32 y; /* 0x4 */
            f32 z; /* 0x8 */
            f32 w; /* 0xC */
        };
        f32 v[4];
    };

    cVec() { __asm__ __volatile__("sqc2 $vf0, %0" : "=m"(v)); } /* {0, 0, 0, 1} */
    cVec(f32 vx, f32 vy, f32 vz) {
        x = vx;
        y = vy;
        z = vz;
        w = 1.0f;
    }
    void set(f32 vx, f32 vy, f32 vz, f32 vw) {
        x = vx;
        y = vy;
        z = vz;
        w = vw;
    }
    /* with w */
    cVec(const cVec &o) {
        __asm__ __volatile__(
            "lqc2 $vf4, 0(%1)\n"
            "sqc2 $vf4, %0"
            : "=m"(v)
            : "r"(o.v));
    }

    void set(f32 vx, f32 vy, f32 vz) {
        x = vx;
        y = vy;
        z = vz;
    }
    void setW(f32 vw) { w = vw; } /* GUESS: the name */
    /* w is not copied */
    cVec &operator=(const cVec &o) {
        if (this != &o) {
            x = o.x;
            y = o.y;
            z = o.z;
        }
        return *this;
    }
    /* from four plain numbers; w is not copied */
    cVec &operator=(const f32 *o) {
        x = o[0];
        y = o[1];
        z = o[2];
        return *this;
    }
    /* with w */
    bool operator==(const cVec &o) const {
        if (x != o.x || y != o.y || z != o.z || w != o.w) {
            return false;
        }
        return true;
    }
    bool operator!=(const cVec &o) const { return !(*this == o); }
    /* the operations change x, y and z only */
    cVec &operator+=(const cVec &o) {
        __asm__ __volatile__(
            "lqc2 $vf4, %0\n"
            "lqc2 $vf5, 0(%1)\n"
            "vadd.xyz $vf4, $vf4, $vf5\n"
            "sqc2 $vf4, %0"
            : "+m"(v)
            : "r"(o.v));
        return *this;
    }
    cVec &operator-=(const cVec &o) {
        vu0SubVectorXYZ(v, o.v);
        return *this;
    }
    cVec &operator*=(f32 s) {
        vu0ScaleVectorXYZ(v, s);
        return *this;
    }
    cVec &operator+=(f32 s) {
        vu0AddScalarXYZ(v, s);
        return *this;
    }
    cVec &operator-=(f32 s) {
        vu0SubScalarXYZ(v, s);
        return *this;
    }
    cVec &operator*=(const cVec &o) {
        vu0MulVectorXYZ(v, o.v);
        return *this;
    }
    cVec &operator*=(const cMatrix &m); /* mtx.h */
    cVec operator+(const cVec &o) const {
        return cVec(*this) += o;
    }
    cVec operator-(const cVec &o) const {
        cVec r;
        __asm__ __volatile__(
            "lqc2 $vf4, 0(%1)\n"
            "lqc2 $vf5, 0(%2)\n"
            "vsub.xyz $vf4, $vf4, $vf5\n"
            "sqc2 $vf4, %0"
            : "=m"(r.v)
            : "r"(v), "r"(o.v));
        return r;
    }
    cVec operator*(f32 s) const {
        return cVec(*this) *= s;
    }
    cVec operator/(f32 s) const {
        return cVec(*this) *= 1.0f / s;
    }

    operator f32 *() { return v; }
    operator const f32 *() const { return v; }

    /* GUESS: the name; the game only shows its code. A vector without length gives {0, 0, 0, 1} */
    cVec normalize() const {
        cVec r;
        f32 length = magnitude();
        if (length > 0.0f) {
            f32 rate = 1.0f / length;
            r.x = x * rate;
            r.y = y * rate;
            r.z = z * rate;
            r.w = w;
        }
        return r;
    }
    f32 magnitude() const { return capVu0Length(v); }
    f32 magnitudeSq() const { return capVu0LengthSq(v); }
    /* GUESS: the names of both; the game only shows their code */
    /* without the height. GUESS: the name */
    f32 magnitudeXZ() const {
        f32 sq = x * x + z * z;
        return sqrtf(sq);
    }
    f32 magnitudeSqXZ() const { return x * x + z * z; } /* the square of it */
    f32 dot(const cVec &o) const { return x * o.x + y * o.y + z * o.z; }
    cVec cross(const cVec &o) const { return cVec(y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x); }
} __attribute__((aligned(16)));

extern f32 V0001[4]; /* {0, 0, 0, 1} */
extern f32 V1001[4]; /* {1, 0, 0, 1} */
extern f32 V0101[4]; /* {0, 1, 0, 1}, up */
extern f32 V0011[4]; /* {0, 0, 1, 1} */
extern f32 V1110[4]; /* {1, 1, 1, 0} */
extern f32 V0000[4]; /* {0, 0, 0, 0} */
extern f32 V1111[4]; /* {1, 1, 1, 1} */

void VecCopy(cVec &dst, const cVec &src); /* with w */
/* these set w to 1 */
void VecSet(cVec &dst, f32 x, f32 y, f32 z);
void VecAdd(cVec &dst, const cVec &a, const cVec &b);
void VecSub(cVec &dst, const cVec &a, const cVec &b);
void VecMul(cVec &dst, const cVec &a, const cVec &b);

/* four rows; the last one is the translation */
class cMatrix {
public:
    typedef f32 Row[4];

    f32 m[4][4];

    cMatrix() {}
    explicit cMatrix(const Row *o) { vu0CopyMatrix(m, o); }
    cMatrix(const cMatrix &o) { vu0CopyMatrix(m, o.m); }

    void setUnit() { vu0UnitMatrix(m); }
    cMatrix &operator=(const cMatrix &o) {
        vu0CopyMatrix(m, o.m);
        return *this;
    }

    cVec &row(int no) { return *(cVec *)m[no]; }
    const cVec &row(int no) const { return *(const cVec *)m[no]; }
    f32 &at(int no, int column) { return m[no][column]; } /* GUESS: the name */

    operator Row *() { return m; }
    operator const Row *() const { return m; }
} __attribute__((aligned(16)));

void VecRotY(cVec &dst, const cVec &src, f32 ang);
void VecRotVec(cVec &dst, const cVec &src, const cVec &rot, u8 order); /* src turned by three angles. GUESS: the name order; the rooms give 0 */

#endif
