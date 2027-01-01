#include <new>
#include "cAdx.h"
#include "aixp.h"
#include "cSnd.h"
#include "memory.h"
#include "eekernel.h"
#include "sifrpc.h"
#include "sde_iss.h"
#include "sde_system.h"
#include "sde_str.h"
#include "sde_ssq.h"
#include "sde_work.h"
#include "stageData.h"
#include <string.h>

cAdx Sde_player[SDE_VOICE_LONG];
SDE_SYSTEM_WORK Sde_system;
SDE_RPC Sde_rpc __attribute__((aligned(64)));

short deciBelTbl[128] = {
    -960, -421, -361, -325, -300, -281, -265, -252, -240, -230, -221, -212, -205, -198, -192, -186,
    -180, -175, -170, -165, -161, -156, -152, -148, -145, -141, -138, -134, -131, -128, -125, -122,
    -120, -117, -114, -112, -110, -107, -105, -103, -100, -98, -96, -94, -92, -90, -88, -86,
    -85, -83, -81, -79, -78, -76, -74, -73, -71, -70, -68, -67, -65, -64, -62, -61,
    -60, -58, -57, -56, -54, -53, -52, -51, -49, -48, -47, -46, -45, -43, -42, -41,
    -40, -39, -38, -37, -36, -35, -34, -33, -32, -31, -30, -29, -28, -27, -26, -25,
    -24, -23, -23, -22, -21, -20, -19, -18, -17, -17, -16, -15, -14, -13, -12, -12,
    -11, -10, -9, -9, -8, -7, -6, -6, -5, -4, -3, -3, -2, -1, -1, 0
};

/* memory of the players: what the library asks for, and what it needs for reading ahead */
enum {
    ADX_WORK_ALIGN = 0x40,
    ADX_WORK_CH = 0x40C0,
    ADX_WORK_3D = 0x85C0,
    ADX_WORK_FILE = 0x24,
    ADX_SCT_SIZE = 0x800,
    ADX_READ_RATE = 25000,
    ADX_READ_SMPL = 44
};

/* the bytes a player reads for one channel in a second */
static inline int getReadRate(int rate) {
    return rate / 1000 * ADX_READ_RATE;
}

/* what a player reads ahead, in whole sectors */
static inline int getReadSize(int ch, int size, int time) {
    return (ch * size / ADX_READ_SMPL * (time + 1) + ADX_SCT_SIZE) / ADX_SCT_SIZE * ADX_SCT_SIZE;
}

static inline int getWorkSize(int ch, int size, int time) {
    int work = ch * ADX_WORK_CH + ADX_WORK_FILE;

    return getReadSize(ch, size, time) + work;
}

cAdx::cAdx() {
}

cAdx::~cAdx() {
}

void cAdx::move() {
    if (!isOpen()) {
        return;
    }
    if (isAix()) {
        if (m_Aix.m_Handle == 0) {
            return;
        }
        if (m_WaitCnt) {
            m_WaitCnt--;
            if (!(m_AdxFlag & FLAG_WAIT)) {
                pause();
            }
            return;
        }
        if (m_AdxFlag & FLAG_WAIT) {
            pauseOff();
        }
        float diff = m_Aix.m_MasterVol - m_Aix.m_MasterEnd;
        if (diff < -0.1f) {
            m_Aix.m_MasterVol += 0.1f;
        } else if (diff > 0.1f) {
            m_Aix.m_MasterVol -= 0.1f;
        } else {
            m_Aix.m_MasterVol = m_Aix.m_MasterEnd;
        }
        int i;
        for (i = 0; i < m_TrkNum; i++) {
            if (m_Aix.m_FadeTime[i] > 0.0f) {
                m_Aix.m_FadeVol[i] -= (m_Aix.m_FadeVol[i] - m_Aix.m_Vol[i] * m_Aix.m_FadeEnd[i]) / m_Aix.m_FadeTime[i];
                m_Aix.m_FadeTime[i] -= 1.0f;
            } else {
                m_Aix.m_FadeVol[i] = m_Aix.m_Vol[i] * m_Aix.m_FadeEnd[i];
            }
            setOutVol(m_Aix.m_FadeVol[i], i);
        }
        int silent = 1;
        for (i = 0; i < m_TrkNum; i++) {
            if (m_Aix.m_FadeVol[i] > 0.0f) {
                silent = 0;
                break;
            }
        }
        if (m_AdxFlag & FLAG_FADE_PAUSE) {
            if (silent == 1) {
                if (!(m_AdxFlag & FLAG_PAUSE)) {
                    pause();
                }
            } else if (m_AdxFlag & FLAG_PAUSE) {
                pauseOff();
            }
        } else if (silent == 1) {
            stop();
        }
        if (m_Aix.m_Handle == 0) {
            if (m_AdxFlag & FLAG_FILE) {
                play(m_No);
            }
        } else {
            int stat = m_Aix.getStat();
            if (stat == ADXT_STAT_STOP || stat == ADXT_STAT_PLAYEND) {
                release();
            }
        }
    } else {
        if (m_Adx.m_Handle == 0) {
            return;
        }
        if (m_WaitCnt) {
            m_WaitCnt--;
            if (!(m_AdxFlag & FLAG_WAIT)) {
                pause();
            }
            return;
        }
        if (m_AdxFlag & FLAG_WAIT) {
            pauseOff();
        }
        float diff = m_Adx.m_MasterVol - m_Adx.m_MasterEnd;
        if (diff < -0.1f) {
            m_Adx.m_MasterVol += 0.1f;
        } else if (diff > 0.1f) {
            m_Adx.m_MasterVol -= 0.1f;
        } else {
            m_Adx.m_MasterVol = m_Adx.m_MasterEnd;
        }
        if (m_Adx.m_FadeTime > 0.0f) {
            m_Adx.m_FadeVol -= (m_Adx.m_FadeVol - m_Adx.m_Vol * m_Adx.m_FadeEnd) / m_Adx.m_FadeTime;
            m_Adx.m_FadeTime -= 1.0f;
        } else {
            m_Adx.m_FadeVol = m_Adx.m_Vol * m_Adx.m_FadeEnd;
        }
        setOutVol(m_Adx.m_FadeVol, CH_ALL);
        if (m_AdxFlag & FLAG_FADE_PAUSE) {
            if (m_Adx.m_FadeVol <= 0.0f) {
                if (!(m_AdxFlag & FLAG_PAUSE)) {
                    pause();
                }
            } else if (m_AdxFlag & FLAG_PAUSE) {
                pauseOff();
            }
        } else if (m_Adx.m_FadeVol <= 0.0f) {
            stop();
        }
        if (m_Adx.m_Handle == 0) {
            if (m_AdxFlag & FLAG_FILE) {
                play(m_No);
            }
        } else {
            int stat = m_Adx.getStat();
            if (stat == ADXT_STAT_STOP || stat == ADXT_STAT_PLAYEND) {
                release();
            }
        }
    }
}

int cAdx::setFile(int afs, SDE_LONG_HED *hed, int srd) {
    m_Open = 1;
    m_AfsNo = afs;
    m_pMem = hed->m_pMem;
    m_pTblTop = hed->m_pTbl;
    m_AdxFlag |= FLAG_FILE;
    if (srd) {
        m_AdxFlag |= FLAG_SRD;
    }
    return 1;
}

int cAdx::standby(int no) {
    int ret;
    void *pMem;

    m_pTbl = &m_pTblTop[no];
    m_TrkNum = m_pTbl->m_TrkMax;
    m_OutType = m_pTbl->getOutType();
    m_No = no;
    memcpy(m_User, m_pTbl->m_User, sizeof(m_User));
    pMem = 0;
    if (m_pTbl->m_Mem) {
        pMem = m_pMem;
    }
    if (isAix() == 1) {
        ret = m_Aix.standby(m_AfsNo, m_pTbl);
    } else {
        int srd;
        if (m_pTbl->getChNum() < SDE_LONG_TBL::SRD_MAX && (m_AdxFlag & FLAG_SRD)) {
            srd = 1;
        } else {
            srd = 0;
            m_AdxFlag &= ~FLAG_SRD;
        }
        ret = m_Adx.standby(m_AfsNo, m_pTbl, pMem, srd);
    }
    m_AdxFlag |= FLAG_PAUSE;
    if (ret == 0) {
        release();
    }
    return ret;
}

int cAdx::play(int no) {
    int ret;
    void *pMem;

    m_pTbl = &m_pTblTop[no];
    m_TrkNum = m_pTbl->m_TrkMax;
    m_OutType = m_pTbl->getOutType();
    m_No = no;
    memcpy(m_User, m_pTbl->m_User, sizeof(m_User));
    pMem = 0;
    if (m_pTbl->m_Mem) {
        pMem = m_pMem;
    }
    if (isAix() == 1) {
        ret = m_Aix.play(m_AfsNo, m_pTbl);
    } else {
        int srd;
        if (m_pTbl->getChNum() < SDE_LONG_TBL::SRD_MAX && (m_AdxFlag & FLAG_SRD)) {
            srd = 1;
        } else {
            srd = 0;
            m_AdxFlag &= ~FLAG_SRD;
        }
        ret = m_Adx.play(m_AfsNo, m_pTbl, pMem, srd);
    }
    if (ret == 0) {
        release();
    }
    return ret;
}

void cAdx::release() {
    if (!isOpen()) {
        return;
    }
    if (isAix() == 1) {
        m_Aix.release();
    } else {
        m_Adx.release();
    }
    memset(this, 0, sizeof(*this));
}

void cAdx::stop() {
    if (!isOpen()) {
        return;
    }
    if (isAix() == 1) {
        m_Aix.stop();
    } else {
        m_Adx.stop();
    }
}

void cAdx::pause() {
    if (!isOpen()) {
        return;
    }
    if (isAix() == 1) {
        m_Aix.pause();
    } else {
        m_Adx.pause();
    }
    m_AdxFlag |= FLAG_PAUSE;
}

void cAdx::pauseOff() {
    if (!isOpen()) {
        return;
    }
    if (isAix() == 1) {
        m_Aix.pauseOff();
    } else {
        m_Adx.pauseOff();
    }
    m_AdxFlag &= ~FLAG_PAUSE;
}

void cAdx::setOutVol(float vol, int ch) {
    if (!isOpen()) {
        return;
    }
    if (isAix() == 1) {
        m_Aix.setOutVol(vol, m_OutType, ch);
    } else {
        m_Adx.setOutVol(vol, m_OutType);
    }
}

void cAdx::setFade(float vol, float time, int ch) {
    if (!isOpen()) {
        return;
    }
    if (vol < 0.001f) {
        vol = 0.0f;
    }
    if (isAix() == 1) {
        m_Aix.setFade(vol, time, ch);
    } else {
        m_Adx.setFade(vol, time);
    }
}

void cAdx::setPan(int pan, int ch) {
    if (!isOpen()) {
        return;
    }
    if (m_TrkNum > 1) {
        m_Aix.setPan(ch, pan);
    } else {
        m_Adx.setPan(ch, pan);
    }
}

void cAdx::setPos(int x, int y) {
    if (!isOpen()) {
        return;
    }
    if (isAix() != 1) {
        m_Adx.setPos(x, y);
    }
}

int cAdx::getStat() {
    if (!isOpen()) {
        return STAT_NONE;
    }
    int stat;
    if (isAix() == 1) {
        stat = m_Aix.getStat();
    } else {
        stat = m_Adx.getStat();
    }
    return stat;
}

int cAdx::checkFlag(unsigned int flag) {
    if (!isOpen()) {
        return 0;
    }
    return (m_AdxFlag & flag) != 0;
}

void cAdx::setFlag(unsigned int flag) {
    if (!isOpen()) {
        return;
    }
    m_AdxFlag |= flag;
}

void cAdx::clearFlag(unsigned int flag) {
    if (!isOpen()) {
        return;
    }
    m_AdxFlag &= ~flag;
}

void cAdx::setVol(float vol, int ch) {
    if (!isOpen()) {
        return;
    }
    if (isAix() == 1) {
        if (ch < 0) {
            for (int i = 0; i < m_TrkNum; i++) {
                m_Aix.m_Vol[i] = vol;
            }
        } else {
            m_Aix.m_Vol[ch] = vol;
        }
    } else {
        m_Adx.m_Vol = vol;
    }
}

float cAdx::getVol(int ch) {
    if (!isOpen()) {
        return 0.0f;
    }
    float vol;
    if (isAix() == 1) {
        vol = m_Aix.m_Vol[ch];
    } else {
        vol = m_Adx.m_Vol;
    }
    return vol;
}

void cAdx::setMasterVol(float vol, int now) {
    if (!isOpen()) {
        return;
    }
    if (isAix() == 1) {
        m_Aix.m_MasterEnd = vol;
        if (now == 1) {
            m_Aix.m_MasterVol = vol;
        }
    } else {
        m_Adx.m_MasterEnd = vol;
        if (now == 1) {
            m_Adx.m_MasterVol = vol;
        }
    }
}

void cAdx::setWait(int frame) {
    if (!isOpen()) {
        return;
    }
    m_WaitCnt = frame;
}

int cAdx::isOpen() {
    return m_Open;
}

int cAdx::isPause() {
    if (m_AdxFlag & FLAG_PAUSE) {
        return 1;
    }
    return 0;
}

int cAdx::isSrd() {
    if (m_AdxFlag & FLAG_SRD) {
        return 1;
    }
    return 0;
}

int cAdx::isFadeOut() {
    if (!isOpen()) {
        return 1;
    }
    if (isAix() == 1) {
        for (int i = 0; i < m_TrkNum; i++) {
            if (m_Aix.m_FadeEnd[i] > 0.0f) {
                return 0;
            }
        }
    } else {
        if (m_Adx.m_FadeEnd > 0.0f) {
            return 0;
        }
    }
    return 1;
}

int cAdx::isAix() {
    if (m_TrkNum > 1) {
        return 1;
    }
    return 0;
}

int cAdx::getTrkNum() {
    if (!isOpen()) {
        return 0;
    }
    return m_TrkNum;
}

int cAdx::getChNum() {
    if (!isOpen()) {
        return 0;
    }
    if (isAix() == 1) {
        return m_Aix.m_ChNum;
    }
    return m_Adx.m_ChNum;
}

int ADX_WORK::create(int rate, int time, int mem, int srd) {
    if (m_ChNum >= 2 || srd == 0) {
        if (mem == 1) {
            m_WorkSize = m_ChNum * ADX_WORK_CH + ADX_WORK_ALIGN;
        } else {
            m_WorkSize = getWorkSize(m_ChNum, getReadRate(rate), time) + ADX_WORK_ALIGN;
        }
        m_pWork = MemAlloc(m_WorkSize, ADX_WORK_ALIGN, SoundHeap);
        if (m_pWork == 0) {
            return 0;
        }
        m_Handle = ADXT_Create(m_ChNum, m_pWork, m_WorkSize);
    } else {
        if (mem == 1) {
            m_WorkSize = ADX_WORK_3D;
        } else {
            m_WorkSize = getReadSize(1, getReadRate(rate), time) + (ADX_WORK_3D + ADX_WORK_FILE);
        }
        m_pWork = MemAlloc(m_WorkSize, ADX_WORK_ALIGN, SoundHeap);
        if (m_pWork == 0) {
            return 0;
        }
        m_Handle = ADXT_Create3D(m_pWork, m_WorkSize);
    }
    if (m_Handle == 0) {
        MemFree(m_pWork, SoundHeap);
        m_pWork = 0;
        return 0;
    }
    return 1;
}

void ADX_WORK::release() {
    if (m_Handle) {
        ADXT_Destroy(m_Handle);
        MemFree(m_pWork, SoundHeap);
    }
}

int ADX_WORK::standby(int afs, SDE_LONG_TBL *tbl, void *pMem, int srd) {
    if (m_Handle) {
        return 0;
    }
    int mem;
    if (tbl->m_Mem) {
        mem = 1;
    } else {
        mem = 0;
    }
    m_Vol = tbl->m_Vol;
    m_UpTime = tbl->m_UpTime;
    m_DownTime = tbl->m_DownTime;
    m_FadeEnd = 0.0f;
    m_FadeTime = 0.0f;
    m_SrdRate = ((int)((float)tbl->m_SrdVol / (float)tbl->m_Vol * 100.0f) + 1) / 100.0f;
    m_SmpRate = tbl->m_SmpRate;
    m_ChNum = tbl->getChNum();
    if (m_ChNum == 0) {
        m_ChNum = 2;
    }
    m_MasterVol = 1.0f;
    m_MasterEnd = 1.0f;
    if (create(tbl->m_SmpRate, tbl->m_BufTime, mem, srd) == 0) {
        return 0;
    }
    pause();
    ADXT_SetLpFlg(m_Handle, 1);
    if (mem == 1) {
        ADXT_StartMemIdx(m_Handle, pMem, tbl->m_FileNo);
    } else {
        ADXT_StartAfs(m_Handle, afs, tbl->m_FileNo);
    }
    setReloadTime(2.0f);
    return 1;
}

int ADX_WORK::play(int afs, SDE_LONG_TBL *tbl, void *pMem, int srd) {
    int ret = standby(afs, tbl, pMem, srd);

    pauseOff();
    return ret;
}

void ADX_WORK::stop() {
    if (m_Handle) {
        ADXT_Stop(m_Handle);
    }
}

void ADX_WORK::pause() {
    if (m_Handle) {
        ADXT_Pause(m_Handle, 1);
    }
}

void ADX_WORK::pauseOff() {
    if (m_Handle) {
        ADXT_Pause(m_Handle, 0);
    }
}

void ADX_WORK::setOutVol(float vol, int type) {
    if (m_Handle == 0) {
        return;
    }
    float out = vol * Snd.m_OutVol[type] / 127.0f;
    out = out * Snd.m_OutVol2[type] / 127.0f;
    if (SdeSystemOutModeGet() == SDE_SYSTEM_WORK::OUT_SURROUND) {
        out *= m_SrdRate;
    }
    out *= m_MasterVol;
    if (out >= 127.0f) {
        out = 127.0f;
    }
    ADXT_SetOutVol(m_Handle, deciBelTbl[(int)out]);
    m_FadeVol = vol;
}

void ADX_WORK::setFade(float vol, float time) {
    if (m_Handle == 0) {
        return;
    }
    if (time == 0.0f) {
        if (m_FadeEnd >= vol) {
            m_FadeTime = m_DownTime;
        } else {
            m_FadeTime = m_UpTime;
        }
    } else {
        m_FadeTime = time;
    }
    m_FadeEnd = vol;
}

void ADX_WORK::setPan(int ch, int pan) {
    if (m_Handle) {
        ADXT_SetOutPan(m_Handle, ch, pan);
    }
}

void ADX_WORK::setPos(int x, int y) {
    if (m_Handle) {
        ADXT_SetOutPos(m_Handle, x, y);
    }
}

int ADX_WORK::getStat() {
    if (m_Handle == 0) {
        return ADXT_STAT_STOP;
    }
    return ADXT_GetStat(m_Handle);
}

void ADX_WORK::setReloadTime(float time) {
    if (m_Handle) {
        if (time == 0.0f) {
            ADXT_SetReloadTime(m_Handle, 2.0f, m_ChNum, m_SmpRate);
        } else {
            ADXT_SetReloadTime(m_Handle, time, m_ChNum, m_SmpRate);
        }
    }
}

int AIX_WORK::create(int rate, int time, int trk) {
    int size = getWorkSize(m_ChNum, getReadRate(rate), time);

    m_WorkSize = size * trk + ADX_WORK_ALIGN;
    m_pWork = MemAlloc(m_WorkSize, ADX_WORK_ALIGN, SoundHeap);
    if (m_pWork == 0) {
        return 0;
    }
    m_Handle = AIXP_Create(trk, m_ChNum, m_pWork, m_WorkSize);
    if (m_Handle == 0) {
        MemFree(m_pWork, SoundHeap);
        m_pWork = 0;
        return 0;
    }
    return 1;
}

void AIX_WORK::release() {
    if (m_Handle) {
        AIXP_Destroy(m_Handle);
        MemFree(m_pWork, SoundHeap);
    }
}

int AIX_WORK::standby(int afs, SDE_LONG_TBL *tbl) {
    if (m_Handle) {
        return 0;
    }
    for (int i = 0; i < tbl->m_TrkMax; i++) {
        m_Vol[i] = tbl->m_Vol;
        m_FadeEnd[i] = 0.0f;
        m_FadeTime[i] = 0.0f;
    }
    m_UpTime = tbl->m_UpTime;
    m_DownTime = tbl->m_DownTime;
    m_SrdRate = ((int)((float)tbl->m_SrdVol / (float)tbl->m_Vol * 100.0f) + 1) / 100.0f;
    m_TrkNum = tbl->m_TrkMax;
    m_ChNum = tbl->getChNum();
    if (m_ChNum == 0) {
        m_ChNum = 2;
    }
    m_MasterVol = 1.0f;
    m_MasterEnd = 1.0f;
    if (create(tbl->m_SmpRate, tbl->m_BufTime, tbl->m_TrkMax) == 0) {
        return 0;
    }
    pause();
    AIXP_SetLpSw(m_Handle, 1);
    func_0032DEF8(m_Handle, 1);
    func_0032DF70(m_Handle, 1, 1);
    AIXP_StartAfs(m_Handle, afs, tbl->m_FileNo);
    setReloadTime(2.0f);
    return 1;
}

int AIX_WORK::play(int afs, SDE_LONG_TBL *tbl) {
    int ret = standby(afs, tbl);

    pauseOff();
    return ret;
}

void AIX_WORK::stop() {
    if (m_Handle) {
        AIXP_Stop(m_Handle);
    }
}

void AIX_WORK::pause() {
    if (m_Handle) {
        AIXP_Pause(m_Handle, 1);
    }
}

void AIX_WORK::pauseOff() {
    if (m_Handle) {
        AIXP_Pause(m_Handle, 0);
    }
}

void AIX_WORK::setOutVol(float vol, int type, int trk) {
    if (m_Handle == 0) {
        return;
    }
    float out = vol * Snd.m_OutVol[type] / 127.0f;
    out = out * Snd.m_OutVol2[type] / 127.0f;
    if (SdeSystemOutModeGet() == SDE_SYSTEM_WORK::OUT_SURROUND) {
        out *= m_SrdRate;
    }
    out *= m_MasterVol;
    if (out >= 127.0f) {
        out = 127.0f;
    }
    if (trk == cAdx::CH_ALL) {
        for (int i = 0; i < m_TrkNum; i++) {
            AIXP_SetOutVol(m_Handle, i, deciBelTbl[(int)out]);
            m_FadeVol[i] = vol;
        }
    } else {
        AIXP_SetOutVol(m_Handle, trk, deciBelTbl[(int)out]);
        m_FadeVol[trk] = vol;
    }
}

void AIX_WORK::setFade(float vol, float time, int trk) {
    float frame;

    if (m_Handle == 0) {
        return;
    }
    if (trk == cAdx::CH_ALL) {
        for (int i = 0; i < m_TrkNum; i++) {
            if (time == 0.0f) {
                if (vol <= m_FadeEnd[i]) {
                    frame = m_DownTime;
                } else {
                    frame = m_UpTime;
                }
            } else {
                frame = time;
            }
            m_FadeTime[i] = frame;
            m_FadeEnd[i] = vol;
        }
        return;
    }
    if (time == 0.0f) {
        if (vol <= m_FadeEnd[trk]) {
            frame = m_DownTime;
        } else {
            frame = m_UpTime;
        }
    } else {
        frame = time;
    }
    m_FadeTime[trk] = frame;
    m_FadeEnd[trk] = vol;
}

void AIX_WORK::setPan(int ch, int pan) {
    if (m_Handle) {
        for (int i = 0; i < m_TrkNum; i++) {
            ADXT_SetOutPan(getAdxt(i), ch, pan);
        }
    }
}

int AIX_WORK::getStat() {
    if (m_Handle == 0) {
        return ADXT_STAT_STOP;
    }
    switch (AIXP_GetStat(m_Handle)) {
    case AIXP_STAT_STOP:
        return ADXT_STAT_STOP;
    case AIXP_STAT_PREP:
        return ADXT_STAT_PREP;
    case AIXP_STAT_PLAYING:
        return ADXT_STAT_PLAYING;
    case AIXP_STAT_PLAYEND:
        return ADXT_STAT_PLAYEND;
    case AIXP_STAT_ERROR:
    default:
        return ADXT_STAT_ERROR;
    }
}

void *AIX_WORK::getAdxt(int trk) {
    if (m_Handle == 0) {
        return 0;
    }
    return AIXP_GetAdxt(m_Handle, trk);
}

void AIX_WORK::setReloadTime(float time) {
    if (m_Handle) {
        AIXP_SetReloadTime(m_Handle, time);
    }
}

void SdeEfxGet(short core, SDE_EFX *efx) {
    *efx = Sde_system.m_Efx[core];
}

int SdeEfxSet(short core, SDE_EFX *efx) {
    SDE_EFX *now = &Sde_system.m_Efx[core];
    int err = 0;

    if (core == 0) {
        err = efx->m_Flag & 1;
    }
    if (efx->m_Type < 0 || efx->m_Type >= SDE_EFX::TYPE_MAX) {
        err++;
    }
    if (efx->m_DepthL < 0 || efx->m_DepthL > SDE_EFX::DEPTH_MAX) {
        err++;
    }
    if (efx->m_DepthR < 0 || efx->m_DepthR > SDE_EFX::DEPTH_MAX) {
        err++;
    }
    if (efx->m_Delay < 0 || efx->m_Delay > SDE_EFX::PARAM_MAX) {
        err++;
    }
    if (efx->m_FeedBack < 0 || efx->m_FeedBack > SDE_EFX::PARAM_MAX) {
        err++;
    }
    if ((efx->m_EndAdrs & 0x1FFFF) != 0x1FFFF) {
        err++;
    }
    if (err) {
        return -1;
    }
    now->m_Type = efx->m_Type;
    now->m_Flag = efx->m_Flag;
    now->m_DepthL = efx->m_DepthL;
    now->m_DepthR = efx->m_DepthR;
    now->m_Delay = efx->m_Delay;
    now->m_FeedBack = efx->m_FeedBack;
    now->m_EndAdrs = efx->m_EndAdrs;
    now->m_Size = SdeEfxSizeGet(now->m_Type);
    return 0;
}

int Sde_efx_size[SDE_EFX::TYPE_MAX] = {
    0, 0x26C0, 0x1F40, 0x4840, 0x6FE0, 0xADE0, 0xF6C0, 0x18040, 0x18040, 0x3C00
};

int SdeEfxSizeGet(short type) {
    return Sde_efx_size[type];
}

void SdeEfxOutSet() {
    for (int i = 0; i < SDE_SYSTEM_WORK::CORE_MAX; i++) {
        Sde_efx_out[i] = Sde_system.m_Efx[i];
    }
}

void SdeIssDataSet(short blk, SDE_ISS_FILE *file, int iopAdrs, int spuAdrs, SDE_LONG_HED *hed) {
    SDE_ISS_HED *iss = &Sde_iss_hed[blk];
    SDE_RPC *rpc = &Sde_rpc;

    iss->m_TblMax = file->m_TblMax;
    iss->m_pTbl = (SDE_ISS_TBL *)((char *)file + file->m_TblOfs);
    iss->m_IopAdrs = iopAdrs;
    iss->m_SpuAdrs = spuAdrs;
    if (file->m_CurveOfs == 0) {
        iss->m_pCurve = 0;
    } else {
        iss->m_pCurve = (SDE_CURVE_HED *)((char *)file + file->m_CurveOfs);
    }
    iss->m_SsqMax = file->m_SsqMax;
    if (file->m_SsqOfs == 0) {
        iss->m_pSsq = 0;
    } else {
        iss->m_pSsq = (char *)file + file->m_SsqOfs;
    }
    if (file->m_SeqOfs == 0) {
        iss->m_pSeq = 0;
    } else {
        iss->m_pSeq = (char *)file + file->m_SeqOfs;
    }
    Sde_long_hed[blk] = hed;
    if (hed) {
        if (hed->m_SetFlag == 0) {
            hed->m_pTbl = (SDE_LONG_TBL *)((int)hed->m_pTbl + (int)hed);
            if (Sde_long_hed[blk]->m_pMem) {
                Sde_long_hed[blk]->m_pMem = (void *)((int)Sde_long_hed[blk]->m_pMem + (int)Sde_long_hed[blk]);
            }
            Sde_long_hed[blk]->m_SetFlag = 1;
        }
    }
    rpc->m_Send[1] = blk;
    rpc->m_Send[2] = iss->m_TblMax;
    rpc->m_Send[3] = (int)iss->m_pTbl;
    rpc->m_Send[4] = iss->m_IopAdrs;
    rpc->m_Send[5] = iss->m_SpuAdrs;
    rpc->m_Send[6] = (int)iss->m_pCurve;
    rpc->m_Send[7] = iss->m_SsqMax;
    rpc->m_Send[8] = (int)iss->m_pSsq;
    rpc->m_Send[9] = (int)iss->m_pSeq;
    SdeRpcCall(SDE_RPC::CMD_ISS_DATA);
}

int SdeIssTblGet(short blk, short req, SDE_ISS_TBL *tbl) {
    SDE_ISS_HED *hed = &Sde_iss_hed[blk];

    if (req >= (short)hed->m_TblMax) {
        SdeIssTblClear(blk, req, tbl);
        return -1;
    }
    SDE_ISS_TBL *src = hed->m_pTbl;
    src += req;
    if (src->m_Attr & SDE_ISS_TBL::ATTR_DUMMY) {
        SdeIssTblClear(blk, req, tbl);
        return -1;
    }
    *tbl = *src;
    tbl->m_BlkNo = blk;
    tbl->m_ReqNo = req;
    return 0;
}

void SdeIssTblClear(short blk, short req, SDE_ISS_TBL *tbl) {
    memset(tbl, 0, sizeof(SDE_ISS_TBL));
    tbl->m_ReqNo = req;
    tbl->m_BlkNo = blk;
    tbl->m_Attr = SDE_ISS_TBL::ATTR_DUMMY;
}

int SdeIssPlay(SDE_ISS_TBL *tbl, int id) {
    if (tbl->m_Attr & SDE_ISS_TBL::ATTR_DUMMY) {
        return 0;
    }
    SDE_ISS_REQ *req = SdeIssReqGet();
    if (req == 0) {
        return 0;
    }
    req->m_BeFlag = 3;
    if (id) {
        req->m_SndId = id;
    } else {
        req->m_SndId = SdeSndIdGet();
    }
    req->m_OwnerId = 0;
    req->m_Type = 2;
    req->m_Kind = SDE_KIND_ISS;
    req->m_Ctrl = -1;
    req->m_Time = 0;
    req->m_OwnerNo = -1;
    req->m_OwnerTrk = 0;
    req->m_SsqFlag = 0;
    req->m_SteVol = 0;
    req->m_SrdVol = 0;
    req->m_Pan = 0;
    req->m_Pitch = 0;
    req->m_Tbl = *tbl;
    if (req->m_Tbl.m_LongNo != SDE_ISS_TBL::LONG_NONE) {
        req->m_Kind |= SDE_VOICE_KIND_LONG;
    }
    return req->m_SndId;
}

int SdeIssParamSet(int id, SDE_ISS_TBL *tbl) {
    SDE_ISS_REQ *req = SdeIssReqGet();

    if (req == 0) {
        return -1;
    }
    req->m_BeFlag = 1;
    req->m_SndId = id;
    req->m_OwnerId = 0;
    req->m_Type = SDE_ISS_REQ::TYPE_CTRL;
    req->m_Kind = SDE_KIND_ISS;
    req->m_Ctrl = 1;
    req->m_Time = 0;
    req->m_OwnerNo = -1;
    req->m_OwnerTrk = 0;
    req->m_SsqFlag = 0;
    req->m_SteVol = 0;
    req->m_SrdVol = 0;
    req->m_Pan = 0;
    req->m_Pitch = 0;
    req->m_Tbl = *tbl;
    if (Sde_long_hed[req->m_Tbl.m_BlkNo] && req->m_Tbl.m_LongNo != SDE_ISS_TBL::LONG_NONE) {
        req->m_Kind |= SDE_VOICE_KIND_LONG;
    }
    return 0;
}

int SdeIssStop(int id, short time) {
    SDE_ISS_REQ *req = SdeIssReqGet();

    if (req == 0) {
        return -1;
    }
    req->m_BeFlag = 1;
    req->m_SndId = id;
    req->m_OwnerId = 0;
    req->m_Type = SDE_ISS_REQ::TYPE_CTRL;
    req->m_Kind = SDE_KIND_ISS;
    req->m_Ctrl = 0;
    req->m_Time = time;
    req->m_OwnerNo = -1;
    req->m_OwnerTrk = 0;
    req->m_SsqFlag = 0;
    req->m_SteVol = 0;
    req->m_SrdVol = 0;
    req->m_Pan = 0;
    req->m_Pitch = 0;
    return 0;
}

int SdeIssStatGet(int id) {
    if (SdeIssReqSearchId(SDE_KIND_ISS, id)) {
        return SDE_ISS_STAT_REQ;
    }
    if (SdeChannelSearchId(id)) {
        return SDE_ISS_STAT_PLAY;
    }
    return SDE_ISS_STAT_STOP;
}

int SdeIssBlkStatGet(short blk) {
    if (SdeIssReqSearchBlk(SDE_KIND_ISS, blk)) {
        return SDE_ISS_STAT_REQ;
    }
    if (SdeChannelSearchBlk(blk)) {
        return SDE_ISS_STAT_PLAY;
    }
    return SDE_ISS_STAT_STOP;
}

int SdeIssIsUse() {
    if (SdeIssReqSearchId(SDE_KIND_ISS, 0)) {
        return 1;
    }
    return Sde_system.m_VoiceNum[SDE_SYSTEM_WORK::NUM_ISS] != 0;
}

int SdeIssDistSet(SDE_ISS_TBL *tbl, short dist) {
    short val;
    int ret;

    SDE_ISS_HED *iss = &Sde_iss_hed[tbl->m_BlkNo];
    if (iss->m_pCurve == 0) {
        return 0;
    }
    if (tbl->m_Attr & SDE_ISS_TBL::ATTR_NO_DIST) {
        return 0;
    }
    ret = SdeCurveVolGet(dist, tbl, &val);
    if (ret == -1) {
        return -1;
    }
    if (ret == 0) {
        tbl->m_SrdVol = tbl->m_SteVol = tbl->m_SteVol * val / 127;
    }
    ret = SdeCurvePitchGet(dist, tbl, &val);
    if (ret == -1) {
        return -1;
    }
    if (ret == 0) {
        tbl->m_PitchAdd = val;
    }
    return 0;
}

int SdeIssDirSet(SDE_ISS_TBL *tbl, short ang) {
    int ret = 0;
    short pan;

    if (!(tbl->m_Attr & SDE_ISS_TBL::ATTR_NO_SRD)) {
        ret = SdeAngToPan(ang, &pan);
        if (ret == 0) {
            tbl->m_StePan = pan;
        }
    }
    if (!(tbl->m_Attr & SDE_ISS_TBL::ATTR_NO_SRD_DPL)) {
        tbl->m_SrdDir = ang;
    }
    return ret;
}

void SdeSystemInit() {
    SDE_RPC *rpc = &Sde_rpc;

    sceSifInitRpc(0);
    SdeWorkInit();
    SdeRpcBind();
    rpc->m_Send[1] = (int)Sde_voice_out;
    rpc->m_Send[2] = (int)Sde_voice_stat;
    SdeRpcCall(SDE_RPC::CMD_INIT_0);
    SdeRpcCall(SDE_RPC::CMD_INIT_1);
}

void SdeSystemMain() {
    SDE_SYSTEM_WORK *sys = &Sde_system;

    if (sys->m_SendFlag) {
        SdeSystemSend();
        sys->m_SendFlag = 0;
    }
    unsigned int start = *T1_COUNT;
    sys->m_FrameCnt++;
    SdeRnd();
    SdeStrIopStatGet();
    SdeVoiceStatGet();
    SdeSystemStatGet(sys);
    SdeChannelCount();
    SdeIssMain();
    SdeStrMain();
    SdeSsqMain();
    SdeVoiceMain();
    SdeEfxOutSet();
    SdeStrOutSet();
    SdeVoiceOutSet();
    SdeSystemOrderSet(sys);
    for (int i = 0; i < SDE_VOICE_LONG; i++) {
        Sde_player[i].move();
    }
    unsigned int end = *T1_COUNT;
    if (end < start) {
        sys->m_MainTime = 0;
    } else {
        sys->m_MainTime = end - start;
    }
    if (sys->m_MainTime > sys->m_MainTimeMax) {
        sys->m_MainTimeMax = sys->m_MainTime;
    }
}

void SdeSystemStatGet(SDE_SYSTEM_WORK *sys) {
    sys->m_IopStat[0] = Sde_iop_stat[0];
    sys->m_IopStat[1] = Sde_iop_stat[1];
    sys->m_IopStat[2] = Sde_iop_stat[2];
    sys->m_IopStat[3] = Sde_iop_stat[3];
    sys->m_IopStat[4] = Sde_iop_stat[4];
    sys->m_IopStat[5] = Sde_iop_stat[5];
    sys->m_IopStat[6] = Sde_iop_stat[6];
}

void SdeSystemOrderSet(SDE_SYSTEM_WORK *sys) {
    Sde_iop_order[0] = sys->m_IopOrder;
}

void SdeSystemSend() {
    SDE_SYSTEM_WORK *sys = &Sde_system;
    int sec;
    int usec;

    sys->m_SendFlag = 0;
    int startTime = GetTimerSystemTime();
    unsigned int start = *T1_COUNT;
    char *buf = (char *)Sde_voice_out;
    SyncDCache(buf, buf + SDE_IOP_BUF_SIZE - 1);
    buf = (char *)Sde_voice_stat;
    SyncDCache(buf, buf + SDE_IOP_BUF_SIZE - 1);
    SdeRpcCall(SDE_RPC::CMD_FRAME);
    unsigned int end = *T1_COUNT;
    int endTime = GetTimerSystemTime();
    if (end < start) {
        sys->m_SendTime = 0;
    } else {
        sys->m_SendTime = end - start;
    }
    TimerBusClock2USec((unsigned int)(endTime - startTime), &sec, &usec);
    sys->m_SendUsec = usec;
    if (sys->m_SendTime > sys->m_SendTimeMax) {
        sys->m_SendTimeMax = sys->m_SendTime;
    }
    if (sys->m_SendUsec > sys->m_SendUsecMax) {
        sys->m_SendUsecMax = sys->m_SendUsec;
    }
}

void SdeSystemVolGet(SDE_SYSTEM_VOL *vol) {
    *vol = Sde_system.m_Vol;
}

void SdeSystemVolSet(SDE_SYSTEM_VOL *vol) {
    SDE_SYSTEM_WORK *sys = &Sde_system;

    sys->m_Vol = *vol;
    sys->m_VolNow.m_IssBgm = 0;
    sys->m_VolNow.m_IssSe = (sys->m_Vol.m_MasterSe << 8) * sys->m_Vol.m_AdjIssSe / 127;
    sys->m_VolNow.m_StrBgm = (sys->m_Vol.m_MasterBgm << 8) * sys->m_Vol.m_AdjStrBgm / 127;
    sys->m_VolNow.m_StrSe = (sys->m_Vol.m_MasterSe << 8) * sys->m_Vol.m_AdjStrSe / 127;
    sys->m_VolNow.m_SsqBgm = (sys->m_Vol.m_MasterBgm << 8) * sys->m_Vol.m_AdjSsqBgm / 127;
    sys->m_VolNow.m_SsqSe = (sys->m_Vol.m_MasterSe << 8) * sys->m_Vol.m_AdjSsqSe / 127;
}

int SdeSystemOutModeGet() {
    return Sde_system.m_OutMode;
}

void SdeSystemOutModeSet(int mode) {
    if (mode == SDE_SYSTEM_WORK::OUT_MONO) {
        ADXT_SetOutputMono(1);
    } else {
        ADXT_SetOutputMono(0);
    }
    Sde_system.m_OutMode = mode;
}

void SdePlayVolReset(unsigned char kind) {
    SDE_SYSTEM_WORK *sys = &Sde_system;

    if (kind & SDE_KIND_ISS) {
        sys->m_ResetFlag |= SDE_SYSTEM_WORK::ISS_VOL;
    }
    if (kind & SDE_KIND_STR) {
        sys->m_ResetFlag |= SDE_SYSTEM_WORK::STR_VOL;
    }
    if (kind & SDE_KIND_SSQ) {
        sys->m_ResetFlag |= SDE_SYSTEM_WORK::SSQ_VOL;
    }
}
