/* Looking for objects. */
#ifndef OBJFIND_H
#define OBJFIND_H

#include "vec.h"

class cObj;

/* GUESS: the name; pos NULL: the first one; a distance below 0: however far away. NULL: there is none */
cObj *getNearestObj(int id, const cVec *pos, f32 distance);

#endif
