/* 99.4%: only two loads change places in case 3: the game copies dir (goal - *m_pPos) x, y, z, ours y, x, z, with `speed *= rate` between the two.
   Excluded: speed before the subtraction, speed * rate written the other way round, a new variable for the step, references for the place, a local for the squared length.
   Next: a helper that moves the object towards a place (case 5 has the same block). */
void cOmWeapon::R1_boomerang() {
    f32 rate = g_EmManage.GetSpeedRate();
    cVec goal;
    cVec dir;
    cVec to;
    cVec from = *m_pPos;
    cVec hit;
    cParts *pRoot = getParts(0);
    switch (m_Rno2) {
    case 0:
        m_Timer = 60.0f;
        m_Timer2 = 1.0f;
        field_0x531 = 2;
        m_Rot.x = 0.0f;
        m_Rot.y = 0.0f;
        m_Rot.z = 0.0f;
        switch (m_Id) {
        case OBJ_ID_OM67:
            SetEffect((eEffDataType)0x63, eEffId_0B, this, 0, 8, (cObj *)-1);
            break;
        case OBJ_ID_OM6C:
        case OBJ_ID_OM70:
            SetEffect(eEffDataType_58, (eEffId)0xA0, this, 0, 8, (cObj *)-1);
            break;
        }
        m_Rno2++;
    case 1:
        if (pRoot) {
            pRoot->m_Rot.y += rate * (PI / 3.0f);
            pRoot->m_Rot.y = Adjust_theta(pRoot->m_Rot.y);
        }
        *m_pPos += m_Speed * rate;
        m_pDamageGive->setKind(DMG_KIND_1);
        m_pDamageGive->setNo46(0x3E);
        switch (m_Id) {
        case OBJ_ID_OM67:
        default:
            m_pDamageGive->m_Damage = 20;
            break;
        case OBJ_ID_OM6C:
        case OBJ_ID_OM70:
            m_pDamageGive->m_Damage = 20;
            break;
        }
        m_pDamageGive->SetDamageCollActive(true);
        m_pDamageGive->SetDamageCollRadius(m_DamageCollNo, 0.5f);
        m_pDamageGive->clearHandOn();
        m_pDamageGive->SetDmgGiveHitVec(m_Speed);
        g_EmManage.func_00292F70(*m_pPos);
        to = *m_pPos;
        if (ChkLine(from, to, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, true)) {
            *m_pPos = hit;
            m_Rno2 = 2;
        }
        m_Timer -= rate;
        if (m_Timer <= 0.0f) {
            m_Rno2 = 2;
        }
        break;
    case 2:
        m_TargetDist = 0.0f;
        if (m_pTarget) {
            m_TargetDist = capVu0MagnitudeXZ(*m_pPos, *m_pTarget->m_pPos);
        }
        m_Timer = 25.0f;
        m_Rno2++;
    case 3:
        if (pRoot) {
            pRoot->m_Rot.y += rate * (PI / 3.0f);
            pRoot->m_Rot.y = Adjust_theta(pRoot->m_Rot.y);
        }
        if (m_pTarget && m_Id == OBJ_ID_OM67) {
            dir = *Getplayer()->m_pPos - *m_pTarget->m_pPos;
            dir.y = 0.0f;
            dir = dir.normalize();
            dir *= m_TargetDist;
            goal = dir + *m_pTarget->m_pPos;
            goal.y = m_pTarget->m_pPos->y + 1.5f;
            f32 speed;
            switch (CoreSave.getGameLevel()) {
            case 1:
            default:
                speed = 0.2f;
                break;
            case 2:
                speed = 0.3f;
                break;
            case 3:
            case 4:
                speed = 0.4f;
                break;
            case 5:
                speed = 0.5f;
                break;
            }
            dir = goal - *m_pPos;
            speed *= rate;
            if (dir.magnitudeSq() > speed * speed) {
                dir = dir.normalize();
                dir *= speed;
                *m_pPos += dir;
            } else {
                *m_pPos = goal;
            }
        }
        m_pDamageGive->setKind(DMG_KIND_1);
        m_pDamageGive->setNo46(0x3E);
        switch (m_Id) {
        case OBJ_ID_OM67:
        default:
            m_pDamageGive->m_Damage = 20;
            break;
        case OBJ_ID_OM6C:
        case OBJ_ID_OM70:
            m_pDamageGive->m_Damage = 20;
            break;
        }
        m_pDamageGive->SetDamageCollActive(true);
        m_pDamageGive->SetDamageCollRadius(m_DamageCollNo, 0.5f);
        m_pDamageGive->setHandOn(0, 0xF0);
        m_pDamageGive->SetDmgGiveHitVec(m_Speed);
        g_EmManage.func_00292F70(*m_pPos);
        m_Timer -= rate;
        if (m_Timer <= 0.0f) {
            m_Rno2++;
        }
        break;
    case 4:
        m_Rno2++;
    case 5:
        if (pRoot) {
            pRoot->m_Rot.y += rate * (PI / 3.0f);
            pRoot->m_Rot.y = Adjust_theta(pRoot->m_Rot.y);
        }
        if (m_pTarget) {
            cVec goal;
            cVec dir;
            goal = *m_pTarget->m_pPos;
            goal.y += 1.5f;
            dir = goal - *m_pPos;
            f32 distSq = dir.magnitudeSq();
            f32 speed = rate * 0.5f;
            if (distSq > speed * speed) {
                dir = dir.normalize();
                dir *= speed;
                *m_pPos += dir;
            } else {
                *m_pPos = goal;
            }
        }
        m_pDamageGive->setKind(DMG_KIND_1);
        m_pDamageGive->setNo46(0x44);
        switch (m_Id) {
        case OBJ_ID_OM67:
        default:
            m_pDamageGive->m_Damage = 20;
            break;
        case OBJ_ID_OM6C:
        case OBJ_ID_OM70:
            m_pDamageGive->m_Damage = 20;
            break;
        }
        m_pDamageGive->SetDamageCollActive(true);
        m_pDamageGive->SetDamageCollRadius(m_DamageCollNo, 0.5f);
        m_pDamageGive->setHandOn(0, 0xF0);
        m_pDamageGive->SetDmgGiveHitVec(m_Speed);
        g_EmManage.func_00292F70(*m_pPos);
        break;
    }
    m_Timer2 -= rate;
    if (m_Timer2 <= 0.0f) {
        m_Timer2 = 4.0f;
        switch (m_Id) {
        case OBJ_ID_OM67:
            Snd.SeCall(SE_BLK_EM, 0x1E, *this, m_pTarget, 0, 0, 0);
            break;
        case OBJ_ID_OM6C:
        case OBJ_ID_OM70:
            Snd.SeCall(SE_BLK_0, 0x82, *this, 0, 0, 0, 0);
            break;
        }
    }
}
