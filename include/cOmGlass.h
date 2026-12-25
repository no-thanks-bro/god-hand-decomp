/* Panes of glass: gone at the first blow. */
#ifndef COMGLASS_H
#define COMGLASS_H

#include "cOmBase.h"

class cDamageTake;

class cOmGlass : public cOmBase
{
public:
    cOmGlass();
    virtual ~cOmGlass();
    virtual int Initialize();
    virtual void Move();
    virtual void setBreak();
    virtual void callBreakSe();

    cDamageTake *m_pDamageTake; /* 0x600 */
    /* size 0x610 */
};

#endif
