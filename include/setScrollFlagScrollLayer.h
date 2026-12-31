/* The layers of the scenery: each piece of a room belongs to one, and a room shows and hides them by their number. */
#ifndef SETSCROLLFLAGSCROLLLAYER_H
#define SETSCROLLFLAGSCROLLLAYER_H

#include "types.h"
#include "objId.h"

class cVec;
class cObj;
class cEm00;
class cOmItem;

void displayScrollLayer(u32 layer, bool on);
void setAlphaScrollLayer(u32 layer, f32 alpha);
void setColorScrollLayer(u32 layer, f32 r, f32 g, f32 b);
void displayOmLayer(u32 layer, bool on);

/* how far to turn from a direction to see another place, at most max, in radians */
void Turn_dest_Y(const f32 *from, f32 rotX, f32 rotY, const f32 *to, f32 maxX, f32 maxY, f32 *pRotX, f32 *pRotY);

class cObjBase;
void Add_nullspeedDir(cObjBase *obj, f32 angY); /* moves it by the speed of its motion, but in this direction */

f32 getFloorHeight(const cVec &pos); /* GUESS: the name; the same from 1.0 above it */
f32 getGroundHeight(const cVec &pos); /* GUESS: the name; the height of the floor below, from 0.5 above it; pos.y when there is none */

/* each offers the player one thing to do with the action button now */
void SetActionJumpUp();
void SetActionJumpDown();
void SetActionKickBomb();
void SetActionClearFire(); /* GUESS: the name; pl00::clearFire */
void SetActionStamp(void *obj); /* kicks somebody who lies there */
void SetActionTakeWeapon(const cVec &pos); /* GUESS: the names of these three; the states 45, 47 and 48 of pl00 */
void SetActionTakeNextWeapon(const cVec &pos);
void SetActionTakeThrowObj(const cVec &pos);
void SetActionCreateWeapon(); /* the state 46 of pl00, only in r608 */
void SetActionPickUpItem(cOmItem *pItem);
/* GUESS: the names of the rest; what the player does with an enemy, by the number of his state or of pl00::setCatched */
void SetActionBackAttack(cEm00 *pEm); /* GUESS: the names of these three; the states R1_BACK_ATTACK and R1_CATCH_WEAK of pl00 */
void SetActionBackAttackTurn(cEm00 *pEm); /* he turns his back to it */
void SetActionCatchWeak(cEm00 *pEm);
void SetActionCatched22(cEm00 *pEm);
void SetActionCatched39(cObj *pObj);
void SetActionCatch(cEm00 *pEm); /* the throw that belongs to the kind of the enemy */
void setEscapeActBtn(); /* GUESS: the name; the button to get free while an enemy holds the player */
void setMashActBtn(); /* GUESS: the name; the button that he presses again and again for blows at the enemy he sits on */

/* pos, a sphere with the radius posRadius, against a simple shape. pDist gets its distance from the middle, pHit the place in the middle next to it; both can be NULL.
   GUESS: the names of all four */
bool hitCkCylinder(const cVec *from, const cVec *to, const cVec *pos, f32 radius, f32 posRadius, f32 *pDist, cVec *pHit);
bool hitCkBox(const cVec *from, const cVec *to, const cVec *pos, f32 width, f32 height, f32 posRadius, f32 *pDist, cVec *pHit);
int hitCkSphere(const cVec *center, const cVec *pos, f32 radius, f32 posRadius, f32 *pDist, cVec *pHit);
int hitCkCylinderY(const cVec *center, const cVec *pos, f32 radius, f32 height, f32 posRadius, f32 *pDist, cVec *pHit); /* it stands upright */

u32 getItemNumInRoom();

/* the number of the model of the enemy id in the file of the enemy fileId, -1: it is not there */
int GetEm00CharIndex(eObjId fileId, eObjId id);

/* one bit for each layer */
void SetSuspendScrollLayerAll(const u32 *pBit);
void GetViewScrollIdAll(u32 *pBit);
void SetViewScrollIdAll(const u32 *pBit);

#endif
