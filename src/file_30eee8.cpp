#include "file_30eee8.h"
#include "bit.h"
#include "cCamManager.h"
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cCollisionUnit.h"
#include "cDamageUnit.h"
#include "cDataManager.h"
#include "cDoor.h"
#include "cEmManage.h"
#include "cEvent.h"
#include "cMessage.h"
#include "cObj.h"
#include "cObjPtrArrayWrapper.h"
#include "cSaveLoad.h"
#include "cScenario.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "cSubScr.h"
#include "cWorldTime.h"
#include "eekernel.h"
#include "espEmitter.h"
#include "espSys.h"
#include "espWork.h"
#include "HideModelMgr.h"
#include "main.h"
#include "moji.h"
#include "Sys.h"
#include "worldLight.h"

/* everything in the game moves by one frame */
void Move() {
    markTime("");
    MoveTime = FrameTime;
    markTime("COLLISION");
    CollisionTime = *T1_COUNT;
    markTime("COLLI");
    g_CollisionManager.move();
    CollisionTime -= *T1_COUNT;
    markTime("COLSC");
    CollScr().move();
    markTime("TIME ");
    WorldTime.move();
    markTime("EVENT");
    Event.move();
    markTime("SCE_F");
    Sce()->moveBegin();
    markTime("CAMM ");
    CamManager.moveMotCamera();
    markTime("EMMGR");
    EmManage().Main();
    markTime("LIGHT");
    World_light_work.Move();
    markTime("DAM  ");
    g_DmgManage.move();
    markTime("OBJ MOVE");
    markTime("OBJ  ");
    MoveObj();
    g_CollSolidManage.Move();
    markTime("SV_LD");
    SaveLoad->move();
    markTime("SUBSC");
    getSubScr()->move();
    markTime("EFF MOVE");
    markTime("EFF  ");
    MoveEffect();
    markTime("COCKPIT MOVE");
    markTime("DOOR ");
    Door.move();
    markTime("SCE  ");
    Sce()->move();
    markTime("CAM  ");
    CamManager.move();
    if (!bitCk(Sys.m_StopFlag, cSys::STOP_OBJ)) {
        scrMoveArray.turnToCamera();
    }
    markTime("HIDEM");
    HideModelMgr::g_Singleton.move();
    markTime("MESS ");
    getMessage()->move();
    markTime("COCPT");
    getCockpit()->move();
    markTime("DATMG");
    g_DataManager.move();
    markTime("EMMG ");
    g_EmdManager.move();
    markTime("SNDCT");
    Snd.Move();
    MoveTime -= *T1_COUNT;
}

void MoveObj() {
    ObjTime = *T1_COUNT;
    if (!bitCk(Sys.m_StopFlag, cSys::STOP_SCROLL)) {
        scrArray.m_SpeedRate = 1.0f;
    }
    if (!bitCk(Sys.m_StopFlag, cSys::STOP_OBJ)) {
        cObj **ppObj = objArray.begin();
        cObj **ppEnd = objArray.end();
        while (ppObj != ppEnd) {
            cObj *&pObj = *ppObj++;
            if (!isFlag(pObj->m_ModelFlag, cObj::MODEL_SUSPEND) && !(pObj->m_ModelFlag & cObj::MODEL_RELEASED)) {
                pObj->Move();
                pObj->m_ObjFlag &= 0xFFFFFFFC; /* not CLOTH_RESET, not CLOTH_FOLLOW */
            }
        }
    }
    if (!bitCk(Sys.m_StopFlag, cSys::STOP_SCROLL)) {
        scrArray.move();
    }
    ObjTime -= *T1_COUNT;
    printf(100, 124, 0, 4, "obj     %d", objArray.size());
}

void MoveEffect() {
    EffectTime = *T1_COUNT;
    g_iObjCnt = 0;
    if (!(Sys.m_StopFlag[0] & cSys::STOPFLAG_EFFECT)) {
        MoveEmitter();
        MoveEsp();
        EspSys.m_SpeedRate = 1.0f;
    }
    EffectTime = EffectTime - *T1_COUNT;
}
