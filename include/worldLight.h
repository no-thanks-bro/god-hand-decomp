/* The lights of a room. */
#ifndef WORLDLIGHT_H
#define WORLDLIGHT_H

#include "types.h"
#include "cObj.h"
#include "vec.h"

/* one light */
struct LIGHT_DATA_TBL {
    enum eFlag {
        FLAG_PARTS = 0x40000,        /* GUESS: it goes round a part of m_pObj */
        FLAG_0x00100000 = 0x100000,
        FLAG_0x01000000 = 0x1000000, /* ? always together with the next one */
        FLAG_OFFSET = 0x4000000,     /* GUESS: m_Pos counts from m_pObj */
        FLAG_0x08000000 = 0x8000000,
        FLAG_0x10000000 = 0x10000000,
        FLAG_0x20000000 = 0x20000000,
        FLAG_0x40000000 = 0x40000000,
        FLAG_0x80000000 = 0x80000000
    };

    u16 m_Type;         /* 0x00 ? */
    u16 m_DelCode;      /* 0x02 with m_pObj for cWorldLight::Del_LightData, never 0 */
    int field_0x04;     /* 0x04 ? */
    cVec m_Pos;         /* 0x10 */
    cVec field_0x20;    /* 0x20 ? */
    cVec m_Color;       /* 0x30 1.0f is the full colour */
    f32 field_0x40;     /* 0x40 ? */
    f32 field_0x44;     /* 0x44 ? */
    f32 field_0x48;     /* 0x48 ? */
    u32 field_0x4c[2];  /* 0x4C ? */
    cObj *m_pObj;       /* 0x54 the object it belongs to, may be 0 */
    u32 m_Flag;         /* 0x58 eFlag */
    u16 field_0x5c;     /* 0x5C from F32toF16 */
    s16 field_0x5e;     /* 0x5E in hundredths */
    u8 field_0x60;      /* 0x60 ? */
    s8 field_0x61;      /* 0x61 in hundredths */
    u16 field_0x62;     /* 0x62 from F32toF16 */
    /* size 0x70 */
};

/* the light on the objects in one part of a room */
struct OBJ_LIGHT_DATA {
    u8 field_0x00[0x10]; /* 0x00 */
    f32 m_Color[4];      /* 0x10 */
    u8 field_0x20[0x60]; /* 0x20 */
};

class cWorldLight {
public:
    enum { LIGHT_NUM = 256, OBJ_LIGHT_NUM = 32 };

    void roomInit();
    void roomExit();
    void Move();
    void Light_curent_set(u32);
    void Light_curent_set2(u32);
    void Gaibu_set_off();
    LIGHT_DATA_TBL *Get_LightData2(u16 delCode, u32 obj); /* 0: there is none */
    int Set_LightData(LIGHT_DATA_TBL *pLight);            /* 0: there is no place left */
    void Del_LightData(u16 delCode, u32 obj);
    void Init_SatanLight(cObj *pObj);
    u16 getFreeDelCode(); /* 0: all are used */

    u8 m_BgR;                              /* 0x00 the colour behind the picture */
    u8 m_BgG;                              /* 0x01 */
    u8 m_BgB;                              /* 0x02 */
    u8 field_0x03[0x3D];                   /* 0x03 */
    f32 m_ObjColor[4];                     /* 0x40 GUESS: the name; the light on the objects */
    u8 field_0x50[0x28];                   /* 0x50 */
    int m_LightNum;                        /* 0x78 */
    LIGHT_DATA_TBL m_LightTbl[LIGHT_NUM]; /* 0x80 */
    u8 field_0x7080[0xEC80];               /* 0x7080 */
    OBJ_LIGHT_DATA m_ObjLight[OBJ_LIGHT_NUM]; /* 0x15D00 GUESS: the names; those of the room */
};

extern cWorldLight World_light_work;

#endif
