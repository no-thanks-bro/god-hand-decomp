#include "bg_mode.h"
#include "Sys.h"
#include "include_asm.h"

/* registers that begin a picture: the drawing environments of both contexts, and the clearing behind them */
enum {
    REGS_DRAW = 16,
    REGS_DRAW_CLEAR = 22
};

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

INCLUDE_ASM(func_0030E660);
