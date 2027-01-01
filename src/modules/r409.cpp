#include <new>
#include <stl_algobase.h>
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cHeatSys.h"
#include "cObjBaseArray.h"
#include "cOmBase.h"
#include "cOmSub.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "objId.h"
#include "rnd.h"
#include "string.h"
#include "types.h"
#include "vec.h"

/* Two fights, each behind a fence that closes: cages with enemies come down. In the second one something shoots at all who stand in the open. */
class cR409 {
public:
    enum {
        FENCE_NUM = 2,
        BOMB_NUM = 6
    };

    /* the ones that are static are tasks */
    static void rewriteContinuePoint();
    static int getEmNum();
    cEm00 *getDevilEm(); /* the enemy who is a devil in the end, 0: there is none */
    static void checkDevilEvent(cEmWrap *pEm);
    static void closeFence(int no);
    static void openFence_sub(int no);
    static void openFence(int no);
    void initFence();
    static void checkFence0();
    static void checkFence1();
    void setBombWork(const cVec &pos, const cVec &vec);
    void createBombWork();
    void releaseBombWork();
    void setBomb(cGameObj *pObj, f32 radius);
    void checkBomb_main(cGameObj *pObj);
    void checkBomb();

    cObj *m_pFence[FENCE_NUM];      /* 0x000 */
    cObj *m_pCage[FENCE_NUM];       /* 0x008 */
    cDamageGive *m_pBomb[BOMB_NUM]; /* 0x010 */
    u32 m_BombNum;                  /* 0x028 those of this frame */
    cOmSub m_CageMove0;             /* 0x030 */
    cOmSub m_CageMove1;             /* 0x190 */
};

/* the flags of the room */
enum {
    ROOM_FLAG_FENCE0 = 0x80000000, /* the fight has begun */
    ROOM_FLAG_FENCE1 = 0x40000000,
    ROOM_FLAG_CONTINUE = 0x20000000,
    ROOM_FLAG_DEVIL = 0x10000000
};

/* units of g_SceAt */
enum {
    AT_FENCE0 = 3,
    AT_FENCE1 = 4,
    AT_CAGE1 = 5, /* where the enemies go from the cage */
    AT_CAGE0 = 6,
    AT_CONTINUE = 7
};

static cR409 *pRoom;
inline cR409 *&Room() { return pRoom; }

void R409Init() {
    pRoom = new cR409;
    pRoom->initFence();
    g_CollScr.SetCollEnable("cagew0b", false);
    g_CollScr.SetCollEnable("cagew1b", false);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CONTINUE)) {
        g_SceAt.AtDataSet_exec(AT_CONTINUE, -1, (void *)cR409::rewriteContinuePoint, 0, AREA_TRG_NONE);
    }
}

void R409Move() {
}

void cR409::rewriteContinuePoint() {
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CONTINUE;
    cVec pos(-9.15f, -17.0f, -12.55f);
    cVec ang(0.0f, -1.61f, 0.0f);
    SaveManager()->setCheckPoint(false, &pos, &ang);
    g_SceAt.SetDisable(AT_CONTINUE);
    Sce()->exit();
}

inline bool isDevil(int id) {
    bool isOver = id >= OBJ_ID_DEVIL;
    return isOver && id < OBJ_ID_OM;
}

/* the enemies that live */
int cR409::getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isDevil(pEm->m_Id) && pEm->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}

cEm00 *cR409::getDevilEm() {
    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isDevil(pEm->m_Id) && pEm->checkDeadFlag() != true && pEm->m_HpBarType == 1) {
            return (cEm00 *)pEm;
        }
    }
    return 0;
}

void cR409::checkDevilEvent(cEmWrap *pEm) {
    cEm00 *em;

    while (1) {
        em = Room()->getDevilEm();
        if (em && em->CkDevilEvent() == true) {
            break;
        }
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_DEVIL;
    Sce()->startSoftEvent(SOFT_EVENT_0);
    pEm->setSuspend(false);
    em = Room()->getDevilEm();
    if (em) {
        em->setSuspend(false);
    }
    while ((em = Room()->getDevilEm()) && em->CkDevilEvent()) {
        Sce()->sleep(1);
    }
    Sce()->endSoftEvent();
    Sce()->exit();
}

void cR409::closeFence(int no) {
    cObj *pFence;

    if (no == 0) {
        pFence = Room()->m_pFence[0];
        g_CollScr.SetCollEnable("cagew0b", true);
    } else {
        pFence = Room()->m_pFence[1];
        g_CollScr.SetCollEnable("cagew1b", true);
    }
    cOmSub move;
    move.initMove3_y(pFence, -1, ZeroVec, -0.02f, -4.0f, 0.2f);
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_CLOSE, -1, -1, 0, 0);
    while (move.move() == 1) {
        Sce()->sleep(1);
    }
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_CLOSE_END, -1, -1, 0, 0);
    Sce()->exit();
}

void cR409::openFence_sub(int no) {
    Sce()->sleep(35);
    if (no == 0) {
        g_CollScr.SetCollEnable("cagew0b", false);
    } else {
        g_CollScr.SetCollEnable("cagew1b", false);
    }
    Sce()->exit();
}

void cR409::openFence(int no) {
    cObj *pFence;

    Sce()->taskExec((void *)openFence_sub, (void *)no, -1);
    if (no == 0) {
        pFence = Room()->m_pFence[0];
    } else {
        pFence = Room()->m_pFence[1];
    }
    cOmSub move;
    move.initMove1_pos(pFence, -1, 90, cVec(0.0f, 4.0f, 0.0f), 0.2f, 0.2f);
    move.setVibration(8, 8, 2.0f, 0.5f, 2.0f);
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_OPEN, -1, -1, 0, 0);
    while (move.move() == 1) {
        Sce()->sleep(1);
    }
    Sce()->exit();
}

void cR409::initFence() {
    m_pFence[0] = scrArray.SearchScroll("zcage0");
    m_pFence[1] = scrArray.SearchScroll("zcage1");
    m_pCage[0] = objbaseArray.SearchOM("standst0");
    m_pCage[1] = objbaseArray.SearchOM("standst1");
    if (m_pFence[0] && m_pFence[1] && m_pCage[0] && m_pCage[1]) {
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_FENCE0)) {
            Sce()->taskExec(checkFence0, -1);
        }
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_FENCE1)) {
            Sce()->taskExec(checkFence1, -1);
        }
        cVec move(0.0f, 5.0f, 0.0f);
        m_CageMove0.initMove1_pos(Room()->m_pCage[0], -1, 90, move, 0.2f, 0.2f);
        m_CageMove0.setVibration(8, 8, 2.0f, 0.0f, 2.0f);
        m_CageMove0.setReverse(true);
        m_CageMove1.initMove1_pos(Room()->m_pCage[1], -1, 90, move, 0.2f, 0.2f);
        m_CageMove1.setVibration(8, 8, 2.0f, 0.0f, 2.0f);
        m_CageMove1.setReverse(true);
    }
}

void cR409::checkFence0() {
    while (g_SceAt.isHit(AT_FENCE0, SCE_HIT_IN) != true) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_FENCE0;
    Sce()->taskExec((void *)closeFence, 0, -1);
    Sce()->sleep(40);
    while (Sce()->isEventStartOk() != true) {
        Sce()->sleep(1);
    }
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap em2(2);
    cEmWrap em3(3);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A00");
    g_EmSet.setEm(em0.m_No);
    g_EmSet.setEm(em1.m_No);
    g_EmSet.setEm(em2.m_No);
    g_EmSet.setEm(em3.m_No);
    /* one of them will be a devil */
    f32 rate = fRand0_1();
    if (rate <= 0.25f) {
        if (g_EmManage.GetEm(em0.m_No)) {
            g_EmManage.GetEm(em0.m_No)->setDevilFlag();
            g_EmManage.GetEm(em0.m_No)->setDevilEventFlag();
            Sce()->taskExec((void *)checkDevilEvent, &em0, -1);
        }
    } else if (rate <= 0.5f) {
        if (g_EmManage.GetEm(em1.m_No)) {
            g_EmManage.GetEm(em1.m_No)->setDevilFlag();
            g_EmManage.GetEm(em1.m_No)->setDevilEventFlag();
            Sce()->taskExec((void *)checkDevilEvent, &em1, -1);
        }
    } else if (rate <= 0.75f) {
        if (g_EmManage.GetEm(em2.m_No)) {
            g_EmManage.GetEm(em2.m_No)->setDevilFlag();
            g_EmManage.GetEm(em2.m_No)->setDevilEventFlag();
            Sce()->taskExec((void *)checkDevilEvent, &em2, -1);
        }
    } else {
        if (g_EmManage.GetEm(em3.m_No)) {
            g_EmManage.GetEm(em3.m_No)->setDevilFlag();
            g_EmManage.GetEm(em3.m_No)->setDevilEventFlag();
            Sce()->taskExec((void *)checkDevilEvent, &em3, -1);
        }
    }
    {
        cVec pos0(em0.getPos());
        cVec pos1(em1.getPos());
        cVec pos2(em2.getPos());
        cVec pos3(em3.getPos());
        pos0.y += 5.0f;
        pos1.y += 5.0f;
        pos2.y += 5.0f;
        pos3.y += 5.0f;
        em0.setPos(pos0);
        em1.setPos(pos1);
        em2.setPos(pos2);
        em3.setPos(pos3);
    }
    Room()->m_CageMove0.addChild(g_EmManage.GetEm(em0.m_No));
    Room()->m_CageMove0.addChild(g_EmManage.GetEm(em1.m_No));
    Room()->m_CageMove0.addChild(g_EmManage.GetEm(em2.m_No));
    Room()->m_CageMove0.addChild(g_EmManage.GetEm(em3.m_No));
    Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
    while (Room()->m_CageMove0.move() == 1) {
        Sce()->sleep(1);
    }
    Room()->m_CageMove0.removeChild(g_EmManage.GetEm(em0.m_No));
    Room()->m_CageMove0.removeChild(g_EmManage.GetEm(em1.m_No));
    Room()->m_CageMove0.removeChild(g_EmManage.GetEm(em2.m_No));
    Room()->m_CageMove0.removeChild(g_EmManage.GetEm(em3.m_No));
    {
        cVec center;
        g_SceAt.getCenterPos(AT_CAGE0, center);
        em0.setGoto(center, EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
        em1.setGoto(center, EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
        em2.setGoto(center, EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
        em3.setGoto(center, EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
        em0.setMutekiTimer(75.0f);
        em1.setMutekiTimer(75.0f);
        em2.setMutekiTimer(75.0f);
        em3.setMutekiTimer(75.0f);
    }
    Sce()->sleep(60);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    em0.setGoto(*Getplayer()->getPos(), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
    em1.setGoto(*Getplayer()->getPos(), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
    em2.setGoto(*Getplayer()->getPos(), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
    em3.setGoto(*Getplayer()->getPos(), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
    while (getEmNum() != 0 || Sce()->isEventStartOk() != true) {
        Sce()->sleep(1);
    }
    Sce()->sleep(10);
    while (getEmNum() != 0 || Sce()->isEventStartOk() != true) {
        Sce()->sleep(1);
    }
    em0.m_No = 4;
    em1.m_No = 5;
    em2.m_No = 6;
    em3.m_No = 12;
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A00");
    switch (CoreSave.getGameLevel()) {
    case GAME_LEVEL_1:
    case GAME_LEVEL_2:
        break;
    case GAME_LEVEL_MAX:
        g_EmSet.setEm(em3.m_No);
    case GAME_LEVEL_3:
    case GAME_LEVEL_4:
        g_EmSet.setEm(em2.m_No);
        break;
    }
    g_EmSet.setEm(em0.m_No);
    g_EmSet.setEm(em1.m_No);
    if (g_EmManage.GetEm(em0.m_No)) {
        Room()->m_CageMove0.addChild(g_EmManage.GetEm(em0.m_No));
    }
    if (g_EmManage.GetEm(em1.m_No)) {
        Room()->m_CageMove0.addChild(g_EmManage.GetEm(em1.m_No));
    }
    if (g_EmManage.GetEm(em2.m_No)) {
        Room()->m_CageMove0.addChild(g_EmManage.GetEm(em2.m_No));
    }
    if (g_EmManage.GetEm(em3.m_No)) {
        Room()->m_CageMove0.addChild(g_EmManage.GetEm(em3.m_No));
    }
    Room()->m_CageMove0.setReverse(false);
    em0.setSuspend(true);
    em1.setSuspend(true);
    em2.setSuspend(true);
    em3.setSuspend(true);
    Snd.SeCall(SE_BLK_ROOM, 51, -1, -1, 0, 0);
    while (Room()->m_CageMove0.move() == 1) {
        Sce()->sleep(1);
    }
    Sce()->sleep(10);
    em0.setSuspend(false);
    em1.setSuspend(false);
    em2.setSuspend(false);
    em3.setSuspend(false);
    Room()->m_CageMove0.setReverse(true);
    Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
    while (Room()->m_CageMove0.move() == 1) {
        Sce()->sleep(1);
    }
    if (g_EmManage.GetEm(em0.m_No)) {
        Room()->m_CageMove0.removeChild(g_EmManage.GetEm(em0.m_No));
    }
    if (g_EmManage.GetEm(em1.m_No)) {
        Room()->m_CageMove0.removeChild(g_EmManage.GetEm(em1.m_No));
    }
    if (g_EmManage.GetEm(em2.m_No)) {
        Room()->m_CageMove0.removeChild(g_EmManage.GetEm(em2.m_No));
    }
    if (g_EmManage.GetEm(em3.m_No)) {
        Room()->m_CageMove0.removeChild(g_EmManage.GetEm(em3.m_No));
    }
    {
        cVec center;
        g_SceAt.getCenterPos(AT_CAGE0, center);
        em0.setGoto(center, EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
        em1.setGoto(center, EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
        em2.setGoto(center, EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
        em3.setGoto(center, EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
        em0.setMutekiTimer(75.0f);
        em1.setMutekiTimer(75.0f);
        em2.setMutekiTimer(75.0f);
        em3.setMutekiTimer(75.0f);
    }
    Sce()->sleep(60);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    em0.setGoto(*Getplayer()->getPos(), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
    em1.setGoto(*Getplayer()->getPos(), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
    em2.setGoto(*Getplayer()->getPos(), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
    em3.setGoto(*Getplayer()->getPos(), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
    while (getEmNum() != 0) {
        Sce()->sleep(1);
    }
    Sce()->taskExec((void *)openFence, 0, -1);
    Sce()->exit();
}

void cR409::checkFence1() {
    while (g_SceAt.isHit(AT_FENCE1, SCE_HIT_IN) != true) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_FENCE1;
    Room()->createBombWork();
    Sce()->taskExec((void *)closeFence, (void *)1, -1);
    Sce()->sleep(40);
    while (Sce()->isEventStartOk() != true) {
        Sce()->sleep(1);
    }
    CoreSave.m_pSave->m_Flag |= 0x8000;
    cEmWrap em0(7);
    {
        cEmWrap em1(8);
        Sce()->startSoftEvent(SOFT_EVENT_0);
        Sce()->setCam("A01");
        g_EmSet.setEm(em0.m_No);
        g_EmSet.setEm(em1.m_No);
        {
            cVec pos0(em0.getPos());
            cVec pos1(em1.getPos());
            pos0.y += 5.0f;
            pos1.y += 5.0f;
            em0.setPos(pos0);
            em1.setPos(pos1);
        }
        Room()->m_CageMove1.addChild(g_EmManage.GetEm(em0.m_No));
        Room()->m_CageMove1.addChild(g_EmManage.GetEm(em1.m_No));
        Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
        while (Room()->m_CageMove1.move() == 1) {
            Sce()->sleep(1);
        }
        Room()->m_CageMove1.removeChild(g_EmManage.GetEm(em0.m_No));
        Room()->m_CageMove1.removeChild(g_EmManage.GetEm(em1.m_No));
        {
            cVec center;
            g_SceAt.getCenterPos(AT_CAGE1, center);
            em0.setGoto(center, EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
            em1.setGoto(center, EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
            em0.setMutekiTimer(75.0f);
            em1.setMutekiTimer(75.0f);
        }
        Sce()->sleep(60);
        Sce()->waitCam();
        Sce()->endSoftEvent();
        em0.setGoto(*Getplayer()->getPos(), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
        em1.setGoto(*Getplayer()->getPos(), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
        while (getEmNum() != 0 || Sce()->isEventStartOk() != true) {
            Room()->checkBomb();
            Sce()->sleep(1);
        }
    }
    em0.m_No = 9;
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A01");
    g_EmSet.setEm(em0.m_No);
    em0.setDropItem((eObjId)(OBJ_ID_ITEM_SKILL + PL_SKILL_GRANNY_SMACKER));
    Room()->m_CageMove1.addChild(g_EmManage.GetEm(em0.m_No));
    Room()->m_CageMove1.setReverse(false);
    em0.setSuspend(true);
    Snd.SeCall(SE_BLK_ROOM, 51, -1, -1, 0, 0);
    while (Room()->m_CageMove1.move() == 1) {
        Sce()->sleep(1);
    }
    Sce()->sleep(10);
    em0.setSuspend(false);
    Room()->m_CageMove1.setReverse(true);
    Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
    while (Room()->m_CageMove1.move() == 1) {
        Sce()->sleep(1);
    }
    Room()->m_CageMove1.removeChild(g_EmManage.GetEm(em0.m_No));
    {
        cVec center;
        g_SceAt.getCenterPos(AT_CAGE1, center);
        em0.setGoto(center, EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
        em0.setMutekiTimer(75.0f);
    }
    Sce()->sleep(60);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    em0.setGoto(*Getplayer()->getPos(), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
    while (getEmNum() != 0) {
        Room()->checkBomb();
        Sce()->sleep(1);
    }
    CoreSave.m_pSave->m_Flag &= ~0x8000;
    Room()->releaseBombWork();
    Sce()->taskExec((void *)openFence, (void *)1, -1);
    Sce()->exit();
}

void cR409::setBombWork(const cVec &pos, const cVec &vec) {
    if (m_BombNum < BOMB_NUM) {
        if (m_pBomb[m_BombNum]) {
            SetEffectPos(eEffDataType_Core, eEffId_57, 0, pos, 1.0f, -1);
            cVec sePos(pos);
            Snd.SeCall(SE_BLK_ROOM, SE_ROOM_SHOCK_1, sePos, 0, 0);
            Snd.SeCall(SE_BLK_ROOM, SE_ROOM_SHOCK_2, sePos, 0, 0);
            m_pBomb[m_BombNum]->SetDamageCollOffset(pos);
            m_pBomb[m_BombNum]->SetDmgGiveHitVec(vec);
            m_pBomb[m_BombNum]->SetDamageCollFlashActive(true, 1);
        }
        m_BombNum++;
    }
}

void cR409::createBombWork() {
    for (u32 i = 0; i < BOMB_NUM; i++) {
        m_pBomb[i] = g_DmgManage.CreateDamageGive(DMG_KIND_ALL, 0);
        if (m_pBomb[i]) {
            m_pBomb[i]->AddDamageCollSphere(ZeroMat, cVec(0.0f, 0.0f, 0.0f), 1.0f);
            m_pBomb[i]->m_DamageNo = DAMAGE_NO_BOMB3;
            m_pBomb[i]->m_Damage = 20;
            m_pBomb[i]->SetDamageCollActive(false);
            bitOn(m_pBomb[i]->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
        }
    }
}

void cR409::releaseBombWork() {
    for (u32 i = 0; i < BOMB_NUM; i++) {
        if (m_pBomb[i]) {
            g_DmgManage.ReleaseDamageGive(m_pBomb[i]);
            m_pBomb[i] = 0;
        }
    }
}

/* radius: how near the shot must come */
void cR409::setBomb(cGameObj *pObj, f32 radius) {
    cVec start(-32.6f, -17.0f, -4.07f);
    cVec pos(*pObj->getPos());
    pos.y += 1.0f;
    start.y += 1.0f;
    cVec dir = pos - start;
    dir = dir.normalize();
    dir *= 10.0f;
    cVec end = start + dir;
    cVec hit;
    if (ChkLine(start, end, &hit, 0, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_FLY | AK_HIT_INFO::FLAG_CLIMB, 0, 0, 0, 0, 0, 0, true)) {
        cVec diff = hit - pos;
        if (diff.magnitudeSq() <= (radius + 0.1f) * (radius + 0.1f)) {
            cVec vec = start - pos;
            if (!(pObj->m_MutekiTime > 0.0f)) {
                setBombWork(hit, vec);
            }
        }
    }
}

void cR409::checkBomb_main(cGameObj *pObj) {
    if (pObj && pObj->m_Hp > 0) {
        if (strcmp("cEm00", pObj->m_pClassName) == 0) {
            setBomb(pObj, ((cEm00 *)pObj)->m_WallRadius + 0.1f);
        } else {
            setBomb(pObj, 0.5f);
        }
    }
}

void cR409::checkBomb() {
    m_BombNum = 0;
    if (g_HeatSys.m_HeatMode == 0) {
        checkBomb_main(Getplayer());
    }
    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
            checkBomb_main(pEm);
        }
    }
}
