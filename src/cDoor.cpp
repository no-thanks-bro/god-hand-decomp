#include <new>
#include "cDoor.h"
#include "cGame.h"
#include "cMessage.h"
#include "classFADE.h"
#include "cSceAtManager.h"
#include "cScenario.h"
#include "cSnd.h"
#include "cSubScr.h"
#include "cWorldTime.h"
#include "mtx.h"
#include "pl00.h"
#include "stageData.h"
#include "Sys.h"

cDoor Door;

/* where the player stands in the casino, by the place that was chosen on the map */
cVec CasinoPos[2] = { cVec(0.66f, 0.01f, -52.4f), cVec(-48.0f, 0.25f, -57.3f) };
f32 CasinoAng[2] = { -3.1241393f, -1.3264502f };

void cDoor::systemInit() {
}

void cDoor::roomInit() {
    m_Wait = 0;
}

void cDoor::move() {
    if (m_Wait != 0) {
        m_Wait--;
    }
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_DOOR_JUMP)) {
        jump();
    }
}

void cDoor::setDoorJump(u8 no, u8 kind, u32 flag, u8 isNoMap) {
    if (getJumpData(no, kind, flag, false, isNoMap) == 1) {
        setDoorJump();
    }
}

void cDoor::setRoomJump(u16 room, const cVec &pos, f32 angY, u8 kind, u32 flag, u8 isNoMap) {
    m_Jump.m_RoomNo = room == Sys.m_RoomNo ? ROOM_SAME : room;
    m_Jump.m_Pos[0] = pos.x;
    m_Jump.m_Pos[1] = pos.y;
    m_Jump.m_Pos[2] = pos.z;
    m_Jump.m_AngY = angY;
    m_Jump.m_DoorNo = 0xFF;
    m_Jump.m_Kind = kind;
    m_Jump.m_Flag = flag;
    m_IsNoMap = isNoMap;
    setDoorJump();
}

void cDoor::setJump(u16 room, const cVec &pos, f32 angY, u8 kind, u32 flag, u8 isNoMap) {
    m_Jump.m_RoomNo = room;
    m_Jump.m_Pos[0] = pos.x;
    m_Jump.m_Pos[1] = pos.y;
    m_Jump.m_Pos[2] = pos.z;
    m_Jump.m_AngY = angY;
    m_Jump.m_DoorNo = 0xFF;
    m_Jump.m_Kind = kind;
    m_Jump.m_Flag = flag;
    m_IsNoMap = isNoMap;
    setDoorJump();
}

void cDoor::setDoorJump() {
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_DOOR_JUMP)) {
        return;
    }
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_KEEP_LOADING)) {
        bitOff(&Sys.m_Flag584, cSys::FLAG584_KEEP_LOADING);
    } else {
        Message->closeAll();
    }
    if (m_Jump.m_Flag & DOOR_FADE_WHITE) {
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xA0A0A0, 0x80A0A0A0, 30);
        Game.m_NoSubScrTime = 30;
    } else if (m_Jump.m_Flag & DOOR_FADE_BLACK) {
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 30);
        Game.m_NoSubScrTime = 30;
    }
    m_Step = 0;
    m_MapStep = 0;
    bitOn(Sys.m_Flag5e4, cSys::FLAG5E4_DOOR_JUMP);
    KeyStop();
    bitOn(Sys.m_StopFlag, cSys::STOP_CAMERA);
    bitOn(Sys.m_StopFlag, cSys::STOP_VIB);
    bitOn(Sys.m_StopFlag, cSys::STOP_ACT_BTN);
    bitOn(Sys.m_StopFlag, cSys::STOP_SCE_AT);
    bitOn(&Sys.m_StopFlag2, cSys::STOP2_ACT_BTN);
    g_Sce->m_Task.m_StopFlag |= 1;
    if (Sys.m_RoomNo != ROOM_TITLE) {
        pl00 *pl = (pl00 *)Getplayer();
        pl->DiscardWeapon();
        pl->DiscardThrowObj();
        pl->m_MutekiTime = 1000.0f;
    }
}

void cDoor::jump() {
    if (Fade.m_Status && !Fade.isEnd()) {
        return;
    }
    bitOn(Sys.m_StopFlag, cSys::STOP_SCENARIO);
    if (!isJumpOk()) {
        return;
    }
    bitOff(Sys.m_Flag5e4, 5);
    keyStop();
    if (m_Jump.m_RoomNo == ROOM_SAME) {
        cPlBase *pPl = Getplayer();
        switch (m_Step) {
        case 0:
            Sce()->moveObjPos(pPl, m_Jump.m_Pos[0], m_Jump.m_Pos[1], m_Jump.m_Pos[2], m_Jump.m_AngY);
            MtxInitTransVec(pPl->m_Mtx, *pPl->m_pPos);
            MtxMulRotVec(pPl->m_Mtx, pPl->m_Mtx, pPl->m_Rot, pPl->m_RotOrder);
            ((pl00 *)Getplayer())->reset();
            Sce()->resetCam();
            m_Wait = 5;
            Sys.m_LastDoorNo = Sys.m_DoorNo;
            Sys.m_DoorNo = Sys.m_NextDoorNo = m_Jump.m_DoorNo;
            Sce()->execDoorExitFunc();
            if (Fade.m_Status && !(m_Jump.m_Flag & DOOR_NO_FADE_IN)) {
                if (m_Jump.m_Flag & DOOR_FADE_WHITE) {
                    Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0x80A0A0A0, 0xA0A0A0, 15);
                } else if (m_Jump.m_Flag & DOOR_FADE_BLACK) {
                    Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
                }
            }
            m_Step++;
            break;
        case 1:
            bitOff(Sys.m_Flag5e4, cSys::FLAG5E4_DOOR_JUMP);
            bitOff(&Sce()->m_Task.m_StopFlag, 0);
            endJump();
            break;
        }
    } else {
        Game.setStep(cGame::STEP_ROOM_EXIT);
        Sys.m_NextRoomNo = getRoomNo(m_Jump.m_RoomNo);
        Sys.m_JumpKind = m_Jump.m_Kind;
        Sys.m_NextPos.set(m_Jump.m_Pos[0], m_Jump.m_Pos[1], m_Jump.m_Pos[2]);
        Sys.m_NextAngY = m_Jump.m_AngY;
        Sys.m_NextDoorNo = m_Jump.m_DoorNo;
        bitOn(Sys.m_Flag5e4, cSys::FLAG5E4_ROOM_JUMP);
        bitOff(Sys.m_StopFlag, cSys::STOP_ACT_BTN);
        bitOff(Sys.m_StopFlag, cSys::STOP_SCE_AT);
        bitOff(&Sys.m_StopFlag2, cSys::STOP2_ACT_BTN);
        switch (Sys.m_NextRoomNo) {
        case 0x100:
        case 0x200:
        case 0x300:
        case 0x400:
        case 0x500:
        case 0x600:
        case 0x700:
        case 0x802:
        case 0x806:
            WorldTime.setStageTime(0);
            break;
        }
        if (Fade.m_Status && !(m_Jump.m_Flag & DOOR_NO_FADE_IN)) {
            if (m_Jump.m_Flag & DOOR_FADE_WHITE) {
                Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0x80A0A0A0, 0xA0A0A0, 15);
            } else if (m_Jump.m_Flag & DOOR_FADE_BLACK) {
                Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
            }
        }
    }
}

int cDoor::getJumpData(u8 no, u8 kind, u8 flag, bool force, u8 isNoMap) {
    SCE_JUMP_FILE *pFile = (SCE_JUMP_FILE *)SearchData(Sys.m_pRoomData, "JMP", 0);
    int result = 0;
    if (pFile && no < pFile->m_Num) {
        SCE_JUMP_POINT *pPoint = &pFile->m_Point[no];
        if (force == true) {
            m_Jump.m_RoomNo = pPoint->m_RoomNo;
        } else {
            m_Jump.m_RoomNo = pPoint->m_RoomNo == Sys.m_RoomNo ? ROOM_SAME : pPoint->m_RoomNo;
        }
        m_Jump.m_Pos[0] = pPoint->m_Pos[0] * 0.01f;
        m_Jump.m_Pos[1] = pPoint->m_Pos[1] * 0.01f;
        m_Jump.m_Pos[2] = pPoint->m_Pos[2] * 0.01f;
        m_Jump.m_AngY = RAD(pPoint->m_AngY);
        m_Jump.m_DoorNo = pPoint->m_No;
        m_Jump.m_Kind = kind;
        m_Jump.m_Flag = flag;
        m_IsNoMap = isNoMap;
        result = 1;
    }
    return result;
}

void cDoor::keyStop() {
    KeyStop();
}

void cDoor::endJump() {
    memset(Sys.m_StopFlag, 0, sizeof(Sys.m_StopFlag));
    bitOff(&Sys.m_StopFlag2, cSys::STOP2_ACT_BTN);
    Getplayer()->m_MutekiTime = 30.0f;
}

u16 cDoor::getRoomNo(u16 room) {
    return room;
}

int cDoor::isJumpOk() {
    if (flagTest(Sys.m_Flag58c, cSys::FLAG58C_FORCE_JUMP)) {
        return 1;
    }
    if (m_IsNoMap) {
        return 1;
    }
    if (m_Jump.m_RoomNo == ROOM_SAME) {
        return 1;
    }
    if (m_Jump.m_Kind == DOOR_JUMP::KIND_DIRECT) {
        return 1;
    }
    switch (m_MapStep) {
    case 0:
        if (!flagTest(&Sys.m_Flag584, cSys::FLAG584_LOADED) && Sys.m_RoomNo != 0 && Sys.m_RoomNo != ROOM_TITLE) {
            m_CasinoJump = m_Jump;
        }
        Snd.SetBgmState(BGM_STATE_0);
        SubScr->SubScrOn(SUB_SCR_MAP, 2, 0x11);
        g_Sce->roomExit();
        m_MapStep++;
    case 1:
        if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SUB_SCR)) {
            return 0;
        }
        break;
    }
    cSubScrMap *pMap = &SubScr->m_Map;
    u16 no = pMap->m_CasinoPos;
    if (pMap->m_RoomNo == 0) {
        m_Jump.m_Pos[0] = CasinoPos[no].x;
        m_Jump.m_Pos[1] = CasinoPos[no].y;
        m_Jump.m_Pos[2] = CasinoPos[no].z;
        m_Jump.m_AngY = CasinoAng[no];
        m_Jump.m_RoomNo = 0;
        m_Jump.m_DoorNo = 0xFF;
    } else if (!flagTest(&Sys.m_Flag584, cSys::FLAG584_LOADED) && Sys.m_RoomNo == 0 && m_Jump.m_RoomNo == 0x100) {
        m_Jump = m_CasinoJump;
    }
    return 1;
}

void cDoor::setCasinoJumpPoint(u16 room, u8 no) {
    m_RoomJump.setTblAddr(Sys.m_pRoomJumpTbl);
    ROOM_JUMP_POS *pPos = m_RoomJump.getPos(room, no);
    if (pPos) {
        m_CasinoJump.m_Pos[0] = pPos->x;
        m_CasinoJump.m_Pos[1] = pPos->y;
        m_CasinoJump.m_Pos[2] = pPos->z;
        if (pPos->angY < -3.1415927f || pPos->angY > 3.1415927f) {
            m_CasinoJump.m_AngY = RAD(pPos->angY);
        } else {
            m_CasinoJump.m_AngY = pPos->angY;
        }
    } else {
        m_CasinoJump.m_Pos[0] = 0.0f;
        m_CasinoJump.m_Pos[1] = 0.0f;
        m_CasinoJump.m_Pos[2] = 0.0f;
        m_CasinoJump.m_AngY = 0.0f;
    }
    m_CasinoJump.m_RoomNo = room;
    m_CasinoJump.m_DoorNo = 0xFF;
}

void cDoor::setCasinoJump(const DOOR_JUMP *pJump) {
    m_CasinoJump = *pJump;
}
