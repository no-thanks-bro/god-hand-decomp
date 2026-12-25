/* The library of the disc drive. */
#ifndef _LIBCDVD_H_
#define _LIBCDVD_H_

#define SCECdPS2DVD 0x14
#define SCECdComplete 0x02

extern "C" {
int sceCdGetDiskType(void);
int sceCdDiskReady(int mode);
}

#endif
