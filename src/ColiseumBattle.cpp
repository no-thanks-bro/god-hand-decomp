#include <new>
#include "ColiseumBattle.h"
#include "bit.h"
#include "cCamera.h"
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cDvd.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cGame.h"
#include "cHeatSys.h"
#include "cIDManager.h"
#include "classFADE.h"
#include "cSnd.h"
#include "cOmItem.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cScenario.h"
#include "dbObj.h"
#include "espSys.h"
#include "memory.h"
#include "pad.h"
#include "rnd.h"
#include "setScrollFlagScrollLayer.h"
#include "string.h"
#include "Sys.h"

static void (ColiseumBattle::*MainTbl[])() = {
    &ColiseumBattle::MoveBattle,
    &ColiseumBattle::MoveClear,
    &ColiseumBattle::MoveState2,
    &ColiseumBattle::MoveTimeOver,
    &ColiseumBattle::MoveEnd
};

static void (ColiseumBattle::*InitTbl[])() = {
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle03,
    &ColiseumBattle::InitBattle04,
    &ColiseumBattle::InitBattle05,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle07,
    &ColiseumBattle::InitBattle08,
    &ColiseumBattle::InitBattle09,
    &ColiseumBattle::InitBattle10,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle12,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle14,
    &ColiseumBattle::InitBattle15,
    &ColiseumBattle::InitBattle16,
    &ColiseumBattle::InitBattle17,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle20,
    &ColiseumBattle::InitBattle21,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle27,
    &ColiseumBattle::InitBattle28,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle30,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle35,
    &ColiseumBattle::InitBattle36,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle40,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle42,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle49,
    &ColiseumBattle::InitBattle00,
    &ColiseumBattle::InitBattle51
};

static void (ColiseumBattle::*MoveTbl[])() = {
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle03,
    &ColiseumBattle::MoveBattle04,
    &ColiseumBattle::MoveBattle05,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle07,
    &ColiseumBattle::MoveBattle08,
    &ColiseumBattle::MoveBattle09,
    &ColiseumBattle::MoveBattle10,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle12,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle14,
    &ColiseumBattle::MoveBattle15,
    &ColiseumBattle::MoveBattle16,
    &ColiseumBattle::MoveBattle17,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle20,
    &ColiseumBattle::MoveBattle21,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle27,
    &ColiseumBattle::MoveBattle28,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle30,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle35,
    &ColiseumBattle::MoveBattle36,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle40,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle42,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle49,
    &ColiseumBattle::MoveBattle00,
    &ColiseumBattle::MoveBattle51
};

inline void ColiseumBattle::AppearEm(u8 no) {
    cEmWrap em(no);
    g_EmSet.setEm(no);
    em.StartAction();
    m_EmTotal++;
}

ColiseumBattle::ColiseumBattle() : m_Flag(0), m_DeadFlag(0) {
}

void ColiseumBattle::Initialize() {
    char path[64];
    void *pFile;
    m_Entry = g_ColiseumEntry[CoreSave.GetFightingRingEmListNo()];
    m_BattleStep = 0;
    bitOff(g_CasinoWork.m_Flag, CasinoWork::BIT_LEVEL);
    bitOff(g_CasinoWork.m_Flag, CasinoWork::BIT_LAST_BATTLE);
    for (int i = 0; i < OBJ_NUM; i++) {
        m_pObj[i] = 0;
    }
    g_EmManage.m_IsNoAttack = 1;
    IDManager->getLocalFileName(path, "idcolosseum", -1);
    Dvd.CheckWait(Dvd.ReadAlloc(path, &pFile, RoomHeap, DVD_ID_NONE, 0, 0, 0));
    IDSys->pManager->setIDData(ID_DATA_COLISEUM, (u32 *)pFile);
    m_Id.Initialize();
    m_Id.InitDisp(m_Entry.m_Time != 0);
    m_Id.SetEmNum(m_Entry.m_EmNum, 1);
    if (m_Entry.m_Time) {
        m_Id.SetTime(1, m_Entry.m_Time / 60, m_Entry.m_Time % 60, 0, 1);
    }
    m_State = STATE_BATTLE;
    m_Step = 0;
    m_SubStep = 0;
    m_EmTotal = GetEmNum();
    m_DeadNum = 0;
    InitPlayer();
    if (m_Entry.m_Time) {
        InitTime();
    }
    PlCtrlOff(true);
    SetBgmTbl(Sys.m_RoomNo, (eBgmReqNo)m_Entry.m_BgmNo, BGM_STATE_1);
}

void ColiseumBattle::Release() {
    m_Id.Release();
    IDSys->pManager->releaseIDData(ID_DATA_COLISEUM);
}

void ColiseumBattle::Main() {
    (this->*MainTbl[m_State])();
    if (bitTest(m_Flag, NO_CTRL_OFF)) {
        Game.m_NoSubScrTime = 15;
    }
}

void ColiseumBattle::MoveBattle() {
    switch (m_Step) {
    case BATTLE_INIT:
        getCockpit()->m_PlBar.initData();
        m_EmNo = 0;
        g_CollScr.SetLayerCollEnable(1, false);
        g_CollScr.SetLayerCollEnable(2, false);
        g_CollScr.SetLayerCollEnable(3, false);
        g_CollScr.SetLayerCollEnable(COLL_LAYER_STAND, false);
        displayScrollLayer(LAYER_STAND, false);
        g_CollScr.SetLayerCollEnable(COLL_LAYER_BOX, false);
        g_CollScr.SetLayerCollEnable(COLL_LAYER_DRUM, false);
        (this->*InitTbl[m_Entry.m_No])();
        switch (m_Entry.m_No) {
        case 22:
            SetObj(OBJ_ID_OM7B, cVec(0.0f, 0.0f, 0.0f), 0.0f);
            break;
        case 18:
        case 43:
            g_CollScr.SetLayerCollEnable(COLL_LAYER_STAND, true);
            displayScrollLayer(LAYER_STAND, true);
            break;
        }
        if (bitTest(m_Flag, NO_FENCE)) {
            InitFence();
        }
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
        m_Step++;
        break;
    case BATTLE_FADE:
        if (Fade.isEnd()) {
            Fade.kill();
            m_Wait = 30;
            m_Step++;
        }
        break;
    case BATTLE_READY:
        if (isWaitEnd()) {
            m_Id.StartReady();
            m_Wait = 60;
            m_Step++;
        }
        break;
    case BATTLE_READY_WAIT:
        if (isWaitEnd()) {
            PlCtrlOff(false);
            m_Step++;
        }
        break;
    case BATTLE_FIGHT: {
        m_DeadNum = m_EmTotal - GetEmNum();
        if (flagTest(Sys.m_Flag5e4, cSys::FLAG5E4_SOFT_EVENT)) {
            m_Id.SetEmNum(m_Entry.m_EmNum - m_DeadNum, 0);
        } else {
            m_Id.SetEmNum(m_Entry.m_EmNum - m_DeadNum, 1);
        }
        (this->*MoveTbl[m_Entry.m_No])();
        cPlBase *pPl = Getplayer();
        s16 hp = 0;
        if (pPl) {
            hp = pPl->m_Hp;
        }
        if (hp) {
            if (m_Entry.m_Time) {
                if (m_Time != 0.0f) {
                    if (m_DeadNum >= m_Entry.m_EmNum) {
                        PlCtrlOff(true);
                        m_Wait = 60;
                        m_Step++;
                    } else {
                        MoveTime(1);
                    }
                } else {
                    PlCtrlOff(true);
                    g_EmManage.m_IsNoAttack = 1;
                    pPl->m_MutekiTime = 1800.0f;
                    m_Step += 2;
                }
            } else {
                if (m_DeadNum >= m_Entry.m_EmNum) {
                    PlCtrlOff(true);
                    pPl->m_MutekiTime = 1800.0f;
                    m_Wait = 60;
                    m_Step++;
                }
            }
        }
        break;
    }
    case BATTLE_WIN:
        if (isWaitEnd()) {
            m_State = STATE_CLEAR;
            m_Step = 0;
            m_Flag |= FLAG_CTRL_OFF;
            m_SubStep = 0;
        }
        break;
    case BATTLE_LOSE:
        m_State = STATE_TIME_OVER;
        m_Step = 0;
        m_Flag |= FLAG_CTRL_OFF;
        m_SubStep = 0;
        break;
    }
    if (bitTest(m_Flag, NO_FENCE)) {
        MoveFence();
    }
    MoveCommon();
    m_Id.Move();
    m_Id.Trans();
}

void ColiseumBattle::MoveClear() {
    switch (m_Step) {
    case CLEAR_INIT:
        Snd.SeCall(SE_BLK_CORE, SE_NO_WIN, CamWork()->m_Pos, 0, 0);
        m_Id.SetClear(1);
        m_Wait = 60;
        m_Step++;
        break;
    case CLEAR_PRIZE:
        if (isWaitEnd()) {
            if (CoreSave.CkFightingRingClearFlag(m_Entry.m_No) == 0) {
                CoreSave.SetFightingRingClearFlag(m_Entry.m_No, true);
                if (!(CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM_LAST)) {
                    int isAll = 1;
                    for (int i = 1; i < ColiseumEmSelect::ENTRY_NUM; i++) {
                        if (CoreSave.CkFightingRingClearFlag(i) == 0) {
                            isAll = 0;
                            break;
                        }
                    }
                    if (isAll) {
                        CoreSave.m_pSave->m_Flag |= CORE_SAVE::FLAG_COLISEUM_LAST;
                    }
                } else if (CoreSave.CkFightingRingClearFlag(ColiseumEmSelect::ENTRY_NUM)) {
                    if (!(CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM_ALL)) {
                        m_Flag |= FLAG_ALL_CLEAR;
                    }
                    CoreSave.m_pSave->m_Flag |= CORE_SAVE::FLAG_COLISEUM_ALL;
                    bitOn(&Sys.m_Flag584, cSys::FLAG584_BONUS_MOVIE);
                }
                CoreSave.addGold(m_Entry.m_Prize, false);
            }
            m_Wait = 60;
            m_Step++;
        }
        break;
    case CLEAR_BONUS_CHECK:
        if (isWaitEnd()) {
            int isBonus = 0;
            if (CoreSave.getClearNum() == 0 && !(CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM_BONUS)) {
                isBonus = 1;
                for (int i = 1; i < 41; i++) {
                    if (CoreSave.CkFightingRingClearFlag(i) == 0) {
                        isBonus = 0;
                        break;
                    }
                }
            }
            if (isBonus) {
                m_Bonus = BONUS_GOLD;
                CoreSave.m_pSave->m_Flag |= CORE_SAVE::FLAG_COLISEUM_BONUS;
                m_Id.SetClear(0);
                m_Wait = 30;
                m_Step++;
            } else {
                m_Wait = 30;
                m_Step = CLEAR_MESS_CHECK;
            }
        }
        break;
    case CLEAR_BONUS:
        if (isWaitEnd()) {
            m_Id.SetBonus(1, m_Bonus);
            m_Wait = 30;
            m_Step++;
        }
        break;
    case CLEAR_BONUS_WAIT:
        if (isWaitEnd()) {
            m_BonusCount = m_Bonus / BONUS_STEP;
            m_Step++;
        }
        break;
    case CLEAR_BONUS_COUNT:
        if (m_BonusCount == 0 || (Sys.m_Key.m_Push & (KEY_ACT_0 | KEY_ACT_1 | KEY_ACT_2 | KEY_ACT_3))) {
            CoreSave.setGold(CoreSave.getGold() + m_BonusCount * BONUS_STEP);
            m_BonusCount = 0;
            m_Wait = 30;
            m_Step++;
        } else {
            Snd.SeCall(SE_BLK_CORE, SE_NO_COUNT, -1, -1, 0, 0);
            CoreSave.setGold(CoreSave.getGold() + BONUS_STEP);
            m_BonusCount--;
        }
        m_Id.SetBonus(1, m_BonusCount * BONUS_STEP);
        break;
    case CLEAR_MESS_CHECK:
        if (isWaitEnd()) {
            m_Id.SetBonus(0, 0);
            if (bitTest(m_Flag, NO_ALL_CLEAR)) {
                m_Id.SetClear(0);
                m_Wait = 30;
                m_Step++;
            } else {
                m_Wait = 30;
                m_Step = CLEAR_FADE;
            }
        }
        break;
    case CLEAR_MESS:
        if (isWaitEnd()) {
            m_Id.SetMess(ColiseumBattleId::MESS_IN);
            m_Wait = 90;
            m_Step++;
        }
        break;
    case CLEAR_MESS_WAIT:
        if (isWaitEnd()) {
            m_Id.SetMess(ColiseumBattleId::MESS_OFF);
            m_Wait = 30;
            m_Step++;
        }
        break;
    case CLEAR_FADE:
        if (isWaitEnd()) {
            m_Id.SetBonus(0, 0);
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
            m_Step++;
        }
        break;
    case CLEAR_ROOM_JUMP:
        if (Fade.isEnd()) {
            Sce()->beginRoomJump(Sce()->m_BackRoomNo, cVec(Sce()->m_BackPos), Sce()->m_BackAngY, 0, 0x80000000, 1);
        }
        break;
    }
    MoveCommon();
    m_Id.Move();
    m_Id.Trans();
}

void ColiseumBattle::MoveState2() {
}

void ColiseumBattle::MoveTimeOver() {
    switch (m_Step) {
    case TIME_OVER_INIT:
        m_Id.StartTimeOver();
        m_Wait = 60;
        m_Step++;
        break;
    case TIME_OVER_GAME_OVER:
        if (isWaitEnd()) {
            bitOn(Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            m_Step++;
        }
        break;
    case TIME_OVER_WAIT:
        break;
    }
    MoveCommon();
    m_Id.Move();
    m_Id.Trans();
}

void ColiseumBattle::MoveEnd() {
    switch (m_Step) {
    case END_INIT:
        if (Fade.isEnd()) {
            Release();
            StartFade(FADE_IN);
            m_Step++;
        }
        break;
    case END_FADE:
        if (Fade.isEnd()) {
            m_Flag |= FLAG_END;
            EndFade();
            m_Step++;
        }
        break;
    case END_WAIT:
        break;
    }
}

int ColiseumBattle::GetEmNum() {
    int num = 0;
    for (EM_NODE *pNode = g_EmManage.m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm == 0) {
            continue;
        }
        if (!isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
            continue;
        }
        if (isIdInRange(pEm->m_Id, OBJ_ID_EMA0, OBJ_ID_OM)) {
            continue;
        }
        if (pEm->checkDeadFlag() == true) {
            continue;
        }
        if (pEm->m_Hp > 0) {
            num++;
        }
    }
    return num;
}

void ColiseumBattle::StartEm() {
    for (EM_NODE *pNode = g_EmManage.m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm == 0) {
            continue;
        }
        if (!isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
            continue;
        }
        if (isIdInRange(pEm->m_Id, OBJ_ID_EMA0, OBJ_ID_OM)) {
            continue;
        }
        if (pEm->checkDeadFlag() == true) {
            continue;
        }
        pEm->StartAction();
    }
    g_EmManage.m_IsNoAttack = 0;
}

void ColiseumBattle::InitPlayer() {
    cPlBase *pPl = Getplayer();
    if (pPl) {
        if (m_Entry.m_VitalItem != -1) {
            CoreSave.setVitalItem(m_Entry.m_VitalItem);
            int hpMax = m_Entry.m_VitalItem * 20 + 100;
            pPl->m_HpMax = hpMax;
            int hp = m_Entry.m_Vital;
            if (hp >= pPl->m_HpMax) {
                pPl->m_Hp = hpMax;
            } else {
                pPl->m_Hp = hp;
            }
        } else {
            int hp = (int)(pPl->m_HpMax * (m_Entry.m_Vital / 100.0f));
            if (hp >= pPl->m_HpMax) {
                pPl->m_Hp = pPl->m_HpMax;
            } else {
                pPl->m_Hp = hp;
            }
        }
        if (m_Entry.m_TensionItem != -1) {
            CoreSave.setTensionItem(m_Entry.m_TensionItem);
            f32 gageMax = m_Entry.m_TensionItem * 30 + 120;
            g_HeatSys.SetHeatGageMax(gageMax);
            g_HeatSys.SetHeatGage(gageMax * (m_Entry.m_HeatGage / 100.0f));
        } else {
            f32 rate = m_Entry.m_HeatGage / 100.0f;
            g_HeatSys.SetHeatGage(g_HeatSys.m_HeatGageMax * rate);
        }
    }
    if (m_Entry.m_ReelItem != -1) {
        CoreSave.setReelItem(m_Entry.m_ReelItem);
    }
    CoreSave.clearGodItem();
    for (int i = 0; i < m_Entry.m_ReelNum; i++) {
        CoreSave.addGodItem(1);
    }
    CoreSave.setGameLevel(m_Entry.m_Type);
    getCockpit()->m_PlBar.initData();
}

void ColiseumBattle::StartFade(u8 type) {
    if (bitTest(m_Flag, NO_FADE)) {
        Fade.kill();
        bitOff(m_Flag, NO_FADE);
    }
    switch (type) {
    case FADE_IN:
    default:
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
        m_Flag |= FLAG_FADE;
        break;
    case FADE_OUT:
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
        m_Flag |= FLAG_FADE;
        break;
    }
}

void ColiseumBattle::EndFade() {
    if (bitTest(m_Flag, NO_FADE)) {
        Fade.kill();
        bitOff(m_Flag, NO_FADE);
    }
}

void ColiseumBattle::InitTime() {
    m_Time = m_Entry.m_Time * 30;
}

void ColiseumBattle::MoveTime(int isDisp) {
    m_Time -= g_EmManage.GetSpeedRate();
    if (m_Time < 0.0f) {
        m_Time = 0.0f;
    }
    f32 t = m_Time;
    int min = (int)(t / 1800.0f);
    t -= min * 1800;
    int sec = (int)(t / 30.0f);
    t -= sec * 30;
    m_Id.SetTime(isDisp, min, sec, (int)(t / 30.0f * 100.0f), 1);
}

void ColiseumBattle::PlCtrlOff(bool off) {
    if (off) {
        KeyStop();
        m_Flag |= FLAG_CTRL_OFF;
    } else {
        bitOff(Sys.m_StopFlag[0], cSys::STOP_KEY);
        bitOff(m_Flag, NO_CTRL_OFF);
    }
}

void ColiseumBattle::SetFenceHit(const cVec &pos, const cVec &dir) {
    if (m_FenceDmgNum < FENCE_NUM) {
        if (m_pFenceDmg[m_FenceDmgNum]) {
            SetEffectPos(eEffDataType_Core, eEffId_57, 0, pos, 1.0f, -1);
            cVec se = pos;
            Snd.SeCall(SE_BLK_ROOM, SE_NO_FENCE_1, se, 0, 0);
            Snd.SeCall(SE_BLK_ROOM, SE_NO_FENCE_2, se, 0, 0);
            m_pFenceDmg[m_FenceDmgNum]->SetDamageCollOffset(pos);
            m_pFenceDmg[m_FenceDmgNum]->SetDmgGiveHitVec(dir);
            m_pFenceDmg[m_FenceDmgNum]->SetDamageCollFlashActive(true, 1);
        }
        m_FenceDmgNum++;
    }
}

void ColiseumBattle::InitFence() {
    for (u32 i = 0; i < FENCE_NUM; i++) {
        m_pFenceDmg[i] = g_DmgManage.CreateDamageGive(DMG_KIND_ALL, 0);
        if (m_pFenceDmg[i]) {
            m_pFenceDmg[i]->AddDamageCollSphere(ZeroMat, cVec(0.0f, 0.0f, 0.0f), 1.0f);
            m_pFenceDmg[i]->m_DamageNo = DAMAGE_NO_BOMB3;
            m_pFenceDmg[i]->m_Damage = 100;
            m_pFenceDmg[i]->SetDamageCollActive(false);
            bitOn(m_pFenceDmg[i]->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
        }
    }
}

void ColiseumBattle::CheckFence(cGameObj *pObj, f32 range) {
    cVec center(0.0f, 0.0f, 0.0f);
    cVec pos = *pObj->getPos();
    pos.y += 1.0f;
    center.y += 1.0f;
    cVec dir = pos - center;
    dir = dir.normalize();
    dir *= 15.0f;
    cVec to = center + dir;
    cVec hit;
    if (ChkLine(center, to, &hit, 0, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_FLY | AK_HIT_INFO::FLAG_CLIMB, 0, 0, 0, 0, 0, 0, true)) {
        cVec dist = hit - pos;
        dist.y = 0.0f;
        f32 length = capVu0LengthSq(dist);
        f32 hitRange = range + 0.1f;
        if (length <= hitRange * hitRange) {
            cVec hitDir = center - pos;
            if (!(pObj->m_MutekiTime > 0.0f)) {
                SetFenceHit(hit, hitDir);
            }
        }
    }
}

void ColiseumBattle::CheckFence(cGameObj *pObj) {
    if (pObj && pObj->m_Hp > 0) {
        if (strcmp("cEm00", pObj->m_pClassName) == 0) {
            CheckFence(pObj, ((cEm00 *)pObj)->m_WallRadius + 0.1f);
        } else {
            CheckFence(pObj, 0.5f);
        }
    }
}

void ColiseumBattle::MoveFence() {
    m_FenceDmgNum = 0;
    if (g_HeatSys.m_HeatMode == 0) {
        CheckFence(Getplayer());
    }
    for (EM_NODE *pNode = g_EmManage.m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
            CheckFence(pEm);
        }
    }
}

void ColiseumBattle::MoveCommon() {
}

cObj *ColiseumBattle::SetObj(int id, const cVec &pos, f32 angY) {
    cObj *pObj = CreateObj((eObjId)id, OBJ_ID_NONE);
    if (pObj) {
        pObj->Initialize();
        *pObj->m_pPos = pos;
        pObj->m_Rot.y = angY;
    }
    return pObj;
}

void ColiseumBattle::InitBattle03() {
}

void ColiseumBattle::MoveBattle03() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleTimer = 300;
        m_BattleStep++;
        break;
    case 1:
        if (GetEmNum() == 0 || m_BattleTimer == 0) {
            AppearEm(2);
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    }
}

void ColiseumBattle::InitBattle04() {
}

void ColiseumBattle::MoveBattle04() {
    switch (m_BattleStep) {
    case 0: {
        g_EmManage.m_IsNoAttack = 0;
        cEmWrap em0(0);
        em0.StartAction();
        cEmWrap em1(1);
        em1.StartAction();
        m_BattleStep++;
        break;
    }
    case 1:
        if (m_DeadNum >= 2) {
            cEmWrap em2(2);
            em2.StartAction();
            cEmWrap em3(3);
            em3.StartAction();
            cEmWrap em4(4);
            em4.StartAction();
            m_BattleStep++;
        }
        break;
    }
}

void ColiseumBattle::InitBattle05() {
    for (int i = 0; i < 20; i++) {
        SetObj(OBJ_ID_OM80, cVec(frand(-10.0f, 10.0f), 0.0f, frand(-10.0f, 10.0f)), frand(-3.14f, 3.14f));
    }
}

void ColiseumBattle::MoveBattle05() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleStep++;
        break;
    }
}

void ColiseumBattle::InitBattle07() {
}

void ColiseumBattle::MoveBattle07() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleTimer = 600;
        m_BattleStep++;
        break;
    case 1:
        if (m_DeadNum >= 2 || m_BattleTimer == 0) {
            AppearEm(0);
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    }
}

void ColiseumBattle::InitBattle08() {
}

void ColiseumBattle::MoveBattle08() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleStep++;
        break;
    }
}

void ColiseumBattle::InitBattle09() {
    m_pObj[0] = SetObj(OBJ_ID_OMED, cVec(0.0f, 0.0f, 5.0f), 0.0f);
    m_pObj[1] = SetObj(OBJ_ID_OMED, cVec(0.0f, 0.0f, 0.0f), 0.0f);
    m_pObj[2] = SetObj(OBJ_ID_OMED, cVec(0.0f, 0.0f, -5.0f), 0.0f);
}

void ColiseumBattle::MoveBattle09() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleStep++;
        break;
    case 1:
        if (m_pObj[0] && ((cOmItem *)m_pObj[0])->isTaken()) {
            m_pObj[0] = 0;
        }
        if (m_pObj[1] && ((cOmItem *)m_pObj[1])->isTaken()) {
            m_pObj[1] = 0;
        }
        if (m_pObj[2] && ((cOmItem *)m_pObj[2])->isTaken()) {
            m_pObj[2] = 0;
        }
        break;
    }
}

void ColiseumBattle::InitBattle10() {
}

void ColiseumBattle::MoveBattle10() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleTimer = 240;
        m_BattleStep++;
        break;
    case 1:
        if (m_BattleTimer == 0) {
            g_EmManage.m_IsNoAttack = 0;
            AppearEm(1);
            m_BattleTimer = 240;
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    case 2:
        if (m_BattleTimer == 0) {
            g_EmManage.m_IsNoAttack = 0;
            AppearEm(2);
            m_BattleTimer = 240;
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    case 3:
        if (m_BattleTimer == 0) {
            g_EmManage.m_IsNoAttack = 0;
            AppearEm(3);
            m_BattleTimer = 240;
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    case 4:
        if (m_BattleTimer == 0) {
            g_EmManage.m_IsNoAttack = 0;
            AppearEm(4);
            m_BattleTimer = 240;
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    case 5:
        if (m_BattleTimer == 0) {
            g_EmManage.m_IsNoAttack = 0;
            AppearEm(5);
            m_BattleTimer = 240;
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    case 6:
        if (m_BattleTimer == 0) {
            g_EmManage.m_IsNoAttack = 0;
            AppearEm(6);
            m_BattleTimer = 240;
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    case 7:
        if (m_BattleTimer == 0) {
            g_EmManage.m_IsNoAttack = 0;
            AppearEm(7);
            m_BattleTimer = 240;
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    }
}

void ColiseumBattle::InitBattle12() {
    m_pObj[0] = SetObj(OBJ_ID_OMEC, cVec(2.9f, 0.0f, 5.4f), 0.0f);
    m_pObj[1] = SetObj(OBJ_ID_OMEC, cVec(3.0f, 0.0f, -4.55f), 0.0f);
    m_pObj[2] = SetObj(OBJ_ID_OMEC, cVec(-5.4f, 0.0f, -1.0f), 0.0f);
}

void ColiseumBattle::MoveBattle12() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleStep++;
        break;
    case 1:
        if (m_pObj[0] && ((cOmItem *)m_pObj[0])->isTaken()) {
            AppearEm(0);
            m_pObj[0] = 0;
        }
        if (m_pObj[1] && ((cOmItem *)m_pObj[1])->isTaken()) {
            AppearEm(1);
            m_pObj[1] = 0;
        }
        if (m_pObj[2] && ((cOmItem *)m_pObj[2])->isTaken()) {
            AppearEm(2);
            m_pObj[2] = 0;
        }
        break;
    }
}

void ColiseumBattle::InitBattle14() {
}

void ColiseumBattle::MoveBattle14() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleTimer = 0;
        m_BattleStep++;
        break;
    case 1:
        if (m_BattleTimer >= 600 || GetEmNum() == 0) {
            AppearEm(1);
            m_BattleTimer = 0;
            m_BattleStep++;
        } else {
            m_BattleTimer++;
        }
        break;
    case 2:
        if (m_BattleTimer >= 600 || GetEmNum() == 0) {
            AppearEm(2);
            m_BattleTimer = 0;
            m_BattleStep++;
        } else {
            m_BattleTimer++;
        }
        break;
    case 3:
        if (m_BattleTimer >= 600 || GetEmNum() == 0) {
            AppearEm(3);
            m_BattleTimer = 0;
            m_BattleStep++;
        } else {
            m_BattleTimer++;
        }
        break;
    case 4:
        if (m_BattleTimer >= 600 || GetEmNum() == 0) {
            AppearEm(4);
            m_BattleTimer = 0;
            m_BattleStep++;
        } else {
            m_BattleTimer++;
        }
        break;
    case 5:
        if (m_BattleTimer >= 600 || GetEmNum() == 0) {
            AppearEm(5);
            m_BattleTimer = 0;
            m_BattleStep++;
        } else {
            m_BattleTimer++;
        }
        break;
    case 6:
        if (m_BattleTimer >= 600 || GetEmNum() == 0) {
            AppearEm(6);
            m_BattleTimer = 0;
            m_BattleStep++;
        } else {
            m_BattleTimer++;
        }
        break;
    case 7:
        if (m_BattleTimer >= 600 || GetEmNum() == 0) {
            AppearEm(7);
            m_BattleTimer = 0;
            m_BattleStep++;
        } else {
            m_BattleTimer++;
        }
        break;
    }
}

void ColiseumBattle::InitBattle15() {
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap em2(2);
    em0.SetVital((int)(em0.GetVitalMax() * 0.15f));
    em1.SetVital((int)(em1.GetVitalMax() * 0.15f));
    em2.SetVital((int)(em2.GetVitalMax() * 0.15f));
}

void ColiseumBattle::MoveBattle15() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleStep++;
        break;
    }
}

void ColiseumBattle::InitBattle16() {
}

void ColiseumBattle::MoveBattle16() {
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap em2(2);
    switch (m_BattleStep) {
    case 0:
        em0.SetVitalMax((int)(em0.GetVitalMax() * 0.01f));
        em1.SetVitalMax((int)(em1.GetVitalMax() * 0.01f));
        em2.SetVitalMax((int)(em2.GetVitalMax() * 0.01f));
        em0.SetVital(em0.GetVitalMax());
        em1.SetVital(em1.GetVitalMax());
        em2.SetVital(em2.GetVitalMax());
        g_EmManage.GetEm(em0.m_No)->setDevilFlag();
        g_EmManage.GetEm(em1.m_No)->setDevilFlag();
        g_EmManage.GetEm(em2.m_No)->setDevilFlag();
        StartEm();
        m_DeadFlag = 0;
        m_BattleStep++;
        break;
    case 1:
        if (!bitTest(m_DeadFlag, 0) && em0.isDead()) {
            m_EmTotal++;
            m_DeadFlag |= 1;
        }
        if (!bitTest(m_DeadFlag, 1) && em1.isDead()) {
            m_EmTotal++;
            m_DeadFlag |= 2;
        }
        if (!bitTest(m_DeadFlag, 2) && em2.isDead()) {
            m_EmTotal++;
            m_DeadFlag |= 4;
        }
        break;
    }
}

void ColiseumBattle::InitBattle17() {
    int id[5] = { OBJ_ID_OM61, OBJ_ID_OM62, OBJ_ID_OM63, OBJ_ID_OM68, OBJ_ID_OM80 };
    for (int i = 0; i < 10; i++) {
        SetObj(id[(int)frand(0.0f, 5.0f)], cVec(frand(-10.0f, 10.0f), 0.0f, frand(-10.0f, 10.0f)), frand(-3.14f, 3.14f));
    }
}

void ColiseumBattle::MoveBattle17() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleStep++;
        break;
    case 1:
        if (m_EmTotal < m_Entry.m_EmNum) {
            if (GetEmNum() < 5) {
                m_EmNo++;
                if (m_EmNo >= 12) {
                    m_EmNo = 0;
                }
                g_RoomSave.clearEmDeadFlag(m_EmNo);
                cEmWrap em(m_EmNo);
                g_EmSet.setEm(em.m_No);
                em.SetVitalMax(25);
                em.SetVital(25);
                em.StartAction();
                m_EmTotal++;
            }
        } else {
            m_BattleStep = 2;
        }
        break;
    }
}

void ColiseumBattle::InitBattle20() {
}

void ColiseumBattle::MoveBattle20() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleTimer = 0;
        m_BattleStep++;
        break;
    case 1:
        if (m_BattleTimer >= 600 || GetEmNum() == 0) {
            AppearEm(1);
            m_BattleTimer = 0;
            m_BattleStep++;
        } else {
            m_BattleTimer++;
        }
        break;
    case 2:
        if (m_BattleTimer >= 600 || GetEmNum() == 0) {
            AppearEm(2);
            m_BattleTimer = 0;
            m_BattleStep++;
        } else {
            m_BattleTimer++;
        }
        break;
    }
}

void ColiseumBattle::InitBattle21() {
    for (int i = 0; i < 5; i++) {
        f32 ang = Adjust_theta(i * 72.0f * (PI / 180.0f));
        SetObj(OBJ_ID_OMED, cVec(capVu0Sin(ang) * 8.0f, 0.0f, capVu0Cos(ang) * 8.0f), 0.0f);
    }
}

void ColiseumBattle::MoveBattle21() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleStep++;
        break;
    }
}

void ColiseumBattle::InitBattle27() {
    for (int i = 0; i < 6; i++) {
        f32 ang = Adjust_theta(i * 60.0f * (PI / 180.0f));
        m_pObj[i] = SetObj(OBJ_ID_OMEC, cVec(capVu0Sin(ang) * 8.0f, 0.0f, capVu0Cos(ang) * 8.0f), 0.0f);
    }
}

void ColiseumBattle::MoveBattle27() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleStep++;
        break;
    case 1:
        if (m_pObj[0] && ((cOmItem *)m_pObj[0])->isTaken()) {
            AppearEm(2);
            m_pObj[0] = 0;
        }
        if (m_pObj[1] && ((cOmItem *)m_pObj[1])->isTaken()) {
            AppearEm(3);
            m_pObj[1] = 0;
        }
        if (m_pObj[2] && ((cOmItem *)m_pObj[2])->isTaken()) {
            AppearEm(4);
            m_pObj[2] = 0;
        }
        if (m_pObj[3] && ((cOmItem *)m_pObj[3])->isTaken()) {
            AppearEm(5);
            m_pObj[3] = 0;
        }
        if (m_pObj[4] && ((cOmItem *)m_pObj[4])->isTaken()) {
            AppearEm(6);
            m_pObj[4] = 0;
        }
        if (m_pObj[5] && ((cOmItem *)m_pObj[5])->isTaken()) {
            AppearEm(7);
            m_pObj[5] = 0;
        }
        break;
    }
}

void ColiseumBattle::InitBattle28() {
}

void ColiseumBattle::MoveBattle28() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleTimer = 0;
        m_BattleStep++;
        break;
    case 1:
        if (m_BattleTimer >= 750 || GetEmNum() == 0) {
            AppearEm(1);
            m_BattleTimer = 0;
            m_BattleStep++;
        } else {
            m_BattleTimer++;
        }
        break;
    case 2:
        if (m_BattleTimer >= 750 || GetEmNum() == 0) {
            AppearEm(2);
            m_BattleStep++;
        } else {
            m_BattleTimer++;
        }
        break;
    }
}

void ColiseumBattle::InitBattle30() {
}

void ColiseumBattle::MoveBattle30() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleTimer = 1800;
        m_BattleStep++;
        break;
    case 1:
        if (m_DeadNum >= 2 || m_BattleTimer == 0) {
            AppearEm(1);
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    }
}

void ColiseumBattle::InitBattle35() {
    for (int i = 0; i < 5; i++) {
        f32 ang = Adjust_theta(i * 72.0f * (PI / 180.0f));
        SetObj(OBJ_ID_OMED, cVec(capVu0Sin(ang) * 8.0f, 0.0f, capVu0Cos(ang) * 8.0f), 0.0f);
    }
}

void ColiseumBattle::MoveBattle35() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleStep++;
        break;
    case 1:
        if (m_pObj[0] && ((cOmItem *)m_pObj[0])->isTaken()) {
            m_pObj[0] = 0;
        }
        if (m_pObj[1] && ((cOmItem *)m_pObj[1])->isTaken()) {
            m_pObj[1] = 0;
        }
        if (m_pObj[2] && ((cOmItem *)m_pObj[2])->isTaken()) {
            m_pObj[2] = 0;
        }
        if (m_pObj[3] && ((cOmItem *)m_pObj[3])->isTaken()) {
            m_pObj[3] = 0;
        }
        if (m_pObj[4] && ((cOmItem *)m_pObj[4])->isTaken()) {
            m_pObj[4] = 0;
        }
        break;
    }
}

void ColiseumBattle::InitBattle36() {
}

void ColiseumBattle::MoveBattle36() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleTimer = 360;
        m_BattleStep++;
        break;
    case 1:
        if (m_BattleTimer == 0 || GetEmNum() == 0) {
            AppearEm(1);
            m_BattleTimer = 360;
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    case 2:
        if (m_BattleTimer == 0 || GetEmNum() == 0) {
            AppearEm(2);
            m_BattleTimer = 360;
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    case 3:
        if (m_BattleTimer == 0 || GetEmNum() == 0) {
            AppearEm(3);
            m_BattleTimer = 360;
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    case 4:
        if (m_BattleTimer == 0 || GetEmNum() == 0) {
            AppearEm(4);
            m_BattleTimer = 360;
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    case 5:
        if (m_BattleTimer == 0 || GetEmNum() == 0) {
            AppearEm(5);
            m_BattleTimer = 360;
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    case 6:
        if (m_BattleTimer == 0 || GetEmNum() == 0) {
            AppearEm(6);
            m_BattleTimer = 360;
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    case 7:
        if (m_BattleTimer == 0 || GetEmNum() == 0) {
            AppearEm(7);
            m_BattleTimer = 360;
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    }
}

void ColiseumBattle::InitBattle40() {
}

void ColiseumBattle::MoveBattle40() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        g_CasinoWork.m_Flag |= 1 << CasinoWork::BIT_LEVEL | 1 << CasinoWork::BIT_LAST_BATTLE;
        m_BattleTimer = 45;
        m_BattleStep++;
        break;
    case 1:
        if (m_DeadNum < m_Entry.m_EmNum && GetEmNum() == 0) {
            if (m_BattleTimer == 0) {
                m_BattleTimer = 45;
                m_EmNo++;
                if (m_EmNo >= 4) {
                    m_EmNo = 0;
                }
                switch (m_EmNo) {
                case 0: {
                    g_RoomSave.clearEmDeadFlag(10);
                    g_RoomSave.clearEmDeadFlag(11);
                    g_RoomSave.clearEmDeadFlag(12);
                    cEmWrap em0(10);
                    g_EmSet.setEm(10);
                    em0.StartAction();
                    m_EmTotal++;
                    cEmWrap em1(11);
                    g_EmSet.setEm(11);
                    em1.StartAction();
                    m_EmTotal++;
                    cEmWrap em2(12);
                    g_EmSet.setEm(12);
                    em2.StartAction();
                    m_EmTotal++;
                    break;
                }
                case 1: {
                    g_RoomSave.clearEmDeadFlag(3);
                    g_RoomSave.clearEmDeadFlag(4);
                    g_RoomSave.clearEmDeadFlag(5);
                    cEmWrap em0(3);
                    g_EmSet.setEm(3);
                    em0.StartAction();
                    m_EmTotal++;
                    cEmWrap em1(4);
                    g_EmSet.setEm(4);
                    em1.StartAction();
                    m_EmTotal++;
                    cEmWrap em2(5);
                    g_EmSet.setEm(5);
                    em2.StartAction();
                    m_EmTotal++;
                    break;
                }
                case 2: {
                    g_RoomSave.clearEmDeadFlag(6);
                    g_RoomSave.clearEmDeadFlag(7);
                    g_RoomSave.clearEmDeadFlag(8);
                    cEmWrap em0(6);
                    g_EmSet.setEm(6);
                    em0.StartAction();
                    m_EmTotal++;
                    cEmWrap em1(7);
                    g_EmSet.setEm(7);
                    em1.StartAction();
                    m_EmTotal++;
                    cEmWrap em2(8);
                    g_EmSet.setEm(8);
                    em2.StartAction();
                    m_EmTotal++;
                    break;
                }
                case 3: {
                    g_RoomSave.clearEmDeadFlag(9);
                    cEmWrap em0(9);
                    g_EmSet.setEm(9);
                    em0.StartAction();
                    m_EmTotal++;
                    break;
                }
                }
            } else {
                m_BattleTimer--;
            }
        }
        break;
    }
}

void ColiseumBattle::InitBattle42() {
}

void ColiseumBattle::MoveBattle42() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleStep++;
        break;
    case 1:
        if (GetEmNum() == 0) {
            AppearEm(1);
            m_BattleStep++;
        }
        break;
    case 2:
        if (GetEmNum() == 0) {
            AppearEm(2);
            m_BattleStep++;
        }
        break;
    case 3:
        if (GetEmNum() == 0) {
            AppearEm(3);
            m_BattleStep++;
        }
        break;
    }
}

void ColiseumBattle::InitBattle49() {
}

void ColiseumBattle::MoveBattle49() {
    cEmWrap em(0);
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleStep++;
        break;
    case 1: {
        int vitalMax = em.GetVitalMax();
        int vital = em.GetVital();
        if (vital > 0 && vital * 2 <= vitalMax) {
            Sce()->startSoftEvent(SOFT_EVENT_0);
            em.setSuspend(false);
            g_EmManage.GetEm(em.m_No)->setEm65Separate();
            m_BattleTimer = 191;
            m_BattleStep++;
        }
        break;
    }
    case 2:
        if (m_BattleTimer == 0) {
            Sce()->endSoftEvent();
            m_BattleStep++;
        } else {
            m_BattleTimer--;
        }
        break;
    }
}

void ColiseumBattle::InitBattle51() {
}

void ColiseumBattle::MoveBattle51() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleStep++;
        break;
    }
}

void ColiseumBattle::InitBattle00() {
}

void ColiseumBattle::MoveBattle00() {
    switch (m_BattleStep) {
    case 0:
        StartEm();
        m_BattleStep++;
        break;
    case 1:
        m_BattleStep = 2;
        break;
    }
}

ColiseumBattleId::ColiseumBattleId() : m_Flag(0) {
}

void ColiseumBattleId::Initialize() {
    m_ID.initialize(ID_DATA_COLISEUM, (eIdNo)ID_BATTLE);
    m_ID.restartAnim();
    for (int i = 0; i < ID_NUM; i++) {
        m_Parts[i].Initialize(m_ID.getIDWork(i));
    }
    SetDisp(ID_NUM, 0);
    m_MessID.initialize(ID_DATA_COLISEUM, (eIdNo)ID_MESS);
    m_MessID.restartAnim();
    for (int i = 0; i < ID_MESS_NUM; i++) {
        m_Mess[i].Initialize(m_MessID.getIDWork(i));
    }
    m_Mess[ID_MESS_TEXT].SetMessNo(MESS_CHECK_SHOP);
    SetMess(MESS_OFF);
}

void ColiseumBattleId::Release() {
    m_MessID.release();
    m_ID.release();
}

void ColiseumBattleId::Move() {
    MoveReady();
    MoveClear();
    MoveTimeOver();
    for (int i = 0; i < ID_NUM; i++) {
        m_Parts[i].Main();
    }
    m_ID.move();
    for (int i = 0; i < ID_MESS_NUM; i++) {
        m_Mess[i].Main();
    }
    m_MessID.move();
}

void ColiseumBattleId::Trans() {
    m_ID.trans();
    m_MessID.trans();
}

void ColiseumBattleId::SetDisp(int no, int isDisp) {
    if (isDisp) {
        if (no == ID_NUM) {
            for (int i = 0; i < ID_NUM; i++) {
                m_Parts[i].SetDisp(true);
            }
        } else {
            m_Parts[no].SetDisp(true);
        }
    } else {
        if (no == ID_NUM) {
            for (int i = 0; i < ID_NUM; i++) {
                m_Parts[i].SetDisp(false);
            }
        } else {
            m_Parts[no].SetDisp(false);
        }
    }
}

void ColiseumBattleId::InitDisp(int isTime) {
    SetDisp(ID_NUM, 0);
    SetDisp(ID_EM_NUM_BACK, 1);
    SetDisp(ID_EM_NUM, 1);
    if (isTime) {
        SetDisp(ID_TIME_MIN, 1);
        SetDisp(ID_TIME_SEC, 1);
        SetDisp(ID_TIME_DEC, 1);
        SetDisp(ID_TIME_BACK, 1);
    }
}

void ColiseumBattleId::SetEmNum(int num, int isDisp) {
    m_Parts[ID_EM_NUM].SetNumber(num);
    SetDisp(ID_EM_NUM, isDisp);
    SetDisp(ID_EM_NUM_BACK, isDisp);
}

void ColiseumBattleId::SetTime(int isDisp, int min, int sec, int dec, int isWarn) {
    m_Parts[ID_TIME_MIN].SetNumber(min);
    m_Parts[ID_TIME_SEC].SetNumber(sec);
    m_Parts[ID_TIME_DEC].SetNumber(dec);
    SetDisp(ID_TIME_MIN, isDisp);
    SetDisp(ID_TIME_SEC, isDisp);
    SetDisp(ID_TIME_DEC, isDisp);
    SetDisp(ID_TIME_BACK, isDisp);
    if (isWarn && min == 0 && sec < 10) {
        COL color;
        color.r = 0x8A;
        color.g = 0x26;
        color.b = 0x41;
        color.a = 0x80;
        m_Parts[ID_TIME_MIN].SetColorAnimNormal(color, 1);
        m_Parts[ID_TIME_SEC].SetColorAnimNormal(color, 1);
        m_Parts[ID_TIME_DEC].SetColorAnimNormal(color, 1);
        m_Parts[ID_TIME_BACK].SetColorAnimNormal(color, 1);
    }
}

void ColiseumBattleId::StartReady() {
    SetDisp(ID_READY, 0);
    SetDisp(ID_READY_LIGHT, 0);
    SetDisp(11, 0);
    SetDisp(12, 0);
    m_ReadyStep = 0;
    m_ReadyTimer = 0;
    m_Flag |= FLAG_READY;
}

void ColiseumBattleId::MoveReady() {
    if (bitTest(m_Flag, NO_READY)) {
        switch (m_ReadyStep) {
        case 0: {
            m_ReadyTimer = 15;
            COL from;
            COL to;
            from.r = 0x80;
            from.g = 0x80;
            from.b = 0x80;
            from.a = 0x00;
            to.r = 0x80;
            to.g = 0x80;
            to.b = 0x80;
            to.a = 0x80;
            m_Parts[ID_READY].SetColorAnimNormal(from, to, m_ReadyTimer);
            SetDisp(ID_READY, 1);
            from.r = 0x80;
            from.g = 0x80;
            from.b = 0x80;
            from.a = 0x00;
            to.r = 0xD0;
            to.g = 0xD0;
            to.b = 0xD0;
            to.a = 0x80;
            m_Parts[ID_READY_LIGHT].SetColorAnimNormal(from, to, m_ReadyTimer);
            SetDisp(ID_READY_LIGHT, 1);
            m_ReadyStep++;
            break;
        }
        case 1:
            if (m_ReadyTimer == 0) {
                m_ReadyTimer = 30;
                COL from;
                COL to;
                from.r = 0xD0;
                from.g = 0xD0;
                from.b = 0xD0;
                from.a = 0x80;
                to.r = 0x50;
                to.g = 0x50;
                to.b = 0x50;
                to.a = 0x80;
                m_Parts[ID_READY_LIGHT].SetColorAnimSin(from, to, 6);
                m_ReadyStep++;
            } else {
                m_ReadyTimer--;
            }
            break;
        case 2:
            if (m_ReadyTimer == 0) {
                COL color;
                color.r = 0xFF;
                color.g = 0xFF;
                color.b = 0xFF;
                color.a = 0;
                m_Parts[ID_READY].SetColorAnimNormal(color, 10);
                m_Parts[ID_READY_LIGHT].ResetColorAnim();
                m_Parts[ID_READY_LIGHT].SetColorAnimNormal(color, 10);
                m_Parts[ID_READY].SetScaleAnimNormal(1.0f, 2.5f, 10);
                m_Parts[ID_READY_LIGHT].SetScaleAnimNormal(1.0f, 2.0f, 10);
                Snd.SeCall(SE_BLK_ROOM, SE_NO_READY, CamWork()->m_Pos, 0, 0);
                m_ReadyTimer = 10;
                m_ReadyStep++;
            } else {
                m_ReadyTimer--;
            }
            break;
        case 3:
            if (m_ReadyTimer == 0) {
                SetDisp(ID_READY, 0);
                SetDisp(ID_READY_LIGHT, 0);
                SetDisp(11, 0);
                SetDisp(12, 0);
                m_ReadyStep = 0;
                m_ReadyTimer = 0;
                bitOff(m_Flag, NO_READY);
            } else {
                m_ReadyTimer--;
            }
            break;
        }
    }
}

void ColiseumBattleId::SetClear(int isDisp) {
    SetDisp(ID_CLEAR, isDisp);
    m_ClearStep = 0;
    m_ClearTimer = 0;
    if (isDisp) {
        m_Flag |= FLAG_CLEAR;
    } else {
        bitOff(m_Flag, NO_CLEAR);
    }
}

void ColiseumBattleId::MoveClear() {
    if (bitTest(m_Flag, NO_CLEAR)) {
        switch (m_ClearStep) {
        case 0: {
            COL from;
            COL to;
            from.r = 0x00;
            from.g = 0x00;
            from.b = 0x00;
            from.a = 0x00;
            to.r = 0x73;
            to.g = 0x73;
            to.b = 0x73;
            to.a = 0x80;
            m_Parts[ID_CLEAR].SetColorAnimNormal(from, to, 15);
            SetDisp(ID_CLEAR, 1);
            m_ClearTimer = 15;
            m_ClearStep++;
            break;
        }
        case 1:
            if (m_ClearTimer == 0) {
                COL from;
                COL to;
                from.r = 0x73;
                from.g = 0x73;
                from.b = 0x73;
                from.a = 0x80;
                to.r = 0xA8;
                to.g = 0xA8;
                to.b = 0xA8;
                to.a = 0x80;
                m_Parts[ID_CLEAR].SetColorAnimSin(from, to, 3);
                m_ClearStep++;
            } else {
                m_ClearTimer--;
            }
            break;
        case 2:
            break;
        }
    }
}

void ColiseumBattleId::StartTimeOver() {
    SetDisp(ID_TIME_OVER, 0);
    m_TimeOverStep = 0;
    m_TimeOverTimer = 0;
    m_Flag |= FLAG_TIME_OVER;
}

void ColiseumBattleId::MoveTimeOver() {
    if (bitTest(m_Flag, NO_TIME_OVER)) {
        switch (m_TimeOverStep) {
        case 0: {
            COL from;
            COL to;
            from.r = 0x00;
            from.g = 0x00;
            from.b = 0x00;
            from.a = 0x00;
            to.r = 0x80;
            to.g = 0x80;
            to.b = 0x80;
            to.a = 0x80;
            m_Parts[ID_TIME_OVER].SetColorAnimNormal(from, to, 15);
            SetDisp(ID_TIME_OVER, 1);
            m_TimeOverTimer = 15;
            m_TimeOverStep++;
            break;
        }
        case 1:
            if (m_TimeOverTimer == 0) {
                COL from;
                COL to;
                from.r = 0x80;
                from.g = 0x80;
                from.b = 0x80;
                from.a = 0x80;
                to.r = 0x80;
                to.g = 0x80;
                to.b = 0x80;
                to.a = 0x4D;
                m_Parts[ID_TIME_OVER].SetColorAnimSin(from, to, 5);
                m_TimeOverStep++;
            } else {
                m_TimeOverTimer--;
            }
            break;
        case 2:
            break;
        }
    }
}

void ColiseumBattleId::SetBonus(int isDisp, int gold) {
    SetDisp(ID_BONUS, isDisp);
    SetDisp(ID_BONUS_GOLD, isDisp);
    SetDisp(15, isDisp);
    SetDisp(16, isDisp);
    SetDisp(17, isDisp);
    m_Parts[ID_BONUS_GOLD].SetNumber(gold);
}

void ColiseumBattleId::SetMess(u16 type) {
    switch (type) {
    case MESS_OFF:
    default:
        m_Mess[ID_MESS_WINDOW].SetOffsetPosX(600);
        m_Mess[ID_MESS_WINDOW].ResetColorAnim();
        m_Mess[ID_MESS_WINDOW].SetNoDisp(true);
        m_Mess[ID_MESS_WINDOW].SetChildNoDisp(true);
        break;
    case MESS_ON:
        m_Mess[ID_MESS_WINDOW].SetOffsetPosX(0);
        m_Mess[ID_MESS_WINDOW].ResetColorAnim();
        m_Mess[ID_MESS_WINDOW].SetNoDisp(false);
        m_Mess[ID_MESS_WINDOW].SetChildNoDisp(false);
        break;
    case MESS_IN:
        m_Mess[ID_MESS_WINDOW].SetMoveOffsetPosX(600, 0, 10);
        m_Mess[ID_MESS_WINDOW].SetNoDisp(false);
        m_Mess[ID_MESS_WINDOW].SetChildNoDisp(false);
        break;
    case MESS_OUT: {
        COL color;
        color.rgba = 0x80000000;
        m_Mess[ID_MESS_WINDOW].SetColorAnimNormal(color, 8);
        m_Mess[ID_MESS_WINDOW].SetNoDisp(false);
        m_Mess[ID_MESS_WINDOW].SetChildNoDisp(false);
        break;
    }
    }
}
