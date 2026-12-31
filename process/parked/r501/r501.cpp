/* The whole room as a draft. Compile it with `tools/try.py process/parked/r501/r501.cpp --all --image r501`.
   Everything that is whole is in src/modules/r501.cpp. Left here: game, BossControlTask, Move, MoveScroll.
   CannonGame::game: 98.48% (1181 instructions, as the game), all places on the stack, all saved registers, hideAll and the loop over the shells are right. What brought it here, keep it:
   - the getters Shell::isDead() (bool) and Shell::getPos(): 7 instructions more in front of gcse, so the table has 525 places in place of 521 (the game's order of the places needs 525 to 531) and
     the loop over the shells 396 instructions in the second run of the loop pass (10.5f stays inside from 396 on);
   - getSubCam(CamManager), a function that takes the manager: the first address and the sum share one register ($v0), so the first value of hideAll gets $v1;
   - `cam` at the top of the function; minInt(128, 255) by value; DisplayW() and DisplayH() in the first branch; checkHit in front of moveShell; makeFlight returns a Flight.
   Left in game(), two causes, each worked out from the passes of the compiler:
   a) 0xE7C to 0xF34 and the two `sw` at 0xC0 and 0xE0: ONE thing. The address of CameraTarget must stay inside the loop (0xE4C, a register of the block), that of CameraTranslation goes out. Ours takes both out in the
      second run of the loop pass: T * savings * life = 76 * 2 * 9 for Translation, 70 * 2 * 8 = 1120 for Target, against 935 instructions. So the life of Target is 6 or less there and that of Translation 7 or more (both two
      instructions shorter than ours between the address and the copy), or T is 58 or less at Target, that is four more constants went out before it. The order of the two `sw` asks for one constant more (a whole number or an address)
      that goes out of the outer loop between `&m_Cannon` and `sp + 0x80`; this may be one of the four. Tried without effect or worse: a local cVec for the sum, `+=` on a copy, a free function for the sum,
      references to both constants at the top (91.8 to 98.5%).
   b) getHitPos, 0xA60 to 0xAE8: the game has `lw $v1, 0x1B4($sp)` in the place behind both exits (`bne` 0xAD0, `bc1f` 0xAE4). Ours finds the second one superfluous, because it looks back from `bc1f` to the place
      behind `bne` (redundant_insn of reorg.c) and deletes it. That search ends at a label or after 10 entries, deleted instructions counted: in the game a label or about 7 instructions that vanished in
      flow or combine lie between the two tests. Not enough: inline functions around fabsf (0 left; from three on the loop is no longer turned, its test may have 30 instructions); the test as a function
      of Flight (28 forms, all worse: the test does not come out as two plain branches); two `if`, two `return`, `for`, `while`.
   BossControlTask (97.40%, 4 places): only the registers $s5 and $s6 of the addresses of g_CollScr and "High_WAL" are exchanged. The compiler sorts them by the number of the string: with 38 or 39 literals in front of
   "High_WAL" in the file it matches. So the text is right, and literals are missing in front of the constructor. Compile it again after game(); do not change its text.
   Move and MoveScroll match with fpuFraction and fpuRemainder; fpuRemainder is not allowed, and C++ around fpuFraction gives 95.3 and 97.0 at best (process/leads/asm_conv_review.md, second review).
   Not looked at again: Move and MoveScroll with itof(), the FAKE in EnemyShip::leave; the place of the inline jump tables in tools/deadstrip.py. */
/* The whole room as a draft. Compile it with `tools/try.py process/parked/r501/r501.cpp --all --image r501`.
   Everything that is whole is in src/modules/r501.cpp, EnemyShipTask since 31 December 2026 (3). Left here: game, BossControlTask, Move, MoveScroll.
   CannonGame::game: 1181 instructions, as the game. The score is 94.0% only because eight places on the stack (0x1AC to 0x1C0) are turned round by one; the older draft with 96.4% was
   further away. All that was unnatural is out. What brought it here, keep it:
   - `cCamera &cam` stands at the top of the function: the address lives over the loop, gets no register and is loaded anew at each use (0xE20, 0xE88);
   - the alpha of the word is minInt(128, 255), by value: the compiler sees 128 only behind the pass that takes constants out of loops. A plain 128 is joined with the 128 of Site::move and becomes -0x80;
     with a function of references, or of f32, the copy `move $v1, $v0` of m_HitTimer is missing;
   - DisplayW() and DisplayH() (references) in the first branch; m_HitTimer without a local;
   - checkHit stands in front of moveShell; the parts for the mark, the camera and the word are written out; isHit, sink belong to EnemyShip, addDamage, WorldPosition to Ship; makeFlight returns a Flight.
   Left in game():
   a) hideAll: the game has the pointers in $a1, $a0, $a1 (ours $a0, $v1, $a0), the first value in $v1 (ours $v0) and &m_Panel in $a3 (ours $a2). All of it follows from one thing:
      when registers are given inside the block, $v0 is taken near the first value. So one more value lives there, or one instruction less stands between the first two parts.
   b) 10.5f of isHit leaves the loop over the shells here, the game loads it anew: the second run of the loop pass finds 390 instructions and 79 * 5 = 395 is enough. The loop of the game has at least 6 instructions
      more at that time that are gone at the end (small functions, a local). Look for them in Shell::move, checkHit, isHit, damage. The swap of $f23 and $f24 and the places on the stack probably go with it.
   c) getHitPos: the last branch of the loop (0xAE4) has `lw $v1, 0x1B4($sp)` from behind the loop, ours the first instruction of the loop. The pass that fills the places behind branches guesses "not taken" in the game.
      Ten forms of the loop tried, all the same or worse (the test in a function of its own: worse).
   d) from 0xE7C on the register for loaded addresses is one further than in the game ($v1, $a0, $v0 for $v0, $v1, $a0): one use more or less in front, probably c).
   BossControlTask (97.40%, 4 places): only the registers $s5 and $s6 of the addresses of g_CollScr and "High_WAL" are exchanged. The compiler sorts them by the number of the string: with 38 or 39 literals in front of
   "High_WAL" in the file it matches, the older draft had 19. So the text is right, and literals are missing in front of the constructor. Compile it again after game(); do not change its text.
   Move and MoveScroll match with fpuFraction and fpuRemainder; fpuRemainder is not allowed, and C++ around fpuFraction gives 95.3 and 97.0 at best (process/leads/asm_conv_review.md, second review). Not looked at again on 31 December 2026 (3).
   Not looked at again: the FAKE in EnemyShip::leave; the place of the inline jump tables in tools/deadstrip.py. */
#include <new>
#include <stl_algobase.h>
#include "bit.h"
#include "cCamera.h"
#include "cCamManager.h"
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cCollisionUnit.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "cDvd.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cHeap.h"
#include "cIDBase.h"
#include "cIDManager.h"
#include "cObjBaseArray.h"
#include "cOm4f.h"
#include "cOmBase.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "capVu0.h"
#include "classFADE.h"
#include "dbObj.h"
#include "display.h"
#include "espSys.h"
#include "fpu.h"
#include "include_asm.h"
#include "math.h"
#include "mtx.h"
#include "objId.h"
#include "objScroll.h"
#include "pl00.h"
#include "Quaternion.h"
#include "range.h"
#include "rnd.h"
#include "setScrollFlagScrollLayer.h"
#include "stageData.h"
#include "string.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* The room is the deck of a ship. A lever starts a game with a cannon: the enemies' ship is to be hit, and something else that flies by.
   What is left of the enemies' ship decides how many enemies come over; then the bosses are there. */

enum {
    DAMAGE_MAX = 15, /* so many hits sink the ship */
    UFO_HIT_NUM = 2,
    SHELL_NUM = 15
};

extern f32 V1110[4];
/* an angle from -PI to PI for a part of a turn */
inline f32 getTurnAngle(f32 turn) { return fpuFraction(turn) * (PI * 2.0f) - PI; }

/* what is left of x when the range is taken off as often as possible. GUESS: the name */
inline f32 fpuRemainder(f32 x, f32 range) {
    f32 r;
    __asm__ __volatile__("div.s $f1, %1, %2\n cvt.w.s $f0, $f1\n cvt.s.w $f0, $f0\n sub.s $f0, $f1, $f0\n mul.s %0, $f0, %2" : "=f"(r) : "f"(x), "f"(range) : "$f0", "$f1");
    return r;
}

/* belongs into cCamManager as a method when game() is whole: cCamera *getSubScrCamera() { return &m_SubScrCamera; } */
inline cCamera &getSubCam(cCamManager &m) { return m.m_SubScrCamera; }
inline int minInt(int a, int b) { return a < b ? a : b; }

inline int getBetween(int a, int b, int rate, int max) { return (a * rate + b * (max - rate)) / max; }

inline f32 getBetween(const f32 &a, const f32 &b, const f32 &rate) {
    return a + (b - a) * rate;
}
inline void setCamPos(cCamera &cam, const cVec &pos) { cam.m_Pos = pos; }
inline void setCamTarget(cCamera &cam, const cVec &pos) { cam.m_Target = pos; }


inline cVec getScaleVector(const f32 &scale) { return cVec(scale, scale, scale); }
class UFO {
public:
    enum eState {
        STATE_WAIT,
        STATE_START,
        STATE_ENTER,
        STATE_FLY,
        STATE_LEAVE_START,
        STATE_LEAVE,
        STATE_REST_START,
        STATE_REST,
        STATE_FALL
    };
    enum {
        ANIM_ENTRY,
        ANIM_ENTRY2,
        ANIM_RETIRE
    };

    void resetMesh() {
        m_pModel->setMeshDisplay("ufo1", true);
        m_pModel->setMeshDisplay("ufo2", false);
        m_pModel->setMeshDisplay("ufo3", false);
        m_pModel->setMeshDisplay("ufo4", false);
    }
    UFO(cOmBase *model) {
        m_pModel = model;
        resetMesh();
        bitOff(m_pModel->m_OmFlag, cOmBase::OM_FLAG_CALC_ALWAYS);
        m_RotZ = 0.0f;
        m_Roll = 0.0f;
        m_Swing = 0.0f;
        m_ShipZ = 0.0f;
        m_AnimFrame = 0;
        m_Alpha = 0.0f;
        m_Center.set(4.33f, 0.0f, 200.5f);
        m_Scale = 1.0f;
        m_Damage = 0;
        m_State = STATE_WAIT;
        m_IsStraight = 0;
        m_IsRetire = 0;
        m_IsFallen = 0;
    }
    void update() {
        move();
        m_pModel->m_ModelFlag &= ~2;
        *m_pModel->m_pPos = WorldPosition();
        m_pModel->m_Rot = cVec(0.0f, CamWork()->m_Rot.y,
                               Adjust_theta((m_RotZ + 0.5f) * (PI * 2.0f) - PI + capVu0Sin(getTurnAngle(m_Roll)) * 20.0f * (PI / 180.0f)));
        m_pModel->setRotationOrder(4);
        m_pModel->m_Color.w = m_Alpha;
        m_pModel->m_Scale = getScaleVector(Size) * m_Scale;
        m_pModel->calcParts();
        if (m_AnimFrame >= 0) {
            if (m_AnimFrame > 0) {
                m_pModel->setMeshDisplay(UFOMeshNames[AnimationTable[m_AnimNo][m_AnimFrame - 1]], false);
            }
            m_pModel->setMeshDisplay(UFOMeshNames[AnimationTable[m_AnimNo][m_AnimFrame]], true);
            m_AnimFrame++;
            if (AnimationTable[m_AnimNo][m_AnimFrame] == 0xFF) {
                m_AnimFrame = -1;
            }
        }
    }
    cVec WorldPosition() { return m_Center + m_Pos + cVec(0.0f, capVu0Sin(m_Swing * (PI * 2.0f) - PI), 0.0f); }
    void move() {
        switch (m_State) {
        case STATE_WAIT:
            m_Alpha = 0.0f;
            break;
        case STATE_START:
            m_IsStraight = fRand0_1() < 0.5f;
            m_Pos.z = m_IsStraight ? frand(-35.0f, 35.0f) : m_ShipZ;
            m_Pos.y = frand(20.0f, 30.0f);
            m_Pos.x = frand(-25.0f, 25.0f);
            if (m_IsStraight) {
                m_Speed = V0001;
            } else {
                f32 speed = frand(0.05f, 0.1f);
                m_Speed.set(m_Pos.x < 0.0f ? speed : -speed, 0.0f, 0.0f);
            }
            m_State = STATE_ENTER;
            m_AnimFrame = 0;
            m_Roll = 0.0f;
            if (m_IsStraight) {
                m_AnimNo = ANIM_ENTRY;
            } else {
                m_AnimNo = ANIM_ENTRY2;
            }
            m_Alpha = 0.0f;
            m_Timer = m_IsStraight ? 8.0f : 30.0f;
            Snd.SeCall(SE_BLK_2, 240, -1, -1, 0, 0);
        case STATE_ENTER:
            m_Pos.y -= 0.125f;
            m_Alpha += (1.0f - m_Alpha) * 0.3f;
            m_Timer -= 1.0f;
            if (m_Timer <= 0.0f) {
                m_Alpha = 1.0f;
                m_Timer = (int)(m_IsStraight ? frand(1.0f, 8.0f) : frand(90.0f, 120.0f));
                m_State = STATE_FLY;
            }
            break;
        case STATE_FLY:
            if (!m_IsStraight) {
                m_Roll = fpuFraction(m_Roll + 0.08f);
            }
            m_Swing = fpuFraction(m_Swing + 0.016f);
            m_Pos += m_Speed;
            m_Timer -= 1.0f;
            if (m_Timer <= 0.0f) {
                m_State = STATE_LEAVE_START;
            }
            break;
        case STATE_LEAVE_START:
            m_Timer = 8.0f;
            m_AnimFrame = 0;
            m_AnimNo = ANIM_RETIRE;
            m_LeaveSpeed = cVec(frand(-0.1f, 0.1f), frand(-0.1f, 0.1f), frand(-0.1f, 0.1f));
            m_State = STATE_LEAVE;
        case STATE_LEAVE:
            m_Pos += m_LeaveSpeed;
            m_Pos.y += 0.125f;
            m_Alpha += (0.0f - m_Alpha) * 0.3f;
            m_Timer -= 1.0f;
            if (m_Timer <= 0.0f) {
                m_Alpha = 0.0f;
                if (m_IsRetire) {
                    m_State = STATE_WAIT;
                } else {
                    m_State = STATE_START;
                }
            }
            break;
        case STATE_REST_START:
            m_Timer = 30.0f;
            m_State = STATE_REST;
            m_AnimNo = ANIM_RETIRE;
            m_AnimFrame = 0;
        case STATE_REST:
            m_Timer -= 1.0f;
            if (m_Timer <= 0.0f) {
                m_State = STATE_START;
            }
            break;
        case STATE_FALL:
            m_Pos.y -= 0.4f;
            m_RotZ = fpuFraction(m_RotZ + 0.08726646f);
            if (m_Pos.y <= 0.0f) {
                SetEffectPos(eEffDataType_0, (eEffId)0x55, 0, WorldPosition(), 2.0f, -1);
                Snd.SeCall(SE_BLK_2, 80, -1, -1, 0, 0);
                m_Alpha = 0.0f;
                m_IsFallen = 1;
                m_State = STATE_WAIT;
            }
            break;
        }
    }
    void start() {
        if (!(CoreSave.m_pSave->m_Flag & 0x10000000)) {
            m_Alpha = 0.0f;
            m_RotZ = 0.0f;
            m_IsRetire = 0;
            m_State = STATE_START;
        }
    }
    bool isHit(const cVec &pos) {
        if (m_Alpha <= 0.2f) {
            return false;
        }
        cMatrix mtx;
        cVec size;
        size = cVec(40.0f, 40.0f, 40.0f) * Size;
        MtxInitCoord(mtx, WorldPosition() - cVec(0.0f, size.y * 0.5f, 0.0f), cVec(*(const cVec *)V0001), cVec(*(const cVec *)V1110), 0);
        return cCollisionUtils::checkRectboxPoint(mtx, size, pos);
    }
    void addDamage() { m_Damage++; }
    void damage() {
        if (m_Damage >= UFO_HIT_NUM) {
            resetMesh();
            m_AnimFrame = -1;
            m_Alpha = 1.0f;
            m_State = STATE_FALL;
            CoreSave.m_pSave->m_Flag |= 0x10000000;
            Snd.SeCall(SE_BLK_2, 241, -1, -1, 0, 0);
        } else if (m_State == STATE_FLY) {
            m_State = STATE_LEAVE_START;
        }
    }

    static const f32 Size;
    static const u8 EntryPattern[];
    static const u8 EntryPattern2[];
    static const u8 RetirePattern[];
    static const char *UFOMeshNames[];
    static const u8 *AnimationTable[];

    cOmBase *m_pModel;  /* 0x00 */
    f32 m_RotZ;         /* 0x04 in turns, like the next two */
    f32 m_Roll;         /* 0x08 it rolls from side to side */
    f32 m_Swing;        /* 0x0C up and down */
    f32 m_ShipZ;        /* 0x10 where the ship is */
    int m_State;        /* 0x14 eState */
    cVec m_Pos;         /* 0x20 from m_Center */
    cVec m_Speed;       /* 0x30 */
    f32 m_Alpha;        /* 0x40 */
    cVec m_Center;      /* 0x50 */
    int m_Damage;       /* 0x60 */
    int m_AnimNo;       /* 0x64 */
    int m_AnimFrame;    /* 0x68 -1: the animation is over */
    f32 m_Scale;        /* 0x6C */
    f32 m_Timer;        /* 0x70 */
    cVec m_LeaveSpeed;  /* 0x80 */
    u8 m_IsStraight;    /* 0x90 */
    u8 m_IsRetire;      /* 0x91 it does not come again */
    u8 m_IsFallen;      /* 0x92 */
    /* size 0xA0 */
};

const f32 UFO::Size = 0.21f;
const u8 UFO::EntryPattern[] = {3, 3, 2, 2, 1, 1, 0, 0, 0xFF};
const u8 UFO::EntryPattern2[] = {3, 3, 3, 2, 3, 3, 2, 3, 2, 3, 2, 2, 2, 1, 2, 1, 1, 2, 1, 1, 0, 1, 0, 0, 1, 0, 0xFF};
const u8 UFO::RetirePattern[] = {0, 0, 1, 1, 2, 2, 3, 3, 0xFF};
const char *UFO::UFOMeshNames[] = {"ufo1", "ufo2", "ufo3", "ufo4"};
const u8 *UFO::AnimationTable[] = {EntryPattern, EntryPattern2, RetirePattern};

class EnemyShip {
public:
    enum eState {
        STATE_START_WAIT,
        STATE_GAME_START_WAIT,
        STATE_MOVE,
        STATE_FIRE,
        STATE_WAIT,
        STATE_TO_PLAYER,
        STATE_END,
        STATE_SINKING,
        STATE_NUM
    };
    enum { PARTS_NUM = 8 };

    struct Ship {
        void setScale(const f32 &scale) { m_Scale = scale; }
        Ship() {
            m_Center.set(4.33f, 0.0f, 200.5f);
            m_Start = V0001;
            m_Damage = 0;
            m_Pos = V0001;
            m_Alpha = 1.0f;
            setScale(ShipSize);
            m_IsEnd = 0;
            m_Speed = 0.0f;
            m_IsSunk = 0;
            m_IsLeaving = 0;
            m_Height = 0.0f;
            m_IsTarget = 0;
            m_Pos.x = -17.0f;
        }
        cVec WorldPosition() const {
            if (m_State != STATE_TO_PLAYER && m_State != STATE_END) {
                return m_Center + m_Pos + cVec(0.0f, m_Height, 0.0f);
            }
            return m_Pos;
        }
        /* where it goes next */
        void setNextTarget() {
            f32 z = frand(-35.0f, 35.0f);
            m_Target.z = z;
            m_Pos.z = z;
            m_Target.y = 0.0f;
            m_Target.x = (m_MoveNum & 1) ? -17.0f : 17.0f;
            if (CoreSave.getGameLevel() >= 3) {
                m_Speed = frand(0.19f, 0.25f);
            } else if (CoreSave.getGameLevel() == 2) {
                m_Speed = frand(0.15f, 0.2f);
            } else if (CoreSave.getGameLevel() < 2) {
                m_Speed = frand(0.12f, 0.16f);
            }
            m_Timer = 30;
        }
        /* beside the ship of the player */
        void setStartPos() {
            m_Target = m_Start;
            m_Pos = m_Start;
        }
        /* it comes to the ship of the player */
        void goToPlayer(f32 z, f32 speed, f32 alpha) {
            m_Pos.z = z;
            m_Rot.set(0.0f, 0.0f, 0.0f);
            m_Speed = speed;
            m_State = STATE_TO_PLAYER;
            m_Alpha = alpha;
            m_Scale = 1.0f;
        }
        bool isLost() const { return m_IsLost; }
        void addDamage() {
            m_Damage = min(max(0, m_Damage + 1), DAMAGE_MAX);
        }

        int m_State;     /* 0x00 eState */
        cVec m_Pos;      /* 0x10 */
        cVec m_Center;   /* 0x20 */
        cVec m_Start;    /* 0x30 where it stands beside the ship of the player */
        cVec m_Target;   /* 0x40 */
        cVec m_Rot;      /* 0x50 */
        f32 m_Height;    /* 0x60 it goes up and down with the waves */
        f32 m_Speed;     /* 0x64 */
        int m_MoveNum;   /* 0x68 */
        f32 m_Alpha;     /* 0x6C */
        int m_Timer;     /* 0x70 */
        int m_Damage;    /* 0x74 */
        u8 m_IsEnd;      /* 0x78 the game is over */
        u8 m_IsSunk;     /* 0x79 nothing is left of it */
        u8 m_IsLost;     /* 0x7A it was hit often enough */
        u8 m_IsLeaving;  /* 0x7B it is on its way to the player */
        f32 m_Scale;     /* 0x7C */
        u8 m_IsTarget;   /* 0x80 */
        UFO *m_pUFO;     /* 0x84 */
        /* size 0x90 */
    };

    EnemyShip(UFO *ufo) {
        memset(m_pParts, 0, sizeof(m_pParts));
        int num = 0;
        for (cObj **p = scrArray.m_pList->begin(); p < scrArray.m_pList->end(); p++) {
            if ((*p)->field_0x2fd == 0x50) {
                m_pParts[num] = *p;
                if (++num == PARTS_NUM) {
                    break;
                }
            }
        }
        m_Ship.m_Start = *m_pParts[0]->m_pPos;
        m_Ship.setNextTarget();
        m_Ship.m_pUFO = ufo;
    }
    void move() {
        const char *names[] = {"STARTWAIT", "GAMESTARTWAIT", "MOVE", "FIRE", "WAIT", "TOPLAYER", "END", "SINKING"};
        Sce()->debugPrint("ShipState:%s", names[m_Ship.m_State]);
        if (isInRange(m_Ship.m_State, 0, STATE_NUM)) {
            StateFunctions[m_Ship.m_State](m_Ship);
        }
        for (int i = 0; i < PARTS_NUM && m_pParts[i]; i++) {
            m_pParts[i]->m_ModelFlag &= ~2;
            *m_pParts[i]->m_pPos = m_Ship.WorldPosition();
            m_pParts[i]->m_Rot = m_Ship.m_Rot;
            m_pParts[i]->m_Color.w = m_Ship.m_Alpha;
            m_pParts[i]->m_Scale.set(m_Ship.m_Scale, m_Ship.m_Scale, m_Ship.m_Scale);
            m_pParts[i]->calcParts();
        }
    }
    bool isHit(const cVec &pos) {
        if (m_Ship.m_Alpha <= 0.2f) {
            return false;
        }
        cMatrix mtx;
        cVec size;
        MtxInitCoord(mtx, m_Ship.WorldPosition(), m_Ship.m_Rot, cVec(*(const cVec *)V1110), 0);
        size = cVec(10.5f, 9.0f, 33.0f) * ShipSize;
        return cCollisionUtils::checkRectboxPoint(mtx, size, pos);
    }
    void sink() {
        m_Ship.m_State = STATE_SINKING;
        m_Ship.m_IsLost = 1;
        m_Ship.m_Timer = 120;
        m_Ship.m_Alpha = 1.0f;
        m_Ship.m_IsTarget = 0;
    }
    /* the cannon did not sink it */
    void leave() {
        m_Ship.setStartPos();
        do {
        } while (0); /* FAKE: the constants behind it are loaded anew, like behind the end of a loop, but there is no loop */
        m_Ship.goToPlayer(110.0f, 0.9f, 0.0f);
        m_Ship.m_IsLeaving = 1;
    }
    /* the picture of the fight begins */
    void arrive() {
        m_Ship.setStartPos();
        m_Ship.goToPlayer(20.0f, 0.09f, 1.0f);
    }
    /* it lies beside the ship of the player */
    void stop() {
        m_Ship.m_Pos = m_Ship.m_Target;
        m_Ship.m_State = STATE_END;
        m_Ship.m_IsSunk = 1;
    }
    static void StartWait(Ship &ship) { ship.m_Alpha = 0.0f; }
    static void GameStartWait(Ship &ship) {
        if (--ship.m_Timer <= 0) {
            ship.m_State = STATE_MOVE;
        }
        ship.m_Alpha = 0.0f;
    }
    static void StateMove(Ship &ship) {
        if (ship.m_Timer > 0) {
            ship.m_Timer--;
            return;
        }
        cVec dir(ship.m_Target - ship.m_Pos);
        f32 length = sqrtf(dir.magnitudeSq());
        if (length < 5.0f) {
            ship.m_pUFO->m_IsRetire = 1;
            ship.m_IsTarget = 0;
            ship.m_Alpha = limit2(length / 5.0f, 0.0f, 1.0f);
            if (length < 0.2f) {
                ship.m_State = STATE_WAIT;
                ship.m_Alpha = 0.0f;
                ship.m_Timer = (int)frand(45.0f, 90.0f);
            }
        } else {
            ship.m_Alpha += (1.0f - ship.m_Alpha) * 0.1f;
        }
        Quaternion rot;
        rot.SetVectorRotation(cVec(*(const cVec *)V0011), dir.normalize());
        rot.GetEulerXYZ(ship.m_Rot);
        ship.m_Rot.y = -ship.m_Rot.y;
        ship.m_Pos += dir.normalize() * ship.m_Speed;
    }
    static void StateFire(Ship &ship) {}
    static void StateWait(Ship &ship) {
        if (--ship.m_Timer <= 0) {
            ship.m_MoveNum++;
            if (ship.m_MoveNum < 6) {
                ship.setNextTarget();
                ship.m_State = STATE_MOVE;
                ship.m_IsTarget = 1;
                ship.m_Alpha = 0.0f;
                ship.m_pUFO->m_ShipZ = ship.m_Pos.z;
                if (ship.m_MoveNum == 3 || ship.m_MoveNum == 5) {
                    ship.m_pUFO->start();
                }
            } else {
                ship.m_IsEnd = 1;
                ship.m_State = STATE_END;
            }
        }
    }
    static void StateToPlayer(Ship &ship) {
        cVec dir(ship.m_Target - ship.m_Pos);
        f32 length = sqrtf(dir.magnitudeSq());
        ship.m_Alpha += (1.0f - ship.m_Alpha) * 0.1f;
        if (length < 0.5f) {
            ship.m_Pos = ship.m_Target;
            ship.m_State = STATE_END;
        }
        ship.m_Pos += dir.normalize() * ship.m_Speed;
    }
    static void StateEnd(Ship &ship) {}
    static void StateSinking(Ship &ship) {
        ship.m_Alpha = maxF(ship.m_Alpha - 0.015f, 0.0f);
        ship.m_Pos.x += (ship.m_Timer & 1) ? -1.0f : 1.0f;
        ship.m_Pos.y -= 0.05f;
        if (--ship.m_Timer <= 0) {
            ship.m_IsEnd = 1;
            ship.m_State = STATE_END;
            ship.m_IsSunk = 1;
        }
    }

    static const f32 ShipSize;
    static void (*const StateFunctions[])(Ship &);

    cObj *m_pParts[PARTS_NUM]; /* 0x00 */
    Ship m_Ship;               /* 0x20 */
    /* size 0xB0 */
};

const f32 EnemyShip::ShipSize = 0.35f;
void (*const EnemyShip::StateFunctions[])(EnemyShip::Ship &) = {StartWait, GameStartWait, StateMove, StateFire, StateWait, StateToPlayer, StateEnd, StateSinking};

/* the mark where a shell would hit */
class Site {
public:
    enum { WORK_NUM = 3 };

    Site(cIDBase *id) {
        m_pWork[0] = id->getIDWork(5);
        m_pWork[1] = id->getIDWork(6);
        m_pWork[2] = id->getIDWork(7);
        m_AlphaRate = m_pWork[0]->m_Color.c.a * 0.0078125f;
        m_ScaleSpeed = TargetScaleVector;
        m_TargetScale = 1.0f;
        m_Scale = 1.0f;
        SetView(true);
    }
    void SetView(bool isView) {
        if (isView) {
            m_pWork[0]->show();
        } else {
            m_pWork[0]->hide();
        }
    }
    void move(const cVec &pos, f32 rate) {
        m_TargetScale = limit2((pos.z - 20.0f) / 30.0f + 0.6f, 0.1f, 1.0f) * rate;
        Sce()->debugPrint("z:%1.3f", pos.z);
        m_pWork[0]->m_X = pos.x;
        m_pWork[0]->m_Y = pos.y;
        m_pWork[0]->m_ScaleX = m_Scale;
        m_pWork[0]->m_ScaleY = m_Scale;
        m_Scale += m_ScaleSpeed;
        if (m_Scale - m_TargetScale < -0.2f) {
            m_ScaleSpeed = TargetScaleVector;
        }
        if (m_Scale - m_TargetScale >= 0.0f) {
            m_ScaleSpeed = -TargetScaleVector;
        }
        int alpha = (int)(m_AlphaRate * m_Scale * 128.0f);
        m_pWork[0]->m_Color.c.a = min(max(0, alpha), 128);
        alpha = (int)(m_Scale * 128.0f);
        m_pWork[1]->m_Color.c.a = m_pWork[2]->m_Color.c.a = min(max(0, alpha), 128);
    }

    static const f32 TargetScaleVector;

    cIDWork *m_pWork[WORK_NUM]; /* 0x00 */
    f32 m_TargetScale;          /* 0x0C */
    f32 m_Scale;                /* 0x10 */
    f32 m_ScaleSpeed;           /* 0x14 */
    f32 m_AlphaRate;            /* 0x18 */
    /* size 0x1C */
};

const f32 Site::TargetScaleVector = 0.05f;

/* the parts of the screen with the hits and the gold. GUESS: the name */
class CannonPanel {
public:
    enum {
        WORK_DAMAGE_BACK,   /* what is there while the game runs */
        WORK_DAMAGE_BACK2,
        WORK_DAMAGE1,       /* one digit */
        WORK_DAMAGE2,       /* two digits */
        WORK_HIT_GOLD,      /* for one hit */
        WORK_HIT_NUM,
        WORK_HIT_TOTAL,
        WORK_UFO_GOLD,
        WORK_CLEAR_GOLD,
        WORK_TOTAL,
        WORK_HIT_TEXT,
        WORK_UFO_TEXT,
        WORK_CLEAR_TEXT,
        WORK_TOTAL_TEXT,
        WORK_CLEAR,         /* the ship is sunk */
        WORK_NUM
    };

    CannonPanel(cIDBase *id) {
        m_pWork[WORK_DAMAGE_BACK] = id->getIDWork(9);
        m_pWork[WORK_DAMAGE_BACK2] = id->getIDWork(33);
        m_pWork[WORK_DAMAGE1] = id->getIDWork(2);
        m_pWork[WORK_DAMAGE2] = id->getIDWork(3);
        m_pWork[WORK_HIT_GOLD] = id->getIDWork(18);
        m_pWork[WORK_HIT_NUM] = id->getIDWork(20);
        m_pWork[WORK_HIT_TOTAL] = id->getIDWork(24);
        m_pWork[WORK_UFO_GOLD] = id->getIDWork(25);
        m_pWork[WORK_CLEAR_GOLD] = id->getIDWork(26);
        m_pWork[WORK_TOTAL] = id->getIDWork(27);
        m_pWork[WORK_HIT_TEXT] = id->getIDWork(13);
        m_pWork[WORK_HIT_TEXT]->m_MessageNo = 0x1002;
        m_pWork[WORK_UFO_TEXT] = id->getIDWork(32);
        m_pWork[WORK_CLEAR_TEXT] = id->getIDWork(11);
        m_pWork[WORK_CLEAR_TEXT]->m_MessageNo = 0x1003;
        m_pWork[WORK_TOTAL_TEXT] = id->getIDWork(10);
        m_pWork[WORK_TOTAL_TEXT]->m_MessageNo = 0x1004;
        m_pWork[WORK_CLEAR] = id->getIDWork(8);
    }
    void show(int no) { m_pWork[no]->show(); }
    void hide(int no) { m_pWork[no]->hide(); }
    void setAlpha(int no, int alpha) { m_pWork[no]->m_Color.c.a = alpha; }
    void setNumber(int no, int number) { m_pWork[no]->m_Number = number; }
    void showBack() {
        m_pWork[WORK_DAMAGE_BACK]->show();
        m_pWork[WORK_DAMAGE_BACK2]->show();
        m_pWork[WORK_DAMAGE_BACK2]->m_Color.c.a = 0;
    }
    void hideGold() {
        m_pWork[WORK_HIT_TEXT]->hide();
        m_pWork[WORK_HIT_TOTAL]->hide();
        m_pWork[WORK_HIT_GOLD]->hide();
        m_pWork[WORK_HIT_NUM]->hide();
        m_pWork[WORK_UFO_TEXT]->hide();
        m_pWork[WORK_UFO_GOLD]->hide();
        m_pWork[WORK_CLEAR_TEXT]->hide();
        m_pWork[WORK_CLEAR_GOLD]->hide();
        m_pWork[WORK_TOTAL_TEXT]->hide();
        m_pWork[WORK_TOTAL]->hide();
    }
    void startHit(int hitGold) {
        m_pWork[WORK_HIT_TEXT]->show();
        m_pWork[WORK_HIT_TOTAL]->show();
        m_pWork[WORK_HIT_GOLD]->show();
        m_pWork[WORK_HIT_NUM]->show();
        m_pWork[WORK_HIT_GOLD]->m_Number = hitGold;
        m_pWork[WORK_HIT_NUM]->m_Number = 0;
        m_pWork[WORK_HIT_TOTAL]->m_Number = 0;
    }
    void setHit(int value, int gold) {
        m_pWork[WORK_HIT_NUM]->m_Number = value;
        m_pWork[WORK_HIT_TOTAL]->m_Number = gold;
    }
    void startUFO() {
        m_pWork[WORK_UFO_TEXT]->show();
        m_pWork[WORK_UFO_GOLD]->show();
        m_pWork[WORK_UFO_GOLD]->m_Number = 0;
    }
    void startShip(int shipGold) {
        m_pWork[WORK_CLEAR_TEXT]->show();
        m_pWork[WORK_CLEAR_GOLD]->show();
        m_pWork[WORK_CLEAR_GOLD]->m_Number = shipGold;
    }
    void startTotal() {
        m_pWork[WORK_TOTAL_TEXT]->show();
        m_pWork[WORK_TOTAL]->show();
        m_pWork[WORK_TOTAL]->m_Number = 0;
    }
    void setClear(int alpha, f32 scale) {
        m_pWork[WORK_CLEAR]->m_Color.c.a = alpha;
        m_pWork[WORK_CLEAR]->m_ScaleX = m_pWork[WORK_CLEAR]->m_ScaleY = scale;
    }
    void hideClear() { m_pWork[WORK_CLEAR]->hide(); }
    void setUFO(int gold) { m_pWork[WORK_UFO_GOLD]->m_Number = gold; }
    void setTotal(int gold) { m_pWork[WORK_TOTAL]->m_Number = gold; }
    void setScale(int no, f32 scale) {
        m_pWork[no]->m_ScaleX = scale;
        m_pWork[no]->m_ScaleY = scale;
    }
    void setDamage(int damage) {
        if (damage < 10) {
            m_pWork[WORK_DAMAGE1]->show();
            m_pWork[WORK_DAMAGE2]->hide();
            m_pWork[WORK_DAMAGE1]->m_Number = damage;
        } else {
            m_pWork[WORK_DAMAGE1]->hide();
            m_pWork[WORK_DAMAGE2]->show();
            m_pWork[WORK_DAMAGE2]->m_Number = damage;
        }
    }
    void hideAll() {
        m_pWork[WORK_DAMAGE_BACK]->hide();
        m_pWork[WORK_DAMAGE_BACK2]->hide();
        m_pWork[WORK_CLEAR]->hide();
    }

    cIDWork *m_pWork[WORK_NUM]; /* 0x00 */
};

/* where the player goes on for the fight with the bosses */
static cVec BossRoomPos = cVec(-2.09f, 1.49f, 2.42f);
static cVec BossRoomAng = cVec(0.0f, 0.15707964f, 0.0f);

class cR501 {
public:
    enum {
        LAYER_NUM = 10,      /* the layers of the sea, 1 to 10 */
        LAYER_PIECE_NUM = 16,
        SKY_NUM = 10,
        BOSS_SHIP_NUM = 4
    };
    enum {
        ID_DATA_CANNON = 24 /* eIdData of the file */
    };
    enum eState {
        STATE_GAME,
        STATE_JUMP, /* the ship is empty: the room begins again for the bosses */
        STATE_JUMP_WAIT,
        STATE_BOSS
    };

    /* in the table of the enemies */
    enum { NO_END = 0xFE, NO_GROUP_END = 0xFF };

    cR501();
    /* the ones that are static are tasks */
    static void EnemyShipTask(cR501 *room);
    static void UFOTask(cR501 *room);
    static void CannonTask(cR501 *room);
    void Move();
    static void EventTask(cR501 *room);
    void MakeBoss1();
    void MakeBoss2();
    static void EmControlTask(cR501 *room);
    static void BossControlTask();
    static int NumberEm();  /* the enemies that live */
    static int NumberNpc(); /* the others that live */
    static void VillagerTask(cR501 *room);
    void MoveScroll();
    /* the scenery follows the ship of the scene. GUESS: the name */
    void moveScrollEvent() {
        cObjBase *ship = Event.getObjPtr(OBJ_ID_EM17, 1);
        if (ship) {
            for (int i = 0; i < BOSS_SHIP_NUM && m_pBossShip[i]; i++) {
                m_pBossShip[i]->m_pPos->z = ship->m_pPos->z;
            }
            m_ScrollZ = ship->m_pPos->z;
            MoveScroll();
        }
    }

    enum { ROOM_FLAG_BOSS = 0x40000000 };

    static const f32 ShipSpeed;
    static const f32 ShipPitch1;
    static const f32 ShipPitch2;
    static const f32 ShipPitchSpeed;

    cObj *m_pLayer[LAYER_NUM][LAYER_PIECE_NUM]; /* 0x000 */
    cObj *m_pSky[SKY_NUM];                      /* 0x280 */
    cObj *m_pBossShip[BOSS_SHIP_NUM];           /* 0x2A8 */
    f32 m_LayerZ[LAYER_NUM];                    /* 0x2B8 */
    u16 field_0x2e0;                            /* 0x2E0 */
    f32 m_Pitch;                                /* 0x2E4 the ship goes up and down, in turns */
    cIDBase m_Id;                               /* 0x2F0 */
    int m_State;                                /* 0x340 eState */
    cOmBase *m_pShell[SHELL_NUM];               /* 0x344 */
    EnemyShip *m_pShip;                         /* 0x380 */
    UFO *m_pUFO;                                /* 0x384 */
    cOmBase *m_pUFOModel;                       /* 0x388 */
    u8 m_IsCannonEnd;                           /* 0x38C */
    int m_JumpTimer;                            /* 0x390 */
    f32 m_ScrollZ;                              /* 0x394 */
    u8 m_IsVillager;                            /* 0x398 the man can be spoken to */
    u8 m_IsFadeOut;                             /* 0x399 */
    /* size 0x3A0 */
};

static cR501 *pRoom;
inline cR501 *&Room() { return pRoom; }

class CannonGame {
public:
    enum eState {
        STATE_NEUTRAL,
        STATE_FIRE,
        STATE_NUM
    };

    /* GUESS: the name */
    struct Shell {
        Shell(const cVec &pos, const cVec &speed, cOmBase *obj) {
            m_pObj = obj;
            if (m_pObj) {
                m_pObj->setPos(pos);
            }
            m_Speed = speed;
            m_Life = 90;
            m_Delay = 10;
            m_IsDead = 0;
            m_IsHit = 0;
        }
        void move() {
            m_Speed.y += -0.02f;
            if (m_pObj) {
                *m_pObj->m_pPos += m_Speed;
                if (m_Delay <= 0) {
                    cVec hit;
                    AK_HIT_INFO *info;
                    if (ChkLine(m_pObj->m_PosOld, *m_pObj->m_pPos, &hit, 0, 7, 0, &info, 1, 0, 0, 0, 0, true)) {
                        m_IsDead = 1;
                        if (info->m_Flag & AK_HIT_INFO::FLAG_WATER) {
                            SetEffectPos(eEffDataType_0, (eEffId)0x55, 0, hit, 1.0f, -1);
                            Snd.SeCall(SE_BLK_2, 80, -1, -1, 0, 0);
                        } else {
                            SetEffectPos(eEffDataType_0, eEffId_12, 0, hit, 2.0f, -1);
                            Snd.SeCall(SE_BLK_0, 91, -1, -1, 0, 0);
                        }
                        *m_pObj->m_pPos = V0001;
                    }
                }
            }
            if (m_Delay > 0) {
                m_Delay--;
            }
            if (--m_Life <= 0) {
                m_IsDead = 1;
            }
        }
        bool isDead() const { return m_IsDead; }
        const cVec &getPos() const { return *m_pObj->m_pPos; }
        void kill() {
            if (m_pObj) {
                *m_pObj->m_pPos = V0001;
            }
            m_IsDead = 1;
        }

        cOmBase *m_pObj; /* 0x00 */
        cVec m_Speed; /* 0x10 */
        int m_Life;   /* 0x20 */
        u8 m_IsDead;  /* 0x24 */
        int m_Delay;  /* 0x28 frames until it can hit the scenery */
        u8 m_IsHit;   /* 0x2C */
        /* size 0x30 */
    };

    struct Cannon {
        Cannon() {
            m_Yaw = 0.0f;
            m_Pitch = CannonInitialPitch;
            m_State = STATE_NEUTRAL;
            m_Wait = 5;
            m_Reload = 5;
            for (int i = 0; i < SHELL_NUM; i++) {
                m_pShell[i] = 0;
            }
            m_ShakeCount = 0;
        }
        ~Cannon() {
            for (int i = 0; i < SHELL_NUM; i++) {
                if (m_pShell[i]) {
                    delete m_pShell[i];
                }
            }
        }
        cVec getShellSpeed() const {
            cVec speed;
            VecRotVec(speed, cVec(*(const cVec *)V0011), cVec(m_Pitch, m_Yaw, 0.0f), 4);
            speed *= 3.8f;
            return speed;
        }

        int m_State;                /* 0x00 eState */
        f32 m_Pitch;                /* 0x04 */
        f32 m_PitchSpeed;           /* 0x08 */
        f32 m_Yaw;                  /* 0x0C */
        f32 m_YawSpeed;             /* 0x10 */
        int m_Wait;                 /* 0x14 frames that it does not move */
        int m_Reload;               /* 0x18 frames until the next shot */
        Shell *m_pShell[SHELL_NUM]; /* 0x1C */
        u8 m_ShakeCount;            /* 0x58 0: the picture stands still */
        /* size 0x5C */
    };

    /* the way of a shell. GUESS: the name */
    struct Flight {
        Flight(const cVec &pos, const cVec &speed) : m_Pos(pos), m_Speed(speed) {}

        cVec m_Pos;    /* 0x00 */
        cVec m_Speed;  /* 0x10 */
        cVec m_PosOld; /* 0x20 */
    };

    CannonGame(EnemyShip *ship, UFO *ufo, cIDBase *id) : m_Site(id), m_Panel(id) {
        m_pCannon = scrArray.SearchScroll("Cannon");
        m_pBase = scrArray.SearchScroll("dai");
        m_pCannon->setRotationOrder(4);
        m_pShip = ship;
        ship->m_Ship.m_State = EnemyShip::STATE_GAME_START_WAIT;
        ship->m_Ship.m_IsTarget = 1;
        ship->m_Ship.m_Timer = 90;
        m_pUFO = ufo;
        m_HitTimer = -1;
        m_IsFadeOut = 0;
        m_pId = id;
        m_pHitWork = id->getIDWork(0);
        m_pHitWork->hideFamily();
    }
    void exec() {
        if (m_pCannon && m_pBase) {
            Snd.SetBgmState(BGM_STATE_3);
            setgamecamera();
            game();
            Snd.SetBgmState(BGM_STATE_0);
            result();
            if (!m_pShip->m_Ship.isLost()) {
                m_pShip->leave();
            }
        }
    }
    static Flight makeFlight(const cVec &speed) { return Flight(CannonPosition, speed); }
    cVec getHitPos(const cVec &speed, f32 z) const {
        Flight flight(makeFlight(speed));
        while (1) {
            bool isBehind = flight.m_Pos.z - z >= 0.0f;
            bool isBehindOld = flight.m_PosOld.z - z >= 0.0f;
            if (isBehind != isBehindOld || fabsf(flight.m_Pos.z) >= 300.0f) {
                break;
            }
            flight.m_PosOld = flight.m_Pos;
            flight.m_Speed.y += -0.02f;
            flight.m_Pos += flight.m_Speed;
        }
        return flight.m_Pos;
    }
    /* the word that jumps up when something was hit */
    void checkHit(Shell *shell) {
        if (!shell->m_IsHit) {
            if (m_pShip->isHit(shell->getPos())) {
                SetEffectPos(eEffDataType_0, eEffId_12, 0, shell->getPos(), 2.0f, -1);
                Snd.SeCall(SE_BLK_0, 91, -1, -1, 0, 0);
                m_pShip->m_Ship.addDamage();
                if (m_pShip->m_Ship.m_Damage >= DAMAGE_MAX) {
                    m_pShip->sink();
                }
                shell->m_IsHit = 1;
                shell->kill();
                m_HitTimer = 0;
            }
        }
        if (!shell->m_IsHit) {
            if (m_pUFO->isHit(shell->getPos())) {
                SetEffectPos(eEffDataType_0, eEffId_12, 0, shell->getPos(), 2.0f, -1);
                Snd.SeCall(SE_BLK_0, 91, -1, -1, 0, 0);
                m_pUFO->addDamage();
                m_pUFO->damage();
                shell->m_IsHit = 1;
                shell->kill();
                m_HitTimer = 0;
            }
        }
    }
    void moveShell() {
        for (int i = 0; i < SHELL_NUM; i++) {
            if (m_Cannon.m_pShell[i]) {
                m_Cannon.m_pShell[i]->move();
                Shell *shell = m_Cannon.m_pShell[i];
                if (shell->isDead()) {
                    delete shell;
                    m_Cannon.m_pShell[i] = 0;
                } else {
                    checkHit(shell);
                }
            }
        }
    }
    /* the stick turns the cannon, a button fires it */
    static void StateNeutral(Cannon &cannon) {
        f32 x = (Sys.m_Pad[0].m_RawLx - 128.0f) * 0.0078125f;
        f32 y = (Sys.m_Pad[0].m_RawLy - 128.0f) * 0.0078125f;
        if (fpuAbs(y) < 0.25f) {
            y = 0.0f;
        }
        if (fpuAbs(x) < 0.25f) {
            x = 0.0f;
        }
        if (cannon.m_Wait > 0) {
            cannon.m_Wait--;
            return;
        }
        if (cannon.m_Reload > 0) {
            cannon.m_Reload--;
        }
        if (CoreSave.getGameLevel() < 4) {
            cannon.m_PitchSpeed -= y * CannonPitchSpeed;
            cannon.m_YawSpeed += x * CannonYawSpeed;
            cannon.m_Pitch += cannon.m_PitchSpeed;
            cannon.m_Yaw += cannon.m_YawSpeed;
            cannon.m_PitchSpeed *= CannonPitchSpeedFriction;
            cannon.m_YawSpeed *= CannonYawSpeedFriction;
        } else {
            cannon.m_PitchSpeed -= y * CannonPitchSpeed5;
            cannon.m_YawSpeed += x * CannonYawSpeed5;
            cannon.m_Pitch += cannon.m_PitchSpeed;
            cannon.m_Yaw += cannon.m_YawSpeed;
            cannon.m_PitchSpeed *= CannonPitchSpeedFriction5;
            cannon.m_YawSpeed *= CannonYawSpeedFriction5;
        }
        cannon.m_Pitch = limit2(cannon.m_Pitch, -20.0f * (PI / 180.0f), -3.0f * (PI / 180.0f));
        cannon.m_Yaw = limit2(cannon.m_Yaw, -20.0f * (PI / 180.0f), 20.0f * (PI / 180.0f));
        if (cannon.m_Reload <= 0 && (Sys.m_Pad[0].m_Push & (PAD_TRIANGLE | PAD_CIRCLE | PAD_CROSS | PAD_SQUARE))) {
            int i;
            for (i = 0; i < SHELL_NUM; i++) {
                if (!cannon.m_pShell[i]) {
                    break;
                }
            }
            if (i < SHELL_NUM) {
                Snd.SeCall(SE_BLK_0, 260, -1, -1, 0, 0);
                cannon.m_Wait = 1;
                cannon.m_Reload = 35;
                cannon.m_pShell[i] = new Shell(CannonPosition, cannon.getShellSpeed(), pRoom->m_pShell[i]);
                cannon.m_ShakeCount = 1;
            }
        }
    }
    static void StateFire(Cannon &cannon) {}
    void setgamecamera() {
        CamManager.setSubScrCamera(0);
        cCamera &cam = CamManager.m_SubScrCamera;
        cam.m_Pos = CameraTranslation;
        cam.m_Target = CameraTarget;
        cam.m_Rot = cam.calcRotation(cam.m_Pos, cam.m_Target);
    }
    void game() {
        cCamera &cam = getSubCam(CamManager);
        m_Panel.hideAll();
        while (!m_pShip->m_Ship.m_IsEnd) {
            if (isInRange(m_Cannon.m_State, 0, STATE_NUM)) {
                StateFunctions[m_Cannon.m_State](m_Cannon);
            }
            m_pBase->m_Rot.y = Adjust_theta(m_Cannon.m_Yaw);
            m_pCannon->m_Rot.y = Adjust_theta(m_Cannon.m_Yaw);
            m_pCannon->m_Rot.x = Adjust_theta(m_Cannon.m_Pitch);
            m_pBase->calcParts();
            m_pCannon->calcParts();
            moveShell();
            {
                cVec pos(getHitPos(m_Cannon.getShellSpeed(), m_pShip->m_Ship.WorldPosition().z));
                pos *= CamWork()->m_ScreenMtx;
                pos *= 1.0f / pos.w;
                pos.x = pos.x - 2048.0f + DISPLAY_W / 2;
                pos.y = pos.y - 2048.0f + DISPLAY_H / 2;
                m_Site.move(pos, m_pShip->m_Ship.m_IsTarget ? 1.0f : 0.0f);
            }
            if (m_Cannon.m_ShakeCount) {
                f32 x = capVu0Sin(getTurnAngle(m_Cannon.m_ShakeCount / 15.0f)) * (m_Cannon.m_ShakeCount / 15.0f) * 0.3f;
                f32 y = capVu0Sin(getTurnAngle(m_Cannon.m_ShakeCount / 5.0f)) * (m_Cannon.m_ShakeCount / 15.0f) * 0.15f;
                cam.m_Pos = CameraTranslation + cVec(x, y, 0.0f);
                cam.m_Target = CameraTarget + cVec(x, y, 0.0f);
                m_Cannon.m_ShakeCount++;
                if (m_Cannon.m_ShakeCount >= 15) {
                    m_Cannon.m_ShakeCount = 0;
                }
            }
            if (m_HitTimer == 0) {
                m_pHitWork->showFamily();
                m_pHitWork->m_Color.c.a = minInt(128, 255);
                m_pHitWork->m_X = DisplayW() * 0.5f;
                m_pHitWork->m_Y = DisplayH() * 0.45f;
                m_HitSpeed = -3.5f;
                m_HitY = 0.0f;
                m_HitTimer++;
            } else if (m_HitTimer > 0) {
                f32 size = max(0.0f, (30 - m_HitTimer) / 30.0f * 7.0f);
                m_pHitWork->m_Color.c.a = (int)(getBetween(0.0f, m_pHitWork->m_Color.c.a * 0.0078125f, 0.78f) * 128.0f);
                m_pHitWork->m_X = DISPLAY_W * 0.5f + capVu0Sin(Adjust_theta(m_HitTimer * 456 * (PI / 180.0f))) * size;
                m_pHitWork->m_Y = DISPLAY_H * 0.45f + m_HitY + capVu0Cos(Adjust_theta(m_HitTimer * 234 * (PI / 180.0f))) * size;
                m_HitY += m_HitSpeed;
                m_HitSpeed = getBetween(0.0f, m_HitSpeed, 0.88f);
                m_HitTimer++;
                if (m_HitTimer >= 60) {
                    m_HitTimer = -1;
                    m_pHitWork->hideFamily();
                }
            }
            m_Panel.setDamage(m_pShip->m_Ship.m_Damage);
            m_pId->move();
            m_pId->trans();
            Sce()->sleep(1);
        }
        m_pUFO->m_IsRetire = 1;
        for (int i = 0; i < SHELL_NUM; i++) {
            if (m_Cannon.m_pShell[i]) {
                m_Cannon.m_pShell[i]->kill();
                delete m_Cannon.m_pShell[i];
                m_Cannon.m_pShell[i] = 0;
            }
        }
    }
    /* the panel with the gold for each hit, for the UFO and for the ship */
    void result() {
        enum {
            STEP_START,
            STEP_CLEAR_START, /* the ship is sunk: the word for it comes and goes */
            STEP_CLEAR_IN,
            STEP_CLEAR_OUT_START,
            STEP_CLEAR_OUT,
            STEP_FADE_IN,
            STEP_HIT_START,
            STEP_HIT,
            STEP_HIT_WAIT_START,
            STEP_HIT_WAIT,
            STEP_UFO_START,
            STEP_UFO,
            STEP_UFO_WAIT_START,
            STEP_UFO_WAIT,
            STEP_SHIP_START,
            STEP_SHIP,
            STEP_TOTAL_START,
            STEP_TOTAL,
            STEP_KEY_START,
            STEP_KEY
        };
        int hitGold = 0;
        int ufoGold = 0;
        int shipGold = 0;

        m_Site.SetView(false);
        bool isUFO = m_pUFO->m_Damage >= UFO_HIT_NUM;
        int hitNum = min(max(0, m_pShip->m_Ship.m_Damage), DAMAGE_MAX);
        if (CoreSave.getGameLevel() < 2) {
            hitGold = 100;
            ufoGold = 2000;
            shipGold = 1000;
        } else if (CoreSave.getGameLevel() == 2) {
            hitGold = 100;
            ufoGold = 4000;
            shipGold = 2000;
        } else if (CoreSave.getGameLevel() == 3) {
            hitGold = 100;
            ufoGold = 10000;
            shipGold = 5000;
        } else if (CoreSave.getGameLevel() >= 4) {
            hitGold = 300;
            ufoGold = 20000;
            shipGold = 10000;
        }
        int ufo = ufoGold * isUFO;
        if (!m_pShip->m_Ship.m_IsLost) {
            shipGold = 0;
        }
        int total = hitGold * hitNum + ufo + shipGold;
        int value = 0;
        int timer = 0;
        int isFade = 0;
        int step = m_pShip->m_Ship.m_IsLost == true ? STEP_CLEAR_START : STEP_START;
        while (1) {
            bool isEnd = false;
            bool isPush = (Sys.m_Pad[0].m_Push & (PAD_TRIANGLE | PAD_CIRCLE | PAD_CROSS | PAD_SQUARE)) != 0;
            switch (step) {
            case STEP_CLEAR_START:
                m_Panel.show(CannonPanel::WORK_CLEAR);
                timer = 60;
                value = 0;
                step = STEP_CLEAR_IN;
            case STEP_CLEAR_IN:
                value = getBetween(value, 128, 85, 100);
                m_Panel.setAlpha(CannonPanel::WORK_CLEAR, value);
                timer--;
                if (timer <= 0) {
                    step = STEP_CLEAR_OUT_START;
                }
                break;
            case STEP_CLEAR_OUT_START:
                timer = 60;
                value = 0;
                step = STEP_CLEAR_OUT;
            case STEP_CLEAR_OUT:
                value += 6;
                m_Panel.setClear(limitInt(128 - value, 0, 128), value / 320.0f + 1.0f);
                timer--;
                if (timer <= 0) {
                    step = STEP_START;
                    m_Panel.hideClear();
                }
                break;
            case STEP_START:
                m_Panel.showBack();
                value = 0;
                step = STEP_FADE_IN;
                m_Panel.hideGold();
            case STEP_FADE_IN:
                value += 4;
                m_Panel.setAlpha(CannonPanel::WORK_DAMAGE_BACK2, value);
                if (value >= 128) {
                    step = STEP_HIT_START;
                }
                break;
            case STEP_HIT_START:
                value = 0;
                timer = 1;
                step = STEP_HIT;
                m_Panel.startHit(hitGold);
            case STEP_HIT:
                timer--;
                if (timer <= 0) {
                    timer = 2;
                    if (value < hitNum) {
                        value++;
                        m_Panel.setHit(value, hitGold * value);
                    } else {
                        step = STEP_HIT_WAIT_START;
                    }
                }
                break;
            case STEP_HIT_WAIT_START:
                timer = 30;
                step = STEP_HIT_WAIT;
            case STEP_HIT_WAIT:
                timer--;
                if (timer <= 0) {
                    step = STEP_UFO_START;
                }
                break;
            case STEP_UFO_START:
                value = 0;
                timer = 30;
                step = STEP_UFO;
                m_Panel.startUFO();
            case STEP_UFO:
                value = getBetween(value, ufo, 800, 1000);
                m_Panel.setUFO(value);
                timer--;
                if (timer <= 0) {
                    step = STEP_UFO_WAIT_START;
                    m_Panel.setUFO(ufo);
                }
                break;
            case STEP_UFO_WAIT_START:
                timer = 30;
                step = STEP_UFO_WAIT;
            case STEP_UFO_WAIT:
                timer--;
                if (timer <= 0) {
                    step = STEP_SHIP_START;
                }
                break;
            case STEP_SHIP_START:
                timer = 30;
                step = STEP_SHIP;
                m_Panel.startShip(shipGold);
            case STEP_SHIP:
                timer--;
                if (timer <= 0) {
                    step = STEP_TOTAL_START;
                }
                break;
            case STEP_TOTAL_START:
                value = 0;
                timer = 30;
                step = STEP_TOTAL;
                m_Panel.startTotal();
            case STEP_TOTAL:
                value = getBetween(value, total, 80, 100);
                m_Panel.setTotal(value);
                timer--;
                if (timer <= 0) {
                    step = STEP_KEY_START;
                    m_Panel.setTotal(total);
                }
                break;
            case STEP_KEY_START:
                timer = 90;
                step = STEP_KEY;
            case STEP_KEY:
                if (isPush) {
                    if (m_pShip->m_Ship.m_IsLost == true) {
                        isFade = 1;
                        Fade.start(0, FADE_NO_ZTEST | FADE_KEEP, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
                    }
                    isEnd = true;
                }
                break;
            }
            if (isEnd) {
                break;
            }
            m_pId->move();
            m_pId->trans();
            Sce()->sleep(1);
        }
        while (isFade == 1) {
            if (Fade.isEnd()) {
                m_IsFadeOut = 1;
                break;
            }
            Sce()->sleep(1);
        }
        CoreSave.addGold(CoreSave.getClearNum() ? total * 2 : total, false);
    }

    static void (*const StateFunctions[])(Cannon &);
    static const f32 CannonInitialPitch;
    static const f32 CannonPitchSpeed;
    static const f32 CannonYawSpeed;
    static const f32 CannonPitchSpeedFriction;
    static const f32 CannonYawSpeedFriction;
    /* for the levels 4 and 5 */
    static const f32 CannonPitchSpeed5;
    static const f32 CannonYawSpeed5;
    static const f32 CannonPitchSpeedFriction5;
    static const f32 CannonYawSpeedFriction5;
    static const cVec CameraTranslation;
    static const cVec CameraTarget;
    static const cVec CannonPosition;

    cObj *m_pBase;       /* 0x00 */
    cObj *m_pCannon;     /* 0x04 */
    Cannon m_Cannon;     /* 0x08 */
    EnemyShip *m_pShip;  /* 0x64 */
    UFO *m_pUFO;         /* 0x68 */
    int m_HitTimer;      /* 0x6C -1: nothing was hit */
    u8 m_IsFadeOut;      /* 0x70 the picture is dark after the result */
    Site m_Site;         /* 0x74 */
    CannonPanel m_Panel; /* 0x90 */
    cIDBase *m_pId;      /* 0xCC */
    cIDWork *m_pHitWork; /* 0xD0 */
    f32 m_HitSpeed;      /* 0xD4 */
    f32 m_HitY;          /* 0xD8 */
    /* size 0xDC */
};

void (*const CannonGame::StateFunctions[])(CannonGame::Cannon &) = {StateNeutral, StateFire};
const f32 CannonGame::CannonInitialPitch = -3.0f * (PI / 180.0f);
const f32 CannonGame::CannonPitchSpeed = 0.07f * (PI / 180.0f);
const f32 CannonGame::CannonYawSpeed = 0.08f * (PI / 180.0f);
const f32 CannonGame::CannonPitchSpeedFriction = 0.8f;
const f32 CannonGame::CannonYawSpeedFriction = 0.8f;
const f32 CannonGame::CannonPitchSpeed5 = 0.05f * (PI / 180.0f);
const f32 CannonGame::CannonYawSpeed5 = 0.06f * (PI / 180.0f);
const f32 CannonGame::CannonPitchSpeedFriction5 = 0.92f;
const f32 CannonGame::CannonYawSpeedFriction5 = 0.92f;
const cVec CannonGame::CameraTranslation = cVec(0.0f, 5.33f, 24.32f);
const cVec CannonGame::CameraTarget = cVec(0.0f, 5.32f, 34.77f);
const cVec CannonGame::CannonPosition = cVec(0.0f, 4.52f, 26.27f);

const f32 cR501::ShipSpeed = 0.11f;
const f32 cR501::ShipPitch1 = 0.9f;
const f32 cR501::ShipPitch2 = 0.3f;
const f32 cR501::ShipPitchSpeed = 0.002f;

void R501Init() {
    pRoom = new cR501;
    getCockpit()->m_MiddleBoss.roomInit();
}

void R501Move() {
    if (pRoom) {
        pRoom->Move();
    }
}

cR501::cR501() {
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BOSS) {
        m_State = STATE_BOSS;
    } else {
        m_State = STATE_GAME;
    }
    field_0x2e0 = 0xFFFF;
    memset(m_pLayer, 0, sizeof(m_pLayer));
    memset(m_pSky, 0, sizeof(m_pSky));
    memset(m_pBossShip, 0, sizeof(m_pBossShip));
    m_Pitch = 0.0f;
    for (int i = 0; i < SHELL_NUM; i++) {
        m_pShell[i] = (cOmBase *)CreateObj(OBJ_ID_OMB2, OBJ_ID_NONE);
        if (m_pShell[i]) {
            m_pShell[i]->Initialize();
            m_pShell[i]->setPos(cVec(*(const cVec *)V0001));
            m_pShell[i]->m_FadeFar = 5000;
        }
    }
    m_pUFOModel = (cOmBase *)CreateObj(OBJ_ID_OL27, OBJ_ID_NONE);
    if (m_pUFOModel) {
        m_pUFOModel->Initialize();
        m_pUFOModel->setPos(cVec(*(const cVec *)V0001));
        m_pUFOModel->m_FadeFar = 5000;
        m_pUFOModel->m_ModelFlag |= 2;
    }
    m_pShip = 0;
    m_IsCannonEnd = 0;
    m_ScrollZ = 0.0f;
    bitOn(Sys.m_Flag5ec, 31);
    bitOn(Sys.m_Flag5ec, 30);
    {
        char path[64];
        void *pFile;
        getIDManager()->getLocalFileName(path, "idSt5Cannon", -1);
        Dvd.CheckWait(Dvd.ReadAlloc(path, &pFile, RoomHeap, DVD_ID_NONE, 0, 0, 0));
        IDSys->pManager->setIDData((eIdData)ID_DATA_CANNON, (u32 *)pFile);
    }
    m_Id.initialize((eIdData)ID_DATA_CANNON, (eIdNo)0);
    m_Id.restartAnim();
    for (int i = 0; i < LAYER_NUM; i++) {
        int num = 0;
        for (cObj **p = scrArray.m_pList->begin(); p < scrArray.m_pList->end(); p++) {
            if ((*p)->field_0x2fd == i + 1) {
                cObj *piece = *p;
                piece->m_FadeFar = 3500;
                piece->m_FadeWidth = 250;
                m_pLayer[i][num++] = piece;
                m_LayerZ[i] = ((objScroll *)piece)->m_pInfo->m_Pos[2];
                if (num == LAYER_PIECE_NUM) {
                    break;
                }
            }
        }
    }
    {
        int num = 0;
        for (cObj **p = scrArray.m_pList->begin(); p < scrArray.m_pList->end(); p++) {
            if ((*p)->field_0x2fd == 15) {
                m_pSky[num++] = *p;
                if (num == SKY_NUM) {
                    break;
                }
            }
        }
    }
    {
        int num = 0;
        for (cObj **p = scrArray.m_pList->begin(); p < scrArray.m_pList->end(); p++) {
            if ((*p)->field_0x2fd == 65) {
                m_pBossShip[num++] = *p;
                if (num == BOSS_SHIP_NUM) {
                    break;
                }
            }
        }
    }
    displayScrollLayer(65, false);
    displayScrollLayer(20, false);
    g_CollScr.SetCollEnable("High_WAL", false);
    Sce()->taskExec((void *)CannonTask, this, -1);
    g_CollScr.SetCollEnable("EmShWAL2", false);
    cObj *cannon = scrArray.SearchScroll("Cannon");
    cObj *base = scrArray.SearchScroll("dai");
    cannon->setRotationOrder(4);
    base->m_Rot.y = 0.0f;
    cannon->m_Rot.y = 0.0f;
    cannon->m_Rot.x = CannonGame::CannonInitialPitch;
    base->calcParts();
    cannon->calcParts();
    if (m_State == STATE_BOSS) {
        MakeBoss1();
        MakeBoss2();
        Sce()->taskExec(BossControlTask, -1);
    } else {
        int no = Sce()->taskExec((void *)EmControlTask, this, -1);
        Sce()->setTaskNoStop(no);
        no = Sce()->taskExec((void *)UFOTask, this, -1);
        Sce()->setTaskNoStop(no);
        no = Sce()->taskExec((void *)EnemyShipTask, this, -1);
        Sce()->setTaskNoStop(no);
        m_IsVillager = 1;
        Sce()->taskExec((void *)VillagerTask, this, -1);
    }
    m_IsFadeOut = 0;
}

void cR501::EnemyShipTask(cR501 *room) {
    EnemyShip ship(room->m_pUFO);
    ship.m_Ship.m_State = EnemyShip::STATE_START_WAIT;
    room->m_pShip = &ship;
    EnemyShip *p = &ship;
    while (1) {
        p->move();
        if (p->m_Ship.m_IsSunk) {
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->exit();
}

void cR501::UFOTask(cR501 *room) {
    UFO ufo(room->m_pUFOModel);
    Room()->m_pUFO = &ufo;
    UFO *p = &ufo;
    while (1) {
        p->update();
        Sce()->sleep(1);
    }
}

void cR501::CannonTask(cR501 *room) {
    cOm4f *lever = (cOm4f *)objbaseArray.SearchOM("Lever");
    if (!lever) {
        room->m_IsCannonEnd = 1;
        return;
    }
    lever->setOpenCloseRot(0.17453292f, -PI / 2.0f);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BOSS)) {
        while (!lever->isOpen()) {
            Sce()->sleep(1);
        }
        lever->setLock(true);
        if (!room->m_IsCannonEnd) {
            Sce()->startSoftEvent(SOFT_EVENT_0);
            CannonGame game(room->m_pShip, room->m_pUFO, &room->m_Id);
            game.exec();
            if (!game.m_IsFadeOut) {
                Sce()->endSoftEvent();
            }
            room->m_IsCannonEnd = 1;
            room->m_IsFadeOut = game.m_IsFadeOut;
        }
    } else {
        lever->setOpenFix();
        lever->setLock(true);
        room->m_IsCannonEnd = 1;
    }
    Sce()->exit();
}

void cR501::Move() {
    if (bitCk(&Sys.m_Flag5ec, 31)) {
        f32 rate = Sys.m_SpeedRate * scrArray.m_SpeedRate;
        m_Pitch = fpuFraction(m_Pitch + rate * ShipPitchSpeed);
        m_ScrollZ = fpuRemainder(m_ScrollZ - rate * ShipSpeed, 550.0f);
        MoveScroll();
    }
    if (m_State == STATE_JUMP) {
        if (m_IsFadeOut == 1) {
            Sce()->endSoftEvent();
        }
        MakeBoss1();
        Sce()->beginRoomJump(0x501, BossRoomPos, BossRoomAng.y, 0, m_IsFadeOut ? 0 : 0x80000002, 1);
        m_JumpTimer = 0;
        m_State = STATE_JUMP_WAIT;
    } else if (m_State == STATE_JUMP_WAIT) {
        m_JumpTimer++;
        if (m_JumpTimer >= 20) {
            MakeBoss2();
            Sce()->taskExec((void *)EventTask, this, -1);
            m_State = STATE_BOSS;
        }
    }
    Sce()->debugPrint("npc dead:%s", (CoreSave.m_pSave->m_Flag & 0x20000000) ? "true" : "false");
}

void cR501::EventTask(cR501 *room) {
    if (!bitCk(Sys.m_Flag58c, 0x35)) {
        Sce()->startSoftEvent(SOFT_EVENT_PLAY);
        bitOff(Sys.m_Flag5ec, 31);
        bitOff(Sys.m_Flag5ec, 30);
        Event.playStart(90);
        while (Event.isPlay()) {
            if (Event.isPlaying()) {
                room->moveScrollEvent();
            }
            Sce()->sleep(1);
        }
        bitOn(Sys.m_Flag5ec, 31);
        bitOn(Sys.m_Flag5ec, 30);
        Sce()->endSoftEvent();
    }
    Sce()->taskExec(BossControlTask, -1);
    Sce()->exit();
}

void cR501::MakeBoss1() {
    g_EmManage.ReleaseEmAll();
    g_EmdManager.clear();
    g_EmSet.rewriteDataSet(SearchData(Sys.m_pRoomData, "EMS", 1));
}

void cR501::MakeBoss2() {
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap em2(2);
    cEmWrap em3(3);
    g_EmSet.setEm(em0.m_No);
    g_EmSet.setEm(em1.m_No);
    g_EmSet.setEm(em2.m_No);
    g_EmSet.setEm(em3.m_No);
    em0.setGoto(cVec(0.0f, 1.5f, 0.0f), EM00_GOTO_2, 0, 999999.9f);
    em1.setGoto(cVec(0.0f, 1.5f, 0.0f), EM00_GOTO_2, 0, 999999.9f);
    em2.setGoto(cVec(0.0f, 1.5f, 0.0f), EM00_GOTO_2, 0, 999999.9f);
    em3.setGoto(cVec(0.0f, 1.5f, 0.0f), EM00_GOTO_2, 0, 999999.9f);
    ((pl00 *)Getplayer())->clearMotionCam(0, 1);
    g_CollScr.SetCollEnable("EmShWAL2", false);
    displayScrollLayer(80, false);
}

/* GUESS: the name */
inline bool isNotSame(const int &a, const int &b) { return a != b; }

void cR501::EmControlTask(cR501 *room) {
    /* the enemies that come one group after the other; the better the hits, the later it begins */
    static const int EmNo[] = {1, 2, 0, NO_GROUP_END, 4, 5, 3, NO_GROUP_END, 7, 8, 6, NO_GROUP_END,
                               10, 11, 9, NO_GROUP_END, 13, 14, 12, NO_GROUP_END, NO_END};

    while (1) {
        if (room->m_pShip && room->m_IsCannonEnd == 1) {
            EnemyShip::Ship &ship = room->m_pShip->m_Ship;
            if (ship.m_IsLeaving) {
                break;
            }
            if (ship.m_IsSunk) {
                break;
            }
        }
        Sce()->sleep(1);
    }
    room->m_IsVillager = 0;
    if (!room->m_pShip->m_Ship.m_IsLost) {
        Snd.SetBgmState(BGM_STATE_2);
        Sce()->startSoftEvent(SOFT_EVENT_0);
        Sce()->setCam("A01");
        if (room->m_pShip) {
            SetEffectParts((eEffDataType)1, (eEffId)1, room->m_pShip->m_pParts[0], -2, -room->m_pShip->m_Ship.m_Start.x,
                           -room->m_pShip->m_Ship.m_Start.y, -room->m_pShip->m_Ship.m_Start.z, 1.0f, -1);
        }
        Snd.SeCall(SE_BLK_2, 50, -1, -1, 0, 0);
        Sce()->sleep(30);
        Sce()->waitCam();
        Sce()->endSoftEvent();
        int no = 0;
        int group = 0;
        int rest = 0;
        int damage = room->m_pShip->m_Ship.m_Damage;
        if (damage >= 15) {
            group = 5;
            rest = damage - 15;
        } else if (damage >= 12) {
            group = 4;
            rest = damage - 12;
        } else if (damage >= 9) {
            group = 3;
            rest = damage - 9;
        } else if (damage >= 6) {
            group = 2;
            rest = damage - 6;
        } else if (damage >= 3) {
            group = 1;
            rest = damage - 3;
        } else if (damage > 0) {
            group = 0;
            rest = damage;
        }
        for (int i = 0; i < group; i++) {
            while (isNotSame(EmNo[no], NO_GROUP_END)) {
                no++;
            }
            no++;
        }
        no += rest;
        room->m_pShip->arrive();
        Sce()->startSoftEvent(SOFT_EVENT_0);
        cVec pos[3];
        for (int i = 0; isNotSame(EmNo[no + i], NO_GROUP_END); i++) {
            cEmWrap em(EmNo[no + i]);
            g_EmSet.setEm(em.m_No);
            pos[i] = em.getPos();
        }
        Sce()->setCam("A02");
        if (room->m_pShip) {
            KillEffect((eEffDataType)1, (eEffId)1, (eEspEraseMode)2);
        }
        while (!Sce()->isCamEnd()) {
            for (int i = 0; isNotSame(EmNo[no + i], NO_GROUP_END); i++) {
                cEmWrap wrap(EmNo[no + i]);
                cEmBase *em = g_EmManage.GetEm(wrap.m_No);
                cVec place(pos[i]);
                place.z += room->m_pShip->m_Ship.m_Pos.z;
                if (em) {
                    *em->m_pPos = place;
                }
            }
            Sce()->sleep(1);
        }
        Sce()->endSoftEvent();
        for (int i = 0; isNotSame(EmNo[no + i], NO_GROUP_END); i++) {
            cEmWrap em(EmNo[no + i]);
            g_EmSet.setEm(em.m_No);
            em.release();
        }
        if (room->m_pShip) {
            room->m_pShip->stop();
        }
        while (EmNo[no] != NO_END) {
            Sce()->waitEventStartOk();
            g_CollScr.SetCollEnable("EmShWAL2", false);
            Sce()->startSoftEvent(SOFT_EVENT_0);
            for (int i = 0; isNotSame(EmNo[no + i], NO_GROUP_END); i++) {
                cEmWrap em(EmNo[no + i]);
                g_EmSet.setEm(em.m_No);
                em.setGoto(cVec(0.0f, 1.5f, 0.0f), EM00_GOTO_2, 0, 999999.9f);
            }
            Sce()->setCam("A00");
            Sce()->waitCam();
            Sce()->endSoftEvent();
            for (; isNotSame(EmNo[no], NO_GROUP_END); no++) {
                cEmWrap em(EmNo[no]);
                em.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, 999999.9f);
            }
            g_CollScr.SetCollEnable("EmShWAL2", true);
            no++;
            int num;
            while ((num = NumberEm()) > 0) {
                Sce()->debugPrint("EmCtrl:wait em(%d)", num);
                Sce()->sleep(1);
            }
        }
        Sce()->sleep(30);
    }
    if (NumberNpc() > 0) {
        CoreSave.m_pSave->m_Flag &= ~0x20000000;
    } else {
        CoreSave.m_pSave->m_Flag |= 0x20000000;
    }
    room->m_State = STATE_JUMP;
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_BOSS;
    SaveManager()->setCheckPoint(true, &BossRoomPos, &BossRoomAng);
    Sce()->exit();
}

void cR501::BossControlTask() {
    cR501 *room = pRoom;
    displayScrollLayer(20, true);
    g_CollScr.SetCollEnable("High_WAL", true);
    Snd.SetBgmState(BGM_STATE_1);
    int num;
    while ((num = NumberEm()) > 0) {
        Sce()->debugPrint("EmCtrl:wait em(%d)", num);
        Sce()->sleep(1);
    }
    Sce()->sleep(45);
    Sce()->startSoftEvent(SOFT_EVENT_PLAY);
    Event.playStart(91);
    bitOff(Sys.m_Flag5ec, 31);
    bitOff(Sys.m_Flag5ec, 30);
    displayScrollLayer(20, false);
    g_CollScr.SetCollEnable("High_WAL", false);
    while (Event.isPlay()) {
        if (Event.isPlaying()) {
            room->moveScrollEvent();
        }
        Sce()->sleep(1);
    }
    Sce()->endSoftEvent();
    Sce()->beginRoomJump(0x503, cVec(-20.34f, 1.37f, -85.45f), -0.99483764f, 0, 0, 0);
    Sce()->exit();
}

inline bool isDevil(int id) {
    bool isOver = id >= OBJ_ID_DEVIL;
    return isOver && id < OBJ_ID_OM;
}

int cR501::NumberEm() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *em = p->m_pEm;
        if (em && isIdInRange(em->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(em->m_Id, OBJ_ID_EMA0, OBJ_ID_OM) && em->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}

int cR501::NumberNpc() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *em = p->m_pEm;
        if (em && isIdInRange(em->m_Id, OBJ_ID_EM, OBJ_ID_OM) && isIdInRange(em->m_Id, OBJ_ID_EMA0, OBJ_ID_OM) && em->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}

void cR501::VillagerTask(cR501 *room) {
    cEmWrap em(15);
    cSceAtUnit unit;
    {
        cVec pos(em.getPos());
        unit.AtInit(SCE_AT_MESS, AREA_HIT_1, AREA_TRG_8, ACT_TYPE_14);
        unit.AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_1);
    }
    unit.m_Mess.m_MessNo = 0x1005;
    g_SceAt.addUnitData(&unit, SCE_PRIORITY_1, 0, -1);
    while (!em.isDead() && room->m_IsVillager) {
        cVec pos(em.getPos());
        unit.AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_1);
        Sce()->sleep(1);
    }
    g_SceAt.delUnitData(&unit);
    Sce()->exit();
}

/* does the camera look in this direction? GUESS: the name */
inline bool isCameraAt(f32 ang) { return fabsf(Adjust_theta(CamWork()->m_Rot.y - ang)) < PI / 2.0f; }

void cR501::MoveScroll() {
    cPlBase *player = Getplayer();
    f32 y = capVu0Sin(getTurnAngle(m_Pitch)) * ShipPitch1 + capVu0Sin(getTurnAngle(m_Pitch * 3.0f)) * ShipPitch2;
    if (m_pShip) {
        m_pShip->m_Ship.m_Height = y;
    }
    for (int i = 0; i < SKY_NUM && m_pSky[i]; i++) {
        m_pSky[i]->m_pPos->x = player->m_pPos->x;
        m_pSky[i]->m_pPos->z = player->m_pPos->z;
    }
    f32 min = -275.0f;
    f32 max = 275.0f;
    if (isCameraAt(PI)) {
        min = -150.0f;
        max = 400.0f;
    }
    if (isCameraAt(0.0f)) {
        min -= 125.0f;
        max -= 125.0f;
    }
    for (int i = 0; i < LAYER_NUM; i++) {
        f32 z = m_LayerZ[i] + fpuRemainder(m_ScrollZ, 550.0f);
        if (z < min) {
            z += 550.0f;
        } else if (z > max) {
            z -= 550.0f;
        }
        for (int j = 0; j < LAYER_PIECE_NUM && m_pLayer[i][j]; j++) {
            cObj *piece = m_pLayer[i][j];
            piece->m_pPos->z = z;
            if (bitCk(&Sys.m_Flag5ec, 30)) {
                piece->m_pPos->y = y;
            } else {
                piece->m_pPos->y = 0.0f;
            }
        }
    }
}
