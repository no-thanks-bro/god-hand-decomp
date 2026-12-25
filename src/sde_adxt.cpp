#include "cAdxTest.h"
#include "include_asm.h"
#include <stdio.h>

int cAdxTest::adxMove(sdeTestMenu *menu) {
    ADX_WRK *adx = &m_Adx[m_Block];
    ADXT_WRK *play = &adx->m_Play;

    if (adx->m_Error) {
        if (menu->m_KeyTrg & sdeTestMenu::KEY_ACTION) {
            adx->m_Error = 0;
        }
    } else {
        adxtCheckEnd(play);
        if (menu->m_KeyTrg & sdeTestMenu::KEY_CROSS) {
            m_Mode = 0;
            adx->m_Stat = 0;
            return 1;
        }
        if (menu->m_KeyTrg & sdeTestMenu::KEY_L1) {
            m_DispBuf ^= 1;
        }
        if (menu->m_KeyTrg & sdeTestMenu::KEY_CIRCLE) {
            if (menu->m_KeyOn & sdeTestMenu::KEY_R2) {
                stopAll();
            }
            if (adxPlay(adx)) {
                goto disp;
            }
        }
        int error = adxtCheckError(play, &adx->m_Pause);
        if (error) {
            adx->m_Error = error;
        }
        if (menu->m_KeyTrg & sdeTestMenu::KEY_SQUARE) {
            adxtPause(play, &adx->m_Pause);
        }
        if (menu->m_KeyTrg & sdeTestMenu::KEY_TRIANGLE) {
            adxtRelease(play, &adx->m_Pause);
        }
        if (menu->m_KeyTrg & sdeTestMenu::KEY_L2) {
            adxStopAll();
        }
        moveCursor(menu, ADX_CSR_MAX - 1);
        adxEdit(menu);
        adx = &m_Adx[m_Block];
        if (play->m_Adxt) {
            adx->m_Stat = ADXT_GetStat(play->m_Adxt);
        } else {
            adx->m_Stat = -1;
        }
        if (adx->m_Stat >= 0) {
            int tscale;
            ADXT_GetTime(play->m_Adxt, &play->m_Time, &tscale);
            play->m_DecNumSmpl = ADXT_GetDecNumSmpl(play->m_Adxt);
            play->m_RemainTime = ADXT_GetIbufRemainTime(play->m_Adxt);
            play->m_StatRead = ADXT_GetStatRead(play->m_Adxt);
            if (m_DispBuf) {
                play->m_NumIbuf = ADXT_GetNumSctIbuf(play->m_Adxt);
                play->m_NumEe = ADXPS2_GetNumDataSjtmp(play->m_Adxt, 0);
                play->m_NumIop = ADXPS2_GetNumDataSjiop(play->m_Adxt, 0);
            }
        }
    }
disp:
    adxDisp();
    dispCursor(24, m_Csr * 8 + 120, 0x80006060, 0xFFF8);
    return 1;
}

int cAdxTest::adxtCreate(ADXT_WRK *adxt, unsigned char *pause) {
    adxtRelease(adxt, pause);
    adxt->m_pBuf = func_0031C890(ADXT_BUF_SIZE);
    if (adxt->m_pBuf == 0) {
        printf("Error:Memory Allocating Error!!(adxt_work)\n");
        return 1;
    }
    adxt->m_Adxt = ADXT_Create(2, adxt->m_pBuf, ADXT_BUF_SIZE);
    if (adxt->m_Adxt == 0) {
        printf("Error:ADXT_Create Error!!\n");
        func_0031C900(adxt->m_pBuf);
        return 2;
    }
    return 0;
}

INCLUDE_ASM(adxPlay__8cAdxTestPQ28cAdxTest7ADX_WRK);

void cAdxTest::adxtCheckEnd(ADXT_WRK *adxt) {
    if (adxt->m_Adxt) {
        if (ADXT_GetStat(adxt->m_Adxt) == ADXT_STAT_PLAYEND) {
            ADXT_Destroy(adxt->m_Adxt);
            adxt->m_Adxt = 0;
            func_0031C900(adxt->m_pBuf);
        }
    }
}

void cAdxTest::stopAll() {
    adxStopAll();
    aixpRelease(&m_Aix.m_Play, &m_Aix.m_Pause);
    afsStop(&m_Afs);
    adxtRelease(&m_Acx.m_Play, &m_Acx.m_Pause);
}

void cAdxTest::adxStopAll() {
    for (int i = 0; i < ADX_MAX; i++) {
        ADX_WRK *adx = &m_Adx[i];
        ADXT_WRK *play = &adx->m_Play;

        if (play->m_Adxt) {
            ADXT_Stop(play->m_Adxt);
            if (adx->m_Pause) {
                adx->m_Pause = 0;
                ADXT_Pause(play->m_Adxt, 0);
            }
            ADXT_Destroy(play->m_Adxt);
            play->m_Adxt = 0;
            func_0031C900(play->m_pBuf);
        }
    }
}

void cAdxTest::adxtRelease(ADXT_WRK *adxt, unsigned char *pause) {
    if (adxt->m_Adxt) {
        adxtDestroy(adxt, pause);
    }
}

void cAdxTest::adxtDestroy(ADXT_WRK *adxt, unsigned char *pause) {
    ADXT_Stop(adxt->m_Adxt);
    if (*pause) {
        *pause = 0;
        ADXT_Pause(adxt->m_Adxt, 0);
    }
    ADXT_Destroy(adxt->m_Adxt);
    adxt->m_Adxt = 0;
    func_0031C900(adxt->m_pBuf);
}

void cAdxTest::adxtPause(ADXT_WRK *adxt, unsigned char *pause) {
    if (adxt->m_Adxt) {
        int stat = ADXT_GetStat(adxt->m_Adxt);

        if (stat != ADXT_STAT_STOP && stat != ADXT_STAT_PLAYEND && stat != ADXT_STAT_ERROR) {
            *pause ^= 1;
            ADXT_Pause(adxt->m_Adxt, *pause);
        }
    }
}

int cAdxTest::adxtCheckError(ADXT_WRK *adxt, unsigned char *pause) {
    if (adxt->m_Adxt) {
        int code = ADXT_GetErrCode(adxt->m_Adxt);

        if (code) {
            ADXT_ClearErrCode(adxt->m_Adxt);
            adxtDestroy(adxt, pause);
            if (code == -1) {
                return 3;
            }
            return 4;
        }
    }
    return 0;
}

void cAdxTest::moveCursor(sdeTestMenu *menu, unsigned char max) {
    if (menu->m_KeyRep & sdeTestMenu::KEY_UP) {
        if (m_Csr) {
            m_Csr--;
        } else {
            m_Csr = max;
        }
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_DOWN) {
        if (m_Csr < max) {
            m_Csr++;
        } else {
            m_Csr = 0;
        }
    }
}

void cAdxTest::adxEdit(sdeTestMenu *menu) {
    switch (m_Csr) {
    case ADX_CSR_BLOCK:
        adxEditBlock(menu);
        break;
    case ADX_CSR_VOL:
        adxEditVol(menu);
        break;
    case ADX_CSR_PAN_L:
    case ADX_CSR_PAN_R:
        adxEditPan(menu, m_Csr - ADX_CSR_PAN_L);
        break;
    case ADX_CSR_BALANCE:
        adxEditBalance(menu);
        break;
    }
}

void cAdxTest::adxEditBlock(sdeTestMenu *menu) {
    if (menu->m_KeyRep & sdeTestMenu::KEY_LEFT) {
        if (m_Block) {
            m_Block--;
        } else {
            m_Block = ADX_MAX - 1;
        }
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_RIGHT) {
        if (m_Block < ADX_MAX - 1) {
            m_Block++;
        } else {
            m_Block = 0;
        }
    }
}

void cAdxTest::adxEditVol(sdeTestMenu *menu) {
    ADX_WRK *adx = &m_Adx[m_Block];
    ADXT_WRK *play = &adx->m_Play;
    short add = 1;

    if (menu->m_KeyOn & sdeTestMenu::KEY_R2) {
        add = 10;
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_ANALOG_LEFT) {
        if (adx->m_Vol >= VOL_MIN + add) {
            adx->m_Vol -= add;
        } else {
            adx->m_Vol = VOL_MIN;
        }
        goto vol; /* FAKE: the call written twice joins the stores in front of it */
    } else if (menu->m_KeyRep & sdeTestMenu::KEY_ANALOG_RIGHT) {
        if (adx->m_Vol <= -add) {
            adx->m_Vol += add;
        } else {
            adx->m_Vol = 0;
        }
    vol:
        adx->m_VolNo = volToNo(adx->m_Vol);
    } else if (menu->m_KeyRep & sdeTestMenu::KEY_LEFT) {
        if (adx->m_VolNo >= add) {
            adx->m_VolNo -= add;
        } else {
            adx->m_VolNo = 0;
        }
        adx->m_Vol = deciBelTbl[adx->m_VolNo];
    } else if (menu->m_KeyRep & sdeTestMenu::KEY_RIGHT) {
        if (adx->m_VolNo <= VOL_NO_MAX - add) {
            adx->m_VolNo += add;
        } else {
            adx->m_VolNo = VOL_NO_MAX;
        }
        adx->m_Vol = deciBelTbl[adx->m_VolNo];
    } else {
        return;
    }
    if (play->m_Adxt) {
        ADXT_SetOutVol(play->m_Adxt, adx->m_Vol);
    }
}

void cAdxTest::adxEditPan(sdeTestMenu *menu, unsigned char ch) {
    ADX_WRK *adx = &m_Adx[m_Block];
    ADXT_WRK *play = &adx->m_Play;
    short *pan;
    int no;

    if (ch) {
        pan = &adx->m_Pan[1];
        no = 1;
    } else {
        pan = &adx->m_Pan[0];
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

void cAdxTest::adxEditBalance(sdeTestMenu *menu) {
    ADXT_WRK *play = &m_Adx[m_Block].m_Play;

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

INCLUDE_ASM(adxDisp__8cAdxTest);
