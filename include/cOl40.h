/* A carriage that the player beats to pieces, side by side. */
#ifndef COL40_H
#define COL40_H

#include "cObjBase.h"
#include "cOmBase.h"
#include "cScrPiece.h"

class cDamageTake;

/* GUESS: the names of the parts, from the places of their collisions */
class cOl40 : public cOmBase {
public:
    enum {
        PIECE_NUM = 20,
        PARTS_BODY = 5 /* the joint that shakes */
    };

    /* what is beaten and broken by itself. PART_ALL: the whole body, hit by every blow */
    enum ePart {
        PART_ALL = 0,
        PART_FRONT = 1,
        PART_BACK = 2,
        PART_LEFT = 3,
        PART_RIGHT = 4,
        PART_TOP_FRONT = 5,
        PART_TOP_BACK = 6,
        PART_NUM = 7
    };

    /* how much a part is damaged */
    enum eLook {
        LOOK_WHOLE = 0,
        LOOK_DAMAGE_1 = 1,
        LOOK_DAMAGE_2 = 2,
        LOOK_DAMAGE_3 = 3,
        LOOK_BROKEN = 4
    };

    /* the layers of its meshes: the first one of each part, LOOK_WHOLE; the others follow in the order of eLook. What is broken shows the last one */
    enum {
        LAYER_BODY = 0,
        LAYER_FRONT = 1,
        LAYER_FRONT_2 = 6, /* changes with LAYER_FRONT, until LOOK_DAMAGE_2 */
        LAYER_LEFT = 11,
        LAYER_RIGHT = 16,
        LAYER_BACK = 21,
        LAYER_BACK_2 = 26, /* as LAYER_FRONT_2 */
        LAYER_BACK_GLASS = 30, /* the glasses and the top go until LOOK_DAMAGE_1, then nothing is left */
        LAYER_LEFT_GLASS = 36,
        LAYER_RIGHT_GLASS = 40,
        LAYER_TOP_BACK = 46,
        LAYER_TOP_FRONT = 50,
        LAYER_BODY_BROKEN = 128
    };

    /* m_PartStep: what was shown last. PART_FRONT: a eLook; the sides with a glass and the two at the top: */
    enum {
        STEP_GLASS_WHOLE = 0,
        STEP_GLASS_DAMAGE = 1,
        STEP_WHOLE = 2, /* the glass is gone */
        STEP_DAMAGE_1 = 3,
        STEP_DAMAGE_2 = 4,
        STEP_DAMAGE_3 = 5,
        STEP_BROKEN = 6
    };
    enum {
        STEP_TOP_WHOLE = 0,
        STEP_TOP_DAMAGE = 1,
        STEP_TOP_BROKEN = 2
    };

    /* the sounds of its parts, of SE_BLK_ROOM. GUESS: the names */
    enum {
        SE_HIT = 0x10F,
        SE_DENT = 0x111,             /* LOOK_DAMAGE_1, LOOK_DAMAGE_2 */
        SE_TEAR = 0x112,             /* pieces come off */
        SE_GLASS = 0x113,
        SE_FRONT_BREAK = 0x114,      /* beside SE_TEAR */
        SE_LEFT_GLASS_BREAK = 0x115, /* beside SE_GLASS */
        SE_BODY_BREAK = 0x116,
        SE_HIT_BROKEN = 0x117        /* a blow on a part that is broken already */
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_DIE = 1
    };

    cOl40();
    virtual ~cOl40();
    virtual int Initialize();
    virtual void Move();
    virtual void Trans_Extra();
    int isDead();
    void setVitalMax(int vital); /* of the four sides */
    /* GUESS: the names from here on */
    void R0_wait();
    void R0_die();
    void checkPartDamage();
    void moveFront();
    void moveBack();
    void moveLeft();
    void moveRight();
    void moveTopFront();
    void moveTopBack();
    void breakAll();
    void setBodyLook(int look);
    void setFrontLook(int look);
    void setBackGlassLook(int look);
    void setBackLook(int look);
    void setLeftGlassLook(int look);
    void setLeftLook(int look);
    void setRightGlassLook(int look);
    void setRightLook(int look);
    void setTopFrontLook(int look);
    void setTopBackLook(int look);
    void startPiece(int no);
    void moveShake();
    void startShake(f32 damage);

    void setPartHp(u32 no, int hp) {
        if (no < PART_NUM) {
            m_PartHpMax[no] = hp;
            m_PartHp[no] = hp;
        }
    }
    void subPartHp(u32 no, int damage) {
        if (no < PART_NUM) {
            m_PartHp[no] -= damage;
            if (m_PartHp[no] < 0) {
                m_PartHp[no] = 0;
            }
        }
    }

    cDamageTake *m_pDamageTake[PART_NUM]; /* 0x600 */
    s16 m_PartHp[PART_NUM];               /* 0x61C */
    s16 m_PartHpMax[PART_NUM];            /* 0x62A */
    f32 m_PartWait[PART_NUM];             /* 0x638 until the next blow counts */
    u8 m_PartStep[PART_NUM];              /* 0x654 */
    u8 m_IsBroken[PART_NUM];              /* 0x65B */
    s16 m_Damage;                         /* 0x662 */
    cScrPiece m_Piece[PIECE_NUM];         /* 0x670 */
    cVec m_BodyPos;                       /* 0xDF0 where PARTS_BODY stands at rest */
    cVec m_BodyRot;                       /* 0xE00 */
    f32 m_ShakeHeight;                    /* 0xE10 */
    f32 m_ShakeRotX;                      /* 0xE14 */
    f32 m_ShakeRotZ;                      /* 0xE18 */
    f32 m_ShakeAng;                       /* 0xE1C */
    GP_KAGE_WORK m_Kage[GP_KAGE_WORK::FRAME_NUM]; /* 0xE20 */
    /* size 0x1CC0 */
};

#endif
