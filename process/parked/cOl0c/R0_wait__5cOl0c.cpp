/* 70.5%, 301 of 309 instructions. The same function stands in cOl1c, cOl30 and cOm57 (only the constants of the class differ).
   All of it is there except the quaternion product: the game loads y, z, w of the inverse again from memory (through a register that
   holds its address) and x not; it stores the product by single numbers to rot (0x30) first and then to a temporary (0x40).
   Tried: inverse by *=, by set(), by single statements; product by a named result or a constructor; copy constructor and operator=
   by members (they give the eight single stores, but 0x40 before 0x30 and no second load); with and without the test for the same object.
   Next idea: helpers with parameters by reference, a product that writes into *this and returns a copy, Inverse() that returns a value.
   Needs in the file, behind the table: static u8 s_IsReset = 0;   (0x3bda00: hang the cloth up anew)
   Needs in the class Quaternion: */
/*
    ( GUESS: the names of the next two; the game only shows their code )
    void Inverse() {
        f32 rate = 1.0f / (x * x + y * y + z * z + w * w);
        x = -x * rate;
        y = -y * rate;
        z = -z * rate;
        w = w * rate;
    }
    Quaternion operator*(const Quaternion &o) const {
        Quaternion r;
        r.x = y * o.z - z * o.y + x * o.w + w * o.x;
        r.y = z * o.x - x * o.z + y * o.w + w * o.y;
        r.z = x * o.y - y * o.x + z * o.w + w * o.z;
        r.w = w * o.w - x * o.x - y * o.y - z * o.z;
        return r;
    }
*/
void cOl0c::R0_wait() {
    calcNullPart();
    for (int x = 0; x < GRID_X; x++) {
        if (x % STEP_X == 0) {
            cParts *parts = getParts(ColumnParts[x / STEP_X]);
            parts->calcLocalMtx();
            parts->calcWorldMtx(m_ModelFlag);
            m_Cloth.getPoint(x, 0).m_Pos = parts->getWorldTranslation();
        }
    }
    m_Cloth.move(1.0f / 30.0f);
    if (s_IsReset) {
        s_IsReset = 0;
        SetInitialPosition(*m_pPos, m_Rot);
    }

    /* each joint points to the next one of its column */
    for (int x = 0; x < GRID_X; x++) {
        for (int y = 0; y < GRID_Y; y++) {
            if (x % STEP_X == 0 && y % STEP_Y == 0) {
                cParts *parts = getParts(ColumnParts[x / STEP_X] + y / STEP_Y);
                cVec dir = m_Cloth.getPoint(x, y + STEP_Y).m_Pos - m_Cloth.getPoint(x, y).m_Pos;
                Quaternion parentRot;
                parentRot.SetRotationMatrix(parts->m_pParentParts->m_Mtx);
                Quaternion rot;
                rot.SetVectorRotation(cVec(0.0f, -1.0f, 0.0f), dir.normalize());
                parentRot.Inverse();
                rot = parentRot * rot;
                MtxInitTransVec(parts->m_LocalMtx, *parts->m_pLocalPos);
                MtxMulRotQuaternion(parts->m_LocalMtx, parts->m_LocalMtx, rot);
                parts->calcWorldMtx(m_ModelFlag);
            }
        }
    }
    for (int x = 0; x < GRID_X; x++) {
        if (x % STEP_X == 0) {
            cParts *parts = getParts(ColumnParts[x / STEP_X] + (GRID_Y - 1) / STEP_Y);
            MtxInitTransVec(parts->m_LocalMtx, *parts->m_pLocalPos);
            parts->calcWorldMtx(m_ModelFlag);
        }
    }
}

