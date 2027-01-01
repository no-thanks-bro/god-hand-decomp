#include <string.h>

#include "sifrpc.h"
#include "sde_iss.h"
#include "sde_ssq.h"
#include "sde_str.h"
#include "sde_system.h"
#include "sde_work.h"
#include "sde_testmenu.h"

SDE_VOICE_OUT Sde_voice_out[SDE_VOICE_HARD];
SDE_STR_OUT Sde_str_out[SDE_STR_MAX];
SDE_EFX Sde_efx_out[SDE_SYSTEM_WORK::CORE_MAX];
int Sde_iop_order[SDE_IOP_ORDER_NUM];
SDE_VOICE_STAT Sde_voice_stat[SDE_VOICE_HARD];
SDE_STR_STAT Sde_str_stat[SDE_STR_MAX];
SDE_EFX Sde_efx_stat[SDE_SYSTEM_WORK::CORE_MAX];
int Sde_iop_stat[SDE_IOP_STAT_NUM];
SDE_ISS_REQ Sde_iss_req[SDE_ISS_REQ_MAX];
SDE_CHANNEL Sde_channel[SDE_VOICE_MAX];
SDE_VOICE Sde_voice[SDE_VOICE_MAX];
SDE_ISS_HED Sde_iss_hed[SDE_ISS_BLK_MAX];
SDE_STR_HED Sde_str_hed[SDE_STR_BLK_MAX];
SDE_STR_REQ Sde_str_req[SDE_STR_REQ_MAX];
SDE_STR_WORK Sde_str_work[SDE_STR_MAX];
SDE_SSQ_HED Sde_ssq_hed[SDE_SSQ_BLK_MAX];
SDE_SSQ_REQ Sde_ssq_req[SDE_SSQ_REQ_MAX];
SDE_SSQ_WORK Sde_ssq_work[SDE_SSQ_MAX];
SDE_LONG_HED *Sde_long_hed[SDE_LONG_BLK_MAX];

int (*Sde_ssq_cmd[SDE_SSQ_CMD::CMD_MAX])(SDE_SSQ_WORK *, SDE_SSQ_NOTE *) = {
    SdeSsqCmdNop,
    SdeSsqCmdNoteOn,
    SdeSsqCmdNoteOff,
    SdeSsqCmdNoteParam,
    SdeSsqCmdLoopTop,
    SdeSsqCmdLoopEnd,
    SdeSsqCmdEnd,
    0
};

void (*Sde_str_state[])(SDE_STR_WORK *) = {
    SdeStrStateInit,
    SdeStrStateWait,
    SdeStrStatePlay,
    SdeStrStateEnd
};

enum {
    SDE_RPC_NUMBER = 0x19720317,
    SDE_RPC_WAIT = 10000,
    SDE_RND_SEED = 0xD37
};

void SdeRpcBind() {
    SDE_RPC *rpc = &Sde_rpc;

    while (1) {
        if (sceSifBindRpc(&rpc->m_Client, SDE_RPC_NUMBER, 0) < 0) {
            while (1) {
            }
        }
        int i = SDE_RPC_WAIT;
        while (i--) {
        }
        if (rpc->m_Client.serve) {
            break;
        }
    }
}

int SdeRpcCall(int cmd) {
    SDE_RPC *rpc = &Sde_rpc;

    while (sceSifCheckStatRpc(&rpc->m_Client.rpcd)) {
        int i = SDE_RPC_WAIT;
        while (i--) {
        }
    }
    sceSifCallRpc(&rpc->m_Client, cmd, 1, rpc->m_Send, sizeof(rpc->m_Send), rpc->m_Recv, sizeof(rpc->m_Recv), 0, 0);
    return rpc->m_Recv[0];
}

void SdeSsqDataSet(short blk, SDE_ISS_FILE *file, int iopAdrs, int spuAdrs) {
    SDE_SSQ_HED *hed = &Sde_ssq_hed[blk];
    SDE_RPC *rpc = &Sde_rpc;

    hed->m_IssMax = file->m_TblMax;
    hed->m_pIss = (SDE_ISS_TBL *)((char *)file + file->m_TblOfs);
    hed->m_IopAdrs = iopAdrs;
    hed->m_SpuAdrs = spuAdrs;
    if (file->m_CurveOfs == 0) {
        hed->m_pCurve = 0;
    } else {
        hed->m_pCurve = (SDE_CURVE_HED *)((char *)file + file->m_CurveOfs);
    }
    hed->m_TblMax = file->m_SsqMax;
    if (file->m_SsqOfs == 0) {
        hed->m_pTbl = 0;
    } else {
        hed->m_pTbl = (SDE_SSQ_TBL *)((char *)file + file->m_SsqOfs);
    }
    if (file->m_SeqOfs == 0) {
        hed->m_pSeq = 0;
    } else {
        hed->m_pSeq = (int *)((char *)file + file->m_SeqOfs);
    }
    rpc->m_Send[1] = blk;
    rpc->m_Send[2] = hed->m_IssMax;
    rpc->m_Send[3] = (int)hed->m_pIss;
    rpc->m_Send[4] = hed->m_IopAdrs;
    rpc->m_Send[5] = hed->m_SpuAdrs;
    rpc->m_Send[6] = (int)hed->m_pCurve;
    rpc->m_Send[7] = hed->m_TblMax;
    rpc->m_Send[8] = (int)hed->m_pTbl;
    rpc->m_Send[9] = (int)hed->m_pSeq;
    SdeRpcCall(SDE_RPC::CMD_SSQ_DATA);
}

void SdeSsqDataClear(short blk) {
    memset(&Sde_ssq_hed[blk], 0, sizeof(SDE_SSQ_HED));
}

int SdeSsqTblGet(short blk, short req, SDE_SSQ_TBL *tbl) {
    SDE_SSQ_HED *hed = &Sde_ssq_hed[blk];

    if (req >= (short)hed->m_TblMax) {
        SdeSsqTblClear(blk, req, tbl);
        return -1;
    }
    SDE_SSQ_TBL *src = hed->m_pTbl;
    src += req;
    if (src->m_Attr & SDE_SSQ_TBL::ATTR_DUMMY) {
        SdeSsqTblClear(blk, req, tbl);
        return -1;
    }
    *tbl = *src;
    tbl->m_BlkNo = blk;
    tbl->m_ReqNo = req;
    return 0;
}

void SdeSsqTblClear(short blk, short req, SDE_SSQ_TBL *tbl) {
    memset(tbl, 0, sizeof(SDE_SSQ_TBL));
    tbl->m_ReqNo = req;
    tbl->m_BlkNo = blk;
    tbl->m_Attr = SDE_SSQ_TBL::ATTR_DUMMY;
}

int SdeSsqPlay(SDE_SSQ_TBL *tbl) {
    if (tbl->m_Attr & SDE_SSQ_TBL::ATTR_DUMMY) {
        return 0;
    }
    SDE_SSQ_REQ *req = SdeSsqReqGet();
    if (req == 0) {
        return 0;
    }
    req->m_BeFlag = 1;
    req->m_SndId = SdeSndIdGet();
    req->m_Type = tbl->m_Type;
    req->m_Kind = SDE_KIND_SSQ;
    req->m_Ctrl = -1;
    req->m_Tbl = *tbl;
    return req->m_SndId;
}

int SdeSsqParamSet(int id, SDE_SSQ_TBL *tbl) {
    SDE_SSQ_REQ *req = SdeSsqReqGet();

    if (req == 0) {
        return -1;
    }
    req->m_BeFlag = 1;
    req->m_SndId = id;
    req->m_Type = SDE_SSQ_REQ::TYPE_CTRL;
    req->m_Kind = SDE_KIND_SSQ;
    req->m_Ctrl = SDE_SSQ_REQ::CTRL_PARAM;
    req->m_Tbl = *tbl;
    return 0;
}

int SdeSsqFadeSet(int id, short end, short time) {
    int ret;

    if (id == 0) {
        ret = SdeSsqFadeSetAll(end, time);
    } else {
        ret = SdeSsqFadeSetId(id, end, time);
    }
    return ret;
}

int SdeSsqFadeSetAll(short end, short time) {
    for (int i = 0; i < SDE_SSQ_MAX; i++) {
        SDE_SSQ_WORK *work = &Sde_ssq_work[i];

        if (work->m_BeFlag) {
            if (SdeSsqFadeSetId(work->m_SndId, end, time) == -1) {
                return -1;
            }
        }
    }
    return 0;
}

int SdeSsqFadeSetId(int id, short end, short time) {
    SDE_SSQ_REQ *req = SdeSsqReqGet();

    if (req == 0) {
        return -1;
    }
    req->m_BeFlag = 1;
    req->m_SndId = id;
    req->m_Type = SDE_SSQ_REQ::TYPE_CTRL;
    req->m_Kind = SDE_KIND_SSQ;
    req->m_Ctrl = SDE_SSQ_REQ::CTRL_FADE;
    req->m_Tbl.m_Fade.m_End = end;
    req->m_Tbl.m_Fade.m_Time = time;
    return 0;
}

int SdeSsqStatGet(int id) {
    if (SdeSsqReqSearchId(id)) {
        return SDE_SSQ_STAT_REQ;
    }
    SDE_SSQ_WORK *work = SdeSsqWorkSearchId(id);
    if (work == 0) {
        return 0;
    }
    int stat = SDE_SSQ_STAT_PLAY;
    if (work->m_BeFlag & SDE_SSQ_WORK::BE_FADE) {
        stat |= SDE_SSQ_STAT_FADE;
    }
    return stat;
}

void SdeSsqMain() {
    SdeSsqVolReset();
    SdeSsqReqMain();
    SdeSsqWorkMain();
    SdeIssReqMain();
}

void SdeSsqVolReset() {
    SDE_SYSTEM_WORK *sys = &Sde_system;

    if (sys->m_ResetFlag & SDE_SYSTEM_WORK::SSQ_VOL) {
        sys->m_ResetFlag &= ~SDE_SYSTEM_WORK::SSQ_VOL;
        SdeVoiceReset(SDE_KIND_SSQ, SDE_RESET_VOL);
    }
    if (sys->m_ResetFlag & SDE_SYSTEM_WORK::SSQ_PAN) {
        sys->m_ResetFlag &= ~SDE_SYSTEM_WORK::SSQ_PAN;
        SdeVoiceReset(SDE_KIND_SSQ, SDE_RESET_PAN);
    }
}

void SdeSsqReqMain() {
    for (int i = 0; i < SDE_SSQ_REQ_MAX; i++) {
        SDE_SSQ_REQ *req = &Sde_ssq_req[i];

        if (req->m_BeFlag) {
            if (req->m_Type & SDE_SSQ_REQ::TYPE_CTRL) {
                SdeSsqReqCtrl(req);
            } else {
                SdeSsqReqPlay(req);
            }
            req->m_BeFlag = 0;
        }
    }
}

int SdeSsqReqPlay(SDE_SSQ_REQ *req) {
    SDE_SSQ_WORK *work = SdeSsqWorkGet(&req->m_Tbl);

    if (work == 0) {
        return -1;
    }
    work->m_BeFlag = 1;
    work->m_SndId = req->m_SndId;
    work->m_BlkNo = req->m_Tbl.m_BlkNo;
    work->m_ReqNo = req->m_Tbl.m_ReqNo;
    work->m_SsqNo = req->m_Tbl.m_SsqNo;
    work->m_Type = req->m_Tbl.m_Type;
    work->m_ChNo = req->m_Tbl.m_ChNo;
    work->m_Prio = req->m_Tbl.m_Prio;
    work->m_SetFlag = 0;
    work->m_Flag = req->m_Tbl.m_Flag;
    work->m_Attr = req->m_Tbl.m_Attr;
    work->m_Fade.m_Vol = req->m_Tbl.m_Fade.m_Vol;
    work->m_Fade.m_End = 0;
    work->m_Fade.m_Spd = 0;
    work->m_Fade.m_Time = 0;
    work->m_SteVol = req->m_Tbl.m_SteVol;
    work->m_SrdVol = req->m_Tbl.m_SrdVol;
    work->m_OutSteVol = SdeVolMul(work->m_SteVol, work->m_Fade.m_Vol);
    work->m_OutSrdVol = SdeVolMul(work->m_SrdVol, work->m_Fade.m_Vol);
    work->m_StePan = req->m_Tbl.m_StePan;
    work->m_Pitch = req->m_Tbl.m_Pitch;
    int *seq = Sde_ssq_hed[work->m_BlkNo].m_pSeq;
    SDE_SSQ_CMD *cmd = (SDE_SSQ_CMD *)((char *)seq + seq[work->m_SsqNo]);
    work->m_pTop = cmd;
    work->m_pCmd = cmd;
    work->m_pLoop = cmd;
    work->m_Wait = cmd->m_Wait;
    work->m_Trk = cmd->m_Trk;
    work->m_Cmd = cmd->m_Cmd;
    SdeSsqNoteInit(work);
    return 0;
}

void SdeSsqNoteInit(SDE_SSQ_WORK *work) {
    for (int i = 0; i < SDE_SSQ_WORK::NOTE_MAX; i++) {
        SDE_SSQ_NOTE *note = &work->m_Note[i];

        note->m_BeFlag = 0;
        note->m_No = i;
        note->m_SndId = 0;
        note->m_Delay = 0;
    }
}

int SdeSsqReqCtrl(SDE_SSQ_REQ *req) {
    SDE_SSQ_WORK *work = SdeSsqWorkSearchId(req->m_SndId);

    if (work == 0) {
        return -1;
    }
    if (req->m_Ctrl == SDE_SSQ_REQ::CTRL_FADE) {
        SdeSsqReqFade(work, req);
    } else {
        SdeSsqReqParam(work, req);
    }
    return 0;
}

void SdeSsqReqFade(SDE_SSQ_WORK *work, SDE_SSQ_REQ *req) {
    SDE_FADE *fade = &req->m_Tbl.m_Fade;

    if (fade->m_Time == 0 || fade->m_Time == -1) {
        SdeSsqWorkStop(work, fade->m_Time);
        return;
    }
    work->m_Fade.m_End = fade->m_End << 8;
    work->m_Fade.m_Time = fade->m_Time;
    SdeFadeSpdSet(&work->m_Fade);
    work->m_BeFlag |= SDE_SSQ_WORK::BE_FADE;
}

void SdeSsqReqParam(SDE_SSQ_WORK *work, SDE_SSQ_REQ *req) {
    if (req->m_Tbl.m_SetFlag & 1) {
        work->m_SteVol = req->m_Tbl.m_SteVol;
        work->m_SetFlag |= SDE_SSQ_WORK::SET_VOL;
    }
    if (req->m_Tbl.m_SetFlag & 2) {
        work->m_SrdVol = req->m_Tbl.m_SrdVol;
        work->m_SetFlag |= SDE_SSQ_WORK::SET_VOL;
    }
    if (req->m_Tbl.m_SetFlag & 4) {
        work->m_StePan = req->m_Tbl.m_StePan;
        work->m_SetFlag |= SDE_SSQ_WORK::SET_PAN;
    }
    if (req->m_Tbl.m_SetFlag & 8) {
        work->m_Pitch = req->m_Tbl.m_Pitch;
        work->m_SetFlag |= SDE_SSQ_WORK::SET_PITCH;
    }
}

void SdeSsqWorkMain() {
    for (int i = 0; i < SDE_SSQ_MAX; i++) {
        SDE_SSQ_WORK *work = &Sde_ssq_work[i];

        if (work->m_BeFlag) {
            if (work->m_BeFlag & SDE_SSQ_WORK::BE_END) {
                SdeSsqEndWait(work);
            } else {
                SdeSsqCmdMain(work);
            }
            if (work->m_BeFlag) {
                SdeSsqNoteMain(work);
                SdeSsqFadeMain(work);
                SdeSsqOutMain(work);
            }
        }
    }
}

void SdeSsqEndWait(SDE_SSQ_WORK *work) {
    if (SdeChannelSearchSub(work->m_SndId) == 0) {
        work->m_BeFlag = 0;
        work->m_SndId = 0;
    }
}

void SdeSsqCmdMain(SDE_SSQ_WORK *work) {
    while (1) {
        if (work->m_Wait == 0) {
            int ret = Sde_ssq_cmd[work->m_Cmd](work, &work->m_Note[work->m_Trk]);
            if (work->m_BeFlag & SDE_SSQ_WORK::BE_END) {
                break;
            }
            if (ret == 0) {
                work->m_pCmd++;
            }
            work->m_Wait = work->m_pCmd->m_Wait;
            work->m_Trk = work->m_pCmd->m_Trk;
            work->m_Cmd = work->m_pCmd->m_Cmd;
            if (work->m_Wait) {
                work->m_Wait--;
                break;
            }
        } else {
            work->m_Wait--;
            break;
        }
    }
}

int SdeSsqCmdNop(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note) {
    return 0;
}

int SdeSsqCmdNoteOn(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note) {
    if ((note->m_BeFlag & SDE_SSQ_NOTE::BE_USE) && !(note->m_BeFlag & SDE_SSQ_NOTE::BE_PLAY)) {
        return 0;
    }
    note->m_BeFlag = SDE_SSQ_NOTE::BE_USE;
    note->m_SndId = SdeSndIdGet();
    note->m_BlkNo = work->m_BlkNo;
    note->m_ReqNo = work->m_pCmd->m_ReqNo;
    SdeSsqNoteSet(work, note);
    return 0;
}

int SdeSsqCmdNoteOff(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note) {
    SDE_ISS_REQ *req = SdeIssReqGet();

    if (req == 0) {
        return 0;
    }
    req->m_BeFlag = 1;
    req->m_SndId = note->m_SndId;
    req->m_OwnerId = work->m_SndId;
    req->m_Type = SDE_ISS_REQ::TYPE_CTRL;
    req->m_Kind = SDE_KIND_SSQ;
    req->m_Time = -1;
    req->m_Ctrl = 0;
    req->m_OwnerNo = work->m_No;
    req->m_OwnerTrk = note->m_No;
    SdeSsqIssReqSet(work, req);
    return 0;
}

int SdeSsqCmdNoteParam(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note) {
    SdeSsqNoteSet(work, note);
    SDE_ISS_REQ *req = SdeIssReqGet();
    if (req == 0) {
        return 0;
    }
    req->m_BeFlag = 1;
    req->m_SndId = note->m_SndId;
    req->m_OwnerId = work->m_SndId;
    req->m_Type = SDE_ISS_REQ::TYPE_CTRL;
    req->m_Kind = SDE_KIND_SSQ;
    req->m_Ctrl = 1;
    req->m_Time = 0;
    req->m_OwnerNo = work->m_No;
    req->m_OwnerTrk = note->m_No;
    SdeSsqIssReqSet(work, req);
    req->m_Tbl.m_SetFlag = 0xD;
    req->m_Tbl.m_SteVol = note->m_Vol;
    req->m_Tbl.m_SrdVol = note->m_Vol;
    req->m_Tbl.m_StePan = note->m_Pan;
    req->m_Tbl.m_PitchAdd = note->m_Pitch;
    return 0;
}

int SdeSsqCmdLoopTop(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note) {
    work->m_pCmd++;
    work->m_pLoop = work->m_pCmd;
    return 1;
}

int SdeSsqCmdLoopEnd(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note) {
    work->m_pCmd = work->m_pLoop;
    return 1;
}

int SdeSsqCmdEnd(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note) {
    work->m_BeFlag |= SDE_SSQ_WORK::BE_END;
    return 1;
}

void SdeSsqNoteMain(SDE_SSQ_WORK *work) {
    for (int i = 0; i < SDE_SSQ_WORK::NOTE_MAX; i++) {
        SDE_SSQ_NOTE *note = &work->m_Note[i];

        if (note->m_BeFlag && !(note->m_BeFlag & SDE_SSQ_NOTE::BE_PLAY)) {
            if (note->m_Delay == 0) {
                note->m_BeFlag |= SDE_SSQ_NOTE::BE_PLAY;
                SdeSsqNotePlay(work, note);
            } else {
                note->m_Delay--;
            }
        }
    }
}

void SdeSsqFadeMain(SDE_SSQ_WORK *work) {
    if (work->m_BeFlag & SDE_SSQ_WORK::BE_FADE) {
        if (work->m_Fade.m_Vol == work->m_Fade.m_End) {
            work->m_BeFlag &= ~SDE_SSQ_WORK::BE_FADE;
            if (work->m_Fade.m_Vol == 0) {
                SdeSsqWorkStop(work, 0);
            }
        } else {
            SdeFadeStep(&work->m_Fade);
            work->m_SetFlag |= SDE_SSQ_WORK::SET_VOL;
        }
    }
}

void SdeSsqOutMain(SDE_SSQ_WORK *work) {
    if (work->m_SetFlag & SDE_SSQ_WORK::SET_VOL) {
        work->m_OutSteVol = SdeVolMul(work->m_SteVol, work->m_Fade.m_Vol);
        work->m_OutSrdVol = SdeVolMul(work->m_SrdVol, work->m_Fade.m_Vol);
        SdeSsqVoiceSet(work, SDE_SSQ_WORK::SET_VOL);
    }
    if (work->m_SetFlag & SDE_SSQ_WORK::SET_PAN) {
        SdeSsqVoiceSet(work, SDE_SSQ_WORK::SET_PAN);
    }
    if (work->m_SetFlag & SDE_SSQ_WORK::SET_PITCH) {
        SdeSsqVoiceSet(work, SDE_SSQ_WORK::SET_PITCH);
    }
    work->m_SetFlag = 0;
}

void SdeSsqNoteSet(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note) {
    SDE_SSQ_CMD *cmd = work->m_pCmd;

    note->m_Vol = cmd->m_Vol;
    note->m_Pan = cmd->m_Pan;
    note->m_Pitch = cmd->m_Pitch;
    int rnd = cmd->m_DelayRnd;
    if (rnd == 0) {
        note->m_Delay = 0;
    } else {
        short delay;
        if (rnd <= 16) {
            delay = SdeRnd() % (rnd + 1);
        } else {
            delay = SdeRnd() % 17u * (rnd / 16);
        }
        note->m_Delay = delay;
    }
}

SDE_SSQ_REQ *SdeSsqReqGet() {
    for (int i = 0; i < SDE_SSQ_REQ_MAX; i++) {
        SDE_SSQ_REQ *req = &Sde_ssq_req[i];

        if (req->m_BeFlag == 0) {
            return req;
        }
    }
    return 0;
}

SDE_SSQ_REQ *SdeSsqReqSearchId(int id) {
    for (int i = 0; i < SDE_SSQ_REQ_MAX; i++) {
        SDE_SSQ_REQ *req = &Sde_ssq_req[i];

        if (req->m_BeFlag && !(req->m_Type & SDE_SSQ_REQ::TYPE_CTRL)) {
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

SDE_SSQ_WORK *SdeSsqWorkGet(SDE_SSQ_TBL *tbl) {
    SDE_SSQ_WORK *work = &Sde_ssq_work[tbl->m_WorkNo];

    if (work->m_BeFlag == 0) {
        return work;
    }
    if (tbl->m_Prio < work->m_Prio) {
        return 0;
    }
    if (tbl->m_Prio == work->m_Prio && !(tbl->m_Attr & SDE_SSQ_TBL::ATTR_CHANGE)) {
        return 0;
    }
    SdeSsqWorkStop(work, -1);
    return work;
}

SDE_SSQ_WORK *SdeSsqWorkSearchId(int id) {
    for (int i = 0; i < SDE_SSQ_MAX; i++) {
        SDE_SSQ_WORK *work = &Sde_ssq_work[i];

        if (work->m_BeFlag) {
            if (id == 0) {
                return work;
            }
            if (work->m_SndId == id) {
                return work;
            }
        }
    }
    return 0;
}

void SdeSsqWorkStop(SDE_SSQ_WORK *work, short time) {
    for (int i = 0; i < SDE_VOICE_HARD; i++) {
        SDE_VOICE *voice = &Sde_voice[i];

        if (voice->m_BeFlag && (voice->m_Kind & SDE_KIND_SSQ) && voice->m_OwnerId == work->m_SndId) {
            SdeVoiceFadeOut(voice, time);
        }
    }
    work->m_BeFlag = 0;
    work->m_SndId = 0;
}

void SdeSsqNotePlay(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note) {
    SDE_ISS_TBL *tbl = Sde_ssq_hed[work->m_BlkNo].m_pIss;
    tbl += note->m_ReqNo;

    if (tbl->m_Attr & SDE_ISS_TBL::ATTR_DUMMY) {
        return;
    }
    SDE_ISS_REQ *req = SdeIssReqGet();
    if (req) {
        unsigned short attr = SDE_ISS_TBL::ATTR_NO_DIST | SDE_ISS_TBL::ATTR_NO_SRD | SDE_ISS_TBL::ATTR_NO_SRD_DPL | SDE_ISS_TBL::ATTR_PRIO_F;

        req->m_BeFlag = 3;
        req->m_SndId = note->m_SndId;
        req->m_OwnerId = work->m_SndId;
        req->m_Type = work->m_Type;
        req->m_Kind = SDE_KIND_SSQ;
        req->m_Ctrl = -1;
        req->m_Time = 0;
        req->m_OwnerNo = work->m_No;
        req->m_OwnerTrk = note->m_No;
        SdeSsqIssReqSet(work, req);
        req->m_Tbl.m_BlkNo = note->m_BlkNo;
        req->m_Tbl.m_ReqNo = note->m_ReqNo;
        req->m_Tbl.m_SmpNo = tbl->m_SmpNo;
        req->m_Tbl.m_ChNo = work->m_ChNo + note->m_No;
        req->m_Tbl.m_ChMax = 0;
        req->m_Tbl.m_Prio = 127;
        req->m_Tbl.m_SrdType = 0;
        req->m_Tbl.m_SetFlag = 0;
        req->m_Tbl.m_Flag = work->m_Flag;
        req->m_Tbl.m_Attr = attr;
        req->m_Tbl.m_SteVol = note->m_Vol;
        req->m_Tbl.m_SrdVol = note->m_Vol;
        req->m_Tbl.m_StePan = note->m_Pan;
        req->m_Tbl.m_SrdDir = 0;
        req->m_Tbl.m_PitchMin = tbl->m_PitchMin;
        req->m_Tbl.m_PitchMax = tbl->m_PitchMax;
        req->m_Tbl.m_PitchAdd = note->m_Pitch;
        req->m_Tbl.m_Curve = -1;
        req->m_Tbl.m_Free[1] = 0;
        req->m_Tbl.m_Free[0] = 0;
        req->m_Tbl.m_Free[3] = 0;
        req->m_Tbl.m_Free[2] = 0;
    }
}

void SdeSsqIssReqSet(SDE_SSQ_WORK *work, SDE_ISS_REQ *req) {
    req->m_SsqFlag = work->m_Attr;
    req->m_SteVol = work->m_OutSteVol;
    req->m_SrdVol = work->m_OutSrdVol;
    req->m_Pan = work->m_StePan;
    req->m_Pitch = work->m_Pitch;
}

void SdeSsqVoiceSet(SDE_SSQ_WORK *work, unsigned short type) {
    for (int i = 0; i < SDE_VOICE_HARD; i++) {
        SDE_VOICE *voice = &Sde_voice[i];

        if (voice->m_BeFlag && (voice->m_Kind & SDE_KIND_SSQ) && voice->m_OwnerId == work->m_SndId) {
            switch (type) {
            case SDE_SSQ_WORK::SET_VOL:
                voice->m_ReqSteVol = work->m_OutSteVol;
                voice->m_ReqSrdVol = work->m_OutSrdVol;
                voice->m_SetFlag |= SDE_VOICE::SET_VOL | SDE_VOICE::SET_OUT;
                break;
            case SDE_SSQ_WORK::SET_PAN:
                voice->m_ReqPan = work->m_StePan;
                voice->m_SetFlag |= SDE_VOICE::SET_PAN | SDE_VOICE::SET_OUT;
                break;
            case SDE_SSQ_WORK::SET_PITCH:
                voice->m_ReqPitch = work->m_Pitch;
                voice->m_SetFlag |= SDE_VOICE::SET_PITCH;
                break;
            }
        }
    }
}

void SdeStrMain() {
    SdeStrVolReset();
    SdeStrReqMain();
    SdeStrWorkMain();
    SdeIssReqMain();
}

void SdeStrVolReset() {
    SDE_SYSTEM_WORK *sys = &Sde_system;

    if (sys->m_ResetFlag & SDE_SYSTEM_WORK::STR_VOL) {
        sys->m_ResetFlag &= ~SDE_SYSTEM_WORK::STR_VOL;
        SdeVoiceReset(SDE_KIND_STR, SDE_RESET_VOL);
    }
    if (sys->m_ResetFlag & SDE_SYSTEM_WORK::STR_PAN) {
        sys->m_ResetFlag &= ~SDE_SYSTEM_WORK::STR_PAN;
        SdeVoiceReset(SDE_KIND_STR, SDE_RESET_PAN);
    }
}

void SdeStrReqMain() {
    for (int i = 0; i < SDE_STR_REQ_MAX; i++) {
        SDE_STR_REQ *req = &Sde_str_req[i];

        if (req->m_BeFlag) {
            if (req->m_Type & SDE_STR_REQ::TYPE_CTRL) {
                SdeStrReqCtrl(req);
                req->m_BeFlag = 0;
            } else {
                SdeStrReqPlay(req);
                req->m_BeFlag = 0;
            }
        }
    }
}

int SdeStrReqPlay(SDE_STR_REQ *req) {
    SDE_STR_WORK *work = &Sde_str_work[req->m_StrCh];
    unsigned int i;

    if (work->m_BeFlag) {
        return -1;
    }
    work->m_BeFlag = 1;
    work->m_SndId = req->m_SndId;
    work->m_BlkNo = req->m_Tbl.m_BlkNo;
    work->m_ReqNo = req->m_Tbl.m_ReqNo;
    work->m_StrNo = req->m_Tbl.m_StrNo;
    work->m_Type = req->m_Type;
    work->m_Kind = SDE_KIND_STR;
    work->m_SetFlag = 0;
    work->m_Flag = req->m_Tbl.m_Flag;
    work->m_State = SDE_STR_WORK::STATE_INIT;
    work->m_StopReq = 0;
    work->m_SteVol = req->m_Tbl.m_SteVol;
    work->m_SrdVol = req->m_Tbl.m_SrdVol;
    for (i = 0; i < SDE_STR_TBL::FADE_MAX; i++) {
        if (i <= (req->m_Tbl.m_TrkMax - 1) / 2) {
            work->m_Fade[i].m_Vol = req->m_Tbl.m_Fade[i].m_Vol;
        } else {
            work->m_Fade[i].m_Vol = 0;
        }
        work->m_Fade[i].m_End = 0;
        work->m_Fade[i].m_Spd = 0;
        work->m_Fade[i].m_Time = 0;
        work->m_OutSteVol[i] = SdeVolMul(work->m_SteVol, work->m_Fade[i].m_Vol);
        work->m_OutSrdVol[i] = SdeVolMul(work->m_SrdVol, work->m_Fade[i].m_Vol);
    }
    work->m_FadeBit = req->m_Tbl.m_FadeBit;
    work->m_StePan[0] = req->m_Tbl.m_StePan[0];
    work->m_StePan[1] = req->m_Tbl.m_StePan[1];
    work->m_SrdDir[0] = 0;
    work->m_SrdDir[1] = 0;
    work->m_TrkMax = req->m_Tbl.m_TrkMax;
    work->m_SmpRate = req->m_Tbl.m_SmpRate;
    work->m_Ofst = req->m_Tbl.m_Ofst;
    work->m_Size = req->m_Tbl.m_Size;
    work->m_LoopTop = req->m_Tbl.m_LoopTop;
    work->m_LoopEnd = req->m_Tbl.m_LoopEnd;
    for (i = 0; i < SDE_STR_WORK::TRK_MAX; i++) {
        work->m_TrkId[i] = 0;
    }
    for (i = 0; i < work->m_TrkMax; i++) {
        SdeStrTrkPlay(work, &req->m_Tbl, i);
    }
    return 0;
}

int SdeStrTrkPlay(SDE_STR_WORK *work, SDE_STR_TBL *tbl, unsigned int trk) {
    work->m_TrkId[trk] = SdeSndIdGet();
    SDE_ISS_REQ *req = SdeIssReqGet();
    if (req == 0) {
        return -1;
    }
    req->m_BeFlag = 1;
    req->m_SndId = work->m_TrkId[trk];
    req->m_OwnerId = work->m_SndId;
    req->m_Type = work->m_Type;
    req->m_Kind = SDE_KIND_STR;
    req->m_Ctrl = -1;
    req->m_Time = 0;
    req->m_OwnerNo = work->m_No;
    req->m_OwnerTrk = trk;
    req->m_SsqFlag = 0;
    req->m_SteVol = work->m_OutSteVol[trk / 2];
    req->m_SrdVol = work->m_OutSrdVol[trk / 2];
    req->m_Pan = work->m_StePan[trk % 2];
    req->m_Pitch = 0;
    req->m_Tbl.m_BlkNo = -1;
    req->m_Tbl.m_ReqNo = -1;
    req->m_Tbl.m_SmpNo = -1;
    req->m_Tbl.m_ChNo = tbl->m_ChNo + trk;
    req->m_Tbl.m_ChMax = 0;
    req->m_Tbl.m_Prio = 127;
    req->m_Tbl.m_SrdType = 0;
    req->m_Tbl.m_SetFlag = 0;
    unsigned short attr = SDE_ISS_TBL::ATTR_NO_DIST | SDE_ISS_TBL::ATTR_NO_SRD | SDE_ISS_TBL::ATTR_NO_SRD_DPL | SDE_ISS_TBL::ATTR_PRIO_F;
    if (work->m_Flag & SDE_STR_TBL::FLAG_EFX) {
        req->m_Tbl.m_Flag = 1;
    } else {
        req->m_Tbl.m_Flag = 0;
    }
    req->m_Tbl.m_Attr = attr;
    req->m_Tbl.m_SteVol = work->m_SteVol;
    req->m_Tbl.m_SrdVol = work->m_SrdVol;
    req->m_Tbl.m_StePan = work->m_StePan[trk % 2];
    req->m_Tbl.m_SrdDir = 0;
    req->m_Tbl.m_PitchMin = 0;
    req->m_Tbl.m_PitchMax = 0;
    req->m_Tbl.m_PitchAdd = 0;
    req->m_Tbl.m_Curve = -1;
    req->m_Tbl.m_Free[1] = 0;
    req->m_Tbl.m_Free[0] = 0;
    req->m_Tbl.m_Free[3] = 0;
    req->m_Tbl.m_Free[2] = 0;
    return 0;
}

int SdeStrReqCtrl(SDE_STR_REQ *req) {
    SDE_STR_WORK *work = &Sde_str_work[req->m_StrCh];

    if (work->m_BeFlag == 0) {
        return -1;
    }
    switch (req->m_Ctrl) {
    case SDE_STR_REQ::CTRL_FADE:
        SdeStrReqFade(work, req);
        break;
    case SDE_STR_REQ::CTRL_PARAM:
        SdeStrReqParam(work, req);
        break;
    case SDE_STR_REQ::CTRL_STOP:
        work->m_StopReq = 1;
        break;
    }
    return 0;
}

void SdeStrReqFade(SDE_STR_WORK *work, SDE_STR_REQ *req) {
    int bit = 1;

    work->m_FadeBit = req->m_Tbl.m_FadeBit;
    for (int i = 0; i < SDE_STR_TBL::FADE_MAX; i++) {
        if (work->m_FadeBit & bit) {
            work->m_Fade[i].m_End = req->m_Tbl.m_Fade[i].m_End << 8;
            work->m_Fade[i].m_Time = req->m_Tbl.m_Fade[i].m_Time;
            SdeFadeSpdSet(&work->m_Fade[i]);
        }
        bit <<= 1;
    }
    work->m_BeFlag |= SDE_STR_WORK::BE_FADE;
}

void SdeStrReqParam(SDE_STR_WORK *work, SDE_STR_REQ *req) {
    if (req->m_Tbl.m_SetFlag & 1) {
        work->m_SteVol = req->m_Tbl.m_SteVol;
        work->m_SetFlag |= SDE_STR_WORK::SET_VOL;
    }
    if (req->m_Tbl.m_SetFlag & 2) {
        work->m_SrdVol = req->m_Tbl.m_SrdVol;
        work->m_SetFlag |= SDE_STR_WORK::SET_VOL;
    }
    if (req->m_Tbl.m_SetFlag & 4) {
        work->m_StePan[0] = req->m_Tbl.m_StePan[0];
        work->m_StePan[1] = req->m_Tbl.m_StePan[1];
        work->m_SetFlag |= SDE_STR_WORK::SET_PAN;
    }
}

void SdeStrWorkMain() {
    for (int i = 0; i < SDE_STR_MAX; i++) {
        SDE_STR_WORK *work = &Sde_str_work[i];

        if (work->m_BeFlag) {
            Sde_str_state[work->m_State](work);
        }
    }
}

void SdeStrStateInit(SDE_STR_WORK *work) {
    work->m_State = SDE_STR_WORK::STATE_WAIT;
}

void SdeStrStateWait(SDE_STR_WORK *work) {
    if ((work->m_BeFlag & SDE_STR_WORK::BE_FADE) && work->m_Fade[0].m_End == 0) {
        work->m_BeFlag &= ~SDE_STR_WORK::BE_FADE;
        SdeStrWorkEnd(work);
        return;
    }
    if ((work->m_BeFlag & SDE_STR_WORK::BE_PLAY) && work->m_StopReq) {
        work->m_BeFlag |= SDE_STR_WORK::BE_END;
        work->m_State = SDE_STR_WORK::STATE_PLAY;
    }
}

void SdeStrStatePlay(SDE_STR_WORK *work) {
    if (!(work->m_BeFlag & SDE_STR_WORK::BE_ERROR)) {
        if (work->m_BeFlag & SDE_STR_WORK::BE_EMPTY) {
            work->m_State = SDE_STR_WORK::STATE_END;
            return;
        }
        SdeStrFadeMain(work);
    }
    SdeStrOutMain(work);
}

void SdeStrStateEnd(SDE_STR_WORK *work) {
}

void SdeStrFadeMain(SDE_STR_WORK *work) {
    int i;

    if (work->m_BeFlag & SDE_STR_WORK::BE_FADE) {
        for (i = 0; i < SDE_STR_TBL::FADE_MAX; i++) {
            SdeStrFadeTrk(work, i);
        }
        if (work->m_FadeBit == 0) {
            work->m_BeFlag &= ~SDE_STR_WORK::BE_FADE;
            for (i = 0; i < SDE_STR_TBL::FADE_MAX; i++) {
                if (work->m_Fade[i].m_Vol) {
                    return;
                }
            }
            SdeStrWorkEnd(work);
        }
    }
}

void SdeStrFadeTrk(SDE_STR_WORK *work, int no) {
    int bit = 1 << no;

    if (bit & work->m_FadeBit) {
        if (work->m_Fade[no].m_Vol == work->m_Fade[no].m_End) {
            work->m_FadeBit &= ~bit;
        } else {
            SdeFadeStep(&work->m_Fade[no]);
            work->m_SetFlag |= SDE_STR_WORK::SET_VOL;
        }
    }
}

void SdeStrOutMain(SDE_STR_WORK *work) {
    if (work->m_SetFlag & SDE_STR_WORK::SET_VOL) {
        for (int i = 0; i < SDE_STR_TBL::FADE_MAX; i++) {
            work->m_OutSteVol[i] = SdeVolMul(work->m_SteVol, work->m_Fade[i].m_Vol);
            work->m_OutSrdVol[i] = SdeVolMul(work->m_SrdVol, work->m_Fade[i].m_Vol);
        }
        SdeStrVoiceSet(work, SDE_STR_WORK::SET_VOL);
    }
    if (work->m_SetFlag & SDE_STR_WORK::SET_PAN) {
        SdeStrVoiceSet(work, SDE_STR_WORK::SET_PAN);
    }
    work->m_SetFlag = 0;
}

void SdeStrIopStatGet() {
    for (int i = 0; i < SDE_STR_MAX; i++) {
        SDE_STR_WORK *work = &Sde_str_work[i];
        SDE_STR_STAT *stat = &Sde_str_stat[i];

        if (work->m_BeFlag == 0 || work->m_SndId != stat->m_SndId) {
            continue;
        }
        if (stat->m_Stat & SDE_STR_STAT::STAT_ERROR) {
            if (!(work->m_BeFlag & SDE_STR_WORK::BE_ERROR)) {
                work->m_BeFlag |= SDE_STR_WORK::BE_ERROR;
            }
            continue;
        }
        if (work->m_BeFlag & SDE_STR_WORK::BE_ERROR) {
            work->m_BeFlag &= ~SDE_STR_WORK::BE_ERROR;
        }
        if (stat->m_Stat & SDE_STR_STAT::STAT_EMPTY) {
            if (!(work->m_BeFlag & SDE_STR_WORK::BE_EMPTY)) {
                work->m_BeFlag |= SDE_STR_WORK::BE_EMPTY;
            }
        }
        if (stat->m_Stat & SDE_STR_STAT::STAT_FREE) {
            work->m_BeFlag = 0;
            work->m_SndId = 0;
            for (int j = 0; j < SDE_STR_WORK::TRK_MAX; j++) {
                work->m_TrkId[j] = 0;
            }
            continue;
        }
        if (!(work->m_BeFlag & SDE_STR_WORK::BE_PLAY)) {
            if (stat->m_Stat & SDE_STR_STAT::STAT_PLAY) {
                work->m_BeFlag |= SDE_STR_WORK::BE_PLAY;
            }
        }
    }
}

void SdeStrOutSet() {
    for (int i = 0; i < SDE_STR_MAX; i++) {
        SDE_STR_WORK *work = &Sde_str_work[i];
        SDE_STR_OUT *out = &Sde_str_out[i];

        if (work->m_BeFlag == 0) {
            out->m_BeFlag = 0;
            out->m_SndId = 0;
        } else {
            out->m_BeFlag = work->m_BeFlag;
            out->m_Type = work->m_Type;
            out->m_Kind = work->m_Kind;
            out->m_SndId = work->m_SndId;
            out->m_BlkNo = work->m_BlkNo;
            out->m_ReqNo = work->m_ReqNo;
            out->m_StrNo = work->m_StrNo;
            out->m_Flag = work->m_Flag;
            out->m_TrkMax = work->m_TrkMax;
            out->m_SmpRate = work->m_SmpRate;
            out->m_Ofst = work->m_Ofst;
            out->m_Size = work->m_Size;
            out->m_LoopTop = work->m_LoopTop;
            out->m_LoopEnd = work->m_LoopEnd;
        }
    }
}

SDE_STR_REQ *SdeStrReqGet() {
    for (int i = 0; i < SDE_STR_REQ_MAX; i++) {
        SDE_STR_REQ *req = &Sde_str_req[i];

        if (req->m_BeFlag == 0) {
            return req;
        }
    }
    return 0;
}

SDE_STR_REQ *SdeStrReqSearch(short ch) {
    for (int i = 0; i < SDE_STR_REQ_MAX; i++) {
        SDE_STR_REQ *req = &Sde_str_req[i];

        if (req->m_BeFlag && !(req->m_Type & SDE_STR_REQ::TYPE_CTRL) && req->m_StrCh == ch) {
            return req;
        }
    }
    return 0;
}

void SdeStrWorkEnd(SDE_STR_WORK *work) {
    for (int i = 0; i < SDE_VOICE_HARD; i++) {
        SDE_VOICE *voice = &Sde_voice[i];

        if (voice->m_BeFlag && (voice->m_Kind & SDE_KIND_STR) && voice->m_OwnerId == work->m_SndId) {
            SdeVoiceFadeOut(voice, -1);
        }
    }
    work->m_BeFlag |= SDE_STR_WORK::BE_EMPTY | SDE_STR_WORK::BE_STOP;
    work->m_State = SDE_STR_WORK::STATE_END;
}

void SdeStrVoiceSet(SDE_STR_WORK *work, unsigned short type) {
    for (int i = 0; i < SDE_VOICE_HARD; i++) {
        SDE_VOICE *voice = &Sde_voice[i];

        if (voice->m_BeFlag && (voice->m_Kind & SDE_KIND_STR) && voice->m_OwnerId == work->m_SndId) {
            switch (type) {
            case SDE_STR_WORK::SET_VOL:
                voice->m_ReqSteVol = work->m_OutSteVol[(short)voice->m_OwnerTrk / 2];
                voice->m_ReqSrdVol = work->m_OutSrdVol[(short)voice->m_OwnerTrk / 2];
                voice->m_SetFlag |= SDE_VOICE::SET_VOL | SDE_VOICE::SET_OUT;
                break;
            case SDE_STR_WORK::SET_PAN:
                voice->m_ReqPan = work->m_StePan[(short)voice->m_OwnerTrk % 2];
                voice->m_SetFlag |= SDE_VOICE::SET_PAN | SDE_VOICE::SET_OUT;
                break;
            }
        }
    }
}

void SdeWorkInit() {
    SDE_SYSTEM_WORK *sys = &Sde_system;

    memset(sys, 0, sizeof(SDE_SYSTEM_WORK));
    strcpy(sys->m_Version, "Version 1.100");
    sys->m_IopStat[0] = -1;
    sys->m_VoiceGet = 1;
    sys->m_Rnd = SDE_RND_SEED;
    SdeEfxInit();
    memset(&Sde_rpc, 0, sizeof(SDE_RPC));
    memset(Sde_voice_out, 0, SDE_IOP_BUF_SIZE);
    memset(Sde_voice_stat, 0, SDE_IOP_BUF_SIZE);
    SdeIssInit();
    SdeStrInit();
    SdeSsqInit();
    SdeVoiceWorkInit();
    SdeTestMenuInit();
}

void SdeEfxInit() {
    for (int i = 0; i < SDE_SYSTEM_WORK::CORE_MAX; i++) {
        SDE_EFX *efx = &Sde_system.m_Efx[i];

        efx->m_Type = 1;
        efx->m_DepthL = SDE_EFX::DEPTH_MAX;
        efx->m_DepthR = SDE_EFX::DEPTH_MAX;
        efx->m_Delay = 0;
        efx->m_FeedBack = 0;
        efx->m_EndAdrs = 0x1FFFFF - i * 0x20000;
        efx->m_Size = SdeEfxSizeGet(1);
        efx->m_No = i;
    }
}

void SdeIssInit() {
    memset(Sde_iss_hed, 0, sizeof(SDE_ISS_HED) * 48);
}

void SdeStrInit() {
    int i;

    memset(Sde_str_hed, 0, sizeof(SDE_STR_HED) * SDE_STR_BLK_MAX);
    memset(Sde_str_req, 0, sizeof(SDE_STR_REQ) * SDE_STR_REQ_MAX);
    memset(Sde_str_work, 0, sizeof(SDE_STR_WORK) * SDE_STR_MAX);
    for (i = SDE_STR_REQ_MAX - 1; i >= 0; i--) {
        Sde_str_req[i].m_No = i;
    }
    for (i = SDE_STR_MAX - 1; i >= 0; i--) {
        Sde_str_work[i].m_No = i;
    }
}

void SdeSsqInit() {
    int i;

    memset(Sde_ssq_hed, 0, sizeof(Sde_ssq_hed));
    memset(Sde_ssq_req, 0, sizeof(Sde_ssq_req));
    memset(Sde_ssq_work, 0, sizeof(Sde_ssq_work));
    for (i = SDE_SSQ_REQ_MAX - 1; i >= 0; i--) {
        Sde_ssq_req[i].m_No = i;
    }
    for (i = SDE_SSQ_MAX - 1; i >= 0; i--) {
        Sde_ssq_work[i].m_No = i;
    }
}

void SdeVoiceWorkInit() {
    int i;

    memset(Sde_iss_req, 0, sizeof(Sde_iss_req));
    memset(Sde_channel, 0, sizeof(Sde_channel));
    memset(Sde_voice, 0, sizeof(Sde_voice));
    for (i = 0; i < SDE_ISS_REQ_MAX; i++) {
        Sde_iss_req[i].m_No = i;
        Sde_iss_req[i].m_Type = 0;
        Sde_iss_req[i].m_Kind = 0;
        Sde_iss_req[i].m_Ctrl = -1;
        Sde_iss_req[i].m_OwnerNo = -1;
    }
    for (i = 0; i < SDE_VOICE_MAX; i++) {
        Sde_channel[i].m_No = i;
        Sde_channel[i].m_Type = 0;
        Sde_channel[i].m_Kind = 0;
        Sde_channel[i].m_Prio = 0;
        Sde_voice[i].m_No = i;
        Sde_voice[i].m_Type = 0;
        Sde_voice[i].m_Kind = 0;
    }
}

unsigned char SdeRnd() {
    SDE_SYSTEM_WORK *sys = &Sde_system;
    union {
        unsigned short s;
        unsigned char b[2];
    } rnd;
    short x = (short)sys->m_Rnd * 3;

    x >>= 8;
    rnd.s = sys->m_Rnd;
    rnd.s += x;
    int next = (rnd.s & 0xFF) | ((x & 0xFF) << 8);
    rnd.s = next;
    if (sys->m_Rnd == (short)next) {
        next = sys->m_Rnd;
        next++;
    }
    sys->m_Rnd = next;
    return rnd.b[0];
}

int SdeSndIdGet() {
    SDE_SYSTEM_WORK *sys = &Sde_system;

    sys->m_SndId++;
    if (sys->m_SndId == 0) {
        sys->m_SndId = 1;
    }
    return sys->m_SndId;
}

void SdeFadeSpdSet(SDE_FADE *fade) {
    short diff = fade->m_End - fade->m_Vol;

    fade->m_Spd = diff / fade->m_Time;
    if (fade->m_Spd == 0) {
        if (diff > 0) {
            fade->m_Spd = 1;
        } else {
            fade->m_Spd = -1;
        }
    }
    fade->m_Time = 0;
}

void SdeFadeStep(SDE_FADE *fade) {
    int vol = fade->m_Vol + fade->m_Spd;

    if (fade->m_Spd > 0) {
        if (vol > fade->m_End) {
            vol = fade->m_End;
        }
    } else {
        if (vol < fade->m_End) {
            vol = fade->m_End;
        }
    }
    fade->m_Vol = vol;
    fade->m_Time++;
}

short SdeVolMul(short vol, short adj) {
    int val;

    if (vol == 128) {
        val = 0x7FFF;
    } else {
        val = vol << 8;
    }

    return val * adj / SDE_FADE_VOL_MAX;
}

const float Sde_pan_tbl[361][2] = {
    {1.0f, 0.0f}, {0.9999619f, 0.008726535f}, {0.9998477f, 0.017452406f}, {0.99965733f, 0.026176948f},
    {0.99939084f, 0.034899496f}, {0.99904823f, 0.043619387f}, {0.9986295f, 0.052335955f}, {0.9981348f, 0.06104854f},
    {0.9975641f, 0.06975647f}, {0.9969173f, 0.0784591f}, {0.9961947f, 0.087155744f}, {0.9953962f, 0.09584575f},
    {0.9945219f, 0.104528464f}, {0.9935719f, 0.11320321f}, {0.99254614f, 0.12186934f}, {0.9914449f, 0.13052619f},
    {0.99026805f, 0.1391731f}, {0.9890159f, 0.14780942f}, {0.98768836f, 0.15643446f}, {0.9862856f, 0.1650476f},
    {0.9848077f, 0.17364818f}, {0.9832549f, 0.18223552f}, {0.98162717f, 0.190809f}, {0.9799247f, 0.19936794f},
    {0.9781476f, 0.20791169f}, {0.976296f, 0.21643962f}, {0.97437006f, 0.22495106f}, {0.9723699f, 0.23344536f},
    {0.9702957f, 0.2419219f}, {0.96814764f, 0.25038f}, {0.9659258f, 0.25881904f}, {0.96363044f, 0.26723838f},
    {0.9612617f, 0.27563736f}, {0.95881975f, 0.28401536f}, {0.9563047f, 0.2923717f}, {0.95371693f, 0.3007058f},
    {0.95105654f, 0.309017f}, {0.94832367f, 0.31730467f}, {0.94551855f, 0.32556814f}, {0.9426415f, 0.33380687f},
    {0.9396926f, 0.34202015f}, {0.9366722f, 0.3502074f}, {0.9335804f, 0.35836795f}, {0.9304176f, 0.3665012f},
    {0.92718387f, 0.37460658f}, {0.9238795f, 0.38268343f}, {0.92050487f, 0.39073113f}, {0.9170601f, 0.39874908f},
    {0.9135454f, 0.40673664f}, {0.9099613f, 0.41469324f}, {0.9063078f, 0.42261827f}, {0.90258527f, 0.4305111f},
    {0.89879405f, 0.43837115f}, {0.89493436f, 0.4461978f}, {0.8910065f, 0.4539905f}, {0.8870108f, 0.4617486f},
    {0.88294756f, 0.46947157f}, {0.87881714f, 0.47715876f}, {0.8746197f, 0.4848096f}, {0.8703557f, 0.49242356f},
    {0.8660254f, 0.5f}, {0.8616292f, 0.5075384f}, {0.8571673f, 0.5150381f}, {0.85264015f, 0.52249855f},
    {0.8480481f, 0.52991927f}, {0.8433914f, 0.53729963f}, {0.83867055f, 0.54463905f}, {0.83388585f, 0.551937f},
    {0.82903755f, 0.5591929f}, {0.8241262f, 0.56640625f}, {0.81915206f, 0.57357645f}, {0.8141155f, 0.58070296f},
    {0.809017f, 0.58778524f}, {0.80385685f, 0.59482276f}, {0.7986355f, 0.60181504f}, {0.7933533f, 0.6087614f},
    {0.7880108f, 0.6156615f}, {0.78260815f, 0.62251467f}, {0.777146f, 0.6293204f}, {0.77162457f, 0.63607824f},
    {0.76604444f, 0.64278764f}, {0.76040596f, 0.64944804f}, {0.7547096f, 0.656059f}, {0.7489557f, 0.66262007f},
    {0.7431448f, 0.6691306f}, {0.7372773f, 0.6755902f}, {0.7313537f, 0.6819984f}, {0.7253744f, 0.68835455f},
    {0.7193398f, 0.6946584f}, {0.71325046f, 0.70090926f}, {0.70710677f, 0.70710677f}, {0.70090926f, 0.71325046f},
    {0.6946584f, 0.7193398f}, {0.68835455f, 0.7253744f}, {0.6819984f, 0.7313537f}, {0.6755902f, 0.7372773f},
    {0.6691306f, 0.7431448f}, {0.66262007f, 0.7489557f}, {0.656059f, 0.7547096f}, {0.64944804f, 0.76040596f},
    {0.64278764f, 0.76604444f}, {0.63607824f, 0.77162457f}, {0.6293204f, 0.777146f}, {0.62251467f, 0.78260815f},
    {0.6156615f, 0.7880108f}, {0.6087614f, 0.7933533f}, {0.60181504f, 0.7986355f}, {0.59482276f, 0.80385685f},
    {0.58778524f, 0.809017f}, {0.58070296f, 0.8141155f}, {0.57357645f, 0.81915206f}, {0.56640625f, 0.8241262f},
    {0.5591929f, 0.82903755f}, {0.551937f, 0.83388585f}, {0.54463905f, 0.83867055f}, {0.53729963f, 0.8433914f},
    {0.52991927f, 0.8480481f}, {0.52249855f, 0.85264015f}, {0.5150381f, 0.8571673f}, {0.5075384f, 0.8616292f},
    {0.5f, 0.8660254f}, {0.49242356f, 0.8703557f}, {0.4848096f, 0.8746197f}, {0.47715876f, 0.87881714f},
    {0.46947157f, 0.88294756f}, {0.4617486f, 0.8870108f}, {0.4539905f, 0.8910065f}, {0.4461978f, 0.89493436f},
    {0.43837115f, 0.89879405f}, {0.4305111f, 0.90258527f}, {0.42261827f, 0.9063078f}, {0.41469324f, 0.9099613f},
    {0.40673664f, 0.9135454f}, {0.39874908f, 0.9170601f}, {0.39073113f, 0.92050487f}, {0.38268343f, 0.9238795f},
    {0.37460658f, 0.92718387f}, {0.3665012f, 0.9304176f}, {0.35836795f, 0.9335804f}, {0.3502074f, 0.9366722f},
    {0.34202015f, 0.9396926f}, {0.33380687f, 0.9426415f}, {0.32556814f, 0.94551855f}, {0.31730467f, 0.94832367f},
    {0.309017f, 0.95105654f}, {0.3007058f, 0.95371693f}, {0.2923717f, 0.9563047f}, {0.28401536f, 0.95881975f},
    {0.27563736f, 0.9612617f}, {0.26723838f, 0.96363044f}, {0.25881904f, 0.9659258f}, {0.25038f, 0.96814764f},
    {0.2419219f, 0.9702957f}, {0.23344536f, 0.9723699f}, {0.22495106f, 0.97437006f}, {0.21643962f, 0.976296f},
    {0.20791169f, 0.9781476f}, {0.19936794f, 0.9799247f}, {0.190809f, 0.98162717f}, {0.18223552f, 0.9832549f},
    {0.17364818f, 0.9848077f}, {0.1650476f, 0.9862856f}, {0.15643446f, 0.98768836f}, {0.14780942f, 0.9890159f},
    {0.1391731f, 0.99026805f}, {0.13052619f, 0.9914449f}, {0.12186934f, 0.99254614f}, {0.11320321f, 0.9935719f},
    {0.104528464f, 0.9945219f}, {0.09584575f, 0.9953962f}, {0.087155744f, 0.9961947f}, {0.0784591f, 0.9969173f},
    {0.06975647f, 0.9975641f}, {0.06104854f, 0.9981348f}, {0.052335955f, 0.9986295f}, {0.043619387f, 0.99904823f},
    {0.034899496f, 0.99939084f}, {0.026176948f, 0.99965733f}, {0.017452406f, 0.9998477f}, {0.008726535f, 0.9999619f},
    {0.0f, 1.0f}, {-0.008726535f, 0.9999619f}, {-0.017452406f, 0.9998477f}, {-0.026176948f, 0.99965733f},
    {-0.034899496f, 0.99939084f}, {-0.043619387f, 0.99904823f}, {-0.052335955f, 0.9986295f}, {-0.06104854f, 0.9981348f},
    {-0.06975647f, 0.9975641f}, {-0.0784591f, 0.9969173f}, {-0.087155744f, 0.9961947f}, {-0.09584575f, 0.9953962f},
    {-0.104528464f, 0.9945219f}, {-0.11320321f, 0.9935719f}, {-0.12186934f, 0.99254614f}, {-0.13052619f, 0.9914449f},
    {-0.1391731f, 0.99026805f}, {-0.14780942f, 0.9890159f}, {-0.15643446f, 0.98768836f}, {-0.1650476f, 0.9862856f},
    {-0.17364818f, 0.9848077f}, {-0.18223552f, 0.9832549f}, {-0.190809f, 0.98162717f}, {-0.19936794f, 0.9799247f},
    {-0.20791169f, 0.9781476f}, {-0.21643962f, 0.976296f}, {-0.22495106f, 0.97437006f}, {-0.23344536f, 0.9723699f},
    {-0.2419219f, 0.9702957f}, {-0.25038f, 0.96814764f}, {-0.25881904f, 0.9659258f}, {-0.26723838f, 0.96363044f},
    {-0.27563736f, 0.9612617f}, {-0.28401536f, 0.95881975f}, {-0.2923717f, 0.9563047f}, {-0.3007058f, 0.95371693f},
    {-0.309017f, 0.95105654f}, {-0.31730467f, 0.94832367f}, {-0.32556814f, 0.94551855f}, {-0.33380687f, 0.9426415f},
    {-0.34202015f, 0.9396926f}, {-0.3502074f, 0.9366722f}, {-0.35836795f, 0.9335804f}, {-0.3665012f, 0.9304176f},
    {-0.37460658f, 0.92718387f}, {-0.38268343f, 0.9238795f}, {-0.39073113f, 0.92050487f}, {-0.39874908f, 0.9170601f},
    {-0.40673664f, 0.9135454f}, {-0.41469324f, 0.9099613f}, {-0.42261827f, 0.9063078f}, {-0.4305111f, 0.90258527f},
    {-0.43837115f, 0.89879405f}, {-0.4461978f, 0.89493436f}, {-0.4539905f, 0.8910065f}, {-0.4617486f, 0.8870108f},
    {-0.46947157f, 0.88294756f}, {-0.47715876f, 0.87881714f}, {-0.4848096f, 0.8746197f}, {-0.49242356f, 0.8703557f},
    {-0.5f, 0.8660254f}, {-0.5075384f, 0.8616292f}, {-0.5150381f, 0.8571673f}, {-0.52249855f, 0.85264015f},
    {-0.52991927f, 0.8480481f}, {-0.53729963f, 0.8433914f}, {-0.54463905f, 0.83867055f}, {-0.551937f, 0.83388585f},
    {-0.5591929f, 0.82903755f}, {-0.56640625f, 0.8241262f}, {-0.57357645f, 0.81915206f}, {-0.58070296f, 0.8141155f},
    {-0.58778524f, 0.809017f}, {-0.59482276f, 0.80385685f}, {-0.60181504f, 0.7986355f}, {-0.6087614f, 0.7933533f},
    {-0.6156615f, 0.7880108f}, {-0.62251467f, 0.78260815f}, {-0.6293204f, 0.777146f}, {-0.63607824f, 0.77162457f},
    {-0.64278764f, 0.76604444f}, {-0.64944804f, 0.76040596f}, {-0.656059f, 0.7547096f}, {-0.66262007f, 0.7489557f},
    {-0.6691306f, 0.7431448f}, {-0.6755902f, 0.7372773f}, {-0.6819984f, 0.7313537f}, {-0.68835455f, 0.7253744f},
    {-0.6946584f, 0.7193398f}, {-0.70090926f, 0.71325046f}, {-0.70710677f, 0.70710677f}, {-0.71325046f, 0.70090926f},
    {-0.7193398f, 0.6946584f}, {-0.7253744f, 0.68835455f}, {-0.7313537f, 0.6819984f}, {-0.7372773f, 0.6755902f},
    {-0.7431448f, 0.6691306f}, {-0.7489557f, 0.66262007f}, {-0.7547096f, 0.656059f}, {-0.76040596f, 0.64944804f},
    {-0.76604444f, 0.64278764f}, {-0.77162457f, 0.63607824f}, {-0.777146f, 0.6293204f}, {-0.78260815f, 0.62251467f},
    {-0.7880108f, 0.6156615f}, {-0.7933533f, 0.6087614f}, {-0.7986355f, 0.60181504f}, {-0.80385685f, 0.59482276f},
    {-0.809017f, 0.58778524f}, {-0.8141155f, 0.58070296f}, {-0.81915206f, 0.57357645f}, {-0.8241262f, 0.56640625f},
    {-0.82903755f, 0.5591929f}, {-0.83388585f, 0.551937f}, {-0.83867055f, 0.54463905f}, {-0.8433914f, 0.53729963f},
    {-0.8480481f, 0.52991927f}, {-0.85264015f, 0.52249855f}, {-0.8571673f, 0.5150381f}, {-0.8616292f, 0.5075384f},
    {-0.8660254f, 0.5f}, {-0.8703557f, 0.49242356f}, {-0.8746197f, 0.4848096f}, {-0.87881714f, 0.47715876f},
    {-0.88294756f, 0.46947157f}, {-0.8870108f, 0.4617486f}, {-0.8910065f, 0.4539905f}, {-0.89493436f, 0.4461978f},
    {-0.89879405f, 0.43837115f}, {-0.90258527f, 0.4305111f}, {-0.9063078f, 0.42261827f}, {-0.9099613f, 0.41469324f},
    {-0.9135454f, 0.40673664f}, {-0.9170601f, 0.39874908f}, {-0.92050487f, 0.39073113f}, {-0.9238795f, 0.38268343f},
    {-0.92718387f, 0.37460658f}, {-0.9304176f, 0.3665012f}, {-0.9335804f, 0.35836795f}, {-0.9366722f, 0.3502074f},
    {-0.9396926f, 0.34202015f}, {-0.9426415f, 0.33380687f}, {-0.94551855f, 0.32556814f}, {-0.94832367f, 0.31730467f},
    {-0.95105654f, 0.309017f}, {-0.95371693f, 0.3007058f}, {-0.9563047f, 0.2923717f}, {-0.95881975f, 0.28401536f},
    {-0.9612617f, 0.27563736f}, {-0.96363044f, 0.26723838f}, {-0.9659258f, 0.25881904f}, {-0.96814764f, 0.25038f},
    {-0.9702957f, 0.2419219f}, {-0.9723699f, 0.23344536f}, {-0.97437006f, 0.22495106f}, {-0.976296f, 0.21643962f},
    {-0.9781476f, 0.20791169f}, {-0.9799247f, 0.19936794f}, {-0.98162717f, 0.190809f}, {-0.9832549f, 0.18223552f},
    {-0.9848077f, 0.17364818f}, {-0.9862856f, 0.1650476f}, {-0.98768836f, 0.15643446f}, {-0.9890159f, 0.14780942f},
    {-0.99026805f, 0.1391731f}, {-0.9914449f, 0.13052619f}, {-0.99254614f, 0.12186934f}, {-0.9935719f, 0.11320321f},
    {-0.9945219f, 0.104528464f}, {-0.9953962f, 0.09584575f}, {-0.9961947f, 0.087155744f}, {-0.9969173f, 0.0784591f},
    {-0.9975641f, 0.06975647f}, {-0.9981348f, 0.06104854f}, {-0.9986295f, 0.052335955f}, {-0.99904823f, 0.043619387f},
    {-0.99939084f, 0.034899496f}, {-0.99965733f, 0.026176948f}, {-0.9998477f, 0.017452406f}, {-0.9999619f, 0.008726535f},
    {-1.0f, 0.0f}
};

void SdePanVolGet(unsigned short ang, float *left, float *right) {
    int turn = ang / 360;
    int no = ang % 360;

    if (turn & 1) {
        no = 360 - no;
        float l = Sde_pan_tbl[no][0];
        float r = -Sde_pan_tbl[no][1];
        *left = l;
        *right = r;
    } else {
        float l = Sde_pan_tbl[no][0];
        float r = Sde_pan_tbl[no][1];
        *left = l;
        *right = r;
    }
}

int SdeAngToPan(short ang, short *pan) {
    ang %= 360;

    if (ang >= 180) {
        ang = 360 - ang;
    }
    *pan = ang * 127.0f / 180.0f + 0.5f;
    return 0;
}

int SdeCurveVolGet(short dist, SDE_ISS_TBL *tbl, short *vol) {
    if (dist < 0) {
        *vol = 0;
        return -1;
    }
    SDE_ISS_HED *iss = &Sde_iss_hed[tbl->m_BlkNo];
    SDE_CURVE_HED *hed = iss->m_pCurve;
    SDE_CURVE_SET *set = (SDE_CURVE_SET *)((char *)hed + hed->m_SetOfs) + tbl->m_Curve;
    int no;
    if (SdeSystemOutModeGet() == SDE_SYSTEM_WORK::OUT_SURROUND) {
        no = set->m_SrdVol;
    } else {
        no = set->m_SteVol;
    }
    if (no < 0) {
        *vol = 0;
        return 1;
    }
    SDE_CURVE *curve = (SDE_CURVE *)((char *)hed + hed->m_VolOfs) + no;
    SDE_CURVE_POINT *top = (SDE_CURVE_POINT *)((char *)hed + curve->m_PointOfs);
    SDE_CURVE_POINT *point = &top[curve->m_PointMax - 1];
    if (dist < point->m_Dist) {
        for (short i = 0; i < curve->m_PointMax; i++) {
            point = &top[i];
            if (dist == point->m_Dist) {
                *vol = point->m_Val;
                goto end; /* FAKE: a return of its own here gives each way its own 0 */
            }
            if (dist < point->m_Dist) {
                SDE_CURVE_POINT *prev = point - 1;
                short x = point->m_Dist - prev->m_Dist;
                short y = prev->m_Val - point->m_Val;
                *vol = prev->m_Val - (int)((float)y / (float)x * (float)(dist - prev->m_Dist));
                goto end;
            }
        }
        *vol = 0;
        return -1;
    }
    *vol = point->m_Val;
end:
    return 0;
}

int SdeCurvePitchGet(short dist, SDE_ISS_TBL *tbl, short *pitch) {
    if (dist < 0) {
        *pitch = 0;
        return -1;
    }
    SDE_ISS_HED *iss = &Sde_iss_hed[tbl->m_BlkNo];
    SDE_CURVE_HED *hed = iss->m_pCurve;
    SDE_CURVE_SET *set = (SDE_CURVE_SET *)((char *)hed + hed->m_SetOfs) + tbl->m_Curve;
    int no;
    if (SdeSystemOutModeGet() == SDE_SYSTEM_WORK::OUT_SURROUND) {
        no = set->m_SrdPitch;
    } else {
        no = set->m_StePitch;
    }
    if (no < 0) {
        *pitch = 0;
        return 1;
    }
    SDE_CURVE *curve = (SDE_CURVE *)((char *)hed + hed->m_PitchOfs) + no;
    SDE_CURVE_POINT *top = (SDE_CURVE_POINT *)((char *)hed + curve->m_PointOfs);
    SDE_CURVE_POINT *point = &top[curve->m_PointMax - 1];
    if (dist < point->m_Dist) {
        for (short i = 0; i < curve->m_PointMax; i++) {
            point = &top[i];
            if (dist == point->m_Dist) {
                *pitch = point->m_Val;
                goto end; /* FAKE: a return of its own here gives each way its own 0 */
            }
            if (dist < point->m_Dist) {
                SDE_CURVE_POINT *prev = point - 1;
                short x = point->m_Dist - prev->m_Dist;
                short y = prev->m_Val - point->m_Val;
                *pitch = prev->m_Val - (int)((float)y / (float)x * (float)(dist - prev->m_Dist));
                goto end;
            }
        }
        *pitch = 0;
        return -1;
    }
    *pitch = point->m_Val;
end:
    return 0;
}

