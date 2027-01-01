/* The hair of the player: it hangs on a joint of his figure and swings. */
#ifndef PL01_H
#define PL01_H

#include "types.h"
#include "cObjBase.h"
#include "emCloth.h"

class pl01 : public cObjBase {
public:
    enum { PEN_NUM = 44 };

    virtual ~pl01();
    virtual int Initialize();
    virtual bool isClip() const;
    virtual void Move();
    void initCloth();
    void moveCloth();
    void SetParent(cObj *pParent, u32 partsNo);

    PEN_INFO m_Pen[PEN_NUM]; /* 0x04D0: by the number of the joint */
    CLOTH_INFO m_Cloth;      /* 0x2050 */
    cObj *m_pParentObj;      /* 0x20D0 */
    int m_ParentPartsNo;     /* 0x20D4 */
    /* size 0x20E0 */
};

#endif
