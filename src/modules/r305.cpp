#include <new>

#include "bit.h"
#include "cEmWrap.h"
#include "cOm71.h"
#include "cPlBase.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "capVu0.h"
#include "dbObj.h"
#include "libvu0.h"
#include "math.h"
#include "mtx.h"
#include "rnd.h"
#include "types.h"
#include "vec.h"

/* the texts of the room */
enum {
    MESS_HOSTAGE = 0x1000
};

/* sounds of SE_BLK_ROOM. GUESS: the names */
enum {
    SE_BARK = 200
};

/* one of the small dogs that run about in the room */
class cR305_Chihuahua {
public:
    /* values of m_Mode */
    enum eMode {
        MODE_WAIT,
        MODE_LOOK,    /* waits and turns to the player */
        MODE_RUN,     /* runs to the player */
        MODE_HOME,    /* runs back to its place */
        MODE_THREAT,  /* GUESS: the name; the motion 100, beside the player */
        MODE_SIT      /* GUESS: the name; the motion 010 */
    };

    /* m_Step of each mode */
    enum {
        WAIT_START,
        WAIT_WAIT,
        WAIT_END
    };
    enum {
        LOOK_START,
        LOOK_TURN,
        LOOK_STOP,
        LOOK_END
    };
    enum { /* MODE_RUN and MODE_HOME */
        RUN_START,
        RUN_TURN, /* the way is behind the dog */
        RUN_RUN,
        RUN_REST,
        RUN_END
    };
    enum {
        THREAT_START,
        THREAT_TURN,
        THREAT_THREAT,
        THREAT_END
    };
    enum {
        SIT_START,
        SIT_SIT,
        SIT_END
    };

    /* the numbers of the bits in m_Flag */
    enum {
        BIT_END = 0 /* the mode is over */
    };

    cR305_Chihuahua();
    ~cR305_Chihuahua();
    int Create(cVec pos, f32 angY, f32 scale, u16 color); /* 0: it is there already, or there is no room for it */
    void Main();
    void ExecNormalWait();
    void ExecPlLookWait();
    void Exec02();
    void Exec03();
    void Exec04();
    void Exec05();
    void SetParam();
    void SetMove();

    /* GUESS: the names of the inline functions */
    void setMode(int mode) {
        m_Mode = mode;
        m_Step = 0; /* ..._START of each */
    }
    f32 getTurnSpeed(f32 dot) {
        f32 frames = 16.0f;
        if (dot < 0.0f) {
            frames = 8.0f;
        }
        return PI / frames;
    }
    void setStat(int bit) {
        if (m_pObj) {
            bitOn(m_pObj->m_Stat, bit);
        }
    }

    cOm71 *m_pObj;   /* 0x00 */
    int m_Mode;      /* 0x04 */
    int m_Step;      /* 0x08 of the mode, WAIT_START ... */
    int m_Timer;     /* 0x0C frames */
    f32 m_StopDist;  /* 0x10 how near to the player it stops */
    u32 m_Flag;      /* 0x14 */
    cVec m_PlPos;    /* 0x20 */
    cVec m_PlRot;    /* 0x30 */
    cVec m_Pos;      /* 0x40 */
    cVec m_Rot;      /* 0x50 */
    f32 m_PlDist;    /* 0x60 */
    f32 m_PlDot;     /* 0x64 */
    cVec m_HomePos;  /* 0x70 */
    f32 m_HomeDist;  /* 0x80 */
    f32 m_HomeDot;   /* 0x84 */
    /* size 0x90 */
};

enum {
    DOG_NUM = 27
};

enum {
    AT_MESS = 1
};

/* a room with many small dogs */
class cR305 {
public:
    cR305_Chihuahua m_Dog[DOG_NUM];
};

static cR305 *pRoom;
inline cR305 *&Room() { return pRoom; }

static void taskMess();
static void taskMessEnd();

void R305Init() {
    Room() = new cR305;
    const u32 atNo[DOG_NUM] = {2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15,
                               16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28};
    for (int i = 0; i < DOG_NUM; i++) {
        cSceAtUnit *pUnit = g_SceAt.getUnit(atNo[i]);
        if (!pUnit) {
            continue;
        }
        cVec pos;
        g_SceAt.getCenterPos(atNo[i], pos);
        Room()->m_Dog[i].Create(pos, pUnit->m_Dir * 2 * (PI / 180.0f), 1.0f - (int)(Rnd() % 20) * 0.01f, Rnd() % cOm71::COLOR_NUM);
        Room()->m_Dog[i].setStat(cOm71::STAT_CHK_GROUND);
        Room()->m_Dog[i].setStat(cOm71::STAT_CHK_WALL);
        Room()->m_Dog[i].setStat(cOm71::STAT_CHK_SOLID);
    }
    g_SceAt.AtDataSet_exec(AT_MESS, -1, (void *)taskMess, 0, AREA_TRG_NONE);
    Sce()->taskExec(taskMessEnd, -1);
}

void R305Move() {
    for (int i = 0; i < DOG_NUM; i++) {
        Room()->m_Dog[i].Main();
    }
}

/* a message, as long as the enemy lives */
static void taskMess() {
    cEmWrap em(0);
    if (em.isDead() == true) {
        g_SceAt.AtDataReset(AT_MESS);
        Sce()->exit();
    }
    Sce()->execUpCut(MESS_HOSTAGE, (const char *)0, false, 0, 1);
    Sce()->exit();
}

static void taskMessEnd() {
    cEmWrap em(0);
    while (!em.isDead()) {
        Sce()->sleep(1);
    }
    g_SceAt.AtDataReset(AT_MESS);
    Sce()->exit();
}

cR305_Chihuahua::cR305_Chihuahua() : m_Flag(0) {
    m_pObj = 0;
    m_Mode = MODE_WAIT;
    m_Step = WAIT_START;
}

cR305_Chihuahua::~cR305_Chihuahua() {
}

int cR305_Chihuahua::Create(cVec pos, f32 angY, f32 scale, u16 color) {
    if (m_pObj) {
        return 0;
    }
    m_pObj = (cOm71 *)CreateObj(OBJ_ID_OM71, OBJ_ID_NONE);
    if (!m_pObj) {
        return 0;
    }
    m_pObj->Initialize();
    m_pObj->m_PosOld = *m_pObj->m_pPos = pos;
    m_pObj->m_Rot.y = angY;
    m_pObj->m_Scale.x = m_pObj->m_Scale.y = m_pObj->m_Scale.z = scale;
    m_pObj->SetTexColor(color);
    m_HomePos = pos;
    return 1;
}

void cR305_Chihuahua::Main() {
    static void (cR305_Chihuahua::*Exec[])() = {
        &cR305_Chihuahua::ExecNormalWait, &cR305_Chihuahua::ExecPlLookWait, &cR305_Chihuahua::Exec02,
        &cR305_Chihuahua::Exec03,         &cR305_Chihuahua::Exec04,         &cR305_Chihuahua::Exec05};

    if (m_pObj) {
        SetParam();
        SetMove();
        (this->*Exec[m_Mode])();
    }
}

void cR305_Chihuahua::ExecNormalWait() {
    switch (m_Step) {
    case WAIT_START:
        m_pObj->SetMotionWait();
        m_Timer = (Rnd() % 3 + 1) * 20;
        m_Step++;
        break;
    case WAIT_WAIT:
        if (m_Timer == 0) {
            bitOn(m_Flag, BIT_END);
            m_Step = WAIT_END;
        } else {
            m_Timer--;
        }
        break;
    case WAIT_END:
        break;
    }
}

void cR305_Chihuahua::ExecPlLookWait() {
    f32 speed;

    switch (m_Step) {
    case LOOK_START:
        m_Timer = (Rnd() % 2 + 2) * 20;
        m_pObj->SetMotionWait();
        m_Step++;
        break;
    case LOOK_TURN:
        if (m_Timer == 0) {
            m_pObj->SetMotionWait();
            m_Step++;
        } else {
            m_Timer--;
        }
        speed = getTurnSpeed(m_PlDot);
        m_pObj->SetTgtTurn(m_PlPos, speed);
        break;
    case LOOK_STOP:
        bitOn(m_Flag, BIT_END);
        m_Step = LOOK_END;
        break;
    }
}

void cR305_Chihuahua::Exec02() {
    f32 speed;

    switch (m_Step) {
    case RUN_START:
        m_StopDist = (int)(Rnd() % 6) * 0.1f + 1.0f;
        m_Timer = (Rnd() % 3 + 3) * 30;
        if (m_PlDot < capVu0Cos(RAD(140.0f))) {
            m_pObj->SetMotionTurn();
            m_Step = RUN_TURN;
        } else {
            if (Rnd() % 7 == 0) {
                Snd.SeCall(SE_BLK_ROOM, SE_BARK, *m_pObj, 0, 0, 0, 0);
            }
            m_pObj->SetMotionRun();
            m_Step = RUN_RUN;
        }
        break;
    case RUN_TURN:
        if (m_pObj->isMotionEnd()) {
            if (Rnd() % 7 == 0) {
                Snd.SeCall(SE_BLK_ROOM, SE_BARK, *m_pObj, 0, 0, 0, 0);
            }
            m_pObj->SetMotionRun();
            m_Step++;
        }
        break;
    case RUN_RUN:
        speed = getTurnSpeed(m_PlDot);
        m_pObj->SetTgtTurn(m_PlPos, speed);
        if (m_PlDist < m_StopDist || m_Timer == 0) {
            m_pObj->SetMotionWait();
            m_Timer = (Rnd() % 4) * 30;
            m_Step++;
        } else {
            m_Timer--;
        }
        break;
    case RUN_REST:
        if (m_Timer == 0) {
            bitOn(m_Flag, BIT_END);
            m_Step++;
        } else {
            m_Timer--;
        }
        break;
    case RUN_END:
        break;
    }
}

void cR305_Chihuahua::Exec03() {
    f32 speed;

    switch (m_Step) {
    case RUN_START:
        if (m_HomeDot < capVu0Cos(RAD(140.0f))) {
            m_pObj->SetMotionTurn();
            m_Step = RUN_TURN;
        } else {
            m_pObj->SetMotionRun();
            m_Step = RUN_RUN;
        }
        break;
    case RUN_TURN:
        if (m_pObj->isMotionEnd()) {
            m_pObj->SetMotionRun();
            m_Step++;
        }
        break;
    case RUN_RUN:
        speed = getTurnSpeed(m_HomeDot);
        m_pObj->SetTgtTurn(m_HomePos, speed);
        if (m_HomeDist < 1.0f) {
            m_pObj->SetMotionWait();
            m_Timer = (Rnd() % 4) * 30;
            m_Step++;
        }
        break;
    case RUN_REST:
        if (m_Timer == 0) {
            if (Rnd() == 0) {
                bitOff(m_Flag, BIT_END);
                setMode(MODE_SIT);
            } else {
                bitOn(m_Flag, BIT_END);
                m_Step++;
            }
        } else {
            m_Timer--;
        }
        break;
    case RUN_END:
        break;
    }
}

void cR305_Chihuahua::Exec04() {
    f32 speed;

    switch (m_Step) {
    case THREAT_START:
        m_Timer = Rnd() % 2 + 2;
        if (m_PlDot < capVu0Cos(RAD(140.0f))) {
            m_pObj->SetMotionTurn();
            m_Step = THREAT_TURN;
        } else {
            m_pObj->SetMotion100();
            m_Step = THREAT_THREAT;
        }
        break;
    case THREAT_TURN:
        if (m_pObj->isMotionEnd()) {
            m_pObj->SetMotion100();
            m_Step++;
        }
        break;
    case THREAT_THREAT:
        speed = getTurnSpeed(m_PlDot);
        m_pObj->SetTgtTurn(m_PlPos, speed);
        if (m_pObj->isMotionEnd()) {
            if (m_Timer == 0) {
                bitOn(m_Flag, BIT_END);
                m_Step++;
            } else {
                m_Timer--;
            }
        }
        break;
    }
}

void cR305_Chihuahua::Exec05() {
    switch (m_Step) {
    case SIT_START:
        m_Timer = (Rnd() % 4 + 3) * 30;
        m_pObj->SetMotion010();
        m_Step++;
        break;
    case SIT_SIT:
        if (m_Timer == 0) {
            bitOn(m_Flag, BIT_END);
            m_Step = SIT_END;
        } else {
            m_Timer--;
        }
        break;
    case SIT_END:
        break;
    }
}

/* where the player and its own place are */
void cR305_Chihuahua::SetParam() {
    m_Pos = *m_pObj->m_pPos;
    m_Rot = m_pObj->m_Rot;
    {
        cVec d = m_HomePos - m_Pos;
        m_HomeDist = sqrtf(d.magnitudeSq());
    }
    {
        cVec rot(0.0f, m_Rot.y, 0.0f);
        cMatrix mtx;
        MtxInitRotVec(mtx, rot, 0);
        cVec dir = (m_HomePos - m_Pos).normalize();
        m_HomeDot = sceVu0InnerProduct(dir.v, mtx.m[3]);
    }
    cPlBase *pPlayer = Getplayer();
    if (pPlayer) {
        m_PlPos = *pPlayer->m_pPos;
        m_PlRot = pPlayer->m_Rot;
        {
            cVec d = m_PlPos - m_Pos;
            m_PlDist = sqrtf(d.magnitudeSq());
        }
        cVec plRot(0.0f, m_PlRot.y, 0.0f); /* not used */
        cVec rot(0.0f, m_Rot.y, 0.0f);
        cMatrix mtx;
        MtxInitRotVec(mtx, rot, 0);
        cVec dir = (m_PlPos - m_Pos).normalize();
        m_PlDot = sceVu0InnerProduct(dir.v, mtx.m[3]);
    }
}

/* what it does next */
void cR305_Chihuahua::SetMove() {
    if (flagTest(m_Flag, BIT_END)) {
        bitOff(m_Flag, BIT_END);
        if (m_PlDist < 3.0f) {
            if (irand() % 2 != 0) {
                setMode(MODE_WAIT);
            } else {
                setMode(MODE_HOME);
            }
        } else if (m_PlDist < 8.0f) {
            if (irand() % 3 == 0) {
                setMode(MODE_WAIT);
            } else {
                setMode(MODE_RUN);
            }
        } else {
            if (Rnd() % 3 != 0) {
                setMode(MODE_HOME);
            } else {
                setMode(MODE_SIT);
            }
        }
    }
}
