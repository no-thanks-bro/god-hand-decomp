/* 98%. The place of the player beside the enemy: the game takes the address of ofs (0x50 of the frame) again for each use, ours keeps it in $s0 over
   sceVu0ApplyMatrix. Next idea: another vector or helper for *em->m_pPos + ofs. */
void pl00::func_001191A0() {
    int wait;
    cEm00 *em = m_pCatchEm;
    cMatrix mtx;
    cVec pos;
    cVec ofs;

    m_ModelFlag |= MODEL_CLIP_OFF;
    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= 0x80000;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        switch (Sys.m_RoomNo) {
        default:
            pos = *m_pPos;
            break;
        case 0x4E:
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            break;
        case 0x602:
            pos.x = 0.0f;
            pos.y = -13.575f;
            pos.z = -20.0f;
            break;
        }
        *em->m_pPos = pos;
        MtxInitRotY(mtx, m_Rot.y);
        ofs.x = 1.8033f;
        ofs.y = 0.0f;
        ofs.z = -4.3902f;
        sceVu0ApplyMatrix(ofs, mtx, ofs);
        *m_pPos = *em->m_pPos + ofs;
        em->m_Rot.y = m_Rot.y + PI;
        em->m_Rot.y = Adjust_theta(em->m_Rot.y);
        em->GetPlMotion((EM00_PLMOT_TYPE)0x49, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_SeTimer = 1;
        m_Rno2++;
    case 1:
        setMashActBtn();
        if (em) {
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        em->GetPlMotion((EM00_PLMOT_TYPE)0x4A, 0.0f, 0.0f);
        m_StateTimer = 90;
        m_WorkI[0] = 0;
        m_Rno2++;
        m_WorkI[1] = 0;
        m_WorkI[2] = 0;
    case 3:
        setMashActBtn();
        if (em) {
            *m_pPos += em->field_0x550;
        }
        if (m_StateTimer) {
            m_StateTimer--;
        }
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        m_WorkI[0]++;
        if (Sys.m_Pad[0].m_Push & 0xF0) {
            switch (m_WorkI[1]) {
            default:
                wait = 999;
                break;
            case 0:
                wait = 999;
                break;
            case 1:
                wait = 6;
                break;
            case 2:
                wait = 5;
                break;
            case 3:
                wait = 4;
                break;
            case 4:
                wait = 3;
                break;
            case 5:
                wait = 2;
                break;
            }
            if (m_WorkI[0] < wait) {
                m_WorkI[1]++;
            }
            if (m_WorkI[0] > wait) {
                m_WorkI[1]--;
            }
            if (m_WorkI[1] < 0) {
                m_WorkI[1] = 0;
            }
            if (m_WorkI[1] >= 5) {
                m_WorkI[1] = 4;
            }
            m_WorkI[0] = 0;
            m_WorkI[2] = 10;
        } else {
            if (m_WorkI[2] <= 0) {
                m_WorkI[2] = 5;
                m_WorkI[1]--;
                if (m_WorkI[1] < 0) {
                    m_WorkI[1] = 0;
                }
            }
        }
        switch (m_WorkI[1]) {
        default:
        case 0:
            m_MotionSpeed = 0.7f;
            break;
        case 1:
            m_MotionSpeed = 1.0f;
            break;
        case 2:
            m_MotionSpeed = 1.3f;
            break;
        case 3:
            m_MotionSpeed = 1.6f;
            break;
        case 4:
            m_MotionSpeed = 2.0f;
            break;
        }
        SetMotionStep(this, m_MotionSpeed);
        setPartsCam();
        if (moveMotion(this)) {
            if (m_StateTimer <= 0) {
                m_Rno2 = 4;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        em->GetPlMotion((EM00_PLMOT_TYPE)0x4B, 0.0f, 0.0f);
        field_0x56e = 15;
        m_Rno2++;
    case 5:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}
