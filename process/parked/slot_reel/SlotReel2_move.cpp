/* first draft, all steps are read. In the game the results for a chosen picture are set apart from those of the search with isNgPatt; look at addNo / subNo (movz, movn) and at getAngleTo first */
void SlotReel2::move() {
    if (m_pObj == 0) {
        return;
    }
    switch (m_Step) {
    case STEP_INIT:
        m_Flag = 0;
        setSpeed(0.0f);
        m_StopPatt = PATT_ANY;
        m_StopLine = 0;
        m_NgPatt[0] = PATT_ANY;
        m_NgPatt[1] = PATT_ANY;
        m_NgPatt[2] = PATT_ANY;
        m_ResultPatt[0] = PATT_ANY;
        m_ResultPatt[1] = PATT_ANY;
        m_ResultPatt[2] = PATT_ANY;
        bitOn(m_Flag, FLAG_READY);
        m_Timer = 30;
        setStep(STEP_WAIT);
        break;
    case STEP_WAIT:
        break;
    case STEP_START:
        if (countDown()) {
            bitOn(m_Flag, FLAG_ROT);
            setStep(STEP_ROT);
        } else {
            addSpeed(0.5f * (PI / 180.0f), m_SpeedMax);
        }
        break;
    case STEP_ROT:
        break;
    case STEP_STOP: {
        bitOff(m_Flag, FLAG_ROT);
        int no = addNo((int)(getAngle() / (360.0f / PATT_MAX)), 1);
        if (m_StopPatt != PATT_ANY) {
            switch (m_StopLine) {
            case 0:
                while (m_Patt[addNo(no, 1)] != m_StopPatt) {
                    no = addNo(no, 1);
                }
                break;
            case 1:
                while (m_Patt[no] != m_StopPatt) {
                    no = addNo(no, 1);
                }
                break;
            case 2:
                while (m_Patt[subNo(no, 1)] != m_StopPatt) {
                    no = addNo(no, 1);
                }
                break;
            }
        } else {
            while (isNgPatt(addNo(no, 1)) || isNgPatt(addNo(no, 0)) || isNgPatt(subNo(no, 1))) {
                no = addNo(no, 1);
            }
        }
        m_StopAngle = no * (360.0f / PATT_MAX);
        m_ResultPatt[0] = m_Patt[addNo(no, 1)];
        m_ResultPatt[1] = m_Patt[no];
        m_ResultPatt[2] = m_Patt[subNo(no, 1)];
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
