/* The blows of the player in the order of a list: all, or those that a screen asks for. */
#ifndef SKILLLIST_H
#define SKILLLIST_H

#include "types.h"

/* GUESS: the names of this file; the game has none for them */
struct SKILL_LIST {
    u8 *m_pTable;    /* 0x00 0x24 bytes for each blow, behind the head of the file */
    u32 m_Magic;     /* 0x04 the head: "SLD" */
    u32 m_Version;   /* 0x08 */
    u32 m_TableNum;  /* 0x0C */
    u32 m_Num;       /* 0x10 blows in the list */
    s8 m_List[0x80]; /* 0x14 PL_SKILL */
    u8 field_0x94[0xD8]; /* 0x94 like CORE_SAVE::m_Combo */
    /* size at least 0x16C */
};

extern "C" int func_002C8EF8(SKILL_LIST *pList); /* reads the table and makes the list; 0: there is no table */
extern SKILL_LIST D_005FEC58;

#endif
