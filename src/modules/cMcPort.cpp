#include <new>
#include "cMcPort.h"
#include "stdio.h"
#include "Sys.h"

cMcPort McPort;

void cMcPort::Initialize() {
    bool isEnd = false;
    do {
        switch (sceMcInit()) {
        case sceMcResSucceed:
            isEnd = true;
            break;
        case sceMcIniErrKernel:
            break;
        case sceMcIniErrOldMcserv:
            break;
        }
    } while (!isEnd);
    m_Command = 0;
    m_Sync = -1;
    m_Result = 0;
    m_Type = 0;
    m_Free = 0;
    m_IsFormat = 0;
    if (Sys.m_Language == cSys::LANGUAGE_JP) {
        sprintf(m_DirName, "BISLPM-665500GODH000");
    } else if (Sys.m_Language == cSys::LANGUAGE_US) {
        sprintf(m_DirName, "BASLUS-21503GODHD000");
    } else {
        sprintf(m_DirName, "BESLES-00000GODHD000");
    }
}

void cMcPort::End() {
    sceMcEnd();
}

void cMcPort::MainControl() {
}

void cMcPort::SetDirName(int no) {
    if (no > SLOT_NUM) {
        no %= SLOT_NUM + 1;
    }
    m_DirName[DIR_NO] = no / 10 + '0';
    m_DirName[DIR_NO + 1] = no % 10 + '0';
}

bool cMcPort::CheckCommand(int *pResult) {
    m_Sync = sceMcSync(1, &m_Command, &m_Result);
    if (pResult) {
        *pResult = m_Result;
    }
    return m_Sync != 0;
}

int cMcPort::Chdir(const char *name, char *pwd, bool isWait) {
    int ret = sceMcChdir(m_Port, m_Slot, name, pwd);
    if (isWait && ret == 0) {
        ret = syncCommand();
    }
    return ret;
}

int cMcPort::FileOpen(const char *name, int mode, bool isWait) {
    char path[64];
    sprintf(path, "/%s/%s", m_DirName, name);
    int ret = sceMcOpen(m_Port, m_Slot, path, mode);
    if (isWait && ret >= 0) {
        ret = syncCommand();
    }
    return ret;
}

int cMcPort::FileClose(int fd, bool isWait) {
    int ret = sceMcClose(fd);
    if (isWait && ret >= 0) {
        ret = syncCommand();
    }
    return ret;
}

int cMcPort::ReadOpen(const char *name, bool isWait) {
    return FileOpen(name, 1, isWait);
}

int cMcPort::WriteOpen(const char *name, bool isWait) {
    return FileOpen(name, 0x202, isWait);
}

int cMcPort::DeleteFile(const char *name, bool isWait) {
    char path[64];
    if (m_DirName[0] == 0) {
        sprintf(path, "/%s", name);
    } else {
        sprintf(path, "/%s/%s", m_DirName, name);
    }
    int ret = sceMcDelete(m_Port, m_Slot, path);
    if (isWait && ret == 0) {
        ret = syncCommand();
    }
    return ret;
}

int cMcPort::GetDir(const char *name, int max, sceMcTblGetDir *pTable, bool isWait) {
    int ret = sceMcGetDir(m_Port, m_Slot, name, 0, max, pTable);
    if (isWait && ret == 0) {
        ret = syncCommand();
    }
    return ret;
}

int cMcPort::SearchFile(const char *name, bool isWait) {
    char path[64];
    sprintf(path, "/%s/%s", m_DirName, name);
    return GetDir(path, -1, 0, isWait);
}

int cMcPort::SearchDir(const char *name, bool isWait) {
    if (name) {
        return GetDir(name, -1, 0, isWait);
    }
    return GetDir(m_DirName, -1, 0, isWait);
}

int cMcPort::GetFileSizeCmd(const char *name, bool isWait) {
    char path[64];
    sprintf(path, "/%s/%s", m_DirName, name);
    return GetDir(path, 1, m_Dir, isWait);
}

int cMcPort::Mkdir(const char *name, bool isWait) {
    int ret = sceMcMkdir(m_Port, m_Slot, name);
    if (isWait && ret == 0) {
        ret = syncCommand();
    }
    return ret;
}

int cMcPort::ReadFile(int fd, void *buf, u32 size, bool isWait) {
    int ret = sceMcRead(fd, buf, size);
    if (isWait && ret == 0) {
        ret = syncCommand();
    }
    return ret;
}

int cMcPort::Rename(const char *oldName, const char *newName, bool isWait) {
    int ret = sceMcRename(m_Port, m_Slot, oldName, newName);
    if (isWait && ret == 0) {
        ret = syncCommand();
    }
    return ret;
}

int cMcPort::WriteFile(int fd, void *buf, u32 size, bool isWait) {
    int ret = sceMcWriteFast(fd, buf, size);
    if (isWait && ret == 0) {
        ret = syncCommand();
    }
    return ret;
}

int cMcPort::Seek(int fd, int offset, int mode, bool isWait) {
    int ret = sceMcSeek(fd, offset, mode);
    if (isWait && ret == 0) {
        ret = syncCommand();
    }
    return ret;
}

int cMcPort::Format(bool isWait) {
    int ret = sceMcFormat(m_Port, m_Slot);
    if (isWait && ret == 0) {
        ret = syncCommand();
    }
    return ret;
}

int cMcPort::GetEntSpace(const char *name, bool isWait) {
    int ret = sceMcGetEntSpace(m_Port, m_Slot, name);
    if (isWait && ret == 0) {
        ret = syncCommand();
    }
    return ret;
}

int cMcPort::GetInfo(bool isWait) {
    int ret = sceMcGetInfo(m_Port, m_Slot, &m_Type, &m_Free, &m_IsFormat);
    if (isWait && ret == 0) {
        ret = syncCommand();
    }
    return ret;
}

int cMcPort::GetConnect(bool isWait) {
    int ret = sceMcGetInfo(m_Port, m_Slot, 0, 0, 0);
    if (isWait && ret == 0) {
        ret = syncCommand();
    }
    return ret;
}

int cMcPort::Unformat(bool isWait) {
    int ret = sceMcUnformat(m_Port, m_Slot);
    if (isWait && ret == 0) {
        ret = syncCommand();
    }
    return ret;
}

int cMcPort::syncCommand() {
    sceMcSync(0, &m_Command, &m_Result);
    return m_Result;
}
