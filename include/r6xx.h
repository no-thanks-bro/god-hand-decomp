/* What the rooms of stage 6 share. */
#ifndef R6XX_H
#define R6XX_H

#include "types.h"
#include "cEmWrap.h"
#include "cSceAtManager.h"

/* what r6xx_setLever does with a lever */
enum eR6xx_Obj_Stat {
    R6XX_OBJ_OPEN,
    R6XX_OBJ_OPEN_FIX,
    R6XX_OBJ_CLOSE,
    R6XX_OBJ_CLOSE_FIX,
    R6XX_OBJ_LOCK,
    R6XX_OBJ_UNLOCK,
    R6XX_OBJ_EVENT_ON,
    R6XX_OBJ_EVENT_OFF
};

/* a message at an enemy, as long as it lives */
struct _R600_MESS_HIT {
    u8 m_EmNo;         /* 0x0 */
    u16 field_0x02;    /* 0x2 */
    u16 m_MessNo;      /* 0x4 */
    cSceAtUnit m_Unit; /* 0x8 */
};

#define R6XX_ROT_NONE -999.9f /* r6xx_setLever: the angles stay as they are */

int isDeadEm(u32 no);
void waitEmDead(cEmWrap *em, int num); /* all of these and all devils */
int getLastedDie(cEmWrap *em, int num); /* waits until all are dead; returns the place of the last one */
void waitEmAllDead();
void waitDevil();
int checkDevil(); /* the number of living devils */
int getEmNum();   /* the number of living enemies without devils */
void r6xx_setLever(const char *name, eR6xx_Obj_Stat stat, f32 open, f32 close);
int r6xx_isOpenLever(const char *name);
int r6xx_isActiveLever(const char *name);
void setHmMess(_R600_MESS_HIT *hit);

#endif
