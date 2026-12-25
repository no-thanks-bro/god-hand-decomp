/* r6xx, whole file: 9 of 12 functions match in r600 (try.py process/parked/r6xx/r6xx.cpp --image r600 --all shows 8; the ninth: -f taskHmMess__FP14_R600_MESS_HIT@r600:0x2418), not linked in the build.
   Waits for headers: everything from here to `enum eR6xx_Obj_Stat` is a stand-in; replace it by the #includes of the owners' headers.
   setHmMess matches as soon as cVec(const cVec &) is inline (tested with process/leads/asm_vec/vec.h).
   Open: checkDevil (72%) and getEmNum (80%), both only at the test of the id range (`isEmId`, `isDevilId`): the result of `slti` goes into a second
   register (`slti v0; daddu a2,v0; andi v0,a2,0xff`), ours leaves the copy out. u8 as return type and int as parameter are proven by `andi` and `slti`.
   Tried: `&&` (becomes one range test), ?:, a local result, if / else, three returns, switch, two nested inlines, u16 or const int & as parameter, bool.
   permute.py, 5 minutes on checkDevil: 80% at best, with a cast (s16)id that adds instructions; no hint. Next idea: the test is an inline method of the enemy's class
   or takes an enum type (eObjId); look at other functions that test the same range, in main and in the rooms.
   Also needed for the complete file: the two lexicographical_compare functions, from the headers of the C++ library. */
#include <new>
#include "types.h"
#include "vec.h"
class cObj;
class cEm00;
class cTaskWork { public: void exit(); void sleep(u16 frames); };
class cScenario {
public:
    int taskExec(void *func, void *arg, int no);
    void sleep(u16 frames) { m_pTask->sleep(frames); }
    void exit() { m_pTask->exit(); }
    u8 field_0x00[0x20];
    cTaskWork *m_pTask; /* 0x20 */
};
extern cScenario *g_Sce;
class cEmWrap {
public:
    cEmWrap(u8 no) { m_No = no; }
    int isDead();
    int GetVital();
    u8 m_No;
    void *m_pEm;
};
class cEmBase {
public:
    u8 field_0x00[0x2fe];
    u16 m_Id; /* 0x2FE */
    u8 field_0x300[0x614 - 0x300];
    u8 m_Dead; /* 0x614 */
    int checkDeadFlag();
};
class cNodeX { public: void *a; cNodeX *m_pNext; cEmBase *m_pObj; };
class cEmManage {
public:
    u8 field_0x00[0x500];
    cNodeX *m_pList; /* 0x500 */
    int DarkWorldCk();
    cEm00 *GetEm(u8 no);
};
extern cEmManage g_EmManage;
class cOm4f {
public:
    void setOpen(); void setOpenFix(); void setClose(); void setCloseFix();
    void setLock(bool); void setEventMode(bool); void setOpenCloseRot(f32, f32);
    int isOpen(); int isActive();
};
class cObjBaseArray { public: void *SearchOM(u64 id); };
extern cObjBaseArray objbaseArray;
enum eSceAt_id { ID4 = 4 };
enum eAreaHitType { HIT1 = 1 };
enum eAreaTrgType { TRG8 = 8 };
enum eActType { ACT14 = 14 };
enum eAreaType { AREA1 = 1 };
enum eScePriority { PRIO1 = 1 };
class cSceAtUnit {
public:
    void AtInit(eSceAt_id, eAreaHitType, eAreaTrgType, eActType);
    void AreaSet(cVec &pos, f32 a, f32 b, eAreaType type);
    void SetDisable(u8);
    u32 field_0x00;
    u8 field_0x04[0x5a];
    u16 m_Mess; /* 0x5E */
};
class cSceAtManager { public: void addUnitData(cSceAtUnit *, eScePriority, cObj *, short); };
extern cSceAtManager g_SceAt;
extern cVec ZeroVec;

enum eR6xx_Obj_Stat {
    R6XX_OBJ_OPEN,
    R6XX_OBJ_OPEN_FIX,
    R6XX_OBJ_CLOSE,
    R6XX_OBJ_CLOSE_FIX,
    R6XX_OBJ_LOCK,
    R6XX_OBJ_UNLOCK,
    R6XX_OBJ_EVENT_ON,
    R6XX_OBJ_EVENT_OFF
};

/* a message at an enemy, as long as it lives */
struct _R600_MESS_HIT {
    u8 m_EmNo;         /* 0x0 */
    u16 field_0x02;
    u16 m_MessNo;      /* 0x4 */
    cSceAtUnit m_Unit; /* 0x8 */
};

int checkDevil();
int getEmNum();

static inline u8 isEmId(int id)
{
    if (id < 0x200) {
        return 0;
    }
    return id < 0x300;
}

static inline u8 isDevilId(int id)
{
    if (id < 0x2a0) {
        return 0;
    }
    return id < 0x300;
}


static inline u64 makeOmName(const char *name) {
    u64 id = 0;
    for (int i = 0; i < 8 && name[i] != 0; i++) {
        id |= (s64)name[i] << (i * 8);
    }
    return id;
}

int isDeadEm(u32 no)
{
    cEmWrap em(no);

    return em.isDead();
}

void waitEmDead(cEmWrap *em, int num)
{
    while (1) {
        cEmWrap *p = em;
        int dead = 0;
        for (int i = 0; i < num; i++, p++) {
            if (p->isDead()) {
                dead++;
            }
        }
        if (dead >= num && !checkDevil()) {
            break;
        }
        g_Sce->sleep(1);
    }
}

int getLastedDie(cEmWrap *em, int num)
{
    u8 dead[num];
    int count = 0;
    int last = 0;

    for (int i = 0; i < num; i++) {
        dead[i] = 0;
    }
    while (1) {
        for (int i = 0; i < num; i++) {
            if (!dead[i] && em[i].isDead()) {
                dead[i] = 1;
                last = i;
                count++;
            }
        }
        if (count >= num) {
            break;
        }
        g_Sce->sleep(1);
    }
    return last;
}

void waitEmAllDead()
{
    while (checkDevil() || g_EmManage.DarkWorldCk() || getEmNum()) {
        g_Sce->sleep(1);
    }
}

void waitDevil()
{
    while (checkDevil() || g_EmManage.DarkWorldCk()) {
        g_Sce->sleep(1);
    }
}

int checkDevil()
{
    int num = 0;

    for (cNodeX *p = g_EmManage.m_pList; p; p = p->m_pNext) {
        cEmBase *em = p->m_pObj;
        if (em && isEmId(em->m_Id) && em->m_Dead == 1) {
            num++;
        }
    }
    return num;
}

int getEmNum()
{
    int num = 0;

    for (cNodeX *p = g_EmManage.m_pList; p; p = p->m_pNext) {
        cEmBase *em = p->m_pObj;
        if (em && isEmId(em->m_Id) && !isDevilId(em->m_Id) && !em->checkDeadFlag() && em->m_Id != 0x230 && em->m_Id != 0x231) {
            num++;
        }
    }
    return num;
}

void r6xx_setLever(const char *name, eR6xx_Obj_Stat stat, f32 open, f32 close)
{
    cOm4f *om = (cOm4f *)objbaseArray.SearchOM(makeOmName(name));

    if (om) {
        if (open != -999.9f && close != -999.9f) {
            om->setOpenCloseRot(open, close);
        }
        switch (stat) {
        case R6XX_OBJ_OPEN:
            om->setOpen();
            break;
        case R6XX_OBJ_OPEN_FIX:
            om->setOpenFix();
            break;
        case R6XX_OBJ_CLOSE:
            om->setClose();
            break;
        case R6XX_OBJ_CLOSE_FIX:
            om->setCloseFix();
            break;
        case R6XX_OBJ_LOCK:
            om->setLock(true);
            break;
        case R6XX_OBJ_UNLOCK:
            om->setLock(false);
            break;
        case R6XX_OBJ_EVENT_ON:
            om->setEventMode(true);
            break;
        case R6XX_OBJ_EVENT_OFF:
            om->setEventMode(false);
            break;
        }
    }
}

int r6xx_isOpenLever(const char *name)
{
    cOm4f *om = (cOm4f *)objbaseArray.SearchOM(makeOmName(name));

    if (!om) {
        return 0;
    }
    return om->isOpen();
}

int r6xx_isActiveLever(const char *name)
{
    cOm4f *om = (cOm4f *)objbaseArray.SearchOM(makeOmName(name));

    if (!om) {
        return 0;
    }
    return om->isActive();
}

static void taskHmMess(_R600_MESS_HIT *hit);

void setHmMess(_R600_MESS_HIT *hit)
{
    cEmWrap em(hit->m_EmNo);
    cVec pos(ZeroVec);

    hit->m_Unit.AtInit(ID4, HIT1, TRG8, ACT14);
    hit->m_Unit.AreaSet(pos, 2.0f, 2.0f, AREA1);
    hit->m_Unit.m_Mess = hit->m_MessNo;
    g_SceAt.addUnitData(&hit->m_Unit, PRIO1, (cObj *)g_EmManage.GetEm(em.m_No), -1);
    g_Sce->taskExec((void *)taskHmMess, hit, -1);
}

static void taskHmMess(_R600_MESS_HIT *hit)
{
    cEmWrap em(hit->m_EmNo);

    while (em.GetVital() > 0) {
        g_Sce->sleep(1);
    }
    hit->m_Unit.SetDisable(0);
    g_Sce->exit();
}
