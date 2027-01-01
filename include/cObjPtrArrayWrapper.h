/* The lists of the objects of the game. */
#ifndef COBJPTRARRAYWRAPPER_H
#define COBJPTRARRAYWRAPPER_H

#include <stl_vector.h>

#include "types.h"
#include "memory.h"

class cObj;

/* Memory for the lists of the C++ library, from the default heap. GUESS: the name */
template <class T>
class cHeapAllocator {
public:
    cHeapAllocator() {}
    T *allocate(size_t num) { return (T *)_MemoryAlloc(num * sizeof(T), 16, *MemDefalutHeapPtr); }
    void deallocate(T *p, size_t) { cHeap::owner(p)->free(p); }
};

class cObjPtrArrayWrapper {
public:
    typedef vector<cObj *, cHeapAllocator<cObj *> > LIST; /* GUESS: the name */

    cObjPtrArrayWrapper() { m_pList = 0; }

    void init(u32 num); /* room for so many objects. GUESS: the names of the three */
    void release();
    cObj **insert(cObj **ppPos, cObj *pObj); /* in front of ppPos; 0 = the list is full */
    cObj **push_back(cObj *pObj);            /* the same at the end */

    void turnToCamera();                     /* for pieces of the scenery: objScroll::turnToCamera of all. GUESS: the name */

    cObj **begin() { return m_pList->begin(); }
    cObj **end() { return m_pList->end(); }
    void erase(cObj **ppPos) { m_pList->erase(ppPos); }
    u32 size() const { return m_pList ? m_pList->size() : 0; }
    u32 capacity() const { return m_pList ? m_pList->capacity() : 0; }

    int isRoom() const { return size() < capacity(); } /* for one more */

    LIST *m_pList; /* 0x0 */
};

extern cObjPtrArrayWrapper objArray;     /* all objects */
extern cObjPtrArrayWrapper scrMoveArray; /* pieces of the scenery, 128 at most. GUESS: the name; those that move by themselves */

#endif
