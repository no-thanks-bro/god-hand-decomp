#ifndef CMODEL_H
#define CMODEL_H

#include "types.h"
#include "cBoundingBox.h"
#include "cHeap.h"
#include "cParts.h"
#include "vec.h"

struct SCR_HEADER;

/* GUESS: the name; the game only shows its code */
inline u8 isInRange(int no, const int &num) { return no >= 0 && no < num; }

/* one mesh of a model.
   GUESS: the names of this type and of its members */
struct MESH {
    enum {
        NO_DISP = 0x1,    /* in m_Flag: is not drawn */
        NO_TRANS = 0x2000 /* in m_Flag: cModel::Trans leaves it out */
    };

    u8 field_0x000[0x380]; /* 0x000 */
    u32 m_Flag;            /* 0x380 */
    u8 field_0x384[0x1C];  /* 0x384 */
    cVec m_Color;          /* 0x3A0: red, green, blue, alpha */
    u8 field_0x3b0[0x54];  /* 0x3B0 */
    MESH *m_pNext;         /* 0x404 */
    u8 field_0x408[0x4];   /* 0x408 */
    u8 m_Layer;            /* 0x40C */
};

class cModel : public cParts {
public:
    cModel();
    virtual ~cModel();
    int setupModel(const SCR_HEADER *data, u32, bool, bool);
    int setTextureExchange(const u32 *, const void *, int);
    void calcParts();
    void calcWorldParts();
    void calcNullPart();
    int setMeshDisplay(const char *name, bool disp);
    void setLayerDisplay(int layer, bool disp);
    virtual void Trans();
    virtual void Trans_screen();
    virtual void Tag_set_scr(int, bool);
    virtual void Tag_set_rate(int, bool);
    virtual bool isClip() const;
    int getMeshNum() const;
    MESH *getMeshPtr(int no);
    MESH *getMeshPtr(const char *name);
    cParts *getParts(int no) {
        if (isInRange(no, m_PartsNum)) {
            return m_ppParts[no];
        }
        return 0;
    }
    void removeMesh();
    virtual void Trans_Extra();
    void ScrollTexture(f32);

    cModel *field_0x220;     /* 0x220 */
    int field_0x224;         /* 0x224 */
    void *field_0x228;       /* 0x228 */
    int field_0x22c;         /* 0x22C */
    void *field_0x230;       /* 0x230 */
    int field_0x234;         /* 0x234 */
    cModel *field_0x238;     /* 0x238 */
    cVec m_Color;            /* 0x240 GUESS: four factors, 1.0f at first */
    u32 m_ModelFlag;         /* 0x250 */
    int field_0x254;         /* 0x254 */
    int field_0x258;         /* 0x258 */
    cParts *field_0x25c;     /* 0x25C */
    cBoundingBox m_Box;      /* 0x260 */
    cParts **m_ppParts;      /* 0x278 */
    f32 field_0x27c;         /* 0x27C */
    SCR_HEADER *field_0x280; /* 0x280 ? */
    int field_0x284;         /* 0x284 */
    int field_0x288;         /* 0x288 */
    int field_0x28c[2][2];   /* 0x28C */
    int field_0x29c[2][2];   /* 0x29C */
    s16 field_0x2ac;         /* 0x2AC */
    s16 field_0x2ae;         /* 0x2AE */
    u8 field_0x2b0;          /* 0x2B0 */
    u8 m_MeshNum;            /* 0x2B1 */
    u16 field_0x2b2;         /* 0x2B2 */
    u8 m_PartsNum;           /* 0x2B4 */
    s8 field_0x2b5;          /* 0x2B5 */
    u8 field_0x2b6;          /* 0x2B6 */
    u8 field_0x2b7;          /* 0x2B7 */
    f32 field_0x2b8;         /* 0x2B8 */
    u8 field_0x2bc;          /* 0x2BC */
    u8 field_0x2bd;          /* 0x2BD */
    u8 field_0x2be;          /* 0x2BE */
    u8 field_0x2bf;          /* 0x2BF */
    int field_0x2c0;         /* 0x2C0 */
    int field_0x2c4;         /* 0x2C4 */
    cHeap *m_pHeap;          /* 0x2C8 */
    u8 field_0x2cc;          /* 0x2CC */
    u8 field_0x2cd;          /* 0x2CD ? */
    u8 field_0x2ce;          /* 0x2CE ? */
    u8 field_0x2cf;          /* 0x2CF ? */
    /* size 0x2D0 */
};

#endif
