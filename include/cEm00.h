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
        FLAG_HEAD_LOST = 0x40000000     /* its head is off and falls */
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
        FLAG2_NECK_OFF = 0x80000000 /* setNeckMoveOff */
    };
    /* m_Set.m_Flag */
    enum {
        SET_FLAG_DEVIL_EVENT = 0x800000 /* setDevilEventFlag */
    };
    /* what a motion marks in field_0x3ac. GUESS: the names */
    enum {
        SEQ_BLOW1 = 0x1, /* the first of the two blows of setAttack1 and setAttack2 can hit now */
        SEQ_BLOW2 = 0x2, /* the second one */
        SEQ_BLOW = SEQ_BLOW1 | SEQ_BLOW2,
        SEQ_NEXT = 0x10 /* the next attack may begin */
    };
    /* m_Rno1 while it acts (m_Rno0 0) */
    enum {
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
    /* GUESS: the name; the game only shows its code. In an attack m_WorkI[0] is the time while he turns to the player;
       it is shorter at the lower levels */
    void scaleTurnTime() {
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_WorkI[0] = (int)(m_WorkI[0] * 0.75f);
            break;
        case 2:
            m_WorkI[0] = (int)(m_WorkI[0] * 0.8f);
            break;
        case 3:
        case 4:
            m_WorkI[0] = (int)(m_WorkI[0] * 0.9f);
            break;
        case 5:
            break;
        }
    }
    /* GUESS: the name; the game only shows its code. The higher the level, the larger field_0x16d8 may be */
    int canAttackAtLevel() {
        int ret = 1;

        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            if (field_0x16d8 >= 1) {
                ret = 0;
            }
            break;
        case 2:
            if (field_0x16d8 >= 2) {
                ret = 0;
            }
            break;
        case 3:
            if (field_0x16d8 >= 3) {
                ret = 0;
            }
            break;
        case 4:
            if (field_0x16d8 >= 3) {
                ret = 0;
            }
            break;
        case 5:
            if (field_0x16d8 >= 100) {
                ret = 0;
            }
            break;
        }
        return ret;
    }
    cParts *getBodyParts(int no) { return getParts(no); } /* GUESS: the name; moveNeck and moveShake go through it */
    int isKind(eObjId id) { return field_0x564 == id; } /* GUESS: the name */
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
    void GetPlMotion(EM00_PLMOT_TYPE type, f32 a, f32 b);
    int ckDown();
    int CkDevilEvent();
    void setSitChair(const cVec &pos, f32 ang);
    void setDevilFlag();
    void setDevilEventFlag();
    void setNeckMoveOff();
    void setNeckMoveOn();

    /* by address; what they do is not known yet */
    void entryPartsData();
    void func_00208260();
    int setupKindModel();
    int ckDamage(); /* GUESS: the name; 1: a blow has changed the state */
    int func_0020CAC8(int a);
    int func_0020CD00();
    int func_0020D138();
    int func_0020D140();
    int func_0020D398();
    int func_0020DA18();
    int func_0020DCF0();
    int func_0020E480();
    int func_0020EF08();
    void clearBlows();
    void func_0020F3C0();
    void func_0020FBB8();
    void func_00210EE8();
    void func_002112F0();
    void func_00211C08();
    void func_00212C08();
    void func_002130C8();
    void func_00213710();
    void func_00213EA8();
    void func_00214298();
    void func_002147D0();
    void func_00214DE0();
    void func_00215D40();
    void func_00216078();
    void func_00216760();
    void func_00216B58();
    void func_002170B8();
    void func_00217310();
    void func_00217560();
    void func_00217980();
    void func_00218C48();
    void func_0021A218();
    void func_0021A538();
    void func_0021FD50();
    void func_00223470();
    void func_002236E8();
    void func_00224090();
    void func_00224A28();
    void func_00225110();
    void func_002256C8();
    void func_002258C0();
    void func_00225E30();
    void func_002261C8();
    void func_00226450();
    void func_002266F0();
    void func_002269F0();
    void func_002274A0();
    void func_002276B0();
    void func_00227BB0();
    void func_00227CA8();
    void func_00227FE8();
    void func_002282B8();
    void func_002284C8();
    void func_002289B8();
    void func_00228E18();
    void func_00229268();
    void func_002294E0();
    void func_002299C0();
    void func_00229D08();
    void func_0022A258();
    void func_0022A3F8();
    void func_0022A8D0();
    void func_0022ACE0();
    void func_0022AF90();
    void func_0022B358();
    void func_0022B790();
    void func_0022B9E0();
    void func_0022BD10();
    void func_0022C1A8();
    void func_0022C3F8();
    void func_0022CBC8();
    void func_0022D938();
    void func_0022DFF0();
    void func_0022E6A0();
    void func_0022E9E8();
    void func_0022F698();
    void func_0022FAE0();
    void func_00230F20();
    void func_002311A8();
    void func_00231300();
    void func_00231AC0();
    void func_00232500();
    void func_00233248();
    void func_00233738();
    void func_00233DD8();
    void func_00234368();
    void func_002349F8();
    void func_00234D30();
    void func_00235DB8();
    void func_00236190();
    void func_002363E8();
    void func_002367C0();
    void func_00236C60();
    void func_00236D98();
    void func_00236ED0();
    void func_00237078();
    void func_002373B0();
    void func_002376C0();
    void func_002376D0();
    void func_00237AB0();
    void func_00237E90();
    void func_00237F98();
    void func_002380D0();
    void func_002383D0();
    void func_002387B8();
    void func_00238898();
    void func_00238C50();
    void func_00238F10();
    void func_00239240();
    void func_00239570();
    void func_00239698();
    void func_002397C0();
    void func_00239B88();
    void func_0023A010();
    void func_0023A138();
    void func_0023A950();
    void func_0023AAD0();
    void func_0023ADB8();
    void func_0023AFD8();
    void func_0023B678();
    void func_0023B968();
    void func_0023C620();
    void func_0023D410();
    void func_0023D568();
    void func_0023D7D0();
    void func_0023E6B0();
    void func_0023F028();
    void func_0023F5C8();
    void func_0023F970();
    void func_0023FA88();
    void func_00240548();
    void func_00240FA0();
    void func_002412A8();
    void func_00241500();
    void func_00241908();
    void func_00241C18();
    void func_00241EB0();
    void func_00242388();
    void func_002426A0();
    void func_00242880();
    void func_00242B68();
    void func_00243408();
    void func_002439A0();
    void func_00243FA0();
    void func_00244398();
    void func_00244610();
    void func_00244708();
    void func_002448E0();
    void func_00244CF8();
    void func_00244FC8();
    void func_00245538();
    void func_002457D0();
    void func_00245A18();
    void func_00246088();
    void func_002461F0();
    void func_00246370();
    void func_002464E0();
    void func_00246698();
    void func_00246D18();
    void func_00246F40();
    void func_00247050();
    void func_00247218();
    void func_00247320();
    void func_00247588();
    void func_00247708();
    void func_002477F0();
    static void endSit(cEm00 *pEm); /* GUESS: the name; the player has pressed the button beside him */
    void func_002478D8();
    void func_00247B18();
    void func_00247E60();
    void func_00248058();
    void func_00248738();
    void func_00248D00();
    void func_00248FE0();
    void func_00249250();
    void approachArenaEdge(f32 a);
    void moveArenaEdge(f32 a);
    void setArenaEdge(f32 a);
    void func_00249960();
    void func_00249AB0();
    void func_00249EF8();
    void func_0024A0B0();
    void func_0024A518();
    void func_0024A768();
    void func_0024AA68();
    void func_0024ABC0();
    void func_0024AE50();
    void func_0024B218();
    void func_0024B3D0();
    void func_0024B660();
    int ckClimbWall();
    int ckJumpUp();
    int ckHitBackWall();
    void func_0024C0F0();
    void func_0024C3C8();
    void func_0024DA80();
    void func_0024F050();
    void func_0024F638();
    void func_002508D8();
    void func_00252070();
    void func_00253048();
    void func_00253DE8();
    void func_00254450();
    void func_002557F8();
    void func_00255EB0();
    void func_00256898();
    void func_00257560();
    void func_00257948();
    void func_00257E90();
    void func_002580B8();
    void func_00258C40();
    void func_00258D80();
    void func_002591F8();
    void func_00259548();
    void func_00259A88();
    void func_0025A3E8();
    void func_0025A920();
    void func_0025AB70();
    void func_0025ADC0();
    void func_0025B158();
    void func_0025B5A8();
    void func_0025B6E8();
    void func_0025B9F0();
    void func_0025BCC0();
    void func_0025C010();
    void func_0025C1D0();
    void func_0025C5D8();
    void func_0025C830();
    void func_0025CCC0();
    void func_0025D0B8();
    void func_0025D678();
    void func_0025DB70();
    void func_0025DE58();
    void func_0025E248();
    void func_0025E600();
    void func_0025E790();
    void func_0025ED00();
    void func_0025F1F0();
    void func_0025FA18();
    void func_0025FCF8();
    int func_0025FE30(u32 a, int b);
    void createEm20(); /* GUESS: the name; OBJ_ID_EM6A lets one of three kinds out */
    void func_00260438();
    int getChildNum(); /* GUESS: the name; the enemies that OBJ_ID_EM11 calls */
    void func_002606E8(eObjId id);
    void createEm1F(int no); /* GUESS: the name; OBJ_ID_EM1F makes another one of his kind */
    void setAttack(int damage, int part, int type, int d, s16 e); /* both blows, for moveAttack */
    void setAttack1(int damage, int part, int type, int d, s16 e);
    void setAttack2(int damage, int part, int type, int d, s16 e);
    void getPartsLocalPos(int parts, cVec *pOut); /* GUESS: the name; the place of the part, seen from the enemy */
    void moveAttack(); /* switches the collisions of the blows on while the motion marks it */
    void setAreaBlow(u32 type); /* a blow around him */
    void setCounterBlow(f32 radius);
    void setCounterBlow(); /* a blow around him after FLAG2_COUNTER_HIT */
    int ckAttackHit(); /* GUESS: the names of this one and the next ones; sets m_IsAttackHit */
    int setNextAttack(); /* 1: a new attack has begun */
    int func_00268068(int a);
    int ckR700FloorAction(); /* GUESS: the name; the state 134 on some kinds of ground in the room r700 */
    void moveDizzyEffect();
    void moveDarkEffect(); /* it glows in the dark world */
    void setAngerColor(MESH *pMesh);
    void moveAngerEffect();
    void func_00268DC8();
    void dispNose();
    void moveNeck();
    void moveEm64Look();
    void moveEm22Swell(); /* some of its parts grow for m_SwellTime */
    void startShake();
    void moveShake();
    void moveEm51Texture();
    void createBomb(int hand); /* GUESS: the names of these three; field_0x6e4: 0 on the part 10, 1 on the part 16 */
    void throwBomb(int hand);
    void dropBomb(int hand, int now); /* now: it blows up at once */
    cOmWeapon *createWeapon(eObjId id); /* 0: it could not be made */
    void setWeapon(cOmWeapon *pWeapon, eObjId id); /* GUESS: the names from here to shootHoming2; into the hand */
    void holdWeapon(cOmWeapon *pWeapon, int other); /* on the part 10, other: 16 */
    void attachWeapon(cOmWeapon *pWeapon, int place);
    void dropWeapon();
    void throwWeapon(cOmWeapon *pWeapon, eObjId id, int parts); /* from that part of his to the player */
    void throwBoomerang();
    void createBalls(); /* OBJ_ID_EM11: eight that circle around him, field_0x710 */
    void createFollowBall();
    void shootBalls(u32 num, int isAbove); /* the first num of them */
    void breakBalls();
    void shootHoming(cOmWeapon *pWeapon);
    void shootHoming2(cOmWeapon *pWeapon);
    void shoot(int type, int no); /* makes the object of a shot */
    void func_0026DB00(int a, int b);
    int setGotoAwayDanger();
    int setGotoOmbb();
    int setGotoKeepPos();
    int setGotoEma2(); /* GUESS: the names of these three; 1: he goes to a cEma2 near him (room r501) */
    int setGotoFarPlace();
    int moveFadeIn(); /* 1: he is still becoming visible */
    void startFadeIn();
    void moveSlopeAng();
    void func_0026EC60();
    void startAnger(int a);
    void setAttackWait(int wait, int waitAll); /* frames until it, and until every enemy, may attack again; less at the higher levels */
    int func_0026EF60();
    int ckStun(); /* GUESS: the name; 1: m_Stun was high enough, m_DizzyTime begins */
    int isDizzy(); /* m_DizzyTime */
    int func_0026F308();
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
    void func_002717D0();
    void func_00271810();
    int func_00271EB0();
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
    int func_00273EB8(); /* field_0x1720 has run out */
    int func_00273EE0(); /* field_0x1724 has run out */
    void setEyeOff(); /* GUESS: the name; OBJ_ID_EM51 only */
    void moveTexture(); /* GUESS: the name; OBJ_ID_EM65 only */
    cOmItem *searchItem3D1();
    int canGetWeapon(); /* its hands are free and it is of a kind that takes weapons */
    int checkFall(); /* 1: it fell down (SCE_AT_FALL, rooms r200 and r204); field_0x6c0 is the place where it comes back */
    void setGuard(u8 a); /* GUESS: the name; begins ACT_GUARD; m_GuardTime is set by the kind and the level of the game */
    void func_002744E0();
    void turnPartsToPlayer(); /* GUESS: the name; the part 31 of the kind OBJ_ID_EM0D */
    int ckR700Area(); /* GUESS: the name; 1: he stands in an area of the kind 12 in the room r700 and goes to its middle */
    int ckR403Pair(); /* GUESS: the name; 1: both others in the room r403 are alive, he begins the state 0x7A */
    void setNextAfterDamage(); /* GUESS: the name; the state that follows a blow */
    void ckWaterSplash(); /* he falls through the surface of the water */
    void sinkOnSlope(); /* the model goes down a little on a slope */
    int ckFrontWall(f32 length); /* 1: a wall stands in front of him within the length */
    int func_00275D68();
    void setEm65Collision(); /* after setEm65Separate */
    int getMotionFlag(); /* GUESS: the name; for the start of a motion */
    void fadeEm6a(); /* transparent while parts of him are near the camera */

    cDamageGive *field_0x670;     /* 0x670 */
    int field_0x674;              /* 0x674 */
    cDamageGive *field_0x678;     /* 0x678 */
    int field_0x67c;              /* 0x67C */
    cDamageGive *field_0x680;     /* 0x680 */
    int field_0x684;              /* 0x684 */
    cDamageGive *field_0x688;     /* 0x688 */
    int field_0x68c;              /* 0x68C */
    cDamageGive *field_0x690;     /* 0x690 */
    int field_0x694;              /* 0x694 */
    cDamageTake *m_pDamageTake;   /* 0x698 */
    int m_DamageTakeColl[5];      /* 0x69C the collisions of m_pDamageTake, -1: none */
    u8 field_0x6b0[0x4];          /* 0x6B0 */
    cGameObj *field_0x6b4;        /* 0x6B4 */
    u8 field_0x6b8[0x8];          /* 0x6B8 */
    cVec field_0x6c0;             /* 0x6C0 */
    cVec field_0x6d0;             /* 0x6D0 */
    f32 field_0x6e0;              /* 0x6E0 */
    cOm60 *field_0x6e4[2];        /* 0x6E4 */
    cOmWeapon *field_0x6ec;       /* 0x6EC */
    cOmWeapon *field_0x6f0;       /* 0x6F0 */
    cOmWeapon *field_0x6f4;       /* 0x6F4 */
    cOmBase *field_0x6f8;         /* 0x6F8 */
    cOmBase *field_0x6fc;         /* 0x6FC */
    cOmWeapon *field_0x700;       /* 0x700 */
    cOmWeapon *field_0x704;       /* 0x704 */
    cOmWeapon *field_0x708;       /* 0x708 */
    cOmItem *field_0x70c;         /* 0x70C */
    cOmWeapon *field_0x710[8];    /* 0x710 */
    cOmWeapon *field_0x730;       /* 0x730 */
    cOmBase *field_0x734;         /* 0x734 */
    cOmWeapon *field_0x738;       /* 0x738 */
    cObj *field_0x73c;            /* 0x73C */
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
    f32 field_0x76c;              /* 0x76C */
    f32 field_0x770;              /* 0x770 */
    u8 field_0x774[0xC];          /* 0x774 */
    GP_KAGE_WORK m_KageWork[2];   /* 0x780 */
    SET_EM_DATA m_Set;            /* 0x1620 */
    cVec field_0x1660;            /* 0x1660 */
    f32 field_0x1670;             /* 0x1670 */
    u8 field_0x1674[0xC];         /* 0x1674 */
    cVec m_LockOnPos;             /* 0x1680 */
    cVec field_0x1690;            /* 0x1690 */
    cVec field_0x16a0;            /* 0x16A0 */
    cVec field_0x16b0;            /* 0x16B0 */
    f32 field_0x16c0;             /* 0x16C0 */
    EM00_GOTO_TYPE field_0x16c4;  /* 0x16C4 */
    f32 field_0x16c8;             /* 0x16C8 */
    f32 field_0x16cc;             /* 0x16CC */
    u32 m_Flag;                   /* 0x16D0 */
    u32 m_Flag2;                  /* 0x16D4 */
    u32 field_0x16d8;             /* 0x16D8 */
    int m_AttackWait;             /* 0x16DC: frames until it may attack again: setAttackWait */
    int field_0x16e0;             /* 0x16E0 */
    f32 field_0x16e4;             /* 0x16E4 */
    int field_0x16e8;             /* 0x16E8 */
    int m_AngerTime;              /* 0x16EC: it is angry as long as this is above 0 */
    f32 m_AngerColorRate;         /* 0x16F0: 1: the usual colour, 0: that of the anger */
    f32 m_LookAng;                /* 0x16F4: how far it turns its head and shoulders to the player */
    int field_0x16f8;             /* 0x16F8 */
    f32 m_ShakeAng;               /* 0x16FC: the upper part of the body shakes: startShake, moveShake */
    u8 m_ShakeCount;              /* 0x1700: odd: to the other side */
    u8 field_0x1701[0x3];         /* 0x1701 */
    f32 field_0x1704;             /* 0x1704 */
    f32 field_0x1708;             /* 0x1708 */
    f32 field_0x170c;             /* 0x170C */
    f32 field_0x1710;             /* 0x1710 */
    f32 field_0x1714;             /* 0x1714 */
    f32 field_0x1718;             /* 0x1718 */
    f32 field_0x171c;             /* 0x171C */
    f32 field_0x1720;             /* 0x1720 */
    f32 field_0x1724;             /* 0x1724 */
    f32 field_0x1728;             /* 0x1728 */
    f32 field_0x172c;             /* 0x172C */
    f32 field_0x1730;             /* 0x1730 */
    f32 m_FallTime;           /* 0x1734: until checkFall looks again */
    f32 field_0x1738;             /* 0x1738 */
    f32 m_GuardTime;              /* 0x173C: it blocks as long as this is above 0 */
    f32 field_0x1740;             /* 0x1740 */
    f32 field_0x1744;             /* 0x1744 */
    f32 field_0x1748;             /* 0x1748 */
    f32 field_0x174c;             /* 0x174C */
    f32 field_0x1750;             /* 0x1750 */
    f32 field_0x1754;             /* 0x1754 */
    f32 m_SlopeSink;              /* 0x1758 sinkOnSlope */
    f32 field_0x175c;             /* 0x175C */
    f32 field_0x1760;             /* 0x1760 */
    f32 field_0x1764;             /* 0x1764 */
    f32 field_0x1768;             /* 0x1768 */
    f32 field_0x176c;             /* 0x176C */
    f32 field_0x1770;             /* 0x1770 */
    MESH *field_0x1774[3];        /* 0x1774 */
    MESH *field_0x1780[3];        /* 0x1780 */
    MESH *field_0x178c[3];        /* 0x178C */
    MESH *field_0x1798;           /* 0x1798 */
    MESH *m_pNoseMesh;            /* 0x179C */
    cGameObj *field_0x17a0;       /* 0x17A0 */
    int field_0x17a4;             /* 0x17A4 */
    int field_0x17a8;             /* 0x17A8 */
    int m_HpOld;                  /* 0x17AC: the energy before the last blow; a blow that is blocked gives it back */
    u8 field_0x17b0;              /* 0x17B0 */
    u8 field_0x17b1;              /* 0x17B1 */
    u8 field_0x17b2[0x2];         /* 0x17B2 */
    int field_0x17b4;             /* 0x17B4 */
    u8 field_0x17b8;              /* 0x17B8 */
    u8 field_0x17b9;              /* 0x17B9 */
    u8 field_0x17ba;              /* 0x17BA */
    u8 field_0x17bb;              /* 0x17BB */
    u8 field_0x17bc;              /* 0x17BC */
    u8 field_0x17bd;              /* 0x17BD */
    u8 field_0x17be;              /* 0x17BE */
    u8 field_0x17bf;              /* 0x17BF */
    u8 field_0x17c0;              /* 0x17C0 */
    u8 field_0x17c1;              /* 0x17C1 */
    u8 field_0x17c2;              /* 0x17C2 */
    u8 field_0x17c3;              /* 0x17C3 */
    int field_0x17c4;             /* 0x17C4 */
    s16 field_0x17c8;             /* 0x17C8 */
    s16 field_0x17ca;             /* 0x17CA */
    f32 m_DizzyTime;              /* 0x17CC: while it is stunned */
    u32 field_0x17d0;             /* 0x17D0 */
    f32 m_SwellMax;               /* 0x17D4 */
    u8 field_0x17d8[0x8];         /* 0x17D8 */
    CLOTH_INFO m_Cloth;           /* 0x17E0 */
    PEN_INFO *m_pPen;             /* 0x1860 */
    u8 m_IsAttackHit;             /* 0x1864: its attack has hit the player: ckAttackHit */
    s8 m_SwellTime;               /* 0x1865: GUESS: the name; moveEm22Swell */
    u8 field_0x1866;              /* 0x1866 */
    u8 field_0x1867;              /* 0x1867 */
    u8 field_0x1868;              /* 0x1868 */
    s8 field_0x1869;              /* 0x1869 */
    s8 m_TexTime;                 /* 0x186A: until moveTexture changes the texture again */
    u8 field_0x186b;              /* 0x186B */
    s8 field_0x186c;              /* 0x186C */
    u8 field_0x186d[0x3];         /* 0x186D */
    int field_0x1870;             /* 0x1870 */
    int field_0x1874;             /* 0x1874 */
    int field_0x1878;             /* 0x1878 */
    int field_0x187c;             /* 0x187C */
    s16 field_0x1880;             /* 0x1880 */
    u8 field_0x1882[0x2];         /* 0x1882 */
    int field_0x1884;             /* 0x1884 */
    int field_0x1888;             /* 0x1888 */
    int field_0x188c;             /* 0x188C */
    int field_0x1890;             /* 0x1890 */
    s16 field_0x1894;             /* 0x1894 */
    u8 field_0x1896[0xA];         /* 0x1896 */
    cVec field_0x18a0[4][2];      /* 0x18A0 */
    f32 field_0x1920[8];          /* 0x1920 */
    f32 field_0x1940;             /* 0x1940 */
    u8 field_0x1944[0xC];         /* 0x1944 */
    cVec field_0x1950;            /* 0x1950 */
    f32 field_0x1960;             /* 0x1960 */
    cEm12 *field_0x1964;          /* 0x1964 */
    cObj *field_0x1968;           /* 0x1968 */
    cEm53 *field_0x196c;          /* 0x196C */
    cEm57 *field_0x1970;          /* 0x1970 */
    cObj *field_0x1974;           /* 0x1974 */
    u8 field_0x1978[0x8];         /* 0x1978 */
    /* size 0x1980 */
};

#endif
