/* The effects of a scene. */
#ifndef EFFEVENT_H
#define EFFEVENT_H

#include "types.h"

class cObj;

void EffEventDataRegist(void *pData);
void EffEventDataRelease();
int EffEventIsCutDataExist(u32 cut);
void SetEventCutEffect(u32 cut); /* the effects that belong to a cut */
void EffectEventEndProc();
cObj *getEventObjPtr(u32 id); /* EST_DATA::m_EventObjId: the kind of object, below it its number in the event */
void addFrameRate(f32 *pCount); /* one frame on, by espSys::m_SpeedRate and cSys::m_SpeedRate, in steps of a hundredth; back. GUESS: the names */
void subFrameRate(f32 *pCount);
void SuspendEffObj(bool suspend); /* the objects of the effects stand still or go on. GUESS: the name */

#endif
