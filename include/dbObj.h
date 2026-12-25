/* Makes and removes the objects of the game. */
#ifndef DBOBJ_H
#define DBOBJ_H

#include "types.h"
#include "objId.h"

class cObj;

/* 0: it could not be made */
cObj *CreateObj(eObjId id, eObjId id2);
cObj *CreateEventObj(eObjId id, eObjId id2);
void ReleaseObj(cObj *pObj);
void delObj(cObj *pObj);

#endif
