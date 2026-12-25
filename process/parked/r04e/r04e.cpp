/* r04e, whole file: all 3 functions match (try.py --image r04e --all). Waits for headers: what stands between the two marks are stand-ins, put the #includes of the
   owners' headers in their place (process/leads/rooms.md, last section), and move the file to src/modules/. */
#include <new>

#include "types.h"
#include "cScenario.h"

/* stand-ins: begin */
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
/* stand-ins: end */

enum {
    CORE_FLAG_COLISEUM = 0x4000000 /* GUESS: a battle of the arena is on */
};

/* the arena */
class cR04e : public ColiseumBattle {
};

static cR04e *pRoom;
inline cR04e *&Room() { return pRoom; }

void R04e_ExecColiseum();

void R04eInit() {
    Room() = new cR04e;
    Cockpit->m_MiddleBoss.roomInit();
    Cockpit->m_BossBar.roomInit();
    if (CoreSave.m_pSave->m_Flag & CORE_FLAG_COLISEUM) {
        Sce()->taskExec(R04e_ExecColiseum, -1);
    }
}

void R04eMove() {
}

void R04e_ExecColiseum() {
    Room()->Initialize();
    Fade.start(0, 10, 0, 0xFF000000, 0, 1);
    while (1) {
        Room()->Main();
        Sce()->sleep(1);
    }
}
