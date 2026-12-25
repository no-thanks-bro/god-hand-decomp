/* Samples for asm_rare_review.md, compiled with the proposed vu0.h and vec.h of this folder. The classes are stand-ins. */
#include "vec.h"
#include "cOmDoor.h"
#include "cOmDoor2.h"
#include "cCollisionScroll.h"
#include "cSnd.h"
#include "rnd.h"
#include "mtx.h"
#include "gp.h"
#include "libvu0.h"

void cOmDoor::setObjCollision() {
    cVec size(m_Size.x, m_Size.y, m_Size.z);
    size += 0.1f;
    cVec ofs(m_Size.x * -0.5f, m_Size.y * 0.5f, 0.0f);
    cVec rot(0.0f, 0.0f, 0.0f);
    SCROLL_ATTR attr[6] = {
        { 0x20000, 0x40 },
        { 0x40000, 0x40 },
        { 0x10000, 0x40 },
        { 0x10000, 0x40 },
        { 0x10000, 0x40 },
        { 0x10000, 0x40 }
    };
    const cMatrix *mtx = &m_Mtx;
    m_pObjColl = g_CollScr.createBox(this, mtx, ofs, rot, size, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
}

void cOmDoor2::setObjCollision() {
    cVec size(m_Size.x, m_Size.y, m_Size.z);
    size += 0.1f;
    cVec ofs(0.0f, m_Size.y * 0.5f, 0.0f);
    cVec rot(0.0f, 0.0f, 0.0f);
    SCROLL_ATTR attr[6] = {
        { 0x20000 },
        { 0x40000 },
        { 0x10000 },
        { 0x10000 },
        { 0x10000 },
        { 0x10000 }
    };
    const cMatrix *mtx = &m_Mtx;
    m_pObjColl = g_CollScr.createBox(this, mtx, ofs, rot, size, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
}

/* 0x1bbc08 */
extern "C" void func_0014FA60(void *, f32, f32);
struct Om { char p0[0xF0]; cVec *pos; char pf4[0xC]; f32 rx, ry; char p108[0x144]; f32 alpha; u32 flag250; char p254[0xA0]; u8 rno0, r1, rno; char p2f7[0x39]; cVec spd; char p340[0x228]; s16 timer; s16 se; void func(); };
void Om::func() {
    switch (rno) {
    case 0:
        timer = 14;
        rno++;
    case 1:
        pos->y -= 0.1f;
        if (timer == 0) rno++;
        else timer--;
        break;
    case 2:
        timer = 30;
        se = 15;
        Snd.SeCall((eSeBlk)0, 0x110, *(cObj *)this, 0, 0, 0, 0);
        spd.x = fRand1_1() * 0.2f;
        spd.y = 0.1f;
        spd.z = -0.1f;
        rno++;
    case 3:
        this->addNullSpeedDir(ry, 1.0f);
        rx += -0.1745329201221466f;
        spd -= 0.02f;
        if (timer < 15) {
            alpha -= 0.1f;
            flag250 |= 0x10;
            if (alpha <= 0.15f) { alpha = 0.0f; flag250 |= 2; flag250 &= ~0x10; }
        }
        if (se != 0 && --se == 0) Snd.SeCall((eSeBlk)0, 0x32, *(cObj *)this, 0, 0, 0, 0);
        if (timer != 0) timer--;
        else { rno = 0; rno0 = 1; }
        break;
    }
}

/* 0x15c928 */
void Gp_draw_poly4(const f32 (*)[4], u32, u32, const GP_INFO *, eOtType, u32);
extern int DISPLAY_W;
extern f32 D_00586B88;
void Gp_draw_rect(f32 x, f32 y, f32 z, f32 w, f32 h, u32 color, f32 angle, const GP_INFO *info, eOtType otType, u32 otNo, u32 corner) {
    cVec pos[4];
    cVec rot(0.0f, 0.0f, angle);
    cMatrix m;
    MtxInitRotVec(m, rot, 0);
    pos[0].set(-w, -h, z);
    pos[1].set(w, -h, z);
    pos[2].set(-w, h, z);
    pos[3].set(w, h, z);
    if (corner & 1) {
        pos[0].x = 0.0f;
        pos[2].x = 0.0f;
    }
    pos[0] = m * pos[0];
    pos[1] = m * pos[1];
    pos[2] = m * pos[2];
    pos[3] = m * pos[3];
    cVec scale(DISPLAY_W / 640.0f / (448.0f / 480.0f), D_00586B88, 1.0f);
    pos[0] *= scale;
    pos[1] *= scale;
    pos[2] *= scale;
    pos[3] *= scale;
    cVec ofs(x, y, 0.0f);
    pos[0] = pos[0] + ofs;
    pos[1] = pos[1] + ofs;
    pos[2] = pos[2] + ofs;
    pos[3] = pos[3] + ofs;
    Gp_draw_poly4((const f32 (*)[4])pos, color, 1, info, otType, otNo);
}

/* 0x133bc8 */
struct Box { int f0; int f4; int m_Flag; int fc; cVec m_Min; cVec m_Max; int f30[4]; cMatrix *m_pMtx; int f44[3]; cVec m_Ofs; cVec m_Size; cVec m_Vtx[8]; cVec m_World[8]; f32 m_Radius; int f174[3]; cVec m_Center; cMatrix m_Mtx; cVec m_1d0;
 void calc(); };
void Box::calc() {
    cMatrix m; cMatrix t;
    m.setUnit();
    m.m[3][0] = m_Ofs.x; m.m[3][1] = m_Ofs.y; m.m[3][2] = m_Ofs.z;
    mulMatrix(m, *m_pMtx, m);
    for (int i = 0; i < 8; i++) sceVu0ApplyMatrix(&m_World[i].x, m.m, &m_Vtx[i].x);
    sceVu0ApplyMatrix(&m_Center.x, m_pMtx->m, &m_Ofs.x);
    t = *m_pMtx; sceVu0CopyMatrix(m_Mtx.m, t.m);
    m_1d0 = m_Size;
    m_Min.x = m_Center.x - m_Radius; m_Min.y = m_Center.y - m_Radius; m_Min.z = m_Center.z - m_Radius;m_Max.x = m_Center.x + m_Radius; m_Max.y = m_Center.y + m_Radius; m_Max.z = m_Center.z + m_Radius;m_Flag &= ~2;
}
