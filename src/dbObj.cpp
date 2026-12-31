#include <new>
#include <stl_vector.h>
#include <stl_algo.h>
#include <string.h>

#include "dbObj.h"
#include "include_asm.h"
#include "Sys.h"
#include "cDataManager.h"
#include "cIDParam.h"
#include "cObjBaseArray.h"
#include "cObjPtrArrayWrapper.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "eekernel.h"
#include "espEmitter.h"
#include "espSys.h"
#include "espWork.h"
#include "gp.h"
#include "main.h"
#include "memory.h"
#include "mesh.h"
#include "mt19937.h"
#include "cEm00.h"
#include "cEm12.h"
#include "cEm30.h"
#include "cEm32.h"
#include "cEm3f.h"
#include "cEm53.h"
#include "cEm57.h"
#include "cEm63.h"
#include "cEm66.h"
#include "cEm6b.h"
#include "cEm6c.h"
#include "cEm7a.h"
#include "cEm7f.h"
#include "cEma2.h"
#include "cEma5.h"
#include "cEma6.h"
#include "cEmad.h"
#include "cObjSimple.h"
#include "cObjTestSet.h"
#include "cOl00.h"
#include "cOl01.h"
#include "cOl02.h"
#include "cOl03.h"
#include "cOl04.h"
#include "cOl05.h"
#include "cOl06.h"
#include "cOl07.h"
#include "cOl08.h"
#include "cOl09.h"
#include "cOl0a.h"
#include "cOl0c.h"
#include "cOl0d.h"
#include "cOl0e.h"
#include "cOl10.h"
#include "cOl11.h"
#include "cOl12.h"
#include "cOl13.h"
#include "cOl14.h"
#include "cOl15.h"
#include "cOl16.h"
#include "cOl17.h"
#include "cOl18.h"
#include "cOl19.h"
#include "cOl1a.h"
#include "cOl1b.h"
#include "cOl1c.h"
#include "cOl1d.h"
#include "cOl1f.h"
#include "cOl20.h"
#include "cOl21.h"
#include "cOl22.h"
#include "cOl23.h"
#include "cOl24.h"
#include "cOl25.h"
#include "cOl26.h"
#include "cOl28.h"
#include "cOl29.h"
#include "cOl2b.h"
#include "cOl2c.h"
#include "cOl2d.h"
#include "cOl2e.h"
#include "cOl2f.h"
#include "cOl30.h"
#include "cOl31.h"
#include "cOl32.h"
#include "cOl40.h"
#include "cOm00.h"
#include "cOm01.h"
#include "cOm02.h"
#include "cOm03.h"
#include "cOm04.h"
#include "cOm05.h"
#include "cOm06.h"
#include "cOm07.h"
#include "cOm08.h"
#include "cOm09.h"
#include "cOm0a.h"
#include "cOm0b.h"
#include "cOm0c.h"
#include "cOm0d.h"
#include "cOm0e.h"
#include "cOm0f.h"
#include "cOm10.h"
#include "cOm11.h"
#include "cOm12.h"
#include "cOm13.h"
#include "cOm14.h"
#include "cOm17.h"
#include "cOm18.h"
#include "cOm19.h"
#include "cOm1a.h"
#include "cOm1b.h"
#include "cOm1c.h"
#include "cOm1d.h"
#include "cOm1e.h"
#include "cOm1f.h"
#include "cOm20.h"
#include "cOm22.h"
#include "cOm23.h"
#include "cOm24.h"
#include "cOm25.h"
#include "cOm26.h"
#include "cOm27.h"
#include "cOm28.h"
#include "cOm29.h"
#include "cOm2a.h"
#include "cOm2b.h"
#include "cOm2c.h"
#include "cOm2d.h"
#include "cOm2e.h"
#include "cOm2f.h"
#include "cOm30.h"
#include "cOm31.h"
#include "cOm32.h"
#include "cOm33.h"
#include "cOm34.h"
#include "cOm35.h"
#include "cOm36.h"
#include "cOm37.h"
#include "cOm38.h"
#include "cOm39.h"
#include "cOm3a.h"
#include "cOm3b.h"
#include "cOm3c.h"
#include "cOm3d.h"
#include "cOm3e.h"
#include "cOm3f.h"
#include "cOm40.h"
#include "cOm41.h"
#include "cOm42.h"
#include "cOm43.h"
#include "cOm44.h"
#include "cOm45.h"
#include "cOm46.h"
#include "cOm47.h"
#include "cOm48.h"
#include "cOm49.h"
#include "cOm4f.h"
#include "cOm50.h"
#include "cOm51.h"
#include "cOm52.h"
#include "cOm53.h"
#include "cOm54.h"
#include "cOm55.h"
#include "cOm56.h"
#include "cOm57.h"
#include "cOm58.h"
#include "cOm59.h"
#include "cOm5a.h"
#include "cOm5c.h"
#include "cOm5d.h"
#include "cOm5e.h"
#include "cOm5f.h"
#include "cOm60.h"
#include "cOm71.h"
#include "cOm81.h"
#include "cOmBase.h"
#include "cOmItem.h"
#include "cOmTrump.h"
#include "cOmWeapon.h"
#include "cOmb0.h"
#include "cOmb2.h"
#include "cOmb3.h"
#include "cOmb5.h"
#include "cOmb6.h"
#include "cOmbb.h"
#include "cOmbd.h"
#include "cOmbe.h"
#include "cOmbf.h"
#include "cOme9.h"
#include "cOmea.h"
#include "cOmeb.h"
#include "objCock.h"
#include "objScroll.h"
#include "pl00.h"
#include "pl01.h"
#include "pl03.h"

/* It only stands at a place. */
class objDummy : public cObjBase {
public:
    virtual int Initialize() {
        m_Rno0 = R0_MOVE;
        return 1;
    }
    virtual void Move() {}
    virtual bool isClip() const { return false; }

    enum { R0_MOVE = 1 };
};

/* A model that a test looks at. */
class dbObj : public cObjBase {
public:
    virtual ~dbObj() {}
    virtual int Initialize() {
        m_TransFlag |= 0x8000000;
        m_BaseFlag |= BASE_NO_LIGHT_AREA;
        return 1;
    }
    virtual void Move() {
        if (!(m_ModelFlag & 0x2)) {
            calcParts();
            if (m_IKFlag >= 0) {
                m_IK.InverseKinematics(this);
                calcWorldParts();
            }
        }
    }
};

void MoveEffect() {
    EffectTime = *T1_COUNT;
    g_iObjCnt = 0;
    if (!(Sys.m_StopFlag[0] & cSys::STOPFLAG_EFFECT)) {
        MoveEmitter();
        MoveEsp();
        EspSys.m_SpeedRate = 1.0f;
    }
    EffectTime = EffectTime - *T1_COUNT;
}

/* The Mersenne Twister, as its authors published it. */
#define N 624
#define M 397
#define MATRIX_A 0x9908B0DF
#define UPPER_MASK 0x80000000
#define LOWER_MASK 0x7FFFFFFF

static u32 mt[N];
static int mti = N + 1;

void init_genrand(u32 s) {
    mt[0] = s;
    for (mti = 1; mti < N; mti++) {
        mt[mti] = 1812433253UL * (mt[mti - 1] ^ (mt[mti - 1] >> 30)) + mti;
    }
}

/* The same from a row of numbers. GUESS: the game removed this function; known is only its last instruction */
void init_by_array(u32 init_key[], u32 key_length) {
    int i, j, k;
    init_genrand(19650218);
    i = 1;
    j = 0;
    k = (N > key_length ? N : key_length);
    for (; k; k--) {
        mt[i] = (mt[i] ^ ((mt[i - 1] ^ (mt[i - 1] >> 30)) * 1664525)) + init_key[j] + j;
        i++;
        j++;
        if (i >= N) {
            mt[0] = mt[N - 1];
            i = 1;
        }
        if (j >= key_length) {
            j = 0;
        }
    }
    for (k = N - 1; k; k--) {
        mt[i] = (mt[i] ^ ((mt[i - 1] ^ (mt[i - 1] >> 30)) * 1566083941)) - i;
        i++;
        if (i >= N) {
            mt[0] = mt[N - 1];
            i = 1;
        }
    }
    mt[0] = 0x80000000;
}

u32 genrand_int32() {
    u32 y;
    static u32 mag01[2] = {0x0, MATRIX_A};

    if (mti >= N) {
        int kk;

        if (mti == N + 1) {
            init_genrand(5489);
        }
        for (kk = 0; kk < N - M; kk++) {
            y = (mt[kk] & UPPER_MASK) | (mt[kk + 1] & LOWER_MASK);
            mt[kk] = mt[kk + M] ^ (y >> 1) ^ mag01[y & 0x1];
        }
        for (; kk < N - 1; kk++) {
            y = (mt[kk] & UPPER_MASK) | (mt[kk + 1] & LOWER_MASK);
            mt[kk] = mt[kk + (M - N)] ^ (y >> 1) ^ mag01[y & 0x1];
        }
        y = (mt[N - 1] & UPPER_MASK) | (mt[0] & LOWER_MASK);
        mt[N - 1] = mt[M - 1] ^ (y >> 1) ^ mag01[y & 0x1];
        mti = 0;
    }

    y = mt[mti++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= (y >> 18);
    return y;
}

/* GUESS: the name, and the text around the two instructions; no other place converts a number in this way */
inline f32 randToFloat(int x) {
    f32 r;
    __asm__ __volatile__(
        ".set noreorder\n"
        "mtc1 %1, $f4\n"
        "cvt.s.w %0, $f4\n"
        ".set reorder"
        : "=f"(r)
        : "r"(x)
        : "$f4");
    return r;
}

/* a number from 0 to 1 */
f32 genrand_real() {
    return randToFloat(genrand_int32() >> 1) * (1.0f / 2147483648.0f);
}

void *operator new(size_t size) {
    return _MemoryAlloc(size, 16, *MemDefalutHeapPtr);
}

void *operator new[](size_t size) {
    return _MemoryAlloc(size, 16, *MemDefalutHeapPtr);
}

void operator delete(void *p) {
    if (p) {
        cHeap::owner(p)->free(p);
    }
}

void operator delete[](void *p) {
    if (p) {
        cHeap::owner(p)->free(p);
    }
}

cHeap ObjHeap;
cHeap ScrHeap;
cObjPtrArrayWrapper objArray;
cScrArray scrArray;
cObjPtrArrayWrapper scrMoveArray;
cObjBaseArray objbaseArray;

u8 ObjNo = 0;

void releaseObjAll() {
    objArray.release();
    scrArray.release();
    scrMoveArray.release();
    objbaseArray.release();
    ScrHeap.release();
    ObjHeap.release();
}

/* takes it out of the lists and deletes it */
inline void eraseObj(cObj **ppObj) {
    if ((*ppObj)->m_Id == 0) {
        scrArray.erase(find(scrArray.begin(), scrArray.end(), *ppObj));
        cObj **pp = find(scrMoveArray.begin(), scrMoveArray.end(), *ppObj);
        if (pp < scrMoveArray.end()) {
            scrMoveArray.erase(pp);
        }
    } else {
        objbaseArray.erase(find(((cObjPtrArrayWrapper &)objbaseArray).begin(), ((cObjPtrArrayWrapper &)objbaseArray).end(), *ppObj));
    }
    delete *ppObj;
    objArray.erase(ppObj);
}

void ObjTrans() {
    cObj **ppObj = objArray.begin();
    while (ppObj != objArray.end()) {
        cObj *pObj = *ppObj;
        if (pObj->m_ModelFlag & cObj::MODEL_RELEASED) {
            if (pObj->m_ModelFlag & 0x20000000) { /* two frames after ReleaseObj */
                eraseObj(ppObj);
            } else {
                if (pObj->m_ModelFlag & 0x40000000) {
                    pObj->m_ModelFlag |= 0x20000000;
                    ppObj++;
                } else {
                    pObj->m_ModelFlag |= 0x40000000;
                    ppObj++;
                }
            }
        } else {
            if (!(pObj->m_ModelFlag & cObj::MODEL_SUSPEND)) {
                pObj->m_ModelFlag |= 0x200000;
                if (!((*ppObj)->m_ModelFlag & 0x80000)) {
                    if (g_SceAt.isDisp((*ppObj)->m_Layer)) {
                        (*ppObj)->Trans();
                    }
                } else {
                    (*ppObj)->Trans_screen();
                }
            }
            ppObj++;
        }
    }
}

void execReleaseObj() {
    cObj **ppObj = objArray.begin();
    while (ppObj != objArray.end()) {
        cObj *pObj = *ppObj;
        if (pObj->m_ModelFlag & cObj::MODEL_RELEASED) {
            if (pObj->m_ModelFlag & 0x20000000) { /* two frames after ReleaseObj */
                eraseObj(ppObj);
            } else {
                if (pObj->m_ModelFlag & 0x40000000) {
                    pObj->m_ModelFlag |= 0x20000000;
                    ppObj++;
                } else {
                    pObj->m_ModelFlag |= 0x40000000;
                    ppObj++;
                }
            }
        } else {
            ReleaseObj(pObj);
        }
    }
}

cObj *CreateObj(eObjId id, eObjId id2) {
    return entryObj(id, makeObj(id, id2));
}

cObj *makeObj(eObjId id, eObjId id2) {
    if (!isObjRoom(id)) {
        return NULL;
    }
    return newObjData(id, id2);
}

cObj *entryObj(eObjId id, cObj *pObj) {
    if (pObj) {
        if (addObj(pObj)) {
            return pObj;
        }
        delete pObj;
    }
    return NULL;
}

int isObjRoom(eObjId id) {
    if (id == 0) {
        if (objArray.isRoom() && scrArray.isRoom()) {
            return 1;
        }
        return 0;
    } else {
        if (objArray.isRoom() && objbaseArray.isRoom()) {
            return 1;
        }
        return 0;
    }
}

int addObj(cObj *pObj) {
    if (pObj->m_Id == 0) {
        if (objArray.isRoom() && scrArray.isRoom()) {
            objArray.push_back(pObj);
            scrArray.push_back(pObj);
            return 1;
        }
    } else {
        if (objArray.isRoom() && objbaseArray.isRoom()) {
            objArray.push_back(pObj);
            objbaseArray.push_back(pObj);
            return 1;
        }
    }
    return 0;
}

/* Shows two numbers of objects as a bar, those there are and those there is room for. GUESS: the game removed this function; known are only its place, its colours and
   its last instruction */
void drawObjNum(u32 num, u32 max) {
    static cIDPoint pos = {0.0f, 150.0f};
    static cIDColor back = {0x80000000};
    static cIDColor bar = {0x80FFFFFF};
    Gp_draw_rect(pos.x * 16.0f, pos.y * 16.0f, 0.0f, max * 16, 128.0f, back.rgba, 0.0f, NULL, OT_TYPE_8, 1, 1);
    Gp_draw_rect(pos.x * 16.0f, pos.y * 16.0f, 1.0f, num * 16, 128.0f, bar.rgba, 0.0f, NULL, OT_TYPE_8, 1, 1);
}

template <class T>
T *newScr() {
    void *p = _MemoryAlloc(sizeof(T), 16, ScrHeap);
    if (p) {
        memset(p, 0, sizeof(T));
        return new (p) T;
    }
    return NULL;
}

template <class T>
T *newObj() {
    if (!(Sys.m_Flag58c[2] & cSys::FLAG594_NO_OBJ)) {
        void *p = _MemoryAlloc(sizeof(T), 16, ObjHeap);
        if (p) {
            memset(p, 0, sizeof(T));
            return new (p) T;
        }
    }
    return NULL;
}

template <class T>
T *newEm() {
    if (!(Sys.m_Flag58c[2] & cSys::FLAG594_NO_EM)) {
        void *p = _MemoryAlloc(sizeof(T), 16, RoomHeap);
        if (p) {
            memset(p, 0, sizeof(T));
            return new (p) T;
        }
    }
    return NULL;
}

inline bool isIdGiven(eObjId id) { return id != OBJ_ID_NONE; }

/* Gives an object its data file, that of id2 when there is none for id. Returns the object, or NULL when it was deleted for want of a file */
inline cObj *setObjData(cObj *pObj, eObjId id, eObjId id2) {
    void *pData;

    if (FileNoFromObjId(id) != -1) {
        pData = g_EmdManager.getDataAddress(id);
        if (pData) {
            pObj->m_pData = (u32 *)pData;
            pObj->m_pHeap = &RoomHeap;
            return pObj;
        }
        pObj->m_pData = (u32 *)g_DataManager.loadWait((eObjId)pObj->m_Id, RoomHeap, true);
        pObj->m_pHeap = &RoomHeap;
        pObj->m_ModelFlag |= 0x2000000;
        if (pObj->m_pData) {
            return pObj;
        }
    } else {
        if (id == OBJ_ID_EF) {
            pObj->m_pHeap = &EspHeap;
            return pObj;
        }
        if (!isIdGiven(id2)) {
            return pObj;
        }
        pData = g_EmdManager.getDataAddress(id2);
        if (pData) {
            pObj->m_pData = (u32 *)pData;
            pObj->m_pHeap = &RoomHeap;
            return pObj;
        }
    }
    pObj->m_pData = (u32 *)g_DataManager.loadWait(id2, RoomHeap, true);
    pObj->m_pHeap = &RoomHeap;
    pObj->m_ModelFlag |= 0x2000000;
    if (!pObj->m_pData) {
        delObj(pObj);
        return NULL;
    }
    return pObj;
}

cObj *newObjData(eObjId id, eObjId id2) {
    cObj *pObj;

    switch (id) {
        case OBJ_ID_SCROLL: pObj = newScr<objScroll>(); break;
        case OBJ_ID_PL00: pObj = newObj<pl00>(); break;
        case OBJ_ID_PL01: pObj = newObj<pl01>(); break;
        case OBJ_ID_PL03: pObj = newObj<pl03>(); break;
        case OBJ_ID_EM00: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM01: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM02: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM03: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM04: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM05: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM06: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM07: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM08: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM09: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM0A: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM0B: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM0C: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM0D: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM0E: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM0F: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM10: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM11: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM13: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM14: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM15: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM16: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM17: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM18: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM1A: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM1B: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM1C: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM1D: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM1E: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM1F: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM20: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM23: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM24: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM25: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM3A: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM3B: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM40: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM41: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM42: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM43: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM44: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM46: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM47: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM4F: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM52: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM56: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM58: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM5A: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM60: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM64: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM65: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM6A: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM70: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM75: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM76: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM78: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM79: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM7A: pObj = newEm<cEm7a>(); break;
        case OBJ_ID_EM12: pObj = newEm<cEm12>(); break;
        case OBJ_ID_EM53: pObj = newEm<cEm53>(); break;
        case OBJ_ID_EM57: pObj = newEm<cEm57>(); break;
        case OBJ_ID_EM59: pObj = newEm<cEm57>(); break;
        case OBJ_ID_EM7E: pObj = newEm<cEm00>(); break;
        case OBJ_ID_EM7F: pObj = newEm<cEm7f>(); break;
        case OBJ_ID_EM30: pObj = newEm<cEm30>(); break;
        case OBJ_ID_EM31: pObj = newEm<cEm32>(); break;
        case OBJ_ID_EM32: pObj = newEm<cEm32>(); break;
        case OBJ_ID_EM63: pObj = newEm<cEm63>(); break;
        case OBJ_ID_EM66: pObj = newEm<cEm66>(); break;
        case OBJ_ID_EM6B: pObj = newEm<cEm6b>(); break;
        case OBJ_ID_EM6C: pObj = newEm<cEm6c>(); break;
        case OBJ_ID_EM3F: pObj = newEm<cEm3f>(); break;
        case OBJ_ID_EMA2: pObj = newEm<cEma2>(); break;
        case OBJ_ID_EMA3: pObj = newEm<cEma2>(); break;
        case OBJ_ID_EMA4: pObj = newEm<cEma2>(); break;
        case OBJ_ID_EMA5: pObj = newEm<cEma5>(); break;
        case OBJ_ID_EMA6: pObj = newEm<cEma6>(); break;
        case OBJ_ID_EMA7: pObj = newEm<cEma2>(); break;
        case OBJ_ID_EMA8: pObj = newEm<cEma2>(); break;
        case OBJ_ID_EMA9: pObj = newEm<cEma2>(); break;
        case OBJ_ID_EMAD: pObj = newEm<cEmad>(); break;
        case OBJ_ID_EF: pObj = newObj<cObjTestSet>(); break;
        case OBJ_ID_OM00: pObj = newObj<cOm00>(); break;
        case OBJ_ID_OM01: pObj = newObj<cOm01>(); break;
        case OBJ_ID_OM02: pObj = newObj<cOm02>(); break;
        case OBJ_ID_OM03: pObj = newObj<cOm03>(); break;
        case OBJ_ID_OM04: pObj = newObj<cOm04>(); break;
        case OBJ_ID_OM05: pObj = newObj<cOm05>(); break;
        case OBJ_ID_OM06: pObj = newObj<cOm06>(); break;
        case OBJ_ID_OM07: pObj = newObj<cOm07>(); break;
        case OBJ_ID_OM08: pObj = newObj<cOm08>(); break;
        case OBJ_ID_OM09: pObj = newObj<cOm09>(); break;
        case OBJ_ID_OM0A: pObj = newObj<cOm0a>(); break;
        case OBJ_ID_OM0B: pObj = newObj<cOm0b>(); break;
        case OBJ_ID_OM0C: pObj = newObj<cOm0c>(); break;
        case OBJ_ID_OM0D: pObj = newObj<cOm0d>(); break;
        case OBJ_ID_OM0E: pObj = newObj<cOm0e>(); break;
        case OBJ_ID_OM0F: pObj = newObj<cOm0f>(); break;
        case OBJ_ID_OM10: pObj = newObj<cOm10>(); break;
        case OBJ_ID_OM11: pObj = newObj<cOm11>(); break;
        case OBJ_ID_OM12: pObj = newObj<cOm12>(); break;
        case OBJ_ID_OM13: pObj = newObj<cOm13>(); break;
        case OBJ_ID_OM14: pObj = newObj<cOm14>(); break;
        case OBJ_ID_OM15: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM16: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM17: pObj = newObj<cOm17>(); break;
        case OBJ_ID_OM18: pObj = newObj<cOm18>(); break;
        case OBJ_ID_OM19: pObj = newObj<cOm19>(); break;
        case OBJ_ID_OM1A: pObj = newObj<cOm1a>(); break;
        case OBJ_ID_OM1B: pObj = newObj<cOm1b>(); break;
        case OBJ_ID_OM1C: pObj = newObj<cOm1c>(); break;
        case OBJ_ID_OM1D: pObj = newObj<cOm1d>(); break;
        case OBJ_ID_OM1E: pObj = newObj<cOm1e>(); break;
        case OBJ_ID_OM1F: pObj = newObj<cOm1f>(); break;
        case OBJ_ID_OM20: pObj = newObj<cOm20>(); break;
        case OBJ_ID_OM21: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM22: pObj = newObj<cOm22>(); break;
        case OBJ_ID_OM23: pObj = newObj<cOm23>(); break;
        case OBJ_ID_OM24: pObj = newObj<cOm24>(); break;
        case OBJ_ID_OM25: pObj = newObj<cOm25>(); break;
        case OBJ_ID_OM26: pObj = newObj<cOm26>(); break;
        case OBJ_ID_OM27: pObj = newObj<cOm27>(); break;
        case OBJ_ID_OM28: pObj = newObj<cOm28>(); break;
        case OBJ_ID_OM29: pObj = newObj<cOm29>(); break;
        case OBJ_ID_OM2A: pObj = newObj<cOm2a>(); break;
        case OBJ_ID_OM2B: pObj = newObj<cOm2b>(); break;
        case OBJ_ID_OM2C: pObj = newObj<cOm2c>(); break;
        case OBJ_ID_OM2D: pObj = newObj<cOm2d>(); break;
        case OBJ_ID_OM2E: pObj = newObj<cOm2e>(); break;
        case OBJ_ID_OM2F: pObj = newObj<cOm2f>(); break;
        case OBJ_ID_OM30: pObj = newObj<cOm30>(); break;
        case OBJ_ID_OM31: pObj = newObj<cOm31>(); break;
        case OBJ_ID_OM32: pObj = newObj<cOm32>(); break;
        case OBJ_ID_OM33: pObj = newObj<cOm33>(); break;
        case OBJ_ID_OM34: pObj = newObj<cOm34>(); break;
        case OBJ_ID_OM35: pObj = newObj<cOm35>(); break;
        case OBJ_ID_OM36: pObj = newObj<cOm36>(); break;
        case OBJ_ID_OM37: pObj = newObj<cOm37>(); break;
        case OBJ_ID_OM38: pObj = newObj<cOm38>(); break;
        case OBJ_ID_OM39: pObj = newObj<cOm39>(); break;
        case OBJ_ID_OM3A: pObj = newObj<cOm3a>(); break;
        case OBJ_ID_OM3B: pObj = newObj<cOm3b>(); break;
        case OBJ_ID_OM3C: pObj = newObj<cOm3c>(); break;
        case OBJ_ID_OM3D: pObj = newObj<cOm3d>(); break;
        case OBJ_ID_OM3E: pObj = newObj<cOm3e>(); break;
        case OBJ_ID_OM3F: pObj = newObj<cOm3f>(); break;
        case OBJ_ID_OM40: pObj = newObj<cOm40>(); break;
        case OBJ_ID_OM41: pObj = newObj<cOm41>(); break;
        case OBJ_ID_OM42: pObj = newObj<cOm42>(); break;
        case OBJ_ID_OM43: pObj = newObj<cOm43>(); break;
        case OBJ_ID_OM44: pObj = newObj<cOm44>(); break;
        case OBJ_ID_OM45: pObj = newObj<cOm45>(); break;
        case OBJ_ID_OM46: pObj = newObj<cOm46>(); break;
        case OBJ_ID_OM47: pObj = newObj<cOm47>(); break;
        case OBJ_ID_OM48: pObj = newObj<cOm48>(); break;
        case OBJ_ID_OM49: pObj = newObj<cOm49>(); break;
        case OBJ_ID_OM4A: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM4B: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM4C: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM4D: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM4E: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM4F: pObj = newObj<cOm4f>(); break;
        case OBJ_ID_OM50: pObj = newObj<cOm50>(); break;
        case OBJ_ID_OM51: pObj = newObj<cOm51>(); break;
        case OBJ_ID_OM52: pObj = newObj<cOm52>(); break;
        case OBJ_ID_OM53: pObj = newObj<cOm53>(); break;
        case OBJ_ID_OM54: pObj = newObj<cOm54>(); break;
        case OBJ_ID_OM55: pObj = newObj<cOm55>(); break;
        case OBJ_ID_OM56: pObj = newObj<cOm56>(); break;
        case OBJ_ID_OM57: pObj = newObj<cOm57>(); break;
        case OBJ_ID_OM58: pObj = newObj<cOm58>(); break;
        case OBJ_ID_OM59: pObj = newObj<cOm59>(); break;
        case OBJ_ID_OM5A: pObj = newObj<cOm5a>(); break;
        case OBJ_ID_OM5B: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM5C: pObj = newObj<cOm5c>(); break;
        case OBJ_ID_OM5D: pObj = newObj<cOm5d>(); break;
        case OBJ_ID_OM5E: pObj = newObj<cOm5e>(); break;
        case OBJ_ID_OM5F: pObj = newObj<cOm5f>(); break;
        case OBJ_ID_OM60: pObj = newObj<cOm60>(); break;
        case OBJ_ID_OM61: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM62: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM63: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM64: pObj = newObj<cOm60>(); break;
        case OBJ_ID_OM65: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM66: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM67: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM68: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM69: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM6A: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM6B: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM6C: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM6D: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM6E: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM6F: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM70: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM71: pObj = newObj<cOm71>(); break;
        case OBJ_ID_OM72: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM73: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM74: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM75: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM76: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM77: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM78: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM79: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM7A: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM7B: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM7C: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM7D: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM7E: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM7F: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM80: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM81: pObj = newObj<cOm81>(); break;
        case OBJ_ID_OM82: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OM83: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM84: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM85: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM86: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM87: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM88: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM89: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM8A: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM8B: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM8C: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM8D: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM8E: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM8F: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM90:
            id2 = OBJ_ID_OM7B;
            pObj = newObj<cOmWeapon>();
            break;
        case OBJ_ID_OM91: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM92: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM93: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM94: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM95: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM96: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM97: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM98: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM99: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM9A: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM9B: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM9C: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM9D: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM9E: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OM9F: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OMA0: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OMA1: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OMA2: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OMA3: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OMA4: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OMA5: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OMA6: pObj = newObj<cOm52>(); break;
        case OBJ_ID_OMA7: pObj = newObj<cOm52>(); break;
        case OBJ_ID_OMA8: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OMA9: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OMAA: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OMAB: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OMAC: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OMAD: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OMAE: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OMAF: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OMB0: pObj = newObj<cOmb0>(); break;
        case OBJ_ID_OMB1: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OMB2: pObj = newObj<cOmb2>(); break;
        case OBJ_ID_OMB3: pObj = newObj<cOmb3>(); break;
        case OBJ_ID_OMB4: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OMB5: pObj = newObj<cOmb5>(); break;
        case OBJ_ID_OMB6: pObj = newObj<cOmb6>(); break;
        case OBJ_ID_OMB7: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OMB8: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OMB9: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OMBA: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OMBB: pObj = newObj<cOmbb>(); break;
        case OBJ_ID_OMBC: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMBD: pObj = newObj<cOmbd>(); break;
        case OBJ_ID_OMBE: pObj = newObj<cOmbe>(); break;
        case OBJ_ID_OMBF: pObj = newObj<cOmbf>(); break;
        case OBJ_ID_OMC0: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_3C1: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_GOLD_1000: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_GOLD_500: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_GOLD_200: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMC5: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMC6: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OMC7: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_ITEM_LIFE_3C8: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMC9: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMCA: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMCB: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMCC: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMCD: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMCE: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMCF: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_LIFE_3D0: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_3D1: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_GOLD_3D2: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMD3: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMD4: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMD5: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_GOLD_3D6: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_GOLD_1000_3D7: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_GOLD_2000: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_KEY: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_3DA: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_3DB: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_3DC: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMDD: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_3DE: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_3DF: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_3E0: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_3E1: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_3E2: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_ITEM_KEY_CARD: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OME4: pObj = newObj<cOmTrump>(); break;
        case OBJ_ID_OME5: pObj = newObj<cOmTrump>(); break;
        case OBJ_ID_OME6: pObj = newObj<cOmTrump>(); break;
        case OBJ_ID_OME7: pObj = newObj<cOmTrump>(); break;
        case OBJ_ID_OME8: pObj = newObj<cOmTrump>(); break;
        case OBJ_ID_OME9: pObj = newObj<cOme9>(); break;
        case OBJ_ID_OMEA: pObj = newObj<cOmea>(); break;
        case OBJ_ID_OMEB: pObj = newObj<cOmeb>(); break;
        case OBJ_ID_OMEC: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMED: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMEE: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMEF: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMF0: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMF1: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMF2: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMF3: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMF4: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMF5: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMF6: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMF7: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMF8: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMF9: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMFA: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMFB: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMFC: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMFD: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMFE: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OMFF: pObj = newObj<cOmItem>(); break;
        case OBJ_ID_OL00: pObj = newObj<cOl00>(); break;
        case OBJ_ID_OL01: pObj = newObj<cOl01>(); break;
        case OBJ_ID_OL02: pObj = newObj<cOl02>(); break;
        case OBJ_ID_OL03: pObj = newObj<cOl03>(); break;
        case OBJ_ID_OL04: pObj = newObj<cOl04>(); break;
        case OBJ_ID_OL05: pObj = newObj<cOl05>(); break;
        case OBJ_ID_OL06: pObj = newObj<cOl06>(); break;
        case OBJ_ID_OL07: pObj = newObj<cOl07>(); break;
        case OBJ_ID_OL08: pObj = newObj<cOl08>(); break;
        case OBJ_ID_OL09: pObj = newObj<cOl09>(); break;
        case OBJ_ID_OL0A: pObj = newObj<cOl0a>(); break;
        case OBJ_ID_OL0B: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL0C: pObj = newObj<cOl0c>(); break;
        case OBJ_ID_OL0D: pObj = newObj<cOl0d>(); break;
        case OBJ_ID_OL0E: pObj = newObj<cOl0e>(); break;
        case OBJ_ID_OL0F: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL10: pObj = newObj<cOl10>(); break;
        case OBJ_ID_OL11: pObj = newObj<cOl11>(); break;
        case OBJ_ID_OL12: pObj = newObj<cOl12>(); break;
        case OBJ_ID_OL13: pObj = newObj<cOl13>(); break;
        case OBJ_ID_OL14: pObj = newObj<cOl14>(); break;
        case OBJ_ID_OL15: pObj = newObj<cOl15>(); break;
        case OBJ_ID_OL16: pObj = newObj<cOl16>(); break;
        case OBJ_ID_OL17: pObj = newObj<cOl17>(); break;
        case OBJ_ID_OL18: pObj = newObj<cOl18>(); break;
        case OBJ_ID_OL19: pObj = newObj<cOl19>(); break;
        case OBJ_ID_OL1A: pObj = newObj<cOl1a>(); break;
        case OBJ_ID_OL1B: pObj = newObj<cOl1b>(); break;
        case OBJ_ID_OL1C: pObj = newObj<cOl1c>(); break;
        case OBJ_ID_OL1D: pObj = newObj<cOl1d>(); break;
        case OBJ_ID_OL1E: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL1F: pObj = newObj<cOl1f>(); break;
        case OBJ_ID_OL20: pObj = newObj<cOl20>(); break;
        case OBJ_ID_OL21: pObj = newObj<cOl21>(); break;
        case OBJ_ID_OL22: pObj = newObj<cOl22>(); break;
        case OBJ_ID_OL23: pObj = newObj<cOl23>(); break;
        case OBJ_ID_OL24: pObj = newObj<cOl24>(); break;
        case OBJ_ID_OL25: pObj = newObj<cOl25>(); break;
        case OBJ_ID_OL26: pObj = newObj<cOl26>(); break;
        case OBJ_ID_OL27: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL28: pObj = newObj<cOl28>(); break;
        case OBJ_ID_OL29: pObj = newObj<cOl29>(); break;
        case OBJ_ID_OL2A: pObj = newObj<cOmWeapon>(); break;
        case OBJ_ID_OL2B: pObj = newObj<cOl2b>(); break;
        case OBJ_ID_OL2C: pObj = newObj<cOl2c>(); break;
        case OBJ_ID_OL2D: pObj = newObj<cOl2d>(); break;
        case OBJ_ID_OL2E: pObj = newObj<cOl2e>(); break;
        case OBJ_ID_OL2F: pObj = newObj<cOl2f>(); break;
        case OBJ_ID_OL30: pObj = newObj<cOl30>(); break;
        case OBJ_ID_OL31: pObj = newObj<cOl31>(); break;
        case OBJ_ID_OL32: pObj = newObj<cOl32>(); break;
        case OBJ_ID_OL33: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL34: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL35: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL36: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL37: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL38: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL39: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL3A: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL3B: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL3C: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL3D: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL3E: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL3F: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL40: pObj = newObj<cOl40>(); break;
        case OBJ_ID_OL41: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL42: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL43: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL44: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL45: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL46: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL47: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL48: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL49: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL4A: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL4B: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL4C: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL4D: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL4E: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL4F: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL50: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL51: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL52: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL53: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL54: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL55: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL56: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL57: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL58: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL59: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL5A: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL5B: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL5C: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL5D: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL5E: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL5F: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL60: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL61: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL62: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL63: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL64: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL65: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL66: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL67: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL68: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL69: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL6A: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL6B: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL6C: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL6D: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL6E: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL6F: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL70: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL71: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL72: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL73: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL74: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL75: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL76: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL77: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL78: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL79: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL7A: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL7B: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL7C: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL7D: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL7E: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL7F: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL80: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL81: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL82: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL83: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL84: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL85: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL86: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL87: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL88: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL89: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL8A: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL8B: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL8C: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL8D: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL8E: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL8F: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL90: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL91: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL92: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL93: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL94: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL95: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL96: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL97: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL98: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL99: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL9A: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL9B: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL9C: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL9D: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL9E: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OL9F: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLA0: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLA1: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLA2: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLA3: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLA4: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLA5: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLA6: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLA7: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLA8: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLA9: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLAA: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLAB: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLAC: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLAD: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLAE: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLAF: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLB0: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLB1: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLB2: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLB3: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLB4: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLB5: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLB6: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLB7: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLB8: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLB9: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLBA: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLBB: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLBC: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLBD: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLBE: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLBF: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLC0: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLC1: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLC2: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLC3: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLC4: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLC5: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLC6: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLC7: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLC8: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLC9: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLCA: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLCB: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLCC: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLCD: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLCE: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLCF: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLD0: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLD1: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLD2: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLD3: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLD4: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLD5: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLD6: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLD7: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLD8: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLD9: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLDA: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLDB: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLDC: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLDD: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLDE: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLDF: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLE0: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLE1: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLE2: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLE3: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLE4: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLE5: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLE6: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLE7: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLE8: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLE9: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLEA: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLEB: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLEC: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLED: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLEE: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLEF: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLF0: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLF1: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLF2: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLF3: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLF4: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLF5: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLF6: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLF7: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLF8: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLF9: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLFA: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLFB: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLFC: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLFD: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLFE: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_OLFF: pObj = newObj<cOmBase>(); break;
        case OBJ_ID_EL: pObj = newObj<cObjSimple>(); break;
        case OBJ_ID_DUMMY: pObj = newObj<objDummy>(); break;
        case OBJ_ID_COCK: pObj = newObj<objCock>(); break;
        case OBJ_ID_DB: pObj = newObj<dbObj>(); break;
        case OBJ_ID_TEST_SET: pObj = newObj<cObjTestSet>(); break;
        case OBJ_ID_NONE: pObj = NULL; break;
        default: pObj = NULL; break;
    }
    if (!pObj) {
        return NULL;
    }
    pObj->m_NewNo = ObjNo;
    ObjNo++;
    pObj->setId(id);
    pObj->m_NewId = id;
    pObj = setObjData(pObj, id, id2);
    return pObj;
}

void ReleaseObj(cObj *pObj) {
    if (pObj && !(pObj->m_ModelFlag & cObj::MODEL_RELEASED)) {
        Snd.SeReleaseObj(pObj);
        pObj->Release();
        pObj->m_ModelFlag |= cObj::MODEL_RELEASED;
        pObj->m_ModelFlag |= 0x2;
    }
}

void delObj(cObj *pObj) {
    delete pObj;
}

void cObjPtrArrayWrapper::init(u32 num) {
    m_pList = new (_MemoryAlloc(sizeof(LIST), 16, *MemDefalutHeapPtr)) LIST;
    m_pList->reserve(num);
}

void cObjPtrArrayWrapper::release() {
    if (m_pList) {
        delete m_pList;
    }
    m_pList = NULL;
}

cObj **cObjPtrArrayWrapper::insert(cObj **ppPos, cObj *pObj) {
    if (size() >= capacity()) {
        return NULL;
    }
    return m_pList->insert(ppPos, pObj);
}

cObj **cObjPtrArrayWrapper::push_back(cObj *pObj) {
    if (size() >= capacity()) {
        return NULL;
    }
    m_pList->push_back(pObj);
    return m_pList->end() - 1;
}

cObj *CreateEventObj(eObjId id, eObjId id2) {
    return entryObj(id, makeEventObj(id, id2));
}

cObj *makeEventObj(eObjId id, eObjId id2) {
    if (!isObjRoom(id)) {
        return NULL;
    }
    return newEventObjData(id, id2);
}

cObj *newEventObjData(eObjId id, eObjId id2) {
    cObj *pObj;

    switch (id) {
        case OBJ_ID_SCROLL:
        case OBJ_ID_COCK:
        case OBJ_ID_TEST_SET:
        case OBJ_ID_DB:
        case OBJ_ID_NONE: pObj = NULL; break;
        case OBJ_ID_DUMMY: pObj = NULL; break;
        case OBJ_ID_PL01: pObj = newObj<pl01>(); break;
        case OBJ_ID_EM12: pObj = newEm<cEm12>(); break;
        case OBJ_ID_EM53: pObj = newEm<cEm53>(); break;
        case OBJ_ID_EM57:
        case OBJ_ID_EL28: pObj = newEm<cEm57>(); break;
        case OBJ_ID_OM6E: pObj = newEm<cOmWeapon>(); break;
        case OBJ_ID_OM74: pObj = newEm<cOmWeapon>(); break;
        default: pObj = newEm<cObjSimple>(); break;
    }
    if (!pObj) {
        return NULL;
    }
    pObj->m_NewNo = ObjNo;
    ObjNo++;
    pObj->setId(id);
    pObj->m_NewId = id;
    if (FileNoFromObjId(id) != -1) {
        void *pData = g_EmdManager.getDataAddress(id);
        if (pData) {
            pObj->m_pData = (u32 *)pData;
            pObj->m_pHeap = &RoomHeap;
        } else {
            pObj->m_pData = (u32 *)g_DataManager.loadWait((eObjId)pObj->m_Id, RoomHeap, true);
            pObj->m_pHeap = &RoomHeap;
            pObj->m_ModelFlag |= 0x2000000;
            if (!pObj->m_pData) {
                delObj(pObj);
                pObj = NULL;
            }
        }
    } else if (isIdGiven(id2)) {
        void *pData = g_EmdManager.getDataAddress(id2);
        if (pData) {
            pObj->m_pData = (u32 *)pData;
            pObj->m_pHeap = &RoomHeap;
        } else {
            pObj->m_pData = (u32 *)g_DataManager.loadWait(id2, RoomHeap, true);
            pObj->m_pHeap = &RoomHeap;
            pObj->m_ModelFlag |= 0x2000000;
            if (!pObj->m_pData) {
                delObj(pObj);
                pObj = NULL;
            }
        }
    }
    if (pObj) {
        for (int i = 0; i < pObj->getMeshNum(); i++) {
            pObj->getMeshPtr(i++)->m_Flag |= 0x2000;
        }
        pObj->m_ModelFlag |= 0x10000;
    }
    return pObj;
}

INCLUDE_DATA
