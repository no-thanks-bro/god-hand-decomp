#include "cAdxTest.h"
#include <stdio.h>

int cAdxTest::afsMove(sdeTestMenu *menu) {
    AFS_WRK *afs = &m_Afs;

    if (afs->m_pFile == 0) {
        if (menu->m_KeyTrg & sdeTestMenu::KEY_ACTION) {
            m_Mode = 0;
        } else {
            DebugPrintf(14, 10, 14, "The AFS file is not loaded.");
            DebugPrintf(13, 12, 8, "PUSH \x01 or \x02 or \x03 or \x04 BUTTON");
        }
        return 1;
    }
    if (afs->m_Error) {
        if (menu->m_KeyTrg & sdeTestMenu::KEY_ACTION) {
            afs->m_Error = 0;
        }
    } else {
        afsCheckEnd(afs);
        if (m_Csr != AFS_CSR_ID || m_Step == AFS_STEP_SELECT) {
            if ((menu->m_KeyTrg & sdeTestMenu::KEY_CROSS) && m_Step == AFS_STEP_SELECT) {
                m_Mode = 0;
                afs->m_Stat = 0;
                return 1;
            }
            if (menu->m_KeyTrg & sdeTestMenu::KEY_CIRCLE) {
                if (menu->m_KeyOn & sdeTestMenu::KEY_R2) {
                    stopAll();
                }
                if (afsPlay(afs)) {
                    afsDisp();
                    dispCursor(24, m_Csr * 8 + 160, 0x80006060, 0xFFF8);
                    return 1;
                }
            }
            afsCheckError(afs);
            if (menu->m_KeyTrg & sdeTestMenu::KEY_SQUARE) {
                afsPause(afs);
            }
            if (menu->m_KeyTrg & sdeTestMenu::KEY_TRIANGLE) {
                afsStop(afs);
            }
            moveCursor(menu, AFS_CSR_MAX - 1);
            afsMoveTrack(menu);
        }
        afsEdit(menu);
        afsGetStat(afs);
    }
    afsDisp();
    dispCursor(24, m_Csr * 8 + 160, 0x80006060, 0xFFF8);
    return 1;
}

void cAdxTest::afsCheckEnd(AFS_WRK *afs) {
    if (afs->m_Type & AFS_WRK::PLAY_AIX) {
        aixpCheckEnd(&afs->m_AixPlay);
    } else {
        adxtCheckEnd(&afs->m_Play);
    }
}

int cAdxTest::afsPlay(AFS_WRK *afs) {
    if (afs->m_AdxfPtr[0] == 0 && afs->m_AdxfPtr[1] == 0 && afs->m_AdxfPtr[2] == 0 && afs->m_AdxfPtr[3] == 0) {
        return 1;
    }
    ADXT_WRK *play = &afs->m_Play;
    ADXT_WRK *select = &afs->m_Select;
    AIXP_WRK *aixPlay = &afs->m_AixPlay;
    AIXP_WRK *aixSelect = &afs->m_AixSelect;
    int error;

    if (afs->m_Type & AFS_WRK::PLAY_AIX) {
        aixpRelease(aixPlay, &afs->m_Pause);
    } else {
        adxtRelease(play, &afs->m_Pause);
    }
    if (afs->m_Type & AFS_WRK::SELECT_AIX) {
        error = aixpCreate(aixPlay, &afs->m_Pause);
        if (error) {
            afs->m_Error = error;
            return 1;
        }
        AIXP_SetLpSw(aixPlay->m_Aixp, 1);
        func_0032DEF8(aixPlay->m_Aixp, 1);
        func_0032DF70(aixPlay->m_Aixp, 1, 1);
        afs->m_Pause = 0;
        AIXP_Pause(aixPlay->m_Aixp, 0);
        aixPlay->m_Info.m_NumSmpl = aixSelect->m_Info.m_NumSmpl;
        aixPlay->m_Info.m_Sfreq = aixSelect->m_Info.m_Sfreq;
        aixPlay->m_Info.m_NumTrack = aixSelect->m_Info.m_NumTrack;
        aixPlay->m_Info.m_NumPhrase = aixSelect->m_Info.m_NumPhrase;
        aixPlay->m_Info.m_NumSong = aixSelect->m_Info.m_NumSong;
        afsSetVol(afs, 1);
        afsSetPan(afs, 1);
        AIXP_StartAfs(aixPlay->m_Aixp, 0xFF, m_AfsId);
        afs->m_Id = m_AfsId;
        afs->m_Type |= AFS_WRK::PLAY_AIX;
    } else {
        error = adxtCreate(play, &afs->m_Pause);
        if (error) {
            afs->m_Error = error;
            return 1;
        }
        ADXT_SetLpFlg(play->m_Adxt, 1);
        afs->m_Pause = 0;
        ADXT_Pause(play->m_Adxt, 0);
        play->m_Info.m_NumSmpl = select->m_Info.m_NumSmpl;
        play->m_Info.m_Sfreq = select->m_Info.m_Sfreq;
        play->m_Info.m_NumChan = select->m_Info.m_NumChan;
        play->m_Info.m_FmtBps = select->m_Info.m_FmtBps;
        afsSetVol(afs, 0);
        afsSetPan(afs, 0);
        ADXT_StartAfs(play->m_Adxt, 0xFF, m_AfsId);
        afs->m_Id = m_AfsId;
        afs->m_Type &= ~AFS_WRK::PLAY_AIX;
    }
    return 0;
}

void cAdxTest::afsSetVol(AFS_WRK *afs, unsigned char aix) {
    if (aix) {
        AIXP_WRK *play = &afs->m_AixPlay;

        if (afsIsMute(play)) {
            for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
                if (play->m_Mute[i + 1]) {
                    AIXP_SetOutVol(play->m_Aixp, i, VOL_MIN);
                } else {
                    AIXP_SetOutVol(play->m_Aixp, i, afs->m_Vol[i + 1]);
                }
            }
        } else {
            for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
                AIXP_SetOutVol(play->m_Aixp, i, afs->m_Vol[i + 1]);
            }
        }
    } else {
        ADXT_SetOutVol(afs->m_Play.m_Adxt, afs->m_Vol[0]);
    }
}

int cAdxTest::afsIsMute(AIXP_WRK *aixp) {
    for (int i = 0; i < aixp->m_Info.m_NumTrack; i++) {
        if (aixp->m_Mute[i + 1]) {
            return 1;
        }
    }
    return 0;
}

void cAdxTest::afsSetPan(AFS_WRK *afs, unsigned char aix) {
    if (aix) {
        AIXP_WRK *play = &afs->m_AixPlay;

        for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
            ADXT adxt = AIXP_GetAdxt(play->m_Aixp, i);
            ADXT_SetOutPan(adxt, 0, afs->m_PanL[i + 1]);
            ADXT_SetOutPan(adxt, 1, afs->m_PanR[i + 1]);
        }
    } else {
        ADXT_WRK *play = &afs->m_Play;

        ADXT_SetOutPan(play->m_Adxt, 0, afs->m_PanL[0]);
        ADXT_SetOutPan(play->m_Adxt, 1, afs->m_PanR[0]);
    }
}

void cAdxTest::afsCheckError(AFS_WRK *afs) {
    if (!(afs->m_Type & AFS_WRK::PLAY_AIX)) {
        int error = adxtCheckError(&afs->m_Play, &afs->m_Pause);
        if (error) {
            afs->m_Error = error;
        }
    }
}

void cAdxTest::afsPause(AFS_WRK *afs) {
    if (afs->m_Type & AFS_WRK::PLAY_AIX) {
        aixpPause(&afs->m_AixPlay, &afs->m_Pause);
    } else {
        adxtPause(&afs->m_Play, &afs->m_Pause);
    }
}

void cAdxTest::afsStop(AFS_WRK *afs) {
    if (afs->m_Type & AFS_WRK::PLAY_AIX) {
        aixpRelease(&afs->m_AixPlay, &afs->m_Pause);
    } else {
        adxtRelease(&afs->m_Play, &afs->m_Pause);
    }
}

void cAdxTest::afsMoveTrack(sdeTestMenu *menu) {
    AFS_WRK *afs = &m_Afs;
    int num = afsGetNumTrack(afs);

    if (menu->m_KeyRep & sdeTestMenu::KEY_L1) {
        if (afs->m_Track) {
            afs->m_Track--;
        } else {
            afs->m_Track = num;
        }
    } else if (menu->m_KeyRep & sdeTestMenu::KEY_R1) {
        if (afs->m_Track < num) {
            afs->m_Track++;
        } else {
            afs->m_Track = 0;
        }
    }
}

void cAdxTest::afsEdit(sdeTestMenu *menu) {
    switch (m_Csr) {
    case AFS_CSR_ID:
        afsEditId(menu);
        break;
    case AFS_CSR_VOL:
        afsEditVol(menu);
        break;
    case AFS_CSR_PAN_L:
    case AFS_CSR_PAN_R:
        afsEditPan(menu, m_Csr - AFS_CSR_PAN_L);
        break;
    case AFS_CSR_BALANCE:
        afsEditBalanceMute(menu);
        break;
    }
}

void cAdxTest::afsGetStat(AFS_WRK *afs) {
    int tscale;

    if (afs->m_Type & AFS_WRK::PLAY_AIX) {
        AIXP_WRK *play = &afs->m_AixPlay;

        if (play->m_Aixp) {
            afs->m_Stat = AIXP_GetStat(play->m_Aixp);
        } else {
            afs->m_Stat = -1;
        }
        if (afs->m_Stat >= 0) {
            ADXT adxt = AIXP_GetAdxt(play->m_Aixp, 0);
            if (adxt) {
                ADXT_GetTime(adxt, &play->m_Time, &tscale);
            }
        }
    } else {
        ADXT_WRK *play = &afs->m_Play;

        if (play->m_Adxt) {
            afs->m_Stat = ADXT_GetStat(play->m_Adxt);
        } else {
            afs->m_Stat = -1;
        }
        if (afs->m_Stat >= 0) {
            ADXT_GetTime(play->m_Adxt, &play->m_Time, &tscale);
            play->m_DecNumSmpl = ADXT_GetDecNumSmpl(play->m_Adxt);
            play->m_RemainTime = ADXT_GetIbufRemainTime(play->m_Adxt);
            play->m_StatRead = ADXT_GetStatRead(play->m_Adxt);
        }
    }
}

void cAdxTest::afsEditId(sdeTestMenu *menu) {
    switch (m_Step) {
    case AFS_STEP_SELECT:
        afsChangeId(menu);
        break;
    case AFS_STEP_READ:
        afsCheckRead(menu);
        break;
    case AFS_STEP_INFO:
        afsCheckInfo(menu);
        break;
    }
}

void cAdxTest::afsChangeId(sdeTestMenu *menu) {
    AFS_WRK *afs = &m_Afs;
    AFS_FILE *file = afs->m_pFile;

    if (menu->m_KeyRep & sdeTestMenu::KEY_LEFT) {
        if (m_AfsId) {
            m_AfsId--;
        } else {
            m_AfsId = file->m_FileNum - 1;
        }
    } else if (menu->m_KeyRep & sdeTestMenu::KEY_RIGHT) {
        if (m_AfsId < file->m_FileNum - 1) {
            m_AfsId++;
        } else {
            m_AfsId = 0;
        }
    } else {
        return;
    }
    afs->m_Track = 0;
    afs->m_Adxf = ADXF_OpenAfs(0xFF, m_AfsId);
    afs->m_AdxfPtr = (int *)MemAlloc(0x800, 0x40);
    if (afs->m_AdxfPtr == 0) {
        printf("Error:Memory Allocating Error!!(pTafs_Info->adxf_ptr)\n");
        afs->m_Error = 1;
        return;
    }
    ADXF_ReadNw(afs->m_Adxf, 1, afs->m_AdxfPtr);
    m_Step = AFS_STEP_READ;
}

void cAdxTest::afsCheckRead(sdeTestMenu *menu) {
    AFS_WRK *afs = &m_Afs;

    if (ADXF_GetStat(afs->m_Adxf) == ADXF_STAT_READEND) {
        if (afsReadEnd(afs)) {
            m_Step = AFS_STEP_SELECT;
        } else {
            m_Step = AFS_STEP_INFO;
        }
    }
}

void cAdxTest::afsCheckInfo(sdeTestMenu *menu) {
    if (afsGetInfo(&m_Afs)) {
        m_Step = AFS_STEP_SELECT;
    }
}

void cAdxTest::afsEditVol(sdeTestMenu *menu) {
    AFS_WRK *afs = &m_Afs;
    short add = 1;

    if (menu->m_KeyOn & sdeTestMenu::KEY_R2) {
        add = 10;
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_ANALOG_LEFT) {
        if (afs->m_Vol[afs->m_Track] >= VOL_MIN + add) {
            afs->m_Vol[afs->m_Track] -= add;
        } else {
            afs->m_Vol[afs->m_Track] = VOL_MIN;
        }
        goto vol; /* FAKE: the call written twice joins the stores in front of it */
    } else if (menu->m_KeyRep & sdeTestMenu::KEY_ANALOG_RIGHT) {
        if (afs->m_Vol[afs->m_Track] <= -add) {
            afs->m_Vol[afs->m_Track] += add;
        } else {
            afs->m_Vol[afs->m_Track] = 0;
        }
    vol:
        afs->m_VolNo[afs->m_Track] = volToNo(afs->m_Vol[afs->m_Track]);
    } else if (menu->m_KeyRep & sdeTestMenu::KEY_LEFT) {
        if (afs->m_VolNo[afs->m_Track] >= add) {
            afs->m_VolNo[afs->m_Track] -= add;
        } else {
            afs->m_VolNo[afs->m_Track] = 0;
        }
        afs->m_Vol[afs->m_Track] = deciBelTbl[afs->m_VolNo[afs->m_Track]];
    } else if (menu->m_KeyRep & sdeTestMenu::KEY_RIGHT) {
        if (afs->m_VolNo[afs->m_Track] <= VOL_NO_MAX - add) {
            afs->m_VolNo[afs->m_Track] += add;
        } else {
            afs->m_VolNo[afs->m_Track] = VOL_NO_MAX;
        }
        afs->m_Vol[afs->m_Track] = deciBelTbl[afs->m_VolNo[afs->m_Track]];
    } else {
        return;
    }
    afsChangeVol(afs);
}

void cAdxTest::afsChangeVol(AFS_WRK *afs) {
    if (afs->m_Track == 0) {
        for (int i = 0; i < TRACK_MAX; i++) {
            afs->m_VolNo[i + 1] = afs->m_VolNo[0];
            afs->m_Vol[i + 1] = afs->m_Vol[0];
        }
    }
    if (afs->m_Type & AFS_WRK::PLAY_AIX) {
        AIXP_WRK *play = &afs->m_AixPlay;

        if (play->m_Aixp) {
            if (afs->m_Track) {
                if (!play->m_Mute[afs->m_Track]) {
                    AIXP_SetOutVol(play->m_Aixp, afs->m_Track - 1, afs->m_Vol[afs->m_Track]);
                }
            } else {
                for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
                    if (!play->m_Mute[i + 1]) {
                        AIXP_SetOutVol(play->m_Aixp, i, afs->m_Vol[afs->m_Track]);
                    }
                }
            }
        }
    } else {
        if (afs->m_Play.m_Adxt) {
            ADXT_SetOutVol(afs->m_Play.m_Adxt, afs->m_Vol[0]);
        }
    }
}

void cAdxTest::afsEditPan(sdeTestMenu *menu, unsigned char ch) {
    AFS_WRK *afs = &m_Afs;
    short *pan;

    if (ch) {
        pan = &afs->m_PanR[afs->m_Track];
    } else {
        pan = &afs->m_PanL[afs->m_Track];
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_LEFT) {
        if (*pan == PAN_AUTO) {
            *pan = PAN_RIGHT;
        } else if (*pan > PAN_LEFT) {
            (*pan)--;
        } else {
            *pan = PAN_AUTO;
        }
        afsChangePan(afs, ch);
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_RIGHT) {
        if (*pan == PAN_AUTO) {
            *pan = PAN_LEFT;
        } else if (*pan < PAN_RIGHT) {
            (*pan)++;
        } else {
            *pan = PAN_AUTO;
        }
        afsChangePan(afs, ch);
    }
}

void cAdxTest::afsChangePan(AFS_WRK *afs, unsigned char ch) {
    short *pan;
    int no;

    if (ch) {
        pan = afs->m_PanR;
        no = 1;
    } else {
        pan = afs->m_PanL;
        no = 0;
    }
    if (afs->m_Track == 0) {
        for (int i = 0; i < TRACK_MAX; i++) {
            pan[i + 1] = pan[0];
        }
    } else if (afsIsSamePan(afs, ch)) {
        pan[0] = pan[afs->m_Track];
    }
    if (afs->m_Type & AFS_WRK::PLAY_AIX) {
        AIXP_WRK *play = &afs->m_AixPlay;

        if (play->m_Aixp) {
            if (afs->m_Track) {
                ADXT_SetOutPan(AIXP_GetAdxt(play->m_Aixp, afs->m_Track - 1), no, pan[afs->m_Track]);
            } else {
                for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
                    ADXT_SetOutPan(AIXP_GetAdxt(play->m_Aixp, i), no, pan[i + 1]);
                }
            }
        }
    } else {
        if (afs->m_Play.m_Adxt) {
            ADXT_SetOutPan(afs->m_Play.m_Adxt, no, pan[0]);
        }
    }
}

int cAdxTest::afsIsSamePan(AFS_WRK *afs, unsigned char ch) {
    short *pan = ch ? afs->m_PanR : afs->m_PanL;

    for (int i = 0; i < afs->m_AixPlay.m_Info.m_NumTrack; i++) {
        if (i != afs->m_Track - 1 && pan[i + 1] != pan[afs->m_Track]) {
            return 0;
        }
    }
    return 1;
}

void cAdxTest::afsEditBalanceMute(sdeTestMenu *menu) {
    AFS_WRK *afs = &m_Afs;

    if (afs->m_Type & AFS_WRK::PLAY_AIX) {
        if (m_Afs.m_AixPlay.m_Aixp) {
            afsEditMute(menu);
            return;
        }
    } else {
        if (m_Afs.m_Play.m_Adxt) {
            afsEditBalance(menu);
            return;
        }
    }
    if (afs->m_Type & AFS_WRK::SELECT_AIX) {
        afsEditMute(menu);
    } else {
        afsEditBalance(menu);
    }
}

void cAdxTest::afsEditBalance(sdeTestMenu *menu) {
    ADXT_WRK *play = &m_Afs.m_Play;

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

void cAdxTest::afsEditMute(sdeTestMenu *menu) {
    AFS_WRK *afs = &m_Afs;
    AIXP_WRK *play = &m_Afs.m_AixPlay;
    AIXP_WRK *select = &m_Afs.m_AixSelect;

    if (menu->m_KeyTrg & (sdeTestMenu::KEY_LEFT | sdeTestMenu::KEY_RIGHT)) {
        play->m_Mute[afs->m_Track] ^= 1;
        select->m_Mute[afs->m_Track] ^= 1;
        if (afs->m_Track == 0) {
            for (int i = 0; i < TRACK_MAX; i++) {
                play->m_Mute[i + 1] = play->m_Mute[afs->m_Track];
                select->m_Mute[i + 1] = select->m_Mute[afs->m_Track];
            }
        } else if (afsIsSameMute(afs)) {
            play->m_Mute[0] = play->m_Mute[afs->m_Track];
            select->m_Mute[0] = select->m_Mute[afs->m_Track];
        }
        if (play->m_Aixp) {
            if (afs->m_Track) {
                if (play->m_Mute[afs->m_Track]) {
                    AIXP_SetOutVol(play->m_Aixp, afs->m_Track - 1, VOL_MIN);
                } else {
                    AIXP_SetOutVol(play->m_Aixp, afs->m_Track - 1, afs->m_Vol[afs->m_Track]);
                }
            } else {
                if (play->m_Mute[afs->m_Track]) {
                    for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
                        AIXP_SetOutVol(play->m_Aixp, i, VOL_MIN);
                    }
                } else {
                    for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
                        AIXP_SetOutVol(play->m_Aixp, i, afs->m_Vol[i + 1]);
                    }
                }
            }
        }
    }
}

int cAdxTest::afsIsSameMute(AFS_WRK *afs) {
    AIXP_WRK *play = &afs->m_AixPlay;

    for (int i = 0; i < play->m_Info.m_NumTrack; i++) {
        if (i != afs->m_Track - 1 && play->m_Mute[i + 1] != play->m_Mute[afs->m_Track]) {
            return 0;
        }
    }
    return 1;
}

const char *afsKindName[] = { "[ADX]", "[AIX]" };

void cAdxTest::afsDisp() {
    AFS_WRK *afs = &m_Afs;
    AFS_FILE *file = afs->m_pFile;
    const char *name;

    DebugPrintf(17, 3, 13, "-- AFS PLAY MODE --");
    DebugPrintf(3, 5, 8, "AFS : %s", m_AfsName.c_str());
    afsDispStat(afs);
    DebugPrintf(3, 7, 13, "< PREVIEW INFO >");
    if (afs->m_Type & AFS_WRK::PLAY_AIX) {
        name = afsKindName[1];
    } else {
        name = afsKindName[0];
    }
    DebugPrintf(3, 8, 8, "ID         : %d   %s", afs->m_Id, name);
    afsDispPlay(afs);
    DebugPrintf(3, 14, 13, "< SELECT INFO >");
    if (afs->m_Type & AFS_WRK::SELECT_AIX) {
        name = afsKindName[1];
    } else {
        name = afsKindName[0];
    }
    DebugPrintf(3, 15, 8, "ID         : %d   %s", m_AfsId, name);
    afsDispSelect(afs);
    DebugPrintf(3, 18, 13, "------ PARAMATER --------");
    DebugPrintf(3, 20, 8, "AFS_ID    : %d / %d", m_AfsId, file->m_FileNum);
    afsDispParam(afs);
    afsDispBalanceMute(afs);
}

char afsEmptyName[] = "EMPTY";

void cAdxTest::afsDispStat(AFS_WRK *afs) {
    const char *name = afsEmptyName;
    int color;
    int error;

    if (afs->m_Type & AFS_WRK::PLAY_AIX) {
        switch (afs->m_Stat) {
        case -1:
            if (afs->m_Error) {
                if (afs->m_Error == 1) {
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
        if (afs->m_Stat >= 0) {
            name = aixpStatName[afs->m_Stat];
        }
    } else {
        switch (afs->m_Stat) {
        case -1:
            if (afs->m_Error) {
                DebugPrintf(15, 22, 14, adxtErrorName[afs->m_Error - 1]);
                DebugPrintf(19, 23, 8, "Press \x01,\x02,\x03,\x04 key.");
            }
        case ADXT_STAT_STOP:
        case ADXT_STAT_PLAYEND:
            color = 15;
            break;
        case ADXT_STAT_ERROR:
            color = 10;
            error = ADXT_GetErrCode(afs->m_Play.m_Adxt);
            DebugPrintf(20, 7, 13, "e_code = %d", error);
            break;
        default:
            color = 13;
            break;
        }
        if (afs->m_Stat >= 0) {
            name = adxtStatName[afs->m_Stat];
        }
    }
    DebugPrintf(3, 12, 8, "STATUS     :");
    DebugPrintf(16, 12, color, "%s", name);
    DebugPrintf(24, 12, 14, pauseName[afs->m_Pause]);
}

void cAdxTest::afsDispPlay(AFS_WRK *afs) {
    int num;
    int sfreq;
    int time;
    int hour;
    int min;
    int sec;
    int csec;

    if (afs->m_Type & AFS_WRK::PLAY_AIX) {
        AIXP_WRK *play = &afs->m_AixPlay;

        num = play->m_Info.m_NumSmpl;
        sfreq = play->m_Info.m_Sfreq;
        time = play->m_Time;
        DebugPrintf(32, 8, 8, "TRACK NUM  : %d", play->m_Info.m_NumTrack);
        DebugPrintf(32, 9, 8, "PHRASE NUM : %d", play->m_Info.m_NumPhrase);
        DebugPrintf(32, 10, 8, "SONG NUM   : %d", play->m_Info.m_NumSong);
    } else {
        ADXT_WRK *play = &afs->m_Play;
        char text[256];

        num = play->m_Info.m_NumSmpl;
        sfreq = play->m_Info.m_Sfreq;
        time = play->m_Time;
        smplToTime(sfreq, play->m_DecNumSmpl, &hour, &min, &sec, &csec);
        DebugPrintf(3, 11, 8, "DEC TIME   : %d:%02d:%02d.%02d", hour, min, sec, csec);
        DebugPrintf(32, 8, 8, "CHN NUM    : %d", play->m_Info.m_NumChan);
        DebugPrintf(32, 9, 8, "FMT BPS    : %d", play->m_Info.m_FmtBps);
        sprintf(text, "R_TIME     : %.4g", play->m_RemainTime);
        DebugPrintf(32, 10, 8, "%s", text);
        DebugPrintf(32, 11, 8, "R_STATUS   : %d", play->m_StatRead);
    }
    smplToTime(sfreq, num, &hour, &min, &sec, &csec);
    DebugPrintf(3, 9, 8, "TOTAL TIME : %d:%02d:%02d.%02d", hour, min, sec, csec);
    smplToTime(sfreq, time, &hour, &min, &sec, &csec);
    DebugPrintf(3, 10, 8, "TIME       : %d:%02d:%02d.%02d", hour, min, sec, csec);
    DebugPrintf(32, 7, 8, "SMPL LATE  : %d", sfreq);
}

void cAdxTest::afsDispSelect(AFS_WRK *afs) {
    int num;
    int sfreq;
    int hour;
    int min;
    int sec;
    int csec;

    if (afs->m_Type & AFS_WRK::SELECT_AIX) {
        AIXP_WRK *select = &afs->m_AixSelect;

        num = select->m_Info.m_NumSmpl;
        sfreq = select->m_Info.m_Sfreq;
        DebugPrintf(32, 15, 8, "TRACK NUM  : %d", select->m_Info.m_NumTrack);
        DebugPrintf(32, 16, 8, "PHRASE NUM : %d", select->m_Info.m_NumPhrase);
        DebugPrintf(32, 17, 8, "SONG NUM   : %d", select->m_Info.m_NumSong);
    } else {
        ADXT_WRK *select = &afs->m_Select;

        num = select->m_Info.m_NumSmpl;
        sfreq = select->m_Info.m_Sfreq;
        DebugPrintf(32, 15, 8, "CHN NUM    : %d", select->m_Info.m_NumChan);
        DebugPrintf(32, 16, 8, "FMT BPS    : %d", select->m_Info.m_FmtBps);
    }
    smplToTime(sfreq, num, &hour, &min, &sec, &csec);
    DebugPrintf(3, 16, 8, "TOTAL TIME : %d:%02d:%02d.%02d", hour, min, sec, csec);
    DebugPrintf(32, 14, 8, "SMPL LATE  : %d", sfreq);
}

void cAdxTest::afsDispParam(AFS_WRK *afs) {
    if (afs->m_Type & AFS_WRK::PLAY_AIX) {
        if (afs->m_AixPlay.m_Aixp) {
            afsDispVolPan(afs, afs->m_Track);
            return;
        }
    } else {
        if (afs->m_Play.m_Adxt) {
            afsDispVolPan(afs, 0);
            return;
        }
    }
    if (afs->m_Type & AFS_WRK::SELECT_AIX) {
        afsDispVolPan(afs, afs->m_Track);
    } else {
        afsDispVolPan(afs, 0);
    }
}

void cAdxTest::afsDispVolPan(AFS_WRK *afs, unsigned char track) {
    if (track == 0) {
        DebugPrintf(3, 21, 8, "VOL       : %4d db / %3d", afs->m_Vol[0], afs->m_VolNo[0]);
        DebugPrintf(3, 22, 8, "PAN_L     : %3d", afs->m_PanL[0]);
        DebugPrintf(3, 23, 8, "PAN_R     : %3d", afs->m_PanR[0]);
    } else {
        DebugPrintf(3, 21, 8, "VOL[%d]    : %4d db / %3d", track - 1, afs->m_Vol[track], afs->m_VolNo[track]);
        DebugPrintf(3, 22, 8, "PAN_L[%d]  : %3d", track - 1, afs->m_PanL[track]);
        DebugPrintf(3, 23, 8, "PAN_R[%d]  : %3d", track - 1, afs->m_PanR[track]);
    }
}

void cAdxTest::afsDispBalanceMute(AFS_WRK *afs) {
    if (afs->m_Type & AFS_WRK::PLAY_AIX) {
        AIXP_WRK *play = &afs->m_AixPlay;

        if (play->m_Aixp) {
            afsDispMute(afs, play);
            return;
        }
    } else {
        ADXT_WRK *play = &afs->m_Play;

        if (play->m_Adxt) {
            afsDispBalance(play->m_Balance);
            return;
        }
    }
    if (afs->m_Type & AFS_WRK::SELECT_AIX) {
        afsDispMute(afs, &afs->m_AixSelect);
    } else {
        afsDispBalance(afs->m_Select.m_Balance);
    }
}

void cAdxTest::afsDispBalance(int balance) {
    DebugPrintf(3, 24, 8, "BALANCE   : %d", balance);
}

void cAdxTest::afsDispMute(AFS_WRK *afs, AIXP_WRK *aixp) {
    if (afs->m_Track) {
        DebugPrintf(3, 24, 8, "MUTE[%d]   : %s", afs->m_Track - 1, muteName[aixp->m_Mute[afs->m_Track]]);
    } else {
        DebugPrintf(3, 24, 8, "MUTE      : %s", muteName[aixp->m_Mute[afs->m_Track]]);
    }
}

void cAdxTest::afsRelease() {
    AFS_WRK *afs = &m_Afs;

    afsStop(afs);
    if (afs->m_pFile) {
        MemFree(afs->m_pFile);
        afs->m_pFile = 0;
    }
}
