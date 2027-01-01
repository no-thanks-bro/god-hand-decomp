/* The list of the files in a directory of the host, for the test menu of the sound system. */
#ifndef SDE_DIR_H
#define SDE_DIR_H

#include <string>
#include <stl_vector.h>

/* GUESS: the names of this class and of its members; the game has none for them */
class sdeDir {
public:
    struct ENTRY {
        std::string m_Name;           /* 0x0 */
        unsigned char m_IsDir;        /* 0x4 */
    };

    /* the numbers in m_Error */
    enum {
        ERROR_OPEN = 1,
        ERROR_READ = 2
    };

    sdeDir(const char *path, unsigned char extNum, const char **ext); /* only the files whose names end in one of the extNum texts */
    ~sdeDir() {}
    int read();                       /* reads the directory anew; not 0: an error */
    void leave();                     /* to the directory above */
    void enter(const char *name);     /* to one of the directories in the list */

    std::string getPath() {
        return m_Path;
    }
    void restorePath() {
        m_Path = m_OldPath;
    }
    ENTRY get(unsigned int no) {
        return m_Entry[no];
    }
    unsigned int size() {
        return m_Entry.size();
    }
    int getNum() {
        return size();
    }

    std::string m_Path;               /* 0x00 ends in '/' */
    std::string m_OldPath;            /* 0x04 the one before */
    std::vector<std::string> m_Ext;   /* 0x08 */
    std::vector<ENTRY> m_Entry;       /* 0x14 */
    unsigned char m_Error;            /* 0x20 */

    int getDepth();                   /* how many directories m_Path is below the first one */
    int isExt(const char *name, const char *ext);

private:
    int readFiles(const char *path, const char *ext); /* adds the files that end in ext; ext 0: the directories */
};

#endif
