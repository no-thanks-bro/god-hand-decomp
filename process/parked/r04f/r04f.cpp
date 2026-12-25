/* r04f, whole file: 4 of 5 functions match. Waits for headers: what stands between the two marks are stand-ins, put the #includes of the
   owners' headers in their place (process/leads/rooms.md, last section), and move the file to src/modules/.
   getEmNum is the one of r043: see process/parked/r043/r043.cpp. */
#include <new>

#include "types.h"
#include "bit.h"
#include "cGameObj.h"
#include "cHeap.h"
#include "cObj.h"
#include "cScenario.h"
#include "Sys.h"

/* stand-ins: begin */
struct CasinoWork { u32 m_Flag; u8 f[0x3C]; };
extern CasinoWork g_CasinoWork;
class cCockScroll { public: void OnScroll(u16 no, u16 a); u8 f[0x110]; };
class cCockBossBar { public: void roomInit(); u8 f[0xD0]; };
class cCockMiddleBoss { public: void roomInit(); u8 field_0x000[0x90]; u32 m_Flag; u8 f[0x2FC]; };
class cCockLastBossBar { public: void roomInit(); u8 f[0xD0]; };
class cCockpit {
public:
    u8 field_0x0000[0x1CB0];
    cCockScroll m_Scroll;
    cCockBossBar m_BossBar;
    cCockMiddleBoss m_MiddleBoss;
    cCockLastBossBar m_LastBossBar;
};
extern cCockpit *Cockpit;
class cCollisionScroll { public: void SetLayerCollEnable(u8 layer, bool on); u8 f[0x40]; };
extern cCollisionScroll g_CollScr;
class cMatrix;
struct CORE_SAVE { u8 field_0x00[0x14]; u32 m_Flag; };
class cCoreSave {
public:
    void addGodItem(u8 no);
    void addKillEmNum();
    int GetOliviaCostumeNo();
    void setCostumeNo(u8 no);
    void translateSaveItem(u16 from, u16 to, const cMatrix &mtx);
    CORE_SAVE *m_pSave;
};
extern cCoreSave CoreSave;
class cDataManager { public: int loadWait(eObjId id, cHeap &heap, bool a); u8 f[0x40]; };
extern cDataManager g_DataManager;
extern cHeap RoomHeap;
class cEmBase : public cObj { public: bool checkDeadFlag(); };
class cEm00 : public cEmBase { public: void setEm65Separate(); };
struct EM_NODE { int field_0x00; EM_NODE *m_pNext; cEmBase *m_pEm; };
class cEmManage {
public:
    cEm00 *GetEm(u8 no);
    u8 field_0x000[0x500];
    EM_NODE *m_pList;
    u8 field_0x504[0xB1];
    u8 field_0x5b5;
};
extern cEmManage g_EmManage;
class cPlBase : public cGameObj { public: void setHp(s16 hp) { if (hp >= m_HpMax) { m_Hp = m_HpMax; } else { m_Hp = hp; } } };
cPlBase *Getplayer();
class classFADE {
public:
    void start(u32 a, u32 frames, u32 b, u32 color, u32 c, u32 d);
    u8 field_0x00[0x28];
};
extern classFADE Fade;
class ColiseumBattle {
public:
    ColiseumBattle();
    void Initialize();
    void Main();
    void PlCtrlOff(bool off);
    u8 field_0x000[0xCE0];
};
inline bool bitCk(const u32 *flag, int no) { return (flag[no >> 5] & (1 << (no & 31))) != 0; }
void KeyStop();
void Set_bg_mode(u32 a, u8 r, u8 g, u8 b);
void displayScrollLayer(u32 layer, bool on);
/* stand-ins: end */

enum {
    CORE_FLAG_COLISEUM = 0x4000000 /* GUESS: a battle of the arena is on */
};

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
    Cockpit->m_MiddleBoss.roomInit();
    Cockpit->m_BossBar.roomInit();
    if (CoreSave.m_pSave->m_Flag & CORE_FLAG_COLISEUM) {
        cR04f *room = Room();
        g_EmManage.field_0x5b5 = 1;
        room->PlCtrlOff(true);
        g_DataManager.loadWait((eObjId)0x3b3, RoomHeap, true);
        Sce()->taskExec(R04f_ExecColiseum, -1);
    } else {
        g_CollScr.SetLayerCollEnable(1, false);
        g_CollScr.SetLayerCollEnable(2, false);
        g_CollScr.SetLayerCollEnable(3, false);
        g_CollScr.SetLayerCollEnable(4, false);
        g_CollScr.SetLayerCollEnable(5, false);
        g_CollScr.SetLayerCollEnable(6, false);
        displayScrollLayer(4, false);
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
        g_CasinoWork.m_Flag |= 0x10;
        Sce()->endKurohukuBattle();
    }
    Sce()->exit();
}

static inline u8 isEmId(int id) {
    if (id < 0x200) {
        return 0;
    }
    return id < 0x300;
}

static inline u8 isDevilId(int id) {
    if (id < 0x2a0) {
        return 0;
    }
    return id < 0x300;
}

static inline bool isAlive(cEmBase *em) {
    return !em->checkDeadFlag();
}

static int getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_pList; p; p = p->m_pNext) {
        cEmBase *em = p->m_pEm;
        if (em && isEmId(em->m_Id) && !isDevilId(em->m_Id) && isAlive(em)) {
            num++;
        }
    }
    return num;
}

void R04f_ExecColiseum() {
    Room()->Initialize();
    Fade.start(0, 10, 0, 0xFF000000, 0, 1);
    while (1) {
        Room()->Main();
        Sce()->sleep(1);
    }
}
