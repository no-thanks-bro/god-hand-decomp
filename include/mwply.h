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

/* how a film is laid over the picture. GUESS: the names, but for the brightness */
enum {
    MWPLY_COMPO_AUTO = 0x0,
    MWPLY_COMPO_OPAQUE = 0x11,
    MWPLY_COMPO_ALPHA = 0x21, /* a second picture beside it says what can be seen through */
    MWPLY_COMPO_LUMI = 0x31,  /* dark places can be seen through */
    MWPLY_COMPO_41 = 0x41,
    MWPLY_COMPO_101 = 0x101
};

/* GUESS */
enum {
    MWPLY_BUF_LINE = 1 /* the pictures lie in lines, else in blocks of 16 by 16 */
};

/* for mwPlyCreateSofdec */
struct MWS_PLY_CPRM_SFD {
    int ftype;        /* 0x00 */
    int max_bps;      /* 0x04 */
    int max_width;    /* 0x08 */
    int max_height;   /* 0x0C */
    int nfrm_pool_wk; /* 0x10 */
    int max_stm;      /* 0x14 */
    void *work;       /* 0x18 */
    int wksize;       /* 0x1C */
    int compo_mode;   /* 0x20 */
    int buffmt;       /* 0x24 */
    int rsv[2];       /* 0x28 */
};

/* one picture of a film. GUESS: the names */
struct MWPLY_FRAME {
    unsigned char *bufadr; /* 0x00 */
    int field_0x04[2];     /* 0x04 */
    int width;             /* 0x0C */
    int height;            /* 0x10 */
    int field_0x14[4];     /* 0x14 */
    int fno;               /* 0x24 its number */
    int field_0x28[26];    /* 0x28 */
};

typedef void *(*MWPLY_MALLOC_FN)(void *obj, unsigned int size);
typedef void (*MWPLY_FREE_FN)(void *obj, void *p);

extern "C" {
void mwPlyInitSfdFx(MWS_PLY_INIT_SFD *prm);
void mwPlySetMallocFn(MWPLY_MALLOC_FN alloc, MWPLY_FREE_FN free, void *obj);
void mwPlySetTimerCh(int ch);
int mwPlyCalcWorkCprmSfd(MWS_PLY_CPRM_SFD *prm);
MWPLY mwPlyCreateSofdec(MWS_PLY_CPRM_SFD *prm);
void mwPlyDestroy(MWPLY ply);
void mwPlyStop(MWPLY ply);
void mwPlyPause(MWPLY ply, int sw);
int mwPlyGetStat(MWPLY ply);
void mwPlySetOutVol(MWPLY ply, int vol);
void mwPlyFxSetLumiPrm(MWPLY ply, int a, int b, int sw);
int mwPlyIsPause(MWPLY ply); /* it stands still. GUESS: the name */
void mwPlyStartAfs(MWPLY ply, int no, int file); /* plays a file of the archive */
void mwPlyStartAfsLp(MWPLY ply, int no, int file); /* the same with FLAG_LOOP */
int mwPlyGetFrm(MWPLY ply, int *no, MWPLY_FRAME *frame); /* the picture of now; 1: there is one */
void mwPlyRelFrm(MWPLY ply, int no); /* gives a picture back */
void mwPlyFxSetOutBufPitchHeight(MWPLY ply, int pitch, int height); /* the size of the place that a picture is converted to. GUESS: the name */
void mwPlyFxCnvFrmStrip(MWPLY ply, MWPLY_FRAME *frame, void *dst); /* converts a picture. GUESS: the names of the next five; its result lies in strips of 16 points */
void mwPlyFxCnvFrmLine(MWPLY ply, MWPLY_FRAME *frame, void *dst); /* its result lies in lines */
unsigned int mwPlyCalcWorkSst(); /* the bytes for mwPlyAttachSst */
void mwPlyAttachSst(MWPLY ply, void *work, unsigned int size);
void mwPlyDetachSst(MWPLY ply);
void func_003261F0(); /* before the piece of memory of FLAG_WORK */
void func_00326208(); /* after it */
void mwPlyFinishSfdFx(); /* the counterpart of mwPlyInitSfdFx */
void mwPlyExecServer(); /* the work that the main program does for the library in each frame. GUESS: the name */
}

#endif
