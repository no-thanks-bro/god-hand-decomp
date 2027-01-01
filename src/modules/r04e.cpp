#include <new>

#include "cCockpit.h"
#include "cCoreSave.h"
#include "classFADE.h"
#include "ColiseumBattle.h"
#include "cScenario.h"

/* the arena */
class cR04e : public ColiseumBattle {
};

static cR04e *pRoom;
inline cR04e *&Room() { return pRoom; }

void R04e_ExecColiseum();

void R04eInit() {
    Room() = new cR04e;
    getCockpit()->m_MiddleBoss.roomInit();
    getCockpit()->m_BossBar.roomInit();
    if (CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM) {
        Sce()->taskExec(R04e_ExecColiseum, -1);
    }
}

void R04eMove() {
}

void R04e_ExecColiseum() {
    Room()->Initialize();
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 1);
    while (1) {
        Room()->Main();
        Sce()->sleep(1);
    }
}
