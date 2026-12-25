/* The battles of the arena. */
#ifndef COLISEUMBATTLE_H
#define COLISEUMBATTLE_H

#include "types.h"
#include "vec.h"

class ColiseumBattle {
public:
    ColiseumBattle();
    void Initialize();
    void Main();
    void PlCtrlOff(bool off);

    int field_0x00;       /* 0x000 */
    int m_State;          /* 0x004 the number of the function that Main calls */
    int field_0x08;       /* 0x008 */
    int field_0x0c;       /* 0x00C */
    u8 field_0x10[0x44];  /* 0x010 */
    u32 field_0x54;       /* 0x054 */
    u8 field_0x58[0xB10]; /* 0x058 */
    s16 field_0xb68;      /* 0xB68 */
    s16 field_0xb6a;      /* 0xB6A */
    int field_0xb6c;      /* 0xB6C */
    u8 field_0xb70[0x4];  /* 0xB70 */
    s16 field_0xb74;      /* 0xB74 */
    s16 field_0xb76;      /* 0xB76 */
    s16 field_0xb78;      /* 0xB78 */
    u8 field_0xb7a[0x2];  /* 0xB7A */
    f32 field_0xb7c;      /* 0xB7C */
    s16 field_0xb80;      /* 0xB80 */
    u8 field_0xb82;       /* 0xB82 */
    u8 field_0xb83[0x1];  /* 0xB83 */
    int field_0xb84;      /* 0xB84 */
    int field_0xb88;      /* 0xB88 */
    int field_0xb8c;      /* 0xB8C */
    u8 field_0xb90[0x4];  /* 0xB90 */
    int field_0xb94;      /* 0xB94 */
    f32 m_Time;           /* 0xB98 what is left of the time, 30 for a second */
    u8 field_0xb9c[0x10]; /* 0xB9C */
    int field_0xbac;      /* 0xBAC */
    u8 field_0xbb0[0x20]; /* 0xBB0 */
    cVec field_0xbd0;      /* 0xBD0 */
    cVec field_0xbe0[8];   /* 0xBE0 */
    int field_0xc60[31];  /* 0xC60 */
    /* size 0xCE0 */
};

#endif
