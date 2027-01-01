#ifndef CMODEL_H
#define CMODEL_H

#include "types.h"
#include "cBoundingBox.h"
#include "cHeap.h"
#include "cOtManager.h"
#include "cParts.h"
#include "mesh.h"
#include "range.h"
#include "vec.h"

/* into one drawing list; last: 0 = it is one packet */
#define ADD_OT(type, no, first, last)                        \
    if (!(last)) {                                           \
        OtManager.add((eOtType)(type), no, first);           \
    } else {                                                 \
        OtManager.add((eOtType)(type), no, first, last);     \
    }

/* The file of a model. GUESS: the names of these types and of all their members; SCR_HEADER is one of the game */
struct JOINT {
    f32 m_Pos[3];   /* 0x0 against the parent */
    s16 m_PairNo;   /* 0xC GUESS: the part on the other side; negative: itself */
    s16 m_ParentNo; /* 0xE negative: the model */
};

/* the joints of the model; the same place as MESH_DATA of the first mesh */
struct MODEL_DATA {
    const JOINT *getJoint(int no) const { return (const JOINT *)(m_JointOffset + (u32)this) + no; }

    u8 field_0x00[0x4]; /* 0x0 */
    u32 m_JointOffset;  /* 0x4 */
    u16 m_JointNum;     /* 0x8 */
};

/* the joints behind the head of a mesh. GUESS: the name */
class cModelData {
public:
    cModelData(const MESH_INFO *pInfo) { m_pData = (const MODEL_DATA *)(pInfo->m_Offset + (u32)pInfo); }
    cModelData(const MODEL_DATA *const &data) { m_pData = data; }
    ~cModelData() {}
    const JOINT *getJoint(int no) const { return m_pData->getJoint(no); }
    u16 getJointNum() const { return m_pData->m_JointNum; }

private:
    const MODEL_DATA *m_pData;
};

struct SCR_HEADER {
    const MESH_INFO *getMesh(int no) const { return (const MESH_INFO *)(m_MeshOffset[no] + (u32)this); }

    u8 field_0x00[0x8];  /* 0x00 */
    u16 m_MeshNum;       /* 0x08 */
    u8 field_0x0a[0x6];  /* 0x0A */
    u32 m_MeshOffset[1]; /* 0x10 m_MeshNum of them */
};

/* Which other textures a model may wear. GUESS: the names */
struct TEX_EXCHANGE {
    int m_Magic;   /* 0x0 "TXE" */
    u16 m_Num;     /* 0x4 of the lists behind the names: how many (u8), then for each one its new number and that of its name */
    u16 m_NameNum; /* 0x6 */
    u64 m_Name[0]; /* 0x8 */
};

class cWorldLight;
struct LIGHT_ANIM;
struct LIGHT_DATA_TBL;

class cModel : public cParts {
public:
    enum { /* in m_ModelFlag */
        MODEL_NO_CLIP_OUT = 0x2, /* isClip is always true */
        MODEL_BLEND = 0x4,       /* m_BlendRate counts */
        MODEL_FADE = 0x10,       /* GUESS: the name; the meshes go into the depth buffer first, so that the model does not show through itself */
        MODEL_BLEND_WORLD = 0x20, /* the blend is done in calcWorldParts */
        MODEL_NO_MATERIAL = 0x80, /* the colours of the meshes are not set for each frame */
        MODEL_NO_FAR_MESH = 0x400, /* no mesh has MESH_INFO::FAR_MESH: all are always drawn */
        MODEL_NO_CALC = 0x800,   /* m_Mtx is not made from place, rotation and scale */
        MODEL_CLIP_OFF = 0x10000, /* isClip is always false */
        MODEL_2000 = 0x2000,
        MODEL_40000 = 0x40000,
        MODEL_80000 = 0x80000,   /* the colour of the surroundings does not count; seen by a camera of its own, m_RotAdd is the place in the picture */
        MODEL_200000 = 0x200000,
        MODEL_EXTRA_TEX = 0x400000, /* drawn with the textures of cSys::m_pExtraTex */
        MODEL_800000 = 0x800000, /* a mesh with weights: only the colour of the light, one without: also its three directions */
        MODEL_1000000 = 0x1000000 /* the same camera further away, with m_LocalMtx in front of it */
    };
    /* m_IKFlag */
    enum {
        IK_NO_LIFT = 0x40000000, /* GUESS: the feet are not lifted onto what is under them */
        IK_OFF = 0x80000000      /* the legs stay as the motion has them */
    };
    enum {
        LIGHT_NUM = 3 /* so many lights shine on a model */
    };
    /* m_FogType */
    enum {
        FOG_TYPE_ROOM,
        FOG_TYPE_BLACK,
        FOG_TYPE_WHITE
    };
    /* m_IdFlag; the lights have the same bits in LIGHT_DATA_TBL::m_Flag */
    enum {
        ID_FLAG_EL = 0x800000,
        ID_FLAG_EF = 0x10000000,
        ID_FLAG_OM = 0x20000000,
        ID_FLAG_EM = 0x40000000,
        ID_FLAG_PL = 0x80000000
    };
    enum { /* in m_TransFlag */
        TRANS_LIGHT = 0x8000000,         /* GUESS: the lights of the room count */
        TRANS_TEX_EXCHANGE = 0x10000000, /* setTextureExchange was called */
        TRANS_HIGHLIGHT = 0x20000000,    /* a mesh has MESH::HIGHLIGHT */
        TRANS_FADE_NEAR = 0x40000000,    /* m_FadeNear counts */
        TRANS_FADE_FAR = 0x80000000      /* fades step by step at m_FadeFar */
    };
    enum {
        /* m_PrgNo: the program of the vector unit that draws the meshes, a place in VuPrgTbl. GUESS: the names.
           Skin: for a mesh with weights; clip: triangles are cut off at the edge of the picture; centi: the places of the vertices count in
           hundredths; tex mtx: a matrix moves the texture (MESH::VU_PACKET::texMtx) */
        PRG_SKIN = 2,
        PRG_CLIP = 4,
        PRG_CLIP_CENTI = 10,
        PRG_CENTI = 14,
        PRG_MODEL_2000 = 20,         /* with MODEL_2000; there is no such program */
        PRG_SKIN_TEX_MTX = 22,       /* GUESS: there is no such program either */
        PRG_CLIP_TEX_MTX = 24,
        PRG_CLIP_CENTI_TEX_MTX = 28,
        PRG_SKIN_HIGHLIGHT = 30,     /* MESH::HIGHLIGHT */
        PRG_SKIN_ENV_MAP = 32,       /* MESH::ENV_MAP */
        PRG_CLIP_CENTI_ENV_MAP = 34, /* MESH_INFO::EXTRA_ENV_MAP */
        PRG_AUTO = 0xFE              /* chosen for each mesh */
    };
    enum {
        PRG_ONLY_START = 0x80000000 /* with the number of a program: it is there already and only starts again */
    };

    cModel();
    virtual ~cModel();
    int setupModel(const SCR_HEADER *pData, u32 tex, bool unused, bool isArchive);
    int setTextureExchange(const u32 *pTex, const void *pExchange, int no); /* no: of the lists in pExchange */
    /* GUESS: the names of these */
    cParts *searchParts(int no);           /* along the list, before m_ppParts stands */
    int createParts(const MODEL_DATA *pData); /* 0: no part is left */
    void removeParts();
    void calcParts();
    void calcWorldParts();
    void calcPartsNoBlend(); /* GUESS: the name */
    void calcNullPart(); /* only the model itself */
    int setMeshDisplay(const char *name, bool disp);
    void setLayerDisplay(int layer, bool disp);
    virtual void Trans();
    virtual void Trans_screen();
    virtual void Tag_set_scr(int no, bool isFar);
    virtual void Tag_set_rate(int no, bool isFar);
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
    /* how visible the model is, 1: fully. GUESS: the name */
    f32 getAlpha() const { return m_Color.w * (m_Alpha / 255.0f) * (m_AlphaFar / 255.0f) * (m_AlphaNear / 255.0f); }
    /* The packets of a mesh, and those of the model behind them, into the drawing lists. GUESS: the names */
    void addOtMeshScr(MESH *pMesh, s16 no);
    void addOtMeshScreen(MESH *pMesh, s16 no);
    void addOtMeshRate(MESH *pMesh, s16 no);
    int getPrgNoRate(MESH *pMesh);
    int getPrgNoScr(MESH *pMesh);
    int makePacketRate();
    int makePacketScr();
    void addOtMeshFade(MESH *pMesh, s16 no); /* the mesh once more, only for the depth buffer. GUESS: the name */
    void addOtRate(s16 no);
    void addOtScr(s16 no);
    void makeTagRate(); /* GUESS: the name */
    void makeTag();
    void setTestReg(u64 test, int context);   /* the register TEST of the drawing hardware, for all meshes. GUESS: the name */
    void setPrgNo();
    /* GUESS: the name */
    void setOt(int type, s16 no) {
        m_OtType = type;
        m_OtNo = no;
    }
    void setAlphaReg(u64 alpha, int context); /* the register ALPHA of the drawing hardware, for all meshes */
    void selectLight(cWorldLight *pWork); /* the lights that reach the model go into pWork. GUESS: the names of these two */
    void calcLight(const LIGHT_DATA_TBL *pLight, const LIGHT_ANIM *pAnim, const cVec &pos, f32 power, cVec &dir, cVec &color, cWorldLight *pWork);
    virtual void Trans_Extra();
    void ScrollTexture(f32 speed);

    enum {
        SKIN_PARTS_MAX = 42 /* so many matrices has the vector unit room for */
    };
    /* quadwords of the matrices of num parts, and with the commands in front of them. GUESS: the names */
    static int getSkinQwc(int num) { return SKIN_PARTS_MAX * 4 - (SKIN_PARTS_MAX - num) * 4; }
    static int getSkinPacketQwc(int num) { return SKIN_PARTS_MAX * 4 + 1 - (SKIN_PARTS_MAX - num) * 4; }

    /* What is sent for the whole model in one frame. GUESS: the names of these three types and of their members */
    struct PACKET {
        PACKET_TAG m_Mtx;    /* 0x00 the MTX_PACKET */
        PACKET_TAG m_Direct; /* 0x10 */
        u64 m_Gif;           /* 0x20 */
        u32 m_GifRegs[2];    /* 0x28 */
        u64 m_FogCol;        /* 0x30 */
        u64 m_FogColAddr;    /* 0x38 */
        PACKET_TAG m_Skin;   /* 0x40 the SKIN_PACKET */
        PACKET_TAG m_Prg[2]; /* 0x50 */
        PACKET_TAG m_Last;   /* 0x70 */
    };

    struct MTX_PACKET {
        u32 vif[4];             /* 0x000 */
        f32 m_ClipMtx[4][4];    /* 0x010 from the world, or from the model without weights, to the view volume */
        f32 m_CamClipMtx[4][4]; /* 0x050 */
        f32 m_TexMtx[4][4];     /* 0x090 */
        f32 field_0xd0[4][4];   /* 0x0D0 */
        f32 m_ScreenMtx[4][4];  /* 0x110 */
    };

    /* the matrices of the parts, only as many as the model has */
    struct SKIN_PACKET {
        u32 vif[4];                      /* 0x00 */
        f32 m_Mtx[SKIN_PARTS_MAX][4][4]; /* 0x10 */
    };

    PACKET *m_pPacket[2];           /* 0x220 for even and odd frames */
    MTX_PACKET *m_pMtxPacket[2];    /* 0x228 */
    SKIN_PACKET *m_pSkinPacket[2];  /* 0x230 0 without weights */
    void *m_pPacketMem;             /* 0x238 the block of the heap with the packets */
    cVec m_Color;                   /* 0x240 GUESS: four factors, 1.0f at first */
    u32 m_ModelFlag;                /* 0x250 */
    u32 m_TransFlag;                /* 0x254 */
    int m_IKFlag;                   /* 0x258 IK_... */
    MESH *m_pMesh;                  /* 0x25C the first one */
    cBoundingBox m_Box;             /* 0x260 */
    cParts **m_ppParts;             /* 0x278 */
    f32 m_BlendRate;                /* 0x27C how much of m_BlendMtx counts, 0 = nothing */
    const SCR_HEADER *m_pScrHeader; /* 0x280 */
    u32 m_TexFile;                  /* 0x284 the file of the textures */
    u8 *m_pMeshBuf;                 /* 0x288 setScrollMesh() builds the packets of a mesh in it */
    void *m_pExtraPacket[2][2];     /* 0x28C [no][frame], more packets for the drawing lists, 0 = none */
    int field_0x29c[2][2];          /* 0x29C */
    s16 m_OtNo;                     /* 0x2AC the entry of the list, by the distance to the camera */
    s16 m_FadeFar;                  /* 0x2AE the entry where nothing is left to see */
    u8 m_FadeWidth;                 /* 0x2B0 how many entries before that it begins to fade */
    u8 m_MeshNum;                   /* 0x2B1 */
    u16 m_FarMeshNo;                /* 0x2B2 the entry behind which MESH_INFO::FAR_MESH is drawn */
    u8 m_PartsNum;                  /* 0x2B4 */
    s8 m_OtOffset;                  /* 0x2B5 added to m_OtNo */
    u8 m_Alpha;                     /* 0x2B6 0xFF: fully visible, also in the next ones */
    u8 m_AlphaFar;                  /* 0x2B7 by m_FadeFar */
    f32 m_FadeNear;                 /* 0x2B8 how near to the camera the model begins to fade; 0 = never */
    u8 m_AlphaNear;                 /* 0x2BC by m_FadeNear */
    u8 m_FogType;                   /* 0x2BD FOG_TYPE_... */
    u8 m_PrgNo;                     /* 0x2BE the program that draws the model */
    int m_OtType;                   /* 0x2C0 eOtType; OT_NUM: chosen by the mesh */
    int m_TexType;                  /* 0x2C4 cVram::TYPE_...: when its textures are loaded into the memory of the drawing hardware */
    cHeap *m_pHeap;                 /* 0x2C8 */
    u8 m_LightAreaNo;               /* 0x2CC */
    u8 m_LightNo[LIGHT_NUM];        /* 0x2CD the strongest lights in this frame, 0xFF: none */
    u32 m_IdFlag;                   /* 0x2D0 the group of the number of the object as one bit; the lights ask for it */
    u8 m_TexExchange[0x10];         /* 0x2D4 another number for each texture, 0xFF: none */
    /* size 0x2F0 */
};

/* the matrices and the light of a mesh for this frame. Skin: the vertices have weights. GUESS: the names */
void updateMeshPacket(cModel *pModel, MESH *pMesh);
void updateMeshPacketSkin(cModel *pModel, MESH *pMesh);
extern f32 CamClipMtx[4][4]; /* cCamera::m_ClipMtx of this frame */
extern f32 ScreenMtx[4][4]; /* from the view volume to the coordinates of the drawing hardware */
void Trans_Clipmatrix_set(); /* sets both for this frame */

/* like MESH::setRefTag, for the packet of the model. GUESS: the name */
void setModelRefTag(cModel *pModel, int no, int frame);

#endif
