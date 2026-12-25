/* 93.02%, 258 of 258 instructions. Stuck: only $s2 and $s3 are exchanged: dst needs $s2, b needs $s3.
   Proven: unscale() is an inline function with a local for the quotient, the scale is mixed by an inline function, the rows are local references.
   Excluded: a getScale() as inline function (79%), dst.row(n) for the last copy (it changes its order), inline functions for the rows of dst. */
inline cVec lerp(const cVec &a, const cVec &b, f32 rate) { return a + (b - a) * rate; }
inline void unscale(cMatrix &dst, const cMatrix &src, const cVec &scale) {
    f32 rate;
    rate = 1.0f / scale.x;
    sceVu0ScaleVectorXYZ(dst.m[0], src.m[0], rate);
    rate = 1.0f / scale.y;
    sceVu0ScaleVectorXYZ(dst.m[1], src.m[1], rate);
    rate = 1.0f / scale.z;
    sceVu0ScaleVectorXYZ(dst.m[2], src.m[2], rate);
}
void MtxInterpolate(cMatrix &dst, const cMatrix &a, const cMatrix &b, f32 rate) {
    const cVec &a3 = a.row(3);
    const cVec &b3 = b.row(3);
    cVec trans = lerp(a3, b3, rate);
    const cVec &a0 = a.row(0);
    const cVec &a1 = a.row(1);
    const cVec &a2 = a.row(2);
    const cVec &b0 = b.row(0);
    const cVec &b1 = b.row(1);
    const cVec &b2 = b.row(2);
    cVec scaleA(sqrtf(a0.magnitudeSq()), sqrtf(a1.magnitudeSq()), sqrtf(a2.magnitudeSq()));
    cVec scaleB(sqrtf(b0.magnitudeSq()), sqrtf(b1.magnitudeSq()), sqrtf(b2.magnitudeSq()));
    cMatrix rotA;
    cMatrix rotB;
    unscale(rotA, a, scaleA);
    unscale(rotB, b, scaleB);
    Quaternion q;
    Quaternion qb;
    q->SetRotationMatrix(rotA);
    qb->SetRotationMatrix(rotB);
    func_0015A6A0(q, q, qb, rate);
    MtxInitRotQuaternion(dst, q);
    scaleA = lerp(scaleA, scaleB, rate);
    dst.row(0) *= scaleA.x;
    dst.row(1) *= scaleA.y;
    dst.row(2) *= scaleA.z;
    *(cVec *)dst.m[3] = trans;
}
