#include <string.h>

#include "sde_str.h"
#include "sde_system.h"
#include "sde_work.h"

void SdeIssMain() {
    SdeIssVolReset();
    SdeIssReqMain();
}

void SdeIssVolReset() {
    SDE_SYSTEM_WORK *sys = &Sde_system;

    if (sys->m_ResetFlag & SDE_SYSTEM_WORK::ISS_VOL) {
        sys->m_ResetFlag &= ~SDE_SYSTEM_WORK::ISS_VOL;
        SdeVoiceReset(SDE_KIND_ISS, SDE_RESET_VOL);
    }
    if (sys->m_ResetFlag & SDE_SYSTEM_WORK::ISS_PAN) {
        sys->m_ResetFlag &= ~SDE_SYSTEM_WORK::ISS_PAN;
        SdeVoiceReset(SDE_KIND_ISS, SDE_RESET_PAN);
    }
}

int SdeStrTblGet(short blk, short req, SDE_STR_TBL *tbl) {
    SDE_STR_HED *hed = &Sde_str_hed[blk];

    if (req >= (short)hed->m_TblMax) {
        SdeStrTblClear(blk, req, tbl);
        return -1;
    }
    SDE_STR_TBL *src = hed->m_pTbl;
    src += req;
    if (src->m_Attr & SDE_STR_TBL::ATTR_DUMMY) {
        SdeStrTblClear(blk, req, tbl);
        return -1;
    }
    *tbl = *src;
    SDE_STR_PCM *pcm = &hed->m_pPcm[tbl->m_StrNo];
    tbl->m_TrkMax = pcm->m_TrkMax;
    tbl->m_SmpRate = pcm->m_SmpRate;
    tbl->m_Ofst = pcm->m_Ofst;
    tbl->m_Size = pcm->m_Size;
    tbl->m_LoopTop = pcm->m_LoopTop;
    tbl->m_LoopEnd = pcm->m_LoopEnd;
    tbl->m_BlkNo = blk;
    tbl->m_ReqNo = req;
    return 0;
}

void SdeStrTblClear(short blk, short req, SDE_STR_TBL *tbl) {
    memset(tbl, 0, sizeof(SDE_STR_TBL));
    tbl->m_ReqNo = req;
    tbl->m_BlkNo = blk;
    tbl->m_Attr = SDE_STR_TBL::ATTR_DUMMY;
}

int SdeStrPlay(short ch, SDE_STR_TBL *tbl) {
    if (SdeStrStatGet(ch)) {
        return 0;
    }
    if (tbl->m_Attr & SDE_STR_TBL::ATTR_DUMMY) {
        return 0;
    }
    SDE_STR_REQ *req = SdeStrReqGet();
    if (req == 0) {
        return 0;
    }
    req->m_BeFlag = 1;
    req->m_SndId = SdeSndIdGet();
    req->m_Type = tbl->m_Type;
    req->m_Kind = SDE_KIND_STR;
    req->m_Ctrl = -1;
    req->m_StrCh = ch;
    req->m_Tbl = *tbl;
    return req->m_SndId;
}

int SdeStrStop(short ch) {
    if (SdeStrStatGet(ch) & SDE_STR_STAT_END) {
        return -1;
    }
    SDE_STR_REQ *req = SdeStrReqGet();
    if (req == 0) {
        return -1;
    }
    req->m_BeFlag = 1;
    req->m_SndId = 0;
    req->m_Type = SDE_STR_REQ::TYPE_CTRL;
    req->m_Kind = SDE_KIND_STR;
    req->m_Ctrl = SDE_STR_REQ::CTRL_STOP;
    req->m_StrCh = ch;
    return 0;
}

int SdeStrParamSet(short ch, SDE_STR_TBL *tbl) {
    SDE_STR_REQ *req = SdeStrReqGet();

    if (req == 0) {
        return -1;
    }
    req->m_BeFlag = 1;
    req->m_SndId = 0;
    req->m_Type = SDE_STR_REQ::TYPE_CTRL;
    req->m_Kind = SDE_KIND_STR;
    req->m_Ctrl = SDE_STR_REQ::CTRL_PARAM;
    req->m_StrCh = ch;
    req->m_Tbl = *tbl;
    return 0;
}

int SdeStrFadeSet(short ch, short end, short time, int bit) {
    if (ch == SDE_STR_ALL) {
        for (int i = 0; i < SDE_STR_MAX; i++) {
            if (SdeStrFadeSetCh(i, end, time, bit) == -1) {
                return -1;
            }
        }
        return 0;
    }
    return SdeStrFadeSetCh(ch, end, time, bit);
}

int SdeStrFadeSetCh(short ch, short end, short time, int bit) {
    SDE_STR_REQ *req = SdeStrReqGet();
    unsigned int i;

    if (req == 0) {
        return -1;
    }
    req->m_BeFlag = 1;
    req->m_SndId = 0;
    req->m_Type = SDE_STR_REQ::TYPE_CTRL;
    req->m_Kind = SDE_KIND_STR;
    req->m_Ctrl = SDE_STR_REQ::CTRL_FADE;
    req->m_StrCh = ch;
    if (time == 0 || time == -1) {
        for (i = 0; i < SDE_STR_TBL::FADE_MAX; i++) {
            req->m_Tbl.m_Fade[i].m_End = 0;
            req->m_Tbl.m_Fade[i].m_Time = 1;
        }
        req->m_Tbl.m_FadeBit = 0xF;
        return 0;
    } else {
        int mask = 1;
        for (i = 0; i < SDE_STR_TBL::FADE_MAX; i++) {
            if (bit & mask) {
                req->m_Tbl.m_Fade[i].m_End = end;
                req->m_Tbl.m_Fade[i].m_Time = time;
            }
            mask <<= 1;
        }
        req->m_Tbl.m_FadeBit = bit;
    }
    return 0;
}

int SdeStrStatGet(short ch) {
    if (SdeStrReqSearch(ch)) {
        return SDE_STR_STAT_REQ;
    }
    SDE_STR_WORK *work = &Sde_str_work[ch];
    if (work->m_BeFlag == 0) {
        return 0;
    }
    int stat = SDE_STR_STAT_USE;
    if (work->m_BeFlag & SDE_STR_WORK::BE_PLAY) {
        stat |= SDE_STR_STAT_PLAY;
    }
    if (work->m_BeFlag & SDE_STR_WORK::BE_END) {
        stat |= SDE_STR_STAT_END;
    }
    if (work->m_BeFlag & SDE_STR_WORK::BE_FADE) {
        stat |= SDE_STR_STAT_FADE;
    }
    if (work->m_BeFlag & SDE_STR_WORK::BE_ERROR) {
        stat |= SDE_STR_STAT_ERROR;
    }
    return stat;
}
