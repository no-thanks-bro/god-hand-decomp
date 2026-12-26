/* 53.63%, ours 248, original 247.
   Next: the last call: one register holds the 1 for isFirst, infoMax and the result (movn, movz). */
int ChkCollScrGround(cGameObj &obj, f32 height, cVec *pHit, cVec *pNormal, AK_HIT_INFO **ppInfo) {
    cVec from;
    cVec to;
    cVec dir;
    cVec move = *obj.m_pPos - obj.m_PosOld;
    dir.x = move.x;
    dir.y = 0.0f;
    dir.z = move.z;
    f32 length = sqrtf(dir.magnitudeSq());
    dir = dir.normalize();
    if (length >= 1.5f) {
        /* in steps, so that it keeps to the ground on its way */
        f32 y = obj.m_PosOld.y + 1.0f;
        f32 dist = 1.5f;
        do {
            from = obj.m_PosOld + dir * dist;
            from.y = y;
            to = from;
            to.y -= height;
            cVec hit;
            if (g_CollScr.checkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_FLOOR, AK_HIT_INFO::FLAG_WATER, 0, 0, 0, 0, 0, 0, true)) {
                y = hit.y + 1.0f;
            }
            dist += 1.5f;
        } while (!(dist >= length));
        to = *obj.m_pPos;
        from = to;
        from.y = y;
        to.y -= height;
    } else {
        to = *obj.m_pPos;
        from = to;
        from.y += 1.0f;
        to.y -= height;
    }
    return ChkLine(from, to, pHit, pNormal, AK_HIT_INFO::KIND_FLOOR, AK_HIT_INFO::FLAG_WATER, ppInfo, ppInfo ? 1 : 0, 0, 0, 0, 0, true) != 0;
}
