#include "objId.h"
#include "rnd.h"
#include "Sys.h"

/* GUESS: the name; by eSysFile */
const char *SysFileName[] = {
    0,
    "etc/core.dat",
    "etc/core.bin",
    "etc/core_jpn.bin",
    "etc/core_usa.bin",
    "etc/core_eng.bin",
    "etc/core_ger.bin",
    "etc/core_fra.bin",
    "etc/core_spa.bin",
    "etc/core_ita.bin",
    "etc/debugres/RoomJmpTbl.dat"
};
static const char *GroupName[] = { "scr", "pl", "em", "om", "ol", "ef", "el" };
static char HexDigit[] = "0123456789abcdef";
/* GUESS: the names; nothing in the game uses these two */
char NullIdText[8] = "";
char ObjIdText[] = "0-0000";

/* GUESS: the name */
f32 UnitMtx[4][4] = {
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f }
};

cSys Sys;
const cMatrix ZeroMat(UnitMtx);
const cVec ZeroVec(0.0f, 0.0f, 0.0f);
u32 RndSeed;
u32 RndSeed2;

int FileNoFromObjId(eObjId id) {
    int group = id & 0xFF00;

    if (id == 0 || group == OBJ_ID_EF) {
        return -1;
    }
    if (group > OBJ_ID_EL) {
        return -1;
    }
    return id | 0x40000000;
}

char *FileNameFromObjId(char *name, eObjId id) {
    int group = id >> 8;

    name[0] = GroupName[group][0];
    name[1] = GroupName[group][1];
    name[2] = '/';
    name[3] = GroupName[group][0];
    name[4] = GroupName[group][1];
    name[5] = HexDigit[(id & 0xF0) >> 4];
    name[6] = HexDigit[id & 0xF];
    name[7] = '.';
    name[8] = 'd';
    name[9] = 'a';
    name[10] = 't';
    name[11] = 0;
    return name;
}
