/* The meshes of a model. */
#ifndef MESH_H
#define MESH_H

#include "types.h"
#include "cBoundingBox.h"
#include "cHeap.h"
#include "tim2.h"
#include "vec.h"

/* The data of a mesh in the file of its model.
   GUESS: the names of these types and of their members */
struct MESH_PART {
    u32 m_OfsVertex;       /* 0x00 counted from this part */
    u8 field_0x04[0x10];   /* 0x04 */
    u16 m_VertexNum;       /* 0x14 */
    u8 m_TexNo;            /* 0x16 */
};

struct MESH_DATA {
    enum {
        TEX_NONE = 0xFF /* m_TexNo of a part without a texture */
    };

    u8 field_0x00[8];    /* 0x00 */
    u16 m_Type;          /* 0x08 */
    u16 m_PartNum;       /* 0x0A */
    u8 field_0x0c[0x14]; /* 0x0C */
    u32 m_OfsPart[0];    /* 0x20 counted from the start of the data */
};

/* GUESS: these two; the game keeps the pointers in memory, as the functions of a class need them */
class cMeshPart {
public:
    cMeshPart(const MESH_PART *pPart) { m_pPart = pPart; }
    ~cMeshPart() {}
    int getVertexNum() const { return m_pPart->m_VertexNum; }
    u8 getTexNo() const { return m_pPart->m_TexNo; }
    const void *getVertex() const { return (const void *)(m_pPart->m_OfsVertex + (u32)m_pPart); }

private:
    const MESH_PART *m_pPart;
};

class cMeshData {
public:
    cMeshData(const MESH_DATA *pData) { m_pData = pData; }
    ~cMeshData() {}
    bool isFloat() const { return m_pData->m_Type >= 2; }
    u16 getType() const { return m_pData->m_Type; }
    int getPartNum() const { return m_pData->m_PartNum; }
    const MESH_PART *getPart(int no) const { return (const MESH_PART *)(m_pData->m_OfsPart[no] + (u32)m_pData); }

private:
    const MESH_DATA *m_pData;
};

/* what the file of the model says about a mesh */
struct MESH_INFO {
    u8 field_0x00[0x8];
    u64 m_Name;            /* 0x08 eight characters */
    u8 field_0x10[0x24];
    u32 m_Flag;            /* 0x34 */
    u8 field_0x38[0x6];
    u16 m_ScrollU; /* 0x3E a number of 16 bits, see F16toF32 */
    u16 m_ScrollV; /* 0x40 */
};

/* one mesh of a model.
   GUESS: the names of this type and of its members */
struct MESH {
    enum {
        NO_DISP = 0x1,          /* in m_Flag: is not drawn */
        TEX_FIRST = 0x4,        /* in m_Flag: all parts have the first texture of the file */
        SORT = 0x4080,          /* in m_Flag, one of the two: goes into the drawing list by its distance */
        NO_TRANS = 0x2000,      /* in m_Flag: cModel::Trans leaves it out */
        VERTEX_16 = 0x1000000,  /* in m_Flag: the vertices are numbers of 16 bits, in hundredths */
        TEX_ARCHIVE = 0x2000000, /* in m_Flag: the file of textures is an archive */
        TEX_ONE = 0x4000000,    /* in m_Flag: m_pTexFile is one file with all textures */
        TEX_PACKED = 0x8000000, /* in m_Flag: m_pTexFile may be a file with several files in it */

        TEX_KEEP = 0x40000000,  /* in m_Flag2: no exchange of the textures */
        NO_SCROLL = 0x80000000  /* in m_Flag2 */
    };

    /* the packet that sets the registers of the GS */
    struct GS_PACKET {
        u8 field_0x00[0x50];
        u64 alpha; /* 0x50 */
        u8 field_0x58[0x48];
        u8 last[0x10]; /* 0xA0 the end of the list from the texture to here */
    };

    /* the packet for the vector unit */
    struct VU_PACKET {
        u8 field_0x00[0x50];
        f32 texMtx[4][4]; /* 0x50 moves the texture */
        u8 field_0x90[0x40];
    };

    struct TEX_PACKET {
        u8 field_0x00[0x20];
        union {
            u64 tex0; /* 0x20 */
            sceGsTex0 tex0Bits;
        };
    };

    struct COLOR {
        void set(f32 r, f32 g, f32 b) {
            this->r = r;
            this->g = g;
            this->b = b;
        }

        f32 r;
        f32 g;
        f32 b;
        f32 a;
    };

    MESH();
    ~MESH();
    bool setup(const MESH_DATA *pData, const void *pTexFile, u32 flag, int, cBoundingBox *pBox, cHeap *pHeap);
    u8 *setup(const MESH_DATA *pData, const void *pTexFile, u32 flag, int, cBoundingBox *pBox, u8 *pBuf); /* the packets stand in pBuf; gives the end of them */
    void setTexture(int no, const u8 *pExchange, int func); /* pExchange: another number for each texture, or NULL */
    void setTexture(int no, const void *pTexFile, int func); /* one texture for all parts */
    void setExtraTexture(int no); /* the textures of cSys::m_pExtraTex */
    void setRefTag(int no); /* the packet goes on in the packets no and no + 1 of a table; negative: in the second one only */
    void setBlend(int no); /* 0 to 7 */
    void setTexMtx(const cMatrix &mtx);
    void scrollTexture(f32 step);

    GS_PACKET m_Gs[2];          /* 0x000 one for every other frame, as all pairs here */
    VU_PACKET m_Vu[2];          /* 0x160 */
    TEX_PACKET *m_pTex[2][16];  /* 0x300 one for each part */
    u32 m_Flag;                 /* 0x380 */
    u8 field_0x384;             /* 0x384 */
    u8 m_PartNum;               /* 0x385 */
    u8 m_Type;                  /* 0x386 */
    s8 m_ClutOfs;               /* 0x387 is added to the place of the palette */
    const MESH_DATA *m_pData;   /* 0x388 */
    f32 m_ScrollU;              /* 0x38C */
    f32 m_ScrollV;              /* 0x390 */
    u8 field_0x394[0xC];        /* 0x394 */
    COLOR m_Color;              /* 0x3A0 */
    u8 field_0x3b0[0x50];       /* 0x3B0 */
    const void *m_pTexFile;     /* 0x400 */
    MESH *m_pNext;              /* 0x404 */
    void *m_pPacket;            /* 0x408 */
    u8 m_Layer;                 /* 0x40C */
    int m_Flag2;                /* 0x410 */
    MESH_INFO *m_pInfo;         /* 0x414 */

private:
    void calcBox16(const cMeshData &data, cBoundingBox *pBox);
    void calcBox(const cMeshData &data, cBoundingBox *pBox);
} __attribute__((aligned(128)));

void releaseMeshPool();
void initMeshPool(u32 num);
MESH *newMesh(); /* NULL: there is none left */
void deleteMesh(MESH *pMesh);

#endif
