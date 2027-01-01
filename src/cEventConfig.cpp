#include <new>

#include "cEventConfig.h"

/* GUESS: the name; the settings of the scenes, by their numbers */
EVENT_CONFIG EventConfigTbl[256] = {
    {0xFFFF, {0}, 0, 0},                                                                                              /* 0x00 */
    {0x1000, {0}, cEventConfig::START_BLACK, event01Init},                                                            /* 0x01 */
    {0x1000, {0}, cEventConfig::START_BLACK | cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, event02Init}, /* 0x02 */
    {0x1000, {0}, cEventConfig::START_BLACK | cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, event03Init}, /* 0x03 */
    {0x1000, {0}, cEventConfig::START_BLACK | cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, 0},           /* 0x04 */
    {0x1000, {0}, cEventConfig::START_BLACK | cEventConfig::EFFECT_MOVE, 0},                                          /* 0x05 */
    {0x1002, {0}, cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, 0},                                       /* 0x06 */
    {0x1001, {0}, cEventConfig::START_BLACK | cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, 0},           /* 0x07 */
    {0x1001, {0}, cEventConfig::START_BLACK | cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, 0},           /* 0x08 */
    {0x1000, {0}, cEventConfig::START_BLACK, 0},                                                                      /* 0x09 */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0x1001, {0}, cEventConfig::QUIT_KEEP_FADE, 0},                                                         /* 0x10 */
    {0x1002, {0}, cEventConfig::START_BLACK | cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, 0}, /* 0x11 */
    {0x1002, {0}, cEventConfig::START_BLACK | cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, 0}, /* 0x12 */
    {0x1002, {0}, cEventConfig::START_BLACK | cEventConfig::EFFECT_MOVE, 0},                                /* 0x13 */
    {0x1003, {0}, cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, 0},                             /* 0x14 */
    {0x1003, {0}, cEventConfig::START_BLACK | cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, 0}, /* 0x15 */
    {0x1000, {0}, cEventConfig::START_BLACK | cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, 0}, /* 0x16 */
    {0x1000, {0}, cEventConfig::START_BLACK | cEventConfig::EFFECT_MOVE, 0},                                /* 0x17 */
    {0x1001, {0}, cEventConfig::EFFECT_MOVE | cEventConfig::QUIT_NO_ENEMY, 0},                              /* 0x18 */
    {0x1004, {0}, cEventConfig::START_BLACK | cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, 0}, /* 0x19 */
    {0x1002, {0}, cEventConfig::START_BLACK | cEventConfig::KEEP_EM_DATA, 0},                               /* 0x1A */
    {0x1003, {0}, cEventConfig::KEEP_ROOM | cEventConfig::EFFECT_MOVE, 0},                                  /* 0x1B */
    {0x1004, {0}, cEventConfig::KEEP_ROOM | cEventConfig::EFFECT_MOVE, 0},                                  /* 0x1C */
    {0xFFFF, {0}, 0, 0},
    {0x1003, {0}, cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, 0},                              /* 0x1E */
    {0x1001, {0}, cEventConfig::KEEP_ROOM | cEventConfig::EFFECT_MOVE, 0},                                   /* 0x1F */
    {0x1000, {0}, cEventConfig::START_BLACK | cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, 0},  /* 0x20 */
    {0x1000, {0}, cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, event21Init},                      /* 0x21 */
    {0x1001, {0}, cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, 0}, /* 0x22 */
    {0x1005, {0}, cEventConfig::START_BLACK | cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, 0},  /* 0x23 */
    {0x1002, {0}, cEventConfig::START_BLACK | cEventConfig::QUIT_KEEP_FADE, 0},                              /* 0x24 */
    {0x1000, {0}, cEventConfig::START_BLACK, 0},                                                             /* 0x25 */
    {0x1001, {0}, cEventConfig::QUIT_KEEP_FADE, 0},                                                          /* 0x26 */
    {0x1006, {0}, cEventConfig::START_BLACK | cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, 0},  /* 0x27 */
    {0x1003, {0}, cEventConfig::START_BLACK | cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, 0},  /* 0x28 */
    {0x1000, {0}, cEventConfig::START_BLACK | cEventConfig::EFFECT_MOVE, 0},                                 /* 0x29 */
    {0x1000, {0}, cEventConfig::START_BLACK | cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, 0},    /* 0x2A */
    {0x1001, {0}, cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA | cEventConfig::QUIT_NO_ENEMY, 0},  /* 0x2B */
    {0x1003, {0}, cEventConfig::KEEP_ROOM | cEventConfig::START_BLACK | cEventConfig::EFFECT_MOVE, 0},       /* 0x2C */
    {0x1004, {0}, cEventConfig::KEEP_ROOM | cEventConfig::EFFECT_MOVE, 0},                                   /* 0x2D */
    {0x1005, {0}, cEventConfig::KEEP_ROOM | cEventConfig::EFFECT_MOVE, 0},                                   /* 0x2E */
    {0xFFFF, {0}, 0, 0},
    {0x1001, {0}, cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, 0},            /* 0x30 */
    {0x1000, {0}, cEventConfig::EFFECT_MOVE, 0},                                           /* 0x31 */
    {0x1000, {0}, 0, event32Init},                                                         /* 0x32 */
    {0x1000, {0}, cEventConfig::START_BLACK | cEventConfig::EFFECT_MOVE, event33Init},     /* 0x33 */
    {0x1001, {0}, cEventConfig::QUIT_NO_FADE | cEventConfig::QUIT_KEEP_FADE, event34Init}, /* 0x34 */
    {0xFFFF, {0}, 0, 0},
    {0x1000, {0}, cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, 0},                                /* 0x36 */
    {0x1001, {0}, cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, 0}, /* 0x37 */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0x1002, {0}, cEventConfig::START_BLACK | cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, 0}, /* 0x3A */
    {0x1002, {0}, cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, 0},                             /* 0x3B */
    {0x1003, {0}, cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, 0},                             /* 0x3C */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0x1000, {0}, cEventConfig::START_BLACK | cEventConfig::EFFECT_MOVE, 0}, /* 0x40 */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0x1000, {0}, cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, 0},             /* 0x4A */
    {0x1001, {0}, cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, 0},             /* 0x4B */
    {0x1000, {0}, cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, event4cInit}, /* 0x4C */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0}, /* 0x50 */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0x1000, {0}, cEventConfig::START_BLACK | cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, 0},    /* 0x5A */
    {0x1001, {0}, cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, 0}, /* 0x5B */
    {0x1002, {0}, cEventConfig::START_BLACK | cEventConfig::KEEP_EM_DATA, 0},                                /* 0x5C */
    {0x1000, {0}, cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, 0},                                /* 0x5D */
    {0x1001, {0}, cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, event5eInit},                      /* 0x5E */
    {0x1002, {0}, cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, 0},                                /* 0x5F */
    {0x1000, {0}, cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, event60Init},                      /* 0x60 */
    {0x1001, {0}, cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, event61Init},                      /* 0x61 */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0x1002, {0}, cEventConfig::START_BLACK | cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, 0}, /* 0x6B */
    {0x1007, {0}, cEventConfig::START_BLACK | cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, 0}, /* 0x6C */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0x1008, {0}, cEventConfig::QUIT_KEEP_FADE | cEventConfig::EFFECT_MOVE, 0}, /* 0x6F */
    {0xFFFF, {0}, 0, 0},                                                        /* 0x70 */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0x1000, {0}, cEventConfig::START_BLACK | cEventConfig::KEEP_EM_DATA, 0}, /* 0x7A */
    {0x1001, {0}, cEventConfig::QUIT_NO_FADE_IN, event7bInit},                /* 0x7B */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0}, /* 0x80 */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0x1001, {0}, cEventConfig::KEEP_ROOM, event8aInit},                                                  /* 0x8A */
    {0x1000, {0}, cEventConfig::START_BLACK | cEventConfig::EFFECT_MOVE | cEventConfig::KEEP_EM_DATA, 0}, /* 0x8B */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0}, /* 0x90 */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, cEventConfig::KEEP_ROOM, 0}, /* 0x99 */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0x1000, {0}, cEventConfig::START_BLACK, 0},                             /* 0xA0 */
    {0x1001, {0}, cEventConfig::START_BLACK | cEventConfig::EFFECT_MOVE, 0}, /* 0xA1 */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0}, /* 0xB0 */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0}, /* 0xC0 */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0}, /* 0xD0 */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0}, /* 0xE0 */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0}, /* 0xF0 */
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, 0, 0},
    {0xFFFF, {0}, cEventConfig::START_BLACK, 0} /* 0xFF */
};

cEventConfig EventConfig;

void cEventConfig::setEventNo(int no) {
    m_pConfig = &EventConfigTbl[no];
    m_Flag = m_pConfig->m_Flag;
}
