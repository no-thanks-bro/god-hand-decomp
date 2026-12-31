/* MATCH (283 instructions) with itof() of process/leads/asm_conv/fpu.h, volatile and with "memory"; without the helper 91.87% at best. Waits for the decision about it: process/leads/asm_itof_esp31.md.
   Includes: memory.h, mtx.h, rnd.h, fpu.h */
int esp31::setup(tagEFF_PARAM *pParam) {
    m_PointNum = m_pEst->m_ParamB[1];
    if (m_PointNum > POINT_NUM_MAX || m_PointNum == 0) {
        m_PointNum = POINT_NUM_DEFAULT;
    }
    if (!espStrip::createBuffer(pParam, m_PointNum)) {
        return 0;
    }
    m_pSpeed = (cVec *)_MemoryAlloc(m_PointNum * sizeof(cVec), 16, EspHeap);
    if (!m_pSpeed) {
        return 0;
    }
    for (int i = 0; i < m_PointNum; i++) {
        m_pSpeed[i].set(0.0f, 0.0f, 0.0f, 1.0f);
    }
    m_SwingAng = fRand1_1(&m_RandSeed) * PI;
    m_MaxLength = m_pEst->m_ParamF[0];
    m_Spring = m_pEst->m_ParamF[1];
    m_SpeedKeep = 1.0f - m_pEst->m_ParamF[2];
    m_Force.x = m_pEst->m_ParamF[3];
    m_Force.y = m_pEst->m_ParamF[4];
    m_Force.z = m_pEst->m_ParamF[5];
    m_SwingEnd = m_pEst->m_ParamB[2] + 2;
    m_SwingSize = itof(m_pEst->m_ParamB[3]) * 0.03f;
    m_SwingSpeed = itof(m_pEst->m_ParamB[4]) * 0.01f;
    m_AngY = (m_pEst->m_ParamB[5] + m_pEst->m_ParamB[7] * fRand1_1(&m_RandSeed)) * PI / 128.0f;
    m_AngZ = (m_pEst->m_ParamB[6] + m_pEst->m_ParamB[8] * fRand1_1(&m_RandSeed)) * PI / 128.0f;
    m_AngY = Adjust_theta(m_AngY);
    m_AngZ = Adjust_theta(m_AngZ);
    cVec pos = getWorldTranslation();
    for (int i = 0; i < m_PointNum; i++) {
        m_pPoint[i] = pos;
        m_pPacket[0]->regs.rgbaq.data = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, PACKET_Q_ONE);
        m_pPacket[0]->regs.rgbaq.addr = SCE_GS_RGBAQ;
        m_pPacket[1]->regs.rgbaq.data = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, PACKET_Q_ONE);
        m_pPacket[1]->regs.rgbaq.addr = SCE_GS_RGBAQ;
        f32 s = 1.0f;
        if (m_Flag & FLAG_FLIP_S) {
            s = -1.0f;
        }
        f32 t = 1.0f;
        if (m_Flag & FLAG_FLIP_T) {
            t = -1.0f;
        }
        m_pPacket[0]->points.point[i].side[0].st.s = 0.0f;
        m_pPacket[0]->points.point[i].side[0].st.t = t * i / (m_PointNum - 1) * m_RepeatT;
        m_pPacket[0]->points.point[i].side[0].st.addr = SCE_GS_ST;
        m_pPacket[0]->points.point[i].side[1].st.s = s;
        m_pPacket[0]->points.point[i].side[1].st.t = t * i / (m_PointNum - 1) * m_RepeatT;
        m_pPacket[0]->points.point[i].side[1].st.addr = SCE_GS_ST;
        m_pPacket[1]->points.point[i].side[0].st.s = 0.0f;
        m_pPacket[1]->points.point[i].side[0].st.t = t * i / (m_PointNum - 1) * m_RepeatT;
        m_pPacket[1]->points.point[i].side[0].st.addr = SCE_GS_ST;
        m_pPacket[1]->points.point[i].side[1].st.s = s;
        m_pPacket[1]->points.point[i].side[1].st.t = t * i / (m_PointNum - 1) * m_RepeatT;
        m_pPacket[1]->points.point[i].side[1].st.addr = SCE_GS_ST;
    }
    cMatrix mtx;
    MtxCopy(mtx, getWorldMatrix());
    cVec zero;
    MtxSetTrans(mtx, zero);
    return 1;
}
