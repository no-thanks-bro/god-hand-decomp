/* The list of the files in a directory of the host, for the test menu of the sound system. */
#ifndef SDE_DIR_H
#define SDE_DIR_H

/* GUESS: the names of this class and of its members; the game has none for them */
class sdeDir {
public:
    struct ENTRY {
        char *m_Name;                 /* 0x0: a std::string */
        unsigned char m_IsDir;        /* 0x4 */
    };

    int read();                       /* reads the directory anew; not 0: an error */
    ENTRY *begin() {
        return m_pEntry;
    }
    ENTRY *end() {
        return m_pEntryEnd;
    }
    unsigned int size() {
        return end() - begin();
    }
    int getNum() {
        return size();
    }

    char *m_Path;                     /* 0x00: a std::string */
    char *field_0x04;                 /* 0x04: a std::string */
    unsigned char field_0x08[0xC];    /* 0x08: a std::vector */
    ENTRY *m_pEntry;                  /* 0x14: a std::vector of the entries, its begin, */
    ENTRY *m_pEntryEnd;               /* 0x18: its end */
    ENTRY *m_pEntryMax;               /* 0x1C: and the end of its memory */
    unsigned char m_Error;            /* 0x20 */
};

#endif
