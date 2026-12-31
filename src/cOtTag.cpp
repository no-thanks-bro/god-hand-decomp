/* The buttons at the edge of the screen: what the player can do now, the most important one is shown. */
#include <new>
#include "cActionButton.h"
#include "cCockpit.h"
#include "cScenario.h"
#include "pl00.h"
#include "Sys.h"
#include "include_asm.h"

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
    case ACT_TYPE_0:
    case ACT_TYPE_1:
    case ACT_TYPE_2:
    case ACT_TYPE_6:
    case ACT_TYPE_8:
    case ACT_TYPE_9:
    case ACT_TYPE_10:
    case ACT_TYPE_11:
    case ACT_TYPE_14:
    case ACT_TYPE_21:
    case ACT_TYPE_23:
    case ACT_TYPE_24:
    case ACT_TYPE_25:
    case ACT_TYPE_28:
    case ACT_TYPE_29:
    case ACT_TYPE_30:
    case ACT_TYPE_31:
    case ACT_TYPE_JUMP:
    case ACT_TYPE_34:
    case ACT_TYPE_35:
    case ACT_TYPE_36:
    case ACT_TYPE_39:
    case ACT_TYPE_TUTORIAL:
    case ACT_TYPE_41:
    case ACT_TYPE_42:
    case ACT_TYPE_43:
    case ACT_TYPE_44:
    case ACT_TYPE_45:
    case ACT_TYPE_46:
    case ACT_TYPE_47:
        return ((pl00 *)Getplayer())->CkSubScreen();
    case ACT_TYPE_3:
    case ACT_TYPE_4:
    case ACT_TYPE_5:
    case ACT_TYPE_7:
    case ACT_TYPE_12:
    case ACT_TYPE_13:
    case ACT_TYPE_15:
    case ACT_TYPE_16:
    case ACT_TYPE_17:
    case ACT_TYPE_18:
    case ACT_TYPE_22:
    case ACT_TYPE_26:
    case ACT_TYPE_33:
    case ACT_TYPE_38:
        return ((pl00 *)Getplayer())->ckAtkActBtnEnable();
    case ACT_TYPE_19:
    case ACT_TYPE_20:
    case ACT_TYPE_PICK_UP:
    case ACT_TYPE_37:
    case ACT_TYPE_REEL:
        return 1;
    }
    return 0;
}

/* The name of the action. GUESS: the game removed this function; known are only its texts, not to which numbers they belong */
const char *cActionButtonUnit::getActName() {
    if (m_ActType == ACT_TYPE_0) {
        return "DOOR";
    }
    if (m_ActType == ACT_TYPE_1) {
        return "ITEM";
    }
    if (m_ActType == ACT_TYPE_2) {
        return "CEHCK";
    }
    if (m_ActType == ACT_TYPE_3) {
        return "KICK";
    }
    if (m_ActType == ACT_TYPE_4) {
        return "STAMP";
    }
    if (m_ActType == ACT_TYPE_5) {
        return "AIR ATTACK";
    }
    if (m_ActType == ACT_TYPE_6) {
        return "PICK UP";
    }
    if (m_ActType == ACT_TYPE_7) {
        return "CARRY";
    }
    if (m_ActType == ACT_TYPE_8) {
        return "JUMP UP";
    }
    if (m_ActType == ACT_TYPE_9) {
        return "JUMP DOWN";
    }
    if (m_ActType == ACT_TYPE_10) {
        return "CLIMB UP";
    }
    if (m_ActType == ACT_TYPE_11) {
        return "CLIMB DOWN";
    }
    if (m_ActType == ACT_TYPE_12) {
        return "COUNTER";
    }
    if (m_ActType == ACT_TYPE_13) {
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
    cOtTag *tag = &m_Ot[SCE_PRIORITY_NUM - 1];
    if (tag) {
        cUnit *next;
        do {
            if (tag->m_Kind != cOtTag::KIND_UNIT) {
                continue;
            }
            cActionButtonUnit *unit = (cActionButtonUnit *)tag;
            if (unit->m_ActType == ACT_TYPE_NONE) {
                continue;
            }
            if (!unit->isActOk()) {
                continue;
            }
            switch (unit->m_FuncType) {
            case ACT_FUNC_CALL:
                show(unit);
                if (unit->isPush() == 1 && unit->m_pFunc) {
                    ((void (*)(void *))unit->m_pFunc)(unit->m_pArg);
                }
                break;
            case ACT_FUNC_TASK:
                show(unit);
                if (unit->isPush() == 1 && unit->m_pFunc) {
                    g_ps2.stopKey(&Sys.m_Key);
                    Sys.m_Pad[0].m_Push = 0;
                    ((SCENARIO_PTR *)&g_Sce)->p->taskExec(*(void (*)(void *))unit->m_pFunc, unit->m_pArg, -1);
                }
                break;
            case ACT_FUNC_SCE_AT:
                show(unit);
                if (unit->isPush() == 1 && unit->m_pFunc) {
                    g_ps2.stopKey(&Sys.m_Key);
                    Sys.m_Pad[0].m_Push = 0;
                    cSceAtUnit *at = (cSceAtUnit *)unit->m_pArg;
                    bitOnTop(&at->m_HitFlag, cSceAtUnit::HIT_BIT_EXEC);
                    ((void (*)(void *))unit->m_pFunc)(unit->m_pArg);
                    if (at->m_TrgType & 0x80) {
                        g_SceAt.SetDisable(at->m_No);
                    }
                }
                break;
            case ACT_FUNC_COMMAND:
                unit->moveReel();
                break;
            }
            break;
        } while (next = tag->m_pNext, tag = (cOtTag *)next, next);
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

void cActionButton::show(cActionButtonUnit *unit) {
    Cockpit->m_ActButton.show();
    switch (unit->m_BtnType) {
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
    Cockpit->m_ActButton.m_MessNo = unit->m_ActType + cCockActButton::MESS_ACT_TYPE;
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

void cActionButton::addOt(eScePriority priority, cActionButtonUnit *unit) {
    cOtTag *ot = &m_Ot[priority];

    ot->add(unit);
}

void cActionButton::delOt(cActionButtonUnit *unit) {
    for (cUnit *tag = &m_Ot[SCE_PRIORITY_NUM - 1]; tag; tag = tag->m_pNext) {
        if (tag->m_pNext == unit) {
            tag->m_pNext = unit->m_pNext;
            unit->m_pNext = 0;
            return;
        }
    }
}

void cActionButton::set(eScePriority priority, eActType act, eActBtnType btn, void *func, void *arg, eActFunc kind) {
    cActionButtonUnit *unit = getFreeUnit();

    if (unit) {
        unit->m_Flag |= cUnit::FLAG_USED;
        unit->m_ActType = act;
        unit->m_BtnType = btn;
        unit->m_pFunc = func;
        unit->m_pArg = arg;
        unit->m_FuncType = kind;
        unit->m_Priority = priority;
        addOt(priority, unit);
    }
}

cActionButtonUnit *cActionButton::setCommandList(eScePriority priority, const cMatrix &mtx, COMMAND_LIST *list, u32 num) {
    cActionButtonUnit *unit = getFreeUnit();

    if (!unit) {
        return 0;
    }
    unit->m_ppTex = reelTex;
    unit->m_pSkill = reelSkill;
    unit->m_pUsed = reelUsed;
    unit->m_Flag |= cUnit::FLAG_USED;
    unit->m_ActType = ACT_TYPE_REEL;
    unit->m_FuncType = ACT_FUNC_COMMAND;
    unit->m_pMtx = &mtx;
    unit->m_pFunc = 0;
    unit->m_pArg = 0;
    unit->m_Priority = priority;
    unit->m_Step = cActionButtonUnit::STEP_START;
    unit->m_Select = 0;
    unit->m_Num = num;
    for (u32 i = 0; i < num; i++) {
        unit->m_ppTex[i] = list[i].m_pTex;
        unit->m_pSkill[i] = list[i].m_Skill;
        unit->m_pUsed[i] = list[i].m_Used;
    }
    addOt(priority, unit);
    return unit;
}
