#include <new>
#include <stl_algobase.h>

#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cObjBaseArray.h"
#include "cOl30.h"
#include "cPlBase.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "rnd.h"
#include "types.h"
#include "vec.h"

/* the areas of the room */
enum {
    AT_ROOM1 = 0,
    AT_ROOM2 = 2,
    AT_ROAD1 = 3,
    AT_EM_SET = 4,
    AT_EM_GOTO = 5
};

/* enemies who come out of two rooms and down the road; the wind moves the washing on the lines */
class cR507 {
public:
    enum {
        WIND_NUM = 8 /* one for each cloth */
    };

    /* a gust that goes past the cloth */
    struct WIND {
        void init() {
            m_Pos.set(frand(-1.8f, 1.8f), frand(-0.2f, 0.5f), 0.5f);
            m_Speed.set(frand(-0.18f, 0.18f), frand(-0.02f, 0.05f), 0.0f);
            m_Power = frand(0.05f, 0.45f);
            m_Time = 30.0f;
        }
        void move() {
            m_Pos += m_Speed;
            m_Time -= 1.0f;
            if (m_Time <= 0.0f) {
                init();
            }
        }

        cVec m_Pos;   /* 0x00 seen from the cloth */
        cVec m_Speed; /* 0x10 */
        f32 m_Power;  /* 0x20 */
        f32 m_Time;   /* 0x24 frames until the next gust */
    };

    cR507();
    void Move();
    static void TrigRoom1Task();
    static void TrigRoom2Task();
    static void TrigRoad1Task();
    int NumberEm();
    static void Trig4Task();
    static void Trig5Task();
    static void MoveWind(cR507 *pRoom);

    /* only one of these three groups comes */
    bool m_IsRoom1;        /* 0x00 the enemies of the first room have come */
    bool m_IsRoom2;        /* 0x01 */
    bool m_IsRoad1;        /* 0x02 */
    WIND m_Wind[WIND_NUM]; /* 0x10 */
};

static cR507 *pRoom;
inline cR507 *&Room() { return pRoom; }

void R507Init() {
    Room() = new cR507;
}

void R507Move() {
    if (Room()) {
        Room()->Move();
    }
}

cR507::cR507() {
    m_IsRoom1 = false;
    m_IsRoom2 = false;
    m_IsRoad1 = false;
    Sce()->taskExec(TrigRoom1Task, -1);
    Sce()->taskExec(TrigRoom2Task, -1);
    Sce()->taskExec(TrigRoad1Task, -1);
    Sce()->taskExec(Trig5Task, -1);
    Sce()->taskExec(Trig4Task, -1);
    Sce()->taskExec((void *)MoveWind, this, -1);
}

void cR507::Move() {
    Sce()->debugPrint("emnum:%d", NumberEm());
}

void cR507::TrigRoom1Task() {
    cR507 *pRoom = Room();
    while (g_SceAt.isHit(AT_ROOM1, SCE_HIT_IN) != true || pRoom->m_IsRoom1 || pRoom->m_IsRoom2 || pRoom->m_IsRoad1) {
        Sce()->sleep(1);
    }
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
    cEmWrap em0(0);
    cEmWrap em1(1);
    g_EmSet.setEm(em0.m_No);
    em0.setGoto(cVec(-20.6f, 0.06f, -3.68f), EM00_GOTO_4, 0, EM00_GOTO_NO_LIMIT);
    Sce()->setCam("A01");
    Sce()->waitCam();
    em0.setSuspend(true);
    g_EmSet.setEm(em1.m_No);
    em1.setGoto(cVec(-12.99f, 0.06f, -10.45f), EM00_GOTO_4, 0, EM00_GOTO_NO_LIMIT);
    Sce()->setCam("A00");
    Sce()->waitCam();
    em0.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    em1.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    Sce()->endSoftEvent();
    pRoom->m_IsRoom1 = true;
    while (!em0.isDead() || !em1.isDead()) {
        Sce()->sleep(1);
    }
    Sce()->exit();
}

void cR507::TrigRoom2Task() {
    cR507 *pRoom = Room();
    while (g_SceAt.isHit(AT_ROOM2, SCE_HIT_IN) != true || pRoom->m_IsRoom1 || pRoom->m_IsRoom2 || pRoom->m_IsRoad1) {
        Sce()->sleep(1);
    }
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
    cEmWrap em0(10);
    cEmWrap em1(11);
    g_EmSet.setEm(em0.m_No);
    em0.setGoto(cVec(-52.34f, 0.07f, -37.98f), EM00_GOTO_4, 0, EM00_GOTO_NO_LIMIT);
    Sce()->setCam("A03");
    Sce()->waitCam();
    em0.setSuspend(true);
    g_EmSet.setEm(em1.m_No);
    em1.setGoto(cVec(-60.08f, 0.07f, -33.24f), EM00_GOTO_4, 0, EM00_GOTO_NO_LIMIT);
    Sce()->setCam("A02");
    Sce()->waitCam();
    em0.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    em1.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    Sce()->endSoftEvent();
    pRoom->m_IsRoom2 = true;
    while (!em0.isDead() || !em1.isDead()) {
        Sce()->sleep(1);
    }
    Sce()->exit();
}

void cR507::TrigRoad1Task() {
    cR507 *pRoom = Room();
    while (g_SceAt.isHit(AT_ROAD1, SCE_HIT_IN) != true || pRoom->m_IsRoom1 || pRoom->m_IsRoom2 || pRoom->m_IsRoad1) {
        Sce()->sleep(1);
    }
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    cEmWrap em0(2);
    cEmWrap em1(3);
    g_EmSet.setEm(em0.m_No);
    g_EmSet.setEm(em1.m_No);
    em1.setGoto(cVec(-9.42f, 0.07f, -17.21f), EM00_GOTO_4, 0, EM00_GOTO_NO_LIMIT);
    Sce()->setCam("A04");
    Sce()->sleep(10);
    em0.setGoto(cVec(-11.23f, 0.07f, -17.21f), EM00_GOTO_4, 0, EM00_GOTO_NO_LIMIT);
    Sce()->waitCam();
    Sce()->sleep(40);
    em1.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    em0.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    Sce()->endSoftEvent();
    pRoom->m_IsRoad1 = true;
    Sce()->exit();
}

int cR507::NumberEm() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(pEm->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && pEm->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}

void cR507::Trig4Task() {
    while (g_SceAt.isHit(AT_EM_SET, SCE_HIT_IN) != true) {
        Sce()->sleep(1);
    }
    cEmWrap em0(12);
    cEmWrap em1(13);
    cEmWrap em2(14);
    g_EmSet.setEm(em0.m_No);
    g_EmSet.setEm(em1.m_No);
    g_EmSet.setEm(em2.m_No);
    Sce()->exit();
}

void cR507::Trig5Task() {
    while (g_SceAt.isHit(AT_EM_GOTO, SCE_HIT_IN) != true) {
        Sce()->sleep(1);
    }
    cEmWrap em0(6);
    cEmWrap em1(8);
    em0.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    em1.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    Sce()->exit();
}

void cR507::MoveWind(cR507 *pRoom) {
    const char *name[WIND_NUM] = {"Lndry001", "Lndry002", "Lndry003", "Lndry004", "Lndry005", "Lndry006", "Lndry007", "Lndry008"};
    for (int i = 0; i < WIND_NUM; i++) {
        cOl30 *pCloth = (cOl30 *)objbaseArray.SearchOM(name[i]);
        if (pCloth) {
            pCloth->SetInitialPosition(*pCloth->m_pPos, pCloth->m_Rot);
        }
    }
    for (int i = 0; i < WIND_NUM; i++) {
        pRoom->m_Wind[i].init();
    }
    while (1) {
        for (int i = 0; i < WIND_NUM; i++) {
            pRoom->m_Wind[i].move();
        }
        for (int i = 0; i < WIND_NUM; i++) {
            cOl30 *pCloth = (cOl30 *)objbaseArray.SearchOM(name[i]);
            if (pCloth) {
                cVec dir;
                cVec pos;
                VecRotVec(pos, pRoom->m_Wind[i].m_Pos, pCloth->m_Rot, 0);
                VecRotVec(dir, cVec(*(const cVec *)V0011), pCloth->m_Rot, 0);
                /* the wind blows to the front */
                if (dir.dot(cVec(*(const cVec *)V0011)) < 0.0f) {
                    dir = cVec(-dir.x, -dir.y, -dir.z);
                }
                cVec center = *pCloth->m_pPos + pos;
                pCloth->m_Cloth.AddWind(center, 0.7f, dir, pRoom->m_Wind[i].m_Power);
            }
        }
        Sce()->sleep(1);
    }
}
