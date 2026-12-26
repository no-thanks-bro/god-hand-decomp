/* The layers of the scenery: each piece of a room belongs to one, and a room shows and hides them by their number. */
#ifndef SETSCROLLFLAGSCROLLLAYER_H
#define SETSCROLLFLAGSCROLLLAYER_H

#include "types.h"

void displayScrollLayer(u32 layer, bool on);
void setAlphaScrollLayer(u32 layer, f32 alpha);
void setColorScrollLayer(u32 layer, f32 r, f32 g, f32 b);
void displayOmLayer(u32 layer, bool on);

void setEscapeActBtn(); /* GUESS: the name; the button to get free while an enemy holds the player */

/* one bit for each layer */
void SetSuspendScrollLayerAll(const u32 *pBit);
void GetViewScrollIdAll(u32 *pBit);
void SetViewScrollIdAll(const u32 *pBit);

#endif
