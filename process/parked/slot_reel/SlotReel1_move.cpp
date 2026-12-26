/* first draft, all steps are read, STEP_STOP is not studied yet: the game keeps the three searches and both loops over isNgPatt; look at addNo / subNo (movz, movn) and at getAngleTo first */
void SlotReel1::move() {
    if (m_pObj == 0) {
        return;
    }
    switch (m_Step) {
    case STEP_INIT:
        m_Flag = 0;
        setSpeed(0.0f);
        m_StopAngle = 0.0f;
        for (int i = 0; i < LINE_NUM; i++) {
            m_StopPatt[i] = PATT_ANY;
            m_NgPatt[0][i] = PATT_ANY;
            m_NgPatt[1][i] = PATT_ANY;
            m_NgPatt[2][i] = PATT_ANY;
            m_ResultPatt[i] = PATT_ANY;
        }
        m_Timer = 30;
        bitOn(m_Flag, FLAG_READY);
        setStep(STEP_WAIT);
        break;
    case STEP_WAIT:
        break;
    case STEP_START:
        if (!countDown()) {
            addSpeed(0.5f * (PI / 180.0f), m_SpeedMax);
        } else {
            bitOn(m_Flag, FLAG_ROT);
            setStep(STEP_ROT);
        }
        break;
    case STEP_ROT:
        break;
    case STEP_STOP: {
        bitOff(m_Flag, FLAG_ROT);
        int no = addNo((int)(getAngle() / (360.0f / PATT_MAX)), 1);
        if (isStopPatt(1)) {
            bool isFound = false;
            int stopNo = no;
            for (int i = 0; i <= m_SlipNum; i++) {
                int n = no + i;
                while (n >= PATT_MAX) {
                    n -= PATT_MAX;
                }
                if (m_Patt[n] == m_StopPatt[1]) {
                    stopNo = n;
                    m_StopAngle = n * (360.0f / PATT_MAX);
                    isFound = true;
                    break;
                }
            }
            if (!isFound) {
                m_StopAngle = no * (360.0f / PATT_MAX);
            }
            m_ResultPatt[0] = m_Patt[addNo(stopNo, 1)];
            m_ResultPatt[1] = m_Patt[stopNo];
            m_ResultPatt[2] = m_Patt[subNo(stopNo, 1)];
        } else if (isStopPatt(2)) {
            bool isFound = false;
            int n = no;
            for (int i = 0; i <= m_SlipNum; i++) {
                if (m_Patt[subNo(n, 1)] == m_StopPatt[2]) {
                    m_StopAngle = n * (360.0f / PATT_MAX);
                    isFound = true;
                    break;
                }
                n = addNo(n, 1);
            }
            if (isFound) {
                m_ResultPatt[0] = m_Patt[addNo(n, 1)];
                m_ResultPatt[1] = m_Patt[n];
                m_ResultPatt[2] = m_Patt[subNo(n, 1)];
            } else {
                setResult(no);
            }
        } else if (isStopPatt(0)) {
            bool isFound = false;
            int n = no;
            for (int i = 0; i <= m_SlipNum; i++) {
                if (m_Patt[addNo(n, 1)] == m_StopPatt[0]) {
                    m_StopAngle = n * (360.0f / PATT_MAX);
                    isFound = true;
                    break;
                }
                n = addNo(n, 1);
            }
            if (isFound) {
                m_ResultPatt[0] = m_Patt[addNo(n, 1)];
                m_ResultPatt[1] = m_Patt[n];
                m_ResultPatt[2] = m_Patt[subNo(n, 1)];
            } else {
                setResult(no);
            }
        } else if (!bitTest(m_Flag, FLAG_FREE)) {
            while (isNgPatt(m_NgPatt[0], addNo(no, 1)) || isNgPatt(m_NgPatt[1], no) || isNgPatt(m_NgPatt[2], subNo(no, 1))) {
                no = addNo(no, 1);
            }
            setResult(no);
        } else {
            while (isNgPatt(m_NgPatt[0], addNo(no, 1)) || isNgPatt(m_NgPatt[1], no) || isNgPatt(m_NgPatt[2], subNo(no, 1))) {
                no = addNo(no, 1);
            }
            setResult(no);
        }
        setStep(STEP_STOP_WAIT);
    }
    case STEP_STOP_WAIT:
        if (getAngleTo(m_StopAngle) <= m_Speed * (180.0f / PI)) {
            setSpeed(0.0f);
            m_pObj->m_Rot.x = Adjust_theta(m_StopAngle * (PI / 180.0f));
            m_pObj->setRotationOrder(4);
            m_pObj->calcParts();
            bitOn(m_Flag, FLAG_STOP);
            setStep(STEP_END);
        }
        break;
    case STEP_END:
        break;
    }
    updatePatt();
}
