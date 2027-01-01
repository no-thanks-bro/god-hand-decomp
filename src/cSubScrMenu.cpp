#include <new>
#include "cSubScrMenu.h"
#include "cCoreSave.h"
#include "cFont.h"
#include "memory.h"
#include "cHeatSys.h"
#include "cIDManager.h"
#include "cPlBase.h"
#include "cSnd.h"
#include "cWorldTime.h"
#include "gp.h"
#include "libvu0.h"
#include "mtx.h"
#include "packet.h"
#include "pad.h"
#include "range.h"
#include "cSkillListManager.h"
#include "string.h"
#include "Sys.h"

/* a photo that the player gets in a stage; the later ones only if he is not slow */
struct PHOTO_DATA {
    char path[0x20]; /* 0x00 */
    u16 stage;       /* 0x20 */
    u16 minute;      /* 0x22 so long he has to be in the stage, if it is not cleared */
};

/* the lines of the menu in the picture */
static s16 CursorY[cSubScrMenu::ITEM_NUM] = {46, 96, 153, 201, 254};

static const PHOTO_DATA PhotoTable[cSubScrMenu::PHOTO_NUM] = {
    {"id/photo/orivia_tex001.tm2", 1, 0},
    {"id/photo/orivia_tex002.tm2", 1, 15},
    {"id/photo/orivia_tex003.tm2", 1, 30},
    {"id/photo/orivia_tex004.tm2", 1, 45},
    {"id/photo/orivia_tex005.tm2", 2, 0},
    {"id/photo/orivia_tex006.tm2", 2, 15},
    {"id/photo/orivia_tex007.tm2", 2, 30},
    {"id/photo/orivia_tex008.tm2", 2, 45},
    {"id/photo/orivia_tex009.tm2", 3, 0},
    {"id/photo/orivia_tex010.tm2", 3, 15},
    {"id/photo/orivia_tex011.tm2", 3, 30},
    {"id/photo/orivia_tex012.tm2", 3, 45},
    {"id/photo/orivia_tex013.tm2", 4, 0},
    {"id/photo/orivia_tex014.tm2", 4, 15},
    {"id/photo/orivia_tex015.tm2", 4, 30},
    {"id/photo/orivia_tex016.tm2", 4, 45},
    {"id/photo/orivia_tex017.tm2", 5, 0},
    {"id/photo/orivia_tex018.tm2", 5, 15},
    {"id/photo/orivia_tex019.tm2", 5, 30},
    {"id/photo/orivia_tex020.tm2", 5, 45},
    {"id/photo/orivia_tex021.tm2", 6, 0},
    {"id/photo/orivia_tex022.tm2", 6, 15},
    {"id/photo/orivia_tex023.tm2", 6, 30},
    {"id/photo/orivia_tex024.tm2", 6, 45}
};

void cSubScrMenu::init() {
    cSubScrBase::init();
    m_pPhoto = 0;
    m_Cursor = 0;
    m_Cursor2 = 0;
    m_Cursor3 = 0;
    m_Unknown5D = 0;
}

void cSubScrMenu::open() {
    int i;
    cSubScrBase::open();
    m_GodItemId.initialize(ID_DATA_COMMON, ID_NO_PL_BAR_GOD);
    m_GodItemId.restartAnim();
    if (load("idsubscrmenu")) {
        IDSys->pManager->setIDData((eIdData)ID_DATA_NO, (u32 *)m_pData);
        m_IdBase.initialize((eIdData)ID_DATA_NO, ID_NO_NONE);
        m_PlId.initialize((eIdData)ID_DATA_NO, (eIdNo)1);
        m_LevelId.initialize((eIdData)ID_DATA_NO, (eIdNo)2);
        m_IdBase.setPackedMessData((eIdData)ID_DATA_NO, (eIdNo)3);
        m_IdBase.restartAnim();
        m_PlId.startAnim();
        m_LevelId.startAnim();
        m_NextId = SUB_SCR_MENU;
    }
    for (i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_IdBase.getIDWork(i);
    }
    for (i = 0; i < PL_WORK_NUM; i++) {
        m_PlId.resetWork(i);
        m_pPlWork[i] = m_PlId.getIDWork(i);
    }
    for (i = 0; i < GOD_ITEM_WORK_NUM; i++) {
        m_GodItemId.resetWork(i);
        m_pGodItemWork[i] = m_GodItemId.getIDWork(i);
    }
    for (i = 0; i < LEVEL_WORK_NUM; i++) {
        m_LevelId.resetWork(i);
        m_pLevelWork[i] = m_LevelId.getIDWork(i);
    }
    m_pPlWork[PL_WORK_LEVEL]->hide();
    m_pPlWork[PL_WORK_LEVEL + 1]->hide();
    m_pPlWork[PL_WORK_LEVEL + 2]->hide();
    m_pPlWork[PL_WORK_LEVEL + 3]->hide();
    u16 level = CoreSave.getGameLevel();
    if (level == 4) {
        level = 3;
    } else if (level == 5) {
        level = 4;
    }
    level--;
    cPlBase *pPl = Getplayer();
    m_pPlWork[PL_WORK_LEVEL + level]->show();
    m_pPlWork[PL_WORK_VITAL]->m_ScaleX = (f32)pPl->m_Hp / (f32)pPl->m_HpMax;
    m_pPlWork[PL_WORK_HEAT]->m_ScaleX = g_HeatSys.GetHeatGageRate();
    if (g_HeatSys.m_HeatMode) {
        m_pPlWork[PL_WORK_HEAT_FULL]->show();
        m_pPlWork[PL_WORK_HEAT_FULL]->m_ScaleX = m_pPlWork[PL_WORK_HEAT]->m_ScaleX;
    } else if (m_pPlWork[PL_WORK_HEAT]->m_ScaleX > 0.9999f) {
        m_pPlWork[PL_WORK_HEAT_FULL]->show();
    } else if (g_HeatSys.m_HeatGage >= 240.0f) {
        m_pPlWork[PL_WORK_HEAT]->m_Color.rgba = 0x80808080;
    } else if (g_HeatSys.m_HeatGage >= 120.0f) {
        m_pPlWork[PL_WORK_HEAT]->m_Color.rgba = 0x804E6060;
    } else {
        m_pPlWork[PL_WORK_HEAT]->m_Color.rgba = 0x80744042;
    }
    m_pLevelWork[LEVEL_WORK_VITAL_80]->hide();
    m_pLevelWork[LEVEL_WORK_VITAL_50]->hide();
    m_pLevelWork[LEVEL_WORK_VITAL_25]->hide();
    if (level == 3) {
        m_pLevelWork[LEVEL_WORK_MAX]->show();
        m_pLevelWork[LEVEL_WORK_NO]->hide();
        if (m_pPlWork[PL_WORK_VITAL]->m_ScaleX < 0.8f) {
            m_pLevelWork[LEVEL_WORK_VITAL_80]->show();
        }
        if (m_pPlWork[PL_WORK_VITAL]->m_ScaleX < 0.5f) {
            m_pLevelWork[LEVEL_WORK_VITAL_50]->show();
        }
        if (m_pPlWork[PL_WORK_VITAL]->m_ScaleX < 0.25f) {
            m_pLevelWork[LEVEL_WORK_VITAL_25]->show();
        }
    } else {
        m_pLevelWork[LEVEL_WORK_NO]->m_Number = level + 1;
        m_pLevelWork[LEVEL_WORK_NO]->show();
        m_pLevelWork[LEVEL_WORK_MAX]->hide();
    }
    int godItemNum = CoreSave.getGodItemNum();
    for (i = 0; i < GOD_ITEM_NUM; i++) {
        if (i < godItemNum) {
            m_pGodItemWork[i]->show();
        } else {
            m_pGodItemWork[i]->hide();
        }
        if (i < CoreSave.getReelItem()) {
            m_pGodItemWork[GOD_ITEM_WORK_PLACE + i]->show();
        } else {
            m_pGodItemWork[GOD_ITEM_WORK_PLACE + i]->hide();
        }
    }
    m_pPlWork[PL_WORK_FRAME]->m_Y -= 60.0f;
    m_pGodItemWork[GOD_ITEM_WORK_FRAME]->m_Y -= 60.0f;
    m_pLevelWork[LEVEL_WORK_FRAME]->m_Y -= 60.0f;
    m_pPlWork[PL_WORK_VITAL_FRAME]->m_ScaleX = (CoreSave.getVitalMax() - 100.0f) / 260.0f * 2.6f + 1.0f;
    m_pPlWork[PL_WORK_HEAT_FRAME]->m_ScaleX = (g_HeatSys.m_HeatGageMax - 120.0f) / 150.0f * 1.25f + 1.0f;
    m_pPhoto = 0;
    loadPhoto(PhotoTable[0].path);
    m_PhotoFlag = 0;
    m_PhotoNo = 0;
    m_PhotoShown = 0;
    m_pWork[WORK_PHOTO_NAME]->m_MessageNo = TEXT_PHOTO;
    m_pWork[WORK_PHOTO_NO]->m_Number = 0;
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_FILTER);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_COCKPIT);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EM);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL01);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_OM);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EFFECT);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_SCROLL);
    g_SkillList.SetData();
}

void cSubScrMenu::close() {
    cSubScrBase::close();
    m_LevelId.release();
    m_PlId.release();
    m_IdBase.release();
    m_GodItemId.release();
    IDSys->pManager->releaseIDData((eIdData)ID_DATA_NO);
    release();
}

void cSubScrMenu::move() {
    m_pWork[WORK_CURSOR]->m_Y = CursorY[m_Cursor];
    for (u16 i = 0; i < ITEM_NUM; i++) {
        m_pWork[i]->hide();
    }
    m_pWork[m_Cursor]->show();
    m_pWork[WORK_GOLD]->m_Number = CoreSave.getGold();
    m_pWork[WORK_HELP]->m_MessageNo = m_Cursor + TEXT_HELP;
    m_pWork[WORK_HELP + 1]->m_MessageNo = m_Cursor + TEXT_HELP;
    WorldTime.getGlobalHMS((u32 *)&m_pWork[WORK_HOUR]->m_Number, (u32 *)&m_pWork[WORK_MINUTE]->m_Number, (u32 *)&m_pWork[WORK_SECOND]->m_Number);
    if (m_pWork[WORK_HOUR]->m_Number > 100) {
        m_pWork[WORK_HOUR]->m_Number = 99;
        m_pWork[WORK_MINUTE]->m_Number = 59;
        m_pWork[WORK_SECOND]->m_Number = 59;
    }
    u32 num = 0;
    for (u32 i = 0; i < COMMAND_NO_NUM; i++) {
        if (CoreSave.ckGodReel((eCommandNo)i)) {
            num++;
        }
    }
    m_pWork[WORK_COMMAND_NUM]->m_Number = num - 2;
    m_pWork[WORK_COMMAND_MAX]->m_Number = COMMAND_NO_NUM - 2;
    m_pWork[WORK_KILL_NUM]->m_Number = CoreSave.getKillEmNum(1);
    m_pWork[WORK_KILL_NUM + 1]->m_Number = CoreSave.getKillEmNum(2);
    m_pWork[WORK_KILL_NUM + 2]->m_Number = CoreSave.getKillEmNum(3);
    m_pWork[WORK_KILL_NUM + 3]->m_Number = CoreSave.getKillEmNum(5);
    num = CoreSave.getKillEmNum(1) + CoreSave.getKillEmNum(2) + CoreSave.getKillEmNum(3) + CoreSave.getKillEmNum(5);
    int num1 = CoreSave.getKillEmNum(1);
    int num2 = CoreSave.getKillEmNum(2);
    int num3 = CoreSave.getKillEmNum(3);
    int numLast = CoreSave.getKillEmNum(5);
    u32 rate = (u32)((num1 + num2 * 2.0f + num3 * 3.0f + numLast * 5.0f) / num * 10.0f);
    m_pWork[WORK_KILL_RATE]->m_Number = rate;
    m_pWork[WORK_SKILL_NUM]->m_Number = g_SkillList.m_Num;
    m_pWork[WORK_SKILL_MAX]->m_Number = PL_SKILL_NUM;
    u32 hour;
    u32 minute;
    u32 second;
    m_PhotoNum = 0;
    WorldTime.getStageHMS(&hour, &minute, &second);
    m_pWork[WORK_PHOTO_GROUP]->show();
    m_pWork[WORK_PHOTO_NEW]->hide();
    for (u32 i = 0; i < PHOTO_NUM; i++) {
        if (CoreSave.ckClearStage(PhotoTable[i].stage - 1) || PhotoTable[i].stage == 1) {
            if (CoreSave.ckClearStage(PhotoTable[i].stage)) {
                m_PhotoNum++;
                if (!CoreSave.ckMenuFlag(i)) {
                    m_pWork[WORK_PHOTO_NEW]->show();
                }
            } else if (minute >= PhotoTable[i].minute || hour) {
                m_PhotoNum++;
                if (!CoreSave.ckMenuFlag(i)) {
                    m_pWork[WORK_PHOTO_NEW]->show();
                }
            }
        }
    }
    if (m_PhotoNum == 0) {
        m_pWork[WORK_PHOTO_GROUP]->hide();
    }
    if (m_PhotoNo == 0 || m_PhotoShown == 0) {
        m_pWork[WORK_PHOTO]->hide();
    } else {
        m_pWork[WORK_PHOTO]->show();
    }
    if (m_PhotoNo != m_PhotoShown || m_Cursor2) {
        switch (m_Cursor2) {
        case STEP_START:
            m_PhotoFlag |= PHOTO_CHANGE;
            m_pWork[WORK_PHOTO_FADE]->m_Color.c.a = 0;
            m_Cursor2++;
        case STEP_FADE_OUT:
            m_pWork[WORK_PHOTO_FADE]->m_Color.c.a += 0x30;
            m_pWork[WORK_PHOTO_FADE]->show();
            if (m_PhotoNo == 0) {
                m_pWork[WORK_PHOTO]->show();
            }
            if (m_pWork[WORK_PHOTO_FADE]->m_Color.c.a > 0x80) {
                m_pWork[WORK_PHOTO_FADE]->m_Color.c.a = 0x80;
                m_Cursor2++;
            }
            m_pWork[WORK_PHOTO_FADE2]->m_Color.c.a =
                m_pWork[WORK_PHOTO_FADE]->m_Color.c.a / 128.0f * 64.0f + m_pWork[WORK_PHOTO_FADE2]->m_pParam->m_Color.c.a;
            break;
        case STEP_WAIT:
            m_pWork[WORK_PHOTO]->hide();
            if (m_PhotoNo == 0) {
                m_pWork[WORK_PHOTO]->show();
            }
            if (m_PhotoWait == 0) {
                m_Cursor2++;
            }
            break;
        case STEP_LOAD:
            m_PhotoFlag |= PHOTO_LOAD;
            m_IdBase.restartWorkAnim(m_pWork[WORK_PHOTO_GROUP], 0);
            if (m_PhotoNo) {
                if (m_PhotoShown == 0) {
                    m_pWork[WORK_PHOTO]->show();
                }
                loadPhoto(PhotoTable[m_PhotoNo - 1].path);
                m_pWork[WORK_PHOTO]->m_pTex = m_pPhoto;
            }
            m_Cursor2++;
        case STEP_FADE_IN:
            m_pWork[WORK_PHOTO_FADE]->show();
            if (m_PhotoShown == 0) {
                m_pWork[WORK_PHOTO]->show();
            }
            if (m_pWork[WORK_PHOTO_FADE]->m_Color.c.a - 0x20 < 0) {
                m_pWork[WORK_PHOTO_FADE]->m_Color.c.a = 0;
                m_Cursor2++;
            } else {
                m_pWork[WORK_PHOTO_FADE]->m_Color.c.a -= 0x20;
            }
            m_pWork[WORK_PHOTO_FADE2]->m_Color.c.a =
                m_pWork[WORK_PHOTO_FADE]->m_Color.c.a / 128.0f * 64.0f + m_pWork[WORK_PHOTO_FADE2]->m_pParam->m_Color.c.a;
            break;
        case STEP_END:
            if (m_PhotoShown == 0) {
                m_pWork[WORK_PHOTO]->show();
            }
            m_pWork[WORK_PHOTO_FADE]->hide();
            CoreSave.setMenuFlag(m_PhotoNo);
            m_pWork[WORK_PHOTO_FADE]->m_Color.c.a = 0;
            m_Cursor2 = STEP_START;
            m_PhotoShown = m_PhotoNo;
            m_PhotoFlag &= ~(PHOTO_CHANGE | PHOTO_LOAD);
            break;
        }
        if (m_PhotoNo == m_PhotoShown && m_PhotoNo == 0) {
            m_pWork[WORK_PHOTO]->hide();
        }
    }
    m_PhotoWait--;
    if (m_PhotoWait < 0) {
        m_PhotoWait = 0;
    }
    m_pWork[WORK_PHOTO_NO]->m_Number = m_PhotoNo;
    m_pWork[WORK_PHOTO_NAME]->m_MessageNo = m_PhotoNo + TEXT_PHOTO;
    m_pWork[WORK_PHOTO_DIAL]->m_Rot = m_PhotoNo / (m_PhotoNum + 1.0f) * 6.287f;
    moveParts();
    m_IdBase.move();
}

void cSubScrMenu::trans() {
    transParts();
    m_IdBase.trans();
}

void cSubScrMenu::control() {
    if (Sys.m_Key.m_Onon & KEY_MENU_UP) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
        m_Cursor--;
        if (m_Cursor < 0) {
            m_Cursor = ITEM_NUM - 1;
        }
    }
    if (Sys.m_Key.m_Onon & KEY_MENU_DOWN) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
        m_Cursor++;
        if (m_Cursor >= ITEM_NUM) {
            m_Cursor = 0;
        }
    }
    if ((Sys.m_Key.m_Onon & KEY_MENU_NEXT) && !(m_PhotoFlag & PHOTO_LOAD)) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_PHOTO, -1, -1, 0, 0);
        m_PhotoFlag &= ~PHOTO_LOAD;
        m_PhotoNo++;
        m_PhotoWait = PHOTO_WAIT;
    } else if ((Sys.m_Key.m_Onon & KEY_MENU_PREV) && !(m_PhotoFlag & PHOTO_LOAD)) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_PHOTO, -1, -1, 0, 0);
        m_PhotoFlag &= ~PHOTO_LOAD;
        m_PhotoNo--;
        m_PhotoWait = PHOTO_WAIT;
    }
    m_PhotoNo = LOOP_NO(m_PhotoNo, 0, m_PhotoNum);
    if ((Sys.m_Key.m_Push & KEY_MENU_DECIDE) && !(m_PhotoFlag & PHOTO_CHANGE)) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        switch (m_Cursor) {
        case ITEM_WAZA:
            m_NextId = SUB_SCR_WAZA;
            break;
        case ITEM_GOD_REEL:
            m_NextId = SUB_SCR_GOD_REEL;
            break;
        case ITEM_MAP:
            m_NextId = SUB_SCR_MAP;
            break;
        case ITEM_OPTION:
            m_NextId = SUB_SCR_OPTION;
            break;
        default:
            m_NextId = SUB_SCR_NONE;
            break;
        }
    }
    if (Sys.m_Key.m_Push & (KEY_MENU_CANCEL | KEY_MENU_START)) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
        m_NextId = SUB_SCR_NONE;
    }
}

void cSubScrMenu::moveParts() {
    m_PlId.move();
    m_GodItemId.move();
    m_LevelId.move();
}

/* the bars, and the ring that fills until the next level */
void cSubScrMenu::transParts() {
    m_LevelId.trans();
    f32 angle = 0.115f;
    GP_INFO info;
    info.m_Uv[0] = 0.87043f;
    info.m_Uv[1] = 0.0f;
    info.m_Uv[2] = 0.999999f;
    info.m_Uv[3] = 0.06145f;
    info.m_Flag = GP_INFO::UV_RECT;
    u32 *pTex = IDManager->getCommonTexAddr(ID_TEX_GAME_LEVEL);
    cVec center(46.0f, 334.0f, 0.0f);
    cVec arm(4.5f, 35.0f, 0.0f);
    cMatrix mtx;
    cVec pos[LEVEL_POINT_NUM];
    f32 s[LEVEL_POINT_NUM];
    f32 t[LEVEL_POINT_NUM];
    pos[0] = center;
    s[0] = 0.0f;
    t[0] = 1.0f;
    pos[1] = center + arm;
    s[1] = 0.0f;
    t[1] = 0.0f;
    m_LevelRate = CoreSave.getGameLevelRate();
    angle *= m_LevelRate;
    memset(&mtx, 0, sizeof(mtx));
    mtx.m[0][0] = 1.0f;
    mtx.m[1][1] = 1.0f;
    mtx.m[2][2] = 1.0f;
    mtx.m[3][3] = 1.0f;
    cVec rot(0.0f, 0.0f, angle);
    sceVu0RotMatrix(mtx, mtx, rot);
    for (int i = 2; i < LEVEL_POINT_NUM; i++) {
        arm *= mtx;
        pos[i].x = arm.x * 0.9f + center.x;
        pos[i].y = arm.y + center.y;
        s[i] = m_LevelRate * ((i - 1.0f) / 31.0f);
        t[i] = 0.0f;
    }
    GP_FAN_WORK *p = Gp_draw_fan((const f32 (*)[4])pos, s, t, LEVEL_POINT_NUM, 0x80808080, 1, pTex, STENCIL_COCKPIT_ADDR, cFont::CLUT_ADDR, &info,
                                 OT_TYPE_6, 5);
    if (p) {
        p->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 1, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    }
    m_PlId.trans();
    m_GodItemId.trans();
}

void cSubScrMenu::loadPhoto(const char *name) {
    if (m_pPhoto) {
        cHeap::owner(m_pPhoto)->free(m_pPhoto);
    }
    m_PhotoDvdId = Dvd.ReadAlloc(name, (void **)&m_pPhoto, SubScrHeap, DVD_ID_NONE, 0, 0, 0);
    Dvd.CheckWait(m_PhotoDvdId);
}
