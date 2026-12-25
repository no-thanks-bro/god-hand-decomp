/* The loader for modules of SN Systems. */
#ifndef SNDLL_H
#define SNDLL_H

extern "C" {
int snInitDllSystem(void **unknown);
int snDllLoaded(void *image, void *arg);
int snDllUnload(void *image);
}

#endif
