/* 99.09%, 438 of 438 instructions, 4 registers: in the test of FLAG_FLIP_S the result gets $a0, needs $v0 (the constant 0x10000000 in $a0 lives on in the game),
   and so `last` is loaded into $a0 for $a1. Excluded: other forms of both tests, of rate, last and alpha, types of r, g, b, a (u8 from int is right), permute.py 5 minutes.
   Next idea: something behind the tests that uses the same constant and is gone later. */
int esp36::setup(tagEFF_PARAM *pParam) {
    m_StripFlag |= STRIP_SECOND_ROW | STRIP_COLORS;
    ESP_COLOR color = m_Color * 128.0f;
    color.clamp(0.0f, 255.0f);
    u8 r = (int)color.r;
    u8 g = (int)color.g;
    u8 b = (int)color.b;
    u8 a = (int)color.a;
    m_IsToObj = m_pEst->m_ParamI[0];
    m_PartsNo = m_pEst->m_ParamI[1];
    if (m_IsToObj) {
        if (!m_pObj || !m_pObj->getParts(m_PartsNo)) {
            return 0;
        }
        if (m_ParamFlag & tagEFF_PARAM::FLAG_LINKED_PARTS && m_pObj->getParts(m_PartsNo)->m_pLinked) {
            cParts *pLinked = m_pObj->getParts(m_PartsNo)->m_pLinked;
            m_PartsNo = pLinked - m_pObj->getParts(0);
        }
    }
    m_PointNum = m_pEst->m_ParamB[1];
    if (m_PointNum > POINT_NUM_MAX || m_PointNum == 0) {
        m_PointNum = POINT_NUM_DEFAULT;
    }
    if (!espStrip::createBuffer(pParam, m_PointNum)) {
        return 0;
    }
    m_Offset.x = m_pEst->m_ParamF[0] * 0.01f;
    m_Offset.y = m_pEst->m_ParamF[1] * 0.01f;
    m_Offset.z = m_pEst->m_ParamF[2] * 0.01f;
    m_FollowRate = 1.0f - m_pEst->m_ParamF[3];
    cVec pos = getWorldTranslation();
    cVec pos2 = getOffsetTranslation(this, m_Offset);
    f32 rate = 1.0f / m_PointNum;
    int last = m_PointNum - 1;
    for (int i = 0; i < m_PointNum; i++) {
        m_pPoint[i] = pos;
        m_pPoint2[i] = pos2;
        m_pColorPacket[0]->regs.rgbaq.data = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, PACKET_Q_ONE);
        m_pColorPacket[0]->regs.rgbaq.addr = SCE_GS_RGBAQ;
        m_pColorPacket[1]->regs.rgbaq.data = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, PACKET_Q_ONE);
        m_pColorPacket[1]->regs.rgbaq.addr = SCE_GS_RGBAQ;
        f32 s = 1.0f;
        if (m_Flag & FLAG_FLIP_S) {
            s = -1.0f;
        }
        f32 t = 1.0f;
        if (!(m_Flag & FLAG_FLIP_T)) {
            t = -1.0f;
        }
        f32 alpha = a * (rate * (last - i));
        m_pColorPacket[0]->points.point[i].side[0].st.s = 0.0f;
        m_pColorPacket[0]->points.point[i].side[0].st.t = t * i / (m_PointNum - 1) * m_RepeatT;
        m_pColorPacket[0]->points.point[i].side[0].st.addr = SCE_GS_ST;
        m_pColorPacket[0]->points.point[i].side[1].st.s = s;
        m_pColorPacket[0]->points.point[i].side[1].st.t = m_pColorPacket[0]->points.point[i].side[0].st.t;
        m_pColorPacket[0]->points.point[i].side[1].st.addr = SCE_GS_ST;
        m_pColorPacket[1]->points.point[i].side[0].st.s = 0.0f;
        m_pColorPacket[1]->points.point[i].side[0].st.t = m_pColorPacket[0]->points.point[i].side[0].st.t;
        m_pColorPacket[1]->points.point[i].side[0].st.addr = SCE_GS_ST;
        m_pColorPacket[1]->points.point[i].side[1].st.s = s;
        m_pColorPacket[1]->points.point[i].side[1].st.t = m_pColorPacket[0]->points.point[i].side[0].st.t;
        m_pColorPacket[1]->points.point[i].side[1].st.addr = SCE_GS_ST;
        m_pColorPacket[0]->points.point[i].side[0].rgbaq.data = SCE_GS_SET_RGBAQ(r, g, b, alpha, PACKET_Q_ONE);
        m_pColorPacket[0]->points.point[i].side[0].rgbaq.addr = SCE_GS_RGBAQ;
        m_pColorPacket[0]->points.point[i].side[1].rgbaq.data = m_pColorPacket[0]->points.point[i].side[0].rgbaq.data;
        m_pColorPacket[0]->points.point[i].side[1].rgbaq.addr = SCE_GS_RGBAQ;
        m_pColorPacket[1]->points.point[i].side[0].rgbaq.data = SCE_GS_SET_RGBAQ(r, g, b, alpha, PACKET_Q_ONE);
        m_pColorPacket[1]->points.point[i].side[0].rgbaq.addr = SCE_GS_RGBAQ;
        m_pColorPacket[1]->points.point[i].side[1].rgbaq.data = m_pColorPacket[1]->points.point[i].side[0].rgbaq.data;
        m_pColorPacket[1]->points.point[i].side[1].rgbaq.addr = SCE_GS_RGBAQ;
    }
    cMatrix mtx;
    MtxCopy(mtx, getWorldMatrix());
    cVec zero;
    MtxSetTrans(mtx, zero);
    m_DivNum = (u8)m_pEst->m_ParamB[0] + 1;
    if (m_IsToObj && !m_pObj) {
        return 0;
    }
    return 1;
}
