/* 91%, waits for include/cOmbe.h too. Stuck: our zero of dir.set / m_Rot is kept in $f20 over the calls (one register more to save), in the game each is `sw $zero`. Next idea: the form of the zeros (dir, m_Rot) one by one; the same end matches in cEm63::shoot. */
void cEm6b::shoot(int type, int no) {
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
        cParts *pParts = getParts(0);
        if (pParts) {
            cMatrix mtx;
            dir = target - *pParts->m_pPos;
            MtxInitRotY(mtx, capVu0Atan2(dir.x, dir.z));
            dir.set(no ? -0.4f : 0.4f, 0.0f, 0.0f);
            dir *= mtx;
            target += dir;
        }
        pos.x = 0.0f;
        pos.y = 1.3f;
        pos.z = 0.3f;
        pos *= m_Mtx;
        if (no) {
            pParts = getParts(5);
        } else {
            pParts = getParts(4);
        }
        if (pParts) {
            pos = *pParts->m_pPos;
        }
        dir = target - pos;
        speed = dir.normalize();
        speed *= CoreSave.getGameLevel() == 5 ? 1.7f : 1.5f;
        pObj->Initialize();
        *pObj->m_pPos = pos;
        pObj->m_PosOld = *pObj->m_pPos;
        pObj->m_Rot.set(0.0f, 0.0f, 0.0f);
        pObj->SetSpeed(this, speed, (OMBE_TYPE)30);
    }
}
