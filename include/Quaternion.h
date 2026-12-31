/* Rotations. */
#ifndef QUATERNION_H
#define QUATERNION_H

#include "types.h"
#include "vec.h"

class Quaternion {
public:
    Quaternion() {}
    Quaternion(f32 vx, f32 vy, f32 vz, f32 vw) {
        x = vx;
        y = vy;
        z = vz;
        w = vw;
    }
    Quaternion(const Quaternion &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
    }
    Quaternion(const cVec &axis, f32 ang) { SetRotationAxis(axis, ang); }

    void set(f32 vx, f32 vy, f32 vz) {
        x = vx;
        y = vy;
        z = vz;
    }
    /* GUESS: the operators; the game only shows their code */
    Quaternion &operator=(const Quaternion &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
    Quaternion operator-(const Quaternion &o) const {
        return Quaternion(x - o.x, y - o.y, z - o.z, w - o.w);
    }

    operator f32 *() { return &x; }
    operator const f32 *() const { return &x; }

    /* GUESS: the names of the next two */
    Quaternion Conjugate() const {
        Quaternion r = *this;
        return Quaternion(-r.x, -r.y, -r.z, r.w);
    }
    Quaternion &Inverse() {
        f32 sq = x * x + y * y + z * z + w * w;
        f32 rate = 1.0f / sq;
        x = -x * rate;
        y = -y * rate;
        z = -z * rate;
        w *= rate;
        return *this;
    }
    Quaternion operator*(const Quaternion &o) const {
        return Quaternion(y * o.z - z * o.y + x * o.w + w * o.x, z * o.x - x * o.z + y * o.w + w * o.y,
                          x * o.y - y * o.x + z * o.w + w * o.z, w * o.w - x * o.x - y * o.y - z * o.z);
    }

    void SetRotationAxis(const cVec &axis, f32 ang);
    void AddRotationAxis(const cVec &axis, f32 ang);
    void GetEulerXYZ(cVec &rot) const;
    void SetEulerXYZ(const cVec &rot);
    void SetVectorRotation(const cVec &from, const cVec &to);
    void SetCoordinateRotationZ(const cVec &, const cVec &);
    /* GUESS: the names from here on */
    void SetCoordinateRotationXZ(const cVec &side, const cVec &dir); /* dir becomes the z axis, side only shows where x lies */
    void Interpolate(const Quaternion &a, const Quaternion &b, f32 rate); /* rate 0 gives a, 1 gives b */
    cVec Rotate(const cVec &v) const; /* v turned by this rotation */
    void SetRotationMatrix(const cMatrix &mtx);
    void GetRange(f32 &min, f32 &max) const;

    union {
        struct {
            f32 x; /* 0x0 */
            f32 y; /* 0x4 */
            f32 z; /* 0x8 */
            f32 w; /* 0xC */
        };
        f32 v[4];
    };
} __attribute__((aligned(16)));

#endif
