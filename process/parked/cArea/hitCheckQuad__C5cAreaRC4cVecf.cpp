/* 93.01%, same instructions in the same order; ten places with other registers, all in the two limits of the height:
   m_Height needs $f2, m_Y (and the lower limit) $f1, pos.y $f3; here $f1, $f3 (then $f1, $f3), $f4. The rest matches: the corners in locals, `/ 4.0f`.
   Excluded: a variable of its own for each limit, the limits changed step by step, pos.y in a local, middle before low.
   Next idea: tools/lreg.py on these five numbers; the scaling of a range as an inline function. */
bool cArea::hitCheckQuad(const cVec &pos, f32 scale) const {
    cVec a;
    cVec b;
    cVec c;
    cVec d;
    cVec center;
    f32 low = m_Y;
    f32 middle = m_Height * 0.5f + low;
    f32 high = m_Height + low;
    low = (low - middle) * scale + middle;
    high = (high - middle) * scale + middle;
    if (pos.y < low) {
        return false;
    }
    if (high < pos.y) {
        return false;
    }
    f32 x0 = m_Corner[0].x;
    f32 z0 = m_Corner[0].z;
    f32 x1 = m_Corner[1].x;
    f32 z1 = m_Corner[1].z;
    f32 x2 = m_Corner[2].x;
    f32 z2 = m_Corner[2].z;
    f32 x3 = m_Corner[3].x;
    f32 z3 = m_Corner[3].z;
    a.set(x0, 0.0f, z0);
    b.set(x1, 0.0f, z1);
    c.set(x2, 0.0f, z2);
    d.set(x3, 0.0f, z3);
    center = (a + b + c + d) / 4.0f;
    a.set((x0 - center.x) * scale + center.x, 0.0f, (z0 - center.z) * scale + center.z);
    b.set((x1 - center.x) * scale + center.x, 0.0f, (z1 - center.z) * scale + center.z);
    c.set((x2 - center.x) * scale + center.x, 0.0f, (z2 - center.z) * scale + center.z);
    d.set((x3 - center.x) * scale + center.x, 0.0f, (z3 - center.z) * scale + center.z);
    return isInsideQuad(pos, a, b, c, d) != 0;
}
