/* The letters on the screen; their packets stand in a buffer for each of the two pictures. */
#ifndef CFONT_H
#define CFONT_H

#include "types.h"
#include "cOtManager.h"
#include "tim2.h"

/* the sets of letters; the four highest bits of a code are the number of its set */
enum eFontKind {
    FONT_KIND_0 = 0,
    FONT_KIND_1 = 1,
    FONT_KIND_ROOM = 2, /* it comes with the data of the room */
    FONT_KIND_3 = 3,
    FONT_KIND_4 = 4,
    FONT_KIND_NUM = 5
};

/* The table of a set (its file is "MSA"): the letters stand in cells of the same size, from left to right.
   GUESS: the names of the types and of their members */
struct FONT_CHAR {
    u32 attr : 8;    /* bit 0: the letter makes no sound */
    u32 left : 6;    /* its first column in the cell */
    u32 top : 6;
    u32 right : 6;   /* its last column */
    u32 bottom : 6;
};

struct FONT_TABLE {
    u16 num;            /* 0x0 */
    u16 w;              /* 0x2 of the texture */
    u16 h;              /* 0x4 */
    u8 cellW;           /* 0x6 */
    u8 cellH;           /* 0x7 */
    FONT_CHAR chars[0]; /* 0x8 */
};

struct FONT_WORK {
    TEX_PACK *m_pTex;     /* 0x0 */
    FONT_TABLE *m_pTable; /* 0x4 */
    s16 m_W;              /* 0x8 of the texture */
    s16 m_H;              /* 0xA */
    s16 m_CellW;          /* 0xC */
    s16 m_CellH;          /* 0xE */
};

class cFont {
public:
    enum {
        PACKET_SIZE = 0x15000,
        TEXTURE_ADDR = 0x3B00, /* the place of the letters in the memory of the GS */
        CLUT_ADDR = 0x1CF0,
        SPACE_WIDTH_JP = 8,
        SPACE_WIDTH = 4,
        OT_NO_AUTO = 0xFFFFFFFF
    };
    /* the code of a letter */
    enum {
        CODE_NO_MASK = 0xFFF,     /* its number in the set */
        CODE_KIND_MASK = 0xF000,  /* eFontKind */
        CODE_KIND_SHIFT = 12
    };
    /* m_Align: where the letter stands to its place */
    enum {
        ALIGN_LEFT = 0x01,
        ALIGN_CENTER = 0x02,
        ALIGN_RIGHT = 0x04,
        ALIGN_TOP = 0x08,
        ALIGN_MIDDLE = 0x10,
        ALIGN_BOTTOM = 0x20
    };

    void systemInit();
    s16 getWidth(u16 code);
    s16 getHeight(u16 code);
    s16 getLetterHeight(u16 code); /* GUESS: the name; without the empty lines above it */
    u8 getAttr(u16 code); /* GUESS: the name; bit 0: the letter makes no sound */
    void roomInit();
    void setTextureAddr(eFontKind kind, u32 *pTexData, u32 *pTableData);
    void move();
    void setParam(u32 color, u16 a, f32 x, f32 y, f32 z, eOtType type, u32 no);
    void resetPacket();
    void *allocPacket(u32 size); /* 0: the buffer is full */
    void startPacket();
    void setTexture(u32 kind);
    void setColor(u32 color); /* red in the lowest byte */
    u16 draw(u16 code, f32 x, f32 y, f32 z); /* the width of the letter */
    void setOtType(eOtType type);
    void setOtNo(u32 no); /* OT_NO_AUTO: one that fits the type */
    void endPacket();     /* the packets since startPacket() are drawn */

    FONT_WORK m_Font[FONT_KIND_NUM]; /* 0x00000 */
    u8 m_Packet[2][PACKET_SIZE];     /* 0x00050 */
    u8 *m_pPacketStart;              /* 0x2A050 */
    u8 *m_pPacket;                   /* 0x2A054 the free part of the buffer */
    u8 *m_pPacketEnd;                /* 0x2A058 */
    u32 m_Kind;                      /* 0x2A05C the set in the memory of the GS, FONT_KIND_NUM: none */
    eOtType m_OtType;                /* 0x2A060 */
    u32 m_OtNo;                      /* 0x2A064 */
    f32 m_ScaleX;                    /* 0x2A068 */
    f32 m_ScaleY;                    /* 0x2A06C */
    u32 m_Align;                     /* 0x2A070 */
    u32 field_0x2a074;               /* 0x2A074 */
    u16 field_0x2a078;               /* 0x2A078 */
    f32 field_0x2a07c;               /* 0x2A07C */
    f32 field_0x2a080;               /* 0x2A080 */
    f32 field_0x2a084;               /* 0x2A084 */
    f32 field_0x2a088;               /* 0x2A088 */
    u32 m_PacketMax;                 /* 0x2A08C the most that was ever used */
    /* size 0x2A090 */
};

extern cFont *Font;
inline cFont *&getFont() { return Font; }

#endif
