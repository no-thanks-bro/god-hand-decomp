#include <new>
#include "cMc.h"
#include "cCamera.h"
#include "cCockpit.h"
#include "cDvd.h"
#include "cGame.h"
#include "cMessage.h"
#include "cMcPort.h"
#include "cObjBase.h"
#include "cObjBaseArray.h"
#include "cTaskManager.h"
#include "memory.h"
#include "pad.h"
#include "sndll.h"
#include "stdio.h"
#include "string.h"
#include "Sys.h"

extern "C" int func_002BE240(classPAD_WORK *, const char *, int, const char *); /* a driver for the other processor */
extern "C" void func_002AEFA8(cMessage *);
extern "C" void func_002AF028(cMessage *);
extern "C" void func_00140E58(cCockpit *);
void BootMovieTask();
void MoveEffect();
void ObjTrans();

cMc Mc;

cMc::cMc() {
    m_IsLoaded = 0;
    m_SavePoint = -1;
    m_pRel = 0;
}

void cMc::LoadIrx() {
    while (func_002BE240(&g_ps2, "cdrom0:\\MODULES\\MCMAN.IRX;1", 0, 0) < 0) {
    }
    char arg[] = "thpri=104";
    while (func_002BE240(&g_ps2, "cdrom0:\\MODULES\\MCSERV.IRX;1", strlen(arg) + 1, arg) < 0) {
    }
    m_Port = -1;
    m_FileNo = -1;
}

void cMc::DllLoad(bool isMove) {
    if (m_IsLoaded == 1) {
        return;
    }
    char path[128];
    if (Sys.m_Flag58c[1] & cSys::FLAG58C_HOST_DLL) {
        sprintf(path, "host0:d:/godhand/localdll/dll/Release/McPort.rel");
    } else {
        sprintf(path, "dll/Release/McPort.rel");
    }
    eDvdId id = Dvd.ReadAlloc(path, &m_pRel, SubScrHeap, DVD_ID_NONE, 0, 0, 0);
    if (id == DVD_ID_NONE) {
        return;
    }
    while (Dvd.Check(id)) {
        if (isMove == true) {
            Move();
            Trans();
        }
        GlobalTask.sleep(1);
    }
    if (snDllLoaded(m_pRel, 0)) {
        DllRelease();
        return;
    }
    m_IsLoaded = 1;
    McPort.Initialize();
}

void cMc::DllRelease() {
    if (m_IsLoaded == 1) {
        McPort.End();
        snDllUnload(m_pRel);
        m_IsLoaded = 0;
    }
    if (m_pRel) {
        SubScrHeap.free(m_pRel);
        m_pRel = 0;
    }
}

void cMc::Move() {
    CamWork()->move();
    MoveEffect();
    func_002AEFA8(Message);
    func_00140E58(getCockpit());
    for (cObjBase **p = objbaseArray.m_pList->m_pBegin; p != objbaseArray.m_pList->m_pEnd; p++) {
        cObjBase *pObj = *p;
        if (pObj->m_ModelFlag & 0x8000) {
            continue;
        }
        if (pObj->m_ModelFlag & 0x80000000) {
            continue;
        }
        pObj->Move();
    }
}

void cMc::Trans() {
    ObjTrans();
    func_002AF028(Message);
}

static void SaveTask();
static void LoadTask();

void SaveTaskStart(int no) {
    bitOn(Sys.m_Flag5e4, cSys::FLAG5E4_MC_TASK);
    GlobalTask.execute(SaveTask, no);
}

static void SaveTask() {
    Mc.DllLoad(false);
    McSave.StopSet();
    McSave.Main();
    Mc.DllRelease();
    GlobalTask.m_pTask->exit();
}

void LoadTaskStart(int no) {
    bitOn(Sys.m_Flag5e4, cSys::FLAG5E4_MC_TASK);
    GlobalTask.execute(LoadTask, no);
}

static void LoadTask() {
    Mc.DllLoad(false);
    McLoad.StopSet();
    McLoad.Main();
    Mc.DllRelease();
    GlobalTask.m_pTask->exit();
}

void BootTask() {
    bitOn(Sys.m_Flag5e4, cSys::FLAG5E4_MC_TASK);
    Mc.DllLoad(false);
    McBoot.Main();
    Mc.DllRelease();
    bitOff(Sys.m_Flag5e4, cSys::FLAG5E4_MC_TASK);
    GlobalTask.m_pTask->change(BootMovieTask);
    GlobalTask.m_pTask->exit();
}
