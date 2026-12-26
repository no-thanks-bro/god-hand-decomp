#ifndef ESPSYS_H
#define ESPSYS_H

#include "types.h"
#include "vec.h"

struct SCR_HEADER;
struct MOTION_DATA;
struct ESP_CONTROL;
class cObj;


enum eEffDataType
{
    eEffDataType_0,
    eEffDataType_1,
    eEffDataType_6 = 6,
    eEffDataType_58 = 0x58,
    eEffDataType_Om1f = 0x177,
    eEffDataType_Ome9 = 0x241,
    eEffDataType_Ol00 = 0x258,
    eEffDataType_Ol01 = 0x259,
    eEffDataType_Ol02 = 0x25A,
    eEffDataType_Ol25 = 0x27D
};

enum eEffId
{
    eEffId_0,
    eEffId_1,
    eEffId_2 = 2,
    eEffId_3 = 3,
    eEffId_4 = 4,
    eEffId_5 = 5,
    eEffId_7 = 7,
    eEffId_0B = 0x0B,
    eEffId_0C = 0x0C,
    eEffId_0D = 0x0D,
    eEffId_0E = 0x0E,
    eEffId_0F = 0x0F,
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
    eEspEraseMode_0,
    eEspEraseMode_2 = 2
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
        : m_Scale(1.0f, 1.0f, 1.0f), m_Color(1.0f, 1.0f, 1.0f, 1.0f), field_0x40(1.0f), field_0x44(0), m_Flag(0), m_PartsNo(-1), field_0x4d(0),
          m_TargetPartsNo(0), field_0x4f(0xFF), m_pTarget(0), m_EndFrame(0), field_0x72(0), m_Group(0), m_pControl(0) {
    }

    cVec m_Scale;       /* 0x00 */
    cVec m_Rot;         /* 0x10 */
    cVec m_Trans;       /* 0x20 */
    ESP_COLOR m_Color;  /* 0x30 */
    f32 field_0x40;     /* 0x40 */
    int field_0x44;     /* 0x44 */
    int m_Flag;         /* 0x48 eFlag */
    s8 m_PartsNo;       /* 0x4C -1: the one of the data, -4: no parent */
    u8 field_0x4d;      /* 0x4D */
    u8 m_TargetPartsNo; /* 0x4E part of m_pTarget */
    u8 field_0x4f;      /* 0x4F */
    cObj *m_pTarget;    /* 0x50 an object that the effect flies to or reaches to, may be 0 */
    cVec m_TargetPos;   /* 0x60 place on m_TargetPartsNo */
    u16 m_EndFrame;     /* 0x70 of the emitter, 0: no end */
    u16 field_0x72;     /* 0x72 */
    u8 m_Group;         /* 0x74 only data of this EST_DATA::m_Group */
    ESP_CONTROL *m_pControl; /* 0x78 may be 0 */
    /* size 0x80 */

    enum eFlag
    {
        FLAG_EVENT = 2,    /* made in an event, KillEventEsp removes it */
        FLAG_EVENT_OBJ = 8, /* the object is looked for by EST_DATA::m_EventObjId */
        FLAG_LINKED_PARTS = 0x80 /* a strip ends at cParts::m_pLinked */
    };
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
    int getEffT32Addr(eEffDataType, int);

    int field_0x00;          /* 0x000 */
    void *field_0x04;        /* 0x004 ? */
    void *field_0x08;        /* 0x008 ? */
    int field_0x0c;          /* 0x00C */
    int field_0x10;          /* 0x010 */
    int field_0x14;          /* 0x014 ? */
    int field_0x18;          /* 0x018 ? */
    u8 field_0x1c[992];      /* 0x01C ?: 62 of 0x10 bytes, int first in each */
    u8 field_0x3fc[0x4];     /* 0x3FC */
    SCR_HEADER *field_0x400; /* 0x400 ? */
    SCR_HEADER *field_0x404; /* 0x404 ? */
    int field_0x408;         /* 0x408 */
    int field_0x40c;         /* 0x40C */
    int field_0x410;         /* 0x410 ? */
    int field_0x414;         /* 0x414 */
    int field_0x418;         /* 0x418 ? */
    u8 field_0x41c;          /* 0x41C */
    u8 field_0x41d[0x3];     /* 0x41D */
    f32 m_SpeedRate;         /* 0x420 how fast the effects move, 1: as usual */
    /* 0x424: virtual table */
    /* size 0x428 */
};

extern espSys EspSys;

/* The files with the models of the effects and their motions. GUESS: the name of the class, no type information names it */
class cEspModel
{
public:
    enum
    {
        MODEL_NUM = 64,
        FILE_NUM = 1250
    };

    /* 0: it is not there */
    int getModel(int no, const SCR_HEADER **ppModel, u32 *pTexture); /* GUESS: what the last one is, for cModel::setupModel */
    int getMotion(int no, int motionNo, MOTION_DATA **ppMotion);

    void *m_pModel[MODEL_NUM]; /* 0x000 */
    void *m_pFile[FILE_NUM];   /* 0x100 by eEffDataType, each begins with "EMD" */
    /* size 0x1488 */
};

extern cEspModel EspModel;

void getEffTypeString(char *, eEffDataType);
void KillEffect(eEffDataType, eEffId, eEspEraseMode);
void KillEffect(const cObj *, int, eEspEraseMode);
void VanishEffect(eEffDataType, eEffId, eEspEraseMode, u8, bool);
int SetEffect(eEffDataType, eEffId, cObj *, tagEFF_PARAM *, int, cObj *);
void SetEffectPos(eEffDataType, eEffId, cObj *, const cVec &, f32, int);
void SetEffectParts(eEffDataType, eEffId, cObj *, int, f32, f32, f32, f32, int);

#endif
