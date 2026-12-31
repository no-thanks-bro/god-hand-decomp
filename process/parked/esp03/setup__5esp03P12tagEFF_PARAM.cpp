/* 99.02%, 816 instructions of 816; only 11 rows at the top are left, all other rows are right. Include: capVu0.h, cHeap.h, memory.h.
   Left: m_ParamB[0], [1], [2] at the top are read into $v1, $v0, $v1, ours $v0, $v1, $v0: the row changes registers each time, so one more scratch value stood in front that is gone at the end.
      A second store there that stays (`m_RadiusX` again, `m_SideNum = m_ParamB[0]`) turns all three (99.4 to 99.6%, two instructions too many). Excluded: other types of the members, locals, another order, `++`, `?:`, `if`,
      a member set twice to the same constant, the counts worked out from the members in place of the constants.
   With -mvu0-use-vf0-vf15 (31 December 2026) the same 11 rows are left, and the FAKE `int half = div / 2;` behind the loop over k is not needed any more: it only made up for the wrong threshold of the loop pass. Taken out.
   Read from the dumps (31 December 2026): local-alloc deals the three values out by priority and avoids the register of a direct neighbour. [0] and [1] have equal priority (4 uses, 3 instructions each), so [0]
      comes first and gets $v0. The game needs [1] first: one more use of it (a copy that combine leaves and the allocator joins) or a longer life of [0]. A store of a member to itself gives nothing here.
      Next, not run: `field_0x328 = m_ParamB[1] != 0` through an inline function with bool or int, an int local, `if` with a local, and [0] + 1 through a local.
   Found: 2. `k < div`: its test on entry keeps the address of the cVec ($s1) in front of the loop over k.
      3. `(j & 1) * 0.5f` written out in each of the four angles, no local. 
   Also excluded, compiled 31 December 2026 (all the same 11 rows): 60 forms of the line of field_0x328 (inline functions with bool, int, s8, ?:, locals), 8 of [0] + 1, 3 of [2]; the heap as a reference or pointer;
      8 forms of the size and of the counts; loads into locals in every possible order (252 versions). "Another order" does change the registers: m_RadiusX, [0], m_RadiusY, [1], [2] gives 99.63%, but the store of m_RadiusY is
      behind [0] then. The three are dealt out by turns ($v0, $v1, $v0): the game has the first one in $v1, so one instruction more stood between the constants and [0], or inside of `lb; addiu; sw`, in the first schedule. */
int esp03::setup(tagEFF_PARAM *pParam) {
    m_RadiusX = m_pEst->m_ParamF[0];
    m_RadiusY = m_pEst->m_ParamF[1];
    m_RingPointNum = m_pEst->m_ParamB[0] + 1;
    field_0x328 = m_pEst->m_ParamB[1] != 0;
    m_ArmNo = m_pEst->m_ParamB[2];
    m_TubeNum = TUBE_NUM;
    m_BallNum = BALL_NUM;
    m_RingPointNum = TUBE_POINT_NUM;
    m_TriangleNum = SIDE_NUM * 2;
    m_SideNum = SIDE_NUM;
    u32 quadNum = BALL_DIV_NUM * BALL_DIV_NUM;
    m_BallPointNum = quadNum * 4;
    m_BallQuadNum = quadNum;
    m_BallTriangleNum = quadNum * 2;
    m_BallVertexNum = m_BallQuadNum * m_BallNum * 6;
    m_TubeVertexNum = m_SideNum * m_TubeNum * 6;
    u32 size = (m_TubeVertexNum + m_BallVertexNum) * sizeof(ESP_STRIP_PACKET::VERTEX) + 0xF0;
    m_pArmPacket[0] = (ESP_STRIP_PACKET *)_MemoryAlloc(size, 16, EspHeap);
    if (!m_pArmPacket[0]) {
        return 0;
    }
    m_pArmPacket[1] = (ESP_STRIP_PACKET *)_MemoryAlloc(size, 16, EspHeap);
    if (!m_pArmPacket[1]) {
        return 0;
    }
    m_pPoint = (cVec *)_MemoryAlloc(m_RingPointNum * m_TubeNum * sizeof(cVec), 16, EspHeap);
    if (!m_pPoint) {
        return 0;
    }
    m_pShape = (cVec *)_MemoryAlloc((m_RingPointNum * 2 + m_BallNum) * sizeof(cVec), 16, EspHeap);
    if (!m_pShape) {
        return 0;
    }
    m_RadiusX = m_RadiusY = 0.1f;
    m_pShape[0].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[1].set(-m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[2].set(0.0f, m_RadiusY, 0.0f, 1.0f);
    m_pShape[3].set(m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[4].set(m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[5].set(m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[6].set(0.0f, -m_RadiusY, 0.0f, 1.0f);
    m_pShape[7].set(-m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[8].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[9].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[10].set(-m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[11].set(0.0f, m_RadiusY, 0.0f, 1.0f);
    m_pShape[12].set(m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[13].set(m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[14].set(m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[15].set(0.0f, -m_RadiusY, 0.0f, 1.0f);
    m_pShape[16].set(-m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[17].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[18].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[19].set(-m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[20].set(0.0f, m_RadiusY, 0.0f, 1.0f);
    m_pShape[21].set(m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[22].set(m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[23].set(m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[24].set(0.0f, -m_RadiusY, 0.0f, 1.0f);
    m_pShape[25].set(-m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[26].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_RadiusX = m_RadiusY = 0.075f;
    m_pShape[27].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[28].set(-m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[29].set(0.0f, m_RadiusY, 0.0f, 1.0f);
    m_pShape[30].set(m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[31].set(m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[32].set(m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[33].set(0.0f, -m_RadiusY, 0.0f, 1.0f);
    m_pShape[34].set(-m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[35].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[JOINT_NO].set(0.0f, 0.0f, 0.0f, 1.0f);
    m_pShape[JOINT_NO + 1].set(0.0f, 0.0f, 0.0f, 1.0f);
    m_pShape[JOINT_NO + 2].set(0.0f, 0.0f, 0.0f, 1.0f);
    m_pBallShape = (cVec *)_MemoryAlloc(m_BallPointNum * (BALL_NUM * sizeof(cVec)), 16, EspHeap);
    if (!m_pBallShape) {
        return 0;
    }
    m_pPoint2 = (cVec *)_MemoryAlloc(m_BallVertexNum * sizeof(cVec), 16, EspHeap);
    if (!m_pPoint2) {
        return 0;
    }
    f32 radius[BALL_NUM] = {0.115f, 0.1f, 0.075f};
    int div = BALL_DIV_NUM;
    int no = 0;
    for (u32 i = 0; i < BALL_NUM; i++) {
        for (int j = -div / 2 + 1; j < div / 2 + 1; j++) {
            f32 y0;
            f32 ang0 = (j - 1) * PI / div;
            y0 = capVu0Sin(Adjust_theta(ang0)) * radius[i];
            f32 ang1 = j * PI / div;
            f32 y1 = capVu0Sin(Adjust_theta(ang1)) * radius[i];
            f32 radius0 = capVu0Cos(Adjust_theta(ang0)) * radius[i];
            f32 radius1 = capVu0Cos(Adjust_theta(ang1)) * radius[i];
            for (int k = 0; k < div; k++) {
                f32 angle0 = (k + 0.0f + (j & 1) * 0.5f) / div * (PI * 2.0f) - PI;
                f32 sin0 = capVu0Sin(Adjust_theta(angle0));
                f32 cos0 = capVu0Cos(Adjust_theta(angle0));
                f32 angle1 = (k + 0.5f + (j & 1) * 0.5f) / div * (PI * 2.0f) - PI;
                f32 sin1 = capVu0Sin(Adjust_theta(angle1));
                f32 cos1 = capVu0Cos(Adjust_theta(angle1));
                f32 angle2 = (k + 1.0f + (j & 1) * 0.5f) / div * (PI * 2.0f) - PI;
                f32 sin2 = capVu0Sin(Adjust_theta(angle2));
                f32 cos2 = capVu0Cos(Adjust_theta(angle2));
                f32 angle3 = (k + 1.5f + (j & 1) * 0.5f) / div * (PI * 2.0f) - PI;
                f32 sin3 = capVu0Sin(Adjust_theta(angle3));
                f32 cos3 = capVu0Cos(Adjust_theta(angle3));
                m_pBallShape[no++] = cVec(sin0 * radius1, y1, cos0 * radius1);
                m_pBallShape[no++] = cVec(sin1 * radius0, y0, cos1 * radius0);
                m_pBallShape[no++] = cVec(sin2 * radius1, y1, cos2 * radius1);
                m_pBallShape[no++] = cVec(sin3 * radius0, y0, cos3 * radius0);
            }
        }
    }
    return 1;
}
