/* 96.5%, waits for include/cOmbe.h (class cOmbe : cOmBase, `void SetSpeed(cGameObj *, const cVec &, OMBE_TYPE)`). Left: the order of the three loads of the copied vector
   against the address of CoreSave behind normalize(), 16 places, in both arms alike. */
void cEm63::shoot(int type, int no) {
    cOmbe *pObj = (cOmbe *)CreateObj(OBJ_ID_OMBE, OBJ_ID_NONE);
    if (pObj) {
        cVec pos;
        cVec speed;
        cVec dir;
        cVec target;
        target = *Getplayer()->m_pPos;
        target.y += 1.3f;
        speed.x = 0.0f;
        speed.y = 0.0f;
        OMBE_TYPE kind;
        switch (type) {
        case 0:
        default:
            pos.x = 0.0f;
            pos.y = 1.3f;
            pos.z = 0.3f;
            pos *= m_Mtx;
            if (m_pWeapon) {
                cParts *pParts = m_pWeapon->getParts(0);
                if (pParts) {
                    pos.x = 0.0f;
                    pos.y = 0.0f;
                    pos.z = 0.8f;
                    pos *= pParts->m_Mtx;
                }
            }
            dir = target - pos;
            speed = dir.normalize();
            speed *= CoreSave.getGameLevel() == 5 ? 1.3f : 1.0f;
            kind = (OMBE_TYPE)15;
            break;
        case 1:
            pos.x = 0.0f;
            pos.y = 1.3f;
            pos.z = 0.3f;
            pos *= m_Mtx;
            if (m_pWeapon) {
                cParts *pParts = m_pWeapon->getParts(0);
                if (pParts) {
                    pos.x = 0.0f;
                    pos.y = 0.0f;
                    pos.z = 0.8f;
                    pos *= pParts->m_Mtx;
                }
            }
            target.x += fRand1_1();
            target.y += fRand1_1();
            target.z += fRand1_1();
            dir = target - pos;
            speed = dir.normalize();
            speed *= CoreSave.getGameLevel() == 5 ? 0.8f : 0.6f;
            kind = (OMBE_TYPE)14;
            break;
        }
        pObj->Initialize();
        *pObj->m_pPos = pos;
        pObj->m_PosOld = *pObj->m_pPos;
        pObj->m_Rot.set(0.0f, 0.0f, 0.0f);
        pObj->SetSpeed(this, speed, kind);
    }
}
