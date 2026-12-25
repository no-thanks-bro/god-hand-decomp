#include "math.h"
#include "include_asm.h"
#include "sde_iss.h"
#include "sde_player.h"
#include "sde_system.h"

void SdeIssReqMain() {
    for (int i = 0; i < SDE_ISS_REQ_MAX; i++) {
        SDE_ISS_REQ *req = &Sde_iss_req[i];

        if (req->m_BeFlag) {
            if (req->m_Type & SDE_ISS_REQ::TYPE_CTRL) {
                SdeIssReqCtrl(req);
            } else {
                SdeIssReqPlay(req);
            }
            req->m_BeFlag = 0;
        }
    }
}

int SdeIssReqPlay(SDE_ISS_REQ *req) {
    SDE_CHANNEL *ch;
    SDE_VOICE *voice;
    int no = 0;

    if (req->m_Kind & SDE_KIND_ISS) {
        ch = SdeChannelGetPrio(&req->m_Tbl);
    } else {
        ch = SdeChannelGet(&req->m_Tbl);
    }
    if (ch == 0) {
        return -1;
    }
    voice = SdeVoiceGet(req->m_Tbl.m_ChNo);
    if (voice == 0) {
        return -1;
    }
    SdeChannelInit(ch, req);
    SdeVoiceInit(voice, req);
    ch->m_pVoice = voice;
    voice->m_pChannel = ch;
    SdeVoiceInitVol(voice, req);
    SdeVoiceInitPan(voice, req);
    SdeVoiceInitPitch(voice, req);
    if (req->m_Kind & SDE_VOICE_KIND_LONG) {
        for (int i = 0; i < SDE_VOICE_LONG; i++) {
            if (&Sde_channel[SDE_VOICE_HARD + i] == ch) {
                break;
            }
            no++;
        }
        if (no >= SDE_VOICE_LONG) {
            SdeChannelFree(voice);
            SdeVoiceClear(voice);
            return -1;
        }
        ch->m_No = no;
        voice->m_No = no;
        if (Sde_long_hed[req->m_Tbl.m_BlkNo] == 0) {
            return 0;
        }
        if (Sde_player[voice->m_No].setFile(req->m_Tbl.m_BlkNo + SDE_LONG_AFS, Sde_long_hed[req->m_Tbl.m_BlkNo], SdeIssReqSrdGet(req)) == 0) {
            SdeChannelFree(voice);
            SdeVoiceClear(voice);
            return -1;
        }
        if (Sde_player[voice->m_No].play(req->m_LongNo) == 0) {
            SdeChannelFree(voice);
            SdeVoiceClear(voice);
            return -1;
        }
        Sde_player[voice->m_No].setVol((short)voice->m_OutVol >> 8, SDE_PLAYER::CH_ALL);
        Sde_player[voice->m_No].setOutVol((short)voice->m_OutVol >> 8, SDE_PLAYER::CH_ALL);
        Sde_player[voice->m_No].setPitch(1.0f, 0.0f, SDE_PLAYER::CH_ALL);
        SdeVoiceLongPan(voice);
    } else {
        SdeVoiceCalcOut(voice);
    }
    return 0;
}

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
    ch->m_LongNo = req->m_LongNo;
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
    voice->m_SsqFlag = req->m_SsqFlag;
}

void SdeVoiceInitVol(SDE_VOICE *voice, SDE_ISS_REQ *req) {
    voice->m_Fade.m_Vol = SDE_FADE_VOL_MAX;
    voice->m_Fade.m_End = 0;
    voice->m_Fade.m_Spd = 0;
    voice->m_Fade.m_Time = 0;
    voice->m_SteVol = req->m_Tbl.m_SteVol;
    voice->m_SrdVol = req->m_Tbl.m_SrdVol;
    if (req->m_Kind & SDE_VOICE_KIND_LONG) {
        SdeVoiceLongVol(voice);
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

void SdeIssReqStop(SDE_ISS_REQ *req) {
    for (int i = 0; i < SDE_VOICE_MAX; i++) {
        if (Sde_voice[i].m_BeFlag && (Sde_voice[i].m_Kind & req->m_Kind)) {
            if (req->m_SndId == 0 || Sde_voice[i].m_SndId == req->m_SndId) {
                SdeVoiceFadeOut(&Sde_voice[i], req->m_Time);
                if (req->m_SndId) {
                    break;
                }
            }
        }
    }
}

void SdeIssReqFadeOut(SDE_ISS_REQ *req) {
    for (int i = 0; i < SDE_VOICE_MAX; i++) {
        if (Sde_channel[i].m_BeFlag && (Sde_channel[i].m_Kind & req->m_Kind)) {
            if (req->m_SndId == 0 || Sde_channel[i].m_SndId == req->m_SndId) {
                SdeVoiceFadeOut(Sde_channel[i].m_pVoice, req->m_Time);
                if (req->m_SndId) {
                    break;
                }
            }
        }
    }
}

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
                SdeVoiceLongVol(voice);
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

int SdeIssReqSrdGet(SDE_ISS_REQ *req) {
    if (Sde_long_hed[req->m_Tbl.m_BlkNo]->m_pTbl->m_SrdType >= SDE_LONG_TBL::SRD_MAX) {
        return 0;
    }
    if (Sde_system.m_OutMode == SDE_SYSTEM_WORK::OUT_SURROUND) {
        return !(req->m_Tbl.m_Attr & SDE_ISS_TBL::ATTR_NO_SRD_DPL);
    }
    return !(req->m_Tbl.m_Attr & SDE_ISS_TBL::ATTR_NO_SRD);
}

void SdeVoiceLongVol(SDE_VOICE *voice) {
    SDE_CHANNEL *ch = voice->m_pChannel;
    SDE_LONG_HED *hed = Sde_long_hed[ch->m_BlkNo];

    if (hed) {
        SDE_LONG_TBL *tbl = &hed->m_pTbl[ch->m_LongNo];

        voice->m_SteVol = tbl->m_Vol * voice->m_SteVol / 127;
        voice->m_SrdVol = tbl->m_Vol * voice->m_SrdVol / 127;
    }
}

void SdeVoiceLongPan(SDE_VOICE *voice) {
    int srd = Sde_player[voice->m_No].isSrd();
    int num = Sde_player[voice->m_No].getChNum();

    for (int i = 0; i < num; i++) {
        if (Sde_system.m_OutMode == SDE_SYSTEM_WORK::OUT_MONO) {
            if (srd) {
                Sde_player[voice->m_No].setPos(0, -SDE_PLAYER::POS_MAX);
            } else {
                Sde_player[voice->m_No].setPan(0, i);
            }
        } else if (srd) {
            float x = -cosf(voice->m_SrdDir * 3.1415927f / 180.0f) * SDE_PLAYER::POS_MAX;
            float y = -sinf(voice->m_SrdDir * 3.1415927f / 180.0f) * SDE_PLAYER::POS_MAX;

            Sde_player[voice->m_No].setPos((int)x, (int)y);
        } else if (num >= 2) {
            if (i == 0) {
                Sde_player[voice->m_No].setPan(SDE_PLAYER::PAN_LEFT, 0);
            } else {
                Sde_player[voice->m_No].setPan(SDE_PLAYER::PAN_RIGHT, i);
            }
        } else {
            int pan = voice->m_StePan / 4;

            if (pan >= 16) {
                pan -= 16;
            } else {
                pan -= 15;
            }
            Sde_player[voice->m_No].setPan(pan, i);
        }
    }
}

void SdeVoiceStatGet() {
    int i;

    for (i = 0; i < SDE_VOICE_HARD; i++) {
        SDE_VOICE *voice = &Sde_voice[i];
        SDE_VOICE_STAT *stat = &Sde_voice_stat[i];

        if (voice->m_BeFlag && stat->m_SndId == voice->m_SndId) {
            if (stat->m_Stat & SDE_VOICE_STAT::STAT_WAIT) {
                if (!(voice->m_BeFlag & SDE_VOICE::BE_WAIT)) {
                    voice->m_BeFlag |= SDE_VOICE::BE_WAIT;
                }
            } else {
                if (voice->m_BeFlag & SDE_VOICE::BE_WAIT) {
                    voice->m_BeFlag &= ~SDE_VOICE::BE_WAIT;
                }
                if (!(stat->m_Stat & SDE_VOICE_STAT::STAT_PLAY)) {
                    if (stat->m_Stat & SDE_VOICE_STAT::STAT_STOP) {
                        SdeChannelFree(voice);
                        SdeVoiceClear(voice);
                    }
                } else {
                    if (!(voice->m_BeFlag & SDE_VOICE::BE_PLAY)) {
                        voice->m_BeFlag |= SDE_VOICE::BE_PLAY;
                    }
                    if (stat->m_Stat & SDE_VOICE_STAT::STAT_END) {
                        SdeChannelFree(voice);
                        SdeVoiceClear(voice);
                    } else {
                        voice->m_FrameCnt++;
                    }
                }
            }
        }
    }
    for (; i < SDE_VOICE_MAX; i++) {
        SDE_VOICE *voice = &Sde_voice[i];

        if (voice->m_BeFlag) {
            if (!(voice->m_BeFlag & SDE_VOICE::BE_PLAY)) {
                voice->m_BeFlag |= SDE_VOICE::BE_PLAY;
            }
            voice->m_FrameCnt++;
        }
    }
}

void SdeChannelCount() {
    SDE_CHANNEL *ch = Sde_channel;

    for (int i = 0; i < SDE_VOICE_MAX; i++, ch++) {
        if (ch->m_BeFlag && ch->m_FrameCnt != 0xFFFFFFFF) {
            ch->m_FrameCnt++;
        }
    }
}

void SdeVoiceMain() {
    unsigned char iss = 0;
    unsigned char str = 0;
    unsigned char ssq = 0;
    SDE_SYSTEM_WORK *sys = &Sde_system;

    for (int i = 0; i < SDE_VOICE_MAX; i++) {
        SDE_VOICE *voice = &Sde_voice[i];

        if (voice->m_BeFlag) {
            if (voice->m_Kind & SDE_VOICE_KIND_LONG) {
                switch (Sde_player[voice->m_No].getStat()) {
                case SDE_PLAYER::STAT_ERROR:
                    Sde_player[voice->m_No].stop();
                    Sde_player[voice->m_No].release();
                case SDE_PLAYER::STAT_NONE:
                    SdeChannelFree(voice);
                    SdeVoiceClear(voice);
                    break;
                default:
                    SdeVoiceFade(voice);
                    SdeVoiceCalc(voice);
                    iss++;
                    break;
                }
            } else {
                SdeVoiceFade(voice);
                SdeVoiceCalc(voice);
                if (voice->m_Kind & SDE_KIND_ISS) {
                    iss++;
                }
                if (voice->m_Kind & SDE_KIND_STR) {
                    str++;
                }
                if (voice->m_Kind & SDE_KIND_SSQ) {
                    ssq++;
                }
            }
        }
    }
    sys->m_VoiceNum[SDE_SYSTEM_WORK::NUM_ISS] = iss;
    sys->m_VoiceNum[SDE_SYSTEM_WORK::NUM_STR] = str;
    sys->m_VoiceNum[SDE_SYSTEM_WORK::NUM_SSQ] = ssq;
    sys->m_VoiceNum[SDE_SYSTEM_WORK::NUM_ALL] = iss + str + ssq;
}

void SdeVoiceFade(SDE_VOICE *voice) {
    if (voice->m_BeFlag & SDE_VOICE::BE_FADE) {
        if (voice->m_Fade.m_Vol == voice->m_Fade.m_End) {
            voice->m_BeFlag |= SDE_VOICE::BE_FADE_END;
            SdeVoiceStop(voice);
        } else {
            SdeFadeStep(&voice->m_Fade);
            voice->m_SetFlag |= SDE_VOICE::SET_VOL | SDE_VOICE::SET_OUT;
        }
    }
}

void SdeVoiceCalc(SDE_VOICE *voice) {
    if (voice->m_Kind & SDE_VOICE_KIND_LONG) {
        if (voice->m_SetFlag & SDE_VOICE::SET_VOL) {
            SdeVoiceCalcVol(voice);
            Sde_player[voice->m_No].setVol((short)voice->m_OutVol >> 8, SDE_PLAYER::CH_ALL);
            Sde_player[voice->m_No].setOutVol((short)voice->m_OutVol >> 8, SDE_PLAYER::CH_ALL);
        }
        if (voice->m_SetFlag & SDE_VOICE::SET_PAN) {
            SdeVoiceCalcPan(voice);
            SdeVoiceLongPan(voice);
        }
    } else {
        if (voice->m_SetFlag & SDE_VOICE::SET_VOL) {
            SdeVoiceCalcVol(voice);
        }
        if (voice->m_SetFlag & SDE_VOICE::SET_PAN) {
            SdeVoiceCalcPan(voice);
        }
        if (voice->m_SetFlag & SDE_VOICE::SET_PITCH) {
            SdeVoiceCalcPitch(voice);
        }
        if (voice->m_SetFlag & SDE_VOICE::SET_OUT) {
            SdeVoiceCalcOut(voice);
        }
    }
    voice->m_SetFlag = 0;
}

void SdeVoiceOutSet() {
    for (int i = 0; i < SDE_VOICE_HARD; i++) {
        SDE_VOICE *voice = &Sde_voice[i];
        SDE_VOICE_OUT *out = &Sde_voice_out[i];

        if (voice->m_BeFlag == 0) {
            out->m_BeFlag = 0;
            out->m_SndId = 0;
            out->field_0x08 = 0;
        } else {
            out->m_BeFlag = voice->m_BeFlag;
            out->m_Type = voice->m_Type;
            out->m_Kind = voice->m_Kind;
            out->m_SndId = voice->m_SndId;
            out->field_0x08 = voice->field_0x14;
            out->m_BlkNo = voice->m_BlkNo;
            out->m_ReqNo = voice->m_ReqNo;
            out->field_0x10 = voice->field_0x20;
            out->field_0x12 = voice->field_0x18;
            out->field_0x14 = voice->field_0x1a;
            out->m_Flag = voice->m_Flag;
            out->m_Pitch = voice->m_OutPitch;
            out->m_VolL = voice->m_OutVolL;
            out->m_VolR = voice->m_OutVolR;
        }
    }
}

SDE_CHANNEL *SdeChannelGet(SDE_ISS_TBL *tbl) {
    SDE_CHANNEL *ch = &Sde_channel[tbl->m_ChNo];

    if (ch->m_BeFlag) {
        return 0;
    }
    return ch;
}

INCLUDE_ASM(SdeChannelGetPrio);

SDE_CHANNEL *SdeChannelSearchId(int id) {
    SDE_CHANNEL *ch = Sde_channel;

    for (int i = 0; i < SDE_VOICE_MAX; i++, ch++) {
        if (ch->m_BeFlag && ch->m_SndId == id) {
            return ch;
        }
    }
    return 0;
}

SDE_CHANNEL *SdeChannelSearchSub(int id) {
    for (int i = 0; i < SDE_VOICE_MAX; i++) {
        SDE_CHANNEL *ch = &Sde_channel[i];

        if (ch->m_BeFlag && (ch->m_Kind & SDE_KIND_ISS) == 0 && ch->field_0x14 == id) {
            return ch;
        }
    }
    return 0;
}

SDE_CHANNEL *SdeChannelSearchBlk(unsigned short blk) {
    SDE_CHANNEL *ch = Sde_channel;

    for (int i = 0; i < SDE_VOICE_MAX; i++, ch++) {
        if (ch->m_BeFlag && ch->m_BlkNo == blk) {
            return ch;
        }
    }
    return 0;
}

void SdeChannelFree(SDE_VOICE *voice) {
    SDE_CHANNEL *ch = voice->m_pChannel;

    if (ch) {
        ch->m_BeFlag = 0;
        ch->m_SndId = 0;
        ch->field_0x14 = 0;
        ch->m_pVoice = 0;
    }
}

SDE_ISS_REQ *SdeIssReqGet() {
    for (int i = 0; i < SDE_ISS_REQ_MAX; i++) {
        SDE_ISS_REQ *req = &Sde_iss_req[i];

        if (req->m_BeFlag == 0) {
            return req;
        }
    }
    return 0;
}

SDE_ISS_REQ *SdeIssReqSearchId(unsigned char kind, int id) {
    for (int i = 0; i < SDE_ISS_REQ_MAX; i++) {
        SDE_ISS_REQ *req = &Sde_iss_req[i];

        if (req->m_BeFlag && !(req->m_Type & SDE_ISS_REQ::TYPE_CTRL) && (req->m_Kind & kind)) {
            if (id == 0) {
                return req;
            }
            if (req->m_SndId == id) {
                return req;
            }
        }
    }
    return 0;
}

SDE_ISS_REQ *SdeIssReqSearchBlk(unsigned char kind, short blk) {
    for (int i = 0; i < SDE_ISS_REQ_MAX; i++) {
        SDE_ISS_REQ *req = &Sde_iss_req[i];

        if (req->m_BeFlag && !(req->m_Type & SDE_ISS_REQ::TYPE_CTRL) && (req->m_Kind & kind) && req->m_Tbl.m_BlkNo == blk) {
            return req;
        }
    }
    return 0;
}

SDE_VOICE *(*SdeVoiceGetFunc[])(signed char) = { SdeVoiceGetAny, SdeVoiceGetCore, SdeVoiceGetCh };

SDE_VOICE *SdeVoiceGet(signed char ch) {
    return SdeVoiceGetFunc[Sde_system.m_VoiceGet](ch);
}

SDE_VOICE *SdeVoiceGetAny(signed char ch) {
    for (int i = 0; i < SDE_VOICE_MAX; i++) {
        SDE_VOICE *voice = &Sde_voice[i];

        if (voice->m_BeFlag == 0) {
            return voice;
        }
    }
    return 0;
}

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

void SdeVoiceClear(SDE_VOICE *voice) {
    voice->m_BeFlag = 0;
    voice->m_SndId = 0;
    voice->field_0x14 = 0;
    voice->m_pChannel = 0;
}

void SdeVoiceCalcVol(SDE_VOICE *voice) {
    int vol = 0;
    SDE_SYSTEM_WORK *sys = &Sde_system;

    if (sys->m_OutMode == SDE_SYSTEM_WORK::OUT_SURROUND) {
        voice->m_Vol = voice->m_SrdVol;
        voice->m_ReqVol = voice->m_ReqSrdVol;
    } else {
        voice->m_Vol = voice->m_SteVol;
        voice->m_ReqVol = voice->m_ReqSteVol;
    }
    if (voice->m_Vol == 0x80) {
        voice->m_Vol = 0x7FFF;
    } else {
        voice->m_Vol <<= 8;
    }
    switch (voice->m_Kind) {
    case SDE_KIND_ISS | SDE_VOICE_KIND_LONG:
        vol = sys->m_VolNow.m_IssSe * voice->m_Vol / SDE_FADE_VOL_MAX;
        vol = vol * voice->m_Fade.m_Vol / SDE_FADE_VOL_MAX;
        break;
    case SDE_KIND_ISS:
        vol = sys->m_VolNow.m_IssSe * voice->m_Vol / SDE_FADE_VOL_MAX;
        vol = vol * voice->m_Fade.m_Vol / SDE_FADE_VOL_MAX;
        break;
    case SDE_KIND_STR:
        if (voice->m_Type & 1) {
            vol = sys->m_VolNow.m_StrBgm * voice->m_ReqVol / SDE_FADE_VOL_MAX;
        } else {
            vol = sys->m_VolNow.m_StrSe * voice->m_ReqVol / SDE_FADE_VOL_MAX;
        }
        break;
    case SDE_KIND_SSQ:
        if (voice->m_Type & 1) {
            vol = sys->m_VolNow.m_SsqBgm * voice->m_ReqVol / SDE_FADE_VOL_MAX;
        } else {
            vol = sys->m_VolNow.m_SsqSe * voice->m_ReqVol / SDE_FADE_VOL_MAX;
        }
        vol = vol * voice->m_Vol / SDE_FADE_VOL_MAX;
        break;
    }
    voice->m_OutVol = vol;
}

void SdeVoiceCalcOut(SDE_VOICE *voice) {
    float left;
    float right;

    voice->m_OutVolR = voice->m_OutVolL = (short)voice->m_OutVol >> 1;
    switch (SdeSystemOutModeGet()) {
    case SDE_SYSTEM_WORK::OUT_MONO:
        break;
    case SDE_SYSTEM_WORK::OUT_STEREO:
        if (voice->m_OutPan > 0x40) {
            voice->m_OutVolL = voice->m_OutVolL * (0x7F - voice->m_OutPan) / 64;
        } else if (voice->m_OutPan < 0x40) {
            voice->m_OutVolR = voice->m_OutVolR * voice->m_OutPan / 64;
        }
        break;
    case SDE_SYSTEM_WORK::OUT_SURROUND:
        SdePanVolGet(voice->m_OutPan, &left, &right);
        voice->m_OutVolL = (int)(voice->m_OutVolL * left) & 0x7FFF;
        voice->m_OutVolR = (int)(voice->m_OutVolR * right) & 0x7FFF;
        break;
    }
}

void SdeVoiceCalcPan(SDE_VOICE *voice) {
    if (Sde_system.m_OutMode == SDE_SYSTEM_WORK::OUT_MONO) {
        voice->m_OutPan = 0x40;
        return;
    }
    switch (voice->m_Kind) {
    case SDE_KIND_ISS:
    case SDE_KIND_ISS | SDE_VOICE_KIND_LONG:
        if (Sde_system.m_OutMode == SDE_SYSTEM_WORK::OUT_STEREO) {
            voice->m_OutPan = voice->m_StePan;
        } else {
            voice->m_OutPan = voice->m_SrdDir;
        }
        break;
    case SDE_KIND_SSQ:
        if (voice->m_SsqFlag & SDE_VOICE::SSQ_OWN_PAN) {
            voice->m_OutPan = voice->m_StePan;
            break;
        }
    case SDE_KIND_STR:
        voice->m_OutPan = voice->m_ReqPan;
        break;
    }
}

void SdeVoiceCalcPitch(SDE_VOICE *voice) {
    voice->m_OutPitch = voice->m_PitchRnd + voice->m_PitchAdd;
    if (voice->m_Kind & SDE_KIND_ISS) {
        return;
    }
    voice->m_OutPitch += voice->m_ReqPitch;
}

short SdePitchRand(SDE_ISS_TBL *tbl) {
    short min = tbl->m_PitchMin;
    short max = tbl->m_PitchMax;
    short range;
    short add;

    if (min == max) {
        return min;
    }
    range = max - min;
    if (range <= 16) {
        add = SdeRnd() % (range + 1);
    } else {
        add = SdeRnd() % 17 * (range / 16);
    }
    return add + min;
}

void SdeVoiceStop(SDE_VOICE *voice) {
    if (voice->m_Kind & SDE_VOICE_KIND_LONG) {
        Sde_player[voice->m_No].stop();
        Sde_player[voice->m_No].release();
        SdeChannelFree(voice);
        SdeVoiceClear(voice);
    } else {
        SdeChannelFree(voice);
        voice->m_pChannel = 0;
        voice->m_BeFlag |= SDE_VOICE::BE_STOP;
    }
}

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
        SdeFadeSpdSet(&voice->m_Fade);
        voice->m_BeFlag |= SDE_VOICE::BE_FADE;
    }
}

void SdeVoiceReset(unsigned char kind, unsigned short type) {
    for (int i = 0; i < SDE_VOICE_MAX; i++) {
        SDE_VOICE *voice = &Sde_voice[i];

        if (voice->m_BeFlag && (voice->m_Kind & kind)) {
            switch (type) {
            case SDE_RESET_VOL:
                voice->m_SetFlag |= SDE_VOICE::SET_VOL | SDE_VOICE::SET_OUT;
                break;
            case SDE_RESET_PAN:
                voice->m_SetFlag |= SDE_VOICE::SET_PAN | SDE_VOICE::SET_OUT;
                break;
            }
        }
    }
}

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
