#include <new>
#include <stl_algobase.h>

#include "cCollisionScroll.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cObj.h"
#include "cOmSub.h"
#include "cScenario.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "types.h"
#include "vec.h"

/* sounds of SE_BLK_ROOM. GUESS: the names */
enum {
    SE_SHUTTER = 0xBA
};

/* when three of the five enemies are dead, the shutter opens and one more comes */
class cR407 {
public:
    static void openShutter();
    static void checkEmSet();
};

static cR407 *pRoom;

void R407Init() {
    pRoom = new cR407;
    Sce()->taskExec(cR407::checkEmSet, -1);
}

void R407Move() {
}

void cR407::openShutter() {
    cObj *pShutter0 = scrArray.SearchScroll("shutter0");
    cObj *pShutter1 = scrArray.SearchScroll("shutter1");
    if (!pShutter0 || !pShutter1) {
        Sce()->exit();
    }
    cVec move0(0.0f, 3.0f, 0.0f);
    cVec move1(0.0f, 1.5f, 0.0f);
    Snd.SeCall(SE_BLK_ROOM, SE_SHUTTER, *pShutter0, 0, 0, 0, 0);
    cOmSub sub0;
    cOmSub sub1;
    sub0.initMove1_pos(pShutter0, -1, 45, move0, 0.2f, 0.2f);
    sub1.initMove1_pos(pShutter1, -1, 45, move1, 0.2f, 0.2f);
    while (1) {
        int moving0 = sub0.move();
        int moving1 = sub1.move();
        if (!moving0 && !moving1) {
            break;
        }
        Sce()->sleep(1);
    }
    g_CollScr.SetCollEnable("shutter", false);
    Sce()->exit();
}

void cR407::checkEmSet() {
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap em2(2);
    cEmWrap em3(3);
    cEmWrap em4(5);
    while (1) {
        u32 deadNum = 0;
        if (em0.isDead() == true) {
            deadNum++;
        }
        if (em1.isDead() == true) {
            deadNum++;
        }
        if (em2.isDead() == true) {
            deadNum++;
        }
        if (em3.isDead() == true) {
            deadNum++;
        }
        if (em4.isDead() == true) {
            deadNum++;
        }
        if (deadNum >= 3) {
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->taskExec(cR407::openShutter, -1);
    cEmWrap em5(4);
    g_EmSet.setEm(em5.m_No);
    Sce()->exit();
}
