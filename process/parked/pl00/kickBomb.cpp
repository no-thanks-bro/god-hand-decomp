/* main:0x129eb0. 97.4% with this text; the plain one (pBomb = (cOm60 *)*pNow behind the test isId, used everywhere) gives 62% only because one saved register is missing.
   Proven: everything else is right. The game holds the object twice: pBomb ($s0) for ckParent and m_pPos, pObj ($s1) for setThrow; the extra register gives the frame of 0x140.
   With one plain copy the pass gcse puts pObj in place of pBomb again. Here pBomb is set twice, so the copy stays, but the test for NULL costs `movz; beqz` where the game has only `bnez` on isId.
   Excluded: pBomb or pObj outside of the loop, second read of *pNow, a switch, inline tests with bool or int, a reference parameter, isIdInRange && isId in one function; permute.py (5 minutes).
   Excluded too (31 December 2026, new option): six inline functions that give the object or NULL (95 to 97.4, always one test too many), the check of the place as an inline function (53),
   the object read a second time from *pNow, p[-1] or through a reference (62; p[-1] 92, a load where the game has the copy), 80 forms of the test of the number with references.
   Reason: the copy stands in one run of blocks with the first use, so the first cse already joins the two. Next: a second value for pBomb that leaves no code (as moveGodReel: a variable of the whole function that is used again later). */
void pl00::kickBomb() {
    cVec pos;
    cVec speed;
    cObjBase **pEnd = objbaseArray.end();
    for (cObjBase **p = objbaseArray.begin(); p != pEnd;) {
        cObjBase **pNow = p++;
        cObj *pObj = (cObj *)*pNow;
        if (pObj->m_ModelFlag & MODEL_SUSPEND) continue;
        if (pObj->m_ModelFlag & MODEL_RELEASED) continue;
        if (!isIdInRange(pObj->m_Id, OBJ_ID_OM, OBJ_ID_EF)) continue;
        cOm60 *pBomb = NULL;
        if (pObj->isId(OBJ_ID_OM64)) {
            pBomb = (cOm60 *)pObj;
        }
        if (!pBomb) continue;
        if (pBomb->ckParent()) continue;
        cMatrix inv;
        MtxInverse(inv, m_Mtx);
        pos = inv * *pBomb->m_pPos;
        if (pos.x < -0.8f) continue;
        if (pos.x > 0.8f) continue;
        if (pos.z < -0.8f) continue;
        if (pos.z > 2.5f) continue;
        if (pos.y < -0.7f) continue;
        if (pos.y > 2.0f) continue;
        speed.x = 0.0f;
        speed.y = 0.3f;
        speed.z = 0.3f;
        capVu0ApplyMatrixXYZ(speed, m_Mtx, speed);
        ((cOm60 *)pObj)->setThrow(speed, 0.0f);
        Snd.SeCall(SE_BLK_0, 0x119, *this, 0, 0, 0, 0);
    }
}
