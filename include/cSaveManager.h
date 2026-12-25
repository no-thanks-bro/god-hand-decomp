/* The state of the game at the last check point. */
#ifndef CSAVEMANAGER_H
#define CSAVEMANAGER_H

#include "types.h"
#include "vec.h"

class cSaveManager {
public:
    void stageClear();
    void restartGame(); /* a new game after the end of the last one, some values stay */
    void execSave();
    void execLoad();
    void setCheckPoint(bool a, const cVec *pos, const cVec *ang); /* pos 0: where the player is */
    void getCheckPoint(bool a);

    u8 field_0x0000[0xB100]; /* 0x0000 */
};

extern cSaveManager *g_SaveManager;
inline cSaveManager *&SaveManager() { return g_SaveManager; }

#endif
