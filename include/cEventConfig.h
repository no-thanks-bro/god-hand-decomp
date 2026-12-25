/* What is special about a scene: a row of a table, found by the number of the scene. */
#ifndef CEVENTCONFIG_H
#define CEVENTCONFIG_H

#include "types.h"

struct EVENT_CONFIG; /* 12 bytes, the flags at 4 */

class cEventConfig {
public:
    /* the numbers of the bits; GUESS: the names */
    enum eFlag {
        KEEP_ROOM = 0,          /* the enemies and their data stay, the picture behind too */
        START_NO_FADE = 1,      /* it begins at once */
        START_NO_FADE2 = 2,
        START_BLACK = 3,        /* it begins with a black picture */
        SKIP_NO_FADE = 4,       /* no fading out when it is skipped */
        QUIT_KEEP_FADE = 6,     /* the picture stays as it is behind the scene, no sign of loading */
        KEEP_EM_DATA = 10,      /* the data of the enemies stays */
        QUIT_NO_ENEMY = 11      /* the enemies do not come back */
    };

    void setEventNo(int no);

    EVENT_CONFIG *m_pConfig; /* 0x0 */
    int m_Flag;              /* 0x4 */
};

extern cEventConfig EventConfig;

#endif
