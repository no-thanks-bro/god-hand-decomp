#include "include_asm.h"
#include "sde_iss.h"
#include "sde_system.h"

INCLUDE_ASM(SdeIssReqMain);

INCLUDE_ASM(SdeIssReqPlay);

void SdeChannelInit(SDE_CHANNEL *ch, SDE_ISS_REQ *req) {
    ch->m_BeFlag = req->m_BeFlag;
    ch->m_Type = req->m_Type;
    ch->m_Kind = req->m_Kind;
    ch->m_FrameCnt = 0;
    ch->m_SndId = req->m_SndId;
    ch->field_0x14 = req->field_0x08;
    ch->field_0x18 = req->field_0x12;
    ch->m_BlkNo = req->m_Tbl.m_BlkNo;
    ch->m_ReqNo = req->m_Tbl.m_ReqNo;
    ch->m_Prio = req->m_Tbl.m_Prio;
    ch->field_0x06 = req->field_0x48;
}

void SdeVoiceInit(SDE_VOICE *voice, SDE_ISS_REQ *req) {
    voice->m_BeFlag = req->m_BeFlag;
    voice->m_Type = req->m_Type;
    voice->m_Kind = req->m_Kind;
    voice->m_SetFlag = 0;
    voice->m_FrameCnt = 0;
    voice->m_SndId = req->m_SndId;
    voice->field_0x14 = req->field_0x08;
    voice->field_0x18 = req->field_0x12;
    voice->field_0x1a = req->field_0x14;
    voice->m_BlkNo = req->m_Tbl.m_BlkNo;
    voice->m_ReqNo = req->m_Tbl.m_ReqNo;
    voice->field_0x20 = req->m_Tbl.field_0x04;
    voice->m_Flag = req->m_Tbl.m_Flag;
    voice->field_0x24 = req->field_0x16;
}

void SdeVoiceInitVol(SDE_VOICE *voice, SDE_ISS_REQ *req) {
    voice->m_Fade.m_Vol = SDE_FADE_VOL_MAX;
    voice->m_Fade.m_End = 0;
    voice->m_Fade.m_Spd = 0;
    voice->m_Fade.m_Time = 0;
    voice->m_SteVol = req->m_Tbl.m_SteVol;
    voice->m_SrdVol = req->m_Tbl.m_SrdVol;
    if (req->m_Kind & SDE_VOICE_KIND_LONG) {
        func_0037C6A0(voice);
    }
    voice->m_ReqSteVol = req->m_SteVol;
    voice->m_ReqSrdVol = req->m_SrdVol;
    SdeVoiceCalcVol(voice);
}

void SdeVoiceInitPan(SDE_VOICE *voice, SDE_ISS_REQ *req) {
    voice->m_StePan = req->m_Tbl.m_StePan;
    voice->m_SrdDir = req->m_Tbl.m_SrdDir;
    voice->m_ReqPan = req->m_Pan;
    SdeVoiceCalcPan(voice);
}

void SdeVoiceInitPitch(SDE_VOICE *voice, SDE_ISS_REQ *req) {
    voice->m_PitchRnd = SdePitchRand(&req->m_Tbl);
    voice->m_PitchAdd = req->m_Tbl.m_PitchAdd;
    voice->m_ReqPitch = req->m_Pitch;
    SdeVoiceCalcPitch(voice);
}

int SdeIssReqCtrl(SDE_ISS_REQ *req) {
    if (req->m_Ctrl == 0) {
        if (req->m_Time == 0) {
            SdeIssReqStop(req);
        } else {
            SdeIssReqFadeOut(req);
        }
    } else {
        SdeIssReqParam(req);
    }
    return 0;
}

INCLUDE_ASM(SdeIssReqStop);

INCLUDE_ASM(SdeIssReqFadeOut);

void SdeIssReqParam(SDE_ISS_REQ *req) {
    SDE_VOICE *voice = Sde_voice;

    for (int i = 0; i < SDE_VOICE_MAX; i++, voice++) {
        if (voice->m_BeFlag && (voice->m_Kind & req->m_Kind) && voice->m_SndId == req->m_SndId) {
            unsigned short flag = req->m_Tbl.m_SetFlag;

            if (flag & 1) {
                SdeVoiceSetVol(voice, req, 1);
            }
            if (flag & 2) {
                SdeVoiceSetVol(voice, req, 2);
            }
            if ((req->m_Kind & SDE_VOICE_KIND_LONG) && (flag & (1 | 2))) {
                func_0037C6A0(voice);
            }
            if (flag & 4) {
                SdeVoiceSetPan(voice, req, 4);
            }
            if (flag & 8) {
                SdeVoiceSetPitch(voice, req, 8);
            }
        }
    }
}

void SdeVoiceSetVol(SDE_VOICE *voice, SDE_ISS_REQ *req, unsigned short bit) {
    if (bit == 2) {
        voice->m_SrdVol = req->m_Tbl.m_SrdVol;
    } else {
        voice->m_SteVol = req->m_Tbl.m_SteVol;
    }
    voice->m_SetFlag |= SDE_VOICE::SET_VOL | SDE_VOICE::SET_OUT;
}

void SdeVoiceSetPan(SDE_VOICE *voice, SDE_ISS_REQ *req, unsigned short bit) {
    voice->m_StePan = req->m_Tbl.m_StePan;
    voice->m_SrdDir = req->m_Tbl.m_SrdDir;
    voice->m_SetFlag |= SDE_VOICE::SET_PAN | SDE_VOICE::SET_OUT;
}

void SdeVoiceSetPitch(SDE_VOICE *voice, SDE_ISS_REQ *req, unsigned short bit) {
    voice->m_PitchAdd = req->m_Tbl.m_PitchAdd;
    voice->m_SetFlag |= SDE_VOICE::SET_PITCH;
}

INCLUDE_ASM(func_0037C630);

INCLUDE_ASM(func_0037C6A0);

INCLUDE_ASM(func_0037C720);

INCLUDE_ASM(SdeVoiceStatGet);

void SdeChannelCount() {
    SDE_CHANNEL *ch = Sde_channel;

    for (int i = 0; i < SDE_VOICE_MAX; i++, ch++) {
        if (ch->m_BeFlag && ch->m_FrameCnt != 0xFFFFFFFF) {
            ch->m_FrameCnt++;
        }
    }
}

INCLUDE_ASM(func_0037CAE0);

void SdeVoiceFade(SDE_VOICE *voice) {
    if (voice->m_BeFlag & SDE_VOICE::BE_FADE) {
        if (voice->m_Fade.m_Vol == voice->m_Fade.m_End) {
            voice->m_BeFlag |= SDE_VOICE::BE_FADE_END;
            SdeVoiceStop(voice);
        } else {
            func_00378070(&voice->m_Fade);
            voice->m_SetFlag |= SDE_VOICE::SET_VOL | SDE_VOICE::SET_OUT;
        }
    }
}

INCLUDE_ASM(func_0037CCE0);

INCLUDE_ASM(SdeVoiceOutSet);

SDE_CHANNEL *SdeChannelGet(SDE_ISS_TBL *tbl) {
    SDE_CHANNEL *ch = &Sde_channel[tbl->m_ChNo];

    if (ch->m_BeFlag) {
        return 0;
    }
    return ch;
}

INCLUDE_ASM(func_0037CF00);

SDE_CHANNEL *SdeChannelSearchId(int id) {
    SDE_CHANNEL *ch = Sde_channel;

    for (int i = 0; i < SDE_VOICE_MAX; i++, ch++) {
        if (ch->m_BeFlag && ch->m_SndId == id) {
            return ch;
        }
    }
    return 0;
}

INCLUDE_ASM(func_0037D0A8);

SDE_CHANNEL *SdeChannelSearchBlk(unsigned short blk) {
    SDE_CHANNEL *ch = Sde_channel;

    for (int i = 0; i < SDE_VOICE_MAX; i++, ch++) {
        if (ch->m_BeFlag && ch->m_BlkNo == blk) {
            return ch;
        }
    }
    return 0;
}

INCLUDE_ASM(SdeChannelFree);

INCLUDE_ASM(SdeIssReqGet);

INCLUDE_ASM(SdeIssReqSearchId);

INCLUDE_ASM(SdeIssReqSearchBlk);

INCLUDE_ASM(func_0037D298);

INCLUDE_ASM(SdeVoiceGetAny);

SDE_VOICE *SdeVoiceGetCore(signed char ch) {
    int top = ch / SDE_VOICE_CORE * SDE_VOICE_CORE;
    int num = SDE_VOICE_CORE;

    if (top == SDE_VOICE_HARD) {
        num = SDE_VOICE_LONG;
    }
    for (int i = 0; i < num; i++) {
        SDE_VOICE *voice = &Sde_voice[top + i];

        if (voice->m_BeFlag == 0) {
            return voice;
        }
    }
    return 0;
}

SDE_VOICE *SdeVoiceGetCh(signed char ch) {
    SDE_VOICE *voice = &Sde_voice[ch];

    if (voice->m_BeFlag) {
        return 0;
    }
    return voice;
}

INCLUDE_ASM(SdeVoiceClear);

INCLUDE_ASM(SdeVoiceCalcVol);

INCLUDE_ASM(func_0037D558);

INCLUDE_ASM(SdeVoiceCalcPan);

INCLUDE_ASM(SdeVoiceCalcPitch);

INCLUDE_ASM(SdePitchRand);

INCLUDE_ASM(SdeVoiceStop);

void SdeVoiceFadeOut(SDE_VOICE *voice, short time) {
    if (voice->m_FrameCnt == 0) {
        if (voice->m_Kind & SDE_VOICE_KIND_LONG) {
            SdeVoiceStop(voice);
            return;
        }
        if (voice->m_BeFlag & SDE_VOICE::BE_PLAY) {
            if (voice->m_pChannel && voice->m_pChannel->m_FrameCnt == 0) {
                SdeChannelFree(voice);
                SdeVoiceClear(voice);
                return;
            }
        } else {
            SdeVoiceStop(voice);
        }
    }
    if (time == 0) {
        voice->m_BeFlag |= SDE_VOICE::BE_FADE_END;
        SdeVoiceStop(voice);
    } else if (time == -1) {
        SdeVoiceStop(voice);
    } else if (voice->m_Fade.m_Vol) {
        voice->m_Fade.m_Time = time;
        voice->m_Fade.m_End = 0;
        func_00378020(&voice->m_Fade);
        voice->m_BeFlag |= SDE_VOICE::BE_FADE;
    }
}

INCLUDE_ASM(SdeVoiceReset);

INCLUDE_ASM(func_0037DA28);

INCLUDE_ASM(func_0037DC88);

INCLUDE_ASM(func_0037E128);

INCLUDE_ASM(func_0037E200);

INCLUDE_ASM(func_0037E368);

INCLUDE_ASM(func_0037E488);

INCLUDE_ASM(func_0037E4C0);

INCLUDE_ASM(func_0037E670);

INCLUDE_ASM(func_0037E8D8);

INCLUDE_ASM(func_0037E908);

INCLUDE_ASM(func_0037EDA8);

INCLUDE_ASM(func_0037F0E0);

INCLUDE_ASM(func_0037F4F8);

INCLUDE_ASM(func_0037FAC8);

INCLUDE_ASM(func_0037FB70);

INCLUDE_ASM(func_0037FC28);

INCLUDE_ASM(func_0037FCC8);

INCLUDE_ASM(afsReadEnd__8cAdxTestPQ28cAdxTest7AFS_WRK);

INCLUDE_ASM(func_0037FE40);

INCLUDE_ASM(afsGetInfo__8cAdxTestPQ28cAdxTest7AFS_WRK);

INCLUDE_ASM(func_0037FF98);

INCLUDE_ASM(func_00380048);

INCLUDE_ASM(func_00380138);

INCLUDE_ASM(func_00380280);

INCLUDE_ASM(func_00380638);

INCLUDE_ASM(dispCursor__8cAdxTestssUiUi);

INCLUDE_ASM(func_003806D8);

INCLUDE_ASM(smplToTime__8cAdxTestiiPiN33);

INCLUDE_ASM(volToNo__8cAdxTests);

INCLUDE_ASM(func_00380870);
