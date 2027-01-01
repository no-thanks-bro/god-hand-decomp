/* The packets for the drawing hardware: how one begins, and the registers that follow. */
#ifndef PACKET_H
#define PACKET_H

#include "libgraph.h"
#include "types.h"

/* the first word of a DMA tag: its kind and the number of quadwords behind it */
enum {
    DMA_TAG_CNT = 0x10000000, /* what follows, then the next tag stands behind it */
    DMA_TAG_NEXT = 0x20000000, /* what follows, then the tag at the address */
    DMA_TAG_REF = 0x30000000, /* data from another place, the next tag stands behind this one */
    DMA_TAG_CALL = 0x50000000, /* like DMA_TAG_NEXT, DMA_TAG_RET comes back */
    DMA_TAG_RET = 0x60000000,
    DMA_TAG_END = 0x70000000
};

/* commands for VIF1, in the two last words of a DMA tag */
enum {
    VIF1_NOP = 0,
    VIF1_STCYCL = 0x01000000, /* + VIF1_CYCLE */
    VIF1_FLUSH = 0x11000000,
    VIF1_MSCNT = 0x17000000, /* the program goes on */
    VIF1_DIRECT = 0x50000000 /* + the number of quadwords that go to the GIF */
};

/* VIF1 unpacks numbers into the memory of the vector unit: + how many << 16, flags and the place */
enum {
    VIF1_UNPACK_V2_16 = 0x65000000,
    VIF1_UNPACK_V4_32 = 0x6C000000,
    VIF1_UNPACK_V4_16 = 0x6D000000,
    VIF1_UNPACK_V4_8 = 0x6E000000,
    VIF1_UNPACK_USN = 0x4000, /* without a sign */
    VIF1_UNPACK_TOPS = 0x8000 /* the place counts from the start of the present buffer */
};

/* wl quadwords are written, then cl - wl left out */
#define VIF1_CYCLE(cl, wl) ((wl) << 8 | (cl))

/* the address in a DMA tag */
#define DMA_ADDR(p) ((u64)((u32)(p) & 0xFFFFFFF) << 32)

/* a tag for qwc quadwords from another place. GUESS: the names of these two */
inline u64 dmaRef(const void *pData, u32 qwc) {
    return (DMA_TAG_REF | qwc) | DMA_ADDR(pData);
}
/* unpack: the format, the flags and the place */
inline u32 vif1Unpack(u32 unpack, u32 num) {
    return unpack | num << 16;
}

/* the q of SCE_GS_SET_RGBAQ: 1.0f */
#define PACKET_Q_ONE 0x3F800000

/* a register of the GS in a packet */
struct PACKET_REG {
    union {
        u64 data;
        struct { /* SCE_GS_ST */
            f32 s;
            f32 t;
        };
        u32 part[2]; /* the two halves */
    };
    u64 addr;

    void set(u64 value, u64 no) {
        data = value;
        addr = no;
    }
} __attribute__((aligned(16)));

/* The same for a packet that is written word by word; p goes on behind it. GUESS: the names */
inline void putPacketReg(u64 *&p, u64 value, u64 no) {
    p[0] = value;
    p[1] = no;
    p += 2;
}

inline void putPacketSt(u64 *&p, f32 s, f32 t) {
    ((f32 *)p)[0] = s;
    ((f32 *)p)[1] = t;
    p[1] = SCE_GS_ST;
    p += 2;
}
/* a GIF tag for registers with their numbers */
inline void putGifTag(u64 *&p, u64 tag) {
    p[0] = tag;
    ((u32 *)p)[2] = SCE_GIF_PACKED_AD;
    ((u32 *)p)[3] = 0;
    p += 2;
}

/* a tag of the DMA controller; the two last words go to VIF1 */
struct PACKET_TAG {
    u64 dma;    /* 0x0 */
    u32 vif[2]; /* 0x8 */

    void set(u64 tag, u32 vif0, u32 vif1) {
        dma = tag;
        vif[0] = vif0;
        vif[1] = vif1;
    }
    void setVif(u32 vif0, u32 vif1) {
        vif[0] = vif0;
        vif[1] = vif1;
    }
    /* qwc quadwords behind it go straight to the GIF; flush: VIF1_FLUSH, or VIF1_NOP */
    void setDirect(u32 qwc, u32 flush) {
        dma = DMA_TAG_CNT | qwc;
        vif[0] = flush;
        vif[1] = VIF1_DIRECT | qwc;
    }
    /* the same with quadwords from another place; the next tag stands behind this one */
    void setRef(const void *pData, u32 qwc) {
        dma = DMA_TAG_REF | qwc | (u64)((u32)pData & 0xFFFFFFF) << 32;
        vif[0] = VIF1_NOP;
        vif[1] = VIF1_DIRECT | qwc;
    }
};

/* The start of a packet: qwc quadwords go straight to the GIF, the first of them is the tag in here. */
struct PACKET_HEAD {
    u64 dma;     /* 0x00 */
    u32 vif[2];  /* 0x08 */
    u64 gif;     /* 0x10 */
    u64 gifRegs; /* 0x18 */

    void setDma(u32 qwc) {
        dma = DMA_TAG_CNT | qwc;
        vif[0] = VIF1_FLUSH;
        vif[1] = VIF1_DIRECT | qwc;
    }
    void setGif(u64 tag, u64 regs) {
        gif = tag;
        gifRegs = regs;
    }
};

/* the packet of Gp_draw_poly4, as far as others change it */
struct GP_POLY4_WORK {
    PACKET_HEAD head;    /* 0x00 */
    PACKET_REG texFlush; /* 0x20 */
    PACKET_REG alpha;    /* 0x30 */
    PACKET_REG test;     /* 0x40 */
};

/* the packet of Gp_draw_polyFT4, as far as others change it */
struct GP_FT4_WORK {
    u8 field_0x000[0x1A0]; /* 0x000 */
    PACKET_REG test;       /* 0x1A0 */
};

/* the packet of Gp_draw_polyG4, as far as others change it */
struct GP_G4_WORK {
    PACKET_HEAD head;    /* 0x00 */
    PACKET_REG texFlush; /* 0x20 */
    PACKET_REG alpha;    /* 0x30 */
    PACKET_REG test;     /* 0x40 */
};

/* the packet of Gp_draw_fan, as far as others change it */
struct GP_FAN_WORK {
    u8 field_0x000[0x160]; /* 0x000 */
    PACKET_HEAD head;      /* 0x160 */
    PACKET_REG texFlush;   /* 0x180 */
    PACKET_REG alpha;      /* 0x190 */
    PACKET_REG test;       /* 0x1A0 */
};

#endif
