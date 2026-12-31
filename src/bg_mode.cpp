#include <new>
#include "bg_mode.h"
#include "Sys.h"
#include "eeregs.h"
#include "eekernel.h"
#include "libgraph.h"
#include "moji.h"

/* registers that begin a picture: the drawing environments of both contexts, and the clearing behind them */
enum {
    REGS_DRAW = 16,
    REGS_DRAW_CLEAR = 22
};

enum {
    TIME_LIMIT = 0x1000000,   /* passes of a loop that waits */
    D_CHCR_START = 0x100,     /* a channel of the DMA works */
    GS_CSR_FINISH = 2,        /* the GS has drawn everything */
    VIF1_FQC = 0x1F000000     /* quadwords that wait in VIF1 */
};

#define SPR 0x70000000 /* the scratchpad */
#define ALIGN_8 0xFFFFFFF8
#define UNCACHED(p) ((u32)(p) | 0x20000000)

/* The state of a mouse. GUESS: all of it, only the text of dispMouse() is known */
struct MOUSE_INFO {
    int m_X;
    int m_Y;
    u8 m_On;
    u8 m_Trg;
    u8 m_Rel;
    u8 m_Dbl; /* clicked twice */
    u8 m_Data[4];
    int m_Count;
};

/* Shows the state of the mouse on the screen. GUESS: the game removed this function; known is only its text */
void dispMouse(s16 x, s16 y, const MOUSE_INFO *p) {
    DebugPrintf(x, y, 0, "mouse x = %d", p->m_X);
    DebugPrintf(x, y + 1, 0, "mouse y = %d", p->m_Y);
    DebugPrintf(x, y + 2, 0, "button on  = %d%d%d", p->m_On & 1, p->m_On >> 1 & 1, p->m_On >> 2 & 1);
    DebugPrintf(x, y + 3, 0, "button trg = %d%d%d", p->m_Trg & 1, p->m_Trg >> 1 & 1, p->m_Trg >> 2 & 1);
    DebugPrintf(x, y + 4, 0, "button rel = %d%d%d", p->m_Rel & 1, p->m_Rel >> 1 & 1, p->m_Rel >> 2 & 1);
    DebugPrintf(x, y + 5, 0, "button dbl = %d%d%d", p->m_Dbl & 1, p->m_Dbl >> 1 & 1, p->m_Dbl >> 2 & 1);
    DebugPrintf(p->m_X, p->m_Y, 0, "I");
    const char *mark = "_oI-";
    DebugPrintf(x, y + 6, 0, "%c", mark[p->m_Count & 3]);
    DebugPrintf(x, y + 7, 0, "%02X%02X%02X%02X", p->m_Data[0], p->m_Data[1], p->m_Data[2], p->m_Data[3]);
    DebugPrintf(x, y + 8, 0, "F");
    DebugPrintf(x + 1, y + 8, 0, "/");
    DebugPrintf(x + 2, y + 8, 0, "-");
}

void Set_bg_mode(u32 mode, u8 r, u8 g, u8 b) {
    switch (mode) {
    case BG_MODE_NONE:
        Sys.m_DBuff.giftag1.NLOOP = REGS_DRAW;
        Sys.m_DBuff.giftag0.NLOOP = REGS_DRAW;
        break;
    case BG_MODE_COLOR:
        Sys.m_DBuff.giftag1.NLOOP = REGS_DRAW_CLEAR;
        Sys.m_DBuff.giftag0.NLOOP = REGS_DRAW_CLEAR;
        Sys.m_BgColor = r | (g << 8) | (b << 16);
        break;
    }
}

/* GUESS: the name. The game's own form of sceGsExecStoreImage(): the last bytes of a picture that does not fill its last quadword arrive too.
   Gives 0, -1: the time is over */
int execStoreImage(sceGsStoreImage *sp, u128 *pDst) {
    static u32 s_VifCode[4] __attribute__((aligned(16))) = { 0x06000000, 0, 0, 0 };
    u8 buf[16] __attribute__((aligned(16)));
    u32 count = 0;
    int bytes = 0;  /* behind the last whole quadword */
    int qwords = 0; /* behind the last whole block */
    int blocks = 0; /* quadwords that the DMA fetches, in blocks of 8 */
    int rest = 0;   /* quadwords that nobody needs */
    int lines = 0;
    int size;
    int all; /* quadwords of whole lines */
    int i;
    int w = sp->trxreg.data & 0xFFF;
    int h = sp->trxreg.data >> 32 & 0xFFF;
    u64 psm = sp->bitbltbuf.data >> 24 & 0x3F;

    switch (psm) {
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMZ32:
        size = w * h * 4;
        bytes = size & 15;
        qwords = (size >> 4) & 7;
        blocks = (size >> 4) & ALIGN_8;
        if (bytes == 0) {
            lines = h;
            rest = 0;
        } else {
            lines = (h + 3) & ~3;
            all = (w * lines) >> 2;
            rest = all - blocks - qwords - 1;
        }
        break;
    case SCE_GS_PSMCT24:
    case SCE_GS_PSMZ24:
        size = w * h * 3;
        bytes = size & 15;
        qwords = (size >> 4) & 7;
        blocks = (size >> 4) & ALIGN_8;
        if (bytes == 0) {
            lines = h;
            rest = 0;
        } else {
            lines = (h + 15) & ~15;
            all = (w * lines * 3) >> 4;
            rest = all - blocks - qwords - 1;
        }
        break;
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        size = w * h * 2;
        bytes = size & 15;
        qwords = (size >> 4) & 7;
        blocks = (size >> 4) & ALIGN_8;
        if (bytes == 0) {
            lines = h;
            rest = 0;
        } else {
            lines = (h + 7) & ALIGN_8;
            all = (w * lines) >> 3;
            rest = all - blocks - qwords - 1;
        }
        break;
    case SCE_GS_PSMT8:
    case SCE_GS_PSMT8H:
        size = w * h;
        bytes = size & 15;
        qwords = (size >> 4) & 7;
        blocks = (size >> 4) & ALIGN_8;
        if (bytes == 0) {
            lines = h;
            rest = 0;
        } else {
            lines = (h + 7) & ALIGN_8;
            all = (w * lines) >> 4;
            rest = all - blocks - qwords - 1;
        }
        break;
    case SCE_GS_PSMT4:
    case SCE_GS_PSMT4HL:
    case SCE_GS_PSMT4HH:
        size = (w * h) >> 1;
        bytes = size & 15;
        qwords = ((w * h) >> 5) & 7;
        blocks = ((w * h) >> 5) & ALIGN_8;
        if (bytes == 0) {
            lines = h;
            rest = 0;
        } else {
            lines = (h + 7) & ALIGN_8;
            all = (w * lines) >> 5;
            rest = all - blocks - qwords - 1;
        }
        break;
    }
    if (bytes != 0) {
        *(u64 *)UNCACHED(&sp->trxreg) = (sp->trxreg.data & 0xFFF) | (u64)lines << 32;
    }
    while (*D1_CHCR & D_CHCR_START) {
        if (count++ > TIME_LIMIT) {
            scePrintf("sceGsExecStoreImage: DMA Ch.1 does not terminate\r\n");
            return -1;
        }
    }
    u64 mask = sceGsPutIMR((sceGsGetIMR() | 0x200) & 0x7E00);
    *GS_CSR = GS_CSR_FINISH;
    *D1_QWC = 7;
    if (((u32)sp & SPR) == SPR) {
        *D1_MADR = ((u32)sp & 0x0FFFFFFF) | 0x80000000;
    } else {
        *D1_MADR = (u32)sp & 0x0FFFFFFF;
    }
    *D1_CHCR = D_CHCR_START | 1;
    while (*D1_CHCR & D_CHCR_START) {
        if (count++ > TIME_LIMIT) {
            scePrintf("sceGsExecStoreImage: DMA Ch.1 does not terminate\r\n");
            return -1;
        }
    }
    while (!(*GS_CSR & GS_CSR_FINISH)) {
        if (count++ > TIME_LIMIT) {
            scePrintf("sceGsExecStoreImage: GS does not terminate\r\n");
            *VIF1_FIFO = *(u128 *)s_VifCode;
            return -1;
        }
    }
    *VIF1_STAT = 0x00800000;
    *GS_BUSDIR = 1;
    if (blocks != 0) {
        *D1_QWC = blocks;
        if (((u32)pDst & SPR) == SPR) {
            *D1_MADR = ((u32)pDst & 0x0FFFFFFF) | 0x80000000;
        } else {
            *D1_MADR = (u32)pDst & 0x0FFFFFFF;
        }
        *D1_CHCR = D_CHCR_START;
        while (*D1_CHCR & D_CHCR_START) {
            if (count++ > TIME_LIMIT) {
                scePrintf("sceGsExecStoreImage: DMA Ch.1 (GS->MEM) does not terminate\r\n");
                *GS_CSR = 0x100;
                *GS_BUSDIR = 0;
                *GIF_CTRL = 1;
                *VIF1_FBRST = 1;
                return -1;
            }
        }
    }
    for (i = 0; i < qwords; i++) {
        while (!(*VIF1_STAT & VIF1_FQC)) {
            if (count++ > TIME_LIMIT) {
                scePrintf("sceGsExecStoreImage: Enough data does not reach VIF1\n");
                *GS_CSR = 0x100;
                *GS_BUSDIR = 0;
                *GIF_CTRL = 1;
                *VIF1_FBRST = 1;
                return -1;
            }
        }
        pDst[blocks + i] = *VIF1_FIFO;
    }
    if (bytes != 0) {
        while (!(*VIF1_STAT & VIF1_FQC)) {
            if (count++ > TIME_LIMIT) {
                scePrintf("sceGsExecStoreImage: Enough data does not reach VIF1\n");
                *GS_CSR = 0x100;
                *GS_BUSDIR = 0;
                *GIF_CTRL = 1;
                *VIF1_FBRST = 1;
                return -1;
            }
        }
        *(u128 *)buf = *VIF1_FIFO;
        for (i = 0; i < bytes; i++) {
            ((u8 *)&pDst[blocks + qwords])[i] = buf[i];
        }
        for (i = 0; i < rest; i++) {
            while (!(*VIF1_STAT & VIF1_FQC)) {
                if (count++ > TIME_LIMIT) {
                    scePrintf("sceGsExecStoreImage: Enough data does not reach VIF1\n");
                    *GS_CSR = 0x100;
                    *GS_BUSDIR = 0;
                    *GIF_CTRL = 1;
                    *VIF1_FBRST = 1;
                    return -1;
                }
            }
            *(u128 *)buf = *VIF1_FIFO;
        }
    }
    *VIF1_STAT = 0;
    *GS_BUSDIR = 0;
    sceGsPutIMR(mask);
    *GS_CSR = GS_CSR_FINISH;
    *VIF1_FIFO = *(u128 *)s_VifCode;
    return 0;
}
