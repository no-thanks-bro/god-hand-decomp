/* The data files of the stages. */
#ifndef STAGEDATA_H
#define STAGEDATA_H

#include "types.h"
#include "vec.h"

/* the part with this name in a file that begins with the number, the offsets and the names of its parts; no: how many of the same name to skip. 0: there is none */
u32 *SearchData(u32 *data, const char *name, u32 no);
u32 *SearchCameraData(const char *name);

/* where the player was at the check point. GUESS: the names of the type and of the functions */
struct CHECK_POINT {
    f32 m_Pos[3];      /* 0x00 */
    f32 m_Ang[3];      /* 0x0C */
    f32 m_HeatGage;    /* 0x18 */
    f32 m_HeatGageMax; /* 0x1C */
};

extern CHECK_POINT CheckPoint;

void saveCheckPoint(const cVec *pos, const cVec *ang); /* 0: those of the player */
void loadCheckPoint();

#endif
