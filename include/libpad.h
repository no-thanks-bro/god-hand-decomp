/* The controller library of the console. */
#ifndef LIBPAD_H
#define LIBPAD_H

enum {
    scePadStateDiscon = 0,
    scePadStateFindPad = 1,
    scePadStateFindCTP1 = 2,
    scePadStateStable = 6
};

enum {
    scePadReqStateComplete = 0,
    scePadReqStateFaild = 1,
    scePadReqStateBusy = 2
};

enum {
    InfoModeCurID = 1,
    InfoModeCurExID = 2
};

enum {
    scePadDmaBufferMax = 0x100 /* bytes */
};

extern "C" {

int scePadInit(int mode);
int scePadPortOpen(int port, int slot, void *buffer);
int scePadRead(int port, int slot, unsigned char *data);
int scePadGetState(int port, int slot);
int scePadGetReqState(int port, int slot);
int scePadInfoMode(int port, int slot, int term, int offs);
int scePadSetMainMode(int port, int slot, int offs, int lock);
int scePadSetActDirect(int port, int slot, const unsigned char *data);
int scePadSetActAlign(int port, int slot, const unsigned char *data);
int scePadInfoPressMode(int port, int slot);
int scePadEnterPressMode(int port, int slot);

}

#endif
