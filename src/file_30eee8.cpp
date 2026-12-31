#include <new>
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
#include "cRoomSave.h"
#include "cSaveLoad.h"
#include "cScenario.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "cSubScr.h"
#include "cWorldTime.h"
#include "eekernel.h"
#include "HideModelMgr.h"
#include "main.h"
#include "moji.h"
#include "Sys.h"
#include "worldLight.h"

/* Names the next part for measuring the time; it does nothing in this version. GUESS: known are only its texts */
inline void markTime(const char *) {
}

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
    if (!bitCk(Sys.m_StopFlag, 17)) {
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
    if (!bitCk(Sys.m_StopFlag, 27)) {
        scrArray.m_SpeedRate = 1.0f;
    }
    if (!bitCk(Sys.m_StopFlag, 17)) {
        cObj **ppObj = objArray.begin();
        cObj **ppEnd = objArray.end();
        while (ppObj != ppEnd) {
            cObj *&pObj = *ppObj++;
            if (!isFlag(pObj->m_ModelFlag, cObj::MODEL_SUSPEND) && !(pObj->m_ModelFlag & cObj::MODEL_RELEASED)) {
                pObj->Move();
                pObj->field_0x2f0 &= 0xFFFFFFFC; /* not CLOTH_RESET, not CLOTH_FOLLOW */
            }
        }
    }
    if (!bitCk(Sys.m_StopFlag, 27)) {
        scrArray.move();
    }
    ObjTime -= *T1_COUNT;
    printf(100, 124, 0, 4, "obj     %d", objArray.size());
}

