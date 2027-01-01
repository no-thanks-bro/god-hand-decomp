#include <new>

#include "cCamera.h"
#include "cObjBase.h"
#include "classCFILTER_TAG.h"
#include "cOtManager.h"
#include "display.h"
#include "fpu.h"
#include "gp.h"
#include "libvu0.h"
#include "math.h"
#include "libgraph.h"
#include "mtx.h"
#include "Quaternion.h"
#include "packet.h"
#include "range.h"
#include "Sys.h"
#include "texture.h"
#include "tim2.h"
#include "vec.h"

void Quaternion::GetEulerXYZ(cVec &rot) const {
    f32 x2 = x + x;
    f32 y2 = y + y;
    f32 z2 = z + z;
    f32 s = -(x * z2 - w * y2);
    if (s >= 1.0f) {
        s = 1.0f;
    } else if (s <= -1.0f) {
        s = -1.0f;
    }
    f32 ang = asinf(s);
    rot.y = ang;
    f32 xx = x * x2;
    f32 xy = x * y2;
    f32 zz = z * z2;
    f32 wz = w * z2;
    if (ang < PI / 2.0f) {
        if (ang > -PI / 2.0f) {
            f32 yy = y * y2;
            rot.x = capVu0Atan2(y * z2 + w * x2, 1.0f - (xx + yy));
            rot.z = capVu0Atan2(xy + wz, 1.0f - (yy + zz));
        } else {
            rot.x = -capVu0Atan2(xy - wz, 1.0f - (xx + zz));
            rot.z = 0.0f;
        }
    } else {
        rot.x = capVu0Atan2(xy - wz, 1.0f - (xx + zz));
        rot.z = 0.0f;
    }
}

void Quaternion::SetEulerXYZ(const cVec &rot) {
    f32 angX = rot.x * 0.5f;
    f32 angY = rot.y * 0.5f;
    f32 angZ = rot.z * 0.5f;
    f32 sinX = sinf(angX);
    f32 cosX = cosf(angX);
    f32 sinY = sinf(angY);
    f32 cosY = cosf(angY);
    f32 sinZ = sinf(angZ);
    f32 cosZ = cosf(angZ);
    x = sinX * cosY * cosZ - cosX * sinY * sinZ;
    y = cosX * cosZ * sinY + sinX * sinZ * cosY;
    z = cosX * cosY * sinZ - sinX * sinY * cosZ;
    w = cosX * cosZ * cosY + sinX * sinZ * sinY;
}

void Quaternion::Interpolate(const Quaternion &a, const Quaternion &b, f32 rate) {
    f32 sign = 1.0f;
    f32 dot = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    if (dot < 0.0f) {
        sign = -1.0f;
    }
    dot *= sign;
    f32 rateA;
    f32 rateB;
    if (dot < 0.99999f) {
        f32 s = sqrtf(1.0f - dot * dot);
        f32 ang = capVu0Atan2(s, dot);
        f32 inv = 1.0f / s;
        rateB = sinf(rate * ang) * inv;
        rateA = sinf((1.0f - rate) * ang) * inv;
    } else {
        rateB = rate;
        rateA = 1.0f - rateB;
    }
    rateB *= sign;
    x = a.x * rateA + b.x * rateB;
    y = a.y * rateA + b.y * rateB;
    z = a.z * rateA + b.z * rateB;
    w = a.w * rateA + b.w * rateB;
}

void Quaternion::SetVectorRotation(const cVec &from, const cVec &to) {
    cVec axis = from.cross(to);
    f32 dot = from.dot(to);
    dot = limit2(dot, -1.0f, 1.0f);
    f32 s = sqrtf((dot + 1.0f) * 2.0f);
    f32 inv = 1.0f / s;
    x = axis.x * inv;
    y = axis.y * inv;
    z = axis.z * inv;
    w = s * 0.5f;
}

void Quaternion::SetCoordinateRotationZ(const cVec &dir, const cVec &up) {
    cVec z(dir);
    cVec x = up.cross(z).normalize();
    cVec y = z.cross(x).normalize();
    cMatrix mtx;
    sceVu0UnitMatrix(mtx.m);
    mtx.m[0][0] = x.x;
    mtx.m[0][1] = x.y;
    mtx.m[0][2] = x.z;
    mtx.m[1][0] = y.x;
    mtx.m[1][1] = y.y;
    mtx.m[1][2] = y.z;
    mtx.m[2][0] = z.x;
    mtx.m[2][1] = z.y;
    mtx.m[2][2] = z.z;
    SetRotationMatrix(mtx);
}

void Quaternion::SetCoordinateRotationXZ(const cVec &side, const cVec &dir) {
    cVec z(dir);
    cVec y = z.cross(side).normalize();
    cVec x = y.cross(z).normalize();
    cMatrix mtx;
    sceVu0UnitMatrix(mtx.m);
    mtx.m[0][0] = x.x;
    mtx.m[0][1] = x.y;
    mtx.m[0][2] = x.z;
    mtx.m[1][0] = y.x;
    mtx.m[1][1] = y.y;
    mtx.m[1][2] = y.z;
    mtx.m[2][0] = z.x;
    mtx.m[2][1] = z.y;
    mtx.m[2][2] = z.z;
    SetRotationMatrix(mtx);
}

cVec Quaternion::Rotate(const cVec &v) const {
    Quaternion r = *this * Quaternion(v.x, v.y, v.z, 0.0f) * Conjugate();
    return cVec(r.x, r.y, r.z);
}

void MtxInitRotAxis(cMatrix &mtx, const cVec &axis, const cVec &pos, f32 ang) {
    cMatrix rot;
    cMatrix back;
    if (axis.x == 0.0f && axis.z == 0.0f) {
        f32 angZ = -capVu0Atan2(axis.y, 0.0f);
        sceVu0RotMatrixZ(rot, UnitMtx, angZ);
    } else {
        f32 angY = capVu0Atan2(axis.z, axis.x);
        sceVu0RotMatrixY(rot, UnitMtx, angY);
        sceVu0RotMatrixZ(rot, rot, -capVu0Atan2(axis.y, fpuSqrt(axis.x * axis.x + axis.z * axis.z)));
    }
    sceVu0TransposeMatrix(back, rot);
    sceVu0RotMatrixX(rot, rot, ang);
    sceVu0MulMatrix(mtx, back, rot);
    f32 ofs[4];
    MtxApply(ofs, mtx, pos);
    sceVu0SubVector(mtx[3], pos, ofs);
    mtx[3][3] = 1.0f;
}

void *Gp_allocPacket(u32 size) {
    return Gp_alloc(size);
}

void Gp_init() {
    Gp_reset();
}

u8 g_GpWork[2][GP_WORK_SIZE] __attribute__((aligned(16)));
u8 *g_pGpWork;

void Gp_reset() {
    g_pGpWork = g_GpWork[Sys.m_FrameNo & 1];
}

void *Gp_alloc(u32 size) {
    u8 *p = g_pGpWork;
    u8 *next = p + size;
    if (next > g_GpWork[Sys.m_FrameNo & 1] + GP_WORK_SIZE) {
        return 0;
    }
    g_pGpWork = next;
    return p;
}

/* the start of all packets here: they take the texture memory new, mix with what is there and look at the depth */
struct GP_PACKET {
    PACKET_HEAD head;    /* 0x00 */
    PACKET_REG texFlush; /* 0x20 */
    PACKET_REG alpha;    /* 0x30 */
    PACKET_REG test;     /* 0x40 */
    u64 gif;             /* 0x50 */
    u64 gifRegs;         /* 0x58 */

    void init(u32 qwc) {
        head.setDma(qwc);
        head.setGif(SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_PACKED, 3), SCE_GIF_PACKED_AD * 0x111);
        texFlush.set(0xFF, SCE_GS_TEXFLUSH);
        alpha.set(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
        test.set(SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL), SCE_GS_TEST_1);
    }
    void setGif(u64 tag) {
        gif = tag;
        gifRegs = SCE_GIF_PACKED_AD;
    }
};

struct GP_LINE_PACKET : public GP_PACKET {
    PACKET_REG rgbaq;  /* 0x60 */
    PACKET_REG xyz[2]; /* 0x70 */
};

struct GP_POLY3_PACKET : public GP_PACKET {
    PACKET_REG rgbaq;  /* 0x60 */
    PACKET_REG xyz[3]; /* 0x70 */
};

struct GP_POLY4_PACKET : public GP_PACKET {
    PACKET_REG rgbaq;  /* 0x60 */
    PACKET_REG xyz[4]; /* 0x70 */
};

struct GP_POLYG4_PACKET : public GP_PACKET {
    struct {
        PACKET_REG rgbaq;
        PACKET_REG xyz;
    } point[4]; /* 0x60 */
};

inline u64 getRgbaq(u32 color) {
    f32 q = 1.0f;
    return SCE_GS_SET_RGBAQ(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, (color >> 24) & 0xFF, *(u32 *)&q);
}

/* the place in the list of what is drawn from behind to the front */
inline int getOtNo(int z) {
    int no = ((0x400 - (z >> 8)) & 0xFFF) + 50;
    if (no >= 0x400) {
        no = 0x3FF;
    }
    return no;
}

/* a place in the picture. GUESS: the name */
class cIVec {
public:
    union {
        struct {
            int x;
            int y;
            int z;
            int w;
        };
        int v[4];
    };

    operator int *() { return v; }
} __attribute__((aligned(16)));

/* the registers of a transfer into the memory of the GS, and the tag of the picture behind them */
struct GP_TRANS_REGS {
    PACKET_REG gif;      /* 0x00 */
    struct {
        u32 src;
        u32 dst;
        u64 addr;
    } __attribute__((aligned(16))) bitblt; /* 0x10 */
    PACKET_REG trxPos;                     /* 0x20 */
    PACKET_REG trxReg;                     /* 0x30 */
    PACKET_REG trxDir;                     /* 0x40 */
    PACKET_REG imageGif;                   /* 0x50 */
};

/* a transfer; the picture itself stays where it is */
struct GP_TRANS {
    PACKET_TAG tag;      /* 0x00 */
    GP_TRANS_REGS regs;  /* 0x10 */
    PACKET_TAG image;    /* 0x70 */
    PACKET_TAG flushTag; /* 0x80 */
    PACKET_REG flushGif; /* 0x90 */
    PACKET_REG texFlush; /* 0xA0 */
};

/* the pieces of a GP_TRANS */
#define GP_TRANS_TAG(trans) \
    (trans).tag.dma = DMA_TAG_CNT | 6; \
    (trans).tag.vif[0] = VIF1_FLUSH; \
    (trans).tag.vif[1] = VIF1_DIRECT | 6

#define GP_TRANS_IMAGE(trans, pImage, qwc) \
    (trans).image.dma = DMA_TAG_REF | (qwc) | DMA_ADDR(pImage); \
    (trans).image.vif[0] = VIF1_NOP; \
    (trans).image.vif[1] = VIF1_DIRECT | (qwc)

#define GP_TRANS_FLUSH(trans, code) \
    (trans).flushTag.dma = DMA_TAG_CNT | 2; \
    (trans).flushTag.vif[0] = code; \
    (trans).flushTag.vif[1] = VIF1_DIRECT | 2; \
    (trans).flushGif.data = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1); \
    (trans).flushGif.addr = SCE_GIF_PACKED_AD; \
    (trans).texFlush.data = 0xFF; \
    (trans).texFlush.addr = SCE_GS_TEXFLUSH

/* a picture or a palette of w * h dots, qwc quadwords long */
#define GP_TRANS_SET(trans, pImage, qwc, tbp, tbw, psm, w, h) \
    GP_TRANS_TAG(trans); \
    (trans).regs.gif.data = SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1); \
    (trans).regs.gif.addr = SCE_GIF_PACKED_AD; \
    *(u64 *)&(trans).regs.bitblt = SCE_GS_SET_BITBLTBUF(0, 0, 0, tbp, tbw, psm); \
    (trans).regs.bitblt.addr = SCE_GS_BITBLTBUF; \
    (trans).regs.trxPos.data = SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0); \
    (trans).regs.trxPos.addr = SCE_GS_TRXPOS; \
    (trans).regs.trxReg.data = SCE_GS_SET_TRXREG(w, h); \
    (trans).regs.trxReg.addr = SCE_GS_TRXREG; \
    (trans).regs.trxDir.data = 0; \
    (trans).regs.trxDir.addr = SCE_GS_TRXDIR; \
    (trans).regs.imageGif.data = SCE_GIF_SET_TAG(qwc, 1, 0, 0, SCE_GIF_IMAGE, 0); \
    (trans).regs.imageGif.addr = 0; \
    GP_TRANS_IMAGE(trans, pImage, qwc); \
    GP_TRANS_FLUSH(trans, VIF1_FLUSH)

/* the start of all packets with a texture: the picture and its palette go to the GS first */
struct GP_TEX_PACKET {
    GP_TRANS image; /* 0x000 */
    GP_TRANS clut;  /* 0x0B0 */

    void setImage(const void *pImage, u32 qwc, u32 tbp, int tbw, int psm, int w, int h) {
        GP_TRANS_SET(image, pImage, qwc, tbp, tbw, psm, w, h);
    }
    void setClut(const void *pImage, u32 qwc, u32 tbp, int tbw, int psm, int w, int h) {
        GP_TRANS_SET(clut, pImage, qwc, tbp, tbw, psm, w, h);
    }
};

void setTexPack(GP_TEX_PACKET *pPacket, u32 *pTex, u32 tbp, u32 cbp, sceGsTex0 *pTex0);
void setTexTim2(GP_TEX_PACKET *pPacket, u32 *pTex, u32 tbp, u32 cbp, sceGsTex0 *pTex0);
void setTexTim2Fast(GP_TEX_PACKET *pPacket, u32 *pTex, u32 tbp, u32 cbp, sceGsTex0 *pTex0);
void setTransImageFast(GP_TEX_PACKET *pPacket, int psm, u32 tbp, int tbw, int w, int h, u8 *pImage);
u64 setTransClut(GP_TEX_PACKET *pPacket, int psm, u32 tbp, int tbw, int w, int h, u8 *pClut);

/* a point of a polygon with a texture */
struct GP_TEX_POINT {
    PACKET_REG st;
    PACKET_REG xyz;
};

/* the start of all polygons with a texture */
struct GP_TEX_POLY_PACKET : public GP_TEX_PACKET {
    PACKET_HEAD head;    /* 0x160 */
    PACKET_REG texFlush; /* 0x180 */
    PACKET_REG alpha;    /* 0x190 */
    PACKET_REG test;     /* 0x1A0 */
    PACKET_REG clamp;    /* 0x1B0 */
    PACKET_REG tex0;     /* 0x1C0 */
    PACKET_REG tex1;     /* 0x1D0 */
    u64 gif;             /* 0x1E0 */
    u64 gifRegs;         /* 0x1E8 */
    PACKET_REG rgbaq;    /* 0x1F0 */

    void setGif(u64 tag) {
        gif = tag;
        gifRegs = SCE_GIF_PACKED_AD;
    }
};

struct GP_POLYFT4_PACKET : public GP_TEX_POLY_PACKET {
    GP_TEX_POINT point[4]; /* 0x200 */
    PACKET_TAG end;        /* 0x280 */
};

/* the points stand behind it, and the end behind them */
struct GP_FAN_PACKET : public GP_TEX_POLY_PACKET {
};

struct GP_SPRITE_TEX_PACKET : public GP_TEX_POLY_PACKET {
    GP_TEX_POINT point[2]; /* 0x200 */
    PACKET_TAG end;        /* 0x240 */
};

/* the texture lies in the memory of the GS already */
struct GP_SPRITE_PACKET {
    PACKET_HEAD head;      /* 0x00 */
    PACKET_REG test;       /* 0x20 */
    u64 gif;               /* 0x30 */
    u64 gifRegs;           /* 0x38 */
    PACKET_REG rgbaq;      /* 0x40 */
    GP_TEX_POINT point[2]; /* 0x50 */
    PACKET_TAG end;        /* 0x90 */

    void setGif(u64 tag) {
        gif = tag;
        gifRegs = SCE_GIF_PACKED_AD;
    }
};

void *Gp_draw_line(const f32 (*pos)[4], u32 color, u32 isScreen, eOtType otType, u32 otNo, const GP_INFO *pInfo) {
    GP_LINE_PACKET *pPacket = (GP_LINE_PACKET *)Gp_allocPacket(sizeof(GP_LINE_PACKET));
    if (pPacket == 0) {
        return 0;
    }
    pPacket->init(8);
    cMatrix mtx;
    cIVec point[2];
    const f32 (*p)[4];
    if (!isScreen) {
        sceVu0CopyMatrix(mtx.m, CamWork()->m_ScreenMtx.m);
        p = &pos[1];
        for (int i = ARRAY_NUM(point); i != 0; i--) {
            sceVu0RotTransPers(point[i - 1], mtx.m, *p--, 0);
        }
    } else {
        p = &pos[1];
        for (int i = ARRAY_NUM(point); i != 0; i--) {
            sceVu0FTOI4Vector(point[i - 1], *p);
            p--;
            point[i - 1].x += (0x800 - DISPLAY_W / 2) * 16;
            point[i - 1].y += DISPLAY_TOP * 16;
        }
    }
    pPacket->setGif(SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_PRIM_LINE | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    f32 q = 1.0f;
    pPacket->rgbaq.data = SCE_GS_SET_RGBAQ(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, (color >> 24) & 0xFF, *(u32 *)&q);
    pPacket->rgbaq.addr = SCE_GS_RGBAQ;
    int z = point[0].z >> 4;
    int no = ((0x400 - (point[0].z >> 8)) & 0xFFF) + 50;
    if (no >= 0x400) {
        no = 0x3FF;
    }
    if (point[0].x <= 0 || point[1].x <= 0 ||
        point[0].x > 0xFFFF || point[1].x > 0xFFFF ||
        point[0].y <= 0 || point[1].y <= 0 ||
        point[0].y > 0xFFFF || point[1].y > 0xFFFF) {
        return pPacket;
    }
    pPacket->xyz[0].set(SCE_GS_SET_XYZ(point[0].x, point[0].y, z), SCE_GS_XYZ3);
    pPacket->xyz[1].set(SCE_GS_SET_XYZ(point[1].x, point[1].y, point[1].z >> 4), SCE_GS_XYZ2);
    if (pInfo != 0 && pInfo->m_Flag & GP_INFO::TEST) {
        pPacket->test.data = pInfo->m_Test;
    }
    if (otType == OT_TYPE_4 || otType == OT_TYPE_8) {
        OtManager.add(otType, otNo, pPacket);
    } else if (no > 0) {
        OtManager.add(otType, no, pPacket);
    }
    return pPacket;
}

void *Gp_draw_poly3(const f32 (*pos)[4], u32 color, u32 isScreen, eOtType otType, u32 otNo) {
    GP_POLY3_PACKET *pPacket = (GP_POLY3_PACKET *)Gp_allocPacket(sizeof(GP_POLY3_PACKET));
    if (pPacket == 0) {
        return 0;
    }
    pPacket->init(9);
    cMatrix mtx;
    cIVec point[3];
    if (!isScreen) {
        sceVu0CopyMatrix(mtx.m, CamWork()->m_ScreenMtx.m);
        const f32 (*p)[4] = &pos[2];
        for (int i = ARRAY_NUM(point); i != 0; i--) {
            sceVu0RotTransPers(point[i - 1], mtx.m, *p--, 0);
        }
    } else {
        const f32 (*p)[4] = &pos[2];
        for (int i = ARRAY_NUM(point); i != 0; i--) {
            sceVu0FTOI4Vector(point[i - 1], *p);
            p--;
            point[i - 1].x += (0x800 - DISPLAY_W / 2) * 16;
            point[i - 1].y += DISPLAY_TOP * 16;
        }
    }
    if (point[0].x <= 0 || point[1].x <= 0 || point[2].x <= 0 ||
        point[0].x > 0xFFFF || point[1].x > 0xFFFF || point[2].x > 0xFFFF ||
        point[0].y <= 0 || point[1].y <= 0 || point[2].y <= 0 ||
        point[0].y > 0xFFFF || point[1].y > 0xFFFF || point[2].y > 0xFFFF ||
        point[0].z <= 0 || point[1].z <= 0 || point[2].z <= 0) {
        return pPacket;
    }
    pPacket->setGif(SCE_GIF_SET_TAG(4, 1, 1, SCE_GS_PRIM_TRI | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    pPacket->rgbaq.set(getRgbaq(color), SCE_GS_RGBAQ);
    int no = getOtNo(point[0].z);
    pPacket->xyz[0].set(SCE_GS_SET_XYZ(point[0].x, point[0].y, point[0].z >> 4), SCE_GS_XYZ3);
    pPacket->xyz[1].set(SCE_GS_SET_XYZ(point[1].x, point[1].y, point[1].z >> 4), SCE_GS_XYZ2);
    pPacket->xyz[2].set(SCE_GS_SET_XYZ(point[2].x, point[2].y, point[2].z >> 4), SCE_GS_XYZ2);
    if (!isScreen) {
        if (no > 0) {
            OtManager.add(otType, no, pPacket);
        }
    } else {
        OtManager.add(otType, otNo, pPacket);
    }
    return pPacket;
}

GP_POLY4_WORK *Gp_draw_poly4(const f32 (*pos)[4], u32 color, u32 num, const GP_INFO *pInfo, eOtType otType, u32 otNo) {
    GP_POLY4_PACKET *pPacket = (GP_POLY4_PACKET *)Gp_alloc(sizeof(GP_POLY4_PACKET));
    if (pPacket == 0) {
        return 0;
    }
    pPacket->init(10);
    cMatrix mtx;
    cIVec point[4];
    const f32 (*p)[4];
    if (!(num & 1)) {
        sceVu0CopyMatrix(mtx.m, CamWork()->m_ScreenMtx.m);
        p = &pos[3];
        for (int i = ARRAY_NUM(point); i != 0; i--) {
            sceVu0RotTransPers(point[i - 1], mtx.m, *p--, 0);
        }
        if (point[0].x <= 0 || point[1].x <= 0 || point[2].x <= 0 || point[3].x <= 0 ||
            point[0].x > 0xFFFF || point[1].x > 0xFFFF || point[2].x > 0xFFFF || point[3].x > 0xFFFF ||
            point[0].y <= 0 || point[1].y <= 0 || point[2].y <= 0 || point[3].y <= 0 ||
            point[0].y > 0xFFFF || point[1].y > 0xFFFF || point[2].y > 0xFFFF || point[3].y > 0xFFFF ||
            point[0].z <= 0 || point[1].z <= 0 || point[2].z <= 0 || point[3].z <= 0) {
            return (GP_POLY4_WORK *)pPacket;
        }
    } else {
        p = &pos[3];
        for (int i = ARRAY_NUM(point); i != 0; i--) {
            sceVu0FTOI4Vector(point[i - 1], *p);
            p--;
            point[i - 1].x += (0x800 - DISPLAY_W / 2) * 16;
            point[i - 1].y += DISPLAY_TOP * 16;
        }
    }
    pPacket->setGif(SCE_GIF_SET_TAG(5, 1, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    f32 q = 1.0f;
    pPacket->rgbaq.data = SCE_GS_SET_RGBAQ(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, (color >> 24) & 0xFF, *(u32 *)&q);
    pPacket->rgbaq.addr = SCE_GS_RGBAQ;
    int no = ((0x400 - (point[0].z >> 8)) & 0xFFF) + 50;
    if (no >= 0x400) {
        no = 0x3FF;
    }
    pPacket->xyz[0].set(SCE_GS_SET_XYZ(point[0].x, point[0].y, point[0].z >> 4), SCE_GS_XYZ3);
    pPacket->xyz[1].set(SCE_GS_SET_XYZ(point[1].x, point[1].y, point[1].z >> 4), SCE_GS_XYZ2);
    pPacket->xyz[2].set(SCE_GS_SET_XYZ(point[2].x, point[2].y, point[2].z >> 4), SCE_GS_XYZ2);
    pPacket->xyz[3].set(SCE_GS_SET_XYZ(point[3].x, point[3].y, point[3].z >> 4), SCE_GS_XYZ2);
    if (pInfo != 0) {
        if (pInfo->m_Flag & GP_INFO::TEST) {
            pPacket->test.data = pInfo->m_Test;
        }
        if (pInfo->m_Flag & GP_INFO::ALPHA) {
            pPacket->alpha.data = pInfo->m_Alpha;
        }
    }
    if ((int)num >= 0) {
        if (!(num & 1)) {
            if (no > 0) {
                if (otType == OT_TYPE_2) {
                    OtManager.add(otType, no, pPacket);
                } else {
                    OtManager.add(otType, otNo, pPacket);
                }
            }
        } else {
            OtManager.add(otType, otNo, pPacket);
        }
    }
    return (GP_POLY4_WORK *)pPacket;
}

void *Gp_draw_polyFT4(const f32 (*pos)[4], u32 color, u32 isScreen, u32 *pTex, u32 texAddr, u32 clutAddr, const GP_INFO *pInfo, eOtType otType, u32 otNo) {
    GP_POLYFT4_PACKET *pPacket = (GP_POLYFT4_PACKET *)Gp_alloc(sizeof(GP_POLYFT4_PACKET));
    if (pPacket == 0) {
        return 0;
    }
    cMatrix mtx;
    cIVec point[4];
    sceGsTex0 tex0;
    switch (getTexFileKind(pTex)) {
    case TEX_FILE_TIM2:
        setTexTim2(pPacket, pTex, texAddr, clutAddr, &tex0);
        break;
    case TEX_FILE_TIM2_32:
        setTexTim2Fast(pPacket, pTex, texAddr, clutAddr, &tex0);
        break;
    case TEX_FILE_PACK:
        setTexPack(pPacket, pTex, texAddr, clutAddr, &tex0);
        tex0.TBP0 += texAddr;
        tex0.CBP = clutAddr;
        tex0.TCC = 1;
        break;
    case TEX_FILE_SET:
        return 0;
    }
    pPacket->head.dma = DMA_TAG_CNT | 17;
    pPacket->head.vif[0] = VIF1_FLUSH;
    pPacket->head.vif[1] = VIF1_DIRECT | 17;
    pPacket->head.gif = SCE_GIF_SET_TAG(6, 0, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->head.gifRegs = SCE_GIF_PACKED_AD;
    pPacket->texFlush.set(0xFF, SCE_GS_TEXFLUSH);
    pPacket->alpha.set(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
    pPacket->test.set(SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL), SCE_GS_TEST_1);
    pPacket->clamp.set(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), SCE_GS_CLAMP_1);
    pPacket->tex0.set(*(u64 *)&tex0, SCE_GS_TEX0_1);
    pPacket->tex1.set(SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    const f32 (*p)[4];
    if (!isScreen) {
        sceVu0CopyMatrix(mtx.m, CamWork()->m_ScreenMtx.m);
        p = &pos[3];
        for (int i = ARRAY_NUM(point); i != 0; i--) {
            sceVu0RotTransPers(point[i - 1], mtx.m, *p--, 0);
        }
    } else {
        p = &pos[3];
        for (int i = ARRAY_NUM(point); i != 0; i--) {
            sceVu0FTOI4Vector(point[i - 1], *p);
            p--;
            point[i - 1].x += (0x800 - DISPLAY_W / 2) * 16;
            point[i - 1].y += DISPLAY_TOP * 16;
        }
    }
    pPacket->setGif(SCE_GIF_SET_TAG(9, 1, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    f32 q = 1.0f;
    pPacket->rgbaq.data = SCE_GS_SET_RGBAQ(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, (color >> 24) & 0xFF, *(u32 *)&q);
    pPacket->rgbaq.addr = SCE_GS_RGBAQ;
    int no = ((0x400 - (point[0].z >> 8)) & 0xFFF) + 50;
    if (no >= 0x400) {
        no = 0x3FF;
    }
    pPacket->point[0].xyz.data = SCE_GS_SET_XYZ(point[0].x, point[0].y, point[0].z >> 4);
    pPacket->point[0].xyz.addr = SCE_GS_XYZ3;
    pPacket->point[1].xyz.data = SCE_GS_SET_XYZ(point[1].x, point[1].y, point[1].z >> 4);
    pPacket->point[1].xyz.addr = SCE_GS_XYZ2;
    pPacket->point[2].xyz.data = SCE_GS_SET_XYZ(point[2].x, point[2].y, point[2].z >> 4);
    pPacket->point[2].xyz.addr = SCE_GS_XYZ2;
    pPacket->point[3].xyz.data = SCE_GS_SET_XYZ(point[3].x, point[3].y, point[3].z >> 4);
    pPacket->point[3].xyz.addr = SCE_GS_XYZ2;
    pPacket->point[0].st.s = 0.0f;
    pPacket->point[0].st.t = 0.0f;
    pPacket->point[0].st.addr = SCE_GS_ST;
    pPacket->point[1].st.s = 1.0f;
    pPacket->point[1].st.t = 0.0f;
    pPacket->point[1].st.addr = SCE_GS_ST;
    pPacket->point[2].st.s = 0.0f;
    pPacket->point[2].st.t = 1.0f;
    pPacket->point[2].st.addr = SCE_GS_ST;
    pPacket->point[3].st.s = 1.0f;
    pPacket->point[3].st.t = 1.0f;
    pPacket->point[3].st.addr = SCE_GS_ST;
    pPacket->end.dma = DMA_TAG_END;
    pPacket->end.vif[0] = VIF1_FLUSH;
    pPacket->end.vif[1] = VIF1_NOP;
    if (pInfo != 0) {
        if (pInfo->m_Flag & GP_INFO::UV_RECT) {
            pPacket->point[0].st.s = pInfo->m_Uv[0];
            pPacket->point[0].st.t = pInfo->m_Uv[1];
            pPacket->point[1].st.s = pInfo->m_Uv[2];
            pPacket->point[1].st.t = pInfo->m_Uv[1];
            pPacket->point[2].st.s = pInfo->m_Uv[0];
            pPacket->point[2].st.t = pInfo->m_Uv[3];
            pPacket->point[3].st.s = pInfo->m_Uv[2];
            pPacket->point[3].st.t = pInfo->m_Uv[3];
        }
        if (pInfo->m_Flag & GP_INFO::UV_POINT) {
            pPacket->point[0].st.s = pInfo->m_Uv[0];
            pPacket->point[0].st.t = pInfo->m_Uv[1];
            pPacket->point[1].st.s = pInfo->m_Uv[2];
            pPacket->point[1].st.t = pInfo->m_Uv[3];
            pPacket->point[2].st.s = pInfo->m_Uv[4];
            pPacket->point[2].st.t = pInfo->m_Uv[5];
            pPacket->point[3].st.s = pInfo->m_Uv[6];
            pPacket->point[3].st.t = pInfo->m_Uv[7];
        }
        if (pInfo->m_Flag & GP_INFO::CUT_END) {
            int x = point[0].x + (int)((point[1].x - point[0].x) * pInfo->m_RateX);
            int y = point[0].y + (int)((point[1].y - point[0].y) * pInfo->m_RateY);
            pPacket->point[1].xyz.data = SCE_GS_SET_XYZ(x, y, point[1].z >> 4);
            f32 u = pPacket->point[0].st.s + (pPacket->point[1].st.s - pPacket->point[0].st.s) * pInfo->m_RateX;
            f32 v = pPacket->point[0].st.t + (pPacket->point[1].st.t - pPacket->point[0].st.t) * pInfo->m_RateY;
            pPacket->point[1].st.s = u;
            pPacket->point[1].st.t = v;
        }
        if (pInfo->m_Flag & GP_INFO::CUT_START) {
            int x = point[1].x + (int)((point[0].x - point[1].x) * pInfo->m_RateX);
            int y = point[1].y + (int)((point[0].y - point[1].y) * pInfo->m_RateY);
            pPacket->point[0].xyz.data = SCE_GS_SET_XYZ(x, y, point[0].z >> 4);
        }
        if (pInfo->m_Flag & GP_INFO::TEST) {
            pPacket->test.data = pInfo->m_Test;
        }
        if (pInfo->m_Flag & GP_INFO::CLAMP) {
            pPacket->clamp.data = pInfo->m_Clamp;
            pPacket->clamp.addr = SCE_GS_CLAMP_1;
        }
    }
    if (!isScreen) {
        if (no > 0) {
            if (otType == OT_TYPE_2) {
                OtManager.add(otType, no, pPacket, &pPacket->end);
            } else {
                OtManager.add(otType, otNo, pPacket, &pPacket->end);
            }
        }
    } else {
        OtManager.add(otType, otNo, pPacket, &pPacket->end);
    }
    return pPacket;
}

GP_FAN_WORK *Gp_draw_fan(const f32 (*pos)[4], const f32 *s, const f32 *t, u32 num, u32 color, int isScreen, u32 *pTex, u32 texAddr, u32 clutAddr,
                         const GP_INFO *pInfo, eOtType otType, u32 otNo) {
    if (num < 3) {
        return 0;
    }
    u32 size = num * sizeof(GP_TEX_POINT);
    GP_FAN_PACKET *pPacket = (GP_FAN_PACKET *)Gp_alloc(size + sizeof(GP_FAN_PACKET) + sizeof(PACKET_TAG));
    if (pPacket == 0) {
        return 0;
    }
    cMatrix mtx;
    cIVec point;
    GP_TEX_POINT *pPoint = (GP_TEX_POINT *)(pPacket + 1);
    PACKET_TAG *pEnd = (PACKET_TAG *)((u8 *)pPoint + size);
    sceGsTex0 tex0;
    switch (getTexFileKind(pTex)) {
    case TEX_FILE_TIM2:
        setTexTim2(pPacket, pTex, texAddr, clutAddr, &tex0);
        break;
    case TEX_FILE_TIM2_32:
        setTexTim2Fast(pPacket, pTex, texAddr, clutAddr, &tex0);
        break;
    case TEX_FILE_PACK:
        setTexPack(pPacket, pTex, texAddr, clutAddr, &tex0);
        tex0.TBP0 += texAddr;
        tex0.CBP = clutAddr;
        tex0.TCC = 1;
        break;
    case TEX_FILE_SET:
        return 0;
    }
    pPacket->head.dma = DMA_TAG_CNT | (size / 16 + 9);
    pPacket->head.vif[0] = VIF1_FLUSH;
    pPacket->head.vif[1] = VIF1_DIRECT | (size / 16 + 9);
    pPacket->head.gif = SCE_GIF_SET_TAG(6, 0, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->head.gifRegs = SCE_GIF_PACKED_AD;
    pPacket->texFlush.set(0xFF, SCE_GS_TEXFLUSH);
    pPacket->alpha.set(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
    pPacket->test.set(SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL), SCE_GS_TEST_1);
    pPacket->clamp.set(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), SCE_GS_CLAMP_1);
    pPacket->tex0.set(*(u64 *)&tex0, SCE_GS_TEX0_1);
    pPacket->tex1.set(SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    pPacket->setGif(SCE_GIF_SET_TAG(size / 16 + 1, 1, 1, SCE_GS_PRIM_TRIFAN | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    f32 q = 1.0f;
    pPacket->rgbaq.data = SCE_GS_SET_RGBAQ(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, (color >> 24) & 0xFF, *(u32 *)&q);
    pPacket->rgbaq.addr = SCE_GS_RGBAQ;
    int no = ((0x400 - (point.z >> 8)) & 0xFFF) + 50;
    if (no >= 0x400) {
        no = 0x3FF;
    }
    for (u32 i = 0; i < num; i++) {
        if (!isScreen) {
            sceVu0CopyMatrix(mtx, pCamWork->m_ScreenMtx);
            sceVu0RotTransPers(point, mtx.m, pos[i], 0);
        } else {
            sceVu0FTOI4Vector(point, pos[i]);
            point.x += (0x800 - DISPLAY_W / 2) * 16;
            point.y += DISPLAY_TOP * 16;
        }
        if (i != 0) {
            pPoint[i].xyz.data = SCE_GS_SET_XYZ(point.x, point.y, point.z >> 4);
            pPoint[i].xyz.addr = SCE_GS_XYZ2;
        } else {
            pPoint[0].xyz.data = SCE_GS_SET_XYZ(point.x, point.y, point.z >> 4);
            pPoint[0].xyz.addr = SCE_GS_XYZ3;
        }
        pPoint[i].st.s = s[i];
        pPoint[i].st.t = t[i];
        pPoint[i].st.addr = SCE_GS_ST;
    }
    pEnd->dma = DMA_TAG_END;
    pEnd->vif[0] = VIF1_FLUSH;
    pEnd->vif[1] = VIF1_NOP;
    if (pInfo != 0) {
        if (pInfo->m_Flag & GP_INFO::TEST) {
            pPacket->test.data = pInfo->m_Test;
        }
        if (pInfo->m_Flag & GP_INFO::CLAMP) {
            pPacket->clamp.data = pInfo->m_Clamp;
            pPacket->clamp.addr = SCE_GS_CLAMP_1;
        }
    }
    if (!isScreen) {
        if (no > 0) {
            if (otType == OT_TYPE_2) {
                OtManager.add(otType, no, pPacket, pEnd);
            } else {
                OtManager.add(otType, otNo, pPacket, pEnd);
            }
        }
    } else {
        OtManager.add(otType, otNo, pPacket, pEnd);
    }
    return (GP_FAN_WORK *)pPacket;
}

void Gp_draw_rect(f32 x, f32 y, f32 z, f32 w, f32 h, u32 color, f32 angle, const GP_INFO *pInfo, eOtType otType, u32 otNo, u32 corner) {
    cVec pos[4];
    cVec rot(0.0f, 0.0f, angle);
    cMatrix mtx;
    MtxInitRotVec(mtx, rot, 0);
    pos[0].set(-w, -h, z);
    pos[1].set(w, -h, z);
    pos[2].set(-w, h, z);
    pos[3].set(w, h, z);
    if (corner & 1) {
        pos[0].x = 0.0f;
        pos[2].x = 0.0f;
    }
    pos[0] = mtx * pos[0];
    pos[1] = mtx * pos[1];
    pos[2] = mtx * pos[2];
    pos[3] = mtx * pos[3];
    cVec scale(DISPLAY_W / 640.0f / (448.0f / 480.0f), DISPLAY_SCALE_Y, 1.0f);
    pos[0] *= scale;
    pos[1] *= scale;
    pos[2] *= scale;
    pos[3] *= scale;
    cVec ofs(x, y, 0.0f);
    pos[0] = pos[0] + ofs;
    pos[1] = pos[1] + ofs;
    pos[2] = pos[2] + ofs;
    pos[3] = pos[3] + ofs;
    Gp_draw_poly4((const f32 (*)[4])pos, color, 1, pInfo, otType, otNo);
}

void *Gp_draw_polyG4(const f32 (*pos)[4], const u32 *color, u32 isScreen, eOtType otType, u32 otNo) {
    GP_POLYG4_PACKET *pPacket = (GP_POLYG4_PACKET *)Gp_alloc(sizeof(GP_POLYG4_PACKET));
    if (pPacket == 0) {
        return 0;
    }
    pPacket->init(13);
    cMatrix mtx;
    cIVec point[4];
    const f32 (*p)[4];
    if (!isScreen) {
        sceVu0CopyMatrix(mtx.m, CamWork()->m_ScreenMtx.m);
        p = &pos[3];
        for (int i = ARRAY_NUM(point); i != 0; i--) {
            sceVu0RotTransPers(point[i - 1], mtx.m, *p--, 0);
        }
    } else {
        p = &pos[3];
        for (int i = ARRAY_NUM(point); i != 0; i--) {
            sceVu0FTOI4Vector(point[i - 1], *p);
            p--;
            point[i - 1].x += (0x800 - DISPLAY_W / 2) * 16;
            point[i - 1].y += DISPLAY_TOP * 16;
        }
    }
    f32 q = 1.0f;
    pPacket->setGif(SCE_GIF_SET_TAG(8, 1, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_IIP | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    u32 c0 = *color;
    pPacket->point[0].rgbaq.data = SCE_GS_SET_RGBAQ(c0 & 0xFF, (c0 >> 8) & 0xFF, (c0 >> 16) & 0xFF, (c0 >> 24) & 0xFF, *(u32 *)&q);
    pPacket->point[0].rgbaq.addr = SCE_GS_RGBAQ;
    color++;
    u32 c1 = *color;
    pPacket->point[1].rgbaq.data = SCE_GS_SET_RGBAQ(c1 & 0xFF, (c1 >> 8) & 0xFF, (c1 >> 16) & 0xFF, (c1 >> 24) & 0xFF, *(u32 *)&q);
    pPacket->point[1].rgbaq.addr = SCE_GS_RGBAQ;
    color++;
    u32 c2 = *color;
    pPacket->point[2].rgbaq.data = SCE_GS_SET_RGBAQ(c2 & 0xFF, (c2 >> 8) & 0xFF, (c2 >> 16) & 0xFF, (c2 >> 24) & 0xFF, *(u32 *)&q);
    pPacket->point[2].rgbaq.addr = SCE_GS_RGBAQ;
    color++;
    u32 c3 = *color;
    pPacket->point[3].rgbaq.data = SCE_GS_SET_RGBAQ(c3 & 0xFF, (c3 >> 8) & 0xFF, (c3 >> 16) & 0xFF, (c3 >> 24) & 0xFF, *(u32 *)&q);
    pPacket->point[3].rgbaq.addr = SCE_GS_RGBAQ;
    color++;
    int no = ((0x400 - (point[0].z >> 8)) & 0xFFF) + 50;
    if (no >= 0x400) {
        no = 0x3FF;
    }
    pPacket->point[0].xyz.data = SCE_GS_SET_XYZ(point[0].x, point[0].y, point[0].z >> 4);
    pPacket->point[0].xyz.addr = SCE_GS_XYZ3;
    pPacket->point[1].xyz.data = SCE_GS_SET_XYZ(point[1].x, point[1].y, point[1].z >> 4);
    pPacket->point[1].xyz.addr = SCE_GS_XYZ2;
    pPacket->point[2].xyz.data = SCE_GS_SET_XYZ(point[2].x, point[2].y, point[2].z >> 4);
    pPacket->point[2].xyz.addr = SCE_GS_XYZ2;
    pPacket->point[3].xyz.data = SCE_GS_SET_XYZ(point[3].x, point[3].y, point[3].z >> 4);
    pPacket->point[3].xyz.addr = SCE_GS_XYZ2;
    if (otType == OT_TYPE_4 || otType == OT_TYPE_8) {
        OtManager.add(otType, otNo, pPacket);
    } else if (!isScreen) {
        if (no > 0) {
            OtManager.add(otType, no, pPacket);
        }
    } else {
        OtManager.add(otType, otNo, pPacket);
    }
    return pPacket;
}

GP_FT4_WORK *Gp_draw_spriteFT4(const f32 (*pos)[4], u32 color, u32 num, u32 *pTex, u32 texAddr, u32 clutAddr, const GP_INFO *pInfo, eOtType otType, u32 otNo) {
    GP_SPRITE_TEX_PACKET *pPacket = (GP_SPRITE_TEX_PACKET *)Gp_alloc(sizeof(GP_SPRITE_TEX_PACKET));
    if (pPacket == 0) {
        return 0;
    }
    cIVec point[2];
    sceGsTex0 tex0;
    switch (getTexFileKind(pTex)) {
    case TEX_FILE_TIM2:
        setTexTim2(pPacket, pTex, texAddr, clutAddr, &tex0);
        break;
    case TEX_FILE_TIM2_32:
        setTexTim2Fast(pPacket, pTex, texAddr, clutAddr, &tex0);
        break;
    case TEX_FILE_PACK:
        setTexPack(pPacket, pTex, texAddr, clutAddr, &tex0);
        tex0.TBP0 += texAddr;
        tex0.CBP = clutAddr;
        tex0.TCC = 1;
        break;
    case TEX_FILE_SET:
        return 0;
    }
    pPacket->head.dma = DMA_TAG_CNT | 13;
    pPacket->head.vif[0] = VIF1_FLUSH;
    pPacket->head.vif[1] = VIF1_DIRECT | 13;
    pPacket->head.gif = SCE_GIF_SET_TAG(6, 0, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->head.gifRegs = SCE_GIF_PACKED_AD;
    pPacket->texFlush.set(0xFF, SCE_GS_TEXFLUSH);
    pPacket->alpha.set(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
    pPacket->test.set(SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 1, 0, 0, 0, 1, SCE_GS_ZGEQUAL), SCE_GS_TEST_1);
    pPacket->clamp.set(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), SCE_GS_CLAMP_1);
    pPacket->tex0.set(*(u64 *)&tex0, SCE_GS_TEX0_1);
    pPacket->tex1.set(SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    for (int i = ARRAY_NUM(point); i != 0; i--) {
        sceVu0FTOI4Vector(point[i - 1], pos[i - 1]);
        point[i - 1].x += (0x800 - DISPLAY_W / 2) * 16;
        point[i - 1].y += DISPLAY_TOP * 16;
    }
    pPacket->setGif(SCE_GIF_SET_TAG(5, 1, 1, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    f32 q = 1.0f;
    pPacket->rgbaq.data = SCE_GS_SET_RGBAQ(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, (color >> 24) & 0xFF, *(u32 *)&q);
    pPacket->rgbaq.addr = SCE_GS_RGBAQ;
    int no = ((0x400 - (point[0].z >> 8)) & 0xFFF) + 50;
    if (no >= 0x400) {
        no = 0x3FF;
    }
    pPacket->point[0].xyz.data = SCE_GS_SET_XYZ(point[0].x, point[0].y, point[0].z >> 4);
    pPacket->point[0].xyz.addr = SCE_GS_XYZ3;
    pPacket->point[1].xyz.data = SCE_GS_SET_XYZ(point[1].x, point[1].y, point[1].z >> 4);
    pPacket->point[1].xyz.addr = SCE_GS_XYZ2;
    pPacket->point[0].st.s = 0.0f;
    pPacket->point[0].st.t = 0.0f;
    pPacket->point[0].st.addr = SCE_GS_ST;
    pPacket->point[1].st.s = 1.0f;
    pPacket->point[1].st.t = 1.0f;
    pPacket->point[1].st.addr = SCE_GS_ST;
    pPacket->end.dma = DMA_TAG_END;
    pPacket->end.vif[0] = VIF1_FLUSH;
    pPacket->end.vif[1] = VIF1_NOP;
    if (pInfo != 0) {
        if (pInfo->m_Flag & GP_INFO::UV_RECT) {
            pPacket->point[0].st.s = pInfo->m_Uv[0];
            pPacket->point[0].st.t = pInfo->m_Uv[1];
            pPacket->point[1].st.s = pInfo->m_Uv[2];
            pPacket->point[1].st.t = pInfo->m_Uv[3];
        }
        if (pInfo->m_Flag & GP_INFO::CUT_END) {
            int x = point[0].x + (int)((point[1].x - point[0].x) * pInfo->m_RateX);
            int y = point[0].y + (int)((point[1].y - point[0].y) * pInfo->m_RateY);
            pPacket->point[1].xyz.data = SCE_GS_SET_XYZ(x, y, point[1].z >> 4);
            f32 u = pPacket->point[0].st.s + (pPacket->point[1].st.s - pPacket->point[0].st.s) * pInfo->m_RateX;
            f32 v = pPacket->point[0].st.t + (pPacket->point[1].st.t - pPacket->point[0].st.t) * pInfo->m_RateY;
            pPacket->point[1].st.s = u;
            pPacket->point[1].st.t = v;
        }
        if (pInfo->m_Flag & GP_INFO::CUT_START) {
            int x = point[1].x + (int)((point[0].x - point[1].x) * pInfo->m_RateX);
            int y = point[1].y + (int)((point[0].y - point[1].y) * pInfo->m_RateY);
            pPacket->point[0].xyz.data = SCE_GS_SET_XYZ(x, y, point[0].z >> 4);
        }
        if (pInfo->m_Flag & GP_INFO::TEST) {
            pPacket->test.data = pInfo->m_Test;
        }
    }
    if (num) {
        OtManager.add(otType, otNo, pPacket, &pPacket->end);
    } else {
        OtManager.add(otType, otNo, pPacket, &pPacket->end);
    }
    return (GP_FT4_WORK *)pPacket;
}

GP_FT4_WORK *Gp_draw_spriteTim2(const f32 (*pos)[4], u32 color, u32 num, u32 *pTex, u32 texAddr, u32 clutAddr, const GP_INFO *pInfo, eOtType otType, u32 otNo) {
    GP_SPRITE_TEX_PACKET *pPacket = (GP_SPRITE_TEX_PACKET *)Gp_alloc(sizeof(GP_SPRITE_TEX_PACKET));
    GP_FT4_WORK *pRet = 0;
    if (pPacket != 0) {
        cIVec point[2];
        sceGsTex0 tex0;
        setTexTim2(pPacket, pTex, texAddr, clutAddr, &tex0);
        pPacket->head.dma = DMA_TAG_CNT | 13;
        pPacket->head.vif[0] = VIF1_FLUSH;
        pPacket->head.vif[1] = VIF1_DIRECT | 13;
        pPacket->head.gif = SCE_GIF_SET_TAG(6, 0, 0, 0, SCE_GIF_PACKED, 1);
        pPacket->head.gifRegs = SCE_GIF_PACKED_AD;
        pPacket->texFlush.set(0xFF, SCE_GS_TEXFLUSH);
        pPacket->alpha.set(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
        pPacket->test.set(SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL), SCE_GS_TEST_1);
        pPacket->clamp.set(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), SCE_GS_CLAMP_1);
        pPacket->tex0.set(*(u64 *)&tex0, SCE_GS_TEX0_1);
        pPacket->tex1.set(SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
        for (int i = ARRAY_NUM(point); i != 0; i--) {
            sceVu0FTOI4Vector(point[i - 1], pos[i - 1]);
            point[i - 1].x += (0x800 - DISPLAY_W / 2) * 16;
            point[i - 1].y += DISPLAY_TOP * 16;
        }
        pPacket->setGif(SCE_GIF_SET_TAG(5, 1, 1, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
        f32 q = 1.0f;
        pPacket->rgbaq.data = SCE_GS_SET_RGBAQ(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, (color >> 24) & 0xFF, *(u32 *)&q);
        pPacket->rgbaq.addr = SCE_GS_RGBAQ;
        int no = ((0x400 - (point[0].z >> 8)) & 0xFFF) + 50;
        if (no >= 0x400) {
            no = 0x3FF;
        }
        pPacket->point[0].xyz.data = SCE_GS_SET_XYZ(point[0].x, point[0].y, point[0].z >> 4);
        pPacket->point[0].xyz.addr = SCE_GS_XYZ3;
        pPacket->point[1].xyz.data = SCE_GS_SET_XYZ(point[1].x, point[1].y, point[1].z >> 4);
        pPacket->point[1].xyz.addr = SCE_GS_XYZ2;
        pPacket->point[0].st.s = 0.0f;
        pPacket->point[0].st.t = 0.0f;
        pPacket->point[0].st.addr = SCE_GS_ST;
        pPacket->point[1].st.s = 1.0f;
        pPacket->point[1].st.t = 1.0f;
        pPacket->point[1].st.addr = SCE_GS_ST;
        pPacket->end.dma = DMA_TAG_END;
        pPacket->end.vif[0] = VIF1_FLUSH;
        pPacket->end.vif[1] = VIF1_NOP;
        if (pInfo != 0) {
            if (pInfo->m_Flag & GP_INFO::UV_RECT) {
                pPacket->point[0].st.s = pInfo->m_Uv[0];
                pPacket->point[0].st.t = pInfo->m_Uv[1];
                pPacket->point[1].st.s = pInfo->m_Uv[2];
                pPacket->point[1].st.t = pInfo->m_Uv[3];
            }
            if (pInfo->m_Flag & GP_INFO::CUT_END) {
                int x = point[0].x + (int)((point[1].x - point[0].x) * pInfo->m_RateX);
                int y = point[0].y + (int)((point[1].y - point[0].y) * pInfo->m_RateY);
                pPacket->point[1].xyz.data = SCE_GS_SET_XYZ(x, y, point[1].z >> 4);
                f32 u = pPacket->point[0].st.s + (pPacket->point[1].st.s - pPacket->point[0].st.s) * pInfo->m_RateX;
                f32 v = pPacket->point[0].st.t + (pPacket->point[1].st.t - pPacket->point[0].st.t) * pInfo->m_RateY;
                pPacket->point[1].st.s = u;
                pPacket->point[1].st.t = v;
            }
            if (pInfo->m_Flag & GP_INFO::CUT_START) {
                int x = point[1].x + (int)((point[0].x - point[1].x) * pInfo->m_RateX);
                int y = point[1].y + (int)((point[0].y - point[1].y) * pInfo->m_RateY);
                pPacket->point[0].xyz.data = SCE_GS_SET_XYZ(x, y, point[0].z >> 4);
            }
        }
        OtManager.add(otType, otNo, pPacket, &pPacket->end);
        pRet = (GP_FT4_WORK *)pPacket;
    }
    return pRet;
}

void *Gp_draw_sprite(const f32 (*pos)[4], u32 color, u32 num, const GP_INFO *pInfo, eOtType otType, u32 otNo) {
    GP_SPRITE_PACKET *pPacket = (GP_SPRITE_PACKET *)Gp_alloc(sizeof(GP_SPRITE_PACKET));
    if (pPacket == 0) {
        return 0;
    }
    cIVec point[2];
    pPacket->head.dma = DMA_TAG_CNT | 8;
    pPacket->head.vif[0] = VIF1_FLUSH;
    pPacket->head.vif[1] = VIF1_DIRECT | 8;
    pPacket->head.gif = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->head.gifRegs = SCE_GIF_PACKED_AD;
    pPacket->test.set(SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GEQUAL, 0x80, 0, 0, 0, 1, SCE_GS_ZGEQUAL), SCE_GS_TEST_1);
    for (int i = ARRAY_NUM(point); i != 0; i--) {
        sceVu0FTOI4Vector(point[i - 1], pos[i - 1]);
        point[i - 1].x += (0x800 - DISPLAY_W / 2) * 16;
        point[i - 1].y += DISPLAY_TOP * 16;
    }
    pPacket->setGif(SCE_GIF_SET_TAG(5, 1, 1, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME, SCE_GIF_PACKED, 1));
    f32 q = 1.0f;
    pPacket->rgbaq.data = SCE_GS_SET_RGBAQ(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, (color >> 24) & 0xFF, *(u32 *)&q);
    pPacket->rgbaq.addr = SCE_GS_RGBAQ;
    pPacket->point[0].xyz.data = SCE_GS_SET_XYZ(point[0].x, point[0].y, point[0].z >> 4);
    pPacket->point[0].xyz.addr = SCE_GS_XYZ3;
    pPacket->point[1].xyz.data = SCE_GS_SET_XYZ(point[1].x, point[1].y, point[1].z >> 4);
    pPacket->point[1].xyz.addr = SCE_GS_XYZ2;
    pPacket->point[0].st.s = 0.0f;
    pPacket->point[0].st.t = 0.0f;
    pPacket->point[0].st.addr = SCE_GS_ST;
    pPacket->point[1].st.s = 1.0f;
    pPacket->point[1].st.t = 1.0f;
    pPacket->point[1].st.addr = SCE_GS_ST;
    pPacket->end.dma = DMA_TAG_END;
    pPacket->end.vif[0] = VIF1_FLUSH;
    pPacket->end.vif[1] = VIF1_NOP;
    if (pInfo != 0) {
        if (pInfo->m_Flag & GP_INFO::TEST) {
            pPacket->test.data = pInfo->m_Test;
        }
        if (pInfo->m_Flag & GP_INFO::UV_RECT) {
            pPacket->point[0].st.s = pInfo->m_Uv[0];
            pPacket->point[0].st.t = pInfo->m_Uv[1];
            pPacket->point[1].st.s = pInfo->m_Uv[2];
            pPacket->point[1].st.t = pInfo->m_Uv[3];
        }
    }
    OtManager.add(otType, otNo, pPacket, &pPacket->end);
    return pPacket;
}

/* a file whose transfers are made already; at the first time they are linked */
void setTexPack(GP_TEX_PACKET *pPacket, u32 *pTex, u32 tbp, u32 cbp, sceGsTex0 *pTex0) {
    TEX_PACK *pPack = (TEX_PACK *)pTex;
    TEX_PACK::TRANS *pImage = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsImage);
    TEX_PACK::TRANS *pClut = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsClut);
    if (pPack->num >= 0) {
        u32 base = (u32)pImage;
        for (u32 i = 0; i < pPack->imageNum; i++) {
            pImage->addr += base;
            pImage++;
        }
        base = (u32)pClut;
        for (u32 i = 0; i < pPack->clutNum; i++) {
            pClut->addr += base;
            pClut++;
        }
        pPack->num |= TEX_PACK::READY;
    }
    pImage = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsImage);
    pClut = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsClut);
    /* the registers of the file, with another place in the memory of the GS */
    GP_TRANS_REGS *pRegs = (GP_TRANS_REGS *)pImage->addr;
    GP_TRANS_TAG(pPacket->image);
    pPacket->image.regs.gif = pRegs->gif;
    pPacket->image.regs.gif.data = SCE_GIF_SET_TAG(4, 0, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->image.regs.bitblt = pRegs->bitblt;
    pPacket->image.regs.bitblt.dst += tbp;
    pPacket->image.regs.trxPos = pRegs->trxPos;
    pPacket->image.regs.trxReg = pRegs->trxReg;
    pPacket->image.regs.trxDir = pRegs->trxDir;
    pPacket->image.regs.imageGif = pRegs->imageGif;
    GP_TRANS_IMAGE(pPacket->image, pRegs + 1, (u32)pRegs->imageGif.data & 0x7FFF);
    GP_TRANS_FLUSH(pPacket->image, VIF1_NOP);
    pRegs = (GP_TRANS_REGS *)pClut->addr;
    GP_TRANS_TAG(pPacket->clut);
    pPacket->clut.regs.gif = pRegs->gif;
    pPacket->clut.regs.gif.data = SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->clut.regs.bitblt = pRegs->bitblt;
    pPacket->clut.regs.bitblt.dst = cbp;
    pPacket->clut.regs.trxPos = pRegs->trxPos;
    pPacket->clut.regs.trxReg = pRegs->trxReg;
    pPacket->clut.regs.trxDir = pRegs->trxDir;
    pPacket->clut.regs.imageGif = pRegs->imageGif;
    GP_TRANS_IMAGE(pPacket->clut, pRegs + 1, (u32)pRegs->imageGif.data & 0x7FFF);
    GP_TRANS_FLUSH(pPacket->clut, VIF1_NOP);
    *pTex0 = pPack->tex[0].tex0;
}

/* a file with one picture */
void setTexTim2(GP_TEX_PACKET *pPacket, u32 *pTex, u32 tbp, u32 cbp, sceGsTex0 *pTex0) {
    /* FAKE: declared here and not at the top, because this call is one without a result and the function below has one */
    void setTransImage(GP_TEX_PACKET *pPacket, int psm, u32 tbp, int tbw, int w, int h, u8 *pImage);
    static const int psmTbl[] = {SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMCT32, SCE_GS_PSMT4, SCE_GS_PSMT8};
    TIM2_FILEHEADER *pFile = (TIM2_FILEHEADER *)pTex;
    TIM2_PICTUREHEADER *pPh = (TIM2_PICTUREHEADER *)((u8 *)pTex + (pFile->FormatId == 0 ? 0x10 : 0x80));
    int psm = psmTbl[pPh->ImageType - 1];
    pPh->GsTex0.PSM = psm;
    *pTex0 = pPh->GsTex0;
    int w = pPh->ImageWidth;
    int h = pPh->ImageHeight;
    u8 *pImage = (u8 *)pPh + pPh->HeaderSize;
    int tbw = Tim2CalcBufWidth(psm, w);
    pTex0->TBP0 = tbp;
    pTex0->TBW = tbw;
    pTex0->TCC = 1;
    setTransImage(pPacket, psm, tbp, tbw, w, h, pImage);
    pTex0->CPSM = SCE_GS_PSMCT32;
    pTex0->CSM = 0;
    pTex0->CSA = 0;
    pTex0->CLD = 1;
    pTex0->CBP = cbp;
    u8 *pClut = (u8 *)pPh + pPh->HeaderSize + pPh->ImageSize;
    if (pPh->ImageType == TIM2_IDTEX8) {
        setTransClut(pPacket, SCE_GS_PSMCT32, cbp, 1, 16, 16, pClut);
    } else {
        setTransClut(pPacket, SCE_GS_PSMCT32, cbp, 1, 8, 2, pClut);
    }
}

/* the same with a picture whose pixels lie as those of a picture of 32 bits */
void setTexTim2Fast(GP_TEX_PACKET *pPacket, u32 *pTex, u32 tbp, u32 cbp, sceGsTex0 *pTex0) {
    static const int psmTbl[] = {SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMCT32, SCE_GS_PSMT4, SCE_GS_PSMT8};
    TIM2_PICTUREHEADER *pPh = (TIM2_PICTUREHEADER *)((u8 *)pTex + 0x10);
    int psm = psmTbl[pPh->ImageType - 1];
    pPh->GsTex0.PSM = psm;
    *pTex0 = pPh->GsTex0;
    int w = pPh->ImageWidth;
    int h = pPh->ImageHeight;
    u8 *pImage = (u8 *)pPh + pPh->HeaderSize;
    int tbw = Tim2CalcBufWidth(psm, w);
    pTex0->TBP0 = tbp;
    pTex0->TBW = tbw;
    pTex0->TCC = 1;
    setTransImageFast(pPacket, psm, tbp, tbw, w, h, pImage);
    pTex0->CPSM = SCE_GS_PSMCT32;
    pTex0->CSM = 0;
    pTex0->CSA = 0;
    pTex0->CLD = 1;
    pTex0->CBP = cbp;
    u8 *pClut = (u8 *)pPh + pPh->HeaderSize + pPh->ImageSize;
    if (pPh->ImageType == TIM2_IDTEX8) {
        setTransClut(pPacket, SCE_GS_PSMCT32, cbp, 1, 16, 16, pClut);
    } else {
        setTransClut(pPacket, SCE_GS_PSMCT32, cbp, 1, 8, 2, pClut);
    }
}

/* how many bytes a line of a picture has; of another kind: on to the end */
#define TEX_LINE_SIZE(size, psm, w) \
    switch (psm) { \
    case SCE_GS_PSMCT32: \
    case SCE_GS_PSMCT24: \
    case SCE_GS_PSMZ32: \
    case SCE_GS_PSMZ24: \
        size = (w) * 4; \
        break; \
    case SCE_GS_PSMCT16: \
    case SCE_GS_PSMCT16S: \
    case SCE_GS_PSMZ16: \
    case SCE_GS_PSMZ16S: \
        size = (w) * 2; \
        break; \
    case SCE_GS_PSMT8: \
    case SCE_GS_PSMT8H: \
        size = w; \
        break; \
    case SCE_GS_PSMT4: \
    case SCE_GS_PSMT4HL: \
    case SCE_GS_PSMT4HH: \
        size = (w) / 2; \
        break; \
    default: \
        goto end; \
    }

/* FAKE: the result, the goto and mode. The instructions are those of a function with a result of 64 bits, the number of the last register, which is not set for an unknown kind of picture.
   Nobody asks for it, and its only call is one without a result: void is more likely. */
u64 setTransImage(GP_TEX_PACKET *pPacket, int psm, u32 tbp, int tbw, int w, int h, u8 *pImage) {
    int line;
    TEX_LINE_SIZE(line, psm, w);
    {
        u32 all = line * h;
        u32 max = (0x80000 - line) / (u32)line * line;
        u32 size;
        u32 num;
        if (all < max) {
            num = (all + line - 1) / line;
            size = all;
        } else {
            num = (max + line - 1) / line;
            size = max;
        }
        u32 qwc = (size + 15) >> 4;
        u64 height = (u64)h << 32;
        u64 mode = SCE_GIF_SET_TAG(0, 0, 0, 0, SCE_GIF_IMAGE, 0);
        GP_TRANS_TAG(pPacket->image);
        pPacket->image.regs.gif.data = SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1);
        pPacket->image.regs.gif.addr = SCE_GIF_PACKED_AD;
        *(u64 *)&pPacket->image.regs.bitblt = SCE_GS_SET_BITBLTBUF(0, 0, 0, tbp, tbw, psm);
        pPacket->image.regs.bitblt.addr = SCE_GS_BITBLTBUF;
        pPacket->image.regs.trxPos.set(SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0), SCE_GS_TRXPOS);
        pPacket->image.regs.trxReg.data = w | height;
        pPacket->image.regs.trxReg.addr = SCE_GS_TRXREG;
        pPacket->image.regs.trxDir.set(0, SCE_GS_TRXDIR);
        pPacket->image.regs.imageGif.data = SCE_GIF_SET_TAG(qwc, 1, 0, 0, 0, 0) | mode;
        pPacket->image.regs.imageGif.addr = 0;
        GP_TRANS_IMAGE(pPacket->image, pImage, qwc);
        GP_TRANS_FLUSH(pPacket->image, VIF1_FLUSH);
        return SCE_GS_TEXFLUSH;
    }
end:;
}

/* the picture is sent as one of 32 bits, that is faster */
void setTransImageFast(GP_TEX_PACKET *pPacket, int psm, u32 tbp, int tbw, int w, int h, u8 *pImage) {
    w /= 2;
    if (psm == SCE_GS_PSMT4) {
        h /= 4;
    } else if (psm == SCE_GS_PSMT8) {
        h /= 2;
    }
    int qwc = w * h >> 2;
    pPacket->setImage(pImage, qwc, tbp, w / 64, SCE_GS_PSMCT32, w, h);
}

/* FAKE: the result, the goto and mode, as in setTransImage */
u64 setTransClut(GP_TEX_PACKET *pPacket, int psm, u32 tbp, int tbw, int w, int h, u8 *pClut) {
    int line;
    TEX_LINE_SIZE(line, psm, w);
    {
        u32 all = line * h;
        u32 max = (0x80000 - line) / (u32)line * line;
        u32 size;
        u32 num;
        if (all < max) {
            num = (all + line - 1) / line;
            size = all;
        } else {
            num = (max + line - 1) / line;
            size = max;
        }
        u32 qwc = (size + 15) >> 4;
        u64 height = (u64)num << 32;
        u64 mode = SCE_GIF_SET_TAG(0, 0, 0, 0, SCE_GIF_IMAGE, 0);
        GP_TRANS_TAG(pPacket->clut);
        pPacket->clut.regs.gif.data = SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1);
        pPacket->clut.regs.gif.addr = SCE_GIF_PACKED_AD;
        *(u64 *)&pPacket->clut.regs.bitblt = SCE_GS_SET_BITBLTBUF(0, 0, 0, tbp, tbw, psm);
        pPacket->clut.regs.bitblt.addr = SCE_GS_BITBLTBUF;
        pPacket->clut.regs.trxPos.set(SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0), SCE_GS_TRXPOS);
        pPacket->clut.regs.trxReg.data = w | height;
        pPacket->clut.regs.trxReg.addr = SCE_GS_TRXREG;
        pPacket->clut.regs.trxDir.set(0, SCE_GS_TRXDIR);
        pPacket->clut.regs.imageGif.data = SCE_GIF_SET_TAG(qwc, 1, 0, 0, 0, 0) | mode;
        pPacket->clut.regs.imageGif.addr = 0;
        GP_TRANS_IMAGE(pPacket->clut, pClut, qwc);
        GP_TRANS_FLUSH(pPacket->clut, VIF1_FLUSH);
        return SCE_GS_TEXFLUSH;
    }
end:;
}

/* what never changes in the packet of a shadow; places and depth are filled in for each picture */
void Gp_init_kage(GP_KAGE_WORK *p) {
    f32 q = 1.0f;
    p->head.setDma(sizeof(GP_KAGE_WORK) / 16 - 1);
    p->head.setGif(SCE_GIF_SET_TAG(sizeof(GP_KAGE_WORK) / 16 - 2, 1, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
    p->alpha.set(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
    p->test.set(SCE_GS_SET_TEST(0, SCE_GS_ALPHA_GREATER, 0x40, 0, 0, 0, 1, SCE_GS_ZGEQUAL), SCE_GS_TEST_1);
    p->clamp.set(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), SCE_GS_CLAMP_1);
    p->zbuf.set(SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, 1), SCE_GS_ZBUF_1);
    p->tex0.set(SCE_GS_SET_TEX0(0x2600, 8, SCE_GS_PSMT4, 6, 6, 1, 0, 0x1C00, 0, 0, 0, 1), SCE_GS_TEX0_1);
    p->tex1.set(SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    for (int i = 0; i < GP_KAGE_WORK::QUAD_NUM; i++) {
        GP_KAGE_WORK::QUAD &quad = p->quad[i];
        quad.rgbaq.set(SCE_GS_SET_RGBAQ(0xFF, 0xFF, 0xFF, 0x80, *(u32 *)&q), SCE_GS_RGBAQ);
        quad.vtx[0].st.s = 0.0f;
        quad.vtx[0].st.t = 0.0f;
        quad.vtx[0].st.addr = SCE_GS_ST;
        quad.vtx[1].st.s = 0.0f;
        quad.vtx[1].st.t = 1.0f;
        quad.vtx[1].st.addr = SCE_GS_ST;
        quad.vtx[2].st.s = 1.0f;
        quad.vtx[2].st.t = 0.0f;
        quad.vtx[2].st.addr = SCE_GS_ST;
        quad.vtx[3].st.s = 1.0f;
        quad.vtx[3].st.t = 1.0f;
        quad.vtx[3].st.addr = SCE_GS_ST;
        quad.vtx[0].xyz.addr = SCE_GS_XYZ3;
        quad.vtx[1].xyz.addr = SCE_GS_XYZ3;
        quad.vtx[2].xyz.addr = SCE_GS_XYZ2;
        quad.vtx[3].xyz.addr = SCE_GS_XYZ2;
    }
    p->zbufEnd.set(SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, 0), SCE_GS_ZBUF_1);
}

/* the place in the picture. GUESS: the name */
inline void getScreenPos(int *dst, const cMatrix &mtx, cVec pos) {
    sceVu0RotTransPers(dst, mtx.m, pos.v, 1);
}

void setKageQuad(GP_KAGE_WORK::QUAD *pQuad, const cVec &pos, const Quaternion &rot, u8 alpha, f32 size) {
    cMatrix mtx;
    cVec scale(size, 1.0f, size);
    MtxInitCoord(mtx, pos, rot, scale);
    static cVec Corner[4] = {
        cVec(1.0f, 0.0f, 1.0f),
        cVec(1.0f, 0.0f, -1.0f),
        cVec(-1.0f, 0.0f, 1.0f),
        cVec(-1.0f, 0.0f, -1.0f)
    };
    u32 clip;
    {
        cMatrix clipMtx;
        sceVu0FVECTOR v;
        MtxMultiply(clipMtx, pCamWork->m_ClipMtxWide, mtx);
        clip = ApplyMatrixClip(v, clipMtx, Corner[0]);
        clip <<= 6;
        clip |= ApplyMatrixClip(v, clipMtx, Corner[1]);
        clip <<= 6;
        clip |= ApplyMatrixClip(v, clipMtx, Corner[2]);
        clip <<= 6;
        clip |= ApplyMatrixClip(v, clipMtx, Corner[3]);
    }
    if ((clip & 0xFFFFFF) == 0) {
        f32 q = 1.0f;
        sceVu0IVECTOR xyz[4];
        MtxMultiply(mtx, pCamWork->m_ScreenMtx, mtx);
        for (int i = 0; i < ARRAY_NUM(Corner); i++) {
            getScreenPos(xyz[i], mtx, Corner[i]);
        }
        pQuad->vtx[0].xyz.data = SCE_GS_SET_XYZ(xyz[0][0], xyz[0][1], xyz[0][2]);
        pQuad->vtx[1].xyz.data = SCE_GS_SET_XYZ(xyz[1][0], xyz[1][1], xyz[1][2]);
        pQuad->vtx[2].xyz.data = SCE_GS_SET_XYZ(xyz[2][0], xyz[2][1], xyz[2][2]);
        pQuad->vtx[3].xyz.data = SCE_GS_SET_XYZ(xyz[3][0], xyz[3][1], xyz[3][2]);
        pQuad->rgbaq.data = SCE_GS_SET_RGBAQ(0xFF, 0xFF, 0xFF, alpha, *(u32 *)&q);
    } else {
        clearKageQuad(pQuad);
    }
}

/* nothing is seen of it */
void clearKageQuad(GP_KAGE_WORK::QUAD *pQuad) {
    f32 q = 1.0f;
    pQuad->rgbaq.data = SCE_GS_SET_RGBAQ(0, 0, 0, 0, *(u32 *)&q);
    pQuad->vtx[3].xyz.data = 0;
    pQuad->vtx[2].xyz.data = 0;
    pQuad->vtx[1].xyz.data = 0;
    pQuad->vtx[0].xyz.data = 0;
}
