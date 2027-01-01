#ifndef CEM12_H
#define CEM12_H

#include "types.h"
#include "cGameObj.h"
#include "emCloth.h"

class cEm00;

/* cloth or hair that hangs on another object (SetParent) and swings */
class cEm12 : public cGameObj {
public:
    enum { PEN_NUM = 44, CLOTH_NUM = 21 };

    virtual ~cEm12();
    virtual int Initialize();
    virtual bool isClip() const;
    virtual void Move();
    void initCloth();
    void moveCloth();
    void SetParent(cObj *pParent, u32 partsNo);

    PEN_INFO m_Pen[PEN_NUM]; /* 0x05B0: by the number of the joint */
    CLOTH_INFO m_Cloth;      /* 0x2130 */
    cEm00 *m_pParentObj;      /* 0x21B0 */
    int m_ParentPartsNo;     /* 0x21B4 */
    /* size 0x21C0 */
};

#endif
