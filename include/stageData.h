/* The data files of the stages. */
#ifndef STAGEDATA_H
#define STAGEDATA_H

#include "types.h"

/* the part with this name in a file that begins with the number, the offsets and the names of its parts; no: how many of the same name to skip. 0: there is none */
u32 *SearchData(u32 *data, const char *name, u32 no);
u32 *SearchCameraData(const char *name);

#endif
