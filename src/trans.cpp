#include "cSubScr.h"
#include "cCockpit.h"
#include "cMessage.h"
#include "cScenario.h"
#include "cScrSpriteDraw.h"
#include "classCFILTER_TAG.h"
#include "cModel.h"
#include "dbObj.h"
#include "display.h"
#include "eekernel.h"
#include "espWork.h"
#include "fpu.h"
#include "libgraph.h"
#include "libvu0.h"
#include "moji.h"
#include "main.h"
#include "mtx.h"
#include "Sys.h"


void Draw_Line2(const cVec *pos, u32 num, u32 color, bool zTest) {
    if (bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_LINE)) {
        return;
    }
    GP_INFO info;
    if (!zTest) {
        info.m_Flag = GP_INFO::TEST;
        info.m_Test = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    }
    u32 lastOut = 0;
    for (u32 i = 0; i < num; i++) {
        u32 out = 0;
        cVec v;
        MtxApply(v.v, pCamWork->m_ScreenMtx, pos[i]);
        if (v.w < 0.1f) {
            out = 0x80;
        }
        VecDiv(v.v, v.w);
        if (v.x < 0.0f || v.x > 4095.9f || v.y < 0.0f || v.y > 4095.9f) {
            out = 0x80;
        }
        if (i != 0 && out == 0 && lastOut == 0) {
            Gp_draw_line((const f32 (*)[4])&pos[i - 1], color, 0, OT_TYPE_8, 2, &info);
        }
        lastOut = out;
    }
}

void Draw_Line_sc(f32 (*pos)[4], u32 num, u32 color, bool zTest) {
    if (bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_LINE)) {
        return;
    }
    GP_INFO info;
    if (!zTest) {
        info.m_Flag = GP_INFO::TEST;
        info.m_Test = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    }
    num++;
    u32 lastOut = 0;
    for (u32 i = 0; i < num; i++) {
        sceVu0FVECTOR point;
        point[0] = pos[i][0] + (0x800 - DISPLAY_W / 2);
        point[1] = pos[i][1] + DISPLAY_TOP;
        point[2] = pos[i][2];
        point[3] = 1.0f;
        sceVu0DivVector(point, point, 1.0f);
        u32 out = 0;
        if (point[0] < 0.0f || point[0] > 4095.9f || point[1] < 0.0f || point[1] > 4095.9f) {
            out = 0x80;
        }
        if (i != 0 && out == 0 && lastOut == 0) {
            Gp_draw_line(&pos[i - 1], color, 1, OT_TYPE_8, 2, &info);
        }
        lastOut = out;
    }
}

void Circle_line2(const f32 *, f32, u32, bool, int) {
}

void Draw_Poly_sc(const f32 (*pos)[4], u32 color) {
    Gp_draw_poly4(pos, color, 1, 0, OT_TYPE_8, 2);
}

void drawCircleLine(const cVec *pStart, const cVec *pEnd, f32 radius, u32 color) {
    cVec line[5];
    cVec dir = *pEnd - *pStart;
    f32 lenXZ = fpuSqrt(dir.x * dir.x + dir.z * dir.z);
    f32 len = fpuSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    cMatrix mtx;
    mtx.setUnit();
    MtxRotX(mtx, -capVu0Atan2(dir.y, lenXZ));
    MtxRotY(mtx, capVu0Atan2(dir.x, dir.z));
    MtxCopyTrans(mtx, *pStart);
    cVec pos[18] = {
        cVec(-radius, 0.0f, 0.0f),
        cVec(-radius / 1.414f, radius / 1.414f, 0.0f),
        cVec(0.0f, radius, 0.0f),
        cVec(radius / 1.414f, radius / 1.414f, 0.0f),
        cVec(radius, 0.0f, 0.0f),
        cVec(radius / 1.414f, -radius / 1.414f, 0.0f),
        cVec(0.0f, -radius, 0.0f),
        cVec(-radius / 1.414f, -radius / 1.414f, 0.0f),
        cVec(-radius, 0.0f, 0.0f),
        cVec(-radius, 0.0f, len),
        cVec(-radius / 1.414f, radius / 1.414f, len),
        cVec(0.0f, radius, len),
        cVec(radius / 1.414f, radius / 1.414f, len),
        cVec(radius, 0.0f, len),
        cVec(radius / 1.414f, -radius / 1.414f, len),
        cVec(0.0f, -radius, len),
        cVec(-radius / 1.414f, -radius / 1.414f, len),
        cVec(-radius, 0.0f, len)
    };
    for (int i = 0; i < ARRAY_NUM(pos); i++) {
        MtxApply(pos[i].v, mtx.m, pos[i].v);
    }
    Draw_Line2(&pos[0], 9, color, true);
    Draw_Line2(&pos[9], 9, color, true);
    int num = 8; /* the lines between the two circles */
    for (int i = 0; num != 0; i++, num--) {
        line[0].x = pos[i].x;
        line[0].y = pos[i].y;
        line[0].z = pos[i].z;
        line[1].x = pos[i + 9].x;
        line[1].y = pos[i + 9].y;
        line[1].z = pos[i + 9].z;
        Draw_Line2(line, 2, color, true);
    }
}

/* the three axes of a matrix: x red, y green, z blue, grey below zero */
void drawLocator(const cMatrix &mtx, f32 size) {
    cVec line[2];
    line[0] = mtx * cVec(-size, 0.0f, 0.0f);
    line[1] = mtx * cVec(0.0f, 0.0f, 0.0f);
    Draw_Line2(line, 2, 0xFFA0A0A0, true);
    line[0] = mtx * cVec(0.0f, 0.0f, 0.0f);
    line[1] = mtx * cVec(size, 0.0f, 0.0f);
    Draw_Line2(line, 2, 0xFF0000FF, true);
    line[0] = mtx * cVec(0.0f, -size, 0.0f);
    line[1] = mtx * cVec(0.0f, 0.0f, 0.0f);
    Draw_Line2(line, 2, 0xFFA0A0A0, true);
    line[0] = mtx * cVec(0.0f, 0.0f, 0.0f);
    line[1] = mtx * cVec(0.0f, size, 0.0f);
    Draw_Line2(line, 2, 0xFF00FF00, true);
    line[0] = mtx * cVec(0.0f, 0.0f, -size);
    line[1] = mtx * cVec(0.0f, 0.0f, 0.0f);
    Draw_Line2(line, 2, 0xFFA0A0A0, true);
    line[0] = mtx * cVec(0.0f, 0.0f, 0.0f);
    line[1] = mtx * cVec(0.0f, 0.0f, size);
    Draw_Line2(line, 2, 0xFFFF0000, true);
}

void drawArrow(const cVec &, const cVec &, u32) {
}

void drawArrow3D(const cVec &, const cVec &, f32, u32) {
}

/* draws everything */
void Trans() {
    Trans_Clipmatrix_set();
    ScrDraw->drawInit();
    ObjTrans();
    g_Sce->trans();
    Message->draw();
    TransEsp();
    Cockpit->trans();
    SubScr->trans();
}

/* GUESS: nothing calls this function, all that is left of it in the game is its text */
void dispTransName(s16 x) {
    DebugPrintf(x, 0, 0, "TRANS");
}

static int PathWait;

/* waits until the picture is drawn and puts the filters over it */
void execFilter() {
    PathWait = 1;
    while (PathWait != 0) {
        PathWait = sceGsSyncPath(1, 0);
    }
    FilterTime = *T1_COUNT;
    if (!bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_FILTER)) {
        cFilter_tag.initialize();
        cFilter_tag.Filter_main();
    }
    FilterTime -= *T1_COUNT;
}
