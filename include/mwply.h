/* The player for films: the functions of the library that the game uses. */
#ifndef MWPLY_H
#define MWPLY_H

typedef void *MWPLY;

/* for mwPlyInitSfdFx */
struct MWS_PLY_INIT_SFD {
    float vhz;        /* 0x00 pictures of the screen in a second */
    int disp_cycle;   /* 0x04 */
    int disp_latency; /* 0x08 */
    int dec_svr;      /* 0x0C */
    int rsv[4];       /* 0x10 */
};

typedef void *(*MWPLY_MALLOC_FN)(void *obj, unsigned int size);
typedef void (*MWPLY_FREE_FN)(void *obj, void *p);

extern "C" {
void mwPlyInitSfdFx(MWS_PLY_INIT_SFD *prm);
void mwPlySetMallocFn(MWPLY_MALLOC_FN alloc, MWPLY_FREE_FN free, void *obj);
void mwPlySetTimerCh(int ch);
void func_00345610(); /* the counterpart of mwPlyInitSfdFx */
void func_003466A8(); /* the work that the main program does for the library in each frame */
}

#endif
