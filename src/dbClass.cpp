#include <new>
#include "cWorldTime.h"
#include "Sys.h"
#include "bit.h"
#include "dbClass.h"
#include "sifdev.h"
#include "stdio.h"
#include "string.h"

enum {
    FRAMES_SECOND = 30,
    FRAMES_MINUTE = 60 * FRAMES_SECOND,
    FRAMES_HOUR = 60 * FRAMES_MINUTE
};

cWorldTime WorldTime;

void cWorldTime::gameInit() {
    m_GlobalTime = 0;
}

void cWorldTime::roomInit() {
}

void cWorldTime::roomInitBegin() {
}

void cWorldTime::roomInitEnd() {
}

void cWorldTime::move() {
    moveGlobalTime();
    moveStageTime();
}

void cWorldTime::moveGlobalTime() {
    if (bitCk(Sys.m_StopFlag, cSys::STOP_TIME)) {
        return;
    }
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER)) {
        return;
    }
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_DOOR_JUMP)) {
        return;
    }
    if (Sys.m_RoomNo == ROOM_RESULT) {
        return;
    }
    if ((Sys.m_Flag58c[2] & cSys::FLAG594_E3) && bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SUB_SCR)) {
        return;
    }
    if (Sys.m_FrameRate != 1 || (Sys.m_FrameNo & 1)) {
        m_GlobalTime++;
    }
}

void cWorldTime::moveStageTime() {
    if (bitCk(Sys.m_StopFlag, cSys::STOP_TIME)) {
        return;
    }
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER)) {
        return;
    }
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_DOOR_JUMP)) {
        return;
    }
    if (Sys.m_RoomNo == ROOM_RESULT) {
        return;
    }
    if ((Sys.m_Flag58c[2] & cSys::FLAG594_E3) && bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SUB_SCR)) {
        return;
    }
    if (Sys.m_FrameRate != 1 || (Sys.m_FrameNo & 1)) {
        m_StageTime++;
    }
}

void cWorldTime::setGlobalTime(u32 time) {
    m_GlobalTime = time;
}

void cWorldTime::setStageTime(u32 time) {
    m_StageTime = time;
}

void cWorldTime::getHMS(u32 time, u32 *hour, u32 *minute, u32 *second) {
    u32 h = time / FRAMES_HOUR;
    time -= h * FRAMES_HOUR;
    u32 m = time / FRAMES_MINUTE;
    time -= m * FRAMES_MINUTE;
    u32 s = time / FRAMES_SECOND;
    if (hour) {
        *hour = h;
    }
    if (minute) {
        *minute = m;
    }
    if (second) {
        *second = s;
    }
}

void cWorldTime::getGlobalHMS(u32 *hour, u32 *minute, u32 *second) {
    getHMS(m_GlobalTime, hour, minute, second);
}

void cWorldTime::getStageHMS(u32 *hour, u32 *minute, u32 *second) {
    getHMS(m_StageTime, hour, minute, second);
}

dbClass::dbClass() {
}

dbClass::~dbClass() {
}

/* The place of a file of the game. GUESS: nothing calls this function, all that is left of it in the game are its texts */
void dbClass::getDataPath(char *path, const char *name) {
    sprintf(path, "/GodHand/data/%s", name);
    if (strncmp(name, "host0:d:", 8) != 0) {
        sprintf(path, "%s", name);
    }
}

/* Opens a file on the computer of the programmers.
   GUESS: nothing calls this function, all that is left of it in the game are its texts and the size of its frame */
int dbClass::openHostFile(const char *name) {
    char path[256];
    if (strncmp(name, "//Express5800/share", 19) == 0) {
        sprintf(path, "host0:%s", name);
    } else {
        sprintf(path, "host0:d:%s", name);
    }
    return sceOpen(path, SCE_RDONLY);
}

/* The place of the same file on the disc. GUESS: nothing calls this function, all that is left of it in the game are its texts */
void dbClass::getDiscPath(char *path, const char *name) {
    if (strncmp(name, "d:/GodHand", 10) == 0) {
        name += 10;
    } else if (strncmp(name, "/GodHand", 8) == 0) {
        name += 8;
    }
    sprintf(path, "cdrom0:%s;1", name);
    if (strncmp(name, "d:", 2) == 0) {
        sprintf(path, "cdrom0:%s;1", name + 2);
    }
}

dbClass Debug;
