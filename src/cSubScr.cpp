#include "cSubScr.h"
#include "include_asm.h"
#include "cObjBase.h"
#include "packet.h"

/* what never changes in the packet of a shadow; places and depth are filled in for each picture */
void Gp_init_kage(GP_KAGE_WORK *p) {
    f32 q = 1.0f;
    p->head.setDma(sizeof(GP_KAGE_WORK) / 16 - 1);
    p->head.setGif(SCE_GIF_SET_TAG(sizeof(GP_KAGE_WORK) / 16 - 2, 1, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
    p->alpha.set(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
    p->test.set(SCE_GS_SET_TEST(0, 6, 0x40, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    p->clamp.set(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), SCE_GS_CLAMP_1);
    p->zbuf.set(SCE_GS_SET_ZBUF(0xF8, SCE_GS_PSMZ16S, 1), SCE_GS_ZBUF_1);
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
    p->zbufEnd.set(SCE_GS_SET_ZBUF(0xF8, SCE_GS_PSMZ16S, 0), SCE_GS_ZBUF_1);
}

INCLUDE_ASM(func_0015EC60);

INCLUDE_ASM(func_0015EEE0);

INCLUDE_ASM(Draw_Line2__FPC4cVecUiUib);

INCLUDE_ASM(Draw_Line_sc__FPA3_fUiUib);

INCLUDE_ASM(Circle_line2__FPCffUibi);

INCLUDE_ASM(Draw_Poly_sc__FPA3_CfUi);

INCLUDE_ASM(drawCircleLine__FPC4cVecT0fUi);

INCLUDE_ASM(drawLocator__FRC7cMatrixf);

INCLUDE_ASM(drawArrow__FRC4cVecT0Ui);

INCLUDE_ASM(drawArrow3D__FRC4cVecT0fUi);

INCLUDE_ASM(Trans__Fv);

INCLUDE_ASM(func_0015FC10);

INCLUDE_ASM(func_0015FCB8);

INCLUDE_ASM(func_0015FD18);

INCLUDE_ASM(func_0015FD68);

INCLUDE_ASM(init__7cSubScr);

INCLUDE_ASM(clearHistory__7cSubScr);

INCLUDE_ASM(func_0015FF10);

INCLUDE_ASM(SubScrOn__7cSubScr9eSubScrIdUcUc);

INCLUDE_ASM(func_001601D8);

INCLUDE_ASM(func_00160B90);

INCLUDE_ASM(func_00160C48);

INCLUDE_ASM(func_00160D50);

INCLUDE_ASM(func_00160E78);

INCLUDE_ASM(func_00160F38);

INCLUDE_ASM(func_00160FF0);

INCLUDE_ASM(func_00161288);

INCLUDE_ASM(finish__7cSubScr);

INCLUDE_ASM(func_001612C8);

INCLUDE_ASM(func_00161480);

INCLUDE_ASM(func_001614B0);
