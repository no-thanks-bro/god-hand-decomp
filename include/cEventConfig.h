/* What is special about a scene: a row of a table, found by the number of the scene. */
#ifndef CEVENTCONFIG_H
#define CEVENTCONFIG_H

#include "types.h"

/* the settings of one scene */
struct EVENT_CONFIG {
    u16 m_MessNo;       /* 0x0 0xFFFF: no text */
    u8 field_0x02[0x2]; /* 0x2 */
    int m_Flag;         /* 0x4 cEventConfig::eFlag */
    void (*m_pInit)();  /* 0x8 called at the start, may be 0 */
};

class cEventConfig {
public:
    /* m_Flag; GUESS: the names */
    enum eFlag {
        KEEP_ROOM = 1 << 0,      /* the enemies and their data stay, the picture behind too */
        START_NO_FADE = 1 << 1,  /* it begins at once */
        START_NO_FADE2 = 1 << 2,
        START_BLACK = 1 << 3,    /* it begins with a black picture */
        QUIT_NO_FADE = 1 << 4,   /* it only fades out when it is skipped */
        QUIT_NO_FADE_IN = 1 << 5, /* the room stays dark behind the scene */
        QUIT_KEEP_FADE = 1 << 6, /* the picture stays as it is behind the scene, no sign of loading */
        QUIT_KEEP_CAMERA = 1 << 7, /* GUESS: the camera stays where the scene left it */
        KEEP_FILTER = 1 << 8,    /* the filter of the picture stays as the scene left it */
        EFFECT_MOVE = 1 << 9,    /* cSys::FLAG5E4_EFFECT_MOVE: the effects of the scene move */
        KEEP_EM_DATA = 1 << 10,  /* the data of the enemies stays */
        QUIT_NO_ENEMY = 1 << 11  /* the enemies do not come back */
    };

    void setEventNo(int no);
    bool flagCk(eFlag flag) const { return (m_Flag & flag) != 0; }

    EVENT_CONFIG *m_pConfig; /* 0x0 */
    int m_Flag;              /* 0x4 eFlag */
};

extern cEventConfig EventConfig;

/* m_pInit of the scenes, by their numbers */
void event01Init();
void event02Init();
void event03Init();
void event21Init();
void event32Init();
void event33Init();
void event34Init();
void event4cInit();
void event5eInit();
void event60Init();
void event61Init();
void event7bInit();
void event8aInit();

#endif
