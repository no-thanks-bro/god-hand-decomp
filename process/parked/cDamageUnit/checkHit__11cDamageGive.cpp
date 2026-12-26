/* 93.51%, only registers differ. Stuck at the allocator: the address of `vec` (moved out of the loop) gets $s7, needs $s5; i gets $s5, needs $s6;
   the upper half of g_DmgManage gets $s6, needs $s7.
   tools/lreg.py: `vec` has 5 references (one use, 67.6), i 14 (135.5), g_DmgManage 8 (81.6). With a second use of the address of `vec` in the inner loop
   it would have 8 references over 148 instructions = 162, which is the order of the game. That second use leaves no instruction of its own behind.
   Excluded: another form of the loop over `hit`, the test for zero as an inline function, the difference of the places in a variable of its own,
   an inline function for m_HitPos, `vec` through a reference, the two tests of m_pObj and m_pSkipObj joined.
   Next: what takes the address of `vec` a second time (another inline function with a `const cVec &`); then tools/permute.py.
   The two numbers of frames stand in the file in front of the first function: */
/* frames for which everything stands still */
static int s_HitStopGive = 0; /* the player has hit something */
static int s_HitStopTake = 0; /* the player was hit */


void cDamageGive::checkHit() {
    enum {
        HIT_MAX = 20
    };
    if (m_pObj && m_pObj->isSuspend() == true) {
        return;
    }
    cCollisionUnit *hit[HIT_MAX];
    memset(hit, 0, sizeof(hit));
    for (cDamageColl *p = m_pColl; p; p = p->m_pNext) {
        p->getHit(hit, HIT_MAX);
        for (int i = 0; i < HIT_MAX; i++) {
            cCollisionUnit *pHit = hit[i];
            if (!pHit) {
                break;
            }
            cDamageTake *pTake = (cDamageTake *)pHit->m_UserData.get(cCollisionUserData::KEY_DAMAGE);
            cGameObj *pObj = pTake->m_pObj;
            if (pObj) {
                if (pObj->m_MutekiTime > 0.0f) {
                    continue;
                }
                if (pObj == m_pObj) {
                    continue;
                }
                if (pObj == m_pSkipObj) {
                    continue;
                }
                if (pObj->isSuspend() == true) {
                    continue;
                }
                if (!bitTest(pTake->m_Flag, FLAG_THROUGH_WALL) && !bitTest(m_Flag, FLAG_THROUGH_WALL) && m_pObj) {
                    cVec from = *m_pObj->getHitCheckPos();
                    cVec to = *pObj->getHitCheckPos();
                    from.y += 1.0f;
                    to.y += 1.0f;
                    if (ChkLine(from, to, 0, 0, 7, 0x34, 0, 0, 0, 0, 0, 0, true)) {
                        continue;
                    }
                }
            }
            bitOn(pTake->m_TakeFlag, 0);
            bitOn(pTake->m_TakeFlag, 1);
            pTake->setNo46(field_0x46);
            pTake->setHandOn(field_0x40, field_0x44);
            cVec vec = m_HitVec;
            if (vec.x == 0.0f && vec.y == 0.0f && vec.z == 0.0f) {
                if (pObj) {
                    vec = *pObj->m_pPos - p->m_Pos;
                }
                vec.y = 0.0f;
            }
            pTake->setHitVec(vec);
            pTake->m_HitPos = p->m_pUnit->m_pShape->getCenter();
            pTake->m_Damage = m_Damage;
            pTake->m_pHitObj = m_pObj;
            m_pHitObj = pTake->m_pObj;
            if (Getplayer() == m_pObj) {
                g_DmgManage.setHitStop(s_HitStopGive);
            }
            if (Getplayer() == pObj) {
                g_DmgManage.setHitStop(s_HitStopTake);
            }
        }
    }
}
