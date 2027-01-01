/* The gauge that fills while the player fights, and the state in which it is used up. */
#ifndef CHEATSYS_H
#define CHEATSYS_H

#include "types.h"

class cHeatSys {
public:
    cHeatSys();
    virtual ~cHeatSys();
    void Initialize();
    void AddHeatGage(f32 value, u32 force); /* force: also while m_HeatMode is on */
    int SubHeatGage(f32 value, u32 isCkEmpty); /* isCkEmpty: gives 1 when the gauge has reached its lowest value */
    void UpdateHeatLv();
    int GetHeatLv(); /* 1: the gauge has reached m_HeatLvGage */
    void SetHeatGageMax(f32 value); /* takes it from the items of the player, not from value */
    void SetHeatGage(f32 value);
    void SetHeatLvGage(f32 value);
    f32 GetHeatGageRate(); /* 0 to 1 */
    void SetHeatMode(u8 mode);
    f32 GetHeatGageMin();
    /* GUESS: the names of these */
    int isHeatMode() { return m_HeatMode; }
    f32 getHeatGage() { return m_HeatGage; }
    f32 getHeatGageMax() { return m_HeatGageMax; }

    f32 m_HeatGageMax; /* 0x00 */
    f32 m_HeatGage;    /* 0x04 */
    f32 m_HeatGageMin; /* 0x08 m_HeatGage - m_HeatLvGage when the mode was set, at least 0 */
    f32 m_HeatLvGage;  /* 0x0C */
    u8 m_HeatMode;     /* 0x10 */
    int m_HeatLv;      /* 0x14 */
    /* 0x18: virtual table */
    /* size 0x1C */
};

extern cHeatSys g_HeatSys;

#endif
