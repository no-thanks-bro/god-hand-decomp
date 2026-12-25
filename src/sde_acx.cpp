#include "cAdxTest.h"
#include "include_asm.h"

int cAdxTest::acxMove(sdeTestMenu *menu) {
    ACX_WRK *acx = &m_Acx;
    ADXT_WRK *play = &m_Acx.m_Play;

    if (acx->m_pFile == 0) {
        if (menu->m_KeyTrg & sdeTestMenu::KEY_ACTION) {
            m_Mode = 0;
        } else {
            func_002E0DE8(14, 10, 14, "The ACX file is not loaded.");
            func_002E0DE8(13, 12, 8, "PUSH \x01 or \x02 or \x03 or \x04 BUTTON");
        }
        return 1;
    }
    if (acx->m_Error) {
        if (menu->m_KeyTrg & sdeTestMenu::KEY_ACTION) {
            acx->m_Error = 0;
        }
    } else {
        adxtCheckEnd(play);
        if (m_Csr != ACX_CSR_ID || m_Step == 0) {
            if (menu->m_KeyTrg & sdeTestMenu::KEY_CROSS) {
                m_Mode = 0;
                acx->m_Stat = 0;
                return 1;
            }
            if (menu->m_KeyTrg & sdeTestMenu::KEY_CIRCLE) {
                if (menu->m_KeyOn & sdeTestMenu::KEY_R2) {
                    stopAll();
                }
                if (acxPlay(acx)) {
                    goto disp;
                }
            }
            int error = adxtCheckError(play, &acx->m_Pause);
            if (error) {
                acx->m_Error = error;
            }
            if (menu->m_KeyTrg & sdeTestMenu::KEY_SQUARE) {
                adxtPause(play, &acx->m_Pause);
            }
            if (menu->m_KeyTrg & sdeTestMenu::KEY_TRIANGLE) {
                adxtRelease(play, &acx->m_Pause);
            }
            moveCursor(menu, ACX_CSR_MAX - 1);
        }
        acxEdit(menu);
        if (play->m_Adxt) {
            acx->m_Stat = ADXT_GetStat(play->m_Adxt);
        } else {
            acx->m_Stat = -1;
        }
        if (acx->m_Stat >= 0) {
            int tscale;
            ADXT_GetTime(play->m_Adxt, &play->m_Time, &tscale);
            play->m_DecNumSmpl = ADXT_GetDecNumSmpl(play->m_Adxt);
            play->m_RemainTime = ADXT_GetIbufRemainTime(play->m_Adxt);
            play->m_StatRead = ADXT_GetStatRead(play->m_Adxt);
        }
    }
disp:
    acxDisp();
    dispCursor(24, m_Csr * 8 + 160, 0x80006060, 0xFFF8);
    return 1;
}

int cAdxTest::acxPlay(ACX_WRK *acx) {
    ADXT_WRK *play = &acx->m_Play;
    ADXT_WRK *select = &acx->m_Select;
    int error = adxtCreate(play, &acx->m_Pause);

    if (error) {
        acx->m_Error = error;
        return 1;
    }
    ADXT_SetLpFlg(play->m_Adxt, 1);
    play->m_Info.m_NumSmpl = select->m_Info.m_NumSmpl;
    play->m_Info.m_Sfreq = select->m_Info.m_Sfreq;
    play->m_Info.m_NumChan = select->m_Info.m_NumChan;
    play->m_Info.m_FmtBps = select->m_Info.m_FmtBps;
    ADXT_SetOutVol(play->m_Adxt, acx->m_Vol);
    ADXT_SetOutPan(play->m_Adxt, 0, acx->m_Pan[0]);
    ADXT_SetOutPan(play->m_Adxt, 1, acx->m_Pan[1]);
    acx->m_Pause = 0;
    ADXT_Pause(play->m_Adxt, 0);
    ADXT_StartMemIdx(play->m_Adxt, acx->m_pFile, m_AcxId);
    return 0;
}

void cAdxTest::acxEdit(sdeTestMenu *menu) {
    switch (m_Csr) {
    case ACX_CSR_ID:
        acxEditId(menu);
        break;
    case ACX_CSR_VOL:
        acxEditVol(menu);
        break;
    case ACX_CSR_PAN_L:
    case ACX_CSR_PAN_R:
        acxEditPan(menu, m_Csr - ACX_CSR_PAN_L);
        break;
    case ACX_CSR_BALANCE:
        acxEditBalance(menu);
        break;
    }
}

void cAdxTest::acxEditId(sdeTestMenu *menu) {
    switch (m_Step) {
    case 0:
        acxChangeId(menu);
        break;
    case 1:
        acxGetInfo(menu);
        break;
    }
}

void cAdxTest::acxChangeId(sdeTestMenu *menu) {
    ACX_WRK *acx = &m_Acx;
    ADXT_WRK *select = &m_Acx.m_Select;

    if (menu->m_KeyRep & sdeTestMenu::KEY_LEFT) {
        if (m_AcxId) {
            m_AcxId--;
        } else {
            m_AcxId = acx->m_IdMax - 1;
        }
    } else if (menu->m_KeyRep & sdeTestMenu::KEY_RIGHT) {
        if (m_AcxId < (unsigned int)(acx->m_IdMax - 1)) {
            m_AcxId++;
        } else {
            m_AcxId = 0;
        }
    } else {
        return;
    }
    int error = adxtCreate(select, &acx->m_Pause);
    if (error) {
        acx->m_Error = error;
        return;
    }
    ADXT_StartMemIdx(select->m_Adxt, acx->m_pFile, m_AcxId);
    m_Step = 1;
}

void cAdxTest::acxGetInfo(sdeTestMenu *menu) {
    ADXT_WRK *select = &m_Acx.m_Select;

    if (ADXT_GetStat(select->m_Adxt) >= ADXT_STAT_PREP) {
        select->m_Info.m_NumSmpl = ADXT_GetNumSmpl(select->m_Adxt);
        select->m_Info.m_Sfreq = ADXT_GetSfreq(select->m_Adxt);
        select->m_Info.m_NumChan = ADXT_GetNumChan(select->m_Adxt);
        select->m_Info.m_FmtBps = ADXT_GetFmtBps(select->m_Adxt);
        adxtDestroy(select, &m_Acx.m_Pause);
        m_Step = 0;
    }
}

void cAdxTest::acxEditVol(sdeTestMenu *menu) {
    ACX_WRK *acx = &m_Acx;
    ADXT_WRK *play = &m_Acx.m_Play;
    short add = 1;

    if (menu->m_KeyOn & sdeTestMenu::KEY_R2) {
        add = 10;
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_ANALOG_LEFT) {
        if (acx->m_Vol >= VOL_MIN + add) {
            acx->m_Vol -= add;
        } else {
            acx->m_Vol = VOL_MIN;
        }
        goto vol; /* FAKE: the call written twice joins the stores in front of it */
    } else if (menu->m_KeyRep & sdeTestMenu::KEY_ANALOG_RIGHT) {
        if (acx->m_Vol <= -add) {
            acx->m_Vol += add;
        } else {
            acx->m_Vol = 0;
        }
    vol:
        acx->m_VolNo = volToNo(acx->m_Vol);
    } else if (menu->m_KeyRep & sdeTestMenu::KEY_LEFT) {
        if (acx->m_VolNo >= add) {
            acx->m_VolNo -= add;
        } else {
            acx->m_VolNo = 0;
        }
        acx->m_Vol = deciBelTbl[acx->m_VolNo];
    } else if (menu->m_KeyRep & sdeTestMenu::KEY_RIGHT) {
        if (acx->m_VolNo <= VOL_NO_MAX - add) {
            acx->m_VolNo += add;
        } else {
            acx->m_VolNo = VOL_NO_MAX;
        }
        acx->m_Vol = deciBelTbl[acx->m_VolNo];
    } else {
        return;
    }
    if (play->m_Adxt) {
        ADXT_SetOutVol(play->m_Adxt, acx->m_Vol);
    }
}

void cAdxTest::acxEditPan(sdeTestMenu *menu, unsigned char ch) {
    ADXT_WRK *play = &m_Acx.m_Play;
    short *pan;
    int no;

    if (ch) {
        pan = &m_Acx.m_Pan[1];
        no = 1;
    } else {
        pan = &m_Acx.m_Pan[0];
        no = 0;
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_LEFT) {
        if (*pan == PAN_AUTO) {
            *pan = PAN_RIGHT;
        } else if (*pan > PAN_LEFT) {
            (*pan)--;
        } else {
            *pan = PAN_AUTO;
        }
        if (play->m_Adxt) {
            ADXT_SetOutPan(play->m_Adxt, no, *pan);
        }
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_RIGHT) {
        if (*pan == PAN_AUTO) {
            *pan = PAN_LEFT;
        } else if (*pan < PAN_RIGHT) {
            (*pan)++;
        } else {
            *pan = PAN_AUTO;
        }
        if (play->m_Adxt) {
            ADXT_SetOutPan(play->m_Adxt, no, *pan);
        }
    }
}

void cAdxTest::acxEditBalance(sdeTestMenu *menu) {
    ADXT_WRK *play = &m_Acx.m_Play;

    if (menu->m_KeyRep & sdeTestMenu::KEY_LEFT) {
        if (play->m_Balance <= PAN_LEFT) {
            play->m_Balance = PAN_RIGHT;
        } else {
            play->m_Balance--;
        }
        if (play->m_Adxt) {
            ADXT_SetOutBalance(play->m_Adxt, play->m_Balance);
        }
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_RIGHT) {
        if (play->m_Balance >= PAN_RIGHT) {
            play->m_Balance = PAN_LEFT;
        } else {
            play->m_Balance++;
        }
        if (play->m_Adxt) {
            ADXT_SetOutBalance(play->m_Adxt, play->m_Balance);
        }
    }
}

INCLUDE_ASM(acxDisp__8cAdxTest);

void cAdxTest::acxRelease() {
    ACX_WRK *acx = &m_Acx;

    adxtRelease(&m_Acx.m_Play, &acx->m_Pause);
    if (acx->m_pFile) {
        func_0031C900(acx->m_pFile);
        acx->m_pFile = 0;
    }
}
