/* Sony's library: files and directories of the host and the other devices. */
#ifndef SIFDEV_H
#define SIFDEV_H

enum {
    SCE_RDONLY = 1,        /* flags of sceOpen */
    SCE_WRONLY = 2,
    SCE_SEEK_SET = 0,      /* whence of sceLseek */
    SCE_SEEK_END = 2,
    SCE_STM_F_DIR = 0x1000 /* st_mode: a directory */
};

struct sce_stat {
    unsigned int st_mode;       /* 0x00 */
    unsigned int st_attr;       /* 0x04 */
    unsigned int st_size;       /* 0x08 */
    unsigned char st_ctime[8];  /* 0x0C */
    unsigned char st_atime[8];  /* 0x14 */
    unsigned char st_mtime[8];  /* 0x1C */
    unsigned int st_hisize;     /* 0x24 */
    unsigned int st_private[6]; /* 0x28 */
};

struct sce_dirent {
    struct sce_stat d_stat; /* 0x000 */
    char d_name[256];       /* 0x040 */
    void *d_private;        /* 0x140 */
};

extern "C" {

int sceOpen(const char *filename, int flag, ...);
int sceClose(int fd);
int sceRead(int fd, void *buf, int nbyte);
int sceWrite(int fd, const void *buf, int nbyte);
int sceLseek(int fd, int offset, int whence);
int sceDopen(const char *dirname);
int sceDclose(int fd);
int sceDread(int fd, struct sce_dirent *buf);

}

#endif
