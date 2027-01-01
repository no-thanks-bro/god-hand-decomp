/* The way to the I/O processor: the functions of the library that the game uses. */
#ifndef SIF_H
#define SIF_H

struct sceSifDmaData {
    unsigned int data; /* 0x0 */
    unsigned int addr; /* 0x4 */
    unsigned int size; /* 0x8 */
    unsigned int mode; /* 0xC */
};

/* commands of sceSdRemote */
enum {
    rSdVoiceTrans = 0x80D0,
    rSdVoiceTransStatus = 0x80F0
};

extern "C" {
int sceSifRebootIop(const char *image);
int sceSifSyncIop(void);
int sceSifLoadFileReset(void);
int sceSifLoadModule(const char *name, int args, const char *argp);
int sceSifLoadModuleBuffer(const void *addr, int args, const char *argp);
int sceSifInitIopHeap(void);
int sceFsReset(void);
unsigned int sceSifSetDma(sceSifDmaData *data, int num);
int sceSifDmaStat(unsigned int id); /* below 0: it is done */
void *sceSifAllocIopHeap(unsigned int size);
int sceSifFreeIopHeap(void *p);
int sceSdRemoteInit();
int sceSdRemote(int mode, int command, ...);
}

#endif
