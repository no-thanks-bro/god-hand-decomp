/* The reels of the two slot machines. */
#ifndef SLOT_REEL_H
#define SLOT_REEL_H

#include "bit.h"
#include "slot_id.h"
#include "types.h"
#include "vec.h"

/* the buttons of both machines, in m_Push of KEY_INFO */
#define KEY_SLOT_STOP_L 0x0000000400000000UL
#define KEY_SLOT_STOP_S 0x0000000100000000UL
#define KEY_SLOT_STOP_R 0x0000000800000000UL
#define KEY_SLOT_BET 0x0000000400000000UL
#define KEY_SLOT_CANCEL 0x0000000200000000UL /* takes a coin back, or ends the game */
#define KEY_SLOT_START 0x0002200802000000UL
#define KEY_SLOT_HELP 0x0000010000000000UL /* shows what the pictures bring */
#define KEY_SLOT_HELP_CLOSE 0x0000033F00000000UL
#define KEY_SLOT_ANY 0x0000000F00000000UL

class SlotReelBase : public SlotParts {
public:
    enum {
        PATT_MAX = 21, /* pictures on a reel */
        LINE_NUM = 3   /* those that can be seen: the next one, the one in the middle, the last one */
    };

    /* the names stand in the test menu of Slot1; GUESS: the two of the chance, which that menu does not have */
    enum ePattId {
        PATT_777,
        PATT_BAR,
        PATT_BELZE,
        PATT_SHANNON,
        PATT_ELVIS,
        PATT_ZAKO,
        PATT_CHANCE,
        PATT_CHANCE_END,
        PATT_TREASURE,
        PATT_ANY /* GUESS: no picture is asked for */
    };

    /* m_Step of both reels */
    enum {
        STEP_INIT,
        STEP_WAIT,
        STEP_START,
        STEP_ROT,
        STEP_STOP,      /* looks for the picture where the reel stops */
        STEP_STOP_WAIT, /* until it is there */
        STEP_END
    };

    /* numbers of the bits of m_Flag of both reels */
    enum {
        FLAG_READY = 0,
        FLAG_ROT = 1,
        FLAG_STOP = 2,
        FLAG_FREE = 3 /* GUESS: the picture is not chosen */
    };

    /* GUESS: the names of all functions of these classes */
    SlotReelBase();
    void initialize(objScroll *pObj, ePattId *pPatt, u16 pattNum);
    bool getPos(cVec &pos);
    void clearPatt();
    void updatePatt();
    void setSpeed(f32 speed);
    void addSpeed(f32 add, f32 max);
    f32 getAngle(); /* in degrees, 0 to 360 */

    /* the number of a picture further on, and back */
    static int addNo(int no, int add) {
        no += add;
        return no < PATT_MAX ? no : no - PATT_MAX;
    }
    static int subNo(int no, int sub) {
        no -= sub;
        return no >= 0 ? no : no + PATT_MAX;
    }
    f32 getAngleTo(f32 angle) {
        f32 now = getAngle();
        if (angle - now >= 0.0f) {
            return angle - now;
        }
        return angle + 360.0f - now;
    }

    ePattId m_Patt[PATT_MAX]; /* 0x54 */
    ePattId m_NextPatt;       /* 0xA8 */
    ePattId m_NowPatt;        /* 0xAC */
    ePattId m_LastPatt;       /* 0xB0 */
    u16 m_PattNum;            /* 0xB4 */
    f32 m_Speed;              /* 0xB8 for each frame */
    /* size 0xBC */
};

/* a reel of Slot1 */
class SlotReel1 : public SlotReelBase {
public:
    SlotReel1();
    void initialize(objScroll *pObj, ePattId *pPatt, u16 pattNum);
    void move();

    bool isStopPatt(int line) { return m_StopPatt[line] != PATT_ANY && !bitTest(m_Flag, FLAG_FREE); }
    bool isNgPatt(const ePattId *pNg, int no) {
        for (int i = 0; i < LINE_NUM; i++) {
            if (pNg[i] == m_Patt[no]) {
                return true;
            }
        }
        return false;
    }
    void setResult(int no) {
        m_StopAngle = no * (360.0f / PATT_MAX);
        m_ResultPatt[0] = m_Patt[addNo(no, 1)];
        m_ResultPatt[1] = m_Patt[no];
        m_ResultPatt[2] = m_Patt[subNo(no, 1)];
    }

    f32 m_SpeedMax;                       /* 0x0BC */
    u32 m_Flag;                           /* 0x0C0 */
    ePattId m_StopPatt[LINE_NUM];         /* 0x0C4 the picture that is to be seen in each line */
    ePattId m_NgPatt[LINE_NUM][LINE_NUM]; /* 0x0D0 those that must not be there, for each line */
    ePattId m_ResultPatt[LINE_NUM];       /* 0x0F4 */
    f32 m_StopAngle;                      /* 0x100 */
    u16 m_SlipNum;                        /* 0x104 so many pictures the reel can go on */
    /* size 0x108 */
};

/* a reel of Slot2 */
class SlotReel2 : public SlotReelBase {
public:
    SlotReel2();
    void initialize(objScroll *pObj, ePattId *pPatt, u16 pattNum);
    void move();

    bool isNgPatt(int no) {
        for (int i = 0; i < LINE_NUM; i++) {
            if (m_NgPatt[i] == m_Patt[no]) {
                return true;
            }
        }
        return false;
    }

    f32 m_SpeedMax;                 /* 0xBC */
    u32 m_Flag;                     /* 0xC0 */
    ePattId m_StopPatt;             /* 0xC4 */
    u8 m_StopLine;                  /* 0xC8 the line for m_StopPatt */
    ePattId m_NgPatt[LINE_NUM];     /* 0xCC those that must not be in any line */
    ePattId m_ResultPatt[LINE_NUM]; /* 0xD8 */
    f32 m_StopAngle;                /* 0xE4 */
    /* size 0xE8 */
};

#endif
