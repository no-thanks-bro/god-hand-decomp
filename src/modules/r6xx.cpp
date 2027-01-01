#include <stl_algobase.h>

#include "cEmBase.h"
#include "cEmManage.h"
#include "cEmWrap.h"
#include "cObjBaseArray.h"
#include "cOm4f.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "objId.h"
#include "r6xx.h"
#include "types.h"
#include "vec.h"

int isDeadEm(u32 no) {
    cEmWrap em(no);

    return em.isDead();
}

void waitEmDead(cEmWrap *pEm, int num) {
    while (1) {
        cEmWrap *p = pEm;
        int dead = 0;
        for (int i = 0; i < num; i++, p++) {
            if (p->isDead()) {
                dead++;
            }
        }
        if (dead >= num && !checkDevil()) {
            break;
        }
        Sce()->sleep(1);
    }
}

int getLastedDie(cEmWrap *pEm, int num) {
    u8 dead[num];
    int count = 0;
    int last = 0;

    for (int i = 0; i < num; i++) {
        dead[i] = 0;
    }
    while (1) {
        for (int i = 0; i < num; i++) {
            if (!dead[i] && pEm[i].isDead()) {
                dead[i] = 1;
                last = i;
                count++;
            }
        }
        if (count >= num) {
            break;
        }
        Sce()->sleep(1);
    }
    return last;
}

void waitEmAllDead() {
    while (checkDevil() || g_EmManage.DarkWorldCk() || getEmNum()) {
        Sce()->sleep(1);
    }
}

void waitDevil() {
    while (checkDevil() || g_EmManage.DarkWorldCk()) {
        Sce()->sleep(1);
    }
}

int checkDevil() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && pEm->m_HpBarType == 1) {
            num++;
        }
    }
    return num;
}

int getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(pEm->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && !pEm->checkDeadFlag() && pEm->m_Id != OBJ_ID_EM30 && pEm->m_Id != OBJ_ID_EM31) {
            num++;
        }
    }
    return num;
}

void r6xx_setLever(const char *name, eR6xx_Obj_Stat stat, f32 open, f32 close) {
    cOm4f *pOm = (cOm4f *)objbaseArray.SearchOM(name);

    if (pOm) {
        if (open != R6XX_ROT_NONE && close != R6XX_ROT_NONE) {
            pOm->setOpenCloseRot(open, close);
        }
        switch (stat) {
        case R6XX_OBJ_OPEN:
            pOm->setOpen();
            break;
        case R6XX_OBJ_OPEN_FIX:
            pOm->setOpenFix();
            break;
        case R6XX_OBJ_CLOSE:
            pOm->setClose();
            break;
        case R6XX_OBJ_CLOSE_FIX:
            pOm->setCloseFix();
            break;
        case R6XX_OBJ_LOCK:
            pOm->setLock(true);
            break;
        case R6XX_OBJ_UNLOCK:
            pOm->setLock(false);
            break;
        case R6XX_OBJ_EVENT_ON:
            pOm->setEventMode(true);
            break;
        case R6XX_OBJ_EVENT_OFF:
            pOm->setEventMode(false);
            break;
        }
    }
}

int r6xx_isOpenLever(const char *name) {
    cOm4f *pOm = (cOm4f *)objbaseArray.SearchOM(name);

    if (!pOm) {
        return 0;
    }
    return pOm->isOpen();
}

int r6xx_isActiveLever(const char *name) {
    cOm4f *pOm = (cOm4f *)objbaseArray.SearchOM(name);

    if (!pOm) {
        return 0;
    }
    return pOm->isActive();
}

static void taskHmMess(_R600_MESS_HIT *hit);

void setHmMess(_R600_MESS_HIT *hit) {
    cEmWrap em(hit->m_EmNo);
    cVec pos(ZeroVec);

    hit->m_Unit.AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_TALK);
    hit->m_Unit.AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
    hit->m_Unit.m_Mess.m_MessNo = hit->m_MessNo;
    g_SceAt.addUnitData(&hit->m_Unit, SCE_PRIORITY_1, g_EmManage.GetEm(em.m_No), -1);
    Sce()->taskExec((void *)taskHmMess, hit, -1);
}

static void taskHmMess(_R600_MESS_HIT *hit) {
    cEmWrap em(hit->m_EmNo);

    while (em.GetVital() > 0) {
        Sce()->sleep(1);
    }
    hit->m_Unit.SetDisable(0);
    Sce()->exit();
}
