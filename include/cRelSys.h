/* The loadable modules: the image of each one in memory, and whether it is linked with the main program. */
#ifndef CRELSYS_H
#define CRELSYS_H

/* GUESS: the names of this class and of its members; the game has none for them */
class cRel {
public:
    cRel();
    unsigned char load(char *path);
    void unlinkFree();
    unsigned char linkNoAlloc(void *image);
    void unlinkNoFree();
    unsigned char link();
    void unlink();
    unsigned char isLinked() { return m_Linked; }

    void *m_pImage;          /* 0x0 */
    unsigned char m_Linked;  /* 0x4 */
};

class cRelSys {
public:
    enum eRelType {
        REL_ROOM = 0,
        REL_MAX = 3
    };

    void init();
    void loadRoom(unsigned short room);
    void unlinkRoom();
    unsigned char load(char *path, eRelType type);
    void unlinkFree(eRelType type);
    unsigned char linkNoAlloc(void *image, const char *path, eRelType type);
    void unlinkNoFree(eRelType type);

    cRel m_Rel[REL_MAX];         /* 0x00 */
};

extern cRelSys RelSys;

#endif
