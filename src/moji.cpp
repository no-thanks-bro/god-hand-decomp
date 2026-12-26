#include <new>
#include <stdarg.h>
#include "moji.h"
#include "Sys.h"
#include "cDir.h"
#include "display.h"
#include "include_asm.h"
#include "memory.h"

extern "C" int vsprintf(char *text, const char *format, va_list args);

/* the letters lie in a picture of 256 by 32 points, 32 beside each other */
struct MOJI_WORK {
    u64 m_Unknown0; /* 0x00 */
    u8 m_Width;     /* 0x08 */
    u8 m_Height;    /* 0x09 */
    u16 m_Unknowna; /* 0x0A */
    u16 m_X;        /* 0x0C where the next text goes on */
    u16 m_Y;        /* 0x0E */
    u16 m_StartX;   /* 0x10 */
    u16 m_Count;    /* 0x12 letters of this frame */
    void *m_pTim2;  /* 0x14 */
};

enum {
    MOJI_SIZE = 8
};

static MOJI_WORK s_Work;
static char s_Text[0x200];

void drawText(const char *pText, int x, int y, u32 color, u32 z);

int isTextOff(int type) {
    return 1;
}

int isOutY(int y) {
    if (y < -s_Work.m_Height) {
        return 1;
    }
    return y > DISPLAY_H * 2 + s_Work.m_Height;
}

/* cuts the text off at the right side, too */
int isOutX(int x, int length) {
    if (x >= DISPLAY_W) {
        return 1;
    }
    int room = DISPLAY_W - x;
    if (room < length * s_Work.m_Width) {
        int num = room / s_Work.m_Width;
        if (num < 0) {
            return 1;
        }
        s_Text[num] = 0;
    }
    return 0;
}

inline int makeText(const char *format, va_list args) {
    int length = vsprintf(s_Text, format, args);
    if (length + 1 >= (int)sizeof(s_Text)) {
        *(int *)0x11111111 = 0;
    }
    return length;
}

void printText(int width, int height, int x, int y, int color, int type, u32 z, const char *format, va_list args) {
    if (isTextOff(type)) {
        return;
    }
    if (isOutY(y)) {
        return;
    }
    Moji_size_set(width, height);
    if (isOutX(x, makeText(format, args))) {
        return;
    }
    drawText(s_Text, x, y, color, z);
    Moji_size_set(0, 0);
}

void printText(int x, int y, int color, int type, u32 z, const char *format, va_list args) {
    if (isTextOff(type)) {
        return;
    }
    if (isOutY(y)) {
        return;
    }
    if (isOutX(x, makeText(format, args))) {
        return;
    }
    drawText(s_Text, x, y, color, z);
}

void printf(int width, int height, int x, int y, int color, int type, const char *format, ...) {
    va_list args;
    va_start(args, format);
    printText(width, height, x, y, color, type, 0, format, args);
}

void printf(int x, int y, int color, int type, const char *format, ...) {
    va_list args;
    va_start(args, format);
    printText(x, y, color, type, 0, format, args);
}

void DebugPrintf(s16 x, s16 y, int color, const char *format, ...) {
    int width;
    int height;
    width = height = MOJI_SIZE;
    x *= MOJI_SIZE;
    y *= MOJI_SIZE;
    if (y < -height || y > DISPLAY_H * 2 + height) {
        return;
    }
    if (x >= DISPLAY_W) {
        return;
    }
    va_list args;
    va_start(args, format);
    int length = makeText(format, args);
    int room = DISPLAY_W - x;
    if (room < length * width) {
        room /= width;
        if (room < 0) {
            return;
        }
        s_Text[room] = 0;
    }
    drawText(s_Text, x, y, color, 0);
}

int getPicNo(char letter);

INCLUDE_ASM(drawText__FPCciiUiUi);

/* the four signs of the buttons stand behind the letters */
int getPicNo(char letter) {
    switch (letter) {
    case 1:
        return '}';
    case 2:
        return '`';
    case 3:
        return '|';
    case 4:
        return '{';
    default:
        return letter;
    }
}

void initMoji() {
    s_Work.m_Unknowna = 0;
    s_Work.m_Width = MOJI_SIZE;
    s_Work.m_Height = MOJI_SIZE;
    s_Work.m_pTim2 = _MemoryAlloc(0x1000, 0x40, SystemHeap);
    if (!(Sys.m_Flag58c[2] & 0x4000)) {
        Dir.read("/etc/moji8.tm2", s_Work.m_pTim2);
    } else {
        Dir.read("/etc/moji81.tm2", s_Work.m_pTim2);
    }
}

void Moji_size_set(u8 width, u8 height) {
    if (width && height) {
        s_Work.m_Width = width;
        s_Work.m_Height = height;
    } else {
        s_Work.m_Width = MOJI_SIZE;
        s_Work.m_Height = MOJI_SIZE;
    }
}
