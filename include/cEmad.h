#ifndef CEMAD_H
#define CEMAD_H

#include "types.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cSnd.h"

/* stands in some rooms and lets the player into an extra game; it turns to him all the time */
class cEmad : public cEmBase {
public:
    enum {
        EFF_DATA = 0xD7,           /* eEffDataType */
        EXTRA_GAME_ROOM = 0x43
    };

    cEmad();
    virtual ~cEmad();
    virtual int setup(const SET_EM_DATA *pSet, cEmBase *pParent);
    virtual void Release();
    virtual void Move();
    void checkEnter();
    virtual bool isClip() const;
    virtual void vfunc_20();
    int initModel();

    GP_KAGE_WORK m_KageWork[2]; /* 0x0670 */
    SET_EM_DATA m_Set;          /* 0x1510 */
    eSndId m_SeId;                /* 0x1550: the sound that it makes all the time */
    /* size 0x1560 */
};

#endif
