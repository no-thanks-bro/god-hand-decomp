/* Makes and removes the objects of the game. */
#ifndef DBOBJ_H
#define DBOBJ_H

#include "types.h"

class cObj;

void ReleaseObj(cObj *pObj);
void delObj(cObj *pObj);

#endif
