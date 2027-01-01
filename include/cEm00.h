#ifndef CEM00_H
#define CEM00_H

#include "types.h"
#include "cCoreSave.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "emCloth.h"
#include "gp.h"
#include "manParts.h"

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
    EM00_GOTO_15 = 15,
    EM00_GOTO_EMA2 = 16 /* setGotoEma2 */
};
#define EM00_GOTO_NO_LIMIT 999999.9f /* the time of setGoto: until it is there */

/* the motions of the player while an enemy holds him, GetPlMotion. GUESS: the names, after the state of pl00 that asks for them; the number: in the order of its steps */
enum EM00_PLMOT_TYPE {
    EM00_PLMOT_CATCHED00_1 = 0,
    EM00_PLMOT_CATCHED00_2 = 1,
    EM00_PLMOT_CATCHED00_3 = 2,
    EM00_PLMOT_CATCHED01_1 = 3,
    EM00_PLMOT_CATCHED01_2 = 4,
    EM00_PLMOT_CATCHED01_3 = 5,
    EM00_PLMOT_CATCHED02_1 = 6,
    EM00_PLMOT_CATCHED03_1 = 7,
    EM00_PLMOT_CATCHED03_2 = 8,
    EM00_PLMOT_CATCHED03_3 = 9,
    EM00_PLMOT_CATCHED03_4 = 10,
    EM00_PLMOT_CATCHED04_1 = 11,
    EM00_PLMOT_CATCHED04_2 = 12,
    EM00_PLMOT_CATCHED04_3 = 13,
    EM00_PLMOT_CATCHED04_4 = 14,
    EM00_PLMOT_CATCHED05_1 = 15,
    EM00_PLMOT_CATCHED06_1 = 16,
    EM00_PLMOT_CATCHED07_1 = 17,
    EM00_PLMOT_CATCHED07_2 = 18,
    EM00_PLMOT_CATCHED08_1 = 19,
    EM00_PLMOT_CATCHED08_2 = 20,
    EM00_PLMOT_CATCHED12_1 = 21,
    EM00_PLMOT_CATCHED12_2 = 22,
    EM00_PLMOT_CATCHED13_1 = 23,
    EM00_PLMOT_CATCHED13_2 = 24,
    EM00_PLMOT_CATCHED14_1 = 25,
    EM00_PLMOT_CATCHED14_2 = 26,
    EM00_PLMOT_CATCHED15_1 = 27,
    EM00_PLMOT_CATCHED16_1 = 28,
    EM00_PLMOT_CATCHED16_2 = 29,
    EM00_PLMOT_CATCHED17_1 = 30,
    EM00_PLMOT_CATCHED17_2 = 31,
    EM00_PLMOT_CATCHED18_1 = 32,
    EM00_PLMOT_CATCHED09_1 = 33,
    EM00_PLMOT_CATCHED10_1 = 34,
    EM00_PLMOT_CATCHED20_1 = 35,
    EM00_PLMOT_CATCHED20_3 = 36,
    EM00_PLMOT_CATCHED20_2 = 37,
    EM00_PLMOT_CATCHED19_1 = 38,
    EM00_PLMOT_CATCHED19_2 = 39,
    EM00_PLMOT_CATCHED11_1 = 40,
    EM00_PLMOT_CATCHED11_2 = 41,
    EM00_PLMOT_CATCHED11_4 = 42,
    EM00_PLMOT_CATCHED11_3 = 43,
    EM00_PLMOT_CATCHED21_1 = 44,
    EM00_PLMOT_CATCHED22_1 = 45,
    EM00_PLMOT_CATCHED23_1 = 46,
    EM00_PLMOT_CATCHED23_2 = 47,
    EM00_PLMOT_CATCHED24_1 = 48,
    EM00_PLMOT_CATCHED24_2 = 49,
    EM00_PLMOT_CATCHED25_1 = 50,
    EM00_PLMOT_CATCHED26_1 = 51,
    EM00_PLMOT_CATCHED27_1 = 52,
    EM00_PLMOT_CATCHED27_2 = 53,
    EM00_PLMOT_CATCHED27_3 = 54,
    EM00_PLMOT_CATCHED27_4 = 55,
    EM00_PLMOT_CATCHED29_1 = 56,
    EM00_PLMOT_CATCHED30_1 = 57,
    EM00_PLMOT_CATCHED31_1 = 58,
    EM00_PLMOT_CATCHED31_2 = 59,
    EM00_PLMOT_CATCHED31_3 = 60,
    EM00_PLMOT_CATCHED32_1 = 61,
    EM00_PLMOT_CATCHED33_1 = 62,
    EM00_PLMOT_CATCHED33_2 = 63,
    EM00_PLMOT_CATCHED33_4 = 64,
    EM00_PLMOT_CATCHED33_3 = 65,
    EM00_PLMOT_CATCHED34_1 = 66,
    EM00_PLMOT_CATCHED34_2 = 67,
    EM00_PLMOT_CATCHED34_3 = 68,
    EM00_PLMOT_CATCHED35_1 = 69,
    EM00_PLMOT_CATCHED35_2 = 70,
    EM00_PLMOT_CATCHED35_3 = 71,
    EM00_PLMOT_CATCHED35_4 = 72,
    EM00_PLMOT_CATCHED36_1 = 73,
    EM00_PLMOT_CATCHED36_2 = 74,
    EM00_PLMOT_CATCHED36_3 = 75,
    EM00_PLMOT_CATCHED37_1 = 76,
    EM00_PLMOT_CATCHED37_2 = 77,
    EM00_PLMOT_CATCHED37_3 = 78,
    EM00_PLMOT_CATCHED38_1 = 79,
    EM00_PLMOT_CATCHED38_2 = 80,
    EM00_PLMOT_CATCHED38_3 = 81,
    EM00_PLMOT_CATCHED39_1 = 82,
    EM00_PLMOT_CATCH_WEAK_1 = 83,
    EM00_PLMOT_CATCHED41_1 = 84,
    EM00_PLMOT_CATCHED41_2 = 85,
    EM00_PLMOT_CATCHED41_3 = 86,
    EM00_PLMOT_CATCHED41_4 = 87
};

/* an enemy that fights like a man */
class cEm00 : public cEmBase {
public:
    enum {
        DAMAGE_COLL_NUM = 5,
        BOMB_NUM = 2,
        BALL_NUM = 8,
        HAND_MESH_NUM = 3,
        HEAD_MESH_NUM = 3
    };
    /* m_Flag */
    enum {
        FLAG_ACTIVE = 0x2, /* CkActive: it has noticed the player */
        FLAG_NO_FLINCH = 0x20, /* GUESS: the name; as SEQ_JUMP: a blow only shakes it */
        FLAG_DIZZY_EFFECT = 0x80, /* the effect of m_DizzyTime is there */
        FLAG_DARK_EFFECT = 0x100, /* the effect of moveDarkEffect is there */
        FLAG_DEVIL = 0x200, /* GUESS: the name; setDevilFlag sets it together with FLAG2_DEVIL */
        FLAG_LOOK_PLAYER = 0x400, /* turns its head to the player */
        FLAG_ANGER_EFFECT = 0x800, /* the effect of the anger is there */
        FLAG_NO_AREA_BLOW = 0x1000, /* the blow of setAreaBlow does not hit it */
        FLAG_GUARD = 0x2000, /* it blocks blows */
        FLAG_BOMB_PROOF = 0x4000, /* GUESS: the name; a bomb takes no energy */
        FLAG_REST = 0x8000, /* it waits at its place and has not noticed the player; far away it is not drawn */
        FLAG_NO_GROUND = 0x10000, /* it does not fall and is not put on the ground */
        FLAG_NO_WALL = 0x20000, /* walls do not stop it */
        FLAG_HELPLESS = 0x40000, /* GUESS: the name; every blow counts double, SEQ_WEAK, and it cannot become angry */
        FLAG_WAITED_NEAR = 0x80000, /* R1_waitPlayerNear was there; only once */
        FLAG_BLOW_ON = 0x100000, /* moveAttack: a blow can hit now */
        FLAG_SEE_PLAYER = 0x200000, /* ckSeePlayer */
        FLAG_NOSE_DISP = 0x400000, /* the other nose is drawn */
        FLAG_ARMOR = 0x800000, /* GUESS: the name; blows do not interrupt it */
        FLAG_ARENA_DOWN = 0x1000000, /* OBJ_ID_EM6A lies in R1_arenaDown */
        FLAG_ARENA_DOWN2 = 0x2000000, /* GUESS: the name; nothing sets it; as FLAG_ARENA_DOWN, with another part to aim at */
        FLAG_ON_GROUND = 0x4000000, /* it stands on the ground */
        FLAG_OWN_ALPHA = 0x8000000, /* GUESS: the name; the state sets m_Color.w itself */
        FLAG_LEFT_HANDED = 0x10000000, /* GUESS: the name; OBJ_ID_EM21: its weapon is in the other hand */
        FLAG_START_ACTION = 0x20000000, /* StartAction was called; a new place to sit takes it away */
        FLAG_HEAD_LOST = 0x40000000, /* its head is off and falls */
        FLAG_BOOMERANG_HAND = 0x80000000, /* the boomerang is in its hand, not on its back */
        FLAG_FRAME = 0x88D7747D /* these hold for one frame: Move takes them away before the state */
    };
    /* m_Flag2 */
    enum {
        FLAG2_SEARCH = 0x1, /* look for the player and the way at once */
        FLAG2_ITEM_DROPPED = 0x2, /* dropItem was called */
        FLAG2_PAIR_ATTACK = 0x4, /* isPairAttack */
        FLAG2_MOHAWK_OFF = 0x8, /* OBJ_ID_EM28 has thrown its hair */
        FLAG2_EYE_OFF = 0x10, /* setEyeOff */
        FLAG2_CLOTH_WIND = 0x20, /* isClothWind */
        FLAG2_AT_WALL = 0x40, /* R1_damageWall: the next blow leads to R1_damageFlyAway */
        FLAG2_FORM1 = 0x80, /* OBJ_ID_EM75 and OBJ_ID_EM76: m_Form 1 */
        FLAG2_FORM2 = 0x100, /* m_Form 2 */
        FLAG2_FORM_EM76 = 0x200, /* either of the two, OBJ_ID_EM76 only */
        FLAG2_BEFORE_BLOW = 0x400, /* GUESS: the name; an attack has begun and has not struck yet */
        FLAG2_GOTO_PL_SIDE = 0x800, /* setGotoPlayerSide */
        FLAG2_NO_LOST = 0x1000, /* setNoLost */
        FLAG2_COUNTER = 0x2000, /* together with FLAG_GUARD: it answers the blow that it blocks */
        FLAG2_COUNTER_HIT = 0x4000, /* such a blow came */
        FLAG2_NO_WEAK_EFFECT = 0x8000, /* SEQ_WEAK without its effect */
        FLAG2_HAND_SHOT = 0x10000, /* R1_shootHoming2 has shot off its hand */
        FLAG2_TURN_PARTS = 0x20000, /* turnPartsToPlayer: the part follows the player */
        FLAG2_STRIKE_BACK = 0x40000, /* it is in R1_strikeBack */
        FLAG2_JUMP_UP = 0x80000, /* GUESS: the name; gets up in R1_damageRecover; a blow leads to R1_damageThrown */
        FLAG2_DIE_VANISH = 0x100000, /* it dies in R1_dieVanish */
        FLAG2_LOCK_OFF = 0x200000, /* setLockOff */
        FLAG2_GLOW = 0x400000, /* OBJ_ID_EM56 and OBJ_ID_EM7E while they shoot: the other texture */
        FLAG2_GLOW_EFFECT = 0x800000, /* the effect of it is there */
        FLAG2_DEVIL = 0x1000000, /* setDevilFlag */
        FLAG2_BANANA_DANCE = 0x2000000, /* ckBananaDance */
        FLAG2_SUNGLASS_OFF = 0x4000000, /* offSunglass */
        FLAG2_ROUTE = 0x8000000, /* a way to the goal was found */
        FLAG2_DIZZY = 0x10000000, /* GUESS: the name; it has staggered in R1_damageDizzy, until m_DizzyTime ends */
        FLAG2_SEPARATED = 0x20000000, /* OBJ_ID_EM65 without m_pEm66: other motions */
        FLAG2_TAUNT_OM80 = 0x40000000, /* it has mocked the player for his weapon OBJ_ID_OM80 */
        FLAG2_NECK_OFF = 0x80000000, /* setNeckMoveOff */
        FLAG2_FORM = FLAG2_FORM1 | FLAG2_FORM2 | FLAG2_FORM_EM76 | FLAG2_HAND_SHOT,
        FLAG2_FRAME = 0x004E2444 /* as FLAG_FRAME */
    };
    /* m_Set.m_Flag */
    enum {
        SET_FLAG_OM61 = 0x1, /* it has this weapon from the beginning */
        SET_FLAG_OM62 = 0x2,
        SET_FLAG_OM63 = 0x4,
        SET_FLAG_OM66 = 0x8,
        SET_FLAG_OM68 = 0x10,
        SET_FLAG_OMB7 = 0x20,
        SET_FLAG_OM79 = 0x40,
        SET_FLAG_OM80 = 0x80,
        SET_FLAG_STAY = 0x8000, /* GUESS: the name; it stays until it is angry */
        SET_FLAG_GOTO_EMA2 = 0x10000, /* setGotoEma2 */
        SET_FLAG_NO_ALPHA = 0x20000, /* setAlphaMode(false) */
        SET_FLAG_START_ACTION = 0x80000, /* StartAction at once */
        SET_FLAG_NO_GROUND = 0x100000, /* FLAG_NO_GROUND while it waits */
        SET_FLAG_WAIT_MOTION = 0x200000, /* GUESS: the name; OBJ_ID_EM0F and its like: another motion while it waits */
        SET_FLAG_APPEAR = 0x400000, /* GUESS: the name; these three for a devil: how it appears. R1_appear with another motion */
        SET_FLAG_DEVIL_EVENT = 0x800000, /* setDevilEventFlag */
        SET_FLAG_LIE = 0x1000000, /* out of an enemy that lay */
        SET_FLAG_LIE_TURNED = 0x2000000, /* the same with SEQ_LIE_TURNED */
        SET_FLAG_NO_DEVIL = 0x4000000, /* never FLAG_DEVIL */
        SET_FLAG_DEVIL = 0x8000000, /* always FLAG_DEVIL */
        SET_FLAG_NO_MOVE = 0x10000000, /* clearNoMove */
        SET_FLAG_MIRROR = 0x20000000, /* its motions run mirrored */
        SET_FLAG_NO_KEEP_POS = 0x40000000 /* setGotoKeepPos does nothing */
    };
    /* m_Set.m_AppPattern: what it does at the start, by the state R1_... that it begins with. GUESS: the names */
    enum {
        APP_WAIT = 0, /* R1_wait, standing */
        APP_WAIT_1 = 1, /* R1_wait with other motions; OBJ_ID_EM75: R1_standNoHit */
        APP_ATTACK_EMA2 = 2,
        APP_REST = 3,
        APP_WAIT_4 = 4, /* as 1 */
        APP_SIT = 5, /* setSitChair; the walls do not stop it */
        APP_WAIT_ACTION = 6,
        APP_THROW_BOMBS = 7, /* or R1_waitRange, by the kind */
        APP_STAND_UP = 8,
        APP_WAIT_STRIKE = 9, /* R1_wait; StartAction lets it strike at once */
        APP_LAND_TO_KEEP_POS = 10,
        APP_WAIT_OTHERS = 11,
        APP_JUMP_TO_PLACE = 12, /* and then R1_waitPartner */
        APP_LAND_ITEM = 13,
        APP_THROW_OM65 = 14,
        APP_WAIT_ACTION_LOOP = 15,
        APP_WAIT_PARTNERS = 16,
        APP_WAIT_BURROWED = 17,
        APP_EM1F_0 = 18, /* these five: one of the OBJ_ID_EM1F of createEm1f */
        APP_EM1F_1 = 19,
        APP_EM1F_2 = 20,
        APP_EM1F_3 = 21,
        APP_EM1F_4 = 22,
        APP_R608_EVENT_END = 23,
        APP_WAIT_24 = 24, /* these two: R1_wait, the motion begins at a place that m_DeadFlagNo chooses */
        APP_WAIT_25 = 25,
        APP_WATCH_EMA2 = 26,
        APP_ACTION_TWICE = 27,
        APP_START_DIZZY = 28,
        APP_STAND_WEAPON = 29,
        APP_AGAIN = 30, /* it was there before and is made again: no entrance */
        APP_APPEAR_CAMERA = 31,
        APP_APPEAR_NO_HIT = 32,
        APP_FLOAT_TO_CENTER = 33,
        APP_APPEAR_CLIP_OFF = 34,
        APP_WAIT_START = 35
    };
    /* what a motion marks in m_SeqFlag. GUESS: the names */
    enum {
        SEQ_BLOW1 = 0x1, /* the first of the two blows of setAttack1 and setAttack2 can hit now */
        SEQ_BLOW2 = 0x2, /* the second one */
        SEQ_AIR = 0x4, /* GUESS: the name; a blow has thrown it, it does not touch the ground */
        SEQ_DOWN = 0x8, /* it lies on the ground, ckDown */
        SEQ_NEXT = 0x10, /* the next attack may begin */
        SEQ_JUMP = 0x20, /* GUESS: the name; it jumps: a blow only shakes it */
        SEQ_HAND_R1 = 0x40, /* these four choose the meshes of its hands: 1 and 2 of a side together are the number */
        SEQ_HAND_L1 = 0x80,
        SEQ_WEAK = 0x100, /* GUESS: the name; a blow that hits it now counts double */
        SEQ_LIE_TURNED = 0x200, /* GUESS: the name; it lies the other way round, the motions that follow are others */
        SEQ_NO_IK = 0x400, /* the feet do not follow the ground */
        SEQ_MARK = 0x800, /* setOutOfViewMark: a mark shows where the blow will come from */
        SEQ_HAND_R2 = 0x4000,
        SEQ_HAND_L2 = 0x8000,
        SEQ_BLOW = SEQ_BLOW1 | SEQ_BLOW2
    };
    enum { /* m_Rno0, by the functions with these names (GUESS, as they are); 3 is the same as R0_ACT */
        R0_ACT = 0,
        R0_DAMAGE = 1,
        R0_DIE = 2
    };
    enum { /* m_Rno1 of R0_ACT, by the functions with these names */
        R1_STAND = 0,
        R1_WAIT = 1,
        R1_WAIT_ACTION = 2,
        R1_WAIT_TURN = 3,
        R1_APPEAR = 4,
        R1_WALK = 5,
        R1_RUN = 6,
        R1_WALK_BACK = 7,
        R1_TURN = 8,
        R1_WALK_SIDE = 9,
        R1_DODGE_BACK = 10,
        R1_DASH = 11,
        R1_JUMP_THROW = 12,
        R1_DASH_BLOW = 13,
        R1_THROW_BOOMERANG = 14,
        R1_THROW_MOHAWK = 15,
        R1_PUT_ON_MOHAWK = 16,
        R1_STEP_SIDE = 17,
        R1_VANISH = 18,
        R1_GOTO = 19,
        R1_WAIT_AFTER_GOTO = 20,
        R1_ATTACK = 21,
        R1_ATTACK_COMBO = 22,
        R1_ATTACK_FAR = 23,
        R1_KICK_GROUND = 24,
        R1_RUSH = 25,
        R1_RUSH_TURN = 26,
        R1_RUSH_CATCH = 27,
        R1_RUSH_BOUNCE = 28,
        R1_EAT_ITEM = 29,
        R1_AREA_BLOW = 30,
        R1_BLOW_AND_SHOOT = 31,
        R1_ARMOR_BLOW = 32,
        R1_SCREEN_BLOW = 33,
        R1_HEAVY_BLOW = 34,
        R1_SHOOT = 35,
        R1_SHOOT_ROW = 36,
        R1_AIM_SHOOT = 37,
        R1_WAIT_RANGE = 38,
        R1_SHOOT_BY_DISTANCE = 39,
        R1_COUNTER = 40,
        R1_KNOCK_DOWN_BLOW = 41,
        R1_REPEAT_BLOW = 42,
        R1_DOUBLE_BLOW = 43,
        R1_FOLLOW_UP_BLOW = 44,
        R1_SCREEN_BLOW_EM08 = 45,
        R1_RUSH_SWELL = 46,
        R1_JUMP_BLOW = 47,
        R1_RUSH_TO_WALL = 48,
        R1_THROW_OM7E = 49,
        R1_SPIN_UNTIL_DIZZY = 50,
        R1_LOOP_BLOW = 51,
        R1_THROW_BOMB_PAIR = 52,
        R1_THROW_BOMBS = 53,
        R1_CARRY_BOMB = 54,
        R1_NEAR_BLOW = 55,
        R1_SHOOT_STREAM = 56,
        R1_SHOOT_HOMING = 57,
        R1_SHOOT_HOMING2 = 58,
        R1_PAIR_SWING = 59,
        R1_PAIR_SWUNG = 60,
        R1_PAIR270_LEAD = 61,
        R1_PAIR270_FOLLOW = 62,
        R1_PAIR270_JUMP = 63,
        R1_PAIR_RUSH = 64,
        R1_PAIR270_JUMP_WAIT = 65,
        R1_CALL_PARTNER = 66,
        R1_WAIT_PLAYER_NEAR = 67,
        R1_TURN_BLOW = 68,
        R1_SINGLE_BLOW = 69,
        R1_EVADE_ATTACK = 70,
        R1_SWING_WEAPON = 71,
        R1_ATTACK_OM66 = 72,
        R1_SHOOT_SPREAD = 73,
        R1_TAKE_OM62 = 74,
        R1_REACH_FOR_PLAYER = 75,
        R1_CATCH00 = 76,
        R1_CATCH02 = 77,
        R1_CATCH03 = 78,
        R1_CATCH04 = 79,
        R1_CATCH05 = 80,
        R1_CATCH06 = 81,
        R1_CATCH07 = 82,
        R1_CATCH08 = 83,
        R1_CATCH12 = 84,
        R1_CATCH13 = 85,
        R1_CATCH14 = 86,
        R1_CATCH15 = 87,
        R1_CATCH16 = 88,
        R1_CATCH17 = 89,
        R1_CATCH19 = 90,
        R1_CATCH20 = 91,
        R1_CATCH22 = 92,
        R1_CATCH21 = 93,
        R1_CATCH23 = 94,
        R1_CATCH24 = 95,
        R1_CATCH25 = 96,
        R1_CATCH26 = 97,
        R1_CATCH27 = 98,
        R1_JUMP_BEHIND = 99,
        R1_CATCH09 = 100,
        R1_PARTNER_START = 101,
        R1_AREA_BLOW2 = 102,
        R1_REST = 103,
        R1_R608_EVENT_END = 104,
        R1_GUARD = 105,
        R1_START_ANGER = 106,
        R1_TAUNT = 107,
        R1_TAUNT_FAR = 108,
        R1_BRACE_BOMB = 109,
        R1_BRACE_BOMB_END = 110,
        R1_GUARD_HIT = 111,
        R1_STRIKE_BACK = 112,
        R1_ATTACK_EMA2 = 113,
        R1_STAND_UP = 114,
        R1_PICK_WEAPON = 115,
        R1_JUMP_TO_PLACE = 116,
        R1_LAND_TO_PLACE = 117,
        R1_LAND_TO_KEEP_POS = 118,
        R1_WAIT_OTHERS = 119,
        R1_WAIT_PARTNER = 120,
        R1_WAIT_PARTNERS = 121,
        R1_JUMP_TO_PARTNERS = 122,
        R1_LAND_ITEM = 123,
        R1_THROW_OM65 = 124,
        R1_WAIT_ACTION_LOOP = 125,
        R1_START_FLOAT = 126,
        R1_FLOAT_TO_PLACE = 127,
        R1_FLOAT_SHOOT = 128,
        R1_FLOAT_RAPID_SHOOT = 129,
        R1_FLOAT_CATCH = 130,
        R1_FLOAT_FALL = 131,
        R1_CREATE_CHILDREN = 132,
        R1_FIRE_OMBB = 133,
        R1_BURROW = 134,
        R1_WAIT_BURROWED = 135,
        R1_TOTTER_AT_EDGE = 136,
        R1_RETURN_FROM_FALL = 137,
        R1_CHANGE_FORM = 138,
        R1_CREATE_EM1F = 139,
        R1_CALL_EM0F = 140,
        R1_TAKE_OFF_SUNGLASS = 141,
        R1_PUT_ON_SUNGLASS = 142,
        R1_R302_SWITCH = 143,
        R1_WATCH_EMA2 = 144,
        R1_ACTION_TWICE = 145,
        R1_START_DIZZY = 146,
        R1_STAND_WEAPON = 147,
        R1_APPEAR_CLIP_OFF = 148,
        R1_WAIT_START = 149,
        R1_STAND_NO_HIT = 150,
        R1_APPEAR_CAMERA = 151,
        R1_APPEAR_NO_HIT = 152,
        R1_SIT_CHAIR = 153,
        R1_EM65_SEPARATE = 154,
        R1_LOSE_EM66 = 155,
        R1_WAIT_AND_STEP = 156,
        R1_STEP = 157,
        R1_JUMP_BACK = 158,
        R1_DIZZY = 159,
        R1_FLOAT_TO_CENTER = 160,
        R1_ARENA_STAND = 161,
        R1_ARENA_MOVE = 162,
        R1_ARENA_BLOW = 163,
        R1_ARENA_MOVE_TO_PLAYER = 164,
        R1_ARENA_DOWN = 165,
        R1_ARENA_SHOOT = 166,
        R1_ARENA_SHOOT_ARMOR = 167,
        R1_ARENA_CATCH = 168,
        R1_ARENA_CHANGE_SIDE = 169,
        R1_ARENA_GROUND_BLOW = 170,
        R1_ARENA_TURN_BLOW = 171,
        R1_CALL_EM20 = 172,
        R1_FOUR_MOTIONS = 173
    };
    enum { /* m_Rno1 of R0_DAMAGE, by the functions with these names */
        R1_DAMAGE_LIGHT = 0,
        R1_DAMAGE_HEAVY = 1,
        R1_DAMAGE_SIDE = 2,
        R1_DAMAGE_BLOW_BACK = 3,
        R1_DAMAGE_BLOW_FAR = 4,
        R1_DAMAGE_BLOW_AWAY = 5,
        R1_DAMAGE_PULLED = 6,
        R1_DAMAGE_DOWN = 7,
        R1_DAMAGE_LAUNCH = 8,
        R1_DAMAGE_JUMP_OUT = 9,
        R1_DAMAGE_SLAM = 10,
        R1_DAMAGE_FLOAT = 11,
        R1_DAMAGE_HEAD = 12,
        R1_DAMAGE_STAND_UP = 13,
        R1_DAMAGE_LIE = 14,
        R1_DAMAGE_DIZZY = 15,
        R1_DAMAGE_BRACED = 16,
        R1_DAMAGE_ANGER = 17,
        R1_DAMAGE_TURN = 18,
        R1_DAMAGE_FLAT = 19,
        R1_DAMAGE_RECOVER = 20,
        R1_DAMAGE_ESCAPED = 21,
        R1_DAMAGE_LIE_LONG = 22,
        R1_DAMAGE_WALL = 23,
        R1_DAMAGE_FLY_AWAY = 24,
        R1_DAMAGE_EM75 = 25,
        R1_DAMAGE_EM6A = 26,
        R1_DAMAGE_EM6A_DIR = 27,
        R1_CATCHED28 = 28,
        R1_CATCHED29 = 29,
        R1_CATCHED30 = 30,
        R1_CATCHED31 = 31,
        R1_CATCHED32 = 32,
        R1_CATCHED33 = 33,
        R1_CATCHED34 = 34,
        R1_DAMAGE_THROWN = 35,
        R1_CATCHED36 = 36,
        R1_CATCHED37 = 37,
        R1_CATCHED38 = 38,
        R1_CATCHED39 = 39
    };
    enum { /* m_Rno1 of R0_DIE, by the functions with these names */
        R1_DIE = 0,
        R1_DIE_LYING = 1,
        R1_DIE_VANISH = 2,
        R1_DIE_DEVIL_EVENT = 3,
        R1_DIE_CATCHED = 4
    };
    /* m_Rno3: which kind of a state, where others begin it with more than one; 0 is the usual one. GUESS: the names */
    enum {
        R3_LAUNCH_AIR = 1, /* R1_DAMAGE_LAUNCH: hit again in the air */
        R3_LAUNCH_HIGH = 2, /* DAMAGE_NO_LAUNCH_HIGH and the bombs */
        R3_LAUNCH_BIG = 3, /* with the effect of a strong blow */
        R3_LAUNCH_SMALL = 4, /* the same, for a kind that staggers in no other way; does not count in m_LaunchCount */
        R3_LAUNCH_KEEP_UP = 5, /* DAMAGE_NO_KEEP_UP in the air */
        R3_LAUNCH_KEEP_UP_START = 6, /* the first one of it */
        R3_BLOW_BACK_SLOW = 1, /* R1_DAMAGE_BLOW_BACK: slower, and it keeps its direction */
        R3_BLOW_BACK_SLOW_TURN = 2, /* slower, away from the blow */
        R3_BLOW_FAR_FORWARD = 1, /* R1_DAMAGE_BLOW_FAR: on its face: the blow came from behind */
        R3_BLOW_FAR_SPIN = 2, /* it rolls in the air until it is at the end */
        R3_FLOAT_SHORT = 1, /* R1_DAMAGE_FLOAT: and then R1_DAMAGE_BLOW_FAR */
        R3_SLAM_HIGH = 1, /* R1_DAMAGE_SLAM: it jumps up from the ground higher */
        R3_FLAT_CRUSH = 1, /* R1_DAMAGE_FLAT: pressed flat; no devil comes out of it */
        R3_SERIES = 1, /* R1_DAMAGE_LIGHT and R1_DAMAGE_HEAVY, one of many blows: it drops its weapon and cannot answer */
        R3_VANISH_NO_ITEM = 1, /* R1_DIE_VANISH: it has fallen out of the place: at once, and it leaves nothing */
        R3_VANISH_DARK = 2, /* it gets black before */
        R3_VANISH_AWAY = 1, /* R1_VANISH: away from the player, by a way without a wall */
        R3_DODGE_BACK_WHOLE = 1, /* R1_DODGE_BACK: the whole motion, it can be hit until it jumps */
        R3_TURN_ONLY = 1, /* R1_TURN: it does not attack meanwhile */
        R3_WALK_SIDE_ANY = 2 /* R1_WALK_SIDE: to one of the two sides, and on and on */
    };
    /* the joints of the kinds that are no men, and those that a kind has more than others (manParts.h). GUESS: the names */
    enum {
        PARTS_EM0D_GUN = 31, /* turnPartsToPlayer */
        PARTS_EM22_SWELL_BELLY = 29, /* these seven: moveEm22Swell */
        PARTS_EM22_SWELL_CHEST = 30,
        PARTS_EM22_SWELL_ARM_R = 31,
        PARTS_EM22_SWELL_ARM_L = 32,
        PARTS_EM22_SWELL_WAIST = 33,
        PARTS_EM22_SWELL_LEG_R = 34,
        PARTS_EM22_SWELL_LEG_L = 35,
        PARTS_EM23_BELLY = 1, /* it has four arms, and a tail in place of the legs */
        PARTS_EM23_CHEST = 2, /* of the lower arms */
        PARTS_EM23_CHEST_2 = 3,
        PARTS_EM23_SHOULDERS = 4, /* of the upper arms */
        PARTS_EM23_NECK = 5,
        PARTS_EM23_HEAD = 6,
        PARTS_EM23_HAND_R = 12,
        PARTS_EM23_HAND_L = 18,
        PARTS_EM23_TAIL = 34,
        PARTS_EM56_FACE_R1 = 29, /* these six: two rows of three at the face, OBJ_ID_EM7E has only the first */
        PARTS_EM56_FACE_R2 = 30,
        PARTS_EM56_FACE_R3 = 31,
        PARTS_EM56_FACE_L1 = 32,
        PARTS_EM56_FACE_L2 = 33,
        PARTS_EM56_FACE_L3 = 34,
        PARTS_EM64_BACK_2 = 2, /* the second and the third joint of its back; it goes on all fours */
        PARTS_EM64_BACK_3 = 3,
        PARTS_EM64_NECK = 4,
        PARTS_EM64_HEAD = 5,
        PARTS_EM64_FANGS = 10, /* the two rows of joints in front of the head begin here */
        PARTS_EM64_FOREARM_R = 21,
        PARTS_EM64_FOREARM_L = 31,
        PARTS_EM64_WEAK_POINT = 37, /* the mesh has this name; it looks at the player, moveEm64Look */
        PARTS_EM64_RIDER = 38, /* above its back: cEm63 */
        PARTS_EM65_FRONT = 2,
        PARTS_EM65_TAIL_1 = 19,
        PARTS_EM65_TAIL_3 = 32, /* behind it: cEm66 */
        PARTS_EM65_CAMERA_EYE = 36, /* as MAN_CAMERA_EYE and MAN_CAMERA_TARGET */
        PARTS_EM65_CAMERA_TARGET = 37,
        PARTS_EM6A_HAND_R = 9,
        PARTS_EM6A_HAND_L = 14,
        PARTS_EM6A_HEAD = 16,
        PARTS_EM6A_BACK_HAND_R = 22, /* the ends of the two long arms behind it */
        PARTS_EM6A_BACK_HAND_L = 28
    };
    /* where attachWeapon puts a weapon. GUESS: the names */
    enum {
        PLACE_BOOMERANG_BACK, /* OBJ_ID_OM67 */
        PLACE_BOOMERANG_HAND,
        PLACE_HAT_HEAD,       /* OBJ_ID_OM6C, OBJ_ID_OM70 */
        PLACE_HAT_HAND,
        PLACE_HEAD,
        PLACE_CHEST,
        PLACE_HEAD_2,
        PLACE_CHEST_2,
        PLACE_BACK,
        PLACE_HAND,
        PLACE_OM7F_HAND
    };
    /* where a blow can hit, the second parameter of setAttack; moveAttack sets the place and the size. ..._GROUND: down to the ground;
       a number in the name: its length in SetDamageCollSize, in tenths. The numbers that are not here are boxes that one blow has for itself. GUESS: the names */
    enum {
        BLOW_FRONT = 0, /* a box in front of it */
        BLOW_BODY = 1, /* a box around its body, 1.3 meters high */
        BLOW_FRONT_LOW = 2,
        BLOW_FRONT_GROUND = 3,
        BLOW_ELBOW_L = 4, /* around this joint; the sides are exchanged while m_IsMirror is set */
        BLOW_ELBOW_R = 5,
        BLOW_FOOT_L_GROUND = 6,
        BLOW_FOOT_R_GROUND = 7,
        BLOW_FOOT_L = 8,
        BLOW_FOOT_R = 9,
        BLOW_FRONT_SLANT = 10, /* turned to one of the sides at random */
        BLOW_SIDE_SLANT = 11, /* the same beside it */
        BLOW_BODY_LOW = 12,
        BLOW_FRONT_LONG = 13,
        BLOW_FRONT_CYLINDER = 15, /* it does no damage; for DAMAGE_NO_PL_SCREEN1 */
        BLOW_FRONT_SCREEN = 16, /* it does no damage; for DAMAGE_NO_PL_SCREEN2 and 3 */
        BLOW_FRONT_TURN = 17, /* a small ball near the ground, for DAMAGE_NO_PL_TURN */
        BLOW_FRONT_UPRIGHT = 18, /* thin and high, a stroke from above */
        BLOW_FRONT_FLAT = 19, /* thin and wide, a stroke from the side */
        BLOW_FRONT_UPRIGHT_GROUND = 20,
        BLOW_FRONT_WIDE_GROUND = 21,
        BLOW_FRONT_WIDE = 22,
        BLOW_FRONT_WIDE_LOW = 23,
        BLOW_FRONT_LONG_40 = 24,
        BLOW_BODY_35 = 25,
        BLOW_FRONT_UPRIGHT_GROUND_25 = 26,
        BLOW_AROUND_20 = 27, /* these four: all around it, 2, 1.5, 3 and 3.5 meters */
        BLOW_AROUND_15 = 28,
        BLOW_AROUND_30 = 29,
        BLOW_FRONT_BIG_30_GROUND = 30, /* these four: R1_heavyBlow */
        BLOW_FRONT_BIG_9_GROUND = 31,
        BLOW_FRONT_BIG_13_GROUND = 32,
        BLOW_FRONT_BIG_40_GROUND = 33,
        BLOW_AROUND_15_2 = 34, /* as BLOW_AROUND_15 */
        BLOW_BODY_20 = 35,
        BLOW_BEHIND = 36,
        BLOW_BODY_15 = 37,
        BLOW_FRONT_HALF_L = 38,
        BLOW_FRONT_HALF_R = 39,
        BLOW_FRONT_SQUARE_GROUND_10 = 40,
        BLOW_BODY_22 = 41,
        BLOW_BODY_22_GROUND = 42,
        BLOW_FRONT_LONG_30 = 43,
        BLOW_FRONT_LONG_45 = 44,
        BLOW_FRONT_LONG_45_GROUND = 45,
        BLOW_FRONT_FLAT_30 = 46,
        BLOW_FRONT_LONG_20_GROUND = 47,
        BLOW_FRONT_SQUARE_15 = 48,
        BLOW_FRONT_SQUARE_15_GROUND = 49,
        BLOW_FRONT_WIDE_SLANT = 50,
        BLOW_FRONT_FAR_GROUND_EM64 = 51, /* the same as BLOW_FRONT_FAR_GROUND */
        BLOW_EM64_HEAD = 52, /* around this joint */
        BLOW_EM64_HEAD_GROUND = 53,
        BLOW_FRONT_SIDE_GROUND = 54, /* in front of it, to one side */
        BLOW_AROUND_BOX_30 = 55, /* a box */
        BLOW_FRONT_FAR_GROUND = 56, /* farther away */
        BLOW_FRONT_FAR_WIDE = 57,
        BLOW_AROUND_35 = 58,
        BLOW_EM6A_HEAD = 59
    };
    /* the blows around it, setAreaBlow. GUESS: the names */
    enum {
        AREA_BLOW_WEAK,      /* these two: 2 meters */
        AREA_BLOW_STRONG,
        AREA_BLOW_FEET,      /* narrow, below it */
        AREA_BLOW_STRONG_25, /* 2.5 meters */
        AREA_BLOW_LOW
    };
    /* places in m_pData: other textures for the model of another kind, by the kind that comes of it, and the files of objects.
       GUESS: the names; all the others are motions, each with its marks behind it, and effects, see below */
    enum {
        DATA_TEX_EXCHANGE_EM27 = 17,
        DATA_TEX_EXCHANGE_EM28 = 18,
        DATA_TEX_EXCHANGE_EM29 = 19,
        DATA_TEX_EXCHANGE_EM2A = 20,
        DATA_TEX_EXCHANGE_EM2B = 21,
        DATA_TEX_EXCHANGE_EM2C = 22,
        DATA_TEX_EXCHANGE_EM70 = 23, /* OBJ_ID_EM71, OBJ_ID_EM72 and OBJ_ID_EM73 */
        DATA_TEX_EXCHANGE_EYE_EM51 = 24, /* without the eye: setEyeOff */
        DATA_TEX_EXCHANGE_EM4A = 25,
        DATA_TEX_EXCHANGE_EM2F = 26,
        DATA_TEX_EXCHANGE_EM4B = 27,
        DATA_TEX_EXCHANGE_EM2E = 28,
        DATA_TEX_EXCHANGE_EM4C = 29,
        DATA_TEX_EXCHANGE_EM2D = 30,
        DATA_TEX_EXCHANGE_EM4D = 31,
        DATA_TEX_EXCHANGE_EM43 = 32,
        DATA_TEX_EXCHANGE_GLOW_EM56 = 33,
        DATA_TEX_EXCHANGE_EM4E = 34,
        DATA_TEX_EXCHANGE_EM65 = 35,
        DATA_TEX_EXCHANGE_GLOW_EM7E = 36,
        DATA_TEX_EXCHANGE_EM5A = 37,
        DATA_OM7F = 1344,
        DATA_OM6C = 1348,
        DATA_OM70 = 1349,
        DATA_OM67 = 1945,
        DATA_EM7A = 2026,
        DATA_OM6A = 2200,
        DATA_OM6B = 2201,
        DATA_OM73 = 2202,
        DATA_OM6E = 2203,
        DATA_EM12 = 2318,
        DATA_OMB8 = 2319,
        DATA_OMB9 = 2320,
        DATA_OMBA = 2321,
        DATA_EM53 = 2359,
        DATA_PL03 = 2360,
        DATA_OM69 = 2361,
        DATA_EM57 = 2404,
        DATA_EM59 = 2405,
        DATA_EM7F = 2406,
        DATA_OM6F = 3010,
        DATA_OM7A = 3011,
        DATA_OM74 = 3085,
        DATA_EM63 = 3225,
        DATA_OL2A = 3333,
        DATA_OM78 = 3394,
        DATA_EM66 = 3526,
        DATA_OM7E = 3527,
        DATA_OM7D = 3873,
        DATA_EM6B = 3914,
        DATA_EM6C = 3915
    };
    /* what shoot makes, its first parameter: from where the shot comes and how it flies (cOmbe, OMBE_TYPE). GUESS: the names */
    enum {
        SHOT_FRONT = 0, /* straight on */
        SHOT_HOMING = 1, /* slow at first, turns to the player */
        SHOT_HAND_R = 2,
        SHOT_HAND_L = 3,
        SHOT_GROUND = 4, /* runs along the ground */
        SHOT_HAND_EM70 = 5, /* OBJ_ID_EM70 to OBJ_ID_EM74, each has its own; not used */
        SHOT_HEAD_EM70 = 6,
        SHOT_WEAPON_SPREAD = 7, /* no: one of 5 directions */
        SHOT_HEAD = 8, /* the mohawk */
        SHOT_GUN_EM0D = 9, /* exactly at the player */
        SHOT_DISTANCE_1 = 10, /* these three: R1_SHOOT_BY_DISTANCE */
        SHOT_DISTANCE_2 = 11,
        SHOT_DISTANCE_SCATTER = 12, /* in a direction at random */
        SHOT_GROUND_SCATTER = 13,
        SHOT_GROUND_ROW_EM56 = 14, /* no: in the middle or 1 meter beside it */
        SHOT_FRONT_EM56 = 15,
        SHOT_WEAPON_SCATTER = 16, /* near the player, not exactly at him */
        SHOT_HOMING_SPREAD = 17, /* no: one of 3 directions */
        SHOT_GROUND_SCATTER_WIDE = 18,
        SHOT_GROUND_FAN = 19, /* no: one of 5 directions */
        SHOT_FRONT_EM60 = 20,
        SHOT_HEAD_FAN_EM23 = 21, /* no: one of 6 directions, down to the ground */
        SHOT_GROUND_EM64 = 22,
        SHOT_HOMING_EM56 = 23,
        SHOT_FRONT_EM65 = 24, /* falls down */
        SHOT_GROUND_FAN_EM6A = 25, /* no: 0 to 3 to one side, 4 to 7 to the other, 5 degrees apart */
        SHOT_FAN_EM6A = 26, /* the same, 10 degrees apart; not used */
        SHOT_HOMING_PAIR_EM7E = 27 /* no: on which side */
    };
    /* places in m_pData: the motions that several states use, DATA_SEQ_... the marks of each (SEQ_DATA_HEADER_1). The kinds of people share their
       motions in groups, a name without a kind is for most of them, one with a kind for that one and those that stand beside it in the
       same case. GUESS: the names */
    enum {
        DATA_MOT_STAND = 38,
        DATA_SEQ_STAND = 39,
        DATA_MOT_WALK = 44,
        DATA_SEQ_WALK = 45,
        DATA_MOT_KICK = 135,
        DATA_SEQ_KICK = 136,
        DATA_SEQ_KICK_FAST = 137, /* these ..._FAST: at GAME_LEVEL_MAX */
        DATA_MOT_TAUNT_1 = 243,
        DATA_SEQ_TAUNT_1 = 244,
        DATA_MOT_TAUNT_4 = 249,
        DATA_SEQ_TAUNT_4 = 250,
        DATA_MOT_CHEER = 253, /* the arms go up in turn */
        DATA_SEQ_CHEER = 254,
        DATA_MOT_SIT = 255,
        DATA_SEQ_SIT = 256,
        DATA_MOT_ARMS_FOLDED = 259,
        DATA_SEQ_ARMS_FOLDED = 260,
        DATA_MOT_STAND_WEAPON = 275, /* with a weapon in the hand */
        DATA_SEQ_STAND_WEAPON = 276,
        DATA_MOT_DAMAGE_RECOVER = 336, /* after a blow, back to the stance */
        DATA_SEQ_DAMAGE_RECOVER = 337,
        DATA_MOT_BLOW_FAR_FALL = 350, /* the end of R1_DAMAGE_BLOW_FAR */
        DATA_SEQ_BLOW_FAR_FALL = 351,
        DATA_SEQ_BLOW_FAR_FALL_R801 = 352, /* in the rooms 0x801 and 0x806 */
        DATA_MOT_BLOW_FAR_FALL_FORWARD = 359, /* R3_BLOW_FAR_FORWARD */
        DATA_SEQ_BLOW_FAR_FALL_FORWARD = 360,
        DATA_SEQ_BLOW_FAR_FALL_FORWARD_R801 = 361,
        DATA_MOT_STAND_EM02 = 402,
        DATA_SEQ_STAND_EM02 = 403,
        DATA_MOT_WALK_EM02 = 404,
        DATA_SEQ_WALK_EM02 = 405,
        DATA_MOT_COMBO_EM02 = 433,
        DATA_SEQ_COMBO_EM02 = 434,
        DATA_SEQ_COMBO_FAST_EM02 = 435,
        DATA_MOT_STAND_EM0A = 522,
        DATA_SEQ_STAND_EM0A = 523,
        DATA_MOT_WALK_EM0A = 524,
        DATA_SEQ_WALK_EM0A = 525,
        DATA_MOT_BLOW_HEAVY_EM0A = 563,
        DATA_SEQ_BLOW_HEAVY_EM0A = 564,
        DATA_SEQ_BLOW_HEAVY_FAST_EM0A = 565,
        DATA_MOT_STAND_UP_TURNED_EM0A = 705, /* while SEQ_LIE_TURNED is set */
        DATA_SEQ_STAND_UP_TURNED_EM0A = 706,
        DATA_MOT_STAND_UP_EM0A = 707,
        DATA_SEQ_STAND_UP_EM0A = 708,
        DATA_MOT_TAUNT_EM0A = 737,
        DATA_SEQ_TAUNT_EM0A = 738,
        DATA_MOT_CHEER_EM0A = 755,
        DATA_SEQ_CHEER_EM0A = 756,
        DATA_MOT_STAND_EM0F = 830,
        DATA_SEQ_STAND_EM0F = 831,
        DATA_MOT_TAUNT_EM0F = 997,
        DATA_SEQ_TAUNT_EM0F = 998,
        DATA_MOT_WAIT_EM0F = 1007, /* taken for the marks too */
        DATA_MOT_STAND_UP_EM0F = 1013,
        DATA_SEQ_STAND_UP_EM0F = 1014,
        DATA_MOT_STAND_EM1A = 1066,
        DATA_SEQ_STAND_EM1A = 1067,
        DATA_MOT_WALK_EM1A = 1068,
        DATA_SEQ_WALK_EM1A = 1069,
        DATA_MOT_RUN_EM1A = 1072,
        DATA_SEQ_RUN_EM1A = 1073,
        DATA_SEQ_RUN_PAIR_EM1A = 1074, /* for R1_PAIR_SWING and R1_PAIR_SWUNG */
        DATA_MOT_STAND_EM05 = 1368,
        DATA_SEQ_STAND_EM05 = 1369,
        DATA_MOT_WALK_EM05 = 1370,
        DATA_SEQ_WALK_EM05 = 1371,
        DATA_MOT_LAND_EM05 = 1393,
        DATA_SEQ_LAND_EM05 = 1394,
        DATA_MOT_FLOAT_1_EM05 = 1486, /* these FLOAT: in the air, one pose */
        DATA_SEQ_FLOAT_1_EM05 = 1487,
        DATA_MOT_FLOAT_2_EM05 = 1488,
        DATA_SEQ_FLOAT_2_EM05 = 1489,
        DATA_MOT_FLOAT_3_EM05 = 1490,
        DATA_SEQ_FLOAT_3_EM05 = 1491,
        DATA_MOT_STAND_EM50 = 1596,
        DATA_SEQ_STAND_EM50 = 1597,
        DATA_MOT_WALK_EM50 = 1598,
        DATA_SEQ_WALK_EM50 = 1599,
        DATA_MOT_TAUNT_EM14 = 1702,
        DATA_SEQ_TAUNT_EM14 = 1703,
        DATA_MOT_STAND_EM20 = 1776,
        DATA_SEQ_STAND_EM20 = 1777,
        DATA_MOT_WALK_EM20 = 1778,
        DATA_SEQ_WALK_EM20 = 1779,
        DATA_MOT_STAND_EM0C = 1963,
        DATA_SEQ_STAND_EM0C = 1964,
        DATA_MOT_WALK_EM0C = 1965,
        DATA_SEQ_WALK_EM0C = 1966,
        DATA_MOT_STAND_EM78 = 2028,
        DATA_SEQ_STAND_EM78 = 2029,
        DATA_MOT_WALK_EM78 = 2030,
        DATA_SEQ_WALK_EM78 = 2031,
        DATA_MOT_SOMERSAULT_EM70 = 2135,
        DATA_SEQ_SOMERSAULT_EM70 = 2136,
        DATA_MOT_STAND_EM75 = 2205,
        DATA_SEQ_STAND_EM75 = 2206,
        DATA_MOT_WALK_EM75 = 2207,
        DATA_SEQ_WALK_EM75 = 2208,
        DATA_MOT_STAND_EM11 = 2323,
        DATA_SEQ_STAND_EM11 = 2324,
        DATA_MOT_STAND_EM52 = 2363,
        DATA_SEQ_STAND_EM52 = 2364,
        DATA_MOT_STAND_EM56 = 2411,
        DATA_SEQ_STAND_EM56 = 2412,
        DATA_MOT_WALK_EM56 = 2423,
        DATA_SEQ_WALK_EM56 = 2424,
        DATA_MOT_STAND_EM23 = 2894,
        DATA_SEQ_STAND_EM23 = 2895,
        DATA_MOT_WALK_EM23 = 2898,
        DATA_SEQ_WALK_EM23 = 2899,
        DATA_MOT_DAMAGE_LIGHT_EM23 = 2957,
        DATA_SEQ_DAMAGE_LIGHT_EM23 = 2958,
        DATA_MOT_DAMAGE_HEAVY_EM23 = 2963,
        DATA_SEQ_DAMAGE_HEAVY_EM23 = 2964,
        DATA_MOT_STAND_UP_EM23 = 2975,
        DATA_SEQ_STAND_UP_EM23 = 2976,
        DATA_MOT_BLOW_BACK_EM23 = 2977,
        DATA_SEQ_BLOW_BACK_EM23 = 2978,
        DATA_MOT_BLOW_BACK_FALL_EM23 = 2983,
        DATA_SEQ_BLOW_BACK_FALL_EM23 = 2984,
        DATA_MOT_FLOAT_EM23 = 2991,
        DATA_SEQ_FLOAT_EM23 = 2992,
        DATA_MOT_STAND_EM60 = 3086,
        DATA_SEQ_STAND_EM60 = 3087,
        DATA_MOT_WALK_EM60 = 3088,
        DATA_SEQ_WALK_EM60 = 3089,
        DATA_MOT_FLOAT_1_EM60 = 3171,
        DATA_SEQ_FLOAT_1_EM60 = 3172,
        DATA_MOT_FLOAT_2_EM60 = 3173,
        DATA_SEQ_FLOAT_2_EM60 = 3174,
        DATA_SEQ_FLOAT_3_EM60 = 3176,
        DATA_MOT_STAND_EM64 = 3227,
        DATA_SEQ_STAND_EM64 = 3228,
        DATA_MOT_WALK_EM64 = 3229,
        DATA_SEQ_WALK_EM64 = 3230,
        DATA_MOT_DAMAGE_LIGHT_EM64 = 3264,
        DATA_SEQ_DAMAGE_LIGHT_EM64 = 3265,
        DATA_MOT_STAND_EM09 = 3334,
        DATA_SEQ_STAND_EM09 = 3335,
        DATA_MOT_WALK_EM09 = 3336,
        DATA_SEQ_WALK_EM09 = 3337,
        DATA_MOT_CREATE_EM1F = 3406,
        DATA_SEQ_CREATE_EM1F = 3407,
        DATA_SEQ_CREATED_EM1F = 3408, /* for the one that is made: APP_EM1F_0 to APP_EM1F_4 */
        DATA_MOT_STAND_EM42 = 3443,
        DATA_SEQ_STAND_EM42 = 3444,
        DATA_MOT_WALK_EM42 = 3445,
        DATA_SEQ_WALK_EM42 = 3446,
        DATA_MOT_SIT_EM44 = 3518,
        DATA_SEQ_SIT_EM44 = 3519,
        DATA_MOT_STAND_EM65 = 3529,
        DATA_SEQ_STAND_EM65 = 3530,
        DATA_MOT_WALK_EM65 = 3533,
        DATA_SEQ_WALK_EM65 = 3534,
        DATA_MOT_DAMAGE_EM65 = 3590,
        DATA_SEQ_DAMAGE_EM65 = 3591,
        DATA_MOT_STAND_EM41 = 3712,
        DATA_SEQ_STAND_EM41 = 3713,
        DATA_MOT_WALK_EM41 = 3714,
        DATA_SEQ_WALK_EM41 = 3715,
        DATA_MOT_STAND_EM25 = 3874,
        DATA_SEQ_STAND_EM25 = 3875,
        DATA_MOT_WALK_EM25 = 3876,
        DATA_SEQ_WALK_EM25 = 3877,
        DATA_MOT_STAND_EM6A = 3917,
        DATA_SEQ_STAND_EM6A = 3918
    };
    /* places in m_pData: the files of effects, each for the eEffDataType of this name */
    enum {
        DATA_EFF_EM1A = 1065,
        DATA_EFF_EM50 = 1595,
        DATA_EFF_EM14 = 1701,
        DATA_EFF_EM0B = 1900,
        DATA_EFF_EM0C = 1962,
        DATA_EFF_EM78 = 2027,
        DATA_EFF_EM70 = 2132,
        DATA_EFF_EM75 = 2204,
        DATA_EFF_EM11 = 2322,
        DATA_EFF_EM52 = 2362,
        DATA_EFF_EM56 = 2403,
        DATA_EFF_EM23 = 2893,
        DATA_EFF_EM17 = 3012,
        DATA_EFF_EM60 = 3084,
        DATA_EFF_EM64 = 3226,
        DATA_EFF_EM09 = 3331,
        DATA_EFF_EM1F = 3393,
        DATA_EFF_EM42 = 3442,
        DATA_EFF_EM65 = 3528,
        DATA_EFF_EM41 = 3711,
        DATA_EFF_EM46 = 3838,
        DATA_EFF_EM47 = 3853,
        DATA_EFF_EM6A = 3916
    };
    /* its effects: the numbers for SetEffect and KillEffect */
    enum {
        EFFECT_NO_KIND = 1, /* the one that belongs to its kind and lasts: the light of the glowing eyes, ... */
        EFFECT_NO_DIZZY = 3,
        EFFECT_NO_DARK = 4,
        EFFECT_NO_ANGER = 5,
        EFFECT_NO_KIND_2 = 9, /* OBJ_ID_EM11 has two of them */
        EFFECT_NO_EXPLODE = 11 /* until OBJ_ID_EM49 and OBJ_ID_EM4E blow themselves up */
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
    void offSunglass(bool isOff); /* isOff is not used */
    void setEm65Separate();
    void setGoto(const cVec &pos, EM00_GOTO_TYPE type, u32 isStart, f32 time);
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
    bool CkDevilEvent();
    void setSitChair(const cVec &pos, f32 ang);
    void setDevilFlag();
    void setDevilEventFlag();
    void setNeckMoveOff();
    void setNeckMoveOn();

    void entryPartsData();
    void func_00208260(); /* empty; Release() begins with it */
    int setupKindModel();
    int ckDamage(); /* GUESS: the name; 1: a blow has changed the state */
    int ckEvadeAttack(int isGuard);
    int ckDodge(); /* GUESS: the name; 1: it evades the blow, by a jump back (state 10) or by R1_vanish */
    int func_0020D138(); /* always 0; asked before ckEvadeAttack */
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
    void R1_waitAfterGoto(); /* GUESS: the name; 20, behind EM00_GOTO_11: until FLAG_START_ACTION or the next place to go to */
    void R1_attack();
    void R1_attackCombo(); /* several blows */
    void R1_kickGround(); /* GUESS: the name; 24, the player loses no energy, but staggers and an effect covers the picture; only on some kinds of ground */
    void R1_rush();
    void R1_rushTurn(); /* follows the player while it runs */
    void R1_rushCatch();
    void R1_rushBounce();
    void R1_areaBlow(); /* GUESS: the name; 30, a blow with setAreaBlow */
    void R1_eatItem(); /* gives it 300 energy */
    void R1_blowAndShoot(); /* GUESS: the name; 31 */
    void R1_armorBlow(); /* GUESS: the name; 32, FLAG_ARMOR for its first 50 frames */
    void R1_screenBlow(); /* GUESS: the name; 33, OBJ_ID_EM50 and OBJ_ID_EM51: as R1_kickGround, on any ground */
    void R1_heavyBlow(); /* GUESS: the name; 34, as R1_armorBlow, but harder; another attack may follow */
    void R1_shoot();
    void R1_shootRow();
    void R1_aimShoot();
    void R1_waitRange();
    void R1_shootByDistance(); /* GUESS: the name; 39, OBJ_ID_EM0E: one of three shots, m_Rno3: 0 from far, 1 from near, 2 now and then */
    void R1_counter();
    void R1_knockDownBlow(); /* GUESS: the name; 41 */
    void R1_repeatBlow();
    void R1_doubleBlow();
    void R1_followUpBlow(); /* GUESS: the name; 44, a second blow if the player is still near */
    void R1_screenBlowEm08(); /* GUESS: the name; 45, OBJ_ID_EM08: as R1_screenBlow; when it hits he goes to the side of the player */
    void R1_rushSwell();
    void R1_jumpBlow();
    void R1_rushToWall();
    void R1_throwOm7e();
    void R1_spinUntilDizzy();
    void R1_loopBlow(); /* GUESS: the name; 51, the motion in the middle runs as often as the level says */
    void R1_throwBombPair();
    void R1_throwBombs();
    void R1_carryBomb();
    void R1_nearBlow(); /* GUESS: the name; 55, behind R1_waitPlayerNear */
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
    void R1_fourMotions(); /* GUESS: the name; 173, one after the other; nothing begins it */
    void R1_areaBlow2(); /* GUESS: the name; 102, the large kinds: with setAreaBlow, at the end of a walk or a rush */
    void R1_rest();
    void R1_r608EventEnd(); /* 104, setR608EventEnd */
    void R1_guard();
    void R1_startAnger();
    void R1_taunt();
    void R1_tauntFar();
    void R1_braceBomb(); /* GUESS: the name; 109, the large kinds near a bomb: they do not run away, FLAG_BOMB_PROOF */
    void R1_braceBombEnd(); /* GUESS: the name; 110, what follows R1_braceBomb and R1_damageBraced */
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
    void R1_waitActionLoop(); /* GUESS: the name; 125, a motion with each FLAG_START_ACTION */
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
    void R1_actionTwice(); /* GUESS: the name; 145, one motion with the first FLAG_START_ACTION, the other with each one after it */
    void R1_startDizzy(); /* GUESS: the name; 146, dizzy from the beginning */
    void R1_standWeapon(); /* GUESS: the name; 147, stands and moves the weapon now and then */
    void R1_appearClipOff(); /* GUESS: the name; 148, m_IsNoClipOut in his first frames */
    void R1_waitStart();
    void R1_appearCamera(); /* GUESS: the name; 151, with the camera of his motion */
    void R1_appearNoHit(); /* GUESS: the name; 152 */
    void R1_standNoHit(); /* GUESS: the name; 150 */
    static void endSit(cEm00 *pEm); /* GUESS: the name; the player has pressed the button beside him */
    void R1_sitChair();
    void R1_em65Separate();
    void R1_loseEm66(); /* GUESS: the name; 155, OBJ_ID_EM65: m_pEm66 goes off when half of his energy is lost */
    void R1_waitAndStep();
    void R1_step();
    void R1_jumpBack();
    void R1_dizzy();
    void R1_floatToCenter();
    void approachArenaEdge(f32 addAng);
    void moveArenaEdge(f32 addAng);
    void setArenaEdge(f32 ang);
    void R1_arenaStand();
    void R1_arenaMove();
    void R1_arenaBlow();
    void R1_arenaMoveToPlayer();
    void R1_arenaDown();
    void R1_arenaShoot();
    void R1_arenaShootArmor(); /* GUESS: the name; nothing begins this state */
    void R1_arenaCatch();
    void R1_arenaChangeSide();
    void R1_arenaGroundBlow(); /* GUESS: the name; 170, createGroundBlow */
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
    void R1_damageDown(); /* GUESS: the name; 7, turned to who has hit him and thrown to the ground, m_Rno3 1: the other way round */
    void R1_damageLaunch(); /* GUESS: the name; thrown up into the air; m_Rno3: how high */
    void R1_damageJumpOut(); /* ckJumpOut: out of a row of blows, becomes angry */
    void R1_damageSlam(); /* GUESS: the name; struck down to the ground, he bounces and goes on in R1_damageLaunch */
    void R1_damageFloat();
    void R1_damageHead(); /* 12, a blow that can take the head off */
    void R1_damageStandUp(); /* 13 */
    void R1_damageLie(); /* 14, OBJ_ID_EM20 to OBJ_ID_EM22: lies for a while, stands up */
    void R1_damageDizzy(); /* 15, setDizzy */
    void R1_damageBraced(); /* GUESS: the name; 16, a bomb hit him while he had FLAG_BOMB_PROOF */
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
    void setAttack(int damage, int part, int type, int seBlk, s16 seNo); /* both blows, for moveAttack: damage, the shape of the blow, eDamageNo and the sound; seBlk -1: the usual one */
    void setAttack1(int damage, int part, int type, int seBlk, s16 seNo);
    void setAttack2(int damage, int part, int type, int seBlk, s16 seNo);
    void getPartsLocalPos(int parts, cVec *pOut); /* GUESS: the name; the place of the part, seen from the enemy */
    void moveAttack(); /* switches the collisions of the blows on while the motion marks it */
    void setAreaBlow(u32 type); /* a blow around him, AREA_BLOW_... */
    void setCounterBlow(); /* a blow around him after FLAG2_COUNTER_HIT */
    int ckAttackHit(); /* GUESS: the names of this one and the next ones; sets m_IsAttackHit */
    int setNextAttack(); /* 1: a new attack has begun */
    int ckTurnOrBlow(int isFrontOk); /* GUESS: the name; 1: he turns to the player close to him, jumps back or strikes */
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
    void shoot(int type, u32 no); /* makes the object of a shot; type: SHOT_... */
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
    void startAnger(int force);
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
    void func_00273230(); /* field_0x624 by the kind and the level; nothing calls it */
    void onDead(); /* GUESS: the name; for an enemy that has died, empty */
    void moveBoomerang(); /* GUESS: the name; it comes back into his hand or lies on his back */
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
    void setGuard(u8 isPushed); /* GUESS: the name; begins R1_guard; m_GuardTime is set by the kind and the level of the game */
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

    cDamageGive *m_pBlowSphere;   /* 0x670 what strikes the player: a ball in front of him, see moveAttack */
    int m_BlowSphereColl;         /* 0x674 */
    cDamageGive *m_pBlowCylinder; /* 0x678 the same as a cylinder */
    int m_BlowCylinderColl;       /* 0x67C */
    cDamageGive *m_pBlowAround;   /* 0x680 the same as a ball around him */
    int m_BlowAroundColl;         /* 0x684 */
    cDamageGive *m_pBlowBox;      /* 0x688 the same as a box */
    int m_BlowBoxColl;            /* 0x68C */
    cDamageGive *m_pAreaBlow;     /* 0x690 GUESS: the name; a box around him, see setAreaBlow */
    int m_AreaBlowColl;           /* 0x694 */
    cDamageTake *m_pDamageTake;   /* 0x698 */
    int m_DamageTakeColl[DAMAGE_COLL_NUM]; /* 0x69C the collisions of m_pDamageTake, -1: none */
    u8 field_0x6b0[0x4];          /* 0x6B0 */
    cGameObj *m_pPairEm;          /* 0x6B4 */
    u8 field_0x6b8[0x8];          /* 0x6B8 */
    cVec m_ReturnPos;             /* 0x6C0 */
    cVec m_PlacePos;              /* 0x6D0 */
    f32 m_PlaceAng;               /* 0x6E0 */
    cOm60 *m_pBomb[BOMB_NUM];     /* 0x6E4 */
    cOmWeapon *m_pHandWeapon;     /* 0x6EC */
    cOmWeapon *m_pActAWeapon;     /* 0x6F0 OBJ_ID_OM66: has motions of its own, cOmWeapon::R1_ACT_A */
    cOmWeapon *m_pEm23Weapon;     /* 0x6F4 OBJ_ID_OM6D of OBJ_ID_EM23; it can lose it */
    cOmWeapon *m_pHoldWeapon;     /* 0x6F8 one in each hand: holdWeapon */
    cOmWeapon *m_pHoldWeapon2;    /* 0x6FC the other hand */
    cOmWeapon *m_pAttachWeapon;   /* 0x700 belongs to his kind: attachWeapon */
    cOmWeapon *m_pEffectWeapon;   /* 0x704 GUESS: the name; OBJ_ID_OM75, OBJ_ID_OM77, OBJ_ID_OM78: the effects of his blows hang on it */
    cOmWeapon *m_pActBWeapon;     /* 0x708 OBJ_ID_OM6F, OBJ_ID_OM7A: cOmWeapon::R1_ACT_B */
    cOmItem *m_pEatItem;          /* 0x70C */
    cOmWeapon *m_pBall[BALL_NUM]; /* 0x710 */
    cOmWeapon *m_pFollowBall;     /* 0x730 */
    cOmWeapon *m_pLoopWeapon;     /* 0x734 OBJ_ID_OM69 of OBJ_ID_EM52: cOmWeapon::R1_LOOP */
    cOmWeapon *m_pJumpWeapon;     /* 0x738 OBJ_ID_OMB1, which jumps to a cEma2: cOmWeapon::R1_JUMP */
    cObj *m_pPl03;                /* 0x73C OBJ_ID_PL03 of OBJ_ID_EM52 */
    cEm63 *m_pEm63;               /* 0x740 these hang on it */
    cEm66 *m_pEm66;               /* 0x744 */
    cEm6b *m_pEm6b;               /* 0x748 */
    cEm6c *m_pEm6c;               /* 0x74C one on each side */
    cEm6c *m_pEm6c2;              /* 0x750 */
    cObj *field_0x754[2];         /* 0x754 */
    f32 m_PlayerAng;              /* 0x75C how far it would have to turn to the player */
    f32 m_PlayerAngAbs;           /* 0x760 the same without the sign */
    f32 m_BackAng;                /* 0x764 how far the player would have to turn to it */
    f32 m_BackAngAbs;             /* 0x768 the same without the sign */
    f32 m_AttackRate;             /* 0x76C how strong his blows are, by his kind */
    f32 m_DeathTime;              /* 0x770 when it ends he dies */
    u8 field_0x774[0xC];          /* 0x774 */
    GP_KAGE_WORK m_KageWork[GP_KAGE_WORK::FRAME_NUM]; /* 0x780 */
    SET_EM_DATA m_Set;            /* 0x1620 */
    cVec m_KeepPos;               /* 0x1660 */
    f32 m_KeepAng;                /* 0x1670 */
    u8 field_0x1674[0xC];         /* 0x1674 */
    cVec m_LockOnPos;             /* 0x1680 */
    cVec m_TgtPos;                /* 0x1690 */
    cVec m_GoalPos;               /* 0x16A0 the point it walks to: the next one of its way, or the player */
    cVec m_GotoPos;               /* 0x16B0 */
    f32 m_GotoTime;               /* 0x16C0 */
    EM00_GOTO_TYPE m_GotoType;    /* 0x16C4 */
    f32 m_KeepLength;             /* 0x16C8 */
    f32 m_WallRadius;             /* 0x16CC */
    u32 m_Flag;                   /* 0x16D0 */
    u32 m_Flag2;                  /* 0x16D4 */
    u32 m_NearerNum;              /* 0x16D8 how many of the others are nearer to the player */
    int m_AttackWait;             /* 0x16DC frames until it may attack again: setAttackWait */
    int m_FarAttackWait;          /* 0x16E0 frames until the next attack from far away */
    f32 m_SpecialWait;            /* 0x16E4 GUESS: the name; until its special attacks begin again */
    int m_Anger;                  /* 0x16E8 */
    int m_AngerTime;              /* 0x16EC it is angry as long as this is above 0 */
    f32 m_AngerColorRate;         /* 0x16F0 1: the usual colour, 0: that of the anger */
    f32 m_LookAng;                /* 0x16F4 how far it turns its head and shoulders to the player */
    int m_NoAreaBlowTime;         /* 0x16F8 frames in which FLAG_NO_AREA_BLOW goes on */
    f32 m_ShakeAng;               /* 0x16FC the upper part of the body shakes: startShake, moveShake */
    u8 m_ShakeCount;              /* 0x1700 odd: to the other side */
    u8 field_0x1701[0x3];         /* 0x1701 */
    f32 m_FadeRate;               /* 0x1704 */
    f32 m_SlopeAng;               /* 0x1708 */
    f32 m_Gravity;                /* 0x170C */
    f32 m_FallSpeed;              /* 0x1710 */
    f32 m_BombWait;               /* 0x1714 */
    f32 m_DeathSeWait;            /* 0x1718 */
    f32 m_UnseenWait;             /* 0x171C */
    f32 m_PairPartnerWait;        /* 0x1720 */
    f32 m_PairStartWait;          /* 0x1724 */
    f32 m_CallWait;               /* 0x1728 */
    f32 m_FloatTime;              /* 0x172C */
    f32 m_FloatWait;              /* 0x1730 */
    f32 m_FallTime;               /* 0x1734 until checkFall looks again */
    f32 m_FloatHeight;            /* 0x1738 */
    f32 m_GuardTime;              /* 0x173C it blocks as long as this is above 0 */
    f32 m_NoGuardTime;            /* 0x1740 after a blow through its guard it does not block or dodge */
    f32 m_BurrowWait;             /* 0x1744 */
    f32 m_R403PairWait;           /* 0x1748 until ckR403Pair can begin again */
    f32 m_SunglassWait;           /* 0x174C */
    f32 m_SunglassOffTime;        /* 0x1750 */
    f32 m_AfterDownTime;          /* 0x1754 it lay until just now: DAMAGE_NO_LYING still hits it */
    f32 m_SlopeSink;              /* 0x1758 sinkOnSlope */
    f32 m_NearTime;               /* 0x175C level 1 and 2: how long it has been one of the nearest */
    f32 m_NearRestTime;           /* 0x1760 and how long it stays out of it then */
    f32 m_SeparateWait;           /* 0x1764 */
    f32 m_DizzyWait;              /* 0x1768 R1_dizzy does not begin until then */
    f32 m_ArenaDownTime;          /* 0x176C */
    f32 m_NoHitTime;              /* 0x1770 */
    MESH *m_pRightHandMesh[HAND_MESH_NUM]; /* 0x1774 RH_00 to RH_02 */
    MESH *m_pLeftHandMesh[HAND_MESH_NUM];  /* 0x1780 LH_00 to LH_02 */
    MESH *m_pHeadMesh[HEAD_MESH_NUM];      /* 0x178C HD_00, HD_00_mip, HD_01 */
    MESH *m_pBodyMesh;            /* 0x1798 body or niku, by his kind */
    MESH *m_pNoseMesh;            /* 0x179C */
    cGameObj *m_pPartner;         /* 0x17A0 */
    int m_DamageSum;              /* 0x17A4 all damage that he took */
    int m_FormDamage;             /* 0x17A8 OBJ_ID_EM75, OBJ_ID_EM76: since R1_changeForm */
    int m_HpOld;                  /* 0x17AC the energy before the last blow; a blow that is blocked gives it back */
    u8 m_DamageTexTime;           /* 0x17B0 after a blow another texture flickers */
    u8 m_OmbbNo;                  /* 0x17B1 */
    u8 field_0x17b2[0x2];         /* 0x17B2 */
    int m_LastDamage;             /* 0x17B4 */
    u8 m_JumpOutLevel;            /* 0x17B8 */
    u8 m_DodgeLevel;              /* 0x17B9 */
    u8 m_StrikeBackLevel;         /* 0x17BA */
    u8 m_CanGuard;                /* 0x17BB */
    u8 m_EvadeLevel;              /* 0x17BC */
    u8 m_BlowAngerLevel;          /* 0x17BD blows make it angry. 0: no, 1: from level 3 of the game on, 2: from level 2 */
    u8 m_Form;                    /* 0x17BE */
    u8 m_HitCount;                /* 0x17BF blows since it blocked the last time: ckGuardByHits */
    u8 m_ArmorCount;              /* 0x17C0 blows taken; from 3 on it can answer with an attack and FLAG_ARMOR */
    u8 m_IsStrong;                /* 0x17C1 GUESS: the name; 0: some blows kill it at once */
    u8 m_IsSplashed;              /* 0x17C2 ckWaterSplash was there already */
    u8 m_IsMirror;                /* 0x17C3 its motions run mirrored: getMotionFlag */
    int m_DamageSeBlk;            /* 0x17C4 */
    s16 m_DamageSeNo;             /* 0x17C8 */
    s16 m_NoWeakTime;             /* 0x17CA SEQ_WEAK does not count until then */
    f32 m_DizzyTime;              /* 0x17CC while it is stunned */
    u32 m_FrameSlot;              /* 0x17D0 */
    f32 m_SwellMax;               /* 0x17D4 */
    u8 field_0x17d8[0x8];         /* 0x17D8 */
    CLOTH_INFO m_Cloth;           /* 0x17E0 */
    PEN_INFO *m_pPen;             /* 0x1860 */
    u8 m_IsAttackHit;             /* 0x1864 its attack has hit the player: ckAttackHit */
    s8 m_SwellTime;               /* 0x1865 GUESS: the name; moveEm22Swell */
    u8 m_DownCount;               /* 0x1866 how often it was thrown to the ground, for getting up sooner */
    u8 m_LaunchCount;             /* 0x1867 how often it was hit in the air, for ckJumpOut; 4 at most */
    u8 m_IsAlphaMode;             /* 0x1868 */
    s8 m_HomingNum;               /* 0x1869 what is left for R1_shootHoming */
    s8 m_TexTime;                 /* 0x186A until moveTexture changes the texture again */
    u8 m_Stage;                   /* 0x186B the stage, or that of the arena: how strong his attacks are */
    s8 m_SeparateSeWait;          /* 0x186C */
    u8 field_0x186d[0x3];         /* 0x186D */
    int m_Blow1Part;              /* 0x1870 */
    int m_Blow1Damage;            /* 0x1874 */
    int m_Blow1Type;              /* 0x1878 */
    int m_Blow1SeBlk;             /* 0x187C */
    s16 m_Blow1SeNo;              /* 0x1880 */
    u8 field_0x1882[0x2];         /* 0x1882 */
    int m_Blow2Part;              /* 0x1884 */
    int m_Blow2Damage;            /* 0x1888 */
    int m_Blow2Type;              /* 0x188C */
    int m_Blow2SeBlk;             /* 0x1890 */
    s16 m_Blow2SeNo;              /* 0x1894 */
    u8 field_0x1896[0xA];         /* 0x1896 */
    cVec m_LimbPosOld[4][2];      /* 0x18A0 the end and the start of arms and legs in the last frame, for swingPart */
    f32 m_SwingSpeed[8];          /* 0x1920 swingPart, one for each part */
    f32 m_SwingAdd;               /* 0x1940 a blow adds to it */
    u8 field_0x1944[0xC];         /* 0x1944 */
    cVec m_HangPos;               /* 0x1950 moveHang: where the end of the loose part is */
    f32 m_HangSpeed;              /* 0x1960 */
    cEm12 *m_pEm12;               /* 0x1964 */
    cEm7a *m_pEm7a;               /* 0x1968 */
    cEm53 *m_pEm53;               /* 0x196C */
    cEm57 *m_pEm57;               /* 0x1970 */
    cEm7f *m_pEm7f;               /* 0x1974 */
    u8 field_0x1978[0x8];         /* 0x1978 */
    /* size 0x1980 */
};

#endif
