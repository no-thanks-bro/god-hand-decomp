/* What is special about a scene: a row of a table, found by the number of the scene. */
#ifndef CEVENTCONFIG_H
#define CEVENTCONFIG_H

#include "types.h"

/* the settings of one scene */
struct EVENT_CONFIG {
    u16 m_MessNo;       /* 0x0 0xFFFF: no text */
    u8 field_0x02[0x2]; /* 0x2 */
    int m_Flag;         /* 0x4 cEventConfig::eFlag */
    u8 field_0x08[0x4]; /* 0x8 */
};

class cEventConfig {
public:
    /* m_Flag; GUESS: the names */
    enum eFlag {
        KEEP_ROOM = 1 << 0,      /* the enemies and their data stay, the picture behind too */
        START_NO_FADE = 1 << 1,  /* it begins at once */
        START_NO_FADE2 = 1 << 2,
        START_BLACK = 1 << 3,    /* it begins with a black picture */
        SKIP_NO_FADE = 1 << 4,   /* no fading out when it is skipped */
        QUIT_KEEP_FADE = 1 << 6, /* the picture stays as it is behind the scene, no sign of loading */
        KEEP_FILTER = 1 << 8,    /* the filter of the picture stays as the scene left it */
        FLAG_0x200 = 1 << 9,     /* sets bit 26 of cSystem::m_Flag5e4 */
        KEEP_EM_DATA = 1 << 10,  /* the data of the enemies stays */
        QUIT_NO_ENEMY = 1 << 11  /* the enemies do not come back */
    };

    void setEventNo(int no);
    bool flagCk(eFlag flag) const { return (m_Flag & flag) != 0; }

    EVENT_CONFIG *m_pConfig; /* 0x0 */
    int m_Flag;              /* 0x4 eFlag */
};

extern cEventConfig EventConfig;

#endif
