/* The vector and the matrix of the game. */
#ifndef VEC_H
#define VEC_H

#include "types.h"

f32 capVu0Length(const f32 *v);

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

    cVec(); /* {0, 0, 0, 1} */
    cVec(f32 vx, f32 vy, f32 vz) {
        x = vx;
        y = vy;
        z = vz;
        w = 1.0f;
    }
    cVec(const cVec &o); /* with w */

    /* w is not copied */
    cVec &operator=(const cVec &o) {
        if (this != &o) {
            x = o.x;
            y = o.y;
            z = o.z;
        }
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
    cVec &operator+=(const cVec &o); /* x, y, z only, as the next two */
    cVec &operator*=(f32 s);
    cVec operator-(const cVec &o) const;

    operator f32 *() { return v; }
    operator const f32 *() const { return v; }

    f32 magnitude() const { return capVu0Length(v); }
} __attribute__((aligned(16)));

/* four rows; the last one is the translation */
class cMatrix {
public:
    typedef f32 Row[4];

    f32 m[4][4];

    void setUnit();
    cMatrix &operator=(const cMatrix &o);

    operator Row *() { return m; }
    operator const Row *() const { return m; }
} __attribute__((aligned(16)));

#endif
