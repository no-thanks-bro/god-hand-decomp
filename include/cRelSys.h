/* The loadable modules: the image of each one in memory, and whether it is linked with the main program. */
#ifndef CRELSYS_H
#define CRELSYS_H

#include "types.h"

/* GUESS: the names of this class and of its members; the game has none for them */
class cRel {
public:
    cRel();
    u8 load(char *path);
    void unlinkFree();
    u8 linkNoAlloc(void *image);
    void unlinkNoFree();
    u8 link();
    void unlink();
    u8 isLinked() { return m_Linked; }

    void *m_pImage;          /* 0x0 */
    u8 m_Linked;             /* 0x4 */
};

class cRelSys {
public:
    enum eRelType {
        REL_ROOM = 0,
        REL_MAX = 3
    };

    void init();
    void loadRoom(u16 room);
    void unlinkRoom();
    u8 load(char *path, eRelType type);
    void unlinkFree(eRelType type);
    u8 linkNoAlloc(void *image, const char *path, eRelType type);
    void unlinkNoFree(eRelType type);

    cRel m_Rel[REL_MAX];         /* 0x00 */
};

extern cRelSys RelSys;

#endif
