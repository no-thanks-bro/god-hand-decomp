#include "cSubScr.h"
#include "include_asm.h"
#include "cObjBase.h"
#include "packet.h"
#include "bg_mode.h"
#include "cMovie.h"
#include "cPlBase.h"
#include "cCockpit.h"
#include "cMessage.h"
#include "cScenario.h"
#include "cScrSpriteDraw.h"
#include "cSnd.h"
#include "classCFILTER_TAG.h"
#include "display.h"
#include "eekernel.h"
#include "espWork.h"
#include "fpu.h"
#include "libgraph.h"
#include "libvu0.h"
#include "mtx.h"
#include "pad.h"
#include "pl00.h"
#include "string.h"
#include "Sys.h"

void ObjTrans();
void Trans_Clipmatrix_set();
extern "C" void func_002AF028(cMessage *);
extern "C" void func_001410A8(cCockpit *);

extern u32 FilterTime; /* GUESS: the name; how long the filters take, in counts of T1 */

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

void Circle_line2(const f32 *, f32, u32, bool, int) {
}

void Draw_Poly_sc(const f32 (*pos)[4], u32 color) {
    Gp_draw_poly4(pos, color, 1, 0, OT_TYPE_8, 2);
}

INCLUDE_ASM(drawCircleLine__FPC4cVecT0fUi);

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
    func_002AF028(Message);
    TransEsp();
    func_001410A8(Cockpit);
    SubScr->trans();
}

static int PathWait;

/* waits until the picture is drawn and puts the filters over it */
void execFilter() {
    PathWait = 1;
    while (PathWait != 0) {
        PathWait = sceGsSyncPath(1, 0);
    }
    FilterTime = *T1_COUNT;
    if (!bitCkTop(Sys.m_Flag58c, 37)) {
        cFilter_tag.initialize();
        cFilter_tag.Filter_main();
    }
    FilterTime -= *T1_COUNT;
}

bool cSubScr::entry(cSubScrBase *pScr, eSubScrId id) {
    int no = getFreeNo();
    if (no < 0) {
        return false;
    }
    m_Screen[no].pScr = pScr;
    m_Screen[no].id = id;
    return true;
}

cSubScrBase *cSubScr::search(eSubScrId id) {
    if (id == SUB_SCR_NONE) {
        return 0;
    }
    for (int i = 0; i < SUB_SCR_NUM; i++) {
        if (m_Screen[i].id == id) {
            return m_Screen[i].pScr;
        }
    }
    return 0;
}

int cSubScr::getFreeNo() {
    for (int i = 0; i < SUB_SCR_NUM; i++) {
        if (m_Screen[i].pScr == 0) {
            return i;
        }
    }
    return -1;
}

void cSubScr::init() {
    memset(m_Screen, 0, sizeof(m_Screen));
    entry(&m_Menu, SUB_SCR_MENU);
    entry(&m_Waza, SUB_SCR_WAZA);
    entry(&m_GodReel, SUB_SCR_GOD_REEL);
    entry(&m_Map, SUB_SCR_MAP);
    entry(&m_Option, SUB_SCR_OPTION);
    entry(&m_OptionT, SUB_SCR_OPTION_T);
    entry(&m_ShopEntrance, SUB_SCR_SHOP_ENTRANCE);
    entry(&m_ShopMain, SUB_SCR_SHOP_MAIN);
    entry(&m_Bonus, SUB_SCR_BONUS);
    for (int i = 0; i < SUB_SCR_NUM; i++) {
        if (m_Screen[i].pScr) {
            m_Screen[i].pScr->init();
        }
    }
    m_Id = SUB_SCR_NONE;
    m_Step = STEP_NONE;
    m_FadeColor.rgba = 0;
    m_FadeStep = FADE_STEP_CLEAR;
    resetHistory();
}

void cSubScr::clearHistory() {
    resetHistory();
}

void cSubScr::forceClose() {
    if (bitCkTop(Sys.m_Flag5e4, 4)) {
        cSubScrBase *pScr = getScreen();
        if (pScr) {
            pScr->close();
        }
        m_Id = SUB_SCR_NONE;
        u8 on = bitCkTop(&Sys.m_StopFlag2, 13);
        Sys.m_StopFlag[0] = m_StopFlag;
        Sys.m_StopFlag2 = m_StopFlag2;
        if (on) {
            bitOnTop(&Sys.m_StopFlag2, 13);
        } else {
            bitOffTop(&Sys.m_StopFlag2, 13);
        }
        bitOffTop(Sys.m_Flag5e4, 4);
        m_FadeStep = 0;
        m_Step = STEP_NONE;
        resetHistory();
    }
}

void cSubScr::SubScrOn(eSubScrId id, u8 mode, u8 flag) {
    if (bitCkTop(Sys.m_Flag5e4, 2) || bitCkTop(Sys.m_Flag5e4, 3) || flagTest(Sys.m_Flag5e4[0], 6) || flagTest(Sys.m_Flag584, 3)
        || bitCkTop(Sys.m_Flag5e4, 10)) {
        return;
    }
    if (m_Step != STEP_NONE) {
        return;
    }
    m_Flag = flag;
    m_StopFlag = Sys.m_StopFlag[0];
    m_StopFlag2 = Sys.m_StopFlag2;
    m_Id = id;
    m_HistoryNum = 0;
    switch (id) {
    case SUB_SCR_WAZA:
        m_Waza.m_Mode = mode;
        break;
    case SUB_SCR_GOD_REEL:
        m_GodReel.m_Mode = mode;
        break;
    case SUB_SCR_MAP:
        m_Map.m_Mode = mode;
        break;
    case SUB_SCR_OPTION:
        m_Option.m_Mode = 0;
        break;
    case SUB_SCR_OPTION_T:
        m_OptionT.m_Mode = 0;
        break;
    case SUB_SCR_SHOP_MAIN:
        m_ShopMain.m_Mode = 0;
        break;
    case SUB_SCR_SHOP_ENTRANCE:
        m_ShopEntrance.m_Mode = 0;
        break;
    case SUB_SCR_BONUS:
        m_Bonus.m_Mode = 0;
        break;
    case SUB_SCR_MENU:
    default:
        m_Map.m_Mode = 0;
        break;
    }
    m_Step = STEP_START;
    Getplayer()->m_MutekiTime = 5.0f;
    bitOnTop(Sys.m_StopFlag, 1);
    bitOnTop(Sys.m_StopFlag, 0);
    bitOnTop(Sys.m_StopFlag, 2);
    bitOnTop(Sys.m_StopFlag, 3);
    bitOnTop(Sys.m_StopFlag, 4);
    bitOnTop(Sys.m_StopFlag, 13);
    bitOnTop(&Sys.m_StopFlag2, 6);
    bitOnTop(Sys.m_Flag5e4, 4);
    m_History[m_HistoryNum] = id;
    m_HistoryNum++;
}

void cSubScr::move() {
    if (bitCkTop(Sys.m_Flag58c, 0)) {
        return;
    }
    cSubScrBase *pScr = getScreen();
    if (pScr && pScr->m_Locked) {
        return;
    }
    switch (m_Step) {
    case STEP_NONE:
        break;
    case STEP_START:
        bitOnTop(Sys.m_StopFlag, 1);
        bitOnTop(Sys.m_StopFlag, 0);
        bitOnTop(Sys.m_StopFlag, 2);
        bitOnTop(Sys.m_StopFlag, 3);
        bitOnTop(Sys.m_StopFlag, 4);
        bitOnTop(Sys.m_StopFlag, 13);
        bitOnTop(Sys.m_Flag5e4, 4);
        for (int i = 0; i < SUB_SCR_NUM; i++) {
            cSubScrBase *p = m_Screen[i].pScr;
            if (p) {
                p->m_Cursor = 0;
                p->m_Cursor2 = 0;
                p->m_Cursor3 = 0;
                p->m_Unknown5D = 0;
            }
        }
        if (m_Flag & FLAG_START_NO_FADE) {
            m_FadeStep = 0;
            m_Step = STEP_OPEN;
        } else {
            if (m_FadeStep == 0) {
                Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, FADE_FRAME);
                m_FadeStep++;
            }
            if (Fade.isEnd()) {
                m_FadeStep = 0;
                m_Step = STEP_OPEN;
            }
        }
        break;
    case STEP_OPEN:
        if (pScr) {
            if (m_Id == SUB_SCR_WAZA || m_Id == SUB_SCR_SHOP_MAIN) {
                ((pl00 *)Getplayer())->SubscreenMode(1);
                bitOffTop(Sys.m_StopFlag, 0);
            }
            pScr->open();
            pScr->move();
        }
        m_Step++;
        break;
    case STEP_OPEN_WAIT:
        m_Step++;
        break;
    case STEP_FADE_IN:
        if ((m_Flag & FLAG_OPEN_NO_FADE) && !(m_Flag & FLAG_CHANGE)) {
            m_FadeStep = 0;
            m_Step = STEP_MAIN;
        } else {
            if (m_FadeStep == 0) {
                Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, FADE_FRAME);
                m_FadeStep++;
            }
            if (Fade.m_Status == 0) {
                m_Step = STEP_MAIN;
                m_FadeStep = 0;
                m_Flag &= ~FLAG_CHANGE;
            }
        }
        break;
    case STEP_MAIN:
        if (bitCkTop(Sys.m_StopFlag, 43)) {
            break;
        }
        if (pScr) {
            pScr->control();
            pScr->move();
            eSubScrId id = pScr->m_NextId;
            if (id == SUB_SCR_NONE) {
                m_Step = STEP_END;
            } else if (id == SUB_SCR_BONUS_MOVIE) {
                m_NextId = id;
                m_Step = STEP_MOVIE;
            } else if (id == SUB_SCR_SAVE) {
                m_NextId = id;
                m_Step = STEP_SAVE;
            } else if (id == SUB_SCR_LOAD) {
                m_Step = STEP_LOAD;
                m_NextId = id;
            } else if (id == SUB_SCR_BACK) {
                if (m_HistoryNum == 1) {
                    m_Step = STEP_END;
                } else {
                    m_HistoryNum--;
                    m_Step = STEP_CHANGE;
                    m_NextId = m_History[m_HistoryNum];
                    m_History[m_HistoryNum] = SUB_SCR_NONE;
                    if (m_HistoryNum >= 3) {
                        if (m_History[m_HistoryNum - 1] == SUB_SCR_MAP) {
                            m_ShopEntrance.m_Mode = 1;
                        }
                    } else if (m_NextId == SUB_SCR_MAP) {
                        m_Map.m_Mode = 2;
                    }
                }
            } else if (id != m_Id) {
                m_Step = STEP_CHANGE;
                m_History[m_HistoryNum] = m_Id;
                m_HistoryMode[m_HistoryNum] = pScr->m_Mode;
                m_HistoryNum++;
                m_NextId = pScr->m_NextId;
                switch (m_NextId) {
                case SUB_SCR_SHOP_ENTRANCE:
                    m_ShopEntrance.m_Mode = 1;
                    break;
                case SUB_SCR_WAZA:
                    if (m_Id == SUB_SCR_SHOP_MAIN) {
                        m_Waza.m_Mode = 1;
                    }
                    break;
                }
            }
        }
        break;
    case STEP_CHANGE:
        m_Flag |= FLAG_CHANGE;
        if (m_FadeStep == 0) {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, FADE_FRAME);
            m_FadeStep++;
        }
        if (Fade.isEnd()) {
            m_FadeStep = 0;
            m_Step = STEP_CHANGE_CLOSE;
        }
        break;
    case STEP_CHANGE_CLOSE:
        if (m_NextId == SUB_SCR_TITLE) {
            bitOnTop(&Sys.m_Flag584, 16);
        }
        if (pScr) {
            switch (m_Id) {
            case SUB_SCR_WAZA:
            case SUB_SCR_SHOP_MAIN:
                ((pl00 *)Getplayer())->SubscreenMode(0);
                m_Step = STEP_CHANGE_PL_WAIT;
                break;
            case SUB_SCR_TITLE:
                bitOnTop(&Sys.m_Flag584, 16);
                break;
            default:
                m_Step = STEP_OPEN;
                break;
            }
            pScr->close();
        }
        m_Id = m_NextId;
        break;
    case STEP_CHANGE_PL_WAIT:
        if (Getplayer()->m_Rno2 < 2) {
            m_Step = STEP_OPEN;
            bitOnTop(Sys.m_StopFlag, 0);
        }
        break;
    case STEP_END:
        if (m_Flag & FLAG_END_NO_FADE) {
            m_FadeStep = 0;
            m_Step = STEP_END_CLOSE;
        } else {
            if (m_FadeStep == 0) {
                Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, FADE_FRAME);
                m_FadeStep++;
            }
            if (Fade.isEnd()) {
                m_FadeStep = 0;
                m_Step = STEP_END_CLOSE;
            }
        }
        break;
    case STEP_END_CLOSE:
        if (pScr) {
            if (m_Id == SUB_SCR_WAZA || m_Id == SUB_SCR_SHOP_MAIN) {
                ((pl00 *)Getplayer())->SubscreenMode(0);
            }
            pScr->close();
        }
        m_Id = SUB_SCR_NONE;
        Sys.m_StopFlag2 = m_StopFlag2;
        m_Step = STEP_END_FADE_IN;
        break;
    case STEP_END_FADE_IN:
        if (m_Flag & FLAG_END_NO_FADE_IN) {
            m_Step = STEP_NONE;
            bitOffTop(Sys.m_Flag5e4, 4);
            Sys.m_StopFlag[0] = m_StopFlag;
            m_FadeStep = 0;
        } else {
            if (m_FadeStep == 0) {
                Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, FADE_FRAME);
                m_FadeStep++;
            }
            if (Fade.m_Status != 0) {
                m_Step = STEP_NONE;
                bitOffTop(Sys.m_Flag5e4, 4);
                Sys.m_StopFlag[0] = m_StopFlag;
                m_FadeStep = 0;
            }
        }
        break;
    case STEP_SAVE:
        if (m_FadeStep == 0) {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, FADE_FRAME);
            m_FadeStep++;
        }
        if (Fade.isEnd()) {
            if (pScr) {
                pScr->close();
            }
            m_Id = m_NextId;
            m_FadeStep = 0;
            m_Step = STEP_SAVE_MAIN;
        }
        break;
    case STEP_SAVE_MAIN:
        if (moveSave()) {
            m_Step = STEP_SAVE_END;
        }
        break;
    case STEP_SAVE_END:
        m_Id = SUB_SCR_MAP;
        m_Map.m_Mode = 3;
        m_Step = STEP_OPEN;
        break;
    case STEP_LOAD:
        if (m_FadeStep == 0) {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, FADE_FRAME);
            m_FadeStep++;
        }
        if (Fade.isEnd()) {
            if (pScr) {
                pScr->close();
            }
            m_Id = m_NextId;
            m_FadeStep = 0;
            m_Step = STEP_LOAD_MAIN;
        }
        break;
    case STEP_LOAD_MAIN:
        if (moveLoad()) {
            m_Step = STEP_LOAD_END;
        }
        break;
    case STEP_LOAD_END:
        if (flagTest(Sys.m_Flag584, 6)) {
            forceClose();
            SubScrOn(SUB_SCR_MAP, 3, FLAG_START_NO_FADE | FLAG_END_NO_FADE_IN);
        } else {
            m_Id = SUB_SCR_OPTION;
        }
        m_Step = STEP_OPEN;
        break;
    case STEP_MOVIE:
        if (m_FadeStep == 0) {
            Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, FADE_FRAME);
            m_BgColor.rgba = Sys.m_BgColor;
            m_FadeStep++;
        }
        bitOnTop(Sys.m_StopFlag, 17);
        Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
        if (Fade.m_Status != 0) {
            break;
        }
        if (pScr) {
            pScr->close();
        }
        m_Id = m_NextId;
        m_FadeStep = 0;
        m_Step = STEP_MOVIE_MAIN;
        /* fall through */
    case STEP_MOVIE_MAIN:
        bitOnTop(Sys.m_StopFlag, 17);
        Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
        if (moveMovie()) {
            m_Step = STEP_MOVIE_END;
        }
        break;
    case STEP_MOVIE_END:
        Set_bg_mode(BG_MODE_COLOR, m_BgColor.c.r, m_BgColor.c.g, m_BgColor.c.b);
        bitOffTop(Sys.m_StopFlag, 17);
        forceClose();
        SubScrOn(SUB_SCR_BONUS, 0, 0);
        m_Step = STEP_OPEN;
        break;
    }
    moveFade();
    if (bitCkTop(&Sys.m_Flag584, 14)) {
        ScrDraw->clearZ(OT_TYPE_6, 5);
    }
}

void cSubScr::trans() {
    if (bitCkTop(Sys.m_Flag58c, 0)) {
        return;
    }
    if (bitCkTop(Sys.m_StopFlag, 43)) {
        return;
    }
    transFade();
    cSubScrBase *pScr = getScreen();
    if (pScr && !pScr->m_Hidden) {
        switch (m_Step) {
        case STEP_FADE_IN:
        case STEP_MAIN:
        case STEP_CHANGE:
        case STEP_END:
        case STEP_SAVE:
        case STEP_LOAD:
        case STEP_MOVIE:
            pScr->trans();
            break;
        }
    }
}

void cSubScr::moveFade() {
    if (m_FadeStep == FADE_STEP_CLEAR) {
        return;
    }
    if (m_FadeStep == FADE_STEP_DARK) {
        return;
    }
    if (m_FadeStep == FADE_STEP_IN) {
        m_FadeColor.rgba = (m_FadeColor.rgba & 0xFFFFFF) | ((int)((f32)m_FadeCount / FADE_COLOR_FRAME * 128.0f) << 24);
        if (m_FadeCount == FADE_COLOR_FRAME) {
            m_FadeStep = FADE_STEP_CLEAR;
        }
    }
    if (m_FadeStep == FADE_STEP_OUT) {
        m_FadeColor.rgba = (m_FadeColor.rgba & 0xFFFFFF) | ((int)((1.0f - (f32)m_FadeCount / FADE_COLOR_FRAME) * 128.0f) << 24);
        if (m_FadeCount == FADE_COLOR_FRAME) {
            m_FadeStep = FADE_STEP_DARK;
        }
    }
    m_FadeCount++;
}

void cSubScr::transFade() {
    GP_INFO info;
    info.m_Flag = GP_INFO::UV_RECT;
    cVec pos[4];
    pos[0].set(-1.0f, -1.0f, 0.0f, 1.0f);
    pos[1].set(513.0f, -1.0f, 0.0f, 1.0f);
    pos[2].set(-1.0f, 449.0f, 0.0f, 1.0f);
    pos[3].set(513.0f, 449.0f, 0.0f, 1.0f);
    GP_POLY4_WORK *p = Gp_draw_poly4((const f32 (*)[4])pos, m_FadeColor.rgba, 1, &info, OT_TYPE_6, 5);
    if (p) {
        p->test.data = SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 1);
    }
    getScrDraw()->drawInit();
    getScrDraw()->m_OtType = OT_TYPE_7;
    getScrDraw()->m_OtNo = 1;
}

bool cSubScr::moveSave() {
    if (bitCkTop(Sys.m_Flag58c, 84) || bitCkTop(Sys.m_Flag58c, 96) || flagTest(Sys.m_Flag58c[3], 6)) {
        return true;
    }
    switch (m_SubStep) {
    case 0:
        SaveLoad->openSave(SAVE_POINT_0);
        m_SubStep++;
    case 1:
        if (bitCkTop(Sys.m_Flag5e4, 33)) {
            return false;
        }
        break;
    }
    bitOffTop(&Sys.m_Flag584, 30);
    m_SubStep = 0;
    return true;
}

bool cSubScr::moveLoad() {
    if (bitCkTop(Sys.m_Flag58c, 84) || bitCkTop(Sys.m_Flag58c, 96) || flagTest(Sys.m_Flag58c[3], 6)) {
        return true;
    }
    switch (m_SubStep) {
    case 0:
        SaveLoad->openLoad();
        m_SubStep++;
    case 1:
        if (bitCkTop(Sys.m_Flag5e4, 33)) {
            return false;
        }
        break;
    }
    bitOffTop(&Sys.m_Flag584, 30);
    m_SubStep = 0;
    return true;
}

static u32 MovieId;
static int MovieWait;

INCLUDE_ASM(moveMovie__7cSubScr);

cSubScrBase *cSubScr::getScreen() {
    return search(m_Id);
}

void cSubScr::finish() {
    forceClose();
}

cSubScr::cSubScr() {
}

static cSubScr SubScrWork;
cSubScr *SubScr = &SubScrWork;
