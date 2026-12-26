/* The layers of the scenery: each piece of a room belongs to one, and a room shows and hides them by their number. */
#ifndef SETSCROLLFLAGSCROLLLAYER_H
#define SETSCROLLFLAGSCROLLLAYER_H

#include "types.h"
#include "objId.h"

class cVec;

void displayScrollLayer(u32 layer, bool on);
void setAlphaScrollLayer(u32 layer, f32 alpha);
void setColorScrollLayer(u32 layer, f32 r, f32 g, f32 b);
void displayOmLayer(u32 layer, bool on);

void func_002DC4B8(cObj *pObj);
f32 getGroundHeight(const cVec &pos); /* GUESS: the name; the height of the floor below, from 0.5 above it; pos.y when there is none */

void setEscapeActBtn(); /* GUESS: the name; the button to get free while an enemy holds the player */
void setMashActBtn(); /* GUESS: the name; the button that he presses again and again for blows at the enemy he sits on */

/* the number of the model of the enemy id in the file of the enemy fileId, -1: it is not there */
int GetEm00CharIndex(eObjId fileId, eObjId id);

/* one bit for each layer */
void SetSuspendScrollLayerAll(const u32 *pBit);
void GetViewScrollIdAll(u32 *pBit);
void SetViewScrollIdAll(const u32 *pBit);

#endif
