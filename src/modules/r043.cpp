#include <new>

#include "cEmBase.h"
#include "cEmManage.h"
#include "cScenario.h"
#include "types.h"

class cR043 {
};

static cR043 *pRoom;

static void taskBattle();
static int getEmNum();

void R043Init() {
    pRoom = new cR043;
    Sce()->taskExec(taskBattle, -1);
}

void R043Move() {
}

static void taskBattle() {
    Sce()->sleep(1);
    while (getEmNum()) {
        Sce()->sleep(1);
    }
    Sce()->sleep(30);
    while (getEmNum()) {
        Sce()->sleep(1);
    }
    Sce()->endExtraGame();
    Sce()->exit();
}

static int getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *em = p->m_pEm;
        if (em && isIdInRange(em->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(em->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && em->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}
