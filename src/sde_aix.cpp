#include "cAdxTest.h"
#include "include_asm.h"
#include <stdio.h>

INCLUDE_ASM(aixMove__8cAdxTestP11sdeTestMenu);

int cAdxTest::aixpCreate(AIXP_WRK *aixp, unsigned char *pause) {
    aixpRelease(aixp, pause);
    aixp->m_pBuf = func_0031C890(AIXP_BUF_SIZE);
    if (aixp->m_pBuf == 0) {
        printf("Error:Memory Allocating Error!!(aixp_work)\n");
        return 1;
    }
    aixp->m_Aixp = func_0032D340(TRACK_MAX, 2, aixp->m_pBuf, AIXP_BUF_SIZE);
    if (aixp->m_Aixp == 0) {
        printf("Error:AIXP_Create Error!!\n");
        func_0031C900(aixp->m_pBuf);
        return 2;
    }
    return 0;
}

INCLUDE_ASM(aixPlay__8cAdxTestPQ28cAdxTest7AIX_WRK);

void cAdxTest::aixpCheckEnd(AIXP_WRK *aixp) {
    if (aixp->m_Aixp) {
        if (func_0032DC58(aixp->m_Aixp) == ADXT_STAT_PLAYEND) {
            func_0032D6F0(aixp->m_Aixp);
            aixp->m_Aixp = 0;
            func_0031C900(aixp->m_pBuf);
        }
    }
}

void cAdxTest::aixpRelease(AIXP_WRK *aixp, unsigned char *pause) {
    if (aixp->m_Aixp) {
        aixpDestroy(aixp, pause);
    }
}

void cAdxTest::aixpDestroy(AIXP_WRK *aixp, unsigned char *pause) {
    func_0032DB70(aixp->m_Aixp);
    if (*pause) {
        *pause = 0;
        func_0032E040(aixp->m_Aixp, 0);
    }
    func_0032D6F0(aixp->m_Aixp);
    aixp->m_Aixp = 0;
    func_0031C900(aixp->m_pBuf);
}

void cAdxTest::aixpPause(AIXP_WRK *aixp, unsigned char *pause) {
    if (aixp->m_Aixp) {
        int stat = func_0032DC58(aixp->m_Aixp);

        if (stat != AIXP_STAT_STOP && stat != AIXP_STAT_PLAYEND && stat != AIXP_STAT_ERROR) {
            *pause ^= 1;
            func_0032E040(aixp->m_Aixp, *pause);
        }
    }
}

void cAdxTest::aixMoveTrack(sdeTestMenu *menu) {
    AIX_WRK *aix = &m_Aix;
    AIXP_WRK *play = &m_Aix.m_Play;

    if (play->m_Info.m_NumTrack > 0) {
        if (menu->m_KeyRep & sdeTestMenu::KEY_L1) {
            if (aix->m_Track) {
                aix->m_Track--;
            } else {
                aix->m_Track = play->m_Info.m_NumTrack;
            }
        }
        if (menu->m_KeyRep & sdeTestMenu::KEY_R1) {
            if (aix->m_Track < play->m_Info.m_NumTrack) {
                aix->m_Track++;
            } else {
                aix->m_Track = 0;
            }
        }
    }
}

void cAdxTest::aixEdit(sdeTestMenu *menu) {
    switch (m_Csr) {
    case AIX_CSR_VOL:
        aixEditVol(menu);
        break;
    case AIX_CSR_PAN_L:
    case AIX_CSR_PAN_R:
        aixEditPan(menu, m_Csr - AIX_CSR_PAN_L);
        break;
    case AIX_CSR_MUTE:
        aixEditMute(menu);
        break;
    }
}

void cAdxTest::aixEditVol(sdeTestMenu *menu) {
    AIX_WRK *aix = &m_Aix;
    short add = 1;

    if (menu->m_KeyOn & sdeTestMenu::KEY_R2) {
        add = 10;
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_ANALOG_LEFT) {
        if (aix->m_Vol[aix->m_Track] >= VOL_MIN + add) {
            aix->m_Vol[aix->m_Track] -= add;
        } else {
            aix->m_Vol[aix->m_Track] = VOL_MIN;
        }
        goto vol; /* FAKE: the call written twice joins the stores in front of it */
    } else if (menu->m_KeyRep & sdeTestMenu::KEY_ANALOG_RIGHT) {
        if (aix->m_Vol[aix->m_Track] <= -add) {
            aix->m_Vol[aix->m_Track] += add;
        } else {
            aix->m_Vol[aix->m_Track] = 0;
        }
    vol:
        aix->m_VolNo[aix->m_Track] = volToNo(aix->m_Vol[aix->m_Track]);
    } else if (menu->m_KeyRep & sdeTestMenu::KEY_LEFT) {
        if (aix->m_VolNo[aix->m_Track] >= add) {
            aix->m_VolNo[aix->m_Track] -= add;
        } else {
            aix->m_VolNo[aix->m_Track] = 0;
        }
        aix->m_Vol[aix->m_Track] = deciBelTbl[aix->m_VolNo[aix->m_Track]];
    } else if (menu->m_KeyRep & sdeTestMenu::KEY_RIGHT) {
        if (aix->m_VolNo[aix->m_Track] <= VOL_NO_MAX - add) {
            aix->m_VolNo[aix->m_Track] += add;
        } else {
            aix->m_VolNo[aix->m_Track] = VOL_NO_MAX;
        }
        aix->m_Vol[aix->m_Track] = deciBelTbl[aix->m_VolNo[aix->m_Track]];
    } else {
        return;
    }
    aixChangeVol(aix);
}

void cAdxTest::aixChangeVol(AIX_WRK *aix) {
    AIXP_WRK *play = &aix->m_Play;

    if (aix->m_Track == 0) {
        for (int i = 0; i < TRACK_MAX; i++) {
            aix->m_VolNo[i + 1] = aix->m_VolNo[0];
            aix->m_Vol[i + 1] = aix->m_Vol[0];
        }
    }
    if (play->m_Aixp) {
        if (aix->m_Track) {
            if (!play->m_Mute[aix->m_Track]) {
                func_0032EC78(play->m_Aixp, aix->m_Track - 1, aix->m_Vol[aix->m_Track]);
            }
        } else {
            for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
                if (!play->m_Mute[i + 1]) {
                    func_0032EC78(play->m_Aixp, i, aix->m_Vol[aix->m_Track]);
                }
            }
        }
    }
}

void cAdxTest::aixSetVol(AIX_WRK *aix) {
    AIXP_WRK *play = &aix->m_Play;

    if (aixpIsMute(play)) {
        for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
            if (play->m_Mute[i + 1]) {
                func_0032EC78(play->m_Aixp, i, VOL_MIN);
            } else {
                func_0032EC78(play->m_Aixp, i, aix->m_Vol[i + 1]);
            }
        }
    } else {
        for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
            func_0032EC78(play->m_Aixp, i, aix->m_Vol[i + 1]);
        }
    }
}

void cAdxTest::aixEditPan(sdeTestMenu *menu, unsigned char ch) {
    AIX_WRK *aix = &m_Aix;
    short *pan;

    if (ch) {
        pan = &aix->m_PanR[aix->m_Track];
    } else {
        pan = &aix->m_PanL[aix->m_Track];
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_LEFT) {
        if (*pan == PAN_AUTO) {
            *pan = PAN_RIGHT;
        } else if (*pan > PAN_LEFT) {
            (*pan)--;
        } else {
            *pan = PAN_AUTO;
        }
        aixChangePan(aix, ch);
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_RIGHT) {
        if (*pan == PAN_AUTO) {
            *pan = PAN_LEFT;
        } else if (*pan < PAN_RIGHT) {
            (*pan)++;
        } else {
            *pan = PAN_AUTO;
        }
        aixChangePan(aix, ch);
    }
}

void cAdxTest::aixChangePan(AIX_WRK *aix, unsigned char ch) {
    AIXP_WRK *play = &aix->m_Play;
    short *pan;
    short *select;
    int no;

    if (ch) {
        pan = aix->m_PanR;
        select = &aix->m_PanR[aix->m_Track];
        no = 1;
    } else {
        pan = aix->m_PanL;
        select = &aix->m_PanL[aix->m_Track];
        no = 0;
    }
    if (aix->m_Track == 0) {
        for (int i = 0; i < TRACK_MAX; i++) {
            pan[i + 1] = pan[0];
        }
    } else if (aixIsSamePan(aix, ch)) {
        pan[0] = *select;
    }
    if (play->m_Aixp) {
        if (aix->m_Track) {
            ADXT_SetOutPan(func_0032DCD0(play->m_Aixp, aix->m_Track - 1), no, *select);
        } else {
            for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
                ADXT_SetOutPan(func_0032DCD0(play->m_Aixp, i), no, pan[i + 1]);
            }
        }
    }
}

int cAdxTest::aixIsSamePan(AIX_WRK *aix, unsigned char ch) {
    AIXP_WRK *play = &aix->m_Play;
    short *pan;
    short *select;

    if (ch) {
        pan = aix->m_PanR;
        select = &aix->m_PanR[aix->m_Track];
    } else {
        pan = aix->m_PanL;
        select = &aix->m_PanL[aix->m_Track];
    }
    for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
        if (i != aix->m_Track - 1 && pan[i + 1] != *select) {
            return 0;
        }
    }
    return 1;
}

void cAdxTest::aixSetPan(AIX_WRK *aix) {
    AIXP_WRK *play = &aix->m_Play;

    for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
        ADXT adxt = func_0032DCD0(play->m_Aixp, i);
        ADXT_SetOutPan(adxt, 0, aix->m_PanL[i + 1]);
        ADXT_SetOutPan(adxt, 1, aix->m_PanR[i + 1]);
    }
}

void cAdxTest::aixEditMute(sdeTestMenu *menu) {
    AIX_WRK *aix = &m_Aix;
    AIXP_WRK *play = &m_Aix.m_Play;

    if (menu->m_KeyTrg & (sdeTestMenu::KEY_LEFT | sdeTestMenu::KEY_RIGHT)) {
        play->m_Mute[aix->m_Track] ^= 1;
        if (aix->m_Track == 0) {
            for (int i = 0; i < TRACK_MAX; i++) {
                play->m_Mute[i + 1] = play->m_Mute[aix->m_Track];
            }
        } else if (aixIsSameMute(aix)) {
            play->m_Mute[0] = play->m_Mute[aix->m_Track];
        }
        if (play->m_Aixp) {
            if (aix->m_Track) {
                if (play->m_Mute[aix->m_Track]) {
                    func_0032EC78(play->m_Aixp, aix->m_Track - 1, VOL_MIN);
                } else {
                    func_0032EC78(play->m_Aixp, aix->m_Track - 1, aix->m_Vol[aix->m_Track]);
                }
            } else {
                if (play->m_Mute[aix->m_Track]) {
                    for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
                        func_0032EC78(play->m_Aixp, i, VOL_MIN);
                    }
                } else {
                    for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
                        func_0032EC78(play->m_Aixp, i, aix->m_Vol[i + 1]);
                    }
                }
            }
        }
    }
}

int cAdxTest::aixIsSameMute(AIX_WRK *aix) {
    AIXP_WRK *play = &aix->m_Play;

    for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
        if (i != aix->m_Track - 1 && play->m_Mute[i + 1] != play->m_Mute[aix->m_Track]) {
            return 0;
        }
    }
    return 1;
}

int cAdxTest::aixpIsMute(AIXP_WRK *aixp) {
    for (int i = 0; i < aixp->m_Info.m_NumTrack; i++) {
        if (aixp->m_Mute[i + 1]) {
            return 1;
        }
    }
    return 0;
}

INCLUDE_ASM(aixDisp__8cAdxTest);
