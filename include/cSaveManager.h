/* The state of the game at the last check point. */
#ifndef CSAVEMANAGER_H
#define CSAVEMANAGER_H

#include "types.h"
#include "cCoreSave.h"
#include "cRoomSave.h"
#include "stageData.h"
#include "vec.h"

/* The memory card gets the whole object. */
class cSaveManager {
public:
    void systemInit();
    void stageClear();
    void roomInit();
    /* The next four go back to the check point, but some values stay as they are now. */
    void continueGame(); /* after the end of the game */
    void endExtraGame();
    void endCasinoBattle();
    void endKurohukuBattle();
    void setCheckPoint(bool all, const cVec *pos, const cVec *ang); /* pos 0: where the player is */
    void getCheckPoint(bool all);
    void restartGame(); /* a new game after the end of the last one, some values stay */
    void execSave();
    void execLoad();

    CORE_SAVE m_Core;         /* 0x0000 */
    ROOM_SAVE_WORK m_Room;    /* 0x14A0 */
    CHECK_POINT m_CheckPoint; /* 0xB0D0 */
    /* size 0xB0F0 */
};

extern cSaveManager *g_SaveManager;
inline cSaveManager *&SaveManager() { return g_SaveManager; }

#endif
