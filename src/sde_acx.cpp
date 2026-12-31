#include "cAdxTest.h"
#include "stdio.h"

int cAdxTest::acxMove(sdeTestMenu *menu) {
    ACX_WRK *acx = &m_Acx;
    ADXT_WRK *play = &m_Acx.m_Play;

    if (acx->m_pFile == 0) {
        if (menu->m_KeyTrg & sdeTestMenu::KEY_ACTION) {
            m_Mode = 0;
        } else {
            DebugPrintf(14, 10, 14, "The ACX file is not loaded.");
            DebugPrintf(13, 12, 8, "PUSH \x01 or \x02 or \x03 or \x04 BUTTON");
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
                    acxDisp();
                    dispCursor(24, m_Csr * 8 + 160, 0x80006060, 0xFFF8);
                    return 1;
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

void cAdxTest::acxDisp() {
    ACX_WRK *acx = &m_Acx;
    ADXT_WRK *play = &m_Acx.m_Play;
    ADXT_WRK *select = &m_Acx.m_Select;
    char text[256];
    int color;
    int error;
    int hour;
    int min;
    int sec;
    int csec;

    DebugPrintf(17, 3, 13, "-- ACX PLAY MODE --");
    DebugPrintf(3, 5, 8, "ACX : %s", m_AcxName.c_str());
    switch (acx->m_Stat) {
    case -1:
        if (acx->m_Error) {
            DebugPrintf(15, 22, 14, adxtErrorName[acx->m_Error - 1]);
            DebugPrintf(19, 23, 8, "Press \x01,\x02,\x03,\x04 key.");
        }
    case ADXT_STAT_STOP:
    case ADXT_STAT_PLAYEND:
        color = 15;
        break;
    case ADXT_STAT_ERROR:
        color = 10;
        error = ADXT_GetErrCode(play->m_Adxt);
        DebugPrintf(20, 7, 13, "e_code = %d", error);
        break;
    default:
        color = 13;
        break;
    }
    DebugPrintf(3, 7, 13, "< PREVIEW INFO >");
    DebugPrintf(3, 8, 8, "ID         : %d", acx->m_Id);
    smplToTime(play->m_Info.m_Sfreq, play->m_Info.m_NumSmpl, &hour, &min, &sec, &csec);
    DebugPrintf(3, 9, 8, "TOTAL TIME : %d:%02d:%02d.%02d", hour, min, sec, csec);
    smplToTime(play->m_Info.m_Sfreq, play->m_Time, &hour, &min, &sec, &csec);
    DebugPrintf(3, 10, 8, "TIME       : %d:%02d:%02d.%02d", hour, min, sec, csec);
    smplToTime(play->m_Info.m_Sfreq, play->m_DecNumSmpl, &hour, &min, &sec, &csec);
    DebugPrintf(3, 11, 8, "DEC TIME   : %d:%02d:%02d.%02d", hour, min, sec, csec);
    DebugPrintf(3, 12, 8, "STATUS     :");
    if (acx->m_Stat >= 0) {
        DebugPrintf(16, 12, color, "%s", adxtStatName[acx->m_Stat]);
    } else {
        DebugPrintf(16, 12, color, "EMPTY");
    }
    DebugPrintf(24, 12, 14, pauseName[acx->m_Pause]);
    DebugPrintf(32, 7, 8, "SMPL LATE  : %d", play->m_Info.m_Sfreq);
    DebugPrintf(32, 8, 8, "CHN NUM    : %d", play->m_Info.m_NumChan);
    DebugPrintf(32, 9, 8, "FMT BPS    : %d", play->m_Info.m_FmtBps);
    sprintf(text, "R_TIME     : %.4g", play->m_RemainTime);
    DebugPrintf(32, 10, 8, "%s", text);
    DebugPrintf(32, 11, 8, "R_STATUS   : %d", play->m_StatRead);
    DebugPrintf(3, 14, 13, "< SELECT INFO >");
    DebugPrintf(3, 15, 8, "ID         : %d", m_AcxId);
    smplToTime(select->m_Info.m_Sfreq, select->m_Info.m_NumSmpl, &hour, &min, &sec, &csec);
    DebugPrintf(3, 16, 8, "TOTAL TIME : %d:%02d:%02d.%02d", hour, min, sec, csec);
    DebugPrintf(32, 14, 8, "SMPL LATE  : %d", select->m_Info.m_Sfreq);
    DebugPrintf(32, 15, 8, "CHN NUM    : %d", select->m_Info.m_NumChan);
    DebugPrintf(32, 16, 8, "FMT BPS    : %d", select->m_Info.m_FmtBps);
    DebugPrintf(3, 18, 13, "------ PARAMATER --------");
    DebugPrintf(3, 20, 8, "ACX_ID    : %d / %d", m_AcxId, acx->m_IdMax);
    DebugPrintf(3, 21, 8, "VOL       : %4d db / %3d", acx->m_Vol, acx->m_VolNo);
    DebugPrintf(3, 22, 8, "PAN_L     : %3d", acx->m_Pan[0]);
    DebugPrintf(3, 23, 8, "PAN_R     : %3d", acx->m_Pan[1]);
    DebugPrintf(3, 24, 8, "BALANCE   : %d", play->m_Balance);
}

void cAdxTest::acxRelease() {
    ACX_WRK *acx = &m_Acx;

    adxtRelease(&m_Acx.m_Play, &acx->m_Pause);
    if (acx->m_pFile) {
        MemFree(acx->m_pFile);
        acx->m_pFile = 0;
    }
}
