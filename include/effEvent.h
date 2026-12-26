/* The effects of a scene. */
#ifndef EFFEVENT_H
#define EFFEVENT_H

#include "types.h"

void EffEventDataRegist(void *pData);
void EffEventDataRelease();
void SetEventCutEffect(u32 cut); /* the effects that belong to a cut */
void EffectEventEndProc();

#endif
