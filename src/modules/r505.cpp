#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cCollisionScroll.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "classFADE.h"
#include "cObjBaseArray.h"
#include "cOmb0.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "espSys.h"
#include "motion_math.h"
#include "objId.h"
#include "pad.h"
#include "pl00.h"
#include "string.h"
#include "Sys.h"
#include "turn.h"
#include "types.h"
#include "vec.h"

/* sounds of SE_BLK_ROOM. GUESS: the names */
enum {
    SE_BALL_LAND = 112,
    SE_BEEP = 114,
    SE_BEEP_LAST = 116
};

/* The player rolls a big ball along a floor that is live from time to time, until it falls into a hole. */
class cR505 {
public:
    enum {
        FLOOR_NUM = 4,
        SPARK_NUM = 3
    };
    /* what a step in the table of the sparks does */
    enum {
        SPARK_WAIT,
        SPARK_ON,
        SPARK_OFF
    };

    cR505();
    void Move();
    static void ElectricDemoTask(cR505 *pRoom);
    static void ElectricTask(cR505 *pRoom);
    static void HoleTask(cR505 *pRoom);

    /* GUESS: the name; how bright the floor is */
    void setFloorAlpha(f32 alpha) {
        for (int i = 0; i < FLOOR_NUM && m_pFloor[i]; i++) {
            m_pFloor[i]->m_Color.w = alpha;
        }
    }

    cOmb0 *m_pBall;               /* 0x00 */
    cObj *m_pFloor[FLOOR_NUM];    /* 0x04 the pieces of the scenery that light up */
    int m_BlinkCount;             /* 0x14 frames */
    f32 m_BlinkTime;              /* 0x18 frames from one light to the next, 0: dark */
    f32 m_Time;                   /* 0x1C seconds; it begins again after 13 */
    bool m_IsLive;                /* 0x20 the floor hurts */
    int m_SparkNo[SPARK_NUM];     /* 0x24 the step in the table */
    int m_SparkTimer[SPARK_NUM];  /* 0x30 frames until the next step */
    f32 m_BeepTimer;              /* 0x3C */
    f32 m_BeepTime;               /* 0x40 frames from one beep to the next, 0: none, -1: the last one */
    bool m_IsDemo;                /* 0x44 the scene that shows the floor */
    bool m_IsEnd;                 /* 0x45 the ball is in the hole */
    /* size 0x48 */
};

enum { LAYER_FLOOR = 5 }; /* the layer of its pieces */

enum {
    AT_ROOM = 0,
    AT_FLOOR0 = 1,
    AT_FLOOR1 = 3,
    AT_FLOOR2 = 4,
    AT_HOLE = 5,
    AT_DEMO = 6
};

static cR505 *pRoom;
inline cR505 *&Room() { return pRoom; }

void R505Init() {
    Room() = new cR505;
}

void R505Move() {
    if (Room()) {
        Room()->Move();
    }
}

cR505::cR505() {
    m_pBall = (cOmb0 *)objbaseArray.SearchOM("oms000");
    memset(m_pFloor, 0, sizeof(m_pFloor));
    m_BlinkCount = 0;
    m_BlinkTime = 0.0f;
    m_Time = 0.0f;
    m_IsLive = false;
    m_BeepTimer = 0.0f;
    m_BeepTime = 0.0f;
    m_IsDemo = false;
    m_IsEnd = false;
    g_SceAt.SetDisable(AT_FLOOR0);
    g_SceAt.SetDisable(AT_FLOOR1);
    g_SceAt.SetDisable(AT_FLOOR2);
    int num = 0;
    for (cObj **p = scrArray.m_pList->begin(); p < scrArray.m_pList->end(); p++) {
        if ((*p)->m_Layer != LAYER_FLOOR) {
            continue;
        }
        m_pFloor[num++] = *p;
        if (num == FLOOR_NUM) {
            break;
        }
    }
    Sce()->taskExec((void *)ElectricDemoTask, this, -1);
    int no = Sce()->taskExec((void *)ElectricTask, this, -1);
    Sce()->setTaskNoStop(no);
    Sce()->taskExec((void *)HoleTask, this, -1);
    g_CollScr.SetCollEnable("EX_WAL01", false);
    g_CollScr.SetCollEnable("EX_FLR01", false);
}

/* neither the player nor the ball gets past the other one; x and z of the room are x and y here */
void cR505::Move() {
    cPlBase *pPlayer = Getplayer();
    if (pPlayer && m_pBall) {
        cVec front(1.0f, 0.0f, 0.0f);
        cVec side = front.cross(cVec(*(const cVec *)V0101));
        side.y = 0.0f;
        side = side.normalize();
        cVec center(m_pBall->m_pPos->x, m_pBall->m_pPos->z, 0.0f);
        cVec side2(side.x, side.z, 0.0f);
        cVec pos(pPlayer->m_pPos->x, pPlayer->m_pPos->z, 0.0f);
        cVec front2(front.x, front.z, 0.0f);
        center -= front2 * 2.25f;
        int result = chack_point_line(center + side2, center - side2, pos);
        Sce()->debugPrint("cpl:%d", result);
        if (g_SceAt.isHit(AT_ROOM, SCE_HIT_IN) && result >= 0) {
            cVec point;
            GetPointCalcPointLine(center + side2, center - side2, pos, &point);
            pPlayer->m_pPos->x = point.x;
            pPlayer->m_pPos->z = point.y;
        }
        cVec end(85.8f, 161.7f, 0.0f);
        if (chack_point_line(end + side2, end - side2, *m_pBall->m_pPos) < 0) {
            m_pBall->m_pPos->x = end.x;
        }
    }
}

/* shows the floor when the player comes near it */
void cR505::ElectricDemoTask(cR505 *pRoom) {
    while (g_SceAt.isHit(AT_DEMO, SCE_HIT_IN) != true) {
        Sce()->sleep(1);
    }
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    pRoom->m_IsDemo = true;
    pRoom->m_Time = 11.0f;
    Sce()->setCam("A00");
    Sce()->waitCam();
    pRoom->m_IsDemo = false;
    Sce()->endSoftEvent();
    pRoom->m_pBall->SetCollision();
    Sce()->exit();
}

/* the floor blinks faster and faster until it is live for a second */
void cR505::ElectricTask(cR505 *pRoom) {
    bool isOn = true; /* FAKE: a plain `== true` below gives other registers */
    while (1) {
        if (pRoom->m_IsEnd == isOn && !pRoom->m_IsLive) {
            pRoom->setFloorAlpha(0.0f);
            break;
        }
        pRoom->m_Time += g_EmManage.GetSpeedRate() * Sys.m_SpeedRate * (1.0f / 30.0f);
        if (pRoom->m_Time < 5.0f) {
            pRoom->m_BlinkTime = 0.0f;
            pRoom->m_BeepTime = 0.0f;
        } else if (pRoom->m_Time < 9.0f) {
            pRoom->m_BeepTime = pRoom->m_BlinkTime = 30.0f;
        } else if (pRoom->m_Time < 11.0f) {
            pRoom->m_BlinkTime = 8.0f;
            pRoom->m_BeepTime = 16.0f;
        } else if (pRoom->m_Time < 12.0f) {
            pRoom->m_BlinkTime = 5.0f;
            pRoom->m_BeepTime = -1.0f;
        } else if (pRoom->m_Time < 13.0f) {
            pRoom->m_BlinkTime = 2.5f;
            pRoom->m_BeepTime = 0.0f;
            if (!pRoom->m_IsLive) {
                pRoom->m_IsLive = true;
                pRoom->m_SparkNo[0] = 0;
                pRoom->m_SparkNo[1] = 0;
                pRoom->m_SparkNo[2] = 0;
                pRoom->m_SparkTimer[0] = 0;
                pRoom->m_SparkTimer[1] = 2;
                pRoom->m_SparkTimer[2] = 4;
                g_SceAt.SetEnable(AT_FLOOR0);
                g_SceAt.SetEnable(AT_FLOOR1);
                g_SceAt.SetEnable(AT_FLOOR2);
                if (g_SceAt.isHit(AT_ROOM, SCE_HIT_IN) || pRoom->m_IsDemo) {
                    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_SHOCK_1, -1, -1, 0, 0);
                    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_SHOCK_2, -1, -1, 0, 0);
                }
            }
        } else {
            pRoom->m_Time = 0.0f;
            pRoom->m_BeepTime = 0.0f;
            if (pRoom->m_IsLive == true) {
                pRoom->m_IsLive = false;
                g_SceAt.SetDisable(AT_FLOOR0);
                g_SceAt.SetDisable(AT_FLOOR1);
                g_SceAt.SetDisable(AT_FLOOR2);
                KillEffect(eEffDataType_Room, eEffId_1, eEspEraseMode_Both);
                KillEffect(eEffDataType_Room, eEffId_2, eEspEraseMode_Both);
                KillEffect(eEffDataType_Room, eEffId_3, eEspEraseMode_Both);
            }
        }
        if (pRoom->m_IsLive == true) {
            /* pairs: SPARK_..., frames */
            static const u8 Spark[] = {
                SPARK_ON, 4, SPARK_OFF, 2, SPARK_ON, 2, SPARK_OFF, 8, SPARK_ON, 16, SPARK_OFF, 8, SPARK_ON, 16, SPARK_WAIT, 60
            };
            for (int i = 0; i < SPARK_NUM; i++) {
                if (pRoom->m_SparkTimer[i] > 0) {
                    pRoom->m_SparkTimer[i]--;
                } else {
                    eEffId ids[SPARK_NUM] = {eEffId_1, eEffId_2, eEffId_3};
                    if (Spark[pRoom->m_SparkNo[i]] == SPARK_ON) {
                        SetEffect(eEffDataType_Room, ids[i], 0, 0, -1, EFF_OWNER_SAME);
                        pRoom->m_SparkTimer[i] = Spark[pRoom->m_SparkNo[i] + 1];
                        pRoom->m_SparkNo[i] += 2;
                    } else if (Spark[pRoom->m_SparkNo[i]] == SPARK_OFF) {
                        KillEffect(eEffDataType_Room, ids[i], eEspEraseMode_Both);
                        pRoom->m_SparkTimer[i] = Spark[pRoom->m_SparkNo[i] + 1];
                        pRoom->m_SparkNo[i] += 2;
                    } else if (Spark[pRoom->m_SparkNo[i]] == SPARK_WAIT) {
                        pRoom->m_SparkTimer[i] = Spark[pRoom->m_SparkNo[i] + 1];
                        pRoom->m_SparkNo[i] += 2;
                    }
                }
            }
        }
        pRoom->m_BlinkCount++;
        if (pRoom->m_BlinkTime > 0.0f) {
            f32 rate = pRoom->m_BlinkCount / pRoom->m_BlinkTime;
            rate = fpuFraction(rate);
            f32 alpha = capVu0Sin(rate * (2.0f * PI) - PI) * 0.5f + 0.5f;
            Sce()->debugPrint("alpha:%f", alpha);
            for (int i = 0; i < FLOOR_NUM && pRoom->m_pFloor[i]; i++) {
                pRoom->m_pFloor[i]->m_Color.w = alpha > 0.5f ? 1.0f : alpha;
            }
        } else {
            pRoom->setFloorAlpha(0.0f);
        }
        if (pRoom->m_BeepTime > 0.0f) {
            pRoom->m_BeepTimer -= 1.0f;
            if (pRoom->m_BeepTimer <= 0.0f) {
                if (g_SceAt.isHit(AT_ROOM, SCE_HIT_IN) || pRoom->m_IsDemo) {
                    Snd.SeCall(SE_BLK_ROOM, SE_BEEP, -1, -1, 0, 0);
                }
                pRoom->m_BeepTimer = pRoom->m_BeepTime;
            }
        } else if (pRoom->m_BeepTime == -1.0f) {
            if (g_SceAt.isHit(AT_ROOM, SCE_HIT_IN) || pRoom->m_IsDemo) {
                Snd.SeCall(SE_BLK_ROOM, SE_BEEP_LAST, -1, -1, 0, 0);
            }
            pRoom->m_BeepTime = 0.0f;
        } else {
            pRoom->m_BeepTimer = 0.0f;
        }
        Sce()->debugPrint("beep:%1.3f/%1.3f", pRoom->m_BeepTimer, pRoom->m_BeepTime);
        Sce()->sleep(1);
    }
    Sce()->exit();
}

/* the ball falls into the hole: a scene, and the way over it is free */
void cR505::HoleTask(cR505 *pRoom) {
    if (!pRoom->m_pBall) {
        Sce()->exit();
    }
    while (g_SceAt.AtHitCheckNo(*pRoom->m_pBall->m_pPos, AT_HOLE) != 1) {
        Sce()->sleep(1);
    }
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
    pRoom->m_IsEnd = true;
    KeyStop();
    int isReset = 0;
    while (!Sce()->isEventStartOk()) {
        if (!isReset && Fade.isEnd()) {
            isReset = 1;
            ((pl00 *)Getplayer())->reset();
        }
        Sce()->sleep(1);
    }
    if (!isReset) {
        ((pl00 *)Getplayer())->reset();
    }
    bitOff(Sys.m_StopFlag[0], cSys::STOP_KEY);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    while (!Fade.isEnd()) {
        Sce()->sleep(1);
    }
    Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
    Sce()->setCam("A01");
    cVec pos(154.0f, 12.26f, 161.7f);
    *pRoom->m_pBall->m_pPos = pos;
    pRoom->m_pBall->m_PosOld = pos;
    pRoom->m_pBall->getParts(0)->m_Rot.set(0.0f, 0.0f, (156.15f - pos.x - 0.15f) / 1.75f);
    Adjust_theta_vec(pRoom->m_pBall->getParts(0)->m_Rot);
    pRoom->m_pBall->m_Speed = cVec(0.1f, 0.0f, 0.0f);
    while (!Sce()->isCamEnd() && !(pRoom->m_pBall->m_pPos->y <= 10.52f)) {
        Sce()->sleep(1);
    }
    Snd.SeCall(SE_BLK_ROOM, SE_BALL_LAND, -1, -1, 0, 0);
    pRoom->m_pBall->m_Speed = cVec(*(const cVec *)V0001);
    Sce()->sleep(15);
    cOmb0 *pBall = pRoom->m_pBall;
    pBall->setLayerDisplay(cOmb0::LAYER_CLOSED, false);
    pBall->setLayerDisplay(cOmb0::LAYER_OPEN, true);
    pBall->m_Rno1 = cOmb0::R1_OPEN;
    cEmWrap em(0);
    g_EmSet.setEm(em.m_No);
    em.setDropItem(OBJ_ID_ITEM_NONE);
    Sce()->sleep(90);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    g_CollScr.SetCollEnable("EX_FLR01", true);
    g_CollScr.SetCollEnable("EX_WAL02", false);
    pRoom->m_pBall->ReleaseCollision();
    Sce()->exit();
}
