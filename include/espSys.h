#ifndef ESPSYS_H
#define ESPSYS_H

#include "types.h"
#include "vec.h"
#include "cArea.h"

struct SCR_HEADER;
struct MOTION_DATA;
struct ESP_CONTROL;
class cObj;

/* whose effects; named after the texts of getEffTypeString() */
enum eEffDataType {
    eEffDataType_Core,
    eEffDataType_Room,            /* the room */
    eEffDataType_Fude,
    eEffDataType_Sst,             /* the effects of the room that are there all the time */
    eEffDataType_Debug,
    eEffDataType_Invalid,
    eEffDataType_Event,           /* the events */
    eEffDataType_Pl00,            /* the player */
    eEffDataType_Wp00,            /* the weapons, up to 0x47 */
    eEffDataType_IdCommon = 0x48, /* the pictures of cIDManager */
    eEffDataType_Em00 = 0x58,     /* the enemies; the number of each kind counts from its first one, here and below */
    eEffDataType_Em09 = 0x61,
    eEffDataType_Em0b = 0x63,
    eEffDataType_Em0c = 0x64,
    eEffDataType_Em11 = 0x69,
    eEffDataType_Em14 = 0x6C,
    eEffDataType_Em17 = 0x6F,
    eEffDataType_Em1a = 0x72,
    eEffDataType_Em1f = 0x77,
    eEffDataType_Em23 = 0x7B,
    eEffDataType_Em41 = 0x99,
    eEffDataType_Em42 = 0x9A,
    eEffDataType_Em46 = 0x9E,
    eEffDataType_Em47 = 0x9F,
    eEffDataType_Em50 = 0xA8,
    eEffDataType_Em52 = 0xAA,
    eEffDataType_Em56 = 0xAE,
    eEffDataType_Em60 = 0xB8,
    eEffDataType_Em64 = 0xBC,
    eEffDataType_Em65 = 0xBD,
    eEffDataType_Em6a = 0xC2,
    eEffDataType_Em70 = 0xC8,
    eEffDataType_Em75 = 0xCD,
    eEffDataType_Em78 = 0xD0,
    eEffDataType_Em7f = 0xD7,
    eEffDataType_Om00 = 0x158,
    eEffDataType_Om1f = 0x177,
    eEffDataType_Omae = 0x206,
    eEffDataType_Ome9 = 0x241,
    eEffDataType_Ol00 = 0x258,
    eEffDataType_Ol01 = 0x259,
    eEffDataType_Ol02 = 0x25A,
    eEffDataType_Ol25 = 0x27D,
    eEffDataType_Ol40 = 0x298,
    eEffDataType_Ut00 = 0x358,
    eEffDataType_An00 = 0x458,
    eEffDataType_Et1f = 0x4D8,
    eEffDataType_Et25 = 0x4D9,
    eEffDataType_Et29 = 0x4DA,
    eEffDataType_Et74 = 0x4DB,
    eEffDataType_Hm44 = 0x4E0,
    eEffDataType_Hm3f = 0x4E1,
    eEffDataType_None = 0x4E2     /* GUESS: the name */
};

enum eEffId {
    eEffId_0,
    eEffId_1,
    eEffId_2,
    eEffId_3,
    eEffId_4,
    eEffId_5,
    eEffId_6,
    eEffId_7,
    eEffId_8,
    eEffId_9,
    eEffId_0A = 0xA,
    eEffId_0B = 0xB,
    eEffId_0C = 0xC,
    eEffId_0D = 0xD,
    eEffId_0E = 0xE,
    eEffId_0F = 0xF,
    eEffId_10 = 0x10,
    eEffId_11 = 0x11,
    eEffId_12 = 0x12,
    eEffId_13 = 0x13,
    eEffId_14 = 0x14,
    eEffId_15 = 0x15,
    eEffId_16 = 0x16,
    eEffId_17 = 0x17,
    eEffId_18 = 0x18,
    eEffId_19 = 0x19,
    eEffId_1A = 0x1A,
    eEffId_1B = 0x1B,
    eEffId_1C = 0x1C,
    eEffId_1D = 0x1D,
    eEffId_1E = 0x1E,
    eEffId_1F = 0x1F,
    eEffId_20 = 0x20,
    eEffId_21 = 0x21,
    eEffId_25 = 0x25,
    eEffId_26 = 0x26,
    eEffId_27 = 0x27,
    eEffId_28 = 0x28,
    eEffId_29 = 0x29,
    eEffId_2A = 0x2A,
    eEffId_2D = 0x2D,
    eEffId_2E = 0x2E,
    eEffId_2F = 0x2F,
    eEffId_30 = 0x30,
    eEffId_31 = 0x31,
    eEffId_32 = 0x32,
    eEffId_36 = 0x36,
    eEffId_37 = 0x37,
    eEffId_38 = 0x38,
    eEffId_3B = 0x3B,
    eEffId_3C = 0x3C,
    eEffId_3D = 0x3D,
    eEffId_3E = 0x3E,
    eEffId_40 = 0x40,
    eEffId_41 = 0x41,
    eEffId_43 = 0x43,
    eEffId_47 = 0x47,
    eEffId_4A = 0x4A,
    eEffId_4B = 0x4B,
    eEffId_4C = 0x4C,
    eEffId_4D = 0x4D,
    eEffId_4E = 0x4E,
    eEffId_4F = 0x4F,
    eEffId_50 = 0x50,
    eEffId_51 = 0x51,
    eEffId_52 = 0x52,
    eEffId_53 = 0x53,
    eEffId_55 = 0x55,
    eEffId_57 = 0x57,
    eEffId_60 = 0x60,
    eEffId_61 = 0x61,
    eEffId_62 = 0x62,
    eEffId_63 = 0x63,
    eEffId_64 = 0x64,
    eEffId_65 = 0x65,
    eEffId_67 = 0x67,
    eEffId_68 = 0x68,
    eEffId_6D = 0x6D,
    eEffId_72 = 0x72,
    eEffId_73 = 0x73,
    eEffId_74 = 0x74,
    eEffId_75 = 0x75,
    eEffId_77 = 0x77,
    eEffId_78 = 0x78,
    eEffId_79 = 0x79,
    eEffId_7A = 0x7A,
    eEffId_7B = 0x7B,
    eEffId_7C = 0x7C,
    eEffId_7D = 0x7D,
    eEffId_7E = 0x7E,
    eEffId_7F = 0x7F,
    eEffId_80 = 0x80,
    eEffId_81 = 0x81,
    eEffId_82 = 0x82,
    eEffId_8D = 0x8D,
    eEffId_8E = 0x8E,
    eEffId_93 = 0x93,
    eEffId_94 = 0x94,
    eEffId_95 = 0x95,
    eEffId_9C = 0x9C,
    eEffId_9E = 0x9E,
    eEffId_9F = 0x9F,
    eEffId_A0 = 0xA0,
    eEffId_AE = 0xAE,
    eEffId_AF = 0xAF,
    eEffId_B1 = 0xB1,
    eEffId_B2 = 0xB2,
    eEffId_B7 = 0xB7,
    eEffId_B8 = 0xB8,
    eEffId_B9 = 0xB9,
    eEffId_C9 = 0xC9,
    eEffId_CB = 0xCB,
    eEffId_CC = 0xCC,
    eEffId_101 = 0x101
};

/* what KillEffect and the others like it remove. GUESS: the names of the values */
enum eEspEraseMode {
    eEspEraseMode_Emitter, /* only the emitters: what they have made stays until its own end */
    eEspEraseMode_Esp,     /* only the effects */
    eEspEraseMode_Both
};

/* GUESS: the name; four factors, 1.0f at first */
struct ESP_COLOR {
    f32 r; /* 0x0 */
    f32 g; /* 0x4 */
    f32 b; /* 0x8 */
    f32 a; /* 0xC */

    ESP_COLOR() {}
    ESP_COLOR(f32 red, f32 green, f32 blue, f32 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }

    ESP_COLOR &operator*=(f32 s) {
        r *= s;
        g *= s;
        b *= s;
        a *= s;
        return *this;
    }
    ESP_COLOR &operator+=(const ESP_COLOR &o) {
        r += o.r;
        g += o.g;
        b += o.b;
        a += o.a;
        return *this;
    }
    ESP_COLOR operator+(const ESP_COLOR &o) const {
        return ESP_COLOR(*this) += o;
    }
    ESP_COLOR operator*(f32 s) const {
        return ESP_COLOR(*this) *= s;
    }
    /* GUESS: the name */
    void clamp(f32 min, f32 max) {
        if (r < min) {
            r = min;
        }
        if (g < min) {
            g = min;
        }
        if (b < min) {
            b = min;
        }
        if (a < min) {
            a = min;
        }
        if (r > max) {
            r = max;
        }
        if (g > max) {
            g = max;
        }
        if (b > max) {
            b = max;
        }
        if (a > max) {
            a = max;
        }
    }
};

/* What the caller of SetEffect wants to be different. */
struct tagEFF_PARAM {
    tagEFF_PARAM()
        : m_Scale(1.0f, 1.0f, 1.0f), m_Color(1.0f, 1.0f, 1.0f, 1.0f), m_SizeRate(1.0f), m_PatNum(0), m_Flag(0), m_PartsNo(-1), m_Delay(0),
          m_TargetPartsNo(0), field_0x4f(0xFF), m_pTarget(0), m_EndFrame(0), field_0x72(0), m_Group(0), m_pControl(0) {
    }

    cVec m_Scale;            /* 0x00 */
    cVec m_Rot;              /* 0x10 */
    cVec m_Trans;            /* 0x20 */
    ESP_COLOR m_Color;       /* 0x30 */
    f32 m_SizeRate;          /* 0x40 so much larger is all of it, also its ways and speeds */
    int m_PatNum;            /* 0x44 in place of EST_DATA::m_PatNum, 0: that one */
    int m_Flag;              /* 0x48 eFlag */
    s8 m_PartsNo;            /* 0x4C a part or EST_DATA::PARTS_..., PARTS_OBJ: the one of the data */
    u8 m_Delay;              /* 0x4D frames that the emitter begins and ends later. GUESS: the name */
    u8 m_TargetPartsNo;      /* 0x4E part of m_pTarget */
    u8 field_0x4f;           /* 0x4F */
    cObj *m_pTarget;         /* 0x50 an object that the effect flies to or reaches to, may be 0 */
    cVec m_TargetPos;        /* 0x60 place on m_TargetPartsNo */
    u16 m_EndFrame;          /* 0x70 of the emitter, 0: no end */
    u16 field_0x72;          /* 0x72 */
    u8 m_Group;              /* 0x74 only data of this EST_DATA::m_Group */
    u8 field_0x75;           /* 0x75 */
    u16 field_0x76;          /* 0x76 */
    ESP_CONTROL *m_pControl; /* 0x78 may be 0 */
    /* size 0x80 */

    enum eFlag
    {
        FLAG_EVENT = 2,    /* made in an event, KillEventEsp removes it */
        FLAG_EVENT_CUT = 4, /* goes when the next cut of the event begins */
        FLAG_EVENT_OBJ = 8, /* the object is looked for by EST_DATA::m_EventObjId */
        FLAG_SCENARIO = 0x20, /* KillScenarioEffect removes it. GUESS: the name; nothing in the code sets it */
        FLAG_NO_SPEED_RATE = 0x40, /* moves as fast as usual, whatever espSys::m_SpeedRate says */
        FLAG_MIRROR = 0x80 /* everything the other way round, and on the other side of the object: at cParts::m_pLinked */
    };

    enum
    {
        BIT_NO_SPEED_RATE = 6 /* the number of the bit FLAG_NO_SPEED_RATE */
    };
};

#define EST_MAGIC 0x545345 /* "EST" */
#define EMD_MAGIC 0x444D45 /* "EMD" */

struct EST_DATA;

/* A file of effect data. GUESS: all names */
struct EST_FILE {
    int m_Magic;             /* 0x00 EST_MAGIC */
    int m_Num;               /* 0x04 */
    u8 field_0x08[0x8];      /* 0x08 */
    /* 0x10: m_Num of EST_DATA */
};

/* What a file with effects has: their data and their textures. Each is a table: the number of files, then their places, which count
   from the start of the table, 0: there is none. GUESS: all names */
struct EFF_DATA {
    void set(u32 *pFile);

    int *m_pEst; /* 0x0 */
    int *m_pTex; /* 0x4 */
};

/* A file with effects that is there now. GUESS: all names */
struct EFF_DATA_SLOT {
    void clear() {
        m_Type = eEffDataType_Invalid;
        m_Data.m_pEst = 0;
        m_Data.m_pTex = 0;
        m_RefCnt = 0;
    }
    void add(eEffDataType type, u32 *pFile);
    int release(int isAll); /* 1: nobody uses it any more */

    eEffDataType m_Type; /* 0x0 eEffDataType_Invalid: the place is free */
    EFF_DATA m_Data;     /* 0x4 */
    int m_RefCnt;        /* 0xC */
};

/* A part of a file with places that count from its own start; 0x10 bytes stand in front of what lies there. GUESS: all names */
struct EFF_BLOCK {
    EFF_BLOCK *getBlock(int no) { return (EFF_BLOCK *)((u8 *)this + (m_Offset[no] + 0x10)); }

    u32 field_0x00;     /* 0x00 */
    u32 m_Num;          /* 0x04 */
    u8 field_0x08[0x8]; /* 0x08 */
    int m_Offset[1];    /* 0x10 m_Num of them */
};

/* An effect that is there as long as the player is in its area. GUESS: all names */
struct SST_INFO {
    enum
    {
        AREA_NONE = 0xFFFF
    };

    enum eFlag
    {
        FLAG_NOT_LIGHT = 1, /* not in the usual world */
        FLAG_NOT_DARK = 2   /* not in the dark one, see cEmManage::DarkWorldCk */
    };

    u16 m_No;     /* 0x0 */
    u16 m_AreaNo; /* 0x2 EAR_AREA::m_No */
    u16 m_Flag;   /* 0x4 eFlag */
};

/* An area of the room for the effects. GUESS: all names */
struct EAR_AREA {
    enum eFlag
    {
        FLAG_SHOW = 1,   /* for EST_DATA::FLAG2_ONLY_IN_AREA */
        FLAG_OUTSIDE = 2 /* it is everything but the area */
    };

    u8 field_0x00[0x2];  /* 0x00 */
    u8 m_No;             /* 0x02 */
    int m_Flag;          /* 0x04 eFlag */
    u8 field_0x08[0x18]; /* 0x08 */
    cArea m_Area;        /* 0x20 */
    /* size 0x50 */
};

struct EAR_FILE {
    u32 m_Num;           /* 0x00 */
    u8 field_0x04[0xC];  /* 0x04 */
    EAR_AREA m_Area[1];  /* 0x10 m_Num of them */
};

class espSys {
public:
    espSys();
    virtual ~espSys();
    void roomInit();
    void roomExit();
    void effDataRegist(eEffDataType type, void *pFile);
    void effDataRelease(eEffDataType type);
    void sstClearSetFlag();
    /* GUESS: the names of all below */
    void clearSlot();
    EFF_DATA_SLOT *getSlot(eEffDataType type); /* 0: it is not there */
    int addSlot(eEffDataType type, u32 *pFile); /* 0: there is no room */
    int releaseSlot(eEffDataType type, int isAll);
    void dispSlot(s16 x, s16 y);
    void clearSst();
    void setSst(EFF_BLOCK *pFile);
    void setArea(EAR_FILE *pFile);
    void checkArea();
    void startSst(int no);
    void stopSst(int no);
    EST_FILE *getSst(int no);
    int getEffT32Addr(eEffDataType type, int no);
    EST_FILE *getEst(int type, int no); /* no: from 1 on; 0: it is not there */

    enum
    {
        SLOT_NUM = 64,
        SST_OWNER = 0x2200 /* with the number of the effect: the number of its owner */
    };

    EFF_DATA_SLOT m_Slot[SLOT_NUM]; /* 0x000 */
    EFF_BLOCK *m_pSst;              /* 0x400 the first block: SST_INFO, the second one: EST_FILE */
    EAR_FILE *m_pArea;              /* 0x404 */
    u32 m_SstFlag;                  /* 0x408 a bit for each effect of m_pSst: it may be there */
    u32 m_AreaFlag;                 /* 0x40C a bit for each area: it may be used */
    int m_InArea;                   /* 0x410 a bit for each area: the player is in it */
    int m_SstUsed;                  /* 0x414 a bit for each effect of m_pSst: it is there */
    int m_IsInArea;                 /* 0x418 the player is in the area for EST_DATA::FLAG2_ONLY_IN_AREA */
    u8 m_IsEventData;               /* 0x41C the effects of an event are there */
    f32 m_SpeedRate;                /* 0x420 how fast the effects move, 1: as usual */
    /* 0x424: virtual table */
    /* size 0x428 */
};

extern espSys EspSys;

/* A piece of cEspVecPool::m_Vec. GUESS: the names of all */
struct ESP_VEC_BLOCK {
    ESP_VEC_BLOCK *m_pPrev; /* 0x00 */
    ESP_VEC_BLOCK *m_pNext; /* 0x04 */
    u8 m_IsUsed;            /* 0x08 */
    u8 field_0x09;          /* 0x09 */
    s16 m_RefCnt;           /* 0x0A */
    cVec *m_pVec;           /* 0x0C */
    u16 m_Num;              /* 0x10 */
    u16 m_Frame;            /* 0x12 how long it has been there */
    u8 field_0x14[0x4];     /* 0x14 */

    void clear() {
        m_pPrev = 0;
        m_pNext = 0;
        m_IsUsed = 0;
        field_0x09 = 0;
        m_RefCnt = 0;
        m_Num = 0;
        m_pVec = 0;
        m_Frame = 0;
    }

    void set(cVec *pVec, int num) {
        m_pVec = pVec;
        m_Num = num;
    }
};

/* Rows of vectors that are given out for a time. GUESS: the names of all */
class cEspVecPool {
public:
    enum
    {
        BLOCK_NUM = 32,
        VEC_NUM = 1000,
        FRAME_MAX = 900 /* after so many frames a block is taken back */
    };

    void init();
    void update();
    int addRef(int no);  /* how many use it now; -1: there is no such block */
    int release(int no); /* the same */
    ESP_VEC_BLOCK *getBlock();
    void deleteBlock(ESP_VEC_BLOCK *pBlock);
    void addFree(ESP_VEC_BLOCK *pBlock); /* into the list of what is free, by its place */
    void joinFree();                     /* neighbours in it become one */

    ESP_VEC_BLOCK m_Block[BLOCK_NUM];   /* 0x0000 */
    ESP_VEC_BLOCK *m_pUsed[BLOCK_NUM];  /* 0x0300 */
    cVec m_Vec[VEC_NUM];                /* 0x0380 */
    ESP_VEC_BLOCK m_FreeHead;           /* 0x4200 */
    /* size 0x4220 */
};
extern cEspVecPool EspVecPool; /* GUESS: the name */

/* The motions of a model. GUESS: all names */
struct EMD_MOTION {
    int get(int no, MOTION_DATA **ppMotion);

    u32 field_0x00;     /* 0x00 */
    u32 m_Num;          /* 0x04 */
    u8 field_0x08[0x8]; /* 0x08 */
    int m_Offset[1];    /* 0x10 from here on */
};

/* A model with its texture and its motions. GUESS: all names */
struct EMD_MODEL {
    int getModel(int no, const SCR_HEADER **ppModel, u32 **ppTexture);
    int getMotion(int no, MOTION_DATA **ppMotion);

    u32 field_0x00;      /* 0x00 */
    int m_ModelOffset;   /* 0x04 from here on, like the two below */
    int m_TextureOffset; /* 0x08 */
    int m_MotionOffset;  /* 0x0C */
};

/* GUESS: all names */
struct EMD_FILE {
    int get(int no, EMD_MODEL **ppModel);

    int m_Magic;        /* 0x00 EMD_MAGIC */
    u32 m_Num;          /* 0x04 */
    u8 field_0x08[0x8]; /* 0x08 */
    int m_Offset[1];    /* 0x10 from here on */
};

/* The files with the models of the effects and their motions. GUESS: the name of the class, no type information names it */
class cEspModel {
public:
    enum
    {
        MODEL_NUM = 64,
        FILE_NUM = 1250
    };

    cEspModel() {} /* GUESS: its place in .bss shows a constructor, no code is left of it */
    void init();
    void clear();
    int addFile(int type, EMD_FILE *pFile);
    int removeFile(int type);
    /* 0: it is not there */
    int getModel(int no, const SCR_HEADER **ppModel, u32 *pTexture); /* GUESS: what the last one is, for cModel::setupModel */
    int getMotion(int no, int motionNo, MOTION_DATA **ppMotion);

    EMD_MODEL *m_pModel[MODEL_NUM]; /* 0x000 */
    EMD_FILE *m_pFile[FILE_NUM];    /* 0x100 by eEffDataType */
    /* size 0x1488 */
};

extern cEspModel EspModel;

void getEffTypeString(char *pText, eEffDataType type);
void KillEffect(eEffDataType type, eEffId id, eEspEraseMode mode);
void KillEffect(const cObj *pOwner, int ownerId, eEspEraseMode mode);
/* GUESS: the names of the three and of the second VanishEffect */
void KillEffectOfType(eEffDataType type, int mode); /* mode: eEspEraseMode */
void KillEffectOfFlag(int flag, int mode); /* of tagEFF_PARAM::m_Flag */
void KillScenarioEffect();
void resetEspPacket(); /* GUESS: the name */
void VanishEffect(cObj *pOwner, int ownerId, int mode, u8 frame); /* mode: eEspEraseMode */
/* isOthers: all but those of type and id */
void VanishEffect(eEffDataType type, eEffId id, eEspEraseMode mode, u8 frame, bool isOthers);
/* for pOwner: the object itself. GUESS: the name */
#define EFF_OWNER_SAME ((cObj *)-1)

/* ownerId: a number of the caller, with which it finds the effect again for KillEffect; -1: none */
int SetEffect(eEffDataType type, eEffId id, cObj *pObj, tagEFF_PARAM *pParam, int ownerId, cObj *pOwner);
int SetEffectPos(eEffDataType type, eEffId id, cObj *pObj, const cVec &pos, f32 scale, int ownerId);
int SetEffectParts(eEffDataType type, eEffId id, cObj *pObj, int partsNo, f32 x, f32 y, f32 z, f32 scale, int ownerId);

#endif
