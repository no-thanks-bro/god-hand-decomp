/* Shapes that are tested against each other, layer by layer. */
#ifndef CCOLLISIONUNIT_H
#define CCOLLISIONUNIT_H

#include <math.h>
#include <string.h>

#include "types.h"
#include "cManager.h"
#include "memory.h"
#include "vec.h"

f32 capVu0LengthSq(const f32 *v);
extern "C" void sceVu0ApplyMatrix(f32 *dst, const f32 (*mtx)[4], const f32 *src);

/* a giver and a taker for each DMG_KIND */
enum eCollisionLayer {
    COLLISION_LAYER_NONE,
    COLLISION_LAYER_GIVE_0,
    COLLISION_LAYER_TAKE_0,
    COLLISION_LAYER_GIVE_1,
    COLLISION_LAYER_TAKE_1,
    COLLISION_LAYER_GIVE_2,
    COLLISION_LAYER_TAKE_2,
    COLLISION_LAYER_GIVE_3,
    COLLISION_LAYER_TAKE_3,
    COLLISION_LAYER_NUM
};

extern const cVec ZeroVec;

class cCollisionShape {
public:
    enum eType {
        TYPE_SPHERE = 0,
        TYPE_CYLINDER = 2,
        TYPE_RECTBOX = 4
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
    void operator delete(void *, unsigned int) {}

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
    virtual ~cCollisionShapeSphere() {}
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
    /* GUESS: made nowhere; its m_Type is not known */
    cCollisionShapeCapsule(const cMatrix &mtx, const cVec &pos, const cVec &rot) : cCollisionShape(mtx, pos, rot) {}
    virtual ~cCollisionShapeCapsule() {}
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
    virtual ~cCollisionShapeCylinder() {}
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
    /* GUESS: made nowhere; its m_Type is not known */
    cCollisionShapeLine(const cMatrix &mtx, const cVec &pos, const cVec &rot) : cCollisionShape(mtx, pos, rot) {}
    virtual ~cCollisionShapeLine() {}
    virtual void updateBoundRadius() { m_BoundRadius = sqrtf(capVu0LengthSq(m_Line)); }

    cVec m_Line; /* 0x110 */
    /* size 0x120 */
};

class cCollisionShapePoint : public cCollisionShape {
public:
    /* GUESS: made nowhere; its m_Type is not known */
    cCollisionShapePoint(const cMatrix &mtx, const cVec &pos, const cVec &rot) : cCollisionShape(mtx, pos, rot) {}
    virtual ~cCollisionShapePoint() {}
    virtual void updateBoundRadius() { m_BoundRadius = 0.0f; }
    /* size 0x110 */
};

class cCollisionShapeBox : public cCollisionShape {
public:
    enum {
        CORNER_NUM = 8
    };

    /* GUESS: made nowhere; its m_Type is not known */
    cCollisionShapeBox(const cMatrix &mtx, const cVec &pos, const cVec &rot) : cCollisionShape(mtx, pos, rot) {}
    virtual ~cCollisionShapeBox() {}
    virtual void updateBoundRadius() {
        f32 max = 0.0f;
        for (u32 i = 0; i < CORNER_NUM; i++) {
            f32 length = sqrtf(capVu0LengthSq(m_Corner[i]));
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
    virtual ~cCollisionShapeRectbox() {}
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
        m_BoundRadius = sqrtf(capVu0LengthSq(half));
    }
    virtual const cVec &getCenter() { return m_Center; }
    virtual void updateCenter() {
        cVec center(0.0f, getSize().y * 0.5f, 0.0f);
        cVec world = center;
        sceVu0ApplyMatrix(world, *m_pWorldMtx, world);
        m_Center = world;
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
        Entry() {
            m_Key = 0;
            m_pData = 0;
        }
        ~Entry() {}

        int m_Key;     /* 0x0 0: free */
        void *m_pData; /* 0x4 */
    };

    void clear();
    int set(int key, void *p); /* 0: no place is free */
    void *get(int key);

    Entry m_Entry[NUM]; /* 0x00 */
    /* size 0x20 */
};

class cCollisionUnit : public cUnit {
public:
    enum {
        HIT_MAX = 20
    };

    cCollisionUnit();
    virtual ~cCollisionUnit() {}

    void setLayer(eCollisionLayer layer);
    void update();

    u8 m_IsGiver;                    /* 0x00C cCollisionManager::isGiver() of the layer */
    u8 field_0xd;                    /* 0x00D */
    eCollisionLayer m_Layer;         /* 0x010 */
    cCollisionUserData m_UserData;   /* 0x014 */
    cCollisionShape *m_pShape;       /* 0x034 stands in m_ShapeBuf */
    cCollisionUnit *m_pHit[HIT_MAX]; /* 0x038 the units it touches */
    f32 m_HitDist[HIT_MAX];          /* 0x088 */
    int m_HitNum;                    /* 0x0D8 */
    u8 field_0xdc[0x4];              /* 0x0DC */
    u8 m_ShapeBuf[0x18C];            /* 0x0E0 */
    /* size 0x26C */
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
    cCollisionUnit *createCylinder(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, const cVec &rot, f32 height, f32 radius);
    cCollisionUnit *createRectbox(eCollisionLayer layer, const cMatrix &mtx, const cVec &pos, const cVec &rot, const cVec &size);

    u32 m_HitMask[COLLISION_LAYER_NUM]; /* 0x1C one bit for each layer that can be hit */
    /* size 0x40 */
};

extern cCollisionManager g_CollisionManager;

#endif
