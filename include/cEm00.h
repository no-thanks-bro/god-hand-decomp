#ifndef CEM00_H
#define CEM00_H

#include "types.h"
#include "cCoreSave.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "emCloth.h"
#include "gp.h"

class cDamageGive;
class cEm12;
class cEm53;
class cEm57;
class cEm63;
class cEm66;
class cEm6b;
class cEm6c;
class cOm60;
class cEm7a;
class cEm7f;
class cOmBase;
class cOmItem;
class cOmWeapon;

/* how an enemy goes to a place; the names are not known yet */
enum EM00_GOTO_TYPE {
    EM00_GOTO_0,
    EM00_GOTO_1,
    EM00_GOTO_2,
    EM00_GOTO_3,
    EM00_GOTO_4,
    EM00_GOTO_6 = 6,
    EM00_GOTO_AWAY_DANGER = 7, /* away from cEmManage::m_DangerPos */
    EM00_GOTO_WEAPON = 8, /* to a weapon on the ground */
    EM00_GOTO_9 = 9,
    EM00_GOTO_10,
    EM00_GOTO_11,
    EM00_GOTO_12,
    EM00_GOTO_OMBB = 13,  /* to a cOmbb, to light it */
    EM00_GOTO_PL_SIDE = 14, /* a place beside or in front of the player */
    EM00_GOTO_15 = 15
};

/* which movement of the player it asks for; the values are not known yet */
enum EM00_PLMOT_TYPE {
    EM00_PLMOT_0
};

/* an enemy that fights like a man */
class cEm00 : public cEmBase {
public:
    /* m_Flag */
    enum {
        FLAG_DIZZY_EFFECT = 0x80,      /* the effect of m_DizzyTime is there */
        FLAG_DARK_EFFECT = 0x100,      /* the effect of moveDarkEffect is there */
        FLAG_DEVIL = 0x200, /* GUESS: the name; setDevilFlag sets it together with FLAG2_DEVIL */
        FLAG_LOOK_PLAYER = 0x400,      /* turns its head to the player */
        FLAG_GUARD = 0x2000,           /* it blocks blows */
        FLAG_SEE_PLAYER = 0x200000,    /* ckSeePlayer */
        FLAG_NOSE_DISP = 0x400000,     /* the other nose is drawn */
        FLAG_ARMOR = 0x800000,         /* GUESS: the name; blows do not interrupt it */
        FLAG_ANGER_EFFECT = 0x800,     /* the effect of the anger is there */
        FLAG_START_ACTION = 0x20000000, /* StartAction was called; a new place to sit takes it away */
        FLAG_HEAD_LOST = 0x40000000,    /* its head is off and falls */
        FLAG_FRAME = 0x88D7747D         /* these hold for one frame: Move takes them away before the state */
    };
    /* m_Flag2 */
    enum {
        FLAG2_ITEM_DROPPED = 0x2, /* dropItem was called */
        FLAG2_EYE_OFF = 0x10,    /* setEyeOff */
        FLAG2_CLOTH_WIND = 0x20, /* isClothWind */
        FLAG2_BEFORE_BLOW = 0x400,  /* GUESS: the name; an attack has begun and has not struck yet */
        FLAG2_GOTO_PL_SIDE = 0x800, /* setGotoPlayerSide */
        FLAG2_NO_LOST = 0x1000,  /* setNoLost */
        FLAG2_COUNTER = 0x2000,         /* together with FLAG_GUARD: it answers the blow that it blocks */
        FLAG2_COUNTER_HIT = 0x4000,     /* such a blow came */
        FLAG2_TURN_PARTS = 0x20000,     /* turnPartsToPlayer: the part follows the player */
        FLAG2_LOCK_OFF = 0x200000,      /* setLockOff */
        FLAG2_DEVIL = 0x1000000,        /* setDevilFlag */
        FLAG2_BANANA_DANCE = 0x2000000, /* ckBananaDance */
        FLAG2_SUNGLASS_OFF = 0x4000000, /* offSunglass */
        FLAG2_NECK_OFF = 0x80000000, /* setNeckMoveOff */
        FLAG2_FRAME = 0x004E2444 /* as FLAG_FRAME */
    };
    /* m_Set.m_Flag */
    enum {
        SET_FLAG_DEVIL_EVENT = 0x800000 /* setDevilEventFlag */
    };
    /* what a motion marks in m_SeqFlag. GUESS: the names */
    enum {
        SEQ_BLOW1 = 0x1, /* the first of the two blows of setAttack1 and setAttack2 can hit now */
        SEQ_BLOW2 = 0x2, /* the second one */
        SEQ_BLOW = SEQ_BLOW1 | SEQ_BLOW2,
        SEQ_NEXT = 0x10 /* the next attack may begin */
    };
    /* m_Rno1 while it acts (m_Rno0 0) */
    enum {
        ACT_PAIR_SWING = 0x3B,     /* he swings his partner around */
        ACT_PAIR_SWUNG = 0x3C,     /* the partner */
        ACT_R608_EVENT_END = 0x68, /* setR608EventEnd */
        ACT_GUARD = 0x69,          /* setGuard */
        ACT_GUARD_HIT = 0x6F,      /* it has blocked a blow */
        ACT_SUNGLASS = 0x8D,       /* offSunglass */
        ACT_R302_SWITCH = 0x8F,    /* setR302Switch */
        ACT_EM65_SEPARATE = 0x9A   /* setEm65Separate */
    };
    /* its effects: the numbers for SetEffect and KillEffect */
    enum {
        EFFECT_NO_DIZZY = 3,
        EFFECT_NO_DARK = 4,
        EFFECT_NO_ANGER = 5
    };

    cEm00();
    virtual ~cEm00();
    virtual bool isClip() const;
    virtual void Release();
    virtual void Move();
    virtual void setSuspend(bool suspend);
    virtual cVec *getLockOnPos();
    virtual void setPos(const cVec &pos);
    virtual int setup(const SET_EM_DATA *pSet, cEmBase *pParent);
    virtual void vfunc_20();
    virtual cDamageTake *getDamageTake() { return m_pDamageTake; }
    virtual int setAnger();
    virtual int isDamage();
    virtual int vfunc_26();
    virtual void StartAction();
    virtual int isDeadHit();
    void offSunglass(bool a);
    void setEm65Separate();
    void setGoto(const cVec &pos, EM00_GOTO_TYPE type, u32 a, f32 b);
    int isKind(eObjId id) { return m_EmKind == id; } /* GUESS: the name */
    int ckGoto();
    bool CkActive();
    void SetKeepPos(const cVec &pos);
    void SetKeepLength(f32 length);
    void clearNoMove();
    void setLockOff(bool on);
    void setAlphaMode(bool on);
    void setR302Switch(); /* he goes to the switch of the gates in the room r302 */
    void setR608EventEnd(); /* he stands as after the scene with the bridge in the room r608 */
    void setNoLost();
    int ckBananaDance();
    bool isClothWind(); /* GUESS: the name; for the kind OBJ_ID_EM11 only: cEm12 blows its cloth up */
    void GetPlMotion(EM00_PLMOT_TYPE type, f32 blend, f32 frame);
    int ckDown();
    int CkDevilEvent();
    void setSitChair(const cVec &pos, f32 ang);
    void setDevilFlag();
    void setDevilEventFlag();
    void setNeckMoveOff();
    void setNeckMoveOn();

    /* where only the address stands, the use is not known yet */
    void entryPartsData();
    void func_00208260();
    int setupKindModel();
    int ckDamage(); /* GUESS: the name; 1: a blow has changed the state */
    int ckEvadeAttack(int a);
    int ckDodge(); /* GUESS: the name; 1: it evades the blow, by a jump back (state 10) or by R1_vanish */
    int func_0020D138();
    int ckGuardByHits(); /* GUESS: the names of the next ones; 1: it has begun to block, after a number of blows that the level sets */
    int ckStrikeBack();
    int ckJumpOut();
    int ckDamageEm75(); /* these three: the state that a blow leads to, for the kinds that have their own */
    int ckDamageEm23();
    int ckDamageEm6a();
    void clearBlows();
    void R0_act(); /* GUESS: the name; its rank, the way to the player, then the state R1_act_func[m_Rno1] */
    void R1_wait(); /* GUESS: the name; stands, sits or lies at his place until something wakes him; m_Set.m_AppPattern: how */
    void R1_waitAction(); /* until FLAG_START_ACTION */
    void R1_waitTurn(); /* turns to the player until he comes near */
    /* GUESS: the names of the states that say nothing else */
    void R1_stand(); /* stands and chooses what to do next */
    void R1_appear();
    void R1_walk();
    void R1_run();
    void R1_walkBack();
    void R1_turn();
    void R1_walkSide();
    void R1_dodgeBack();
    void R1_dash();
    void R1_jumpThrow();
    void R1_dashBlow();
    void R1_throwBoomerang();
    void R1_throwMohawk(); /* OBJ_ID_EM28; R1_putOnMohawk: a new one */
    void R1_putOnMohawk();
    void R1_stepSide();
    void R1_vanish(); /* GUESS: the names of these two; OBJ_ID_EM20 to OBJ_ID_EM22: vanishes and appears behind the player or beside him */
    void R1_goto(); /* goes to m_GotoPos until he is there or m_GotoTime has run out */
    void func_0021A218();
    void R1_attack();
    void R1_attackCombo(); /* several blows */
    void func_00223470();
    void R1_rush();
    void R1_rushTurn(); /* follows the player while it runs */
    void R1_rushCatch();
    void R1_rushBounce();
    void func_002256C8();
    void R1_eatItem(); /* gives it 300 energy */
    void func_00225E30();
    void func_002261C8();
    void func_00226450();
    void func_002266F0();
    void R1_shoot();
    void R1_shootRow();
    void R1_aimShoot();
    void R1_waitRange();
    void func_00227CA8();
    void R1_counter();
    void func_002282B8();
    void R1_repeatBlow();
    void R1_doubleBlow();
    void func_00228E18();
    void func_00229268();
    void R1_rushSwell();
    void R1_jumpBlow();
    void R1_rushToWall();
    void R1_throwOm7e();
    void R1_spinUntilDizzy();
    void func_0022A8D0();
    void R1_throwBombPair();
    void R1_throwBombs();
    void R1_carryBomb();
    void func_0022B790();
    void R1_shootStream();
    void R1_shootHoming();
    void R1_shootHoming2();
    void R1_pairSwing();
    void R1_pairSwung();
    void R1_pair270Lead();
    void R1_pair270Follow();
    void R1_pair270Jump();
    void R1_pairRush();
    void R1_pair270JumpWait();
    void R1_attackFar();
    void R1_callPartner();
    void R1_partnerStart();
    void R1_waitPlayerNear();
    void R1_turnBlow();
    void R1_singleBlow();
    void R1_evadeAttack(); /* after ckEvadeAttack */
    void R1_swingWeapon();
    void R1_attackOm66();
    void R1_shootSpread();
    void R1_takeOm62();
    void R1_reachForPlayer();
    void R1_catch00();
    void R1_catch02();
    void R1_catch03();
    void R1_catch04();
    void R1_catch05();
    void R1_catch06();
    void R1_catch07();
    void R1_catch08();
    void R1_catch12();
    static void setThrowEscape(cEm00 *pEm); /* GUESS: the name; the player has pressed the right button in his throw */
    void R1_catch13();
    void R1_catch14();
    void R1_catch15();
    void R1_catch16();
    void R1_catch17();
    void R1_catch19();
    void R1_catch20();
    void R1_catch22();
    void R1_catch21();
    void R1_catch23();
    void R1_catch24();
    void R1_catch25();
    void R1_catch26();
    void R1_catch27();
    void R1_jumpBehind();
    void R1_catch09();
    void func_0023A138();
    void func_0023A950();
    void R1_rest();
    void func_0023ADB8();
    void R1_guard();
    void R1_startAnger();
    void R1_taunt();
    void R1_tauntFar();
    void func_0023D410();
    void func_0023D568();
    void R1_guardHit();
    void R1_strikeBack();
    void R1_attackEma2();
    void R1_standUp();
    void R1_pickWeapon();
    void R1_jumpToPlace();
    void R1_landToPlace();
    void R1_landToKeepPos();
    void R1_waitOthers(); /* until no other enemy is near */
    void R1_waitPartner();
    void R1_waitPartners();
    void R1_jumpToPartners();
    void R1_landItem();
    void R1_throwOm65();
    void func_002426A0();
    void R1_startFloat();
    void R1_floatToPlace();
    void R1_floatShoot();
    void R1_floatRapidShoot();
    void R1_floatCatch();
    void R1_floatFall();
    void R1_createChildren();
    void R1_fireOmbb();
    void R1_burrow();
    void R1_waitBurrowed();
    void R1_totterAtEdge();
    void R1_returnFromFall();
    void R1_changeForm();
    void R1_createEm1F();
    void R1_callEm0F();
    void R1_takeOffSunglass();
    void R1_putOnSunglass();
    void R1_r302Switch();
    void R1_watchEma2();
    void func_00246D18();
    void func_00246F40();
    void func_00247050();
    void func_00247218();
    void R1_waitStart();
    void func_00247588();
    void func_00247708();
    void func_002477F0();
    static void endSit(cEm00 *pEm); /* GUESS: the name; the player has pressed the button beside him */
    void R1_sitChair();
    void R1_em65Separate();
    void func_00247E60();
    void R1_waitAndStep();
    void R1_step();
    void R1_jumpBack();
    void R1_dizzy();
    void R1_floatToCenter();
    void approachArenaEdge(f32 a);
    void moveArenaEdge(f32 a);
    void setArenaEdge(f32 a);
    void R1_arenaStand();
    void R1_arenaMove();
    void R1_arenaBlow();
    void R1_arenaMoveToPlayer();
    void R1_arenaDown();
    void R1_arenaShoot();
    void func_0024AA68();
    void R1_arenaCatch();
    void R1_arenaChangeSide();
    void func_0024B218();
    void R1_arenaTurnBlow();
    void R1_callEm20();
    int ckClimbWall();
    int ckJumpUp();
    int ckHitBackWall();
    void R0_damage(); /* its states by m_Rno1 from 0 on. GUESS: the names; the number of R1_catched is m_Rno1: the player has seized him, he moves along with the blows of the player */
    void R1_damageLight(); /* 0. GUESS: the names of both; he staggers and soon strikes back or blocks, m_Rno3: drops his weapon as well */
    void R1_damageHeavy(); /* 1, the same after a harder blow: it takes longer */
    void R1_damageSide();
    void R1_damageBlowBack(); /* GUESS: the name; thrown back by a blow, until he lies or hits a wall */
    void R1_damageBlowFar(); /* GUESS: the name; the same with a hard blow; he sweeps others with him */
    void R1_damageBlowAway(); /* flies out of the picture */
    void R1_damagePulled(); /* to a place in front of the player */
    void func_00253DE8();
    void R1_damageLaunch(); /* GUESS: the name; thrown up into the air; m_Rno3: how high */
    void R1_damageJumpOut(); /* ckJumpOut: out of a row of blows, becomes angry */
    void R1_damageSlam(); /* GUESS: the name; struck down to the ground, he bounces and goes on in R1_damageLaunch */
    void R1_damageFloat();
    void R1_damageHead(); /* 12, a blow that can take the head off */
    void R1_damageStandUp(); /* 13 */
    void R1_damageLie(); /* 14, OBJ_ID_EM20 to OBJ_ID_EM22: lies for a while, stands up */
    void R1_damageDizzy(); /* 15, setDizzy */
    void func_00258C40();
    void R1_damageAnger(); /* 17, turns to who has hit him and becomes angry */
    void R1_damageTurn(); /* 18, turns to who has hit him */
    void R1_damageFlat(); /* 19, m_Rno3: pressed flat */
    void R1_damageRecover(); /* 20, gets up again at once */
    void R1_damageEscaped(); /* 21, the player has freed himself from his hold */
    void R1_damageLieLong(); /* 22, falls and lies for 150 frames */
    void R1_damageWall(); /* 23, ckHitBackWall */
    void R1_damageFlyAway(); /* 24, flies until he meets the ground */
    void R1_damageEm75(); /* 25, OBJ_ID_EM75 and OBJ_ID_EM76: vanishes and comes back */
    void R1_damageEm6a(); /* 26 */
    void R1_damageEm6aDir(); /* 27, m_Rno3 from 2 on: the side from which the blow came */
    void R1_catched28();
    void R1_catched29();
    void R1_catched30();
    void R1_catched31();
    void R1_catched32();
    void R1_catched33();
    void R1_catched34();
    void R1_damageThrown(); /* 35, flies through the room up to a wall */
    void R1_catched36();
    void R1_catched37();
    void R1_catched38();
    void R1_catched39();
    void R0_die(); /* its states by m_Rno1 from 0 on. GUESS: the names */
    void R1_die(); /* 0 */
    void R1_dieLying(); /* 1 */
    void R1_dieVanish(); /* 2, the body fades, m_Flag2 0x100000: after effects of its own */
    void R1_dieDevilEvent(); /* 3, SET_FLAG_DEVIL_EVENT */
    void R1_dieCatched(); /* 4, killed by R1_catched30 */
    int createDevil(u32 setFlag, int isForced); /* GUESS: the name; 1: a devil came out of him (FLAG_DEVIL), setFlag: its m_Set.m_Flag */
    void createEm20(); /* GUESS: the name; OBJ_ID_EM6A lets one of three kinds out */
    void createEm0F(); /* GUESS: the name; OBJ_ID_EM78 lets one come, if there is none */
    int getChildNum(); /* GUESS: the name; the enemies that OBJ_ID_EM11 calls */
    void createChild(eObjId id); /* GUESS: the name; OBJ_ID_EM11 calls one more; getChildNum counts them */
    void createEm1F(int no); /* GUESS: the name; OBJ_ID_EM1F makes another one of his kind */
    void setAttack(int damage, int part, int type, int d, s16 e); /* both blows, for moveAttack */
    void setAttack1(int damage, int part, int type, int d, s16 e);
    void setAttack2(int damage, int part, int type, int d, s16 e);
    void getPartsLocalPos(int parts, cVec *pOut); /* GUESS: the name; the place of the part, seen from the enemy */
    void moveAttack(); /* switches the collisions of the blows on while the motion marks it */
    void setAreaBlow(u32 type); /* a blow around him */
    void setCounterBlow(); /* a blow around him after FLAG2_COUNTER_HIT */
    int ckAttackHit(); /* GUESS: the names of this one and the next ones; sets m_IsAttackHit */
    int setNextAttack(); /* 1: a new attack has begun */
    int func_00268068(int a);
    int ckR700FloorAction(); /* GUESS: the name; the state 134 on some kinds of ground in the room r700 */
    void moveDizzyEffect();
    void moveDarkEffect(); /* it glows in the dark world */
    void setAngerColor(MESH *pMesh);
    void moveAngerEffect();
    void dispHands();
    void dispNose();
    void moveNeck();
    void moveEm64Look();
    void moveEm22Swell(); /* some of its parts grow for m_SwellTime */
    void startShake();
    void moveShake();
    void moveEm51Texture();
    void createBomb(int hand); /* GUESS: the names of these three; m_pBomb: 0 on the part 10, 1 on the part 16 */
    void throwBomb(int hand);
    void dropBomb(int hand, int now); /* now: it blows up at once */
    cOmWeapon *createWeapon(eObjId id); /* 0: it could not be made */
    void setWeapon(cOmWeapon *pWeapon, eObjId id); /* GUESS: the names from here to shootHoming2; into the hand */
    void holdWeapon(cOmWeapon *pWeapon, int other); /* on the part 10, other: 16 */
    void attachWeapon(cOmWeapon *pWeapon, int place);
    void dropWeapon();
    void throwWeapon(cOmWeapon *pWeapon, eObjId id, int parts); /* from that part of his to the player */
    void throwBoomerang();
    void createBalls(); /* OBJ_ID_EM11: eight that circle around him, m_pBall */
    void createFollowBall();
    void shootBalls(u32 num, int isAbove); /* the first num of them */
    void breakBalls();
    void shootHoming(cOmWeapon *pWeapon);
    void shootHoming2(cOmWeapon *pWeapon);
    void shoot(int type, u32 no); /* makes the object of a shot */
    void createGroundBlow(int part, int isOther); /* GUESS: the name; OBJ_ID_EM6A: a cOmbe on the ground below one of his parts */
    int setGotoAwayDanger();
    int setGotoOmbb();
    int setGotoKeepPos();
    int setGotoEma2(); /* GUESS: the names of these three; 1: he goes to a cEma2 near him (room r501) */
    int setGotoFarPlace();
    int moveFadeIn(); /* 1: he is still becoming visible */
    void startFadeIn();
    void moveSlopeAng();
    void startPartner(); /* GUESS: the name; the other of his kind in m_pPartner begins the state 101 */
    void startAnger(int a);
    void setAttackWait(int wait, int waitAll); /* frames until it, and until every enemy, may attack again; less at the higher levels */
    int isSeenOrMoving(); /* GUESS: the name; 0: he stands still, far away behind the camera */
    int ckStun(); /* GUESS: the name; 1: m_Stun was high enough, m_DizzyTime begins */
    int isDizzy(); /* m_DizzyTime */
    int isPairAttack();
    int ckSeePlayer();
    void moveSwing();
    void swingPart(int no, f32 swing, f32 pull);
    void moveHang();
    void setNextAfterAttack(); /* the state that follows an attack */
    void setDizzy(); /* GUESS: the name; the state while he is stunned */
    int isSameHeight();
    int ckCatchPlayer();
    void setBackActBtn();
    void setFrontActBtn();
    void initCloth();
    void releaseCloth();
    void moveCloth();
    void getHitPos(cVec *pOut); /* GUESS: the name; the place for the effect of a blow */
    void setHitEffect();
    void setDamageEffect();
    int ckHitWall();
    int setGotoWeapon(); /* 1: it goes to a weapon on the ground */
    int canLostHead(); /* GUESS: the name; not in the Japanese version, not after setNoLost */
    void setLostHead(); /* GUESS: the names of these two; the head comes off, if canLostHead allows it */
    void moveLostHead(); /* it falls and jumps up from the ground */
    void func_00273230();
    void func_00273630();
    void func_00273748();
    int setGotoPlayerSide(f32 distance); /* to a free place in front of the player or beside him */
    int isBackFree(); /* 6 m behind it */
    void dropItem();
    int isPairPartnerReady(); /* m_PairPartnerWait has run out */
    int isPairStartReady(); /* m_PairStartWait has run out */
    void setEyeOff(); /* GUESS: the name; OBJ_ID_EM51 only */
    void moveTexture(); /* GUESS: the name; OBJ_ID_EM65 only */
    cOmItem *searchItem3D1();
    int canGetWeapon(); /* its hands are free and it is of a kind that takes weapons */
    int checkFall(); /* 1: it fell down (SCE_AT_FALL, rooms r200 and r204); m_ReturnPos is the place where it comes back */
    void setGuard(u8 a); /* GUESS: the name; begins ACT_GUARD; m_GuardTime is set by the kind and the level of the game */
    void callVoice(); /* GUESS: the name; one of the voices of his kind */
    void turnPartsToPlayer(); /* GUESS: the name; the part 31 of the kind OBJ_ID_EM0D */
    int ckR700Area(); /* GUESS: the name; 1: he stands in an area of the kind 12 in the room r700 and goes to its middle */
    int ckR403Pair(); /* GUESS: the name; 1: both others in the room r403 are alive, he begins the state 0x7A */
    void setNextAfterDamage(); /* GUESS: the name; the state that follows a blow */
    void ckWaterSplash(); /* he falls through the surface of the water */
    void sinkOnSlope(); /* the model goes down a little on a slope */
    int ckFrontWall(f32 length); /* 1: a wall stands in front of him within the length */
    int isEm63Shooting(); /* GUESS: the name; OBJ_ID_EM64 only: what hangs on him shoots */
    void setEm65Collision(); /* after setEm65Separate */
    int getMotionFlag(); /* GUESS: the name; for the start of a motion */
    void fadeEm6a(); /* transparent while parts of him are near the camera */

    cDamageGive *m_pBlowSphere;     /* 0x670: what strikes the player: a ball in front of him, see moveAttack */
    int m_BlowSphereColl;              /* 0x674 */
    cDamageGive *m_pBlowCylinder;     /* 0x678: the same as a cylinder */
    int m_BlowCylinderColl;              /* 0x67C */
    cDamageGive *m_pBlowAround;     /* 0x680: the same as a ball around him */
    int m_BlowAroundColl;              /* 0x684 */
    cDamageGive *m_pBlowBox;     /* 0x688: the same as a box */
    int m_BlowBoxColl;              /* 0x68C */
    cDamageGive *m_pAreaBlow;     /* 0x690: GUESS: the name; a box around him, see setAreaBlow */
    int m_AreaBlowColl;              /* 0x694 */
    cDamageTake *m_pDamageTake;   /* 0x698 */
    int m_DamageTakeColl[5];      /* 0x69C the collisions of m_pDamageTake, -1: none */
    u8 field_0x6b0[0x4];          /* 0x6B0 */
    cGameObj *m_pPairEm;        /* 0x6B4 */
    u8 field_0x6b8[0x8];          /* 0x6B8 */
    cVec m_ReturnPos;             /* 0x6C0 */
    cVec m_PlacePos;             /* 0x6D0 */
    f32 m_PlaceAng;              /* 0x6E0 */
    cOm60 *m_pBomb[2];        /* 0x6E4 */
    cOmWeapon *m_pHandWeapon;       /* 0x6EC */
    cOmWeapon *m_pActAWeapon;       /* 0x6F0: OBJ_ID_OM66: has motions of its own, cOmWeapon::R1_ACT_A */
    cOmWeapon *m_pEm23Weapon;       /* 0x6F4: OBJ_ID_OM6D of OBJ_ID_EM23; it can lose it */
    cOmWeapon *m_pHoldWeapon;        /* 0x6F8: one in each hand: holdWeapon */
    cOmWeapon *m_pHoldWeapon2;        /* 0x6FC: the other hand */
    cOmWeapon *m_pAttachWeapon;       /* 0x700: belongs to his kind: attachWeapon */
    cOmWeapon *m_pEffectWeapon;       /* 0x704: GUESS: the name; OBJ_ID_OM75, OBJ_ID_OM77, OBJ_ID_OM78: the effects of his blows hang on it */
    cOmWeapon *m_pActBWeapon;       /* 0x708: OBJ_ID_OM6F, OBJ_ID_OM7A: cOmWeapon::R1_ACT_B */
    cOmItem *m_pEatItem;         /* 0x70C */
    cOmWeapon *m_pBall[8];    /* 0x710 */
    cOmWeapon *m_pFollowBall;       /* 0x730 */
    cOmWeapon *m_pLoopWeapon;        /* 0x734: OBJ_ID_OM69 of OBJ_ID_EM52: cOmWeapon::R1_LOOP */
    cOmWeapon *m_pJumpWeapon;       /* 0x738: OBJ_ID_OMB1, which jumps to a cEma2: cOmWeapon::R1_JUMP */
    cObj *m_pPl03;            /* 0x73C: OBJ_ID_PL03 of OBJ_ID_EM52 */
    cEm63 *m_pEm63;                /* 0x740: these hang on it */
    cEm66 *m_pEm66;                /* 0x744 */
    cEm6b *m_pEm6b;                /* 0x748 */
    cEm6c *m_pEm6c;                /* 0x74C: one on each side */
    cEm6c *m_pEm6c2;               /* 0x750 */
    cObj *field_0x754[2];         /* 0x754 */
    f32 m_PlayerAng;              /* 0x75C: how far it would have to turn to the player */
    f32 m_PlayerAngAbs;           /* 0x760: the same without the sign */
    f32 m_BackAng;                /* 0x764: how far the player would have to turn to it */
    f32 m_BackAngAbs;             /* 0x768: the same without the sign */
    f32 m_AttackRate;              /* 0x76C: how strong his blows are, by his kind */
    f32 m_DeathTime;              /* 0x770 when it ends he dies */
    u8 field_0x774[0xC];          /* 0x774 */
    GP_KAGE_WORK m_KageWork[2];   /* 0x780 */
    SET_EM_DATA m_Set;            /* 0x1620 */
    cVec m_KeepPos;            /* 0x1660 */
    f32 m_KeepAng;             /* 0x1670 */
    u8 field_0x1674[0xC];         /* 0x1674 */
    cVec m_LockOnPos;             /* 0x1680 */
    cVec m_TgtPos;            /* 0x1690 */
    cVec m_GoalPos;            /* 0x16A0 the point it walks to: the next one of its way, or the player */
    cVec m_GotoPos;            /* 0x16B0 */
    f32 m_GotoTime;             /* 0x16C0 */
    EM00_GOTO_TYPE m_GotoType;  /* 0x16C4 */
    f32 m_KeepLength;             /* 0x16C8 */
    f32 m_WallRadius;             /* 0x16CC */
    u32 m_Flag;                   /* 0x16D0 */
    u32 m_Flag2;                  /* 0x16D4 */
    u32 m_NearerNum;             /* 0x16D8 how many of the others are nearer to the player */
    int m_AttackWait;             /* 0x16DC: frames until it may attack again: setAttackWait */
    int m_FarAttackWait;             /* 0x16E0: frames until the next attack from far away */
    f32 m_SpecialWait;             /* 0x16E4 GUESS: the name; until its special attacks begin again */
    int m_Anger;             /* 0x16E8 */
    int m_AngerTime;              /* 0x16EC: it is angry as long as this is above 0 */
    f32 m_AngerColorRate;         /* 0x16F0: 1: the usual colour, 0: that of the anger */
    f32 m_LookAng;                /* 0x16F4: how far it turns its head and shoulders to the player */
    int field_0x16f8;             /* 0x16F8 */
    f32 m_ShakeAng;               /* 0x16FC: the upper part of the body shakes: startShake, moveShake */
    u8 m_ShakeCount;              /* 0x1700: odd: to the other side */
    u8 field_0x1701[0x3];         /* 0x1701 */
    f32 m_FadeRate;             /* 0x1704 */
    f32 m_SlopeAng;             /* 0x1708 */
    f32 m_Gravity;             /* 0x170C */
    f32 m_FallSpeed;             /* 0x1710 */
    f32 m_BombWait;             /* 0x1714 */
    f32 m_DeathSeWait;             /* 0x1718 */
    f32 m_UnseenWait;             /* 0x171C */
    f32 m_PairPartnerWait;             /* 0x1720 */
    f32 m_PairStartWait;             /* 0x1724 */
    f32 m_CallWait;             /* 0x1728 */
    f32 m_FloatTime;             /* 0x172C */
    f32 m_FloatWait;             /* 0x1730 */
    f32 m_FallTime;           /* 0x1734: until checkFall looks again */
    f32 m_FloatHeight;             /* 0x1738 */
    f32 m_GuardTime;              /* 0x173C: it blocks as long as this is above 0 */
    f32 m_NoGuardTime;            /* 0x1740: after a blow through its guard it does not block or dodge */
    f32 m_BurrowWait;             /* 0x1744 */
    f32 field_0x1748;             /* 0x1748 */
    f32 m_SunglassWait;             /* 0x174C */
    f32 m_SunglassOffTime;             /* 0x1750 */
    f32 field_0x1754;             /* 0x1754 */
    f32 m_SlopeSink;              /* 0x1758 sinkOnSlope */
    f32 field_0x175c;             /* 0x175C */
    f32 field_0x1760;             /* 0x1760 */
    f32 m_SeparateWait;             /* 0x1764 */
    f32 field_0x1768;             /* 0x1768 */
    f32 m_ArenaDownTime;             /* 0x176C */
    f32 m_NoHitTime;             /* 0x1770 */
    MESH *m_pRightHandMesh[3];        /* 0x1774: RH_00 to RH_02 */
    MESH *m_pLeftHandMesh[3];        /* 0x1780: LH_00 to LH_02 */
    MESH *m_pHeadMesh[3];        /* 0x178C: HD_00, HD_00_mip, HD_01 */
    MESH *m_pBodyMesh;           /* 0x1798: body or niku, by his kind */
    MESH *m_pNoseMesh;            /* 0x179C */
    cGameObj *m_pPartner;       /* 0x17A0 */
    int m_DamageSum;             /* 0x17A4: all damage that he took */
    int m_FormDamage;             /* 0x17A8 OBJ_ID_EM75, OBJ_ID_EM76: since R1_changeForm */
    int m_HpOld;                  /* 0x17AC: the energy before the last blow; a blow that is blocked gives it back */
    u8 m_DamageTexTime;              /* 0x17B0: after a blow another texture flickers */
    u8 m_OmbbNo;              /* 0x17B1 */
    u8 field_0x17b2[0x2];         /* 0x17B2 */
    int m_LastDamage;             /* 0x17B4 */
    u8 m_JumpOutLevel;              /* 0x17B8 */
    u8 m_DodgeLevel;              /* 0x17B9 */
    u8 m_StrikeBackLevel;              /* 0x17BA */
    u8 m_CanGuard;              /* 0x17BB */
    u8 m_EvadeLevel;              /* 0x17BC */
    u8 field_0x17bd;              /* 0x17BD */
    u8 m_Form;              /* 0x17BE */
    u8 m_HitCount;                /* 0x17BF: blows since it blocked the last time: ckGuardByHits */
    u8 field_0x17c0;              /* 0x17C0 */
    u8 m_IsStrong;              /* 0x17C1 GUESS: the name; 0: some blows kill it at once */
    u8 m_IsSplashed;              /* 0x17C2: ckWaterSplash was there already */
    u8 m_IsMirror;              /* 0x17C3 its motions run mirrored: getMotionFlag */
    int m_DamageSeBlk;             /* 0x17C4 */
    s16 m_DamageSeNo;             /* 0x17C8 */
    s16 field_0x17ca;             /* 0x17CA */
    f32 m_DizzyTime;              /* 0x17CC: while it is stunned */
    u32 m_FrameSlot;             /* 0x17D0 */
    f32 m_SwellMax;               /* 0x17D4 */
    u8 field_0x17d8[0x8];         /* 0x17D8 */
    CLOTH_INFO m_Cloth;           /* 0x17E0 */
    PEN_INFO *m_pPen;             /* 0x1860 */
    u8 m_IsAttackHit;             /* 0x1864: its attack has hit the player: ckAttackHit */
    s8 m_SwellTime;               /* 0x1865: GUESS: the name; moveEm22Swell */
    u8 field_0x1866;              /* 0x1866 */
    u8 field_0x1867;              /* 0x1867 */
    u8 m_IsAlphaMode;              /* 0x1868 */
    s8 m_HomingNum;              /* 0x1869 what is left for R1_shootHoming */
    s8 m_TexTime;                 /* 0x186A: until moveTexture changes the texture again */
    u8 m_Stage;              /* 0x186B the stage, or that of the arena: how strong his attacks are */
    s8 m_SeparateSeWait;              /* 0x186C */
    u8 field_0x186d[0x3];         /* 0x186D */
    int m_Blow1Part;             /* 0x1870 */
    int m_Blow1Damage;             /* 0x1874 */
    int m_Blow1Type;             /* 0x1878 */
    int field_0x187c;             /* 0x187C */
    s16 field_0x1880;             /* 0x1880 */
    u8 field_0x1882[0x2];         /* 0x1882 */
    int m_Blow2Part;             /* 0x1884 */
    int m_Blow2Damage;             /* 0x1888 */
    int m_Blow2Type;             /* 0x188C */
    int field_0x1890;             /* 0x1890 */
    s16 field_0x1894;             /* 0x1894 */
    u8 field_0x1896[0xA];         /* 0x1896 */
    cVec m_LimbPosOld[4][2];      /* 0x18A0: the end and the start of arms and legs in the last frame, for swingPart */
    f32 field_0x1920[8];          /* 0x1920 */
    f32 field_0x1940;             /* 0x1940 */
    u8 field_0x1944[0xC];         /* 0x1944 */
    cVec field_0x1950;            /* 0x1950 */
    f32 field_0x1960;             /* 0x1960 */
    cEm12 *m_pEm12;          /* 0x1964 */
    cEm7a *m_pEm7a;          /* 0x1968 */
    cEm53 *m_pEm53;          /* 0x196C */
    cEm57 *m_pEm57;          /* 0x1970 */
    cEm7f *m_pEm7f;          /* 0x1974 */
    u8 field_0x1978[0x8];         /* 0x1978 */
    /* size 0x1980 */
};

#endif
