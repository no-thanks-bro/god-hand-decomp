#include <new>
#include "adxf.h"
#include "bit.h"
#include "cAdx.h"
#include "cBgmData.h"
#include "cDir.h"
#include "cDvd.h"
#include "cGameObj.h"
#include "cSe.h"
#include "cSeData.h"
#include "cSnd.h"
#include "capVu0.h"
#include "HideModelMgr.h"
#include "libvu0.h"
#include "cSndTransfer.h"
#include "memory.h"
#include "rnd.h"
#include "sde_iss.h"
#include "sde_ssq.h"
#include "sde_system.h"
#include "sif.h"
#include "stdio.h"
#include "string.h"
#include "Sys.h"

/* the beginnings of the names of the files */
static const char *SeName[] = { "core", "em", "r", "pl", "fs", "wp", "eb" };

cSe::cSe() {
    Init();
}

int cSe::IsUse() {
    return m_Id != 0;
}

void cSe::Init() {
    memset(this, 0, sizeof(*this));
    m_ReqPan = m_ReqVol = -1;
}

void cSe::Move() {
    SDE_ISS_TBL tbl;

    if (!IsUse()) {
        return;
    }
    if (!Snd.GetSeData(m_Blk)->IsAlive()) {
        Unlink();
        return;
    }
    if (m_Wait > 0) {
        if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SUB_SCR)) {
            return;
        }
        if ((m_Flag & FLAG_WAIT_STOP) && bitCk(Sys.m_StopFlag, cSys::STOP_SCROLL)) {
            return;
        }
        m_Wait--;
        return;
    }
    if (GetTbl(m_Blk, m_No, &tbl) == -1) {
        Unlink();
        return;
    }
    if (tbl.m_Free[0] & ATTR_STOP_ALL) {
        Snd.m_SuspendFlag2 |= cSnd::SUSPEND_SE;
        Snd.m_SuspendFlag |= cSnd::SUSPEND_SE;
    }
    if (m_pObj && ((cGameObj *)m_pObj)->m_MotionSpeed < 0.5f && (m_SlowAttr & SLOW_ON)) {
        m_Attr |= ATTR_SLOW;
    } else {
        m_Attr &= ~ATTR_SLOW;
    }
    if (isNotPlay(m_Flag)) {
        if (!Play(&tbl)) {
            Unlink();
            return;
        }
        m_Flag |= FLAG_PLAY;
    } else {
        if (m_Attr & ATTR_FADE_BGM) {
            int vol = GetTblVol(&tbl);
            f32 rate = (vol - GetVol()) / vol;
            if (rate < 0.0f) {
                rate = 0.0f;
            }
            if (rate > 1.0f) {
                rate = 1.0f;
            }
            Snd.m_DefVol = rate;
        }
        switch ((u32)SdeIssStatGet(m_Id)) {
        case SDE_ISS_STAT_REQ:
            break;
        case SDE_ISS_STAT_STOP:
            if ((u8)tbl.m_Free[2] < m_Time) {
                Unlink();
            }
            break;
        case SDE_ISS_STAT_PLAY:
            if (flagTest(Sys.m_StopFlag[0], cSys::STOP_SE)) {
                return;
            }
            if (!SetParam(&tbl)) {
                Unlink();
                return;
            }
            break;
        }
    }
    m_Time++;
}

int cSe::Call(s16 blk, s16 no, cObj &obj, cParts *pParts, u32 attr, int wait) {
    if (IsUse() == 1) {
        return 0;
    }
    m_pObj = &obj;
    m_pParts = pParts;
    if (!&obj) {
        m_Kind = KIND_NONE;
        m_Pos[0] = 0.0f;
        m_Pos[1] = 0.0f;
        m_Pos[2] = 0.0f;
        m_Pos[3] = 1.0f;
    } else {
        m_Kind = KIND_POS;
        if (!pParts) {
            sceVu0CopyVector(m_Pos, *obj.m_pPos);
        } else {
            sceVu0CopyVector(m_Pos, *pParts->m_pPos);
        }
        m_Pos[1] += 1.3f;
    }
    return Start(blk, no, attr, wait);
}

int cSe::Call(s16 blk, s16 no, f32 *pos, u32 attr, int wait) {
    if (IsUse() == 1) {
        return 0;
    }
    m_pObj = 0;
    m_pParts = 0;
    if (!pos) {
        m_Kind = KIND_NONE;
        m_Pos[0] = 0.0f;
        m_Pos[1] = 0.0f;
        m_Pos[2] = 0.0f;
        m_Pos[3] = 1.0f;
    } else {
        m_Kind = KIND_POS;
        sceVu0CopyVector(m_Pos, pos);
        m_Pos[1] += 1.3f;
    }
    return Start(blk, no, attr, wait);
}

int cSe::Call(s16 blk, s16 no, s16 vol, s16 pan, u32 attr, int wait) {
    if (IsUse() == 1) {
        return 0;
    }
    m_ReqVol = vol;
    m_ReqPan = pan;
    m_pObj = 0;
    m_pParts = 0;
    m_Kind = KIND_NONE;
    m_Pos[0] = 0.0f;
    m_Pos[1] = 0.0f;
    m_Pos[2] = 0.0f;
    m_Pos[3] = 1.0f;
    return Start(blk, no, attr, wait);
}

int cSe::Start(s16 blk, s16 no, u32 attr, int wait) {
    SDE_ISS_TBL tbl;

    if (blk == SE_BLK_CORE) {
        if ((no >= 200 && no <= 232) || (no >= 238 && no <= 239) || (no >= 242 && no <= 243) || (no >= 248 && no <= 249) || no == 234 || no == 265 || no == 267) {
            blk = 3;
            no -= 200;
        }
    }
    if (GetTbl(blk, no, &tbl) == -1) {
        m_Id = 0;
        return 0;
    }
    u8 num = tbl.m_Free[1];
    u8 logNum = tbl.m_Free[3];
    s16 top = no;
    if (num) {
        no += irand() % (num + 1);
        if (GetTbl(blk, no, &tbl) == -1) {
            m_Id = 0;
            return 0;
        }
    }
    if (logNum) {
        for (int i = 0; i < num; i++) {
            if (Snd.CheckSeLog(blk, no, m_pObj, top, top + num, logNum) == 1) {
                no++;
                if (no > top + num) {
                    no = top;
                }
            } else {
                Snd.AddSeLog(blk, no, m_pObj);
                break;
            }
        }
    }
    if (tbl.m_Free[2]) {
        cSe *p = Snd.SearchSe(this, blk, no, cSnd::SEARCH_OLDEST, (u8)tbl.m_Free[2]);
        int isStop = 0;
        if (p) {
            if (p->m_Flag & FLAG_PLAY) {
                isStop = 1;
            } else if (p->m_Wait == m_Wait) {
                f32 len = capVu0LengthAB(Snd.m_ListenerPos, p->m_Pos);
                if (capVu0LengthAB(Snd.m_ListenerPos, m_Pos) < len) {
                    p->Unlink();
                } else {
                    isStop = 1;
                }
            }
        }
        if (isStop == 1) {
            m_Id = 0;
            return 0;
        }
    }
    if (attr & ATTR_DIR) {
        if (tbl.m_SrdType) {
            m_Kind = KIND_DIR;
        } else {
            m_Kind = KIND_NONE;
        }
    } else if (SdeSystemOutModeGet()) {
        switch (tbl.m_SrdType) {
        case 0:
        case 1:
            m_Kind = KIND_NONE;
            break;
        case 2:
            break;
        case 3:
            if (m_Kind) {
                m_Kind = KIND_DIST;
            }
            break;
        }
    }
    if ((u8)tbl.m_Free[0] & ATTR_REQUEST) {
        m_Flag |= FLAG_REQUEST;
    }
    if (flagTest(Sys.m_Flag5e4[0], cSys::FLAG5E4_SOFT_EVENT)) {
        m_Flag |= FLAG_SCENE;
    }
    m_Blk = blk;
    m_No = no;
    m_Attr = attr | (u8)tbl.m_Free[0] | (tbl.m_Free2[0] << 8);
    m_SlowAttr = tbl.m_Free2[1] | (tbl.m_Free2[2] << 8);
    m_Wait = wait;
    if (m_SlowAttr & (SLOW_LOUD | SLOW_SILENT)) {
        m_SlowAttr |= SLOW_ON;
    }
    m_Id = SdeSndIdGet();
    Link();
    return m_Id;
}

void cSe::Link() {
    m_pNext = Snd.m_pSeTop;
    if (Snd.m_pSeTop) {
        Snd.m_pSeTop->m_pPrev = this;
    }
    Snd.m_pSeTop = this;
}

void cSe::Unlink() {
    if (m_pPrev) {
        m_pPrev->m_pNext = m_pNext;
    } else {
        Snd.m_pSeTop = m_pNext;
    }
    if (m_pNext) {
        m_pNext->m_pPrev = m_pPrev;
    }
    m_pObj = 0;
    m_pParts = 0;
    m_Id = 0;
}

void cSe::Stop() {
    if (IsUse()) {
        if (m_Flag & FLAG_PLAY) {
            SdeIssStop(m_Id, 0);
        } else {
            Unlink();
        }
    }
}

void cSe::ReleaseObj(cObj *pObj) {
    if (IsUse() && m_pObj == pObj) {
        if (isNotPlay(m_Flag)) {
            if (!m_pParts) {
                sceVu0CopyVector(m_Pos, *m_pObj->m_pPos);
            } else {
                sceVu0CopyVector(m_Pos, *m_pParts->m_pPos);
            }
        }
        m_pObj = 0;
        m_pParts = 0;
    }
}

void cSe::StopBlk(s16 blk, int keep) {
    if (IsUse() && m_Blk == blk) {
        if (keep == 1 && (m_Flag & FLAG_PLAY)) {
            return;
        }
        Unlink();
    }
}

/* the volume is not higher than the driver allows. GUESS: the name */
static inline void limitVol(SDE_ISS_TBL *pTbl) {
    if (pTbl->m_SteVol > cSe::VOL_MAX) {
        pTbl->m_SteVol = cSe::VOL_MAX;
    }
    if (pTbl->m_SrdVol > cSe::VOL_MAX) {
        pTbl->m_SrdVol = cSe::VOL_MAX;
    }
}

int cSe::Play(SDE_ISS_TBL *pTbl) {
    if (m_Kind == KIND_NONE) {
        if (m_ReqVol >= 0) {
            pTbl->m_SteVol = pTbl->m_SrdVol = m_ReqVol;
        }
        if (m_ReqPan >= 0) {
            pTbl->m_StePan = m_ReqPan;
        }
    }
    if (m_Attr & ATTR_HIDE_SILENT) {
        if (HideModelMgr::g_Singleton.isHitHidden(cVec(*(cVec *)m_Pos), cVec(*(cVec *)Snd.getListenerPos()))) {
            return 0;
        }
    }
    if ((m_Attr & ATTR_AREA) && !bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SUB_SCR)) {
        if (Snd.CheckSeArea(m_Pos) == 1) {
            pTbl->m_Flag |= SDE_ISS_TBL::FLAG_EFX;
            if (pTbl->m_LongNo != SDE_ISS_TBL::LONG_NONE) {
                pTbl->m_LongNo++;
            }
        }
    }
    if (m_Kind != KIND_NONE) {
        s16 dist;
        s16 dir;
        GetDistDir(m_Pos, &dist, &dir);
        int distRet = SdeIssDistSet(pTbl, dist);
        int dirRet = SdeIssDirSet(pTbl, dir);
        if (distRet == -1 || dirRet == -1) {
            return 0;
        }
    }
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SUB_SCR) && m_pObj) {
        pTbl->m_SteVol = (s16)(pTbl->m_SteVol * Snd.m_Vol[2]);
        pTbl->m_SrdVol = (s16)(pTbl->m_SrdVol * Snd.m_Vol[2]);
        limitVol(pTbl);
        m_Attr |= ATTR_VOL_2;
    }
    if (m_Attr & ATTR_VOL_0) {
        pTbl->m_SteVol = (s16)(pTbl->m_SteVol * Snd.m_Vol[0]);
        pTbl->m_SrdVol = (s16)(pTbl->m_SrdVol * Snd.m_Vol[0]);
        limitVol(pTbl);
    }
    if (m_Attr & ATTR_HIDE_LOW) {
        if (HideModelMgr::g_Singleton.isHitHidden(cVec(*(cVec *)m_Pos), cVec(*(cVec *)Snd.getListenerPos()))) {
            pTbl->m_SteVol = (s16)(pTbl->m_SteVol * 0.3f);
            pTbl->m_SrdVol = (s16)(pTbl->m_SrdVol * 0.3f);
        }
    }
    if (!(Sys.m_Flag58c[0] & cSys::MASK58C_NO_GAME)) {
        if (m_pObj && ((cGameObj *)m_pObj)->m_MotionSpeed < 1.0f && (m_SlowAttr & SLOW_ON)) {
            m_Attr |= ATTR_SLOW;
        }
        if (m_Attr & ATTR_SLOW) {
            pTbl->m_PitchAdd -= 0xF00;
            if (m_SlowAttr & SLOW_LOUD) {
                pTbl->m_SteVol = (s16)(pTbl->m_SteVol * 1.4f);
                pTbl->m_SrdVol = (s16)(pTbl->m_SrdVol * 1.4f);
                limitVol(pTbl);
            }
            if (m_SlowAttr & SLOW_SILENT) {
                pTbl->m_SteVol = 0;
                pTbl->m_SrdVol = 0;
            }
        }
    }
    m_SteVol = pTbl->m_SteVol;
    m_SrdVol = pTbl->m_SrdVol;
    m_StePan = pTbl->m_StePan;
    m_SrdDir = pTbl->m_SrdDir;
    SdeIssPlay(pTbl, m_Id);
    return 1;
}

int cSe::SetParam(SDE_ISS_TBL *pTbl) {
    s16 dist;
    s16 dir;

    if (m_pObj) {
        if (!m_pParts) {
            sceVu0CopyVector(m_Pos, *m_pObj->m_pPos);
        } else {
            sceVu0CopyVector(m_Pos, *m_pParts->m_pPos);
        }
        m_Pos[1] += 1.3f;
    }
    pTbl->m_SetFlag = 0;
    switch (m_Kind) {
    case KIND_NONE:
        if (m_ReqVol >= 0) {
            pTbl->m_SteVol = pTbl->m_SrdVol = m_ReqVol;
        }
        if (m_ReqPan >= 0) {
            pTbl->m_StePan = m_ReqPan;
        }
        break;
    case KIND_DIST:
        GetDistDir(m_Pos, &dist, 0);
        if (SdeIssDistSet(pTbl, dist) == -1) {
            return 0;
        }
        break;
    case KIND_POS:
        GetDistDir(m_Pos, &dist, &dir);
        if (SdeIssDistSet(pTbl, dist) == -1) {
            return 0;
        }
        if (SdeIssDirSet(pTbl, dir) == -1) {
            return 0;
        }
        m_Flag |= FLAG_CHANGE;
        pTbl->m_SetFlag = SDE_ISS_TBL::CHANGE_STE_VOL | SDE_ISS_TBL::CHANGE_SRD_VOL | SDE_ISS_TBL::CHANGE_PAN | SDE_ISS_TBL::CHANGE_PITCH;
        break;
    case KIND_DIR:
        GetDistDir(m_Pos, 0, &dir);
        if (SdeIssDistSet(pTbl, m_Dist) == -1) {
            return 0;
        }
        if (SdeIssDirSet(pTbl, dir) == -1) {
            return 0;
        }
        m_Flag |= FLAG_CHANGE;
        pTbl->m_SetFlag = SDE_ISS_TBL::CHANGE_STE_VOL | SDE_ISS_TBL::CHANGE_SRD_VOL | SDE_ISS_TBL::CHANGE_PAN | SDE_ISS_TBL::CHANGE_PITCH;
        break;
    }
    if (m_AttrBit.m_Vol1 && !m_AttrBit.m_Vol2) {
        pTbl->m_SteVol = (s16)(pTbl->m_SteVol * Snd.m_Vol[1]);
        pTbl->m_SrdVol = (s16)(pTbl->m_SrdVol * Snd.m_Vol[1]);
        pTbl->m_SetFlag |= SDE_ISS_TBL::CHANGE_STE_VOL | SDE_ISS_TBL::CHANGE_SRD_VOL | SDE_ISS_TBL::CHANGE_PITCH;
        m_Flag |= FLAG_CHANGE;
    }
    if (m_Attr & ATTR_VOL_4) {
        pTbl->m_SteVol = (s16)(pTbl->m_SteVol * Snd.m_Vol[4]);
        pTbl->m_SrdVol = (s16)(pTbl->m_SrdVol * Snd.m_Vol[4]);
        pTbl->m_SetFlag |= SDE_ISS_TBL::CHANGE_STE_VOL | SDE_ISS_TBL::CHANGE_SRD_VOL | SDE_ISS_TBL::CHANGE_PITCH;
        m_Flag |= FLAG_CHANGE;
    }
    if (m_Attr & ATTR_SLOW) {
        pTbl->m_PitchAdd -= 0xF00;
        if (m_SlowAttr & SLOW_LOUD) {
            pTbl->m_SteVol = (s16)(pTbl->m_SteVol * 1.4f);
            pTbl->m_SrdVol = (s16)(pTbl->m_SrdVol * 1.4f);
        }
        if (m_SlowAttr & SLOW_SILENT) {
            m_SteVol = pTbl->m_SteVol = 0;
            m_SrdVol = pTbl->m_SrdVol = 0;
        }
        pTbl->m_SetFlag |= SDE_ISS_TBL::CHANGE_STE_VOL | SDE_ISS_TBL::CHANGE_SRD_VOL | SDE_ISS_TBL::CHANGE_PITCH;
        m_Flag |= FLAG_CHANGE;
    } else if (m_AttrBit.m_Loud || m_AttrBit.m_Silent) {
        if (m_SteVol != pTbl->m_SteVol || m_SrdVol != pTbl->m_SrdVol) {
            pTbl->m_SetFlag |= SDE_ISS_TBL::CHANGE_STE_VOL | SDE_ISS_TBL::CHANGE_SRD_VOL | SDE_ISS_TBL::CHANGE_PITCH;
            m_Flag |= FLAG_CHANGE;
        }
    }
    if (m_Attr & ATTR_HIDE_LOW) {
        if (HideModelMgr::g_Singleton.isHitHidden(cVec(*(cVec *)m_Pos), cVec(*(cVec *)Snd.getListenerPos()))) {
            m_SteVol = pTbl->m_SteVol = (s16)(pTbl->m_SteVol * 0.3f);
            m_SrdVol = pTbl->m_SrdVol = (s16)(pTbl->m_SrdVol * 0.3f);
            pTbl->m_SetFlag |= SDE_ISS_TBL::CHANGE_STE_VOL | SDE_ISS_TBL::CHANGE_SRD_VOL | SDE_ISS_TBL::CHANGE_PITCH;
            m_Flag |= FLAG_CHANGE;
        } else if (m_SteVol != pTbl->m_SteVol || m_SrdVol != pTbl->m_SrdVol) {
            pTbl->m_SetFlag |= SDE_ISS_TBL::CHANGE_STE_VOL | SDE_ISS_TBL::CHANGE_SRD_VOL | SDE_ISS_TBL::CHANGE_PITCH;
            m_Flag |= FLAG_CHANGE;
        }
    }
    if (!(m_Flag & FLAG_CHANGE)) {
        return 1;
    }
    m_Flag ^= FLAG_CHANGE;
    limitVol(pTbl);

    int diff = pTbl->m_SteVol - m_SteVol;
    if (__builtin_abs(diff) > VOL_STEP) {
        pTbl->m_SteVol = diff < 0 ? m_SteVol - VOL_STEP : m_SteVol + VOL_STEP;
    }
    m_SteVol = pTbl->m_SteVol;

    diff = pTbl->m_SrdVol - m_SrdVol;
    if (__builtin_abs(diff) > VOL_STEP) {
        pTbl->m_SrdVol = diff < 0 ? m_SrdVol - VOL_STEP : m_SrdVol + VOL_STEP;
    }
    m_SrdVol = pTbl->m_SrdVol;

    diff = pTbl->m_StePan - m_StePan;
    if (__builtin_abs(diff) > PAN_STEP) {
        pTbl->m_StePan = diff >= 0 ? m_StePan + PAN_STEP : m_StePan - PAN_STEP;
    }
    m_StePan = pTbl->m_StePan;

    while (pTbl->m_SrdDir - m_SrdDir >= 180) {
        pTbl->m_SrdDir -= 360;
    }
    while (pTbl->m_SrdDir - m_SrdDir <= -180) {
        pTbl->m_SrdDir += 360;
    }
    int dirDiff = pTbl->m_SrdDir - m_SrdDir;
    if (__builtin_abs(dirDiff) > DIR_STEP) {
        pTbl->m_SrdDir = dirDiff < 0 ? m_SrdDir - DIR_STEP : m_SrdDir + DIR_STEP;
    }
    m_SrdDir = pTbl->m_SrdDir % 720;
    return SdeIssParamSet(m_Id, pTbl) != -1;
}

void cSe::GetDistDir(f32 *pos, s16 *pDist, s16 *pDir) {
    f32 rate = 1.0f;

    if (pDir) {
        sceVu0FVECTOR localPos;
        sceVu0ApplyMatrix(localPos, Snd.getListenerMtx(), pos);
        f32 ang = capVu0Atan2(localPos[2], localPos[0]);
        if (ang < 0.0f) {
            ang += 6.2831855f;
        }
        ang *= 57.295776f;
        *pDir = (s16)(ang + 0.5f);
        *pDir %= 360;
        if (Snd.m_ListenerKind == cSnd::LISTENER_CAMERA) {
            int side = (*pDir + 270) % 360;
            if (side >= 51 && side <= 309) {
                if (side <= 180) {
                    rate += (side - 50) * 0.008f;
                } else {
                    rate += (310 - side) * 0.008f;
                }
            }
        }
    }
    if (pDist) {
        f32 len = capVu0LengthAB(Snd.getListenerPos(), pos) * rate;
        if (len > 32000.0f) {
            len = 32000.0f;
        }
        if (len < 0.0f) {
            len = 0.0f;
        }
        *pDist = (s16)len;
    }
}

int cSe::GetTbl(s16 blk, s16 no, SDE_ISS_TBL *pTbl) {
    return SdeIssTblGet(blk, no, pTbl) == -1 ? -1 : 0;
}

int cSe::GetTblVol(SDE_ISS_TBL *pTbl) {
    switch (SdeSystemOutModeGet()) {
    case 2:
        return pTbl->m_SrdVol;
    default:
        return pTbl->m_SteVol;
    }
}

int cSe::GetVol() {
    switch (SdeSystemOutModeGet()) {
    case 2:
        return m_SrdVol;
    default:
        return m_SteVol;
    }
}

cSeData::cSeData() : m_State(STATE_FREE), m_Flag(0), m_pData(0), m_pIss(0), m_pIop(0), m_SpuAdrs(0), m_pLong(0), m_pPtInfo(0), m_PtId(-1), m_Id(ID_NONE) {
}

/* GUESS: the name */
static inline void freeData(cHeap *pHeap, void *p) {
    if (p) {
        pHeap->free(p);
    }
}

void cSeData::Release() {
    Snd.SeStopBlk(m_No, 0);
    if (!IsReadEnd()) {
        Dvd.Cancel((eDvdId)m_DvdId);
    }
    if (CkFlag(FLAG_AFS) == 1 && !CkFlag(FLAG_AFS_END) && ADXF_GetPtStat(m_PtId) == ADXF_STAT_READING) {
        ADXF_StopPtLd();
    }
    if (m_pData) {
        if (!CkFlag(FLAG_NOT_OWN)) {
            freeData(m_pHeap, m_pData);
        }
        SdeSsqDataClear(m_No);
    }
    if (m_pIop) {
        sceSifFreeIopHeap(m_pIop);
    }
    if (m_SpuAdrs) {
        SpuFree(m_SpuAdrs);
    }
    if (m_pPtInfo) {
        m_pHeap->free(m_pPtInfo);
    }
    memset(this, 0, sizeof(*this));
    m_PtId = -1;
    m_Id = ID_NONE;
}

void cSeData::Move() {
    if (!CkFlag(FLAG_READ)) {
        return;
    }
    if (m_State != STATE_FREE) {
        if (IsRelease() == 1) {
            if (SdeIssBlkStatGet(m_No)) {
                return;
            }
            if (!IsSendEnd()) {
                return;
            }
            if (CkFlag(FLAG_AFS) == 1 && !CkFlag(FLAG_AFS_END) && ADXF_GetPtStat(m_PtId) == ADXF_STAT_READING) {
                return;
            }
            Release();
            return;
        }
        if (m_State != STATE_LOAD) {
            return;
        }
    }
    if (!CkFlag(FLAG_HEAD)) {
        if (IsReadEnd() == 1) {
            if (!SetHead()) {
                SetRelease();
            }
        }
    } else if (!CkFlag(FLAG_SPU)) {
        if (!CkFlag(FLAG_IOP)) {
            if (!SendIop()) {
                return;
            }
        }
        if (IsBlkFree() == 1) {
            if (!SendSpu()) {
                SetRelease();
            }
        }
    } else {
        if (CkFlag(FLAG_AFS) == 1 && !CkFlag(FLAG_AFS_END) && ADXF_GetPtStat(m_PtId) == ADXF_STAT_READEND) {
            SetFlag(FLAG_AFS_END);
        }
        if (IsSendEnd() == 1) {
            SetDriver();
        }
    }
}

int cSeData::Load(int no, char *name) {
    char path[64];

    if (m_State != STATE_FREE) {
        if (!(Sys.m_Flag58c[0] & cSys::MASK58C_NO_GAME)) {
            return 0;
        }
        Release();
    }
    m_State = STATE_LOAD;
    m_No = no;
    m_Id = ID_FILE;
    SetHeap();
    sprintf(path, "se/%s.ses", name);
    if (!Dvd.FileExist(path)) {
        Release();
        return 0;
    }
    m_DvdId = Dvd.ReadAlloc(path, (void **)&m_pData, *m_pHeap, DVD_ID_NONE, 0, 0, 0);
    if (!m_DvdId || !m_pData) {
        Release();
        return 0;
    }
    SetFlag(FLAG_READ);
    return 1;
}

int cSeData::Load(int no, int id) {
    char name[64];

    GetName(no, id, name);
    int ret = Load(no, name);
    if (ret == 1) {
        m_Id = id;
    }
    return ret;
}

int cSeData::Set(int no, u32 *data, int id) {
    if (m_State != STATE_FREE) {
        Release();
    }
    m_State = STATE_LOAD;
    m_No = no;
    m_Id = id;
    SetHeap();
    m_pData = (SES_FILE *)data;
    SetFlag(FLAG_READ | FLAG_SHRINK | FLAG_NOT_OWN);
    if (!SetHead()) {
        SetRelease();
        return 0;
    }
    if (IsBlkFree() == 1) {
        if (!SendIop() || !SendSpu()) {
            SetRelease();
            return 0;
        }
    }
    return 1;
}

int cSeData::IsReadEnd() {
    if (!m_DvdId) {
        return 1;
    }
    return Dvd.Check((eDvdId)m_DvdId) == 0;
}

int cSeData::IsBlkFree() {
    return SdeIssBlkStatGet(m_No) == 0;
}

int cSeData::SendIop() {
    if (m_pIop) {
        return 0;
    }
    if (m_pData->m_pIop != (u8 *)m_pData) {
        m_IopSendId = SndTransferList.SendIop(m_pData->m_pIop, &m_pIop, m_pData->m_IopSize);
    }
    SetFlag(FLAG_IOP);
    return 1;
}

int cSeData::SendSpu() {
    if (m_SpuAdrs) {
        return 0;
    }
    u8 *pSpu = m_pData->m_pSpu;
    if (pSpu != (u8 *)m_pData) {
        m_SpuAdrs = SpuAlloc(m_pData->m_SpuSize);
        if (!m_SpuAdrs) {
            return 0;
        }
        if (Sys.m_Flag58c[2] & cSys::FLAG594_PRINT_SPU) {
            printf("spu2Trans() alloc [ID = %04x] [blk = %d] [size = 0x%08X]\n", m_Id, m_No, m_pData->m_SpuSize);
        }
        m_SpuSendId = SndTransferList.SendSpu(pSpu, m_SpuAdrs, m_pData->m_SpuSize);
    }
    SetFlag(FLAG_SPU);
    return 1;
}

int cSeData::IsSendEnd() {
    if (!SndTransferList.IsEnd(m_IopSendId) || !SndTransferList.IsEnd(m_SpuSendId)) {
        return 0;
    }
    return 1;
}

int cSeData::SetHead() {
    if (strncmp(m_pData->m_Name, "SES", 3)) {
        return 0;
    }
    if (m_pData->m_Version != 1.1f) {
        return 0;
    }
    if (!m_pData->m_pIss) {
        return 0;
    }
    if (!m_pData->m_SetFlag) {
        int top = (int)m_pData;
        m_pData->m_pIss = (SDE_ISS_FILE *)((int)m_pData->m_pIss + top);
        m_pData->m_pIop = (u8 *)((int)m_pData->m_pIop + top);
        m_pData->m_pSpu = (u8 *)((int)m_pData->m_pSpu + top);
        if (m_pData->m_pLong) {
            m_pData->m_pLong = (SDE_LONG_HED *)((int)m_pData->m_pLong + top);
        }
        m_pData->m_SetFlag = 1;
    }
    m_pIss = m_pData->m_pIss;
    if (m_Id == ID_FILE) {
        m_Id = m_pData->m_Id;
    }
    m_PtId = m_No + PT_NO;
    m_pLong = m_pData->m_pLong;
    SetFlag(FLAG_AFS);
    if (m_pData->m_AfsName) {
        if (!LoadAfs()) {
            SetFlag(FLAG_AFS_END);
        }
    } else {
        SetFlag(FLAG_AFS_END);
    }
    SetFlag(FLAG_HEAD);
    return 1;
}

void cSeData::SetDriver() {
    SdeIssDataSet(m_No, m_pIss, (int)m_pIop, m_SpuAdrs, m_pData->m_pLong);
    SdeSsqDataSet(m_No, m_pIss, (int)m_pIop, m_SpuAdrs);
    SetFlag(FLAG_DRIVER);
}

int cSeData::LoadAfs() {
    if (IsAlive() == 1) {
        return 0;
    }
    m_pPtInfo = _MemoryAlloc(ADXF_CALC_PTINFO_SIZE(m_pLong->m_Num), 0x10, *m_pHeap);
    int file = Dir.getFileNo((char *)m_pData + m_pData->m_AfsName, 0, 0);
    if (ADXF_LoadPartitionFromAfsNw(m_PtId, 0, file, m_pPtInfo)) {
        return 0;
    }
    SetFlag(FLAG_AFS);
    return 1;
}

int cSeData::IsAlive() {
    return m_State == STATE_ALIVE;
}

int cSeData::IsFree() {
    return m_State == STATE_FREE;
}

int cSeData::IsRelease() {
    return m_State == STATE_RELEASE;
}

void cSeData::SetRelease() {
    if (m_State != STATE_FREE) {
        m_State = STATE_RELEASE;
    }
}

void cSeData::SetFlag(int flag) {
    m_Flag |= flag;
    if (CkFlag(FLAG_ALL) == 1) {
        if (!CkFlag(FLAG_SHRINK)) {
            if (m_pData->m_pIop != (u8 *)m_pData) {
                m_pHeap->shrink(m_pData, m_pData->m_pIop - (u8 *)m_pData, 0x10);
            }
            SetFlag(FLAG_SHRINK);
        }
        m_State = STATE_ALIVE;
    }
}

int cSeData::CkFlag(int flag) {
    return (m_Flag & flag) == flag;
}

void cSeData::SetHeap() {
    switch (m_No) {
    case 0:
        m_pHeap = &SoundHeap;
        m_pSpuHeap = &SpuHeap;
        break;
    case 3:
        m_pHeap = &SoundHeap;
        m_pSpuHeap = &SpuHeap;
        break;
    case 1:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 16:
    case 17:
    case 18:
    case 19:
        if (Sys.m_RoomNo == 0x504 || Sys.m_RoomNo == 0x506 || Sys.m_RoomNo == 0x801 || Sys.m_RoomNo == 0x4F || Sys.m_RoomNo == 0x4E) {
            m_pHeap = &RoomHeap;
        } else {
            m_pHeap = &SoundHeap;
        }
        m_pSpuHeap = &SpuHeapRoom;
        break;
    default:
        m_pHeap = &SoundHeap;
        m_pSpuHeap = &SpuHeapHigh;
        break;
    }
}

int cSeData::SpuAlloc(int size) {
    return m_pSpuHeap->Alloc(size);
}

void cSeData::SpuFree(int adrs) {
    m_pSpuHeap->Free(adrs);
}

void cSeData::GetName(int no, int id, char *name) {
    switch (no) {
    case 3:
        sprintf(name, "%s%02x", SeName[3], id & 0xFF);
        break;
    case 2:
        sprintf(name, "%s%03x", SeName[no], id & 0xFFF);
        break;
    case 1:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 16:
    case 17:
    case 18:
    case 19:
        sprintf(name, "%s%02x", SeName[1], id & 0xFF);
        break;
    case 6:
        sprintf(name, "%s%02x", SeName[6], id & 0xFF);
        break;
    }
}

cBgmData::cBgmData() : field_0x00(0), field_0x01(0), m_Flag(0), m_pHead(0), m_pTbl(0), m_pPtInfo(0), m_PtId(-1), m_No(-1) {
}

int cBgmData::IsReady() {
    return m_Flag == FLAG_ALL;
}

int cBgmData::IsFree() {
    return m_Flag == 0;
}

void cBgmData::Release() {
    if (!IsReadEnd()) {
        Dvd.Cancel((eDvdId)m_DvdId);
    }
    if (CkFlag(FLAG_AFS) == 1 && !CkFlag(FLAG_AFS_END) && ADXF_GetPtStat(m_PtId) == ADXF_STAT_READING) {
        ADXF_StopPtLd();
    }
    if (m_pHead) {
        m_pHeap->free(m_pHead);
    }
    if (m_pPtInfo) {
        m_pHeap->free(m_pPtInfo);
    }
    memset(this, 0, sizeof(*this));
    m_No = -1;
    m_PtId = -1;
    strcpy(m_Name, "");
}

void cBgmData::Move() {
    if (!CkFlag(FLAG_READ)) {
        return;
    }
    if (IsReady() == 1) {
        return;
    }
    if (!CkFlag(FLAG_HEAD)) {
        if (IsReadEnd() == 1) {
            SetHead();
            if (!LoadAfs()) {
                Release();
            }
        }
    } else if (CkFlag(FLAG_AFS) == 1 && ADXF_GetPtStat(m_PtId) == ADXF_STAT_READEND) {
        SetFlag(FLAG_AFS_END);
    }
}

int cBgmData::Load(int blk, int no) {
    char path[64];

    m_pHeap = &SoundHeap;
    m_PtId = blk + PT_BGM;
    m_No = no;
    switch (m_PtId) {
    case PT_BGM:
        sprintf(path, "bgm/bgm%02x.afd", no);
        break;
    case PT_EVENT:
        sprintf(path, "se/ev/ev%02x.afd", no);
        break;
    }
    if (!Dvd.FileExist(path)) {
        return 0;
    }
    m_DvdId = Dvd.ReadAlloc(path, (void **)&m_pHead, *m_pHeap, DVD_ID_NONE, 0, 0, 0);
    if (!m_DvdId || !m_pHead) {
        Release();
        return 0;
    }
    SetFlag(FLAG_READ);
    return 1;
}

int cBgmData::Load(int blk, char *name) {
    char path[64];

    m_pHeap = &SoundHeap;
    m_PtId = blk + PT_BGM;
    m_No = -1;
    strcpy(m_Name, name);
    switch (m_PtId) {
    case PT_BGM:
        return 0;
    case PT_EVENT:
        sprintf(path, "se/ev/%s.afd", name);
        break;
    }
    if (!Dvd.FileExist(path)) {
        return 0;
    }
    m_DvdId = Dvd.ReadAlloc(path, (void **)&m_pHead, *m_pHeap, DVD_ID_NONE, 0, 0, 0);
    if (!m_DvdId || !m_pHead) {
        Release();
        return 0;
    }
    SetFlag(FLAG_READ);
    return 1;
}

int cBgmData::IsReadEnd() {
    if (!m_DvdId) {
        return 1;
    }
    return Dvd.Check((eDvdId)m_DvdId) == 0;
}

void cBgmData::SetFlag(int flag) {
    m_Flag |= flag;
}

void cBgmData::SetHead() {
    if (!m_pHead->m_SetFlag) {
        m_pHead->m_pTbl = (SDE_LONG_TBL *)((int)m_pHead->m_pTbl + (int)m_pHead);
        if (m_pHead->m_pMem) {
            m_pHead->m_pMem = (void *)((int)m_pHead->m_pMem + (int)m_pHead);
        }
        m_pHead->m_SetFlag = 1;
    }
    m_pTbl = m_pHead->m_pTbl;
    SetFlag(FLAG_HEAD);
}

int cBgmData::CkFlag(int flag) {
    return (m_Flag & flag) == flag;
}

int cBgmData::LoadAfs() {
    char path[64];

    if (IsReady() == 1) {
        return 0;
    }
    m_pPtInfo = _MemoryAlloc(ADXF_CALC_PTINFO_SIZE(m_pHead->m_Num), 0x10, *m_pHeap);
    switch (m_PtId) {
    case PT_BGM:
        sprintf(path, "bgm/bgm%02x.afs", m_No);
        break;
    case PT_EVENT:
        if (m_No != -1) {
            sprintf(path, "se/ev/ev%02x.afs", m_No);
        } else {
            sprintf(path, "se/ev/%s.afs", m_Name);
        }
        break;
    }
    int file = Dir.getFileNo(path, 0, 0);
    if (ADXF_LoadPartitionFromAfsNw(m_PtId, 0, file, m_pPtInfo)) {
        return 0;
    }
    SetFlag(FLAG_AFS);
    return 1;
}
