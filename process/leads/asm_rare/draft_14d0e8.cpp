/* Not a match (95%): only for the operands of the product of two matrices, asm_rare_review.md. */
#include "types.h"
struct cMatrix { f32 m[4][4]; } __attribute__((aligned(16)));
struct cVec { f32 x, y, z, w; cVec(f32 a, f32 b, f32 c) { x = a; y = b; z = c; w = 1.0f; } } __attribute__((aligned(16)));
extern "C" {
void sceVu0CopyMatrix(f32 (*dst)[4], const f32 (*src)[4]);
void sceVu0UnitMatrix(f32 (*dst)[4]);
void sceVu0MulMatrix(f32 (*dst)[4], const f32 (*a)[4], const f32 (*b)[4]);
void func_0030A3F8(f32 (*dst)[4], const f32 (*a)[4]);
void func_0030A8C8(f32 (*m)[4], const f32 *p, const f32 *z, const f32 *y);
void func_0030AA40(f32 (*m)[4], f32 scrz, f32 ax, f32 ay, f32 cx, f32 cy, f32 zmin, f32 zmax, f32 nearz, f32 farz);
f32 func_003A1AE8(f32);
}
void MtxMultiply(cMatrix &dst, const cMatrix &a, const cMatrix &b);
void MtxCopy(cMatrix &dst, const cMatrix &src);
struct Mesh { char p[0x414]; struct { char p[0x34]; u32 flag; } *f414; };
struct cModel { Mesh *getMeshPtr(int); };
struct Cam { cMatrix m; char p[0x210]; f32 fov; };
extern Cam *pCamWork;
struct cSys { char p[0x210]; u32 no; };
extern cSys Sys;
extern int DISPLAY_W;
extern f32 D_003C1190, D_00586B88;
extern cMatrix D_004A6900, D_004A6940;
struct Work { char p[0x10]; cMatrix m10, m50, m90; char pd0[0x40]; cMatrix m110; };
struct Obj { char p[0x80]; cMatrix m80; char pc0[0x70]; f32 f130, f134; char p138[0xf0]; Work *f228[2]; char p230[0x20]; u32 f250; void func(); };
inline Cam *cam_() { return pCamWork; }
inline f32 half(f32 a) { f32 r = a * 3.1415927f / 360.0f; return r; }
inline f32 screen(f32 t) { f32 r = D_003C1190 / D_00586B88 * 0.5f; f32 q = r / t; return q; }
inline f32 wide() { f32 r = DISPLAY_W / 640.0f; return r; }
#define TAN func_003A1AE8(half(cam_()->fov))
inline void mul(f32 (*d)[4], const f32 (*a)[4], const f32 (*b)[4]) { asm volatile("lqc2 $vf4, 0(%1)\n lqc2 $vf5, 16(%1)\n lqc2 $vf6, 32(%1)\n lqc2 $vf7, 48(%1)\n lqc2 $vf8, 0(%2)\n lqc2 $vf9, 16(%2)\n lqc2 $vf10, 32(%2)\n lqc2 $vf11, 48(%2)\n vmulax.xyzw ACC, $vf4, $vf8x\n vmadday.xyzw ACC, $vf5, $vf8y\n vmaddaz.xyzw ACC, $vf6, $vf8z\n vmaddw.xyzw $vf12, $vf7, $vf8w\n vmulax.xyzw ACC, $vf4, $vf9x\n vmadday.xyzw ACC, $vf5, $vf9y\n vmaddaz.xyzw ACC, $vf6, $vf9z\n vmaddw.xyzw $vf13, $vf7, $vf9w\n vmulax.xyzw ACC, $vf4, $vf10x\n vmadday.xyzw ACC, $vf5, $vf10y\n vmaddaz.xyzw ACC, $vf6, $vf10z\n vmaddw.xyzw $vf14, $vf7, $vf10w\n vmulax.xyzw ACC, $vf4, $vf11x\n vmadday.xyzw ACC, $vf5, $vf11y\n vmaddaz.xyzw ACC, $vf6, $vf11z\n vmaddw.xyzw $vf15, $vf7, $vf11w\n sqc2 $vf12, 0(%0)\n sqc2 $vf13, 16(%0)\n sqc2 $vf14, 32(%0)\n sqc2 $vf15, 48(%0)" : : "r"(d), "r"(a), "r"(b) : "memory"); }
inline void mulr(cMatrix &d, const cMatrix &a, const cMatrix &b) { mul(d.m, a.m, b.m); }
void Obj::func() {
    Work *w = f228[Sys.no & 1];
    if (!(((cModel *)this)->getMeshPtr(0)->f414->flag & 0x200000)) {
        mulr(w->m10, pCamWork->m, m80);
        mulr(w->m50, D_004A6900, m80);
        sceVu0CopyMatrix(w->m110.m, D_004A6940.m);
    } else {
        sceVu0CopyMatrix(w->m10.m, pCamWork->m.m);
        sceVu0CopyMatrix(w->m50.m, D_004A6900.m);
        sceVu0CopyMatrix(w->m110.m, D_004A6940.m);
    }
    sceVu0UnitMatrix(w->m90.m);
    if (f250 & 0x80000) {
        cMatrix cam;
        f32 pos[4], dir[4], up[4];
        pos[0] = 0.0f; pos[1] = 0.0f; pos[2] = 50.0f; pos[3] = 1.0f;
        dir[0] = 0.0f; dir[1] = 0.0f; dir[2] = -1.0f; dir[3] = 1.0f;
        up[0] = 0.0f; up[1] = 1.0f; up[2] = 0.0f; up[3] = 1.0f;
        func_0030A8C8(cam.m, pos, dir, up);
        cMatrix view;
        f32 t = TAN;
        func_0030AA40(view.m, screen(t), wide(), D_00586B88, f130 + 2048.0f, f134 + 2048.0f, 1.0f, 65535.0f, 0.1f, 600.0f);
        view.m[0][0] = -view.m[0][0];
        view.m[1][1] = -view.m[1][1];
        cMatrix tmp;
        MtxMultiply(tmp, view, cam);
        sceVu0CopyMatrix(w->m10.m, tmp.m);
        mulr(w->m10, w->m10, m80);
        cMatrix proj, inv, cam2;
        MtxCopy(cam2, cam);
        t = TAN;
        f32 ax = D_00586B88;
        f32 ay = wide();
        f32 scr = screen(t);
        f32 size = 160.0f / scr;
        sceVu0UnitMatrix(proj.m);
        proj.m[1][1] = proj.m[0][0] = -(0.2f / (size + size));
        proj.m[2][2] = 1.000333309173584f;
        proj.m[3][2] = -0.20003333687782288f;
        proj.m[2][3] = 1.0f;
        proj.m[3][3] = 0.0f;
        sceVu0MulMatrix(proj.m, proj.m, cam2.m);
        func_0030A3F8(inv.m, proj.m);
        sceVu0UnitMatrix(inv.m);
        inv.m[0][0] = scr * ay * size / 0.1f;
        inv.m[1][1] = scr * ax * size / 0.1f;
        inv.m[2][2] = -32767.0f;
        inv.m[3][2] = 32768.0f;
        inv.m[3][0] = 2048.0f;
        inv.m[3][1] = 2048.0f;
        inv.m[3][3] = 1.0f;
        mulr(w->m50, proj, m80);
        sceVu0CopyMatrix(w->m110.m, inv.m);
    }
}
