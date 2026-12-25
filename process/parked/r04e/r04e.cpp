/* r04e, whole file: all 3 functions match (try.py --image r04e --all). Waits for headers: what stands between the two marks are stand-ins, put the #includes of the
   owners' headers in their place (process/leads/rooms.md, last section), and move the file to src/modules/. */
#include <new>

#include "cCockpit.h"
#include "cCoreSave.h"
#include "ColiseumBattle.h"
#include "cScenario.h"
#include "types.h"

/* stand-ins: begin */
class classFADE {
public:
    void start(u32 a, u32 frames, u32 b, u32 color, u32 c, u32 d);
    u8 field_0x00[0x28];
};
extern classFADE Fade;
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
    getCockpit()->m_MiddleBoss.roomInit();
    getCockpit()->m_BossBar.roomInit();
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
