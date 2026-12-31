#include "cAdxTest.h"
#include "math.h"
#include "sde_iss.h"
#include "cAdx.h"
#include "sde_system.h"
#include "sde_work.h"
#include "sifdev.h"
#include <stdio.h>
#include <string.h>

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
        if (Sde_player[voice->m_No].play(req->m_Tbl.m_LongNo) == 0) {
            SdeChannelFree(voice);
            SdeVoiceClear(voice);
            return -1;
        }
        Sde_player[voice->m_No].setVol((short)voice->m_OutVol >> 8, cAdx::CH_ALL);
        Sde_player[voice->m_No].setOutVol((short)voice->m_OutVol >> 8, cAdx::CH_ALL);
        Sde_player[voice->m_No].setFade(1.0f, 0.0f, cAdx::CH_ALL);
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
    ch->m_OwnerId = req->m_OwnerId;
    ch->m_OwnerNo = req->m_OwnerNo;
    ch->m_BlkNo = req->m_Tbl.m_BlkNo;
    ch->m_ReqNo = req->m_Tbl.m_ReqNo;
    ch->m_Prio = req->m_Tbl.m_Prio;
    ch->m_LongNo = req->m_Tbl.m_LongNo;
}

void SdeVoiceInit(SDE_VOICE *voice, SDE_ISS_REQ *req) {
    voice->m_BeFlag = req->m_BeFlag;
    voice->m_Type = req->m_Type;
    voice->m_Kind = req->m_Kind;
    voice->m_SetFlag = 0;
    voice->m_FrameCnt = 0;
    voice->m_SndId = req->m_SndId;
    voice->m_OwnerId = req->m_OwnerId;
    voice->m_OwnerNo = req->m_OwnerNo;
    voice->m_OwnerTrk = req->m_OwnerTrk;
    voice->m_BlkNo = req->m_Tbl.m_BlkNo;
    voice->m_ReqNo = req->m_Tbl.m_ReqNo;
    voice->field_0x20 = req->m_Tbl.m_SmpNo;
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
    if (Sde_long_hed[req->m_Tbl.m_BlkNo]->m_pTbl->getChNum() >= SDE_LONG_TBL::SRD_MAX) {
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
                Sde_player[voice->m_No].setPos(0, -cAdx::POS_MAX);
            } else {
                Sde_player[voice->m_No].setPan(0, i);
            }
        } else if (srd) {
            float x = -cosf(voice->m_SrdDir * 3.1415927f / 180.0f) * cAdx::POS_MAX;
            float y = -sinf(voice->m_SrdDir * 3.1415927f / 180.0f) * cAdx::POS_MAX;

            Sde_player[voice->m_No].setPos((int)x, (int)y);
        } else if (num >= 2) {
            if (i == 0) {
                Sde_player[voice->m_No].setPan(cAdx::PAN_LEFT, 0);
            } else {
                Sde_player[voice->m_No].setPan(cAdx::PAN_RIGHT, i);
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
                case cAdx::STAT_ERROR:
                    Sde_player[voice->m_No].stop();
                    Sde_player[voice->m_No].release();
                case cAdx::STAT_NONE:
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
            Sde_player[voice->m_No].setVol((short)voice->m_OutVol >> 8, cAdx::CH_ALL);
            Sde_player[voice->m_No].setOutVol((short)voice->m_OutVol >> 8, cAdx::CH_ALL);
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
            out->m_OwnerId = 0;
        } else {
            out->m_BeFlag = voice->m_BeFlag;
            out->m_Type = voice->m_Type;
            out->m_Kind = voice->m_Kind;
            out->m_SndId = voice->m_SndId;
            out->m_OwnerId = voice->m_OwnerId;
            out->m_BlkNo = voice->m_BlkNo;
            out->m_ReqNo = voice->m_ReqNo;
            out->field_0x10 = voice->field_0x20;
            out->m_OwnerNo = voice->m_OwnerNo;
            out->m_OwnerTrk = voice->m_OwnerTrk;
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

SDE_CHANNEL *SdeChannelGetPrio(SDE_ISS_TBL *tbl) {
    int i;
    SDE_CHANNEL *ch;
    signed char prio;
    SDE_CHANNEL *old;
    unsigned int cnt;

    for (i = 0; i <= tbl->m_ChMax; i++) {
        ch = &Sde_channel[tbl->m_ChNo + i];

        if (ch->m_BeFlag == 0) {
            return ch;
        }
    }
    prio = 0x7F;
    for (i = 0; i <= tbl->m_ChMax; i++) {
        ch = &Sde_channel[tbl->m_ChNo + i];

        if (ch->m_Prio <= prio) {
            prio = ch->m_Prio;
        }
    }
    if (prio > tbl->m_Prio) {
        return 0;
    }
    if (prio != tbl->m_Prio || (tbl->m_Attr & SDE_ISS_TBL::ATTR_CHANGE)) {
        old = 0;
        cnt = 0;
        for (i = 0; i <= tbl->m_ChMax; i++) {
            ch = &Sde_channel[tbl->m_ChNo + i];

            if (ch->m_Prio == prio && ch->m_FrameCnt >= cnt) {
                old = ch;
                cnt = ch->m_FrameCnt;
            }
        }
        if (old) {
            SdeVoiceFadeOut(old->m_pVoice, -1);
            return old;
        }
    }
    return 0;
}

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

        if (ch->m_BeFlag && (ch->m_Kind & SDE_KIND_ISS) == 0 && ch->m_OwnerId == id) {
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
        ch->m_OwnerId = 0;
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
    voice->m_OwnerId = 0;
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

/* the states of the library: ADXT_STAT_..., AIXP_STAT_... */
const char *adxtStatName[] = {"STOP", "DECINFO", "PREP", "PLAYING", "DECEND", "PLAYEND", "ERROR"};
const char *pauseName[] = {"", "PAUSE"};
const char *adxtErrorName[] = {"Memory allocating error!!", "Can't create ADXT handle!!", "Read error!!", "Sound block error!!"};
const char *aixpStatName[] = {"STOP", "PREP", "PLAYING", "PLAYEND", "ERROR"};
const char *muteName[] = {"OFF", "ON"};
const char *fileExt[] = {"adx", "aix", "afs", "acx"};

cAdxTest::cAdxTest() {
    memset(this, 0, 0x10);
    m_pDir = new sdeDir("d:/godhand/room/sound/", 4, fileExt);
    memset(m_Adx, 0, sizeof(m_Adx));
    memset(&m_Aix, 0, sizeof(m_Aix));
    memset(&m_Afs, 0, sizeof(m_Afs));
    memset(&m_Acx, 0, sizeof(m_Acx));
    for (int i = 0; i < ADX_MAX; i++) {
        m_Adx[i].m_VolNo = VOL_NO_MAX;
        m_Adx[i].m_Pan[0] = PAN_AUTO;
        m_Adx[i].m_Pan[1] = PAN_AUTO;
    }
    m_Acx.m_VolNo = VOL_NO_MAX;
    m_Acx.m_Pan[0] = PAN_AUTO;
    m_Acx.m_Pan[1] = PAN_AUTO;
    for (int i = 0; i < TRACK_MAX + 1; i++) {
        m_Aix.m_VolNo[i] = VOL_NO_MAX;
        m_Aix.m_PanL[i] = PAN_AUTO;
        m_Aix.m_PanR[i] = PAN_AUTO;
        m_Afs.m_VolNo[i] = VOL_NO_MAX;
        m_Afs.m_PanL[i] = PAN_AUTO;
        m_Afs.m_PanR[i] = PAN_AUTO;
    }
}

cAdxTest::~cAdxTest() {
    releaseAll();
    delete m_pDir;
}

void cAdxTest::move(sdeTestMenu *menu) {
    int ret = 1;

    switch (m_Mode) {
    case MODE_SELECT:
        ret = selectMode(menu);
        break;
    case MODE_FILE:
        ret = fileMove(menu);
        break;
    case MODE_ADX:
        ret = adxMove(menu);
        break;
    case MODE_AIX:
        ret = aixMove(menu);
        break;
    case MODE_AFS:
        ret = afsMove(menu);
        break;
    case MODE_ACX:
        ret = acxMove(menu);
        break;
    }
    if (ret == 0) {
        menu->m_End = 1;
    }
}

const char *modeName[] = {"FILE SELECT", "ADX PLAY MODE", "AIX PLAY MODE", "AFS PLAY MODE", "ACX PLAY MODE"};

int cAdxTest::selectMode(sdeTestMenu *menu) {
    if (menu->m_KeyTrg & sdeTestMenu::KEY_CROSS) {
        return 0;
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_UP) {
        if (m_ModeCsr == 0) {
            m_ModeCsr = MODE_MAX - 2;
        } else {
            m_ModeCsr--;
        }
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_DOWN) {
        if (m_ModeCsr < MODE_MAX - 2) {
            m_ModeCsr++;
        } else {
            m_ModeCsr = 0;
        }
    }
    if (menu->m_KeyTrg & sdeTestMenu::KEY_CIRCLE) {
        m_Mode = m_ModeCsr + 1;
        m_Csr = 0;
        m_Block = 0;
        return 1;
    }
    DebugPrintf(21, 3, 13, "TEST ADX");
    for (signed char i = 0; i < MODE_MAX - 1; i++) {
        DebugPrintf(20, i + 5, i == m_ModeCsr ? 14 : 8, "%s", modeName[i]);
    }
    return 1;
}

int cAdxTest::fileMove(sdeTestMenu *menu) {
    if ((menu->m_KeyTrg & sdeTestMenu::KEY_CROSS) && m_Step == FILE_STEP_SELECT) {
        m_Mode = MODE_SELECT;
        m_Step = FILE_STEP_DIR;
        return 1;
    }
    switch (m_Step) {
    case FILE_STEP_DIR:
        fileReadDir();
        break;
    case FILE_STEP_SELECT:
        fileSelect(menu);
        break;
    case FILE_STEP_ADX_INFO:
        fileGetAdxInfo();
        break;
    case FILE_STEP_AIX_INFO:
        fileGetAixInfo();
        break;
    case FILE_STEP_AFS_OPEN:
        fileReadAfs();
        break;
    case FILE_STEP_AFS_READ:
        fileCheckAfsRead();
        break;
    case FILE_STEP_AFS_INFO:
        fileGetAfsInfo();
        break;
    case FILE_STEP_ACX_INFO:
        fileGetAcxInfo();
        break;
    case FILE_STEP_ADX_ERROR:
    case FILE_STEP_AIX_ERROR:
    case FILE_STEP_AFS_ERROR:
    case FILE_STEP_ACX_ERROR:
        fileDispError(menu, m_Step);
        break;
    case FILE_STEP_DIR_ERROR:
        fileDispDirError(menu);
        break;
    }
    fileDisp();
    fileDispCursor();
    return 1;
}

void cAdxTest::fileReadDir() {
    if (readDir()) {
        m_Step = FILE_STEP_DIR_ERROR;
    } else {
        m_Step = FILE_STEP_SELECT;
    }
}

void cAdxTest::fileSelect(sdeTestMenu *menu) {
    unsigned int num = m_pDir->getNum();

    if (menu->m_KeyTrg & sdeTestMenu::KEY_CIRCLE) {
        fileOpen();
        return;
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_UP) {
        if (m_FileCsr == 0) {
            m_FileCsr = num - 1;
        } else {
            m_FileCsr--;
        }
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_DOWN) {
        if (m_FileCsr < num - 1) {
            m_FileCsr++;
        } else {
            m_FileCsr = 0;
        }
    }
    if (num > FILE_LINE_MAX) {
        if (menu->m_KeyRep & sdeTestMenu::KEY_LEFT) {
            if (m_FileTop >= FILE_LINE_MAX) {
                m_FileTop -= FILE_LINE_MAX;
            } else {
                m_FileTop = (num - 1) / FILE_LINE_MAX * FILE_LINE_MAX;
            }
            m_FileCsr = m_FileTop;
        }
        if (menu->m_KeyRep & sdeTestMenu::KEY_RIGHT) {
            if (m_FileTop < num / FILE_LINE_MAX * FILE_LINE_MAX) {
                m_FileTop += FILE_LINE_MAX;
            } else {
                m_FileTop = 0;
            }
            m_FileCsr = m_FileTop;
        }
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_L1) {
        if (m_Block == 0) {
            m_Block = ADX_MAX - 1;
        } else {
            m_Block--;
        }
    }
    if (menu->m_KeyRep & sdeTestMenu::KEY_R1) {
        if (m_Block < ADX_MAX - 1) {
            m_Block++;
        } else {
            m_Block = 0;
        }
    }
    m_FileTop = m_FileCsr / FILE_LINE_MAX * FILE_LINE_MAX;
}

void cAdxTest::fileOpen() {
    if (m_pDir->getDepth() && m_FileCsr == 0) {
        m_pDir->leave();
        if (readDir()) {
            m_Step = FILE_STEP_DIR_ERROR;
        }
        return;
    }

    sdeDir::ENTRY entry = m_pDir->get(m_FileCsr);

    if (entry.m_IsDir) {
        m_pDir->enter(entry.m_Name.c_str());
        if (readDir()) {
            m_Step = FILE_STEP_DIR_ERROR;
        }
        return;
    }
    if (m_pDir->isExt(entry.m_Name.c_str(), "aix")) {
        fileOpenAix();
    } else if (m_pDir->isExt(entry.m_Name.c_str(), "adx")) {
        fileOpenAdx();
    } else if (m_pDir->isExt(entry.m_Name.c_str(), "afs")) {
        fileOpenAfs();
    } else {
        fileOpenAcx();
    }
}

int cAdxTest::readDir() {
    m_FileTop = 0;
    m_FileCsr = 0;
    return m_pDir->read() != 0;
}

void cAdxTest::fileOpenAdx() {
    ADX_WRK *adx = &m_Adx[m_Block];
    ADXT_WRK *play = &adx->m_Play;
    sdeDir::ENTRY entry = m_pDir->get(m_FileCsr);
    int error;

    m_AdxName[m_Block] = m_pDir->getPath();
    m_AdxName[m_Block] += entry.m_Name.c_str();
    error = adxtCreate(play, &adx->m_Pause);
    if (error) {
        adx->m_Error = error;
        m_Step = FILE_STEP_ADX_ERROR;
        return;
    }
    adx->m_VolNo = VOL_NO_MAX;
    adx->m_Vol = deciBelTbl[VOL_NO_MAX];
    ADXT_SetOutVol(play->m_Adxt, adx->m_Vol);
    adx->m_Pan[1] = adx->m_Pan[0] = PAN_AUTO;
    ADXT_SetOutPan(play->m_Adxt, 0, adx->m_Pan[0]);
    ADXT_SetOutPan(play->m_Adxt, 1, adx->m_Pan[1]);
    play->m_Balance = ADXT_GetOutBalance(play->m_Adxt);

    std::string name("HST:host0:");

    name += m_AdxName[m_Block].c_str();
    ADXT_StartFname(play->m_Adxt, name.c_str());
    m_Step = FILE_STEP_ADX_INFO;
}

void cAdxTest::fileOpenAix() {
    static char name[0x100];
    AIX_WRK *aix = &m_Aix;
    AIXP_WRK *play = &m_Aix.m_Play;
    sdeDir::ENTRY entry = m_pDir->get(m_FileCsr);
    int error;

    m_AixName = m_pDir->getPath();
    m_AixName += entry.m_Name.c_str();
    error = aixpCreate(play, &aix->m_Pause);
    if (error) {
        aix->m_Error = error;
        m_Step = FILE_STEP_AIX_ERROR;
        return;
    }
    strcpy(name, "HST:host0:");
    strcat(name, m_AixName.c_str());
    func_0032D9B8(play->m_Aixp, name, 0);
    m_Step = FILE_STEP_AIX_INFO;
}

void cAdxTest::fileOpenAfs() {
    sdeDir::ENTRY entry = m_pDir->get(m_FileCsr);
    AFS_WRK *afs = &m_Afs;

    m_AfsName = m_pDir->getPath();
    m_AfsName += entry.m_Name.c_str();
    afsRelease();
    afs->m_pFile = (AFS_FILE *)MemAlloc(ADXF_CALC_PTINFO_SIZE(256));
    if (afs->m_pFile == 0) {
        printf("Error:Memory Allocating Error!!(ptinfo)\n");
        afs->m_Error = ERROR_MEMORY;
        m_Step = FILE_STEP_AFS_ERROR;
        return;
    }

    std::string name("HST:host0:");

    name += m_AfsName.c_str();
    func_003229D0(0xFF, name.c_str(), 0, afs->m_pFile);
    m_Step = FILE_STEP_AFS_OPEN;
    m_AfsId = 0;
}

void cAdxTest::fileOpenAcx() {
    sdeDir::ENTRY entry = m_pDir->get(m_FileCsr);
    ACX_WRK *acx = &m_Acx;
    ADXT_WRK *select = &m_Acx.m_Select;
    int fd;
    int size;
    int error;

    m_AcxName = m_pDir->getPath();
    m_AcxName += entry.m_Name.c_str();
    acxRelease();

    std::string name("host0:");

    name += m_AcxName.c_str();
    fd = sceOpen(name.c_str(), SCE_RDONLY);
    if (fd < 0) {
        printf("File not found : %s\n", name.c_str());
        acx->m_Error = ERROR_FILE;
        m_Step = FILE_STEP_ACX_ERROR;
        return;
    }
    size = sceLseek(fd, 0, SCE_SEEK_END);
    sceLseek(fd, 0, SCE_SEEK_SET);
    acx->m_pFile = (ACX_FILE *)MemAlloc(size);
    if (acx->m_pFile == 0) {
        sceClose(fd);
        printf("Error:Memory Allocating Error!!(ptinfo)\n");
        acx->m_Error = ERROR_MEMORY;
        m_Step = FILE_STEP_ACX_ERROR;
        return;
    }
    sceRead(fd, acx->m_pFile, size);
    sceClose(fd);
    error = adxtCreate(select, &acx->m_Pause);
    if (error) {
        acx->m_Error = error;
        m_Step = FILE_STEP_ACX_ERROR;
        return;
    }
    acx->m_VolNo = VOL_NO_MAX;
    acx->m_Vol = deciBelTbl[VOL_NO_MAX];
    ADXT_SetOutVol(select->m_Adxt, acx->m_Vol);
    acx->m_Pan[1] = acx->m_Pan[0] = PAN_AUTO;
    ADXT_SetOutPan(select->m_Adxt, 0, acx->m_Pan[0]);
    ADXT_SetOutPan(select->m_Adxt, 1, acx->m_Pan[1]);
    select->m_Balance = ADXT_GetOutBalance(select->m_Adxt);
    m_AcxId = 0;
    ADXT_StartMemIdx(select->m_Adxt, acx->m_pFile, 0);
    m_Step = FILE_STEP_ACX_INFO;
}

void cAdxTest::fileGetAdxInfo() {
    ADX_WRK *adx = &m_Adx[m_Block];
    ADXT_WRK *play = &adx->m_Play;

    if (ADXT_GetStat(play->m_Adxt) >= ADXT_STAT_PREP) {
        play->m_Info.m_NumSmpl = ADXT_GetNumSmpl(play->m_Adxt);
        play->m_Info.m_Sfreq = ADXT_GetSfreq(play->m_Adxt);
        play->m_Info.m_NumChan = ADXT_GetNumChan(play->m_Adxt);
        play->m_Info.m_FmtBps = ADXT_GetFmtBps(play->m_Adxt);
        adxtDestroy(play, &adx->m_Pause);
        m_Step = FILE_STEP_SELECT;
    }
}

void cAdxTest::fileGetAixInfo() {
    AIX_WRK *aix = &m_Aix;
    AIXP_WRK *play = &m_Aix.m_Play;
    ADXT adxt = AIXP_GetAdxt(play->m_Aixp, 0);

    if (ADXT_GetStat(adxt) == ADXT_STAT_PREP) {
        play->m_Info.m_NumSmpl = AIXP_GetNumSmpl(play->m_Aixp);
        play->m_Info.m_Sfreq = ADXT_GetSfreq(adxt);
        play->m_Info.m_NumTrack = AIXP_GetNumTrack(play->m_Aixp);
        play->m_Info.m_NumPhrase = AIXP_GetNumPhrase(play->m_Aixp);
        play->m_Info.m_NumSong = AIXP_GetNumSong(play->m_Aixp);
        aixpDestroy(play, &aix->m_Pause);
        m_Step = FILE_STEP_SELECT;
    }
}

void cAdxTest::fileReadAfs() {
    AFS_WRK *afs = &m_Afs;

    if (ADXF_GetPtStat(0xFF) == ADXF_STAT_READEND) {
        afs->m_Adxf = ADXF_OpenAfs(0xFF, m_AfsId);
        afs->m_AdxfPtr = (int *)MemAlloc(0x800, 0x40);
        if (afs->m_AdxfPtr == 0) {
            printf("Error:Memory Allocating Error!!(pTafs_Info->adxf_ptr)\n");
            afs->m_Error = ERROR_MEMORY;
            ADXF_Close(afs->m_Adxf);
            m_Step = FILE_STEP_AFS_ERROR;
        } else {
            ADXF_ReadNw(afs->m_Adxf, 1, afs->m_AdxfPtr);
            m_Step = FILE_STEP_AFS_READ;
        }
    }
}

void cAdxTest::fileCheckAfsRead() {
    AFS_WRK *afs = &m_Afs;

    if (ADXF_GetStat(afs->m_Adxf) == ADXF_STAT_READEND) {
        if (afsReadEnd(afs)) {
            m_Step = FILE_STEP_AFS_ERROR;
        } else {
            m_Step = FILE_STEP_AFS_INFO;
        }
    }
}

int cAdxTest::afsReadEnd(AFS_WRK *afs) {
    if (afs->m_AdxfPtr[0] == 0 && afs->m_AdxfPtr[1] == 0 && afs->m_AdxfPtr[2] == 0 && afs->m_AdxfPtr[3] == 0) {
        return 1;
    }
    ADXF_Close(afs->m_Adxf);
    if (strncasecmp((char *)afs->m_AdxfPtr, "AIXF", 4) == 0) {
        afs->m_Type |= AFS_WRK::SELECT_AIX;
    } else {
        afs->m_Type &= ~AFS_WRK::SELECT_AIX;
    }
    MemFree(afs->m_AdxfPtr);
    if (afs->m_Type & AFS_WRK::SELECT_AIX) {
        AIXP_WRK *select = &afs->m_AixSelect;
        int error = aixpCreate(select, &afs->m_Pause);

        if (error) {
            afs->m_Error = error;
            return 1;
        }
        AIXP_StartAfs(select->m_Aixp, 0xFF, m_AfsId);
    } else {
        ADXT_WRK *select = &afs->m_Select;
        int error = adxtCreate(select, &afs->m_Pause);

        if (error) {
            afs->m_Error = error;
            return 1;
        }
        ADXT_StartAfs(select->m_Adxt, 0xFF, m_AfsId);
    }
    return 0;
}

void cAdxTest::fileGetAfsInfo() {
    if (afsGetInfo(&m_Afs)) {
        m_Step = FILE_STEP_SELECT;
    }
}

int cAdxTest::afsGetInfo(AFS_WRK *afs) {
    if (afs->m_Type & AFS_WRK::SELECT_AIX) {
        AIXP_WRK *select = &afs->m_AixSelect;
        ADXT adxt = AIXP_GetAdxt(select->m_Aixp, 0);

        if (ADXT_GetStat(adxt) == ADXT_STAT_PREP) {
            select->m_Info.m_NumSmpl = AIXP_GetNumSmpl(select->m_Aixp);
            select->m_Info.m_Sfreq = ADXT_GetSfreq(adxt);
            select->m_Info.m_NumTrack = AIXP_GetNumTrack(select->m_Aixp);
            select->m_Info.m_NumPhrase = AIXP_GetNumPhrase(select->m_Aixp);
            select->m_Info.m_NumSong = AIXP_GetNumSong(select->m_Aixp);
            aixpDestroy(select, &afs->m_Pause);
            return 1;
        }
    } else {
        ADXT_WRK *select = &afs->m_Select;

        if (ADXT_GetStat(select->m_Adxt) >= ADXT_STAT_PREP) {
            select->m_Info.m_NumSmpl = ADXT_GetNumSmpl(select->m_Adxt);
            select->m_Info.m_Sfreq = ADXT_GetSfreq(select->m_Adxt);
            select->m_Info.m_NumChan = ADXT_GetNumChan(select->m_Adxt);
            select->m_Info.m_FmtBps = ADXT_GetFmtBps(select->m_Adxt);
            adxtDestroy(select, &afs->m_Pause);
            return 1;
        }
    }
    return 0;
}

void cAdxTest::fileGetAcxInfo() {
    ACX_WRK *acx = &m_Acx;
    ADXT_WRK *select = &m_Acx.m_Select;

    if (ADXT_GetStat(select->m_Adxt) >= ADXT_STAT_PREP) {
        select->m_Info.m_NumSmpl = ADXT_GetNumSmpl(select->m_Adxt);
        select->m_Info.m_Sfreq = ADXT_GetSfreq(select->m_Adxt);
        select->m_Info.m_NumChan = ADXT_GetNumChan(select->m_Adxt);
        select->m_Info.m_FmtBps = ADXT_GetFmtBps(select->m_Adxt);
        adxtDestroy(select, &acx->m_Pause);
        acx->m_IdMax = acx->m_pFile->m_FileNum;
        acx->m_IdMax = SwapEndian(acx->m_IdMax);
        m_Step = FILE_STEP_SELECT;
    }
}

/* by the number of the error; the texts for ERROR_HANDLE depend on the kind of file */
const char *fileErrorName[] = {"Memory allocating error!!", NULL, "Can't open file!!"};
const char *handleErrorName[] = {"Can't create ADXT handle!!", "Can't create AIXP handle!!", "Can't create AFS handle!!", "Can't create ACX handle!!"};

void cAdxTest::fileDispError(sdeTestMenu *menu, unsigned char step) {
    unsigned char *error;

    if (step == FILE_STEP_ADX_ERROR) {
        error = &m_Adx[m_Block].m_Error;
    } else if (step == FILE_STEP_AIX_ERROR) {
        error = &m_Aix.m_Error;
    } else if (step == FILE_STEP_AFS_ERROR) {
        error = &m_Afs.m_Error;
    } else {
        error = &m_Acx.m_Error;
    }
    if (menu->m_KeyTrg & sdeTestMenu::KEY_CROSS) {
        m_Step = FILE_STEP_SELECT;
        *error = 0;
        return;
    }
    if (*error == ERROR_HANDLE) {
        DebugPrintf(3, 20, 10, handleErrorName[step - FILE_STEP_ADX_ERROR]);
    } else {
        DebugPrintf(3, 20, 10, fileErrorName[*error - 1]);
    }
    DebugPrintf(3, 21, 10, "Press \x02 key.");
}

const char *dirErrorName[] = {"Can't open directory!!", "Can't read directory!!"};

void cAdxTest::fileDispDirError(sdeTestMenu *menu) {
    if (menu->m_KeyTrg & sdeTestMenu::KEY_CROSS) {
        m_pDir->restorePath();
        if (readDir()) {
            m_Step = FILE_STEP_DIR_ERROR;
        } else {
            m_Step = FILE_STEP_SELECT;
        }
        return;
    }
    DebugPrintf(3, 20, 10, dirErrorName[m_pDir->m_Error - 1]);
    DebugPrintf(3, 21, 10, "Press \x02 key.");
}

void cAdxTest::fileDisp() {
    DebugPrintf(17, 3, 13, "-- ADX FILE SELECT --");
    DebugPrintf(3, 5, 8, "DIR : %s", m_pDir->getPath().c_str());

    unsigned int end = m_FileTop + FILE_LINE_MAX;
    int y = 7;

    if (m_pDir->getNum() < end) {
        end = m_pDir->getNum();
    }
    for (unsigned int i = m_FileTop; i < end; i++) {
        sdeDir::ENTRY entry = m_pDir->get(i);

        if (entry.m_IsDir) {
            DebugPrintf(5, y, 12, "[D]");
        } else {
            DebugPrintf(5, y, 13, "[F]");
        }
        DebugPrintf(10, y, 8, "%s", entry.m_Name.c_str());
        y++;
    }
    DebugPrintf(3, 23, 8, "ADX[%d] : %s", m_Block, m_AdxName[m_Block].c_str());
    DebugPrintf(3, 24, 8, "AIX : %s", m_AixName.c_str());
    DebugPrintf(3, 25, 8, "AFS : %s", m_AfsName.c_str());
    DebugPrintf(3, 26, 8, "ACX : %s", m_AcxName.c_str());
}

void cAdxTest::fileDispCursor() {
    int y = m_FileCsr - m_FileTop + 7;

    DebugPrintf(3, y, 12, ">");
}

void cAdxTest::dispCursor(short x, short y, unsigned int color, unsigned int z) {
    short pos[4][2];

    pos[0][0] = x;
    pos[0][1] = y;
    pos[1][0] = x + 200;
    pos[1][1] = y;
    pos[2][0] = x;
    pos[2][1] = y + 8;
    pos[3][0] = x + 200;
    pos[3][1] = y + 8;
    DrawRect(pos, color, z);
}

void cAdxTest::releaseAll() {
    adxStopAll();
    aixpRelease(&m_Aix.m_Play, &m_Aix.m_Pause);
    afsRelease();
    acxRelease();
}

void cAdxTest::smplToTime(int sfreq, int num, int *hour, int *min, int *sec, int *csec) {
    int time;

    if (sfreq <= 0 && num <= 0) {
        time = 0;
    } else {
        time = (int)((float)num / (float)sfreq * 100.0f);
    }
    *hour = time / (100 * 60 * 60);
    *min = time / (100 * 60) - *hour * 60;
    *sec = time / 100 - *hour * (60 * 60) - *min * 60;
    *csec = time % 100;
}

short cAdxTest::volToNo(short vol) {
    for (short i = 0; i < VOL_NO_MAX + 1; i++) {
        if (vol == deciBelTbl[i]) {
            return i;
        }
        if (vol < deciBelTbl[i]) {
            short half = deciBelTbl[i] - deciBelTbl[i - 1];
            short mid = deciBelTbl[i] - (half >> 1);

            if (vol < mid) {
                return i - 1;
            }
            return i;
        }
    }
    return -1;
}

unsigned int SwapEndian(unsigned int n) {
    return (n << 24) | ((n << 8) & 0xFF0000) | ((n >> 8) & 0xFF00) | (n >> 24);
}
