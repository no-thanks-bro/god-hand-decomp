/* func_00291010__9cEmManageG4cVecfffP4cObjii: 505 instructions, MATCH as soon as the copy constructor of cVec holds its block itself instead of calling vu0CopyVector() (include/vec.h);
   with the present header 97.6%: only the address of the temporary vector (sp + 0x70) is moved out of the first loop.
   Why: with -g the compiler counts the block notes of an inline function as distance. The address lives over two nested inline functions (5), 70 * 5 >= 281 instructions, so it moves;
   with one inline function less it is 3. tools/loops.py shows it (r209, life 5). Needs #include "fpu.h". */
cObj *cEmManage::func_00291010(cVec pos, f32 ang, f32 range, f32 angRange, cObj *pSelf, int type, int a) {
    cObj *pNear = 0;
    f32 diff;
    f32 dist;
    f32 farthest = 1.0e16f;
    cVec from;
    cVec to;
    cVec dir;
    from = pos;
    from.y += 1.0f;
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm == 0) continue;
        if (pEm == pSelf) continue;
        if (!isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM)) continue;
        if (isIdFrom(pEm->m_Id, OBJ_ID_EM + 0x80)) continue;
        if (pEm->m_LockOff) continue;
        if (pEm->m_Hp <= 0) {
            if (a & 1) continue;
            if (pEm->isDeadHit() == 0) continue;
        }
        f32 height;
        if (type == 2) {
            height = pos.y - pEm->getLockOnPos()->y;
            height = absF(height);
            if (height > 3.5f) continue;
            if (height > 1.0f) {
                dir = *pEm->getLockOnPos() - pos;
                diff = -capVu0Atan2(dir.y, fpuSqrt(dir.x * dir.x + dir.z * dir.z));
                diff = absF(diff);
                if (diff > 3.1415927f  / 12) continue;
            }
        } else if (pEm->isDamage() == 0) {
            height = pos.y - pEm->getLockOnPos()->y;
            height = absF(height);
            if (height > 1.5f) continue;
        }
        f32 size = 0.0f;
        switch (pEm->field_0x564) {
        case 0x260:
        case 0x264:
        case 0x265:
            size = 4.0f;
            break;
        case 0x26A:
            size = 8.0f;
            break;
        }
        dist = capVu0MagnitudeSqXZ(pos, *pEm->getLockOnPos());
        if (dist > (range + size) * (range + size)) continue;
        if (type == 3 || type == 4) {
            if (dist > farthest) continue;
        } else {
            diff = Turn_dest(pos, ang, *pEm->getLockOnPos(), 3.1415927f );
            diff = absF(diff);
            if (diff > angRange) continue;
        }
        if (type == 4 && pEm->getLockOnPos()->x > 0.0f) continue;
        switch (pEm->field_0x564) {
        case 0x260:
        case 0x264:
        case 0x265:
        case 0x26A:
            break;
        default:
            if (type == 0 || type == 2) {
                to = *pEm->getLockOnPos();
                to.y += 1.0f;
                if (ChkLine(from, to, 0, 0, 7, 0x13C, 0, 0, 0, 0, 0, 0, true)) continue;
            }
            break;
        }
        pNear = pEm;
        angRange = diff;
    }
    cObjBase **p = objbaseArray.begin();
    cObjBase **pEnd = objbaseArray.end();
    while (p != pEnd) {
        cObjBase **pp = p++;
        cOmBase *pOm = (cOmBase *)*pp;
        if (pOm->m_ModelFlag & 0x8000) continue;
        if (pOm->m_ModelFlag & 0x80000000) continue;
        if (!isIdInRange(pOm->m_Id, OBJ_ID_OM, 0x500)) continue;
        if (!pOm->canTarget()) continue;
        if (pOm == pSelf) continue;
        if (bitTest(pOm->m_OmStat, 2)) continue;
        if (!bitTest(pOm->m_OmFlag, 12)) continue;
        cVec tgt(*pOm->getLockOnPos());
        dist = capVu0MagnitudeSqXZ(pos, tgt);
        if (type == 3) {
            if (dist > farthest) continue;
        } else if (bitTest(pOm->m_OmFlag, 10) == 1) {
            if (dist > (range * 2.0f) * (range * 2.0f)) continue;
            dist = pos.y - tgt.y;
            dist = absF(dist);
            if (dist > 1.5f) continue;
            diff = Turn_dest(pos, ang, tgt, 3.1415927f );
            diff = absF(diff);
            if (diff > angRange * 1.25f) continue;
        } else {
            if (dist > range * range) continue;
            dist = pos.y - tgt.y;
            dist = absF(dist);
            if (dist > 1.0f) continue;
            diff = Turn_dest(pos, ang, tgt, 3.1415927f );
            diff = absF(diff);
            if (diff > angRange) continue;
        }
        if (type == 0 || type == 2) {
            if (!bitTest(pOm->m_OmFlag, 7)) {
                to.x = tgt.x;
                to.y = tgt.y + 1.0f;
                to.z = tgt.z;
                if (ChkLine(from, to, 0, 0, 7, 0x13C, 0, 0, 0, 0, 0, 0, true)) continue;
            }
        }
        pNear = pOm;
        angRange = diff;
    }
    return pNear;
}
