/* The data files of the stages. */
#ifndef STAGEDATA_H
#define STAGEDATA_H

#include "types.h"
#include "vec.h"

class cHeap;

/* the part with this name in a file that begins with the number, the offsets and the names of its parts; no: how many of the same name to skip. 0: there is none */
u32 *SearchData(u32 *data, const char *name, u32 no);
/* the same for a part that has one of the two names. GUESS: the name */
u32 *SearchData2(u32 *data, const u32 *name0, const u32 *name1, u32 no);
u32 *SearchCameraData(const char *name);

/* where the player was at the check point. GUESS: the names of the type and of the functions */
struct CHECK_POINT {
    CHECK_POINT() {}

    f32 m_Pos[3];      /* 0x00 */
    f32 m_Ang[3];      /* 0x0C */
    f32 m_HeatGage;    /* 0x18 */
    f32 m_HeatGageMax; /* 0x1C */
};

extern CHECK_POINT CheckPoint;

/* the file of the room. GUESS: the names */
struct ROOM_FILE {
    u32 *m_pData; /* 0x0 */
    u32 m_Size;   /* 0x4 */
};

extern ROOM_FILE RoomFile;

void initStageData(); /* for a new game. GUESS: the name */
void loadRoomFile(); /* also to cSys::m_pRoomData. GUESS: the name */

void saveCheckPoint(const cVec *pos, const cVec *ang); /* 0: those of the player */
void loadCheckPoint();

void createPlayer(); /* GUESS: the names of these three */
void placePlayer();  /* where cSys::m_NextPos says, down on the ground */
void setPlayerPos(const cVec &pos, f32 angY);

/* blocks of the heaps; without a heap: from the default one */
void *MemAlloc(u32 size);
void *MemAlloc(u32 size, u32 align);
void *MemAlloc(u32 size, u32 align, cHeap &heap);
void MemFree(void *p);
void MemFree(void *p, cHeap &heap);

/* Lines and areas on the screen; color: 0xAARRGGBB. GUESS: the names */
void DrawLine(s16 x0, s16 y0, s16 x1, s16 y1, u32 color, u32 z);
void DrawLines(s16 (*pos)[2], s16 num, u32 color, u32 z);
void DrawRect(s16 (*pos)[2], u32 color, u32 z);
u32 swapRedBlue(u32 color);

#endif
