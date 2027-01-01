/* The commands for the memory card. */
#ifndef CMCPORT_H
#define CMCPORT_H

#include "libmc.h"
#include "types.h"

/* A command gives what the library gives, 0: it has begun. isWait: it ends before the function does */
class cMcPort {
public:
    enum {
        SLOT_NUM = 20,       /* so many saved games can lie on a card */
        DIR_NO = 18          /* in m_DirName: two digits */
    };

    cMcPort() {
        m_Port = 0;
        m_Slot = 0;
    }
    ~cMcPort() {}

    void Initialize();
    void End();
    void MainControl();
    void SetDirName(int no); /* of the saved game no */
    bool CheckCommand(int *pResult); /* true: the command has ended, or there is none */
    int Chdir(const char *name, char *pwd, bool isWait);
    int FileOpen(const char *name, int mode, bool isWait);
    int FileClose(int fd, bool isWait);
    int ReadOpen(const char *name, bool isWait);
    int WriteOpen(const char *name, bool isWait);
    int DeleteFile(const char *name, bool isWait);
    int GetDir(const char *name, int max, sceMcTblGetDir *pTable, bool isWait);
    int SearchFile(const char *name, bool isWait);
    int SearchDir(const char *name, bool isWait); /* name 0: the one of the saved game */
    int GetFileSizeCmd(const char *name, bool isWait); /* the answer goes to m_Dir */
    int Mkdir(const char *name, bool isWait);
    int ReadFile(int fd, void *buf, u32 size, bool isWait);
    int Rename(const char *oldName, const char *newName, bool isWait);
    int WriteFile(int fd, void *buf, u32 size, bool isWait);
    int Seek(int fd, int offset, int mode, bool isWait);
    int Format(bool isWait);
    int GetEntSpace(const char *name, bool isWait);
    int GetInfo(bool isWait); /* the answer goes to m_Type, m_Free and m_IsFormat */
    int GetConnect(bool isWait);
    int Unformat(bool isWait);
    int syncCommand();

    int m_Port;              /* 0x00 */
    int m_Slot;              /* 0x04 */
    int m_Sync;              /* 0x08 the last answer of sceMcSync() */
    int m_Command;           /* 0x0C */
    int m_Result;            /* 0x10 of the command */
    char m_DirName[0x18];    /* 0x14 */
    int m_Type;              /* 0x2C 2: a memory card of this machine */
    int m_Free;              /* 0x30 in clusters */
    int m_IsFormat;          /* 0x34 */
    sceMcTblGetDir m_Dir[2]; /* 0x40 GUESS: that there are two */
};

extern cMcPort McPort;

#endif
