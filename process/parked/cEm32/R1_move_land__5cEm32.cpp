/* 93.44%, same operations: in `*m_pPos += speed * 0.1f * m_MotionSpeed` m_pPos gets $a1, needs $v0 (the three vectors $a0, $v1, $v0 for $a1, $a0, $v1).
   Excluded: a local pointer or reference to the place, a const reference to the product, a local rate, getPos(), another step for the difference. Next idea: permute.py;
   an inline function that moves an object towards a place. */
void cEm32::R1_move_land() {
    cEm00 *pSeat = g_EmManage.field_0x58c;
    cVec target;
    cVec speed;
    target = *m_pPos;
    if (pSeat) {
        cVec ofs(-0.04f, 0.08f, 0.0f);
        cParts *pParts = pSeat->getParts(SEAT_PARTS);
        if (pParts) {
            target = pParts->m_Mtx * ofs;
        }
    }
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[13] + (u32)m_pData, m_pData[14] + (u32)m_pData, 5, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (pSeat) {
            speed = target - *m_pPos;
            *m_pPos += speed * 0.1f * m_MotionSpeed;
            m_Rot.y += Turn_dest_dir(m_Rot.y, pSeat->m_Rot.y, m_MotionSpeed * (PI / 32.0f));
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        if (moveMotion(this)) {
            sitDown();
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (pSeat) {
        if (pSeat->m_Rno0 == 1 || capVu0MagnitudeSqXZ(*m_pPos, target) > 1.0f) {
            setRno(0, 5, 0, 0);
        }
    }
}
