/* What stands at the edge of the screen for the player: the vitality, the heat gauge, the god orbs, the level of the game. */
#ifndef CCOCKPLBAR_H
#define CCOCKPLBAR_H

#include "types.h"
#include "cCockBase.h"
#include "cIDBase.h"

class cCockPlBar : public cCockBase {
public:
    /* bits of m_Flag */
    enum {
        FLAG_HEAT_UP = 0x01000000,    /* the heat gauge got much at once */
        FLAG_HEAT_SE = 0x02000000,    /* its sound is played */
        FLAG_VITAL_25 = 0x04000000,   /* less than so many percent are left: the marks at the level are there */
        FLAG_VITAL_50 = 0x08000000,
        FLAG_VITAL_80 = 0x10000000,
        FLAG_LEVEL_CHANGE = 0x20000000, /* the old level goes away */
        FLAG_START = 0x40000000       /* the values of the player are known */
    };
    /* the parts of the picture */
    enum {
        WORK_VITAL = 1,
        WORK_VITAL_DAMAGE = 2, /* what was lost or won just now */
        WORK_HEAT = 3,
        WORK_VITAL_FRAME = 4,
        WORK_DAMAGE = 5,       /* these are played when the vitality changes */
        WORK_CHANGE = 6,
        WORK_VITAL_DAMAGE2 = 7,
        WORK_VITAL_END = 8,    /* at the right end of WORK_VITAL */
        WORK_HEAT_COLOR = 9,
        WORK_HEAT_MAX = 10,
        WORK_HEAT_LIGHT = 11,
        WORK_LEVEL = 12,       /* one for each of the four levels */
        WORK_HEAT_FRAME = 16,
        WORK_RECOVER = 17,
        WORK_NUM = 18
    };
    /* the parts of m_GodID */
    enum {
        GOD_WORK_ITEM = 0,     /* the god orbs that are there */
        GOD_WORK_REEL = 7,     /* GUESS: places for them */
        GOD_WORK_USE = 13,     /* an orb goes away */
        GOD_WORK_NUM = 19,
        GOD_ITEM_NUM = 6
    };
    /* the parts of m_LevelID */
    enum {
        LEVEL_WORK_MAX = 1,    /* in place of the number of the highest level */
        LEVEL_WORK_DAMAGE = 2,
        LEVEL_WORK_VITAL_80 = 3,
        LEVEL_WORK_VITAL_50 = 4,
        LEVEL_WORK_VITAL_25 = 5,
        LEVEL_WORK_NO = 6,
        LEVEL_WORK_CHANGE = 7,
        LEVEL_WORK_DOWN = 8,
        LEVEL_WORK_UP = 9,
        LEVEL_WORK_NUM = 12
    };

    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();
    void initData();

    u32 m_Flag;                              /* 0x090 */
    int m_Vital;                             /* 0x094 the one of the last frame */
    cIDWork *m_pWork[WORK_NUM];              /* 0x098 */
    cIDBase m_GodID;                         /* 0x0E0 */
    cIDWork *m_pGodWork[GOD_WORK_NUM];       /* 0x130 */
    u16 m_Level;                             /* 0x17C 0 to 3 */
    f32 field_0x180;                         /* 0x180 */
    cIDBase m_LevelID;                       /* 0x190 */
    cIDWork *m_pLevelWork[LEVEL_WORK_NUM];   /* 0x1E0 */
    cIDBase m_DangerID;                      /* 0x210 drawn while the vitality is low */
    u8 m_GodItemNum;                         /* 0x260 the one of the last frame */
    f32 m_HeatRate;                          /* 0x264 0 to 1 */
    f32 m_HeatRateDisp;                      /* 0x268 follows m_HeatRate */
    u8 field_0x26c;                          /* 0x26C */
    u8 field_0x26d;                          /* 0x26D */
    u8 m_HeatAlpha;                          /* 0x26E of WORK_HEAT_LIGHT, which goes up and down */
    u8 m_IsHeatAlphaUp;                      /* 0x26F */
    int m_HeatSe;                            /* 0x270 */
    /* size 0x280 */
};

#endif
