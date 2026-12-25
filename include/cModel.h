#ifndef CMODEL_H
#define CMODEL_H

#include "types.h"
#include "cBoundingBox.h"
#include "cHeap.h"
#include "cParts.h"
#include "mesh.h"
#include "range.h"
#include "vec.h"

/* The file of a model. GUESS: the names of these types and of all their members; SCR_HEADER is one of the game */
struct JOINT {
    f32 m_Pos[3];   /* 0x0 against the parent */
    s16 m_PairNo;   /* 0xC GUESS: the part on the other side; negative: itself */
    s16 m_ParentNo; /* 0xE negative: the model */
};

/* the joints of the model; the same place as MESH_DATA of the first mesh */
struct MODEL_DATA {
    const JOINT *getJoint(int no) const { return (const JOINT *)((const char *)this + m_JointOffset) + no; }

    u8 field_0x00[0x4]; /* 0x0 */
    u32 m_JointOffset;  /* 0x4 */
    u16 m_JointNum;     /* 0x8 */
};

struct SCR_HEADER {
    const MESH_INFO *getMesh(int no) const { return (const MESH_INFO *)((const char *)this + m_MeshOffset[no]); }

    u8 field_0x00[0x8];  /* 0x00 */
    u16 m_MeshNum;       /* 0x08 */
    u8 field_0x0a[0x6];  /* 0x0A */
    u32 m_MeshOffset[1]; /* 0x10: m_MeshNum of them */
};

class cModel : public cParts {
public:
    enum { /* in m_ModelFlag */
        MODEL_NO_CLIP_OUT = 0x2, /* isClip is always true */
        MODEL_BLEND = 0x4,       /* m_BlendRate counts */
        MODEL_BLEND_WORLD = 0x20, /* the blend is done in calcWorldParts */
        MODEL_NO_MATERIAL = 0x80, /* the colours of the meshes are not set for each frame */
        MODEL_NO_SCREEN = 0x400, /* no mesh has the bit 0x1000000 in MESH_INFO::m_Flag */
        MODEL_NO_CALC = 0x800,   /* m_Mtx is not made from place, rotation and scale */
        MODEL_CLIP_OFF = 0x10000, /* isClip is always false */
        MODEL_2000 = 0x2000,
        MODEL_40000 = 0x40000,
        MODEL_200000 = 0x200000
    };
    enum { /* in m_TransFlag */
        TRANS_LIGHT = 0x8000000,         /* GUESS: the lights of the room count */
        TRANS_TEX_EXCHANGE = 0x10000000, /* setTextureExchange was called */
        TRANS_FADE_MESH = 0x20000000,    /* a mesh has 0x20000000 in m_Flag */
        TRANS_FADE_NEAR = 0x40000000,    /* m_FadeNear counts */
        TRANS_FADE_FAR = 0x80000000      /* fades step by step at m_FadeFar */
    };
    enum {
        PRG_AUTO = 0xFE /* m_PrgNo: chosen for each mesh */
    };

    cModel();
    virtual ~cModel();
    int setupModel(const SCR_HEADER *data, u32, bool, bool);
    int setTextureExchange(const u32 *, const void *, int);
    /* GUESS: the names of these */
    cParts *searchParts(int no);           /* along the list, before m_ppParts stands */
    int createParts(const MODEL_DATA *data); /* 0: no part is left */
    void removeParts();
    void calcParts();
    void calcWorldParts();
    void calcPartsNoBlend(); /* GUESS: the name */
    void calcNullPart(); /* only the model itself */
    int setMeshDisplay(const char *name, bool disp);
    void setLayerDisplay(int layer, bool disp);
    virtual void Trans();
    virtual void Trans_screen();
    virtual void Tag_set_scr(int, bool);
    virtual void Tag_set_rate(int, bool);
    virtual bool isClip() const;
    void setMeshMaterial(MESH *pMesh);  /* GUESS: the names of these two */
    void setMeshMaterial2(MESH *pMesh);
    int getMeshNum() const;
    void addMesh(MESH *pMesh, const cBoundingBox &box); /* GUESS: the name */
    MESH *getMeshPtr(int no);
    MESH *getMeshPtr(const char *name);
    u8 getPartsNum() const { return m_PartsNum; }
    cParts *getParts(int no) {
        if (isInRange(no, 0, m_PartsNum)) {
            return m_ppParts[no];
        }
        return 0;
    }
    void removeMesh();
    /* how visible the model is, 1: fully. GUESS: the name; the game only shows the code */
    f32 getAlpha() const { return m_Color.w * (m_Alpha / 255.0f) * (m_AlphaFar / 255.0f) * (m_AlphaNear / 255.0f); }
    /* The packets of a mesh, and those of the model behind them, into the drawing lists. GUESS: the names */
    void addOtMeshScr(MESH *pMesh, s16 no);
    void addOtMeshScreen(MESH *pMesh, s16 no);
    void addOtMeshRate(MESH *pMesh, s16 no);
    int getPrgNoRate(MESH *pMesh);
    int getPrgNoScr(MESH *pMesh);
    int makePacketRate();
    int makePacketScr();
    void addOtRate(s16 no);
    void addOtScr(s16 no);
    void makeTag();
    void setTestReg(u64 test, int context);   /* the register TEST of the drawing hardware, for all meshes. GUESS: the name */
    void setPrgNo();
    /* GUESS: the name */
    void setOt(int type, s16 no) {
        m_OtType = type;
        m_OtNo = no;
    }
    void setAlphaReg(u64 alpha, int context); /* the register ALPHA of the drawing hardware, for all meshes */
    virtual void Trans_Extra();
    void ScrollTexture(f32);

    /* what is sent for the whole model in one frame. GUESS: the name */
    struct PACKET {
        u8 field_0x00[0x70]; /* 0x00 */
        u8 m_Last[0x10];     /* 0x70 */
    };

    PACKET *m_pPacket[2];    /* 0x220: for even and odd frames */
    void *field_0x228[2];    /* 0x228 */
    void *field_0x230[2];    /* 0x230 */
    void *m_pPacketMem;      /* 0x238: the block of the heap with the packets */
    cVec m_Color;            /* 0x240 GUESS: four factors, 1.0f at first */
    u32 m_ModelFlag;         /* 0x250 */
    u32 m_TransFlag;         /* 0x254 */
    int field_0x258;         /* 0x258 */
    MESH *m_pMesh;           /* 0x25C: the first one */
    cBoundingBox m_Box;      /* 0x260 */
    cParts **m_ppParts;      /* 0x278 */
    f32 m_BlendRate;         /* 0x27C: how much of m_BlendMtx counts, 0 = nothing */
    const SCR_HEADER *m_pScrHeader; /* 0x280 */
    u32 field_0x284;         /* 0x284 */
    int field_0x288;         /* 0x288 */
    void *m_pExtraPacket[2][2]; /* 0x28C: [no][frame], more packets for the drawing lists, 0 = none */
    int field_0x29c[2][2];   /* 0x29C */
    s16 m_OtNo;              /* 0x2AC: the entry of the list, by the distance to the camera */
    s16 m_FadeFar;           /* 0x2AE: the entry where nothing is left to see */
    u8 m_FadeWidth;          /* 0x2B0: how many entries before that it begins to fade */
    u8 m_MeshNum;            /* 0x2B1 */
    u16 field_0x2b2;         /* 0x2B2 */
    u8 m_PartsNum;           /* 0x2B4 */
    s8 m_OtOffset;           /* 0x2B5: added to m_OtNo */
    u8 m_Alpha;              /* 0x2B6: 0xFF: fully visible, also in the next ones */
    u8 m_AlphaFar;           /* 0x2B7: by m_FadeFar */
    f32 m_FadeNear;          /* 0x2B8: how near to the camera the model begins to fade; 0 = never */
    u8 m_AlphaNear;          /* 0x2BC: by m_FadeNear */
    u8 field_0x2bd;          /* 0x2BD */
    u8 m_PrgNo;              /* 0x2BE: the program that draws the model */
    u8 field_0x2bf;          /* 0x2BF */
    int m_OtType;            /* 0x2C0: eOtType; OT_NUM: chosen by the mesh */
    int field_0x2c4;         /* 0x2C4 */
    cHeap *m_pHeap;          /* 0x2C8 */
    u8 field_0x2cc;          /* 0x2CC */
    u8 field_0x2cd;          /* 0x2CD ? */
    u8 field_0x2ce;          /* 0x2CE ? */
    u8 field_0x2cf;          /* 0x2CF ? */
    /* size 0x2D0 */
};

#endif
