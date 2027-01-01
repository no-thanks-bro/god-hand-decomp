/* Shapes that are tested against each other, layer by layer. */
#ifndef CCOLLISIONUNIT_H
#define CCOLLISIONUNIT_H

#include <math.h>
#include <string.h>

#include "types.h"
#include "cManager.h"
#include "memory.h"
#include "mtx.h"
#include "objId.h"
#include "vec.h"

/* a giver and a taker for each DMG_KIND */
enum eCollisionLayer {
    COLLISION_LAYER_NONE,
    COLLISION_LAYER_GIVE_PLAYER,
    COLLISION_LAYER_TAKE_PLAYER,
    COLLISION_LAYER_GIVE_ENEMY,
    COLLISION_LAYER_TAKE_ENEMY,
    COLLISION_LAYER_GIVE_OBJECT,
    COLLISION_LAYER_TAKE_OBJECT,
    COLLISION_LAYER_GIVE_ALL,
    COLLISION_LAYER_TAKE_ALL,
    COLLISION_LAYER_NUM
};

class cCollisionShape {
public:
    enum eType {
        TYPE_SPHERE,
        TYPE_CAPSULE,
        TYPE_CYLINDER,
        TYPE_BOX,
        TYPE_RECTBOX,
        TYPE_LINE,
        TYPE_POINT
    };
    enum eFlag {
        FLAG_OFFSET = 1, /* m_OffsetPos or m_OffsetRot is not zero */
        FLAG_PARENT = 2  /* m_pParentMtx is not ZeroMat */
    };

    cCollisionShape(const cMatrix &mtx, const cVec &pos, const cVec &rot);
    virtual ~cCollisionShape() {}
    virtual f32 getRadius() { return 0.0f; }
    virtual void setRadius(f32 radius) {}
    virtual f32 getHeight() { return 0.0f; }
    virtual void setHeight(f32 height) {}
    virtual cVec getSize() { return ZeroVec; }
    virtual void setSize(const cVec &size) {}
    virtual const cVec &getCenter() { return getWorldPos(); }
    virtual void updateCenter() {}
    virtual void updateBoundRadius() = 0;

    const cVec &getWorldPos() { return *m_pWorldPos; }
    const cMatrix &getWorldMtx() { return *m_pWorldMtx; }
    f32 getBoundRadius() { return m_BoundRadius; }
    /* stands in the buffer of its unit */
    void *operator new(size_t, void *p) { return p; }
    void operator delete(void *, u32) {}

    void update();
    void setOffsetPos(const cVec &pos);
    void setOffsetRot(const cVec &rot);
    void updateOffset();

    int m_Type;                  /* 0x000 eType */
    u8 m_Flag;                   /* 0x004 eFlag */
    const cMatrix *m_pParentMtx; /* 0x008 */
    cMatrix m_OffsetMtx;         /* 0x010 */
    cVec m_OffsetPos;            /* 0x050 */
    cVec m_OffsetRot;            /* 0x060 */
    const cMatrix *m_pWorldMtx;  /* 0x070 one of the other three */
    cMatrix m_WorldMtx;          /* 0x080 parent and offset */
    const cVec *m_pWorldPos;     /* 0x0C0 last row of m_pWorldMtx */
    cVec field_0xd0;             /* 0x0D0 */
    u8 field_0xe0[0x4];          /* 0x0E0 */
    f32 m_BoundRadius;           /* 0x0E4 */
    cVec field_0xf0;             /* 0x0F0 */
    /* 0x100: virtual table */
    /* size 0x110 */
};

class cCollisionShapeSphere : public cCollisionShape {
public:
    cCollisionShapeSphere(const cMatrix &mtx, const cVec &pos, const cVec &rot) : cCollisionShape(mtx, pos, rot) { m_Type = TYPE_SPHERE; }
    virtual f32 getRadius() { return m_Radius; }
    virtual void setRadius(f32 radius) {
        m_Radius = radius;
        updateBoundRadius();
    }
    virtual void updateBoundRadius() { m_BoundRadius = m_Radius; }

    f32 m_Radius; /* 0x110 */
    /* size 0x120 */
};

/* the radius is at most half of the height */
class cCollisionShapeCapsule : public cCollisionShape {
public:
    cCollisionShapeCapsule(const cMatrix &mtx, const cVec &pos, const cVec &rot) : cCollisionShape(mtx, pos, rot) { m_Type = TYPE_CAPSULE; }
    virtual f32 getRadius() { return m_Radius; }
    virtual void setRadius(f32 radius) {
        m_Radius = radius;
        if (m_Height < radius + radius) {
            m_Radius = m_Height * 0.5f;
        }
        updateBoundRadius();
    }
    virtual f32 getHeight() { return m_Height; }
    virtual void setHeight(f32 height) {
        m_Height = height;
        if (height < m_Radius + m_Radius) {
            m_Radius = height * 0.5f;
        }
        updateBoundRadius();
    }
    virtual void updateBoundRadius() { m_BoundRadius = getHeight(); }

    f32 m_Height; /* 0x110 */
    f32 m_Radius; /* 0x114 */
    /* size 0x120 */
};

class cCollisionShapeCylinder : public cCollisionShape {
public:
    cCollisionShapeCylinder(const cMatrix &mtx, const cVec &pos, const cVec &rot) : cCollisionShape(mtx, pos, rot) { m_Type = TYPE_CYLINDER; }
    virtual f32 getRadius() { return m_Radius; }
    virtual void setRadius(f32 radius) {
        m_Radius = radius;
        updateBoundRadius();
    }
    virtual f32 getHeight() { return m_Height; }
    virtual void setHeight(f32 height) {
        m_Height = height;
        updateBoundRadius();
    }
    virtual void updateBoundRadius() { m_BoundRadius = getHeight() + getRadius(); }

    f32 m_Height; /* 0x110 */
    f32 m_Radius; /* 0x114 */
    /* size 0x120 */
};

class cCollisionShapeLine : public cCollisionShape {
public:
    cCollisionShapeLine(const cMatrix &mtx, const cVec &pos, const cVec &rot) : cCollisionShape(mtx, pos, rot) { m_Type = TYPE_LINE; }
    virtual void updateBoundRadius() { m_BoundRadius = sqrtf(m_Line.magnitudeSq()); }

    cVec m_Line; /* 0x110 */
    /* size 0x120 */
};

class cCollisionShapePoint : public cCollisionShape {
public:
    cCollisionShapePoint(const cMatrix &mtx, const cVec &pos, const cVec &rot) : cCollisionShape(mtx, pos, rot) { m_Type = TYPE_POINT; }
    virtual void updateBoundRadius() { m_BoundRadius = 0.0f; }
    /* size 0x110 */
};

class cCollisionShapeBox : public cCollisionShape {
public:
    enum {
        CORNER_NUM = 8
    };

    cCollisionShapeBox(const cMatrix &mtx, const cVec &pos, const cVec &rot) : cCollisionShape(mtx, pos, rot) { m_Type = TYPE_BOX; }
    virtual void updateBoundRadius() {
        f32 max = 0.0f;
        for (u32 i = 0; i < CORNER_NUM; i++) {
            f32 length = sqrtf(m_Corner[i].magnitudeSq());
            if (max < length) {
                max = length;
            }
        }
        m_BoundRadius = max;
    }

    cVec m_Corner[CORNER_NUM]; /* 0x110 */
    /* size 0x190 */
};

/* a box with right angles; it stands on the origin of its matrix */
class cCollisionShapeRectbox : public cCollisionShape {
public:
    cCollisionShapeRectbox(const cMatrix &mtx, const cVec &pos, const cVec &rot) : cCollisionShape(mtx, pos, rot) { m_Type = TYPE_RECTBOX; }
    virtual cVec getSize() { return m_Size; }
    virtual void setSize(const cVec &size) {
        m_Size = size;
        updateBoundRadius();
    }
    virtual f32 getHeight() { return m_Size.y; }
    virtual void setHeight(f32 height) {
        m_Size.y = height;
        updateBoundRadius();
    }
    virtual void updateBoundRadius() {
        cVec half = getSize();
        half.x *= 0.5f;
        half.y *= 0.5f;
        half.z *= 0.5f;
        m_BoundRadius = sqrtf(half.magnitudeSq());
    }
    virtual const cVec &getCenter() { return m_Center; }
    virtual void updateCenter() {
        cVec center(0.0f, getSize().y * 0.5f, 0.0f);
        m_Center = *m_pWorldMtx * center;
    }

    cVec m_Size;   /* 0x110 */
    cVec m_Center; /* 0x120 */
    /* size 0x130 */
};

/* GUESS: the name; pointers that the owner of a unit keeps in it, found by a key */
class cCollisionUserData {
public:
    enum {
        KEY_DAMAGE = 1, /* the cDamageUnit */
        NUM = 4
    };

    struct Entry {
        Entry() { clear(); }
        ~Entry() {}
        void clear() {
            m_Key = 0;
            m_pData = 0;
        }

        int m_Key;     /* 0x0 0: free */
        void *m_pData; /* 0x4 */
    };

    cCollisionUserData() { clear(); }

    void clear();
    int set(int key, void *p); /* 0: no place is free */
    void *get(int key);
    /* 0: there is none */
    Entry *find(int key);
    Entry *findFree();

    Entry m_Entry[NUM]; /* 0x00 */
    /* size 0x20 */
};

class cCollisionUnit;

/* GUESS: the name; the units that touch one, a nearer one takes the place of a farther one when it is full */
class cCollisionHitList {
public:
    enum {
        HIT_MAX = 20
    };

    bool hasRoom() {
        if (m_Num >= HIT_MAX) {
            return false;
        }
        return true;
    }
    void add(cCollisionUnit *pUnit, f32 distSq) {
        if (hasRoom() == true) {
            m_pUnit[m_Num] = pUnit;
            m_DistSq[m_Num] = distSq;
            m_Num++;
        } else {
            for (u32 i = 0; i < HIT_MAX; i++) {
                if (distSq < m_DistSq[i]) {
                    m_pUnit[i] = pUnit;
                    m_DistSq[i] = distSq;
                    break;
                }
            }
        }
    }

    /* GUESS: the names of the next three */
    int getNum() const { return m_Num; }
    cCollisionUnit *get(u32 no) const {
        if (no >= m_Num) {
            return 0;
        }
        return m_pUnit[no];
    }
    void sort() { /* the nearest first */
        if (getNum() < 2) {
            return;
        }
        for (u32 i = 0; i < m_Num - 1; i++) {
            for (u32 j = i; j < m_Num; j++) {
                if (m_DistSq[i] > m_DistSq[j]) {
                    cCollisionUnit *pUnit = m_pUnit[i];
                    f32 distSq = m_DistSq[i];
                    m_pUnit[i] = m_pUnit[j];
                    m_DistSq[i] = m_DistSq[j];
                    m_pUnit[j] = pUnit;
                    m_DistSq[j] = distSq;
                }
            }
        }
    }

    cCollisionUnit *m_pUnit[HIT_MAX]; /* 0x00 */
    f32 m_DistSq[HIT_MAX];            /* 0x50 */
    u32 m_Num;                        /* 0xA0 */
    /* size 0xA4 */
};

class cCollisionUnit : public cUnit {
public:
    enum eReportFlag {
        REPORT_OFF = 1 /* the others do not get it into their lists */
    };

    cCollisionUnit();

    bool isReportOff() { return (m_ReportFlag & REPORT_OFF) != 0; }
    void setLayer(eCollisionLayer layer);
    void update();

    u8 m_IsGiver;                    /* 0x00C cCollisionManager::isGiver() of the layer */
    u8 m_ReportFlag;                 /* 0x00D eReportFlag */
    eCollisionLayer m_Layer;         /* 0x010 */
    cCollisionUserData m_UserData;   /* 0x014 */
    cCollisionShape *m_pShape;       /* 0x034 stands in m_ShapeBuf */
    cCollisionHitList m_Hit;         /* 0x038 */
    u8 field_0xdc[0x4];              /* 0x0DC */
    u8 m_ShapeBuf[0x18C];            /* 0x0E0 */
    /* size 0x26C */
};

/* do two shapes touch? GUESS: all names but that of checkRectboxPoint */
class cCollisionUtils {
public:
    static bool checkSphereSphere(const cVec &posA, f32 radiusA, const cVec &posB, f32 radiusB);
    static bool checkSphereCapsule(const cVec &pos, f32 radiusA, const cMatrix &mtx, f32 radiusB, f32 height);
    static bool checkSphereCylinder(const cVec &pos, f32 radiusA, const cMatrix &mtx, f32 radiusB, f32 height);
    static bool checkSphereBox(const cVec &pos, f32 radius, const cMatrix &mtx, const cVec *pCorner);
    static bool checkSphereRectbox(const cVec &pos, f32 radius, const cMatrix &mtx, const cVec &size);
    static bool checkSphereLine(const cVec &pos, f32 radius, const cMatrix &mtx, const cVec &line);
    static bool checkCapsuleCapsule(const cMatrix &mtxA, f32 radiusA, f32 heightA, const cMatrix &mtxB, f32 radiusB, f32 heightB);
    static bool checkCapsuleCylinder(const cMatrix &mtxA, f32 radiusA, f32 heightA, const cMatrix &mtxB, f32 radiusB, f32 heightB);
    static bool checkCapsuleBox(const cMatrix &mtxA, f32 radius, f32 height, const cMatrix &mtxB, const cVec *pCorner);
    static bool checkCapsuleRectbox(const cMatrix &mtxA, f32 radius, f32 height, const cMatrix &mtxB, const cVec &size);
    static bool checkCapsuleLine(const cMatrix &mtxA, f32 radius, f32 height, const cMatrix &mtxB, const cVec &line);
    static bool checkCapsulePoint(const cMatrix &mtx, f32 radius, f32 height, const cVec &pos);
    static bool checkCylinderCylinder(const cMatrix &mtxA, f32 radiusA, f32 heightA, const cMatrix &mtxB, f32 radiusB, f32 heightB);
    static bool checkCylinderBox(const cMatrix &mtxA, f32 radius, f32 height, const cMatrix &mtxB, const cVec *pCorner);
    static bool checkCylinderRectbox(const cMatrix &mtxA, f32 radius, f32 height, const cMatrix &mtxB, const cVec &size);
    static bool checkCylinderLine(const cMatrix &mtxA, f32 radius, f32 height, const cMatrix &mtxB, const cVec &line);
    static bool checkCylinderPoint(const cMatrix &mtx, f32 radius, f32 height, const cVec &pos);
    static bool checkBoxBox(const cMatrix &mtxA, const cVec *pCornerA, const cMatrix &mtxB, const cVec *pCornerB);
    static bool checkBoxRectbox(const cMatrix &mtxA, const cVec *pCorner, const cMatrix &mtxB, const cVec &size);
    static bool checkBoxLine(const cMatrix &mtxA, const cVec *pCorner, const cMatrix &mtxB, const cVec &line);
    static bool checkBoxPoint(const cMatrix &mtx, const cVec *pCorner, const cVec &pos);
    static bool checkRectboxRectbox(const cMatrix &mtxA, const cVec &sizeA, const cMatrix &mtxB, const cVec &sizeB);
    static bool checkRectboxLine(const cMatrix &mtxA, const cVec &size, const cMatrix &mtxB, const cVec &line);
    static bool checkRectboxPoint(const cMatrix &mtx, const cVec &size, const cVec &pos);
};

class cCollisionManager : public cManager<cCollisionUnit> {
public:
    enum {
        UNIT_NUM = 400
    };

    cCollisionManager();
    virtual ~cCollisionManager();
    virtual void *allocWork(u32 size) { return _MemoryAlloc(size, 16, *MemDefalutHeapPtr); }
    virtual void freeWork(void *p) {
        if (p) {
            cHeap::owner(p)->free(p);
        }
    }
    virtual void clearWork(void *p, u32 size) { memset(p, 0, size); }
    virtual void vfunc_05(cCollisionUnit *pUnit, ...);
    virtual int construct(cCollisionUnit *pUnit, u32 id);

    int isGiver(eCollisionLayer layer);
    void setup();
    void setLayerHit(int on, int layerA, int layerB);
    cCollisionUnit *checkNearCollision(eCollisionLayer layer, const cVec &pos, f32 dist);
    void checkAll();
    void move();
    cCollisionUnit *createSphere(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, f32 radius);
    cCollisionUnit *createCapsule(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, const cVec &rot, f32 height, f32 radius);
    cCollisionUnit *createCylinder(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, const cVec &rot, f32 height, f32 radius);
    cCollisionUnit *createBox(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, const cVec &rot, const cVec *pCorner);
    cCollisionUnit *createRectbox(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, const cVec &rot, const cVec &size);
    cCollisionUnit *createLine(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, const cVec &rot, const cVec &line);
    cCollisionUnit *createPoint(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos);

    u32 m_HitMask[COLLISION_LAYER_NUM]; /* 0x1C one bit for each layer that can be hit */
    /* size 0x40 */
};

extern cCollisionManager g_CollisionManager;

#endif
