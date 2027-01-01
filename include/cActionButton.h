/* The button at the edge of the screen that says what the player can do here. */
#ifndef CACTIONBUTTON_H
#define CACTIONBUTTON_H

#include "types.h"
#include "cCockpit.h"
#include "cManager.h"
#include "cSceAtManager.h"

/* which button; the first four are one button each */
enum eActBtnType {
    ACT_BTN_TYPE_0,
    ACT_BTN_TYPE_1,
    ACT_BTN_TYPE_2,
    ACT_BTN_TYPE_3,
    ACT_BTN_TURN = 16, /* the other pictures of cCockActButton */
    ACT_BTN_DOWN = 17,
    ACT_BTN_LEFT = 18
};

/* what is done with the function */
enum eActFunc {
    ACT_FUNC_CALL,   /* it is called */
    ACT_FUNC_TASK,   /* it runs as a task of the room */
    ACT_FUNC_SCE_AT, /* its argument is a cSceAtUnit */
    ACT_FUNC_COMMAND /* it is the wheel of the god blows */
};

/* one blow on the wheel */
struct COMMAND_LIST {
    u32 *m_pTex; /* 0x0 */
    int m_Skill; /* 0x4 */
    u8 m_Used;   /* 0x8 it cannot be chosen */
};

/* a place in the list of the buttons: the head of the list of one priority, or a button */
class cOtTag : public cUnit {
public:
    enum {
        KIND_TAG,
        KIND_UNIT
    };
    /* GUESS: the names of these two */
    void clear(cOtTag *pNext) {
        m_pNext = pNext;
        m_Kind = KIND_TAG;
    }
    void add(cOtTag *pUnit) {
        cUnit *pNext = m_pNext;
        m_pNext = pUnit;
        pUnit->m_pNext = pNext;
    }

    int m_Kind; /* 0x0C */
};

/* something the player can do here */
class cActionButtonUnit : public cOtTag {
public:
    enum { SKILL_NONE = 31 };
    /* m_Step, only for the wheel */
    enum {
        STEP_START,
        STEP_SELECT
    };

    cActionButtonUnit() { clear(); }
    virtual ~cActionButtonUnit() {}

    /* GUESS: the names of all functions but setOk and setExit */
    void clear() {
        m_Flag &= ~FLAG_USED;
        m_Kind = KIND_UNIT;
        m_pFunc = 0;
        m_pArg = 0;
        m_Priority = SCE_PRIORITY_0;
        m_ActType = ACT_TYPE_NONE;
        m_FuncType = ACT_FUNC_CALL;
        m_BtnType = ACT_BTN_TYPE_0;
        m_pMtx = 0;
        m_Skill = SKILL_NONE;
        m_Select = 0;
        m_Num = 0;
        m_Step = STEP_START;
        m_Timer = 0;
        m_IsEnd = 0;
        m_ppTex = 0;
        m_pSkill = 0;
        m_pUsed = 0;
    }
    void setOk();
    void setExit();
    void moveEnd();
    int isReelOk();
    int isPush();
    int isActOk();
    const char *getActName();
    int moveReel();
    void finish();
    void closeReel() {
        if (m_Step == STEP_SELECT) {
            Cockpit->m_Roulette.m_Flag |= cCockRoulette::FLAG_CLOSE;
        }
    }

    void *m_pFunc;           /* 0x10 */
    void *m_pArg;            /* 0x14 */
    eScePriority m_Priority; /* 0x18 */
    eActType m_ActType;      /* 0x1C */
    eActBtnType m_BtnType;   /* 0x20 */
    eActFunc m_FuncType;     /* 0x24 */
    const cMatrix *m_pMtx;   /* 0x28 */
    int m_Skill;             /* 0x2C the blow that was chosen */
    u16 m_Select;            /* 0x30 where the wheel stood last, from 1 on; 0: not yet */
    s16 m_Timer;             /* 0x32 */
    u8 m_Num;                /* 0x34 of the blows */
    u8 m_Step;               /* 0x35 */
    u8 m_IsEnd;              /* 0x36 */
    u32 **m_ppTex;           /* 0x38 */
    s16 *m_pSkill;           /* 0x3C */
    u8 *m_pUsed;             /* 0x40 */
    /* size 0x44 */
};

class cActionButton {
public:
    enum { UNIT_NUM = 8 };

    /* GUESS: the names of all functions but set and setCommandList */
    void roomInit();
    void move();
    void hide();
    void moveUnit();
    void show(cActionButtonUnit *pUnit);
    cActionButtonUnit *getFreeUnit();
    void clearOt();
    void addOt(eScePriority priority, cActionButtonUnit *pUnit);
    void delOt(cActionButtonUnit *pUnit);
    void set(eScePriority priority, eActType act, eActBtnType btn, void *func, void *arg, eActFunc kind);
    cActionButtonUnit *setCommandList(eScePriority priority, const cMatrix &mtx, COMMAND_LIST *pList, u32 num);

    u32 field_0x0;                      /* 0x000 */
    cOtTag m_Ot[SCE_PRIORITY_NUM];      /* 0x004 */
    cActionButtonUnit m_Unit[UNIT_NUM]; /* 0x104 */
    /* size 0x324 */
};

extern cActionButton g_ActBtn;

#endif
