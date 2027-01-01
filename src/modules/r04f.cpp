#include <new>

#include "CasinoWork.h"
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "classFADE.h"
#include "ColiseumBattle.h"
#include "cPlBase.h"
#include "cScenario.h"
#include "memory.h"
#include "pad.h"
#include "setScrollFlagScrollLayer.h"

/* the arena */
class cR04f : public ColiseumBattle {
};

static cR04f *pRoom;
inline cR04f *&Room() { return pRoom; }

void R04f_ExecColiseum();
void R04f_ChkSpDie();
static int getEmNum();

void R04fInit() {
    Room() = new cR04f;
    getCockpit()->m_MiddleBoss.roomInit();
    getCockpit()->m_BossBar.roomInit();
    if (CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM) {
        cR04f *pRoom = Room();
        g_EmManage.m_IsNoAttack = 1;
        pRoom->PlCtrlOff(true);
        g_DataManager.loadWait(OBJ_ID_OMB3, RoomHeap, true);
        Sce()->taskExec(R04f_ExecColiseum, -1);
    } else {
        g_CollScr.SetLayerCollEnable(1, false);
        g_CollScr.SetLayerCollEnable(2, false);
        g_CollScr.SetLayerCollEnable(3, false);
        g_CollScr.SetLayerCollEnable(ColiseumBattle::COLL_LAYER_STAND, false);
        g_CollScr.SetLayerCollEnable(ColiseumBattle::COLL_LAYER_BOX, false);
        g_CollScr.SetLayerCollEnable(ColiseumBattle::COLL_LAYER_DRUM, false);
        displayScrollLayer(ColiseumBattle::LAYER_STAND, false);
        Sce()->taskExec(R04f_ChkSpDie, -1);
    }
}

void R04fMove() {
}

void R04f_ChkSpDie() {
    while (getEmNum()) {
        Sce()->sleep(1);
    }
    KeyStop();
    Sce()->sleep(150);
    if (Getplayer()->m_Hp > 0) {
        g_CasinoWork.m_Flag |= 1 << CasinoWork::BIT_KUROHUKU_WIN;
        Sce()->endKurohukuBattle();
    }
    Sce()->exit();
}

static int getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(pEm->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && pEm->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}

void R04f_ExecColiseum() {
    Room()->Initialize();
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 1);
    while (1) {
        Room()->Main();
        Sce()->sleep(1);
    }
}
