/* The scores are those of -O0 without -g. With -g stopCk has 26 instructions (the game 22) and bitCkTop 27 (25): process/leads/classFADE.md.
   move__9classFADE MATCHES as a whole (214 instructions), and so do the inline functions it brings, __7GP_INFO and stopCk__FUi. It waits only for the
   third one, bitCkTop__FPCUiUi (include/bit.h, 23 of 25 instructions): all three must be written at once, or the build refuses the file.
   Stuck there: the game loads the word into a2, `and v0,a1,a2; sltu a1,zero,v0; daddu v0,a1; andi a1,v0,0xff; daddu v0,a1`, a byte made wide again; ours ends
   after the sltu. Excluded with -O0: about 90 forms (!=, > 0, ? :, !!, casts to u8, s8, u16, & 0xFF, && true, ^ 1, with the results u8, s8, u16, s16, int, u32, bool);
   a local variable goes to the stack. A result of 64 bits gives the game's registers, but dsll32/dsrl32 in place of the andi.
   Next: an expression of type u8 that the compiler does not simplify; the FAKE test of FADE_ON here has the same two instructions too many for the plain
   form, so perhaps one cause for both (an option of the compiler for this file besides -O0). */
#include "Sys.h"
#include "classFADE.h"
#include "display.h"

void classFADE::move() {
    int d;
    u8 r, g, b, a;
    u32 color;

    if (stopCk(14)) {
        return;
    }
    if ((m_Status ^ FADE_ON) & FADE_ON) { /* FAKE: the plain test for a bit that is off has two instructions less */
        return;
    }
    if (m_Time == m_Count) {
        if (!(m_Status & FADE_KEEP)) {
            m_Status = 0;
        } else {
            m_Status |= FADE_END;
        }
        r = m_To.c.r;
        g = m_To.c.g;
        b = m_To.c.b;
        a = m_To.c.a;
        goto draw; /* FAKE: the jump into the other branch; the code of this file is not optimised and shows it */
    } else {
        r = m_From.c.r;
        d = m_To.c.r - r;
        r += m_Count * d / m_Time;
        g = m_From.c.g;
        d = m_To.c.g - g;
        g += m_Count * d / m_Time;
        b = m_From.c.b;
        d = m_To.c.b - b;
        b += m_Count * d / m_Time;
        a = m_From.c.a;
        d = m_To.c.a - a;
        a += m_Count * d / m_Time;
        m_Count++;
    draw:
        GP_INFO info;
        info.m_Flag = GP_INFO::TEST | GP_INFO::ALPHA;
        if (m_Status & FADE_NO_ZTEST2) {
            info.m_Test = 0x30000;
        } else if (m_Status & FADE_NO_ZTEST) {
            info.m_Test = 0x30000;
        } else {
            info.m_Test = 0x70000;
        }
        info.m_Alpha = m_Alpha;
        color = (a << 24) | (b << 16) | (g << 8) | r;
        Gp_draw_rect(m_X, m_Y, 0xFFFFL - m_Priority, m_W, m_H, color, 0.0f, &info, m_OtType, m_OtNo, 0);
    }
}
