#include "sde_dir.h"
#include "sifdev.h"
#include <stdio.h>
#include <string.h>

sdeDir::sdeDir(const char *path, unsigned char extNum, const char **ext) {
    m_Path = std::string(path);
    m_OldPath = m_Path;
    for (unsigned char i = 0; i < extNum; i++) {
        m_Ext.push_back(std::string(ext[i]));
    }
}

int sdeDir::read() {
    ENTRY entry;

    if (m_Entry.size()) {
        m_Entry.clear();
    }
    if (getDepth()) {
        entry.m_Name = std::string("..");
        entry.m_IsDir = 1;
        m_Entry.push_back(entry);
    }
    if (readFiles(m_Path.c_str(), 0)) {
        return 1;
    }
    for (unsigned char i = 0; i < m_Ext.size(); i++) {
        if (readFiles(m_Path.c_str(), m_Ext[i].c_str())) {
            return 1;
        }
    }
    return 0;
}

void sdeDir::leave() {
    std::string::size_type pos = m_Path.rfind('/');

    if (pos != std::string::npos) {
        m_OldPath = m_Path;
        m_Path.replace(pos, std::string::npos, "");
        pos = m_Path.rfind('/');
        if (pos != std::string::npos) {
            m_Path.replace(pos + 1, std::string::npos, "");
        }
    }
}

void sdeDir::enter(const char *name) {
    m_OldPath = m_Path;
    m_Path += name;
    m_Path += "/";
}

int sdeDir::getDepth() {
    signed char num = -1;
    const char *p = m_Path.c_str();
    char c;

    while ((c = *p++) != 0) {
        if (c == '/') {
            num++;
        }
    }
    if (num < 0) {
        num = 0;
    }
    return num;
}

int sdeDir::isExt(const char *name, const char *ext) {
    char *p = strrchr(name, '.');

    if (p == 0) {
        return 0;
    }
    return strcmp(p + 1, ext) == 0;
}

int sdeDir::readFiles(const char *path, const char *ext) {
    ENTRY entry;
    std::string dir("host0:");
    sce_dirent dirent;
    int fd;
    int ret;
    unsigned char isDir;

    m_Error = 0;
    dir += path;
    fd = sceDopen(dir.c_str());
    if (fd < 0) {
        printf("Can't open directory : %s\n", dir.c_str());
        m_Error = ERROR_OPEN;
        return 1;
    }
    while ((ret = sceDread(fd, &dirent)) != 0) {
        if (ret < 0) {
            printf("Can't read directory : %s\n", dir.c_str());
            m_Error = ERROR_READ;
            return 1;
        }
        if (ext == 0) {
            if (!(dirent.d_stat.st_mode & SCE_STM_F_DIR)) {
                continue;
            }
            if (strcmp(dirent.d_name, ".") == 0) {
                continue;
            }
            if (strcmp(dirent.d_name, "..") == 0) {
                continue;
            }
            isDir = 1;
        } else {
            if (dirent.d_stat.st_mode & SCE_STM_F_DIR) {
                continue;
            }
            if (!isExt(dirent.d_name, ext)) {
                continue;
            }
            isDir = 0;
        }
        entry.m_Name = std::string(dirent.d_name);
        entry.m_IsDir = isDir;
        m_Entry.push_back(entry);
    }
    sceDclose(fd);
    return 0;
}
