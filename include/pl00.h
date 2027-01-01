/* The player. */
#ifndef PL00_H
#define PL00_H

#include "types.h"
#include "cPlBase.h"
#include "cSnd.h"

class cActionButtonUnit;
class cDamageGive;
class cDamageTake;
class MESH;
class cEm00;
class cEmBase;
class cOmThrow;
class cOmWeapon;
class pl01;

class pl00 : public cPlBase {
public:
    enum {
        HAND_MESH_NUM = 4,
        PUSH_LOG_NUM = 5
    };
    enum { /* m_Rno0 */
        R0_MOVE = 0,
        R0_DAMAGE = 1,
        R0_DIE = 2,
        R0_EVENT = 4,
        R0_SUB_SCREEN = 5,
        R0_CANNON = 6
    };
    enum { /* m_Rno1 of R0_MOVE, by the functions with these names */
        R1_WAIT = 0,
        R1_WALK = 1,
        R1_RUN = 2,
        R1_WALK_BACK = 3,
        R1_TURN_BACK = 4,
        R1_TURN_TO_TARGET = 5,
        R1_DODGE = 6,
        R1_WEAVE = 7,
        R1_HEAT_START = 8,
        R1_HEAT_END = 9,
        R1_TAUNT = 10,
        R1_COMBO = 11,
        R1_RUN_ATTACK = 12,
        R1_WEAVE_ATTACK = 13,
        R1_DOWN_BLOW = 14,
        R1_DOWN_BLOW_NEXT = 15,
        R1_AIR_ATTACK = 16,
        R1_DOWN_ATTACK = 17,
        R1_KICK_BOMB = 18,
        R1_CLEAR_FIRE = 19,
        R1_WEAPON_ATTACK = 20,
        R1_WEAPON_THROW = 21,
        R1_THROW_OBJ = 22,
        R1_BACK_ATTACK = 23,
        R1_GOD_HAND24 = 24,
        R1_GOD_HAND25 = 25,
        R1_GOD_HAND26 = 26,
        R1_GOD_HAND27 = 27,
        R1_GOD_HAND28 = 28,
        R1_GOD_HAND29 = 29,
        R1_GOD_HAND30 = 30,
        R1_GOD_HAND31 = 31,
        R1_GOD_HAND32 = 32,
        R1_GOD_HAND33 = 33,
        R1_GOD_HAND34 = 34,
        R1_GOD_HAND35 = 35,
        R1_GOD_HAND36 = 36,
        R1_GOD_HAND37 = 37,
        R1_GOD_HAND38 = 38,
        R1_GOD_HEAT = 39,
        R1_GOD_HEAL = 40,
        R1_GOD_HAND41 = 41,
        R1_GOD_LEVEL = 42,
        R1_GOD_REEL = 43,
        R1_GOTO = 44,
        R1_TAKE_WEAPON = 45,
        R1_CREATE_WEAPON = 46,
        R1_TAKE_NEXT_WEAPON = 47,
        R1_TAKE_THROW_OBJ = 48,
        R1_JUMP_UP = 49,
        R1_JUMP_DOWN = 50,
        R1_JUMP = 51,
        R1_IGNITION = 52,
        R1_LOOK_CLIFF = 53,
        R1_PYRAMID_IN = 54,
        R1_SUCKED = 55,
        R1_MASH_BLOW = 56,
        R1_CATCHED29 = 57,
        R1_CATCHED30 = 58,
        R1_CATCHED31 = 59,
        R1_CATCHED32 = 60,
        R1_CATCHED33 = 61,
        R1_CATCHED34 = 62,
        R1_CATCHED35 = 63,
        R1_CATCHED36 = 64,
        R1_CATCHED37 = 65,
        R1_CATCHED38 = 66,
        R1_CATCHED39 = 67,
        R1_CATCH_WEAK = 68,
        R1_EVENT_WAIT = 69,
        R1_CHANGE_PL03 = 70
    };
    enum { /* m_Rno1 of R0_DAMAGE, by the functions with these names */
        R1_DAMAGE_LIGHT = 0,
        R1_DAMAGE_HEAVY = 1,
        R1_DAMAGE_DROP = 2,
        R1_DAMAGE_DOWN = 3,
        R1_DAMAGE_STAND_UP = 4,
        R1_DAMAGE_TURN = 5,
        R1_DAMAGE_DIZZY = 6,
        R1_FALL = 7,
        R1_CATCHED00 = 8,
        R1_CATCHED01 = 9,
        R1_CATCHED02 = 10,
        R1_CATCHED03 = 11,
        R1_CATCHED04 = 12,
        R1_CATCHED05 = 13,
        R1_CATCHED06 = 14,
        R1_CATCHED07 = 15,
        R1_CATCHED08 = 16,
        R1_CATCHED12 = 17,
        R1_CATCHED13 = 18,
        R1_CATCHED14 = 19,
        R1_CATCHED15 = 20,
        R1_CATCHED16 = 21,
        R1_CATCHED17 = 22,
        R1_CATCHED18 = 23,
        R1_CATCHED19 = 24,
        R1_CATCHED20 = 25,
        R1_CATCHED09 = 26,
        R1_CATCHED10 = 27,
        R1_CATCHED11 = 28,
        R1_CATCHED21 = 29,
        R1_CATCHED22 = 30,
        R1_CATCHED23 = 31,
        R1_CATCHED24 = 32,
        R1_CATCHED25 = 33,
        R1_CATCHED26 = 34,
        R1_CATCHED27 = 35,
        R1_CATCHED40 = 36,
        R1_CATCHED41 = 37
    };
    enum { /* m_Rno1 of R0_DIE, by the functions with these names */
        R1_DIE = 0,
        R1_DIE_BLOW = 1
    };
    enum { /* what a motion marks in m_SeqFlag. GUESS: the names */
        SEQ_ATTACK1 = 0x1, /* the blow of setAttack1 can hit now */
        SEQ_ATTACK2 = 0x2,
        SEQ_ATTACK = SEQ_ATTACK1 | SEQ_ATTACK2,
        SEQ_AIR = 0x4,      /* his feet are not on the ground */
        SEQ_DOWN = 0x8,     /* he lies */
        SEQ_NEXT = 0x10,    /* the next blow of the combination can follow */
        SEQ_MOVE = 0x20,    /* he can walk again */
        SEQ_CANCEL = 0x40,  /* he can dodge */
        SEQ_CHARGE = 0x80,  /* here the blow waits as long as its button is held */
        SEQ_SLOW = 0x100,   /* the enemies move slower, for the moment of a hit */
        SEQ_MOMENT = 0x200, /* the moment for what belongs to the motion: he goes on faster, speaks, dies */
        SEQ_NO_IK = 0x400,  /* the feet do not follow the ground */
        SEQ_WIND = 0x800,   /* his hair flies, pl01::moveCloth */
        SEQ_HAND_R2 = 0x1000, /* these four choose the meshes of his hands, setHandMesh: 1 and 2 of a side together are the number */
        SEQ_HAND_L2 = 0x2000,
        SEQ_HAND_R1 = 0x4000,
        SEQ_HAND_L1 = 0x8000
    };
    enum { /* m_PlFlag. GUESS: the names */
        PLFLAG_PARTS_CAM = 0x2,   /* setPartsCam: the camera of the motion is on, until clearMotionCam */
        PLFLAG_HEAT = 0x10,       /* R1_heatStart sets it, R1_heatEnd takes it away and sets the next one */
        PLFLAG_HEAT_END = 0x20,
        PLFLAG_DIZZY = 0x40,      /* the effect of moveDizzyEffect is on */
        PLFLAG_NO_GROUND = 0x80,  /* a jump */
        PLFLAG_ACT_BTN = 0x100,   /* ckAtkActBtnEnable */
        PLFLAG_HEAT_STOP = 0x200, /* the gauge does not run down and R1_heatEnd waits */
        PLFLAG_EVENT_OK = 0x400,  /* isEventStartOk */
        PLFLAG_NO_FLINCH = 0x800, /* a blow at him does not end what he does */
        PLFLAG_PL03 = 0x1000,     /* the other figure is there */
        PLFLAG_NO_WALL = 0x2000,
        PLFLAG_DODGE_RUN = 0x4000,        /* the next R1_run follows the dodge 0 */
        PLFLAG_RUN_ATTACK = 0x8000,       /* the next blow is R1_runAttack */
        PLFLAG_WEAVE_ATTACK = 0x10000,    /* R1_weaveAttack */
        PLFLAG_DOWN_BLOW_NEXT = 0x20000,  /* R1_downBlowNext */
        PLFLAG_NO_LIFT = 0x40000,  /* IK_NO_LIFT */
        PLFLAG_HEAT_SLOW = 0x80000, /* the gauge runs down with a quarter of its speed and R1_heatEnd waits */
        PLFLAG_THROW = 0x100000,  /* throws a weapon or another thing */
        PLFLAG_LOW = 0x200000,    /* isLow; nothing sets it */
        PLFLAG_GOD_REEL_END = 0x400000, /* isGodReelEnd */
        PLFLAG_GOD_REEL = 0x800000, /* setGodReelEffect in this frame */
        PLFLAG_THROW_SUB_WEAPON = 0x1000000 /* isThrowSubWeapon */
    };
    /* setVib: both motors. GUESS: the names */
    enum {
        VIB_SHORT = 0, /* these four with full power for 4, 6, 10 and 14 frames */
        VIB_MIDDLE = 1,
        VIB_LONG = 2,
        VIB_LONGEST = 3,
        VIB_WEAK = 4 /* 2 frames */
    };
    /* searchTarget: how far and how wide. GUESS: the names, by the states that use them */
    enum {
        SEARCH_BLOW = 0,     /* in front of him up to 6 meters, then nearly all around up to 4 */
        SEARCH_RUN = 1,      /* in front of him up to 8 meters; also R1_godHand24 */
        SEARCH_OTHER = 2,    /* another one than now; nothing uses it */
        SEARCH_GOD_REEL = 3, /* all around him up to 30 meters */
        SEARCH_THROW = 4,    /* in front of him up to 20 meters, also higher and lower ones */
        SEARCH_DODGE = 5     /* up to 4 meters */
    };
    /* where a blow can hit, the second parameter of setAttack1 and 2; moveAttack sets the place and the size. Boxes, if nothing else is said;
       a number in the name: length or radius in tenths of a meter. The numbers that are not here are used by no blow. GUESS: the names */
    enum {
        BLOW_FRONT = 0,
        BLOW_FRONT_WIDE = 1,
        BLOW_FRONT_WIDE_GROUND = 2,
        BLOW_FRONT_LOW = 3,
        BLOW_HIGH = 4, /* a ball at his chest; the same for the kicks */
        BLOW_HIGH_15 = 6,
        BLOW_HIGH_KICK = 7,
        BLOW_HIGH_MIDDLE = 8, /* two balls */
        BLOW_FRONT_UPRIGHT = 10, /* down to the ground */
        BLOW_FRONT_UPRIGHT_10 = 11, /* these two are the same */
        BLOW_FRONT_UPRIGHT_10_2 = 12,
        BLOW_HIGH_10 = 13,
        BLOW_AROUND_60 = 14, /* all around him */
        BLOW_HIGH_10_2 = 15,
        BLOW_FRONT_SQUARE_20 = 16,
        BLOW_FRONT_SQUARE_15 = 17,
        BLOW_CHEST = 20, /* these three: R1_godHand37, 29 and 32 */
        BLOW_MIDDLE = 21,
        BLOW_FRONT_SMALL = 22,
        BLOW_BODY = 23, /* a box around his body: nobody may be near */
        BLOW_ABOVE_12 = 24, /* these two: R1_airAttack */
        BLOW_ABOVE_15 = 25,
        BLOW_GROUND = 26, /* an enemy that lies at his feet */
        BLOW_HIGH_5 = 29,
        BLOW_HIGH_MIDDLE_7 = 30, /* two balls */
        BLOW_WEAPON = 31, /* these four: R1_weaponAttack */
        BLOW_WEAPON_HIGH_15 = 32, /* a ball */
        BLOW_WEAPON_THIN_30 = 33,
        BLOW_WEAPON_LONG_40 = 34,
        BLOW_BEHIND = 37, /* these two: R1_backAttack */
        BLOW_FRONT_LONG_20 = 38
    };
    enum { PLFLAG_LAST = 0xFE000076 }; /* the ones that stay; Move() takes the others away before each frame */
    pl00();
    virtual ~pl00();
    virtual int Initialize();
    virtual bool isClip() const;
    virtual void Move();
    virtual void Trans_Extra();
    virtual void setSuspend(bool suspend);
    virtual void setPos(const cVec &pos);
    void SubscreenMode(u32 mode);
    void SubscreenMotSet(u32 no);
    void CannonGameMode(u32 mode);
    void SetCannonReflect(u8 on);
    void SetCannonDamage();
    bool ckMotionCam();
    int CkSubScreen();
    void setPaper();
    void setIgnition(const cVec &pos, f32 angY);
    void setPyramidIn();
    void lookCliff(const cVec &pos, f32 angY);
    void clearMotionCam(u32 keep, u32 force);
    void DiscardWeapon();
    void DiscardThrowObj();
    void setEventWait();
    void reset();
    int ckAtkActBtnEnable(); /* he can jump or strike with the action button now */
    void setJump(f32 angY);
    void changePl03(int on);     /* 1: he becomes the other figure (pl03), 0: he is himself again. GUESS: the names of these three */
    void setVib(u32 no);         /* the vibration of the controller for a blow at him, VIB_... */
    /* the states, m_Rno0 */
    void R0_move();
    void R0_damage();
    void R0_die();
    void R0_toMove(); /* back to R0_MOVE */
    void R0_event();
    void R0_subScreen();
    void R0_cannon();
    /* the states of R0_move, m_Rno1 from 0 on. GUESS: the names */
    void R1_wait(); /* 0, stands */
    void R1_walk(); /* 1, walks */
    void R1_run(); /* 2 */
    void R1_walkBack(); /* 3 */
    void R1_turnBack(); /* 4 */
    void R1_turnToTarget(); /* 5, nothing starts it */
    void R1_dodge(); /* 6, m_Rno3: 0 back, else to a side or down */
    void R1_weave(); /* 7, bends out of the way of blows */
    void R1_heatStart(); /* 8 */
    void R1_heatEnd(); /* 9 */
    void R1_taunt(); /* 10 */
    void R1_combo(); /* 11, the blows of the square button */
    void R1_runAttack(); /* 12, a blow out of the run; m_Rno3: the button */
    void R1_weaveAttack(); /* 13, triangle out of R1_weave */
    void R1_downBlow(); /* 14, triangle at somebody who lies there */
    void R1_downBlowNext(); /* 15, the second one */
    void R1_airAttack(); /* 16, at somebody who is high above him */
    void R1_downAttack(); /* 17, kicks somebody who lies there, as long as the buttons are pressed */
    void R1_kickBomb(); /* 18 */
    void R1_clearFire(); /* 19, kicks out the fire of a cOmbb */
    void R1_weaponAttack(); /* 20 */
    void R1_weaponThrow(); /* 21 */
    void R1_throwObj(); /* 22 */
    void R1_backAttack(); /* 23, a blow at an enemy close behind him; m_Rno3 1: he has turned his back to it */
    void R1_godHand24(); /* 24 */
    void R1_godHand25(); /* 25 */
    void R1_godHand26(); /* 26 */
    void R1_godHand27(); /* 27 */
    void R1_godHand28(); /* 28 */
    void R1_godHand29(); /* 29 */
    void R1_godHand30(); /* 30 */
    void R1_godHand31(); /* 31 */
    void R1_godHand32(); /* 32 */
    void R1_godHand33(); /* 33 */
    void R1_godHand34(); /* 34 */
    void R1_godHand35(); /* 35 */
    void R1_godHand36(); /* 36 */
    void R1_godHand37(); /* 37 */
    void R1_godHand38(); /* 38 */
    void R1_godHeat(); /* 39 */
    void R1_godHeal(); /* 40 */
    void R1_godHand41(); /* 41 */
    void R1_godLevel(); /* 42 */
    void R1_godReel(); /* 43, the wheel of the god blows */
    void R1_goto(); /* 44 */
    void R1_takeWeapon(); /* 45 */
    void R1_createWeapon(); /* 46 */
    void R1_takeNextWeapon(); /* 47 */
    void R1_takeThrowObj(); /* 48 */
    void R1_jumpUp(); /* 49, up an edge */
    void R1_jumpDown(); /* 50, over an edge */
    void R1_jump(); /* 51 */
    void R1_ignition(); /* 52 */
    void R1_lookCliff(); /* 53 */
    void R1_pyramidIn(); /* 54 */
    void R1_sucked(); /* 55 */
    void R1_mashBlow(); /* 56 */
    void R1_catched29(); /* 57 */
    void R1_catched30(); /* 58 */
    void R1_catched31(); /* 59 */
    void R1_catched32(); /* 60 */
    void R1_catched33(); /* 61 */
    void R1_catched34(); /* 62 */
    void R1_catched35(); /* 63 */
    void R1_catched36(); /* 64 */
    void R1_catched37(); /* 65 */
    void R1_catched38(); /* 66 */
    void R1_catched39(); /* 67 */
    void R1_catchWeak(); /* 68, holds a dizzy enemy that has hardly any life left */
    void R1_eventWait(); /* 69 */
    void R1_changePl03(); /* 70 */
    /* the same of R0_damage. GUESS: the names; R1_catched and the number: the state of setCatched(em, number) */
    void R1_damageLight(); /* 0 */
    void R1_damageHeavy(); /* 1 */
    void R1_damageDrop(); /* 2, a light one; every second time he drops what he holds */
    void R1_damageDown(); /* 3 */
    void R1_damageStandUp(); /* 4 */
    void R1_damageTurn(); /* 5, he is turned to the one that hit him and drops what he holds */
    void R1_damageDizzy(); /* 6 */
    void R1_fall(); /* 7, into a hole */
    void R1_catched00(); /* 8 */
    void R1_catched01(); /* 9 */
    void R1_catched02(); /* 10 */
    void R1_catched03(); /* 11 */
    void R1_catched04(); /* 12 */
    void R1_catched05(); /* 13 */
    void R1_catched06(); /* 14 */
    void R1_catched07(); /* 15 */
    void R1_catched08(); /* 16 */
    void R1_catched12(); /* 17 */
    void R1_catched13(); /* 18 */
    void R1_catched14(); /* 19 */
    void R1_catched15(); /* 20 */
    void R1_catched16(); /* 21 */
    void R1_catched17(); /* 22 */
    void R1_catched18(); /* 23 */
    void R1_catched19(); /* 24 */
    void R1_catched20(); /* 25 */
    void R1_catched09(); /* 26 */
    void R1_catched10(); /* 27 */
    void R1_catched11(); /* 28 */
    void R1_catched21(); /* 29 */
    void R1_catched22(); /* 30 */
    void R1_catched23(); /* 31 */
    void R1_catched24(); /* 32 */
    void R1_catched25(); /* 33 */
    void R1_catched26(); /* 34 */
    void R1_catched27(); /* 35 */
    void R1_catched40(); /* 36 */
    void R1_catched41(); /* 37 */
    /* the same of R0_die */
    void R1_die(); /* 0 */
    void R1_dieBlow(); /* 1 */
    void checkDamage(); /* what a blow at him does. GUESS: the name */
    void clearAttackColl();
    /* the two blows of a motion, GUESS: the names; damage, the shape of the blow, cDamageUnit::m_DamageNo and the sound */
    void setAttack1(int damage, int part, int type, int seBlk, s16 seNo);
    void setAttack2(int damage, int part, int type, int seBlk, s16 seNo);
    void moveAttack(); /* switches the collisions of the blows on while the motion marks it */
    int isAttackHit(int any); /* 1: a blow has hit an enemy; any: or something else */
    bool isDamage();
    bool isDodge();
    int isWaitOrTaunt();
    bool isWalkBack();
    bool isDownAttack();
    bool isWeave();
    bool isGodReelEnd(); /* R1_godReel is so far that another blow can follow */
    void clearTarget();
    void turnTarget(f32 speed);
    void setGodHandEffect(); /* the light of his arm; GUESS: the names of these two */
    void endGodHandEffect();
    void setHandMesh(); /* GUESS: the name; which of his hands is shown */
    void setPartsCam();
    void dropWeapon();
    void dropThrowObj();
    void damageWeapon(int damage);
    void selectSize(); /* GUESS: the name */
    void setCatched(cEm00 *pEm, int no); /* the state in which this enemy holds him */
    void setCatchPos(cEm00 *pEm, const cVec &ofs, int mode, f32 angY);
    /* GUESS: the name */
    void stopAttackSe() {
        Snd.SeStop(m_AttackSe);
        m_AttackSe = SND_ID_0;
        Snd.m_SuspendFlag2 &= ~cSnd::SUSPEND_START;
        Snd.m_SuspendFlag &= ~cSnd::SUSPEND_START;
    }
    void startSkill(); /* the blow that was chosen in the wheel */
    void clearActionButton();
    void okActionButton();
    void checkPushLog(); /* GUESS: the names of these three */
    void addPushLog(int no);
    void clearPushLog();
    int setNextCombo();
    void setSkill(int no, int isSubScreen);
    int checkCommand(int isInAction); /* 1: a new action has begun; isInAction: only where the motion lets him */
    bool isPl03();
    void moveAlpha(); /* he fades when the camera is near. GUESS: the names of these */
    void moveHeat();  /* the gauge runs down, the light of his arm */
    void checkPlCamera(); /* does nothing */
    void checkTarget(int isDistance); /* clearTarget() when it is dead, gone, or with isDistance behind him or more than 6 m away */
    bool isDownEm(cGameObj *pObj); /* an enemy that lies on the ground */
    int searchTarget(int type); /* m_pTarget: the nearest enemy, first in front of him; type: SEARCH_... GUESS: the name */
    /* the damage of his own blows does not kill him. GUESS: the name */
    void keepHp(int min) {
        if (m_Hp < min) {
            m_Hp = min;
        }
    }
    void addDodge(); /* he dodged a blow: the gauge and the level of the game rise. GUESS: the name */
    void setOmBF(); /* makes an object 0x3BF in front of him */
    void throwObj(); /* what he holds, at the target. GUESS: the names of these two */
    /* a bomb that lies in front of him (cOm60). GUESS: the names of all these */
    int checkKickBomb(); /* 1: the button for it is offered */
    void kickBomb();
    /* a fuse that burns near him (cOmbb) */
    void checkClearFire(); /* offers the button for it */
    const cVec &getFirePos(); /* his own place when there is none */
    void clearFire();
    cVec getFuturePos(f32 rate); /* where he is after so many frames when he goes on like in the last ones */
    cOmWeapon *searchWeapon(); /* one that he can take */
    void takeWeapon();
    void throwWeapon(); /* what he holds, at the target */
    void throwWeapon(cOmWeapon *pWeapon);
    cOmThrow *searchThrowObj();
    void takeThrowObj();
    bool isEventStartOk(); /* he does nothing that a scene must wait for */
    void setOmBE(int type, u32 no); /* sends a cOmbe from him, OMBE_TYPE_41 to 47; no: which one of several */
    int isComboEnd(int no); /* the combination no has reached its last blow */
    void setJumpActBtn();
    void moveDizzyEffect();
    int checkSceAt13(); /* 1: he stands at the unit SCE_AT_13 of r608, the button for it is offered */
    int isLow();        /* he lies or crouches */
    int checkFallDamage(); /* 1: he has fallen into a hole */
    void endGodReelEffect();
    bool ckSucked(); /* he comes into the area of r700 that draws him to its middle, R1_sucked. GUESS: the names */
    int isDizzy();
    void setPowerUp();
    bool isPowerUp();
    bool isThrow();
    cActionButtonUnit *moveGodReel(); /* GUESS: the names of these two; the wheel of the god blows */
    void setGodReelEffect(); /* on the enemies that can be hit */
    void setFloorMove(const cVec &pos);
    bool isThrowSubWeapon(); /* R1_weaponThrow sends off what the weapon holds, like an arrow */
    bool isNoGround();
    int addDamage(int damage);   /* by the level of the game */

    struct DMG_GIVE {
        cDamageGive *m_pGive;
        int m_Coll; /* the number of its shape */
    };
    enum { /* the numbers of m_DmgGive */
        DMG_GIVE_SPHERE = 0,
        DMG_GIVE_HIGH = 1,
        DMG_GIVE_MIDDLE = 2,
        DMG_GIVE_LONG = 3,
        DMG_GIVE_BOX = 4,
        DMG_GIVE_NUM = 5
    };

    DMG_GIVE m_DmgGive[DMG_GIVE_NUM]; /* 0x05B0 */
    int m_MoveType;                   /* 0x05D8 4: he moves slower, to where the stick points; nothing here sets it. GUESS: the name */
    f32 field_0x5dc;                  /* 0x05DC written together with m_MotionSpeed, nothing reads it */
    u16 m_ComboCnt;                   /* 0x05E0 the blow of the combination, cCoreSave::getCombo */
    u16 m_ComboNo;                    /* 0x05E2 the combination */
    u16 m_AttackCnt;                  /* 0x05E4 which hit of a blow with several ones, for PL_SKILL_POWER */
    u16 m_IsAttackMark;               /* 0x05E6 SEQ_ATTACK was set in the frame before */
    u32 m_Skill;                      /* 0x05E8 GUESS: the names of these two; the number of the blow in pl_skill_power_tbl, 0x72 = none */
    u32 m_SkillOld;                   /* 0x05EC the one before */
    s16 m_ComboWait;                  /* 0x05F0 frames in which the combination can still go on */
    u16 m_HandEffNo;                  /* 0x05F2 the light of his arm that is on: 0 none, 1 weak, 3 the God Hand. GUESS: the name */
    int m_DizzyPoint;                 /* 0x05F4 by the blows at him, at 130 he is dizzy; 0 when m_DizzyTime has run down */
    int m_DizzyTime;                  /* 0x05F8 frames */
    int m_PowerUpTime;                /* 0x05FC frames; as long as it runs his blows are stronger and no enemy can block. GUESS: the name */
    f32 m_AttackRate;                 /* 0x0600 GUESS: the name; the damage of a blow is multiplied by it */
    f32 m_StickAngL;                  /* 0x0604 the direction of the left stick against the camera, 0 = away from it */
    f32 m_StickAngAbsL;               /* 0x0608 the same without its sign */
    f32 m_StickPowL;                  /* 0x060C how far it is pushed, the square of it */
    f32 m_StickAngR;                  /* 0x0610 the same three of the right stick */
    f32 m_StickAngAbsR;               /* 0x0614 */
    f32 m_StickPowR;                  /* 0x0618 */
    u8 m_StickPushL;                  /* 0x061C 1: it is pushed since this frame */
    u8 m_StickPushFullL;              /* 0x061D the same, pushed as far as it goes */
    u8 m_StickPushR;                  /* 0x061E */
    u8 m_StickOnL;                    /* 0x061F 1: it is pushed */
    u8 m_StickOnR;                    /* 0x0620 */
    s8 m_PushSquare;                  /* 0x0621 frames in which a press of the button still counts, also in the next five */
    s8 m_PushTriangle;                /* 0x0622 */
    s8 m_PushCross;                   /* 0x0623 */
    s8 m_PushR1;                      /* 0x0624 */
    s8 m_PushCircle;                  /* 0x0625 */
    s8 m_PushAction;                  /* 0x0626 triangle, in the Japanese version cross */
    s8 m_DoublePush;                  /* 0x0627 GUESS: the left stick was pushed forward twice */
    s8 m_DoublePushWait;              /* 0x0628 frames in which the second push counts */
    cVec m_PosOld2;                   /* 0x0630 the place before m_PosOld */
    cGameObj *m_pTarget;              /* 0x0640 turnTarget */
    cGameObj *m_pGodReelEm;           /* 0x0644 GUESS: the name; the enemy with the effect of setGodReelEffect */
    s8 m_TargetTime;                  /* 0x0648 frames until clearTarget() */
    u8 m_IsAttackHit;                 /* 0x0649 1: this blow has hit already */
    cVec m_FloorMove;                 /* 0x0650 setFloorMove, for his hair */
    cVec m_ActionPos;                 /* 0x0660 where the states 49, 50, 52 and 53 put him */
    f32 m_ActionAngY;                 /* 0x0670 the same, his direction; also of state 51 */
    f32 m_WindPow;                    /* 0x0674 how much his hair flies */
    cDamageTake *m_pDmgTake;          /* 0x0678 */
    int m_DmgColl[4];                 /* 0x067C the numbers of its shapes; off while m_DmgCollOffTime is not 0 */
    pl01 *m_pHair;                    /* 0x068C */
    cEmBase *m_pNearEm;               /* 0x0690 the nearest enemy, first of those in front of him */
    cEm00 *m_pCatchEm;                /* 0x0694 the enemy that holds him */
    cOmWeapon *m_pWeapon;             /* 0x0698 what he holds, 0 = nothing */
    cOmWeapon *m_pNextWeapon;         /* 0x069C GUESS: the name; state 47 takes it into his hand */
    cOmThrow *m_pThrowObj;            /* 0x06A0 */
    cOmThrow *m_pNextThrowObj;        /* 0x06A4 takeThrowObj takes this one when it is there */
    cOmWeapon *m_pPaper;              /* 0x06A8 GUESS: the name; the model that setPaper gives him, 0 = none */
    GP_KAGE_WORK m_Kage[GP_KAGE_WORK::FRAME_NUM]; /* 0x06B0 */
    MESH *m_pMeshGodHand;             /* 0x1550 "GH_00"; 0 in the costumes that hide it */
    MESH *m_pMeshHandR[HAND_MESH_NUM]; /* 0x1554 "RH_00" to "RH_03" */
    MESH *m_pMeshHandL[HAND_MESH_NUM]; /* 0x1564 "LH_00" to "LH_03" */
    MESH *m_pMeshGodArm;              /* 0x1574 "GHA_00" */
    /* what the states need, each for something else. GUESS: the names */
    cVec m_WorkVec[2];                  /* 0x1580 */
    u8 field_0x15a0[0x10];              /* 0x15A0 */
    int m_WorkI[4];                     /* 0x15B0 */
    f32 m_WorkF[4];                     /* 0x15C0 */
    f32 m_WorkTime;                     /* 0x15D0 counts down in each frame */
    cVec m_FallPos;                     /* 0x15E0 from cSceAtManager::isHitFall */
    f32 m_CamRate;                      /* 0x15F0 how slowly the camera follows him, 0.88f, 0.7f or 0.5f, new in each frame */
    int m_PlFlag;                       /* 0x15F4 */
    f32 m_CamDir;                       /* 0x15F8 the direction of the camera */
    f32 m_JoyDir;                       /* 0x15FC that of the left stick, seen from the camera */
    s8 m_StickOffTime;                  /* 0x1600 this and the next three count down in each frame; 2 while he stands without the stick */
    s8 m_WalkTime;                      /* 0x1601 2 while he walks */
    s8 m_RunTime;                       /* 0x1602 2 while he runs */
    s8 m_DmgCollOffTime;                /* 0x1603 m_DmgColl is off */
    f32 m_Gravity;                      /* 0x1604 */
    f32 m_SpeedY;                       /* 0x1608 of a fall */
    int m_DownDamage;                   /* 0x160C what is left of the damage for the moment in which he hits the ground */
    f32 m_DamageRate;                   /* 0x1610 the damage of a blow is multiplied by it */
    u8 m_WeaveNo;                       /* 0x1614 which of its three motions R1_weave takes next */
    s8 m_DodgeCnt;                      /* 0x1615 blows that R1_weave dodged one after the other */
    s16 m_DodgeTime;                    /* 0x1616 frames in which the next one counts for m_DodgeCnt */
    s16 m_SkillNoHitTime;               /* 0x1618 frames in which no blow hits him during R1_combo, by the skill. GUESS: the name */
    eSndId m_AttackSe;                  /* 0x161C the sound that ends with the blow. GUESS: the names of these two */
    eSndId m_LoopSe;                    /* 0x1620 */
    u8 field_0x1624[0x20];              /* 0x1624 */
    int m_PushLog[PUSH_LOG_NUM];        /* 0x1644 addPushLog */
    int m_PushLogTime;                  /* 0x1658 */
    cActionButtonUnit *m_pActionButton; /* 0x165C */
    /* of setAttack1 and setAttack2 */
    int m_AttackPart[2];     /* 0x1660 */
    int m_AttackDamage[2];   /* 0x1668 */
    int m_AttackType[2];     /* 0x1670 */
    int m_AttackSeBlk[2];    /* 0x1678 */
    s16 m_AttackSeNo[2];     /* 0x1680 */
    u8 m_IsAttackStart;      /* 0x1684 GUESS: the name */
    /* size 0x1690 */
};

/* by the number of the skill. GUESS: the names of this type and of its members */
struct PL_SKILL_POWER {
    int m_Power[5];      /* 0x00 by the hits of a blow with several ones */
};
extern PL_SKILL_POWER pl_skill_power_tbl[];

cObjBase *GetJacket(); /* 0 when there is none */

#endif
