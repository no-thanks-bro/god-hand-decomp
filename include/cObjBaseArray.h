/* The objects of the room. */
#ifndef COBJBASEARRAY_H
#define COBJBASEARRAY_H

#include "types.h"

class cObjBase;
class cOmBase;

/* eight characters in one number, as in cGameObj::m_SaveName; GUESS: the name */
inline u64 nameToU64(const char *name) {
    u64 id = 0;
    for (int i = 0; i < 8 && name[i]; i++) {
        id |= (u64)name[i] << (i * 8);
    }
    return id;
}

class cObjBaseArray {
public:
    /* GUESS: the names of the type and its members */
    struct LIST {
        int field_0x00;     /* 0x0 */
        cObjBase **m_pBegin; /* 0x4 */
        cObjBase **m_pEnd;   /* 0x8 */
    };

    cOmBase *SearchOM(unsigned long name); /* by cGameObj::m_SaveName; 0 = none */
    cOmBase *SearchOM(const char *name) { return SearchOM(nameToU64(name)); }

    LIST *m_pList; /* 0x0 */
};

extern cObjBaseArray objbaseArray;

#endif
