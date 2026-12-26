/* What the player can pick up (OBJ_ID_ITEM_...). */
#ifndef COMITEM_H
#define COMITEM_H

#include "types.h"
#include "cCoreSave.h"
#include "cOmBase.h"

class cOmItem : public cOmBase {
public:
    void setBlockObj(const char *name);
    void setGetRangeLong(bool on);
    void setScrCheck(bool on);
    void setFixPos(const cVec &pos);
    int isLying(); /* GUESS: the name; it can be picked up: m_Rno2 is 2, 3, 6 or 7 in state 0 */
    void setParent(cObj *pParent, int partsNo, const cVec &pos, const cVec &rot); /* it hangs on this part */
    void setTaken(); /* GUESS: the name; the state after an enemy has picked it up */

    u8 field_0x600[0x62]; /* 0x600 */
    u16 m_ItemNo;         /* 0x662 ITEM_SAVE::m_No, 0: cCoreSave does not remember it */
    u8 field_0x664[0x12]; /* 0x664 */
    ITEM_FLAG m_ItemFlag;    /* 0x676 */
    ITEM_FLAG m_ItemFlagOld; /* 0x677 what cCoreSave has */
    u8 field_0x678[0x18]; /* 0x678 */
    /* size 0x690 */
};

#endif
