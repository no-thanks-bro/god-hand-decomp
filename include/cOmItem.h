/* What the player can pick up (OBJ_ID_ITEM_...). */
#ifndef COMITEM_H
#define COMITEM_H

#include "types.h"
#include "cCoreSave.h"
#include "cOmBase.h"

class cDamageGive;

class cOmItem : public cOmBase {
public:
    enum { /* m_Rno0 */
        R0_WAIT,
        R0_DIE
    };
    /* m_ItemFlag */
    enum {
        ITEM_SCR_CHECK = 0,  /* the numbers of the bits; it cannot be picked up through a wall */
        ITEM_FIX_POS = 1,    /* it does not fall */
        ITEM_RANGE_LONG = 2  /* it can be picked up from further away */
    };

    cOmItem();
    virtual ~cOmItem();
    virtual int Initialize();
    virtual void Move();
    virtual void setPos(const cVec &pos);
    /* GUESS: the names from here to addGold */
    void updateSave(); /* cCoreSave learns where it lies now */
    void R0_wait();
    void R0_die();
    static void pickUp(cOmItem *pItem); /* the action button calls it */
    int isInReach();
    int isNear(); /* it lies at the feet of the player or in front of him */
    void moveParent();
    void addGold(int gold);
    int isKeyItem();
    void setPickedUp();
    void setBlockObj(const char *name);
    void setGetRangeLong(bool on);
    void setScrCheck(bool on);
    void setFixPos(const cVec &pos);
    int isLying(); /* GUESS: the name; it can be picked up: m_Rno2 is 2, 3, 6 or 7 in state 0 */
    void setParent(cObj *pParent, int partsNo, const cVec &pos, const cVec &rot); /* it hangs on this part */
    void clearParent(); /* GUESS: the name; it hangs on nothing any more */
    bool isTaken();     /* GUESS: the name; m_IsTaken */
    void setDrop(); /* GUESS: the name; it leaves the enemy that has carried it */
    void setTaken(); /* GUESS: the name; the state after an enemy has picked it up */

    f32 m_Gravity;               /* 0x600 */
    u8 field_0x604[0xC];         /* 0x604 */
    cVec m_Speed;                /* 0x610 */
    f32 m_StartPosY;             /* 0x620 */
    u8 field_0x624[0xC];         /* 0x624 */
    cObj *m_pParent;             /* 0x630 */
    int m_ParentPartsNo;         /* 0x634 */
    cVec m_ParentPos;            /* 0x640 */
    cVec m_ParentRot;            /* 0x650 */
    u8 m_IsTaken;                /* 0x660 */
    u8 field_0x661;              /* 0x661 */
    s16 m_ItemNo;                /* 0x662 ITEM_SAVE::m_No, 0: cCoreSave does not remember it */
    u64 m_BlockObj;              /* 0x668 the name of an object; as long as it stands the item cannot be picked up */
    int m_ActType;               /* 0x670 eActType */
    u8 m_IsPickUp;               /* 0x674 the action button was pressed */
    u8 m_IsNoNearFade;           /* 0x675: it does not vanish in front of the camera */
    ITEM_FLAG m_ItemFlag;        /* 0x676 */
    ITEM_FLAG m_ItemFlagOld;     /* 0x677 what cCoreSave has */
    cOmBase *m_pContent;         /* 0x678 the scroll or the reel that comes out of a chest */
    int m_DropItemOld;           /* 0x67C what cCoreSave has */
    cDamageGive *m_pDamageGive;  /* 0x680 of a thing that explodes */
    /* size 0x690 */
};

#endif
