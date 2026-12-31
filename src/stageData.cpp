#include <new>
#include <stdio.h>
#include <string.h>

#include "stageData.h"
#include "include_asm.h"
#include "Sys.h"
#include "cCamManager.h"
#include "cCollisionScroll.h"
#include "cDvd.h"
#include "cHeatSys.h"
#include "cTaskManager.h"
#include "cSubScr.h"
#include "dbObj.h"
#include "memory.h"
#include "mtx.h"
#include "pl00.h"
#include "pl01.h"

CHECK_POINT CheckPoint;
ROOM_FILE RoomFile;

/* does nothing */
void initStageData() {
}

void saveCheckPoint(const cVec *pos, const cVec *ang) {
    cPlBase *pl = Getplayer();
    if (pos == 0) {
        CheckPoint.m_Pos[0] = pl->m_pPos->x;
        CheckPoint.m_Pos[1] = pl->m_pPos->y;
        CheckPoint.m_Pos[2] = pl->m_pPos->z;
    } else {
        CheckPoint.m_Pos[0] = pos->x;
        CheckPoint.m_Pos[1] = pos->y;
        CheckPoint.m_Pos[2] = pos->z;
    }
    if (ang == 0) {
        CheckPoint.m_Ang[0] = pl->m_Rot.x;
        CheckPoint.m_Ang[1] = pl->m_Rot.y;
        CheckPoint.m_Ang[2] = pl->m_Rot.z;
    } else {
        CheckPoint.m_Ang[0] = ang->x;
        CheckPoint.m_Ang[1] = ang->y;
        CheckPoint.m_Ang[2] = ang->z;
    }
    CheckPoint.m_HeatGageMax = g_HeatSys.m_HeatGageMax;
    CheckPoint.m_HeatGage = g_HeatSys.m_HeatGage;
}

void loadCheckPoint() {
    cPlBase *pl = Getplayer();
    pl->m_pPos->x = CheckPoint.m_Pos[0];
    pl->m_pPos->y = CheckPoint.m_Pos[1];
    pl->m_pPos->z = CheckPoint.m_Pos[2];
    pl->m_PosOld.x = CheckPoint.m_Pos[0];
    pl->m_PosOld.y = CheckPoint.m_Pos[1];
    pl->m_PosOld.z = CheckPoint.m_Pos[2];
    pl->m_Rot.x = CheckPoint.m_Ang[0];
    pl->m_Rot.y = CheckPoint.m_Ang[1];
    pl->m_Rot.z = CheckPoint.m_Ang[2];
    g_HeatSys.SetHeatGageMax(CheckPoint.m_HeatGageMax);
    g_HeatSys.SetHeatGage(CheckPoint.m_HeatGage);
}

void createPlayer() {
    if (Sys.m_RoomNo != 0x20) {
        while (!bitCkTop(&Sys.m_Flag584, cSys::NO584_PL_BODY)) {
            GlobalTask.m_pTask->sleep(1);
        }
        Sys.m_pPlayer = (pl00 *)CreateObj(OBJ_ID_PL00, OBJ_ID_NONE);
        Sys.m_pPlayer->Initialize();
        placePlayer();
    } else {
        Sys.m_pPlayer = new pl00;
    }
}

void placePlayer() {
    cPlBase *pl = Getplayer();
    f32 angY = Sys.m_NextAngY;
    cVec pos(0.0f, 0.0f, 0.0f);
    pos.x = Sys.m_NextPos.x;
    pos.y = Sys.m_NextPos.y + 0.2f;
    pos.z = Sys.m_NextPos.z;
    bitOff(Sys.m_Flag58c, cSys::FLAG58C_FORCE_JUMP);
    Sys.m_Flag5e4[0] &= ~0x8000;
    if (angY < -PI && angY > PI) {
        angY = 0.0f;
    }
    if (Sys.m_RoomNo != 0x20) {
        cVec to(pos);
        to.y -= 5.0f;
        if (ChkLine(pos, to, &to, 0, 2, 0, 0, 0, 0, 0, 0, 0, true)) {
            pos.y = to.y;
        }
    }
    pl->m_pPos->x = pos.x;
    pl->m_pPos->y = pos.y;
    pl->m_pPos->z = pos.z;
    pl->m_Rot.y = angY;
    pl->m_Rot.x = 0.0f;
    pl->m_Rot.z = 0.0f;
    pl->m_PosOld.x = pos.x;
    pl->m_PosOld.y = pos.y;
    pl->m_PosOld.z = pos.z;
    pl->m_Mtx.m[3][0] = pos.x;
    pl->m_Mtx.m[3][1] = pos.y;
    pl->m_Mtx.m[3][2] = pos.z;
    pl->m_LocalMtx.m[3][0] = pos.x;
    pl->m_LocalMtx.m[3][1] = pos.y;
    pl->m_LocalMtx.m[3][2] = pos.z;
    MtxInitTransVec(pl->m_Mtx, *pl->m_pPos);
    MtxMulRotVec(pl->m_Mtx, pl->m_Mtx, pl->m_Rot, pl->m_RotOrder);
    pl->calcParts();
    CamManager.m_PlCamera.SetNormalZoomOutMode(0, false);
}

void setPlayerPos(const cVec &pos, f32 angY) {
    pl00 *pl = (pl00 *)Getplayer();
    pl->setPos(pos);
    pl->setRot(cVec(0.0f, angY, 0.0f));
    pl->m_LocalMtx.m[3][0] = pos.x;
    pl->m_LocalMtx.m[3][1] = pos.y;
    pl->m_LocalMtx.m[3][2] = pos.z;
    if (pl->m_pHair) {
        pl->m_pHair->m_ObjFlag |= cObj::CLOTH_RESET;
    }
}

void *MemAlloc(u32 size) { return _MemoryAlloc(size, 16, *DefalutHeap()); }

void *MemAlloc(u32 size, u32 align) { return _MemoryAlloc(size, align, *DefalutHeap()); }

void *MemAlloc(u32 size, u32 align, cHeap &heap) { return _MemoryAlloc(size, align, heap); }

void MemFree(void *p) {
    if (p) {
        cHeap::owner(p)->free(p);
    }
}

void MemFree(void *p, cHeap &heap) {
    if (p) {
        heap.free(p);
    }
}

/* it begins and ends at the first point; x1 and y1 are not used */
void DrawLine(s16 x0, s16 y0, s16 x1, s16 y1, u32 color, u32 z) {
    f32 pos[2][4];
    pos[0][0] = x0;
    pos[0][1] = y0;
    pos[0][2] = z;
    pos[0][3] = 1.0f;
    pos[1][0] = x0;
    pos[1][1] = y0;
    pos[1][2] = z;
    pos[1][3] = 1.0f;
    Draw_Line_sc(pos, 1, swapRedBlue(color), true);
}

u32 swapRedBlue(u32 color) {
    return (color & 0xFF000000) | ((color >> 16) & 0xFF) | (color & 0xFF00) | ((color & 0xFF) << 16);
}

void DrawLines(s16 (*pos)[2], s16 num, u32 color, u32 z) {
    f32 line[num][4];
    int i = num;
    f32(*p)[4] = line;
    do {
        (*p)[0] = (*pos)[0];
        (*p)[1] = (*pos)[1];
        (*p)[2] = z;
        (*p)[3] = 1.0f;
        pos++;
        p++;
    } while (--i);
    Draw_Line_sc(line, num - 1, swapRedBlue(color), true);
}

void DrawRect(s16 (*pos)[2], u32 color, u32 z) {
    f32 rect[4][4];
    int i = 4;
    f32(*p)[4] = rect;
    do {
        (*p)[0] = (*pos)[0];
        (*p)[1] = (*pos)[1];
        (*p)[2] = z + 65528.0f;
        (*p)[3] = 1.0f;
        pos++;
        p++;
    } while (--i);
    Draw_Poly_sc(rect, swapRedBlue(color));
}

void loadRoomFile() {
    char path[64];
    u32 size;
    sprintf(path, "st%x/r%x%02x.dat", Sys.m_Stage, Sys.m_Stage, Sys.m_Room);
    Dvd.CheckSleep(Dvd.ReadAllocSize(path, (void **)&Sys.m_pRoomData, RoomHeap, DVD_ID_NONE, &size, 0, 0));
    RoomFile.m_pData = Sys.m_pRoomData;
    RoomFile.m_Size = size;
}

u32 *SearchData(u32 *data, const char *name, u32 no) {
    if (data == 0) {
        return 0;
    }
    u32 num = data[0];
    u32 *pName = data + num;
    u32 count = 0;
    for (u32 i = 1; i <= num; i++) {
        pName++;
        if (strcmp((const char *)pName, name) == 0) {
            if (count++ == no) {
                return (u32 *)(data[i] + (u32)data);
            }
        }
    }
    return 0;
}

u32 *SearchData2(u32 *data, const u32 *name0, const u32 *name1, u32 no) {
    if (data == 0) {
        return 0;
    }
    u32 num = data[0];
    u32 *pName = data + num;
    u32 count = 0;
    for (u32 i = 1; i <= num; i++) {
        pName++;
        if (*pName == *name0 || *pName == *name1) {
            if (count == no) {
                return (u32 *)(data[i] + (u32)data);
            }
            count++;
        }
    }
    return 0;
}

u32 *SearchCameraData(const char *name) {
    u32 *data = SearchData(Sys.m_pRoomData, "CMP", 0);
    if (data == 0) {
        return 0;
    }
    return SearchData(data, name, 0);
}
