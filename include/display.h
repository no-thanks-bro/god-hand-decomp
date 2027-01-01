/* Size and place of the picture on the screen. */
#ifndef DISPLAY_H_
#define DISPLAY_H_

#include "libgraph.h"
#include "types.h"

/* Where the pictures lie in the memory of the GS. A texture begins at an address in units of 64 words; the registers FRAME and
   ZBUF count in pages of 2048 words. GUESS: the names */
enum {
    DISP_TEX_ADDR = 0xE00,        /* the picture that is being drawn */
    DISP_DEPTH_ADDR = 0x1F00,     /* its depths */
    DISP_HALF_ADDR = 0x3C00,      /* the copy in half the size that effects use as a texture (addScreenCopy) */
    DISP_TEX_PAGE = DISP_TEX_ADDR / 32,
    DISP_DEPTH_PAGE = DISP_DEPTH_ADDR / 32,
    DISP_ZBUF_PSM = SCE_GS_PSMZ16S & 0xF /* the kind of the depths as the register ZBUF holds it, in four bits */
};

extern int DISPLAY_W;
extern int DISPLAY_H;
extern int DISPLAY_TEX_W; /* the picture as a texture. GUESS: the names of both */
extern int DISPLAY_TEX_H;
extern f32 DISPLAY_WF; /* the same as numbers with a point. GUESS: the names */
extern f32 DISPLAY_HF;
/* GUESS: the names of the next seven */
extern int DISPLAY_PIC_H;   /* the height of the picture in the memory of the GS */
extern int DISPLAY_TEX_TW;  /* its size as a power of two */
extern int DISPLAY_TEX_TH;
extern u32 FILTER_ADDR;     /* where the small pictures of the filters lie in the memory of the GS */
extern u32 FILTER_SIZE;     /* the distance between two of them */
extern int FILTER_H;        /* their height */
extern int FILTER_TH;       /* the same as a power of two */
extern f32 DISPLAY_TEX_HF;
extern f32 FILTER_HF;
extern int DISPLAY_FULL_H;  /* GUESS: the height of a whole picture; the half pictures leave it as it is */
extern int DISPLAY_OUT_W;   /* the size on the screen for cSys::isPal() */
extern int DISPLAY_OUT_H;
extern u8 DISPLAY_PAGE;     /* where the picture lies in the memory of the GS, in units of 2048 words */
extern u8 DISPLAY_PSM;      /* the kind of its pixels */
extern int DISPLAY_TOP; /* GUESS: the name; first line of the picture in the coordinates of the GS: 0x800 - half the height */
extern f32 DISPLAY_TOPF; /* the same as a number with a point. GUESS: the name */
extern f32 DISPLAY_SCALE_Y; /* GUESS: the name; the height of the picture against the usual one */

/* the same variables for code that reads them again behind a store. GUESS: the names */
inline int &DisplayW() { return DISPLAY_W; }
inline int &DisplayH() { return DISPLAY_H; }
inline int &DisplayTexTw() { return DISPLAY_TEX_TW; }
inline u32 &FilterAddr() { return FILTER_ADDR; }

#endif
