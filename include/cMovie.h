/* The films: at most three at a time, each with a number that Start gives out. */
#ifndef CMOVIE_H
#define CMOVIE_H

#include "types.h"

class cHeap;

class cMovie {
public:
    int Start(int no, bool a);
    void Stop(u32 id);
    int GetStatus(u32 id); /* 0: there is no such film (any more) */

    /* a piece of memory for the player; GUESS: the names */
    struct ALLOC {
        void *m_p;      /* 0x0 0: free */
        cHeap *m_pHeap; /* 0x4 where it comes from */
    };

    void *m_pWork;     /* 0x000 three of 0xAC bytes, one for each film */
    int m_Id[3];       /* 0x004 */
    int m_LastId;      /* 0x010 */
    u8 field_0x14;     /* 0x014 */
    int field_0x18;    /* 0x018 */
    ALLOC m_Alloc[64]; /* 0x01C */
};

extern cMovie Movie;

#endif
