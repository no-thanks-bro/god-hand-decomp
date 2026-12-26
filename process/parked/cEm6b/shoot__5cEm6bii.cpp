/* 99.57%, needs cOmbe.h and dbObj.h. One instruction: the address of mtx for `dir *= mtx` is $s2 (kept from MtxInitRotY), the game makes it anew (addiu $a1, $sp, 0x50).
   Excluded: ternary, one local for the x, dir.set, sceVu0ApplyMatrix written out, a pointer or a local for the angle, mtx outside the block. Next idea: the two uses of the
   matrix are not the same expression for gcse (another helper that makes the matrix from a direction). */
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
            if (no) {
                dir.x = -0.4f;
                dir.y = 0.0f;
                dir.z = 0.0f;
            } else {
                dir.x = 0.4f;
                dir.y = 0.0f;
                dir.z = 0.0f;
            }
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
        if (CoreSave.getGameLevel() == 5) {
            speed *= 1.7f;
        } else {
            speed *= 1.5f;
        }
        pObj->Initialize();
        *pObj->m_pPos = pos;
        pObj->m_PosOld = *pObj->m_pPos;
        pObj->m_Rot.set(0.0f, 0.0f, 0.0f);
        pObj->SetSpeed(this, speed, (OMBE_TYPE)30);
    }
}
