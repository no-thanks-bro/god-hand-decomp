/* The buttons at the edge of the screen: what the player can do now, the most important one is shown. */
#include <new>
#include "cActionButton.h"
#include "cCockpit.h"
#include "cScenario.h"
#include "pl00.h"
#include "Sys.h"

cActionButton g_ActBtn;

enum { REEL_SKILL_MAX = 40 };
static u32 *reelTex[REEL_SKILL_MAX];
static s16 reelSkill[REEL_SKILL_MAX];
static u8 reelUsed[REEL_SKILL_MAX];

void cActionButtonUnit::setOk() {
    if (m_Step == STEP_SELECT) {
        Cockpit->m_Roulette.m_Flag |= cCockRoulette::FLAG_DECIDE;
    }
}

void cActionButtonUnit::setExit() {
    closeReel();
    finish();
}

void cActionButtonUnit::moveEnd() {
    if (m_IsEnd == 1) {
        if (m_Timer <= 0) {
            finish();
        } else {
            m_Timer--;
        }
    }
}

int cActionButtonUnit::isReelOk() {
    return 1;
}

int cActionButtonUnit::isPush() {
    u64 push = Sys.m_Key.m_Push & KEY_ACT_ALL;

    if ((push & KEY_ACT_0) && m_BtnType == ACT_BTN_TYPE_0) {
        return 1;
    }
    if ((push & KEY_ACT_1) && m_BtnType == ACT_BTN_TYPE_1) {
        return 1;
    }
    if ((push & KEY_ACT_2) && m_BtnType == ACT_BTN_TYPE_2) {
        return 1;
    }
    if ((push & KEY_ACT_3) && m_BtnType == ACT_BTN_TYPE_3) {
        return 1;
    }
    return 0;
}

int cActionButtonUnit::isActOk() {
    switch (m_ActType) {
    case ACT_TYPE_OPEN:
    case ACT_TYPE_PICK_UP_ITEM:
    case ACT_TYPE_CHECK:
    case ACT_TYPE_PICK_UP:
    case ACT_TYPE_JUMP_UP:
    case ACT_TYPE_JUMP_DOWN:
    case ACT_TYPE_GO_UP:
    case ACT_TYPE_GO_DOWN:
    case ACT_TYPE_TALK:
    case ACT_TYPE_SLOT_MACHINE:
    case ACT_TYPE_PULL_OUT:
    case ACT_TYPE_DOG_RACE:
    case ACT_TYPE_POKER:
    case ACT_TYPE_BLACKJACK:
    case ACT_TYPE_SHOP:
    case ACT_TYPE_SWITCH_ON:
    case ACT_TYPE_SWITCH_OFF:
    case ACT_TYPE_NEXT_AREA:
    case ACT_TYPE_JUMP:
    case ACT_TYPE_IGNITE:
    case ACT_TYPE_FIGHTING_RING:
    case ACT_TYPE_EXIT_CASINO:
    case ACT_TYPE_TUTORIAL:
    case ACT_TYPE_RADIO:
    case ACT_TYPE_SPARRING:
    case ACT_TYPE_PRACTICE:
    case ACT_TYPE_EXIT_PRACTICE:
    case ACT_TYPE_TELEVISION:
    case ACT_TYPE_JUKEBOX:
    case ACT_TYPE_CHANGE_COSTUME:
        return ((pl00 *)Getplayer())->CkSubScreen();
    case ACT_TYPE_KICK:
    case ACT_TYPE_STOMP:
    case ACT_TYPE_AIR_ATTACK:
    case ACT_TYPE_CARRY:
    case ACT_TYPE_COUNTER:
    case ACT_TYPE_SUPLEX:
    case ACT_TYPE_STAKE_DRIVER:
    case ACT_TYPE_STINGER:
    case ACT_TYPE_POKE_OF_GOD:
    case ACT_TYPE_PUMMEL:
    case ACT_TYPE_COBRA_TWIST:
    case ACT_TYPE_SPANKING:
    case ACT_TYPE_AVOID:
    case ACT_TYPE_GORILLA_SUPLEX:
        return ((pl00 *)Getplayer())->ckAtkActBtnEnable();
    case ACT_TYPE_ESCAPE:
    case ACT_TYPE_MASH:
    case ACT_TYPE_PICK_UP_OBJ:
    case ACT_TYPE_AVOID_THROW:
    case ACT_TYPE_REEL:
        return 1;
    }
    return 0;
}

/* The name of the action. GUESS: nothing calls this function, all that is left of it in the game are its texts. Their order is that of the numbers */
const char *cActionButtonUnit::getActName() {
    eActType type = m_ActType;
    if (type == ACT_TYPE_OPEN) {
        return "DOOR";
    }
    if (type == ACT_TYPE_PICK_UP_ITEM) {
        return "ITEM";
    }
    if (type == ACT_TYPE_CHECK) {
        return "CEHCK";
    }
    if (type == ACT_TYPE_KICK) {
        return "KICK";
    }
    if (type == ACT_TYPE_STOMP) {
        return "STAMP";
    }
    if (type == ACT_TYPE_AIR_ATTACK) {
        return "AIR ATTACK";
    }
    if (type == ACT_TYPE_PICK_UP) {
        return "PICK UP";
    }
    if (type == ACT_TYPE_CARRY) {
        return "CARRY";
    }
    if (type == ACT_TYPE_JUMP_UP) {
        return "JUMP UP";
    }
    if (type == ACT_TYPE_JUMP_DOWN) {
        return "JUMP DOWN";
    }
    if (type == ACT_TYPE_GO_UP) {
        return "CLIMB UP";
    }
    if (type == ACT_TYPE_GO_DOWN) {
        return "CLIMB DOWN";
    }
    if (type == ACT_TYPE_COUNTER) {
        return "COUNTER";
    }
    if (type == ACT_TYPE_SUPLEX) {
        return "CATCH";
    }
    return 0;
}

int cActionButtonUnit::moveReel() {
    if (m_IsEnd == 1) {
        return 0;
    }
    m_Skill = SKILL_NONE;
    if (m_Timer <= 0) {
        if (!isReelOk()) {
            closeReel();
            m_Step = STEP_START;
            return 0;
        }
    } else {
        m_Timer--;
    }

    int skill = Cockpit->m_Roulette.getSkill();
    if (skill >= 0) {
        closeReel();
        m_Skill = skill;
        m_IsEnd = 1;
        m_Timer = 2;
        return 1;
    }
    switch (m_Step) {
    case STEP_START:
        if (skill != -2) {
            break;
        }
        Cockpit->m_Roulette.start(m_ppTex, m_pSkill, m_pUsed, m_Num, m_Select);
        m_Timer = 45;
        m_Step++;
        /* fall through */
    case STEP_SELECT:
        m_Select = Cockpit->m_Roulette.m_Select + 1;
        break;
    }
    return 1;
}

void cActionButtonUnit::finish() {
    g_ActBtn.delOt(this);
    clear();
}

void cActionButton::roomInit() {
    clearOt();
    for (u32 i = 0; i < UNIT_NUM; i++) {
        m_Unit[i].clear();
    }
}

/* FAKE: g_Sce asked for as a member of a structure; the game loads it behind the store into m_Push, and with Sce() its address would leave the loop */
struct SCENARIO_PTR {
    cScenario *p;
};

void cActionButton::move() {
    if (stopCk(cSys::NOSTOP2_ACT_BTN)) {
        hide();
        moveUnit();
        return;
    }
    if (bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_ACT_BTN)) {
        return;
    }
    hide();
    cOtTag *pTag = &m_Ot[SCE_PRIORITY_NUM - 1];
    if (pTag) {
        cUnit *pNext;
        do {
            if (pTag->m_Kind == cOtTag::KIND_UNIT) {
                cActionButtonUnit *pUnit = (cActionButtonUnit *)pTag;
                if (pUnit->m_ActType != ACT_TYPE_NONE && pUnit->isActOk()) {
                    switch (pUnit->m_FuncType) {
                    case ACT_FUNC_CALL:
                        show(pUnit);
                        if (pUnit->isPush() == 1 && pUnit->m_pFunc) {
                            ((void (*)(void *))pUnit->m_pFunc)(pUnit->m_pArg);
                        }
                        break;
                    case ACT_FUNC_TASK:
                        show(pUnit);
                        if (pUnit->isPush() == 1 && pUnit->m_pFunc) {
                            g_ps2.stopKey(&Sys.m_Key);
                            Sys.m_Pad[0].m_Push = 0;
                            ((SCENARIO_PTR *)&g_Sce)->p->taskExec(*(void (*)(void *))pUnit->m_pFunc, pUnit->m_pArg, -1);
                        }
                        break;
                    case ACT_FUNC_SCE_AT:
                        show(pUnit);
                        if (pUnit->isPush() == 1 && pUnit->m_pFunc) {
                            g_ps2.stopKey(&Sys.m_Key);
                            Sys.m_Pad[0].m_Push = 0;
                            cSceAtUnit *pAt = (cSceAtUnit *)pUnit->m_pArg;
                            bitOnTop(&pAt->m_HitFlag, cSceAtUnit::HIT_BIT_EXEC);
                            ((void (*)(void *))pUnit->m_pFunc)(pUnit->m_pArg);
                            if (pAt->m_TrgType & AREA_TRG_ONCE) {
                                g_SceAt.SetDisable(pAt->m_No);
                            }
                        }
                        break;
                    case ACT_FUNC_COMMAND:
                        pUnit->moveReel();
                        break;
                    }
                    break;
                }
            }
            pNext = pTag->m_pNext;
            pTag = (cOtTag *)pNext;
        } while (pNext);
    }
    moveUnit();
}

void cActionButton::hide() {
    Cockpit->m_ActButton.hide();
}

void cActionButton::moveUnit() {
    for (u32 i = 0; i < UNIT_NUM; i++) {
        if (m_Unit[i].isUsed() == true) {
            if (m_Unit[i].m_FuncType != ACT_FUNC_COMMAND) {
                m_Unit[i].finish();
            } else {
                m_Unit[i].moveEnd();
            }
        }
    }
}

void cActionButton::show(cActionButtonUnit *pUnit) {
    Cockpit->m_ActButton.show();
    switch (pUnit->m_BtnType) {
    case ACT_BTN_TYPE_0:
    default:
        Cockpit->m_ActButton.m_Type = 1;
        Cockpit->m_ActButton.setPos(200.0f, 330.0f);
        break;
    case ACT_BTN_TYPE_1:
        Cockpit->m_ActButton.m_Type = 0;
        Cockpit->m_ActButton.setPos(200.0f, 330.0f);
        break;
    case ACT_BTN_TYPE_2:
        Cockpit->m_ActButton.m_Type = 3;
        Cockpit->m_ActButton.setPos(200.0f, 330.0f);
        break;
    case ACT_BTN_TYPE_3:
        Cockpit->m_ActButton.m_Type = 2;
        Cockpit->m_ActButton.setPos(200.0f, 330.0f);
        break;
    case ACT_BTN_TURN:
        Cockpit->m_ActButton.m_Type = cCockActButton::TYPE_TURN;
        Cockpit->m_ActButton.setPos(230.0f, 290.0f);
        break;
    case ACT_BTN_DOWN:
        Cockpit->m_ActButton.m_Type = cCockActButton::TYPE_DOWN;
        Cockpit->m_ActButton.setPos(230.0f, 290.0f);
        break;
    case ACT_BTN_LEFT:
        Cockpit->m_ActButton.m_Type = cCockActButton::TYPE_LEFT;
        Cockpit->m_ActButton.setPos(230.0f, 290.0f);
        break;
    }
    Cockpit->m_ActButton.m_MessNo = pUnit->m_ActType + cCockActButton::MESS_ACT_TYPE;
}

cActionButtonUnit *cActionButton::getFreeUnit() {
    for (u32 i = 0; i < UNIT_NUM; i++) {
        if (!m_Unit[i].isUsed()) {
            return &m_Unit[i];
        }
    }
    return 0;
}

void cActionButton::clearOt() {
    for (int i = SCE_PRIORITY_NUM - 1; i > 0; i--) {
        m_Ot[i].clear(&m_Ot[i - 1]);
    }
    m_Ot[0].clear(0);
}

void cActionButton::addOt(eScePriority priority, cActionButtonUnit *pUnit) {
    cOtTag *pOt = &m_Ot[priority];

    pOt->add(pUnit);
}

void cActionButton::delOt(cActionButtonUnit *pUnit) {
    for (cUnit *pTag = &m_Ot[SCE_PRIORITY_NUM - 1]; pTag; pTag = pTag->m_pNext) {
        if (pTag->m_pNext == pUnit) {
            pTag->m_pNext = pUnit->m_pNext;
            pUnit->m_pNext = 0;
            return;
        }
    }
}

void cActionButton::set(eScePriority priority, eActType act, eActBtnType btn, void *func, void *arg, eActFunc kind) {
    cActionButtonUnit *pUnit = getFreeUnit();

    if (pUnit) {
        pUnit->m_Flag |= cUnit::FLAG_USED;
        pUnit->m_ActType = act;
        pUnit->m_BtnType = btn;
        pUnit->m_pFunc = func;
        pUnit->m_pArg = arg;
        pUnit->m_FuncType = kind;
        pUnit->m_Priority = priority;
        addOt(priority, pUnit);
    }
}

cActionButtonUnit *cActionButton::setCommandList(eScePriority priority, const cMatrix &mtx, COMMAND_LIST *pList, u32 num) {
    cActionButtonUnit *pUnit = getFreeUnit();

    if (!pUnit) {
        return 0;
    }
    pUnit->m_ppTex = reelTex;
    pUnit->m_pSkill = reelSkill;
    pUnit->m_pUsed = reelUsed;
    pUnit->m_Flag |= cUnit::FLAG_USED;
    pUnit->m_ActType = ACT_TYPE_REEL;
    pUnit->m_FuncType = ACT_FUNC_COMMAND;
    pUnit->m_pMtx = &mtx;
    pUnit->m_pFunc = 0;
    pUnit->m_pArg = 0;
    pUnit->m_Priority = priority;
    pUnit->m_Step = cActionButtonUnit::STEP_START;
    pUnit->m_Select = 0;
    pUnit->m_Num = num;
    for (u32 i = 0; i < num; i++) {
        pUnit->m_ppTex[i] = pList[i].m_pTex;
        pUnit->m_pSkill[i] = pList[i].m_Skill;
        pUnit->m_pUsed[i] = pList[i].m_Used;
    }
    addOt(priority, pUnit);
    return pUnit;
}
