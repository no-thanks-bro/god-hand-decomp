/* cCockMiddleBoss::removeDead(), 189 instructions, 70.9%: only registers and order are left, from the clearing of the bar on.
   Stuck: in the clearing part &m_DamageRate gets $t0, needs $t2; &m_Rate $t3, needs $t5; &m_pFaceTex $t1, needs $t4; &m_BarFlag $t2, needs $t0; j $t5, needs $t7.
   Proven: the two arms with `continue`, getId() twice (an `int` one: slti), the mask test through `const u32 &`, the index `j + 1` beside `next`.
   Excluded: ranges by isIdInRange()/isInRange(), a result without `continue` (one more register or a branch too many), for against while, m_Pos through a pointer.
   Next idea: the inner loop as the inline function that moves the bars up; tools/lreg.py for the pseudo registers of the clearing. */
static inline int emId(cEmBase *p) { return p->m_Id; }
static inline bool maskTest(const u32 &flag, u32 mask) { return (flag & mask) != 0; }
void cCockMiddleBoss::removeDead() {
    for (u16 i = 0; i < m_EmNum; i++) {
        int isDead;
        if (emId(m_pEm[i]) >= 0x200 && emId(m_pEm[i]) < 0x300) {
            if (m_pEm[i]->checkDeadFlag() || maskTest(Sys.m_Flag5e4[0], 0x20000000)) {
                isDead = 1;
            } else {
                continue;
            }
        } else {
            if (bitTest(m_pEm[i]->field_0x5b0, 1) == true || maskTest(Sys.m_Flag5e4[0], 0x20000000)) {
                isDead = 1;
            } else {
                continue;
            }
        }
        if (isDead == 1) {
            m_BarID[i].resetAnim();
            m_pEm[i] = NULL;
            m_Alpha[i] = 1.0f;
            m_DamageRate[i] = 1.0f;
            m_Rate[i] = 1.0f;
            m_DamageWait[i] = 0;
            m_pFaceTex[i] = NULL;
            m_BarFlag[i] = 0;
            u16 j = i;
            while (j < m_EmNum) {
                u8 num = m_EmNum;
                int next = j + 1;
                if (j != num - 1) {
                    m_pEm[j] = m_pEm[j + 1];
                    m_Alpha[j] = m_Alpha[j + 1];
                    m_DamageRate[j] = m_DamageRate[j + 1];
                    m_Rate[j] = m_Rate[j + 1];
                    m_DamageWait[j] = m_DamageWait[j + 1];
                    m_pFaceTex[j] = m_pFaceTex[j + 1];
                    m_BarTex[j] = m_BarTex[j + 1];
                    m_BarFlag[j] = m_BarFlag[j + 1];
                    m_Pos[j] = m_Pos[j + 1];
                } else {
                    setFront(0, 1);
                    next = num;
                }
                j = next;
            }
            m_EmNum--;
            i--;
        }
    }
}
