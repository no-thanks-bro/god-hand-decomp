/* The list of the files in data.afs: finds the number of a file by its path. */
#ifndef CDIR_H
#define CDIR_H

#include "types.h"

class cDir {
public:
    enum eEntry {
        ENTRY_END = 0,
        ENTRY_DIR = 1,
        ENTRY_FILE = 2,
        ENTRY_DIR_END = 3 /* behind the last entry of a directory */
    };

    /* GodHand.fst holds offsets in place of the pointers. */
    struct ENTRY {
        u8 type;      /* 0x0 eEntry */
        u8 sizeHigh;  /* 0x1 */
        u16 sizeLow;  /* 0x2 the size in units of 16 bytes */
        char *pName;  /* 0x4 */
        union {
            ENTRY *pChild; /* 0x8 a directory: its first entry */
            int no;        /* 0x8 a file: its number in data.afs */
        };
    };

    /* the start of GodHand.fst */
    struct HEADER {
        u32 unknown0;    /* 0x0 */
        u32 unknown4;    /* 0x4 */
        u32 nameOffset;  /* 0x8 */
        u32 entryOffset; /* 0xC */
    };

    cDir();
    int init(const char *path);
    char *getConfig() { return m_Config; } /* GUESS: the name */ /* path is not used */
    int getFileNo(const char *path, u32 *pSize, char *pFullPath); /* -1: there is none */
    u32 getFileSize(const char *path);
    ENTRY *search(const char *path);
    void loadPartition(const char *fname);
    void *loadFile(const char *fname);
    void read(const char *path, void *buf);
    u32 getSize(ENTRY *p);
    void readHost(const char *path); /* GUESS: the names of these two; the game does not have them any more */
    void addHostFile(char *list, const char *path, const char *name);

private:
    ENTRY *m_pEntry;    /* 0x00 */
    int m_Unknown4;     /* 0x04 */
    int m_Unknown8;     /* 0x08 */
    int m_Num;          /* 0x0C of the entries */
    char *m_pName;      /* 0x10 */
    int m_Unknown14;    /* 0x14 */
    u8 m_Loading;       /* 0x18 */
    char m_Config[32];  /* 0x19 "release": every directory has this name too */
};

extern cDir Dir;

#endif
