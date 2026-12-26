#include "display.h"
#include "gp.h"
#include "include_asm.h"
#include "libvu0.h"
#include "mtx.h"
#include "vec.h"

INCLUDE_ASM(GetEulerXYZ__C10QuaternionR4cVec);

INCLUDE_ASM(SetEulerXYZ__10QuaternionRC4cVec);

INCLUDE_ASM(func_0015A6A0);

INCLUDE_ASM(SetVectorRotation__10QuaternionRC4cVecT1);

INCLUDE_ASM(SetCoordinateRotationZ__10QuaternionRC4cVecT1);

INCLUDE_ASM(func_0015ABA0);

INCLUDE_ASM(func_0015ADA0);

INCLUDE_ASM(func_0015AF30);

INCLUDE_ASM(func_0015B080);

INCLUDE_ASM(func_0015B0A0);

INCLUDE_ASM(func_0015B0C0);

INCLUDE_ASM(Gp_alloc__FUi);

INCLUDE_ASM(Gp_draw_line__FPA3_CfUiUi7eOtTypeUiPC7GP_INFO);

INCLUDE_ASM(Gp_draw_poly3__FPA3_CfUiUi7eOtTypeUi);

INCLUDE_ASM(Gp_draw_poly4__FPA3_CfUiUiPC7GP_INFO7eOtTypeUi);

INCLUDE_ASM(Gp_draw_polyFT4__FPA3_CfUiUiPUiUiUiPC7GP_INFO7eOtTypeUi);

INCLUDE_ASM(Gp_draw_fan__FPA3_CfPCfT1UiUiiPUiUiUiPC7GP_INFO7eOtTypeUi);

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
    Gp_draw_poly4((const f32 (*)[4])pos, color, 1, info, otType, otNo);
}

INCLUDE_ASM(Gp_draw_polyG4__FPA3_CfPCUiUi7eOtTypeUi);

INCLUDE_ASM(func_0015D168);

INCLUDE_ASM(func_0015D6E8);

INCLUDE_ASM(Gp_draw_sprite__FPA3_CfUiUiPC7GP_INFO7eOtTypeUi);

INCLUDE_ASM(func_0015DDF8);

INCLUDE_ASM(func_0015E0A0);

INCLUDE_ASM(func_0015E2E0);

INCLUDE_ASM(func_0015E510);

INCLUDE_ASM(func_0015E708);

INCLUDE_ASM(func_0015E8B8);
