#include "cAdxTest.h"
#include <stdio.h>

int cAdxTest::aixMove(sdeTestMenu *menu) {
    AIX_WRK *aix = &m_Aix;
    AIXP_WRK *play = &m_Aix.m_Play;

    if (m_AixName.length() == 0) {
        if (menu->m_KeyTrg & sdeTestMenu::KEY_ACTION) {
            m_Mode = 0;
        } else {
            DebugPrintf(14, 10, 14, "The AIX file is not loaded.");
            DebugPrintf(13, 12, 8, "PUSH \x01 or \x02 or \x03 or \x04 BUTTON");
        }
        return 1;
    }
    if (aix->m_Error) {
        if (menu->m_KeyTrg & sdeTestMenu::KEY_ACTION) {
            aix->m_Error = 0;
        }
    } else {
        aixpCheckEnd(play);
        if (menu->m_KeyTrg & sdeTestMenu::KEY_CROSS) {
            m_Mode = 0;
            aix->m_Stat = 0;
            return 1;
        }
        if (menu->m_KeyTrg & sdeTestMenu::KEY_CIRCLE) {
            if (menu->m_KeyOn & sdeTestMenu::KEY_R2) {
                stopAll();
            }
            if (aixPlay(aix)) {
                aixDisp();
                dispCursor(24, m_Csr * 8 + 120, 0x80006060, 0xFFF8);
                return 1;
            }
        }
        if (menu->m_KeyTrg & sdeTestMenu::KEY_SQUARE) {
            aixpPause(play, &aix->m_Pause);
        }
        if (menu->m_KeyTrg & sdeTestMenu::KEY_TRIANGLE) {
            aixpRelease(play, &aix->m_Pause);
        }
        moveCursor(menu, AIX_CSR_MAX - 1);
        aixMoveTrack(menu);
        aixEdit(menu);
        if (play->m_Aixp) {
            aix->m_Stat = AIXP_GetStat(play->m_Aixp);
        } else {
            aix->m_Stat = -1;
        }
        if (aix->m_Stat >= 0) {
            ADXT adxt = AIXP_GetAdxt(play->m_Aixp, 0);

            if (adxt) {
                int tscale;
                ADXT_GetTime(adxt, &play->m_Time, &tscale);
            }
        }
    }
    aixDisp();
    dispCursor(24, m_Csr * 8 + 120, 0x80006060, 0xFFF8);
    return 1;
}

int cAdxTest::aixpCreate(AIXP_WRK *aixp, unsigned char *pause) {
    aixpRelease(aixp, pause);
    aixp->m_pBuf = MemAlloc(AIXP_BUF_SIZE);
    if (aixp->m_pBuf == 0) {
        printf("Error:Memory Allocating Error!!(aixp_work)\n");
        return 1;
    }
    aixp->m_Aixp = AIXP_Create(TRACK_MAX, 2, aixp->m_pBuf, AIXP_BUF_SIZE);
    if (aixp->m_Aixp == 0) {
        printf("Error:AIXP_Create Error!!\n");
        MemFree(aixp->m_pBuf);
        return 2;
    }
    return 0;
}

int cAdxTest::aixPlay(AIX_WRK *aix) {
    AIXP_WRK *play = &aix->m_Play;
    int error = aixpCreate(play, &aix->m_Pause);
    static char name[256];

    if (error) {
        aix->m_Error = error;
        return 1;
    }
    AIXP_SetLpSw(play->m_Aixp, 1);
    func_0032DEF8(play->m_Aixp, 1);
    func_0032DF70(play->m_Aixp, 1, 1);
    aixSetVol(aix);
    aixSetPan(aix);
    strcpy(name, "HST:host0:");
    strcat(name, m_AixName.c_str());
    AIXP_StartFname(play->m_Aixp, name, 0);
    aix->m_Pause = 0;
    AIXP_Pause(play->m_Aixp, 0);
    return 0;
}

void cAdxTest::aixpCheckEnd(AIXP_WRK *aixp) {
    if (aixp->m_Aixp) {
        if (AIXP_GetStat(aixp->m_Aixp) == ADXT_STAT_PLAYEND) {
            AIXP_Destroy(aixp->m_Aixp);
            aixp->m_Aixp = 0;
            MemFree(aixp->m_pBuf);
        }
    }
}

void cAdxTest::aixpRelease(AIXP_WRK *aixp, unsigned char *pause) {
    if (aixp->m_Aixp) {
        aixpDestroy(aixp, pause);
    }
}

void cAdxTest::aixpDestroy(AIXP_WRK *aixp, unsigned char *pause) {
    AIXP_Stop(aixp->m_Aixp);
    if (*pause) {
        *pause = 0;
        AIXP_Pause(aixp->m_Aixp, 0);
    }
    AIXP_Destroy(aixp->m_Aixp);
    aixp->m_Aixp = 0;
    MemFree(aixp->m_pBuf);
}

void cAdxTest::aixpPause(AIXP_WRK *aixp, unsigned char *pause) {
    if (aixp->m_Aixp) {
        int stat = AIXP_GetStat(aixp->m_Aixp);

        if (stat != AIXP_STAT_STOP && stat != AIXP_STAT_PLAYEND && stat != AIXP_STAT_ERROR) {
            *pause ^= 1;
            AIXP_Pause(aixp->m_Aixp, *pause);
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
                AIXP_SetOutVol(play->m_Aixp, aix->m_Track - 1, aix->m_Vol[aix->m_Track]);
            }
        } else {
            for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
                if (!play->m_Mute[i + 1]) {
                    AIXP_SetOutVol(play->m_Aixp, i, aix->m_Vol[aix->m_Track]);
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
                AIXP_SetOutVol(play->m_Aixp, i, VOL_MIN);
            } else {
                AIXP_SetOutVol(play->m_Aixp, i, aix->m_Vol[i + 1]);
            }
        }
    } else {
        for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
            AIXP_SetOutVol(play->m_Aixp, i, aix->m_Vol[i + 1]);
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
            ADXT_SetOutPan(AIXP_GetAdxt(play->m_Aixp, aix->m_Track - 1), no, *select);
        } else {
            for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
                ADXT_SetOutPan(AIXP_GetAdxt(play->m_Aixp, i), no, pan[i + 1]);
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
        ADXT adxt = AIXP_GetAdxt(play->m_Aixp, i);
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
                    AIXP_SetOutVol(play->m_Aixp, aix->m_Track - 1, VOL_MIN);
                } else {
                    AIXP_SetOutVol(play->m_Aixp, aix->m_Track - 1, aix->m_Vol[aix->m_Track]);
                }
            } else {
                if (play->m_Mute[aix->m_Track]) {
                    for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
                        AIXP_SetOutVol(play->m_Aixp, i, VOL_MIN);
                    }
                } else {
                    for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
                        AIXP_SetOutVol(play->m_Aixp, i, aix->m_Vol[i + 1]);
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

void cAdxTest::aixDisp() {
    AIX_WRK *aix = &m_Aix;
    AIXP_WRK *play = &m_Aix.m_Play;
    int color;
    int hour;
    int min;
    int sec;
    int csec;

    DebugPrintf(17, 3, 13, "-- AIX PLAY MODE --");
    DebugPrintf(3, 5, 8, "AIX : %s", m_AixName.c_str());
    switch (aix->m_Stat) {
    case -1:
        if (aix->m_Error) {
            if (aix->m_Error == 1) {
                DebugPrintf(15, 22, 14, "Memory allocating error!!");
            } else {
                DebugPrintf(15, 22, 14, "Can't create AIXP handle!!");
            }
            DebugPrintf(19, 23, 8, "Press \x01,\x02,\x03,\x04 key.");
        }
    case AIXP_STAT_STOP:
    case AIXP_STAT_PLAYEND:
        color = 15;
        break;
    case AIXP_STAT_ERROR:
        color = 10;
        break;
    default:
        color = 13;
        break;
    }
    DebugPrintf(3, 7, 8, "STATUS :");
    if (aix->m_Stat >= 0) {
        DebugPrintf(12, 7, color, "%s", aixpStatName[aix->m_Stat]);
    } else {
        DebugPrintf(12, 7, color, "EMPTY");
    }
    DebugPrintf(20, 7, 14, pauseName[aix->m_Pause]);
    smplToTime(play->m_Info.m_Sfreq, play->m_Info.m_NumSmpl, &hour, &min, &sec, &csec);
    DebugPrintf(3, 9, 8, "TOTAL TIME : %d:%02d:%02d.%02d", hour, min, sec, csec);
    smplToTime(play->m_Info.m_Sfreq, play->m_Time, &hour, &min, &sec, &csec);
    DebugPrintf(3, 10, 8, "TIME       : %d:%02d:%02d.%02d", hour, min, sec, csec);
    DebugPrintf(32, 7, 8, "SMPL LATE  : %d", play->m_Info.m_Sfreq);
    DebugPrintf(32, 8, 8, "TRACK NUM  : %d", play->m_Info.m_NumTrack);
    DebugPrintf(32, 9, 8, "PHRASE NUM : %d", play->m_Info.m_NumPhrase);
    DebugPrintf(32, 10, 8, "SONG NUM   : %d", play->m_Info.m_NumSong);
    DebugPrintf(3, 13, 13, "------ PARAMATER --------");
    if (aix->m_Track == 0) {
        DebugPrintf(3, 15, 8, "VOL      : %4d db / %3d", aix->m_Vol[aix->m_Track], aix->m_VolNo[aix->m_Track]);
        DebugPrintf(3, 16, 8, "PAN_L    : %3d", aix->m_PanL[aix->m_Track]);
        DebugPrintf(3, 17, 8, "PAN_R    : %3d", aix->m_PanR[aix->m_Track]);
        DebugPrintf(3, 18, 8, "MUTE     : %s", muteName[play->m_Mute[aix->m_Track]]);
    } else {
        DebugPrintf(3, 15, 8, "VOL[%d]   : %4d db / %3d", aix->m_Track - 1, aix->m_Vol[aix->m_Track], aix->m_VolNo[aix->m_Track]);
        DebugPrintf(3, 16, 8, "PAN_L[%d] : %3d", aix->m_Track - 1, aix->m_PanL[aix->m_Track]);
        DebugPrintf(3, 17, 8, "PAN_R[%d] : %3d", aix->m_Track - 1, aix->m_PanR[aix->m_Track]);
        DebugPrintf(3, 18, 8, "MUTE[%d]  : %s", aix->m_Track - 1, muteName[play->m_Mute[aix->m_Track]]);
    }
}
