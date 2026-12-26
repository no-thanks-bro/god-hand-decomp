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
        TEST = 0x20,
        ALPHA = 0x40
    };

    GP_INFO() { m_Flag = 0; }

    u32 m_Flag;     /* 0x00 */
    f32 m_Uv[8];    /* 0x04 */
    f32 m_Unknown24; /* 0x24 */
    f32 m_Unknown28; /* 0x28 */
    u32 m_Unknown2C; /* 0x2C */
    u64 m_Test;     /* 0x30 TEST register of the GS */
    u64 m_Alpha;    /* 0x38 ALPHA register of the GS */
    u64 m_Unknown40; /* 0x40 flag 0x80 */
};

struct GP_POLY4_WORK;
struct GP_FAN_WORK;

void Gp_draw_line(const f32 (*pos)[4], u32 color, u32 num, eOtType otType, u32 otNo, const GP_INFO *info);
void *Gp_alloc(u32 size); /* room for a packet of this frame, 0: none is left. GUESS: the name */
void Gp_draw_poly3(const f32 (*pos)[4], u32 color, u32 num, eOtType otType, u32 otNo);
/* gives the packet, 0: there is no room for one */
GP_POLY4_WORK *Gp_draw_poly4(const f32 (*pos)[4], u32 color, u32 num, const GP_INFO *info, eOtType otType, u32 otNo);
/* returns the packet, 0: there was no room for it */
void *Gp_draw_polyFT4(const f32 (*pos)[4], u32 color, u32 num, u32 *tex, u32 stencil, u32 uvRate, const GP_INFO *info, eOtType otType, u32 otNo);

/* GUESS: the name. A picture between two corners */
void Gp_draw_sprite(const f32 (*pos)[4], u32 color, u32 num, const GP_INFO *info, eOtType otType, u32 otNo);

/* GUESS: the name. A rectangle of one colour, turned by angle; places and sizes in 1/16 of a pixel. */
void Gp_draw_rect(f32 x, f32 y, f32 z, f32 w, f32 h, u32 color, f32 angle, const GP_INFO *info, eOtType otType, u32 otNo, u32 corner);

/* GUESS: the name. A fan of triangles with a texture; s and t of each point; isScreen: the points are places in the picture.
   texAddr, clutAddr: where the texture lies in the memory of the GS. Gives the packet, 0: there is no room for one */
GP_FAN_WORK *Gp_draw_fan(const f32 (*pos)[4], const f32 *s, const f32 *t, u32 num, u32 color, int isScreen, u32 *pTex, u32 texAddr, u32 clutAddr,
                         const GP_INFO *info, eOtType otType, u32 otNo);


extern u32 STENCIL_COCKPIT_ADDR; /* where the texture of the cockpit lies in the memory of the GS */

/* the picture that masks what the cockpit draws */
extern u32 STENCIL_COCKPIT_ADDR;

#endif
