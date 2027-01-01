/* Calls of functions on the other processor, the IOP. */
#ifndef SIFRPC_H
#define SIFRPC_H

typedef void (*sceSifEndFunc)(void *arg);

struct sceSifRpcData {
    void *paddr;           /* 0x0 */
    unsigned int pid;      /* 0x4 */
    int tid;               /* 0x8 */
    unsigned int mode;     /* 0xC */
};

struct sceSifClientData {
    sceSifRpcData rpcd;             /* 0x00 */
    unsigned int command;           /* 0x10 */
    void *buff;                     /* 0x14 */
    void *gp;                       /* 0x18 */
    sceSifEndFunc func;             /* 0x1C */
    void *para;                     /* 0x20 */
    struct _sifm_serve_data *serve; /* 0x24 0 until the other side has registered the number */
};

extern "C" {
void sceSifInitRpc(unsigned int mode);
int sceSifBindRpc(sceSifClientData *cd, unsigned int number, unsigned int mode);
int sceSifCallRpc(sceSifClientData *cd, unsigned int func, unsigned int mode, void *send, int ssize, void *recv, int rsize,
                  sceSifEndFunc end, void *arg);
int sceSifCheckStatRpc(sceSifRpcData *rd);
}

#endif
