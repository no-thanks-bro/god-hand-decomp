/* 97.4%, one instruction: the result of Turn_dest is copied into a register of its own (`mov.s $f1, $f0`) before the test for below zero, here it stays in $f0.
   Tried: absF, `?:`, inline functions by value and by reference, a second variable, one variable for all (17 forms). The same open form as in cEm00 0x216760. */
void cEm63::R1_move_00() {
    cPlBase *pPl = Getplayer();
    cEm00 *pEm = m_pParent;
    m_Flag |= FLAG_TURN;
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[4] + (u32)m_pData, m_pData[5] + (u32)m_pData, 5, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (!moveMotion(this)) {
            break;
        }
        if (pPl->m_Hp <= 0) {
            break;
        }
        if (m_ShootWait > 0.0f) {
            break;
        }
        if (pEm && pEm->m_Hp > 0) {
            int isShoot = 0;
            if (pEm->m_TgtDistSq > 36.0f) {
                isShoot = 1;
            }
            if (pEm->m_PlayerAngAbs > PI / 6.0f) {
                isShoot = 1;
            }
            if (CoreSave.getGameLevel() >= 3 && pEm->m_Hp <= pEm->m_HpMax / 2) {
                isShoot = 1;
            }
            if (CoreSave.getGameLevel() >= 5) {
                isShoot = 1;
            }
            if (isShoot) {
                cParts *pParts = getParts(0);
                if (pParts) {
                    cVec dir;
                    dir.x = 0.0f;
                    dir.y = 0.0f;
                    dir.z = 1.0f;
                    dir *= pParts->m_Mtx;
                    dir -= *pParts->m_pPos;
                    f32 ang = capVu0Atan2(dir.x, dir.z);
                    f32 turn = Turn_dest(*pParts->m_pPos, ang, *Getplayer()->m_pPos, PI);
                    f32 absAng;
                    if (turn < 0.0f) {
                        absAng = -turn;
                    } else {
                        absAng = turn;
                    }
                    if (absAng < PI / 6.0f) {
                        if ((pEm->m_TgtDistSq > 100.0f && (irand() & 1) && CoreSave.getGameLevel() < 3) || CoreSave.getGameLevel() == 1) {
                            setRno(0, 2, 0, 0);
                        } else {
                            setRno(0, 1, 0, 0);
                            m_ShootWait = 450.0f;
                        }
                    }
                }
            }
        }
        break;
    }
}
