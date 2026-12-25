/* Reading files from the disc. */
#ifndef CDVD_H
#define CDVD_H

class cHeap;

enum eDvdId {
    DVD_ID_NONE = 0 /* GUESS: with it ReadAlloc() makes a new number */
};

class cDvd {
public:
    /* The meaning of the last three parameters is not known. */
    eDvdId ReadAlloc(const char *path, void **data, cHeap &heap, eDvdId id, unsigned int, unsigned int, unsigned int);
    void CheckSleep(eDvdId id); /* like CheckWait(), but other tasks run meanwhile */
    void CheckWait(eDvdId id);
};

extern cDvd Dvd;

#endif
