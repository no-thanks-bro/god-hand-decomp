/* What the player can pick up (OBJ_ID_ITEM_...). */
#ifndef COMITEM_H
#define COMITEM_H

#include "types.h"
#include "cOmBase.h"

class cOmItem : public cOmBase {
public:
    void setBlockObj(const char *name);
    void setGetRangeLong(bool on);
    void setScrCheck(bool on);
    void setFixPos(const cVec &pos);

    u8 field_0x600[0x76]; /* 0x600 */
    u8 m_ItemFlag;        /* 0x676 */
    u8 field_0x677[0x19]; /* 0x677 */
    /* size 0x690 */
};

#endif
