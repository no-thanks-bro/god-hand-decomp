#ifndef CEM57_H
#define CEM57_H

#include "types.h"
#include "cGameObj.h"
#include "emCloth.h"

/* cloth or hair that hangs on another object (SetParent) and swings */
class cEm57 : public cGameObj {
public:
    enum { PEN_NUM = 44, CLOTH_NUM = 22 };

    virtual ~cEm57();
    virtual int Initialize();
    virtual bool isClip() const;
    virtual void Move();
    void initCloth();
    void moveCloth();
    void SetParent(cObj *pParent, u32 partsNo);

    PEN_INFO m_Pen[PEN_NUM]; /* 0x05B0: by the number of the joint */
    CLOTH_INFO m_Cloth;      /* 0x2130 */
    cObj *m_pParentObj;      /* 0x21B0 */
    int m_ParentPartsNo;     /* 0x21B4 */
    /* size 0x21C0 */
};

#endif
