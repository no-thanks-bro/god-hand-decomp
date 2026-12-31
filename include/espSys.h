#ifndef ESPSYS_H
#define ESPSYS_H

#include "types.h"
#include "vec.h"
#include "cArea.h"

struct SCR_HEADER;
struct MOTION_DATA;
struct ESP_CONTROL;
class cObj;


enum eEffDataType
{
    eEffDataType_0,
    eEffDataType_1,          /* the room */
    eEffDataType_2,
    eEffDataType_Sst,        /* the effects of the room that are there all the time */
    eEffDataType_Debug,
    eEffDataType_Invalid,
    eEffDataType_6,          /* the events */
    eEffDataType_IdCommon = 0x48, /* the pictures of cIDManager */
    eEffDataType_58 = 0x58,
    eEffDataType_D7 = 0xD7,
    eEffDataType_Om1f = 0x177,
    eEffDataType_Ome9 = 0x241,
    eEffDataType_Ol00 = 0x258,
    eEffDataType_Ol01 = 0x259,
    eEffDataType_Ol02 = 0x25A,
    eEffDataType_Ol25 = 0x27D,
    eEffDataType_Ol40 = 0x298
};

enum eEffId
{
    eEffId_0,
    eEffId_1,
    eEffId_2 = 2,
    eEffId_3 = 3,
    eEffId_4 = 4,
    eEffId_5 = 5,
    eEffId_6 = 6,
    eEffId_7 = 7,
    eEffId_8 = 8,
    eEffId_9 = 9,
    eEffId_10 = 10,
    eEffId_0B = 0x0B,
    eEffId_0C = 0x0C,
    eEffId_0D = 0x0D,
    eEffId_0E = 0x0E,
    eEffId_0F = 0x0F,
    eEffId_16 = 16,
    eEffId_17 = 17,
    eEffId_19 = 19,
    eEffId_20 = 20,
    eEffId_26 = 26,
    eEffId_28 = 28,
    eEffId_12 = 0x12,
    eEffId_6D = 0x6D,
    eEffId_CB = 0xCB,
    eEffId_201 = 201,
    eEffId_CC = 0xCC
};

enum eEspEraseMode
{
    eEspEraseMode_0, /* the emitters */
    eEspEraseMode_1, /* the effects */
    eEspEraseMode_2  /* both */
};

/* GUESS: the name; four factors, 1.0f at first */
struct ESP_COLOR
{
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
struct tagEFF_PARAM
{
    tagEFF_PARAM()
        : m_Scale(1.0f, 1.0f, 1.0f), m_Color(1.0f, 1.0f, 1.0f, 1.0f), m_SizeRate(1.0f), m_PatNum(0), m_Flag(0), m_PartsNo(-1), m_Delay(0),
          m_TargetPartsNo(0), field_0x4f(0xFF), m_pTarget(0), m_EndFrame(0), field_0x72(0), m_Group(0), m_pControl(0) {
    }

    cVec m_Scale;       /* 0x00 */
    cVec m_Rot;         /* 0x10 */
    cVec m_Trans;       /* 0x20 */
    ESP_COLOR m_Color;  /* 0x30 */
    f32 m_SizeRate;     /* 0x40 so much larger is all of it, also its ways and speeds */
    int m_PatNum;       /* 0x44 in place of EST_DATA::m_PatNum, 0: that one */
    int m_Flag;         /* 0x48 eFlag */
    s8 m_PartsNo;       /* 0x4C -1: the one of the data, -4: no parent */
    u8 m_Delay;         /* 0x4D frames that the emitter begins and ends later. GUESS: the name */
    u8 m_TargetPartsNo; /* 0x4E part of m_pTarget */
    u8 field_0x4f;      /* 0x4F */
    cObj *m_pTarget;    /* 0x50 an object that the effect flies to or reaches to, may be 0 */
    cVec m_TargetPos;   /* 0x60 place on m_TargetPartsNo */
    u16 m_EndFrame;     /* 0x70 of the emitter, 0: no end */
    u16 field_0x72;     /* 0x72 */
    u8 m_Group;         /* 0x74 only data of this EST_DATA::m_Group */
    u8 field_0x75;      /* 0x75 */
    u16 field_0x76;     /* 0x76 */
    ESP_CONTROL *m_pControl; /* 0x78 may be 0 */
    /* size 0x80 */

    enum eFlag
    {
        FLAG_EVENT = 2,    /* made in an event, KillEventEsp removes it */
        FLAG_EVENT_OBJ = 8, /* the object is looked for by EST_DATA::m_EventObjId */
        FLAG_NO_SPEED_RATE = 0x40, /* moves as fast as usual, whatever espSys::m_SpeedRate says */
        FLAG_LINKED_PARTS = 0x80 /* a strip ends at cParts::m_pLinked */
    };
};

#define EST_MAGIC 0x545345 /* "EST" */
#define EMD_MAGIC 0x444D45 /* "EMD" */

struct EST_DATA;

/* A file of effect data. GUESS: all names */
struct EST_FILE
{
    int m_Magic;             /* 0x00 EST_MAGIC */
    int m_Num;               /* 0x04 */
    u8 field_0x08[0x8];      /* 0x08 */
    /* 0x10: m_Num of EST_DATA */
};

/* What a file with effects has: their data and their textures. Each is a table: the number of files, then their places, which count
   from the start of the table, 0: there is none. GUESS: all names */
struct EFF_DATA
{
    void set(u32 *pFile);

    int *m_pEst; /* 0x0 */
    int *m_pTex; /* 0x4 */
};

/* A file with effects that is there now. GUESS: all names */
struct EFF_DATA_SLOT
{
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
struct EFF_BLOCK
{
    EFF_BLOCK *getBlock(int no) { return (EFF_BLOCK *)((u8 *)this + (m_Offset[no] + 0x10)); }

    u32 field_0x00;     /* 0x00 */
    u32 m_Num;          /* 0x04 */
    u8 field_0x08[0x8]; /* 0x08 */
    int m_Offset[1];    /* 0x10 m_Num of them */
};

/* An effect that is there as long as the player is in its area. GUESS: all names */
struct SST_INFO
{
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
struct EAR_AREA
{
    enum eFlag
    {
        FLAG_SHOW = 1,   /* for EST_DATA::FLAG2_ONLY_IN_AREA */
        FLAG_OUTSIDE = 2 /* it is everything but the area */
    };

    u8 field_0x00[0x2];  /* 0x00 */
    u8 m_No;             /* 0x02 */
    u8 field_0x03;       /* 0x03 */
    int m_Flag;          /* 0x04 eFlag */
    u8 field_0x08[0x18]; /* 0x08 */
    cArea m_Area;        /* 0x20 */
    /* size 0x50 */
};

struct EAR_FILE
{
    u32 m_Num;           /* 0x00 */
    u8 field_0x04[0xC];  /* 0x04 */
    EAR_AREA m_Area[1];  /* 0x10 m_Num of them */
};

class espSys
{
public:
    espSys();
    virtual ~espSys();
    void roomInit();
    void roomExit();
    void effDataRegist(eEffDataType, void *);
    void effDataRelease(eEffDataType);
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
    int getEffT32Addr(eEffDataType, int);
    EST_FILE *getEst(int type, int no); /* no: from 1 on; 0: it is not there */

    enum
    {
        SLOT_NUM = 64,
        SST_OWNER = 0x2200 /* with the number of the effect: the number of its owner */
    };

    EFF_DATA_SLOT m_Slot[SLOT_NUM]; /* 0x000 */
    EFF_BLOCK *m_pSst;       /* 0x400 the first block: SST_INFO, the second one: EST_FILE */
    EAR_FILE *m_pArea;       /* 0x404 */
    u32 m_SstFlag;           /* 0x408 a bit for each effect of m_pSst: it may be there */
    u32 m_AreaFlag;          /* 0x40C a bit for each area: it may be used */
    int m_InArea;            /* 0x410 a bit for each area: the player is in it */
    int m_SstUsed;           /* 0x414 a bit for each effect of m_pSst: it is there */
    int m_IsInArea;          /* 0x418 the player is in the area for EST_DATA::FLAG2_ONLY_IN_AREA */
    u8 m_IsEventData;        /* 0x41C the effects of an event are there */
    u8 field_0x41d[0x3];     /* 0x41D */
    f32 m_SpeedRate;         /* 0x420 how fast the effects move, 1: as usual */
    /* 0x424: virtual table */
    /* size 0x428 */
};

extern espSys EspSys;

/* A piece of cEspVecPool::m_Vec. GUESS: the names of all */
struct ESP_VEC_BLOCK
{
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
class cEspVecPool
{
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
struct EMD_MOTION
{
    int get(int no, MOTION_DATA **ppMotion);

    u32 field_0x00;     /* 0x00 */
    u32 m_Num;          /* 0x04 */
    u8 field_0x08[0x8]; /* 0x08 */
    int m_Offset[1];    /* 0x10 from here on */
};

/* A model with its texture and its motions. GUESS: all names */
struct EMD_MODEL
{
    int getModel(int no, const SCR_HEADER **ppModel, u32 **ppTexture);
    int getMotion(int no, MOTION_DATA **ppMotion);

    u32 field_0x00;      /* 0x00 */
    int m_ModelOffset;   /* 0x04 from here on, like the two below */
    int m_TextureOffset; /* 0x08 */
    int m_MotionOffset;  /* 0x0C */
};

/* GUESS: all names */
struct EMD_FILE
{
    int get(int no, EMD_MODEL **ppModel);

    int m_Magic;        /* 0x00 EMD_MAGIC */
    u32 m_Num;          /* 0x04 */
    u8 field_0x08[0x8]; /* 0x08 */
    int m_Offset[1];    /* 0x10 from here on */
};

/* The files with the models of the effects and their motions. GUESS: the name of the class, no type information names it */
class cEspModel
{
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

void getEffTypeString(char *, eEffDataType);
void KillEffect(eEffDataType, eEffId, eEspEraseMode);
void KillEffect(const cObj *, int, eEspEraseMode);
/* GUESS: the names of the three and of the second VanishEffect */
void KillEffectOfType(eEffDataType type, int mode); /* mode: eEspEraseMode */
void KillEffectOfFlag(int flag, int mode); /* of tagEFF_PARAM::m_Flag */
void KillScenarioEffect();
void resetEspPacket(); /* GUESS: the name */
void VanishEffect(cObj *pOwner, int ownerId, int mode, u8 frame);
void VanishEffect(eEffDataType, eEffId, eEspEraseMode, u8, bool);
int SetEffect(eEffDataType, eEffId, cObj *, tagEFF_PARAM *, int, cObj *);
int SetEffectPos(eEffDataType, eEffId, cObj *, const cVec &, f32, int);
int SetEffectParts(eEffDataType, eEffId, cObj *, int, f32, f32, f32, f32, int);

#endif
