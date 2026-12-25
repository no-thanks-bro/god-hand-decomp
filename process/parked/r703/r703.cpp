/* r703, complete: 5 of 5 functions match (try.py src/modules/r703.cpp --all --data), not yet linked in the build.
   Waits only for the headers: replace the declarations up to `extern cSnd Snd` by the #includes of the owners' headers, then put it into src/modules/.
   taskClear needs g_Sce as an object that holds the pointer (cScenarioPtr, our name); with `extern cScenario *g_Sce` it is 95.9%, class order: g_Sce is loaded too early.
   The other four match with both forms. */
#include <new>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

class cVec {
public:
    cVec(f32 vx, f32 vy, f32 vz) { x = vx; y = vy; z = vz; w = 1.0f; }

    f32 x, y, z, w;
} __attribute__((aligned(16)));

class cTaskWork {
public:
    void exit();
    void sleep(u16 frames);
};

class cScenario {
public:
    int taskExec(void (&func)(), int no);
    int isEventStartOk();
    void beginRoomJump(u16 room, const cVec &pos, f32 angY, u8 a, u32 b, u8 c);

    void sleep(u16 frames) { m_pTask->sleep(frames); }
    void exit() { m_pTask->exit(); }

    u8 field_0x00[0x20];
    cTaskWork *m_pTask; /* 0x20 */
};

struct ROOM_SAVE {
    u32 field_0x00;
    u32 m_Flag; /* 0x04 */
};

class cRoomSave {
public:
    u32 &getFree(u32 no);

    ROOM_SAVE *m_pSave; /* 0x00 */
};

class cSaveManager {
public:
    void setCheckPoint(bool a, const cVec *pos, const cVec *ang);
};

class cEvent {
public:
    void playStartWait(int no);
};

enum eBgmState { BGM_STATE_1 = 1 };

class cSnd {
public:
    void SetBgmState(eBgmState state);
};

class cCockMiddleBoss {
public:
    void roomInit();
};

class cCockpit {
public:
    u8 field_0x00[0x1e90];
    cCockMiddleBoss m_MiddleBoss; /* 0x1e90 */
};

class cEmWrap {
public:
    cEmWrap(u8 no) { m_No = no; }
    int isDead();

    u8 m_No;      /* 0x0 */
    void *m_pEm;  /* 0x4 */
};

extern cCockpit *Cockpit;
extern cRoomSave g_RoomSave;
class cScenarioPtr {
public:
    cScenario *operator->() { return m_p; }

    cScenario *m_p;
};

extern cScenarioPtr g_Sce;
extern cSaveManager *g_SaveManager;
extern cEvent Event;
extern cSnd Snd;

class cR703 {
};

enum {
    ROOM_FLAG_OPENING = 0x80000000, /* the opening scene was shown */
    ROOM_FLAG_CLEAR = 0x40000000
};

static cR703 *pRoom;

static void taskOpening();
static void taskClear();
static void taskBattle();

void R703Init() {
    pRoom = new cR703;
    Cockpit->m_MiddleBoss.roomInit();
    g_RoomSave.getFree(0) = 0;
    g_Sce->taskExec(taskOpening, -1);
}

void R703Move() {
}

static void taskOpening() {
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPENING) {
        g_Sce->taskExec(taskBattle, -1);
        g_Sce->exit();
    }
    while (!g_Sce->isEventStartOk()) {
        g_Sce->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPENING;
    Event.playStartWait(0x7a);
    g_SaveManager->setCheckPoint(false, 0, 0);
    g_Sce->taskExec(taskBattle, -1);
    g_Sce->exit();
}

static void taskClear() {
    while (!g_Sce->isEventStartOk()) {
        g_Sce->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CLEAR;
    g_Sce->beginRoomJump(0x701, cVec(0.0f, 0.02f, 142.0f), 3.1415927f, 0, 2, 0);
    g_Sce->exit();
}

static void taskBattle() {
    if (g_RoomSave.getFree(0)) {
        g_Sce->exit();
        return;
    }
    g_RoomSave.getFree(0) = 1;
    Snd.SetBgmState(BGM_STATE_1);
    g_Sce->sleep(1);
    cEmWrap boss(0);
    while (boss.isDead() != 1) {
        g_Sce->sleep(1);
    }
    g_Sce->sleep(30);
    g_Sce->taskExec(taskClear, -1);
    g_Sce->exit();
}
