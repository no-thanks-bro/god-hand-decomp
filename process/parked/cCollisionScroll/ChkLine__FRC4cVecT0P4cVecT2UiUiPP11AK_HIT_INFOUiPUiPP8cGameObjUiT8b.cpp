/* 85.89%, ours 239, original 241.
   Stuck: `step > 1.0f`: the game loads 1.0f behind the division and keeps bc1f and b; ours loads it in front, bc1tl. So a border of blocks stands between the
   division and the test. An empty do { } while (0) there gives 87.97%; other orders and forms of the tests give nothing.
   Next: a function or macro for the limits that takes the place of the empty loop; then s1 / s2 for from and dir. */
int ChkLine(const cVec &from, const cVec &to, cVec *pHit, cVec *pNormal, u32 mask, u32 noMask, AK_HIT_INFO **ppInfo, u32 infoMax, u32 *pInfoNum,
            cGameObj **ppObj, u32 objMax, u32 *pObjNum, bool isFirst) {
    if (isFirst) {
        f32 length = capVu0Length(to - from);
        cVec pos[2];
        cVec dir = (to - from).normalize();
        if (length == 0.0f) {
            return 0;
        }
        /* piece by piece, so that few cells have to be searched */
        f32 step = 8.0f / length;
        if (step > 1.0f) {
            step = 1.0f;
        } else if (step <= 0.0f) {
            return 0;
        }
        f32 start = 0.0f;
        f32 end = step;
        while (1) {
            pos[0] = from + dir * (length * start);
            pos[1] = from + dir * (length * end);
            if (g_CollScr.checkLine(pos[0], pos[1], pHit, pNormal, mask, noMask, ppInfo, infoMax, pInfoNum, ppObj, objMax, pObjNum, isFirst)) {
                return 1;
            }
            if (end >= 1.0f) {
                return 0;
            }
            start += step;
            start -= step / 100.0f;
            end = start + step;
            if (end > 1.0f) {
                end = 1.0f;
            }
        }
    }
    return g_CollScr.checkLine(from, to, pHit, pNormal, mask, noMask, ppInfo, infoMax, pInfoNum, ppObj, objMax, pObjNum, false);
}
