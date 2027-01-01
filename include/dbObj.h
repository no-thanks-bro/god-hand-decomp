/* Makes and removes the objects of the game. */
#ifndef DBOBJ_H
#define DBOBJ_H

#include "types.h"
#include "objId.h"

class cObj;

struct FOG_COLOR {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

/* The fog of a model with cModel::m_FogType. GUESS: the names */
extern f32 ModelFogNear; /* where it begins */
extern f32 ModelFogFar;  /* where it ends */
extern FOG_COLOR ModelFogBlack; /* FOG_TYPE_BLACK */
extern FOG_COLOR ModelFogWhite; /* FOG_TYPE_WHITE */

inline f32 &getModelFogNear() { return ModelFogNear; }
inline f32 &getModelFogFar() { return ModelFogFar; }

/* 0: it could not be made */
cObj *CreateObj(eObjId id, eObjId id2);
cObj *CreateEventObj(eObjId id, eObjId id2);
/* GUESS: the names of all down to newEventObjData. CreateObj is makeObj and entryObj. */
cObj *newObjData(eObjId id, eObjId id2); /* its class, its number and its data file */
int isObjRoom(eObjId id);  /* the lists are not full */
int addObj(cObj *pObj);    /* 0: they are */
cObj *makeObj(eObjId id, eObjId id2); /* it is in no list yet */
cObj *entryObj(eObjId id, cObj *pObj); /* puts it into the lists; it is deleted if they are full */
cObj *makeEventObj(eObjId id, eObjId id2);
cObj *newEventObjData(eObjId id, eObjId id2);
void ReleaseObj(cObj *pObj);
void delObj(cObj *pObj);
void execReleaseObj(); /* the objects that ReleaseObj has marked are removed */
void releaseObjAll();  /* all objects and their memory */

void ObjTrans(); /* draws all objects */

#endif
