#include <new>
#include "include_asm.h"
#include "cSubScrMenu.h"
#include "cCoreSave.h"
#include "cFont.h"
#include "memory.h"
#include "cHeatSys.h"
#include "cIDManager.h"
#include "cPlBase.h"
#include "cSnd.h"
#include "cWorldTime.h"
#include "display.h"
#include "gp.h"
#include "libvu0.h"
#include "mtx.h"
#include "packet.h"
#include "pad.h"
#include "range.h"
#include "skillList.h"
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
    {"id/photo/orivia_tex024.tm2", 6, 45},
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
    m_GodItemId.initialize(ID_DATA_COMMON, (eIdNo)12);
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
    m_pWork[WORK_PHOTO_NAME]->m_MessageNo = 0x2005;
    m_pWork[WORK_PHOTO_NO]->m_Number = 0;
    bitOnTop(&Sys.m_StopFlag2, 5);
    bitOnTop(&Sys.m_StopFlag2, 6);
    bitOnTop(&Sys.m_StopFlag2, 1);
    bitOnTop(&Sys.m_StopFlag2, 0);
    bitOnTop(&Sys.m_StopFlag2, 10);
    bitOnTop(&Sys.m_StopFlag2, 2);
    bitOnTop(&Sys.m_StopFlag2, 3);
    bitOnTop(&Sys.m_StopFlag2, 4);
    func_002C8EF8(&D_005FEC58);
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

INCLUDE_ASM(move__11cSubScrMenu);

void cSubScrMenu::trans() {
    transParts();
    m_IdBase.trans();
}

void cSubScrMenu::control() {
    if (Sys.m_Key.m_Onon & KEY_MENU_UP) {
        Snd.SeCall(SE_BLK_0, SE_NO_CURSOR, -1, -1, 0, 0);
        m_Cursor--;
        if (m_Cursor < 0) {
            m_Cursor = ITEM_NUM - 1;
        }
    }
    if (Sys.m_Key.m_Onon & KEY_MENU_DOWN) {
        Snd.SeCall(SE_BLK_0, SE_NO_CURSOR, -1, -1, 0, 0);
        m_Cursor++;
        if (m_Cursor >= ITEM_NUM) {
            m_Cursor = 0;
        }
    }
    if ((Sys.m_Key.m_Onon & KEY_MENU_NEXT) && !(m_PhotoFlag & PHOTO_LOAD)) {
        Snd.SeCall(SE_BLK_0, SE_NO_PHOTO, -1, -1, 0, 0);
        m_PhotoFlag &= ~PHOTO_LOAD;
        m_PhotoNo++;
        m_PhotoWait = PHOTO_WAIT;
    } else if ((Sys.m_Key.m_Onon & KEY_MENU_PREV) && !(m_PhotoFlag & PHOTO_LOAD)) {
        Snd.SeCall(SE_BLK_0, SE_NO_PHOTO, -1, -1, 0, 0);
        m_PhotoFlag &= ~PHOTO_LOAD;
        m_PhotoNo--;
        m_PhotoWait = PHOTO_WAIT;
    }
    m_PhotoNo = LOOP_NO(m_PhotoNo, 0, m_PhotoNum);
    if ((Sys.m_Key.m_Push & KEY_MENU_DECIDE) && !(m_PhotoFlag & PHOTO_CHANGE)) {
        Snd.SeCall(SE_BLK_0, SE_NO_DECIDE, -1, -1, 0, 0);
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
        Snd.SeCall(SE_BLK_0, SE_NO_CANCEL, -1, -1, 0, 0);
        m_NextId = SUB_SCR_NONE;
    }
}

void cSubScrMenu::moveParts() {
    m_PlId.move();
    m_GodItemId.move();
    m_LevelId.move();
}

INCLUDE_ASM(transParts__11cSubScrMenu);

void cSubScrMenu::loadPhoto(const char *name) {
    if (m_pPhoto) {
        cHeap::owner(m_pPhoto)->free(m_pPhoto);
    }
    m_PhotoDvdId = Dvd.ReadAlloc(name, (void **)&m_pPhoto, SubScrHeap, DVD_ID_NONE, 0, 0, 0);
    Dvd.CheckWait(m_PhotoDvdId);
}
