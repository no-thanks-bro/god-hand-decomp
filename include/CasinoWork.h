/* The state of the casino and its arena. */
#ifndef CASINOWORK_H
#define CASINOWORK_H

#include "types.h"

/* GUESS: the names; the battle of the arena that was chosen */
struct COLISEUM_ENTRY {
    s16 m_No;            /* 0x00 */
    u8 field_0x02[0x2]; /* 0x02 */
    u32 field_0x04[9];   /* 0x04 */
};

class CasinoWork {
public:
    CasinoWork();
    COLISEUM_ENTRY getEntry() { return m_Entry; } /* GUESS: the name */
    void init();
    void SetWarmUpRoom(int vital, f32 heatGage, s16 levelPoint, u16 godItem); /* what ResetWarmUpRoom gives back */
    void ResetWarmUpRoom();

    u32 m_Flag;       /* 0x00 1: SetWarmUpRoom was called; 2, 4: cleared before a battle of the arena */
    int m_Vital;      /* 0x04 */
    f32 m_HeatGage;   /* 0x08 */
    s16 m_LevelPoint; /* 0x0C */
    u16 m_GodItem;    /* 0x0E */
    s16 field_0x10;   /* 0x10 */
    s16 field_0x12;   /* 0x12 */
    u32 field_0x14;   /* 0x14 */
    COLISEUM_ENTRY m_Entry; /* 0x18 */
};

extern CasinoWork g_CasinoWork;

#endif
