/* Drawing of single polygons: each call writes a packet and puts it into an ordering table. */
#ifndef GP_H
#define GP_H

#include "cOtManager.h"
#include "types.h"

/* What differs from the usual settings of a polygon; m_Flag tells which members count. */
class GP_INFO {
public:
    enum {
        UV_RECT = 0x01,  /* m_Uv: left, top, right, bottom */
        UV_POINT = 0x10, /* m_Uv: u and v of each of the four points */
        CUT_END = 0x04,   /* only the part of the picture at its start: m_RateX, m_RateY */
        CUT_START = 0x08, /* the first point goes back from the second one by these */
        TEST = 0x20,
        ALPHA = 0x40,
        CLAMP = 0x80
    };

    GP_INFO() { m_Flag = 0; }

    u32 m_Flag;     /* 0x00 */
    f32 m_Uv[8];    /* 0x04 */
    f32 m_RateX;    /* 0x24 */
    f32 m_RateY;    /* 0x28 */
    u64 m_Test;     /* 0x30 TEST register of the GS */
    u64 m_Alpha;    /* 0x38 ALPHA register of the GS */
    u64 m_Clamp;    /* 0x40 CLAMP register of the GS */
};

struct GP_POLY4_WORK;
struct GP_FAN_WORK;

/* These give the packet, 0: there is no room for one */
void *Gp_draw_line(const f32 (*pos)[4], u32 color, u32 isScreen, eOtType otType, u32 otNo, const GP_INFO *pInfo);
void Gp_init();
void Gp_reset(); /* the packets of a new frame. GUESS: the names of these three */
void *Gp_allocPacket(u32 size); /* the same as Gp_alloc */
void *Gp_alloc(u32 size); /* room for a packet of this frame, 0: none is left. GUESS: the name */
void *Gp_draw_poly3(const f32 (*pos)[4], u32 color, u32 isScreen, eOtType otType, u32 otNo);
/* one colour for each corner */
void *Gp_draw_polyG4(const f32 (*pos)[4], const u32 *color, u32 isScreen, eOtType otType, u32 otNo);
/* gives the packet, 0: there is no room for one */
GP_POLY4_WORK *Gp_draw_poly4(const f32 (*pos)[4], u32 color, u32 num, const GP_INFO *pInfo, eOtType otType, u32 otNo);
/* returns the packet, 0: there was no room for it */
void *Gp_draw_polyFT4(const f32 (*pos)[4], u32 color, u32 isScreen, u32 *pTex, u32 texAddr, u32 clutAddr, const GP_INFO *pInfo, eOtType otType, u32 otNo);

/* GUESS: the names. A texture between two corners; the second one: the texture is a file in the TIM2 format. They give the packet, 0: there is no room for one */
struct GP_FT4_WORK;
GP_FT4_WORK *Gp_draw_spriteFT4(const f32 (*pos)[4], u32 color, u32 num, u32 *pTex, u32 texAddr, u32 clutAddr, const GP_INFO *pInfo, eOtType otType, u32 otNo);
GP_FT4_WORK *Gp_draw_spriteTim2(const f32 (*pos)[4], u32 color, u32 num, u32 *pTex, u32 texAddr, u32 clutAddr, const GP_INFO *pInfo, eOtType otType, u32 otNo);

/* GUESS: the name. A picture between two corners */
void *Gp_draw_sprite(const f32 (*pos)[4], u32 color, u32 num, const GP_INFO *pInfo, eOtType otType, u32 otNo);

/* GUESS: the name. A rectangle of one colour, turned by angle; places and sizes in 1/16 of a pixel. */
void Gp_draw_rect(f32 x, f32 y, f32 z, f32 w, f32 h, u32 color, f32 angle, const GP_INFO *pInfo, eOtType otType, u32 otNo, u32 corner);

/* GUESS: the name. A fan of triangles with a texture; s and t of each point; isScreen: the points are places in the picture.
   texAddr, clutAddr: where the texture lies in the memory of the GS. Gives the packet, 0: there is no room for one */
GP_FAN_WORK *Gp_draw_fan(const f32 (*pos)[4], const f32 *s, const f32 *t, u32 num, u32 color, int isScreen, u32 *pTex, u32 texAddr, u32 clutAddr,
                         const GP_INFO *pInfo, eOtType otType, u32 otNo);

enum { GP_WORK_SIZE = 0x60000 }; /* room for the packets of a frame */
extern u8 g_GpWork[2][GP_WORK_SIZE]; /* GUESS: the names of both */
extern u8 *g_pGpWork; /* the next free place */

extern u32 STENCIL_COCKPIT_ADDR; /* where the texture of the cockpit lies in the memory of the GS */
inline u32 &getStencilCockpitAddr() { return STENCIL_COCKPIT_ADDR; }

#endif
