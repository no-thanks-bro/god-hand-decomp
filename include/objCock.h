/* An object of the cockpit (GUESS: from its name). */
#ifndef OBJCOCK_H
#define OBJCOCK_H

#include "types.h"
#include "cObjBase.h"

class objCock : public cObjBase {
public:
    objCock();
    virtual ~objCock();
    virtual int Initialize();
    virtual void Move();
    virtual bool isClip() const;
    void copyParts(cModel *pFrom); /* GUESS: the name; it takes the pose of another model */

    cModel *m_pParent;   /* 0x4D0 GUESS: the name; the model whose pose it takes */
    int field_0x4d4;     /* 0x4D4 ? */
    s16 m_Timer;         /* 0x4D8 */
    /* size 0x4E0 */
};

#endif
