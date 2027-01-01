#include <new>

#include "cCoreSave.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cMessage.h"
#include "cObjBaseArray.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "mtx.h"
#include "objId.h"
#include "stdio.h"
#include "types.h"
#include "vec.h"

/* the areas of the room */
enum {
    AT_ENEMIES = 2,
    AT_GOTO = 6,
    AT_CHECK_POINT = 11
};

/* the ways out of the room */
enum {
    JUMP_RETURN = 1, /* where the player comes out of r509 */
    JUMP_DOOR = 2
};

/* the same place as the room r501, later: what was broken there stays broken */
class cR503 {
public:
    cR503();
    void Move();
    static void NpcTask();
    static void Trig2Task();
    static void DoorTask(cR503 *pRoom);
    static void Trig6Task();
    static void KeyTask();
};

enum {
    ROOM_FLAG_DOOR_OPEN = 0x80000000, /* the key was used */
    ROOM_FLAG_ENEMIES = 0x40000000,   /* the three enemies behind the key have appeared */
    ROOM_FLAG_CHECK_POINT = 0x20000000
};

static cR503 *pRoom;

void RestoreBrokenOm(u16 room);

void R503PreInit() {
    RestoreBrokenOm(0x501);
    cMatrix mtx;
    cVec pos(-17.73f, 0.0f, -91.1f);
    cVec rot(0.0f, PI / 6.0f, 0.0f);
    cVec scale(*(const cVec *)V1111);
    MtxInitCoord(mtx, pos, rot, scale, 0);
    CoreSave.translateSaveItem(0x503, 0x501, mtx);
}

void R503Init() {
    pRoom = new cR503;
}

void R503Move() {
    if (pRoom) {
        pRoom->Move();
    }
}

cR503::cR503() {
    Sce()->taskExec(NpcTask, -1);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CHECK_POINT)) {
        Sce()->taskExec(KeyTask, -1);
    }
    Sce()->taskExec(Trig2Task, -1);
    g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_RETURN));
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_DOOR_OPEN)) {
        g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_DOOR), -1, (void *)DoorTask, this, AREA_TRG_NONE);
    }
    Sce()->taskExec(Trig6Task, -1);
}

void cR503::Move() {
}

void cR503::NpcTask() {
    if (!(CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_R501_NO_NPC)) {
        cEmWrap npc(22);
        g_EmSet.setEm(npc.m_No);
        npc.setDropItem(OBJ_ID_ITEM_LIFE_3D0);
        npc.SetEscPos(cVec(-26.3f, 1.07f, -82.0f));
        npc.StartEscape();
    }
    Sce()->exit();
}

void cR503::Trig2Task() {
    static cVec pos[4] = {
        cVec(-31.93f, 1.9f, -23.23f), /* not used */
        cVec(-28.7f, 1.97f, -22.22f),
        cVec(-33.2f, 1.97f, -15.93f),
        cVec(-22.88f, 1.97f, -19.19f)
    };
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_ENEMIES)) {
        while (g_SceAt.isHit(AT_ENEMIES, SCE_HIT_IN) != true || CoreSave.getKeyNum() <= 0) {
            Sce()->sleep(1);
        }
        Sce()->waitEventStartOk();
        Sce()->startSoftEvent(SOFT_EVENT_0);
        cEmWrap em3(3);
        cEmWrap em4(4);
        cEmWrap em5(5);
        Sce()->setCam("A00");
        Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
        g_EmSet.setEm(em3.m_No);
        g_EmSet.setEm(em4.m_No);
        g_EmSet.setEm(em5.m_No);
        Sce()->sleep(5);
        g_EmSet.updateSetDataPos(4, pos[2]);
        g_EmSet.updateSetDataFlag(4, 0);
        em4.SetKeepPos(pos[2]);
        em4.setGoto(pos[2], EM00_GOTO_4, 0, EM00_GOTO_NO_LIMIT);
        Sce()->sleep(12);
        g_EmSet.updateSetDataPos(3, pos[1]);
        g_EmSet.updateSetDataFlag(3, 0);
        em3.SetKeepPos(pos[1]);
        em3.setGoto(pos[1], EM00_GOTO_4, 0, EM00_GOTO_NO_LIMIT);
        Sce()->sleep(12);
        g_EmSet.updateSetDataPos(5, pos[3]);
        g_EmSet.updateSetDataFlag(5, 0);
        em5.SetKeepPos(pos[3]);
        em5.setGoto(pos[3], EM00_GOTO_4, 0, EM00_GOTO_NO_LIMIT);
        Sce()->waitCam();
        Sce()->endSoftEvent();
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_ENEMIES;
        g_EmSet.updateSetDataAppPattern(3, 0);
        g_EmSet.updateSetDataAppPattern(4, 0);
        g_EmSet.updateSetDataAppPattern(5, 0);
    }
    Sce()->exit();
}

void cR503::DoorTask(cR503 *pRoom) {
    if (CoreSave.getKeyNum() > 0) {
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_DOOR_OPEN;
        CoreSave.setKeyNum(0);
        Snd.SeCall(SE_BLK_ROOM, SE_ROOM_UNLOCK, -1, -1, 0, 0);
        Sce()->execUpCut(cMessage::TEXT_UNLOCKED, (const char *)0, false, 0, 1);
        g_SceAt.AtDataReset(g_SceAt.getJumpPointAt(JUMP_DOOR));
    } else {
        Sce()->execUpCut(cMessage::TEXT_LOCKED, (const char *)0, false, 0, 1);
    }
    Sce()->exit();
}

void cR503::Trig6Task() {
    while (g_SceAt.isHit(AT_GOTO, SCE_HIT_IN) != true) {
        Sce()->sleep(1);
    }
    cEmWrap em0(0);
    cEmWrap em1(1);
    em0.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    em1.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    em0.SetKeepPos(cVec(-22.75f, 1.87f, -57.19f));
    em1.SetKeepPos(cVec(-21.78f, 1.87f, -58.29f));
    Sce()->exit();
}

void cR503::KeyTask() {
    while (g_SceAt.isHit(AT_CHECK_POINT, SCE_HIT_IN) != true) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CHECK_POINT;
    cVec pos(-53.35f, 7.21f, -30.07f);
    cVec rot(0.0f, RAD(107.0f), 0.0f);
    SaveManager()->setCheckPoint(true, &pos, &rot);
    Sce()->exit();
}

void RestoreBrokenOm(u16 room) {
    char name[256];
    for (int i = 1; i < 28; i++) {
        sprintf(name, "RelOM%02d", i);
        u64 id = nameToU64(name);
        if (Sce()->isOmBreak(room, id)) {
            Sce()->setOmBreak(id);
        }
    }
}
