/* The lights of a room. */
#ifndef WORLDLIGHT_H
#define WORLDLIGHT_H

#include "types.h"
#include "cObj.h"
#include "string.h"
#include "vec.h"

/* one light */
struct LIGHT_DATA_TBL {
    enum eFlag {
        FLAG_PARTS = 0x40000,        /* GUESS: it goes round a part of m_pObj */
        FLAG_EVENT = 0x80000,        /* only for this cut of a scene */
        FLAG_0x00100000 = 0x100000,
        FLAG_0x00200000 = 0x200000,
        FLAG_0x00400000 = 0x400000,
        FLAG_0x00800000 = 0x800000,
        FLAG_0x01000000 = 0x1000000, /* ? always together with the next one */
        FLAG_OFFSET = 0x4000000,     /* GUESS: m_Pos counts from m_pObj */
        FLAG_0x08000000 = 0x8000000,
        FLAG_0x10000000 = 0x10000000,
        FLAG_0x20000000 = 0x20000000,
        FLAG_0x40000000 = 0x40000000,
        FLAG_0x80000000 = 0x80000000
    };

    enum { BIT_EVENT = 19 }; /* the number of FLAG_EVENT */

    enum {
        TYPE_OFF = 3,    /* GUESS: it is there and does not shine */
        TYPE_NONE = 0xFF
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

/* the light in one part of a room: cWorldLight::Light_curent_set copies it to the members with the same names */
struct ROOM_LIGHT_DATA {
    f32 m_ScrColor[4]; /* 0x00 */
    f32 m_ObjColor[4]; /* 0x10 */
    f32 m_AddColor[4]; /* 0x20 */
    u8 m_BgColor[4];   /* 0x30 */
    u8 m_Color1[4];    /* 0x34 */
    u8 m_Color2[4];    /* 0x38 */
    u8 m_Color3[4];    /* 0x3C */
    f32 m_Range1[2];   /* 0x40 */
    f32 m_Range2[2];   /* 0x48 */
    f32 m_Range3[2];   /* 0x50 */
    u8 m_Color4[4];    /* 0x58 */
    f32 m_Range4[2];   /* 0x5C */
    u8 m_Color5[4];    /* 0x64 */
    f32 m_Range5[2];   /* 0x68 */
    u8 field_0x70[4];  /* 0x70 */
    int m_LightNum;    /* 0x74 */
    u8 field_0x78[8];  /* 0x78 */
};

class cWorldLight {
public:
    enum { LIGHT_NUM = 256, ROOM_LIGHT_NUM = 10 };

    void roomInit();
    void roomExit();
    void Move();
    int Light_curent_set(u32);
    void Light_curent_set2(u32);
    void Gaibu_set_off();
    LIGHT_DATA_TBL *Get_LightData2(u16 delCode, u32 obj); /* 0: there is none */
    int Set_LightData(LIGHT_DATA_TBL *pLight);            /* 0: there is no place left */
    void Del_LightData(u16 delCode, u32 obj);
    void Init_SatanLight(cObj *pObj);
    /* GUESS: the name; no lights at all */
    void clearLight() {
        m_LightNum = 0;
        memset(m_LightTbl, 0, sizeof(m_LightTbl));
        for (int i = 0; i < LIGHT_NUM; i++) {
            m_LightTbl[i].m_Type = LIGHT_DATA_TBL::TYPE_NONE;
        }
    }
    LIGHT_DATA_TBL *getLight(int no) { return &m_LightTbl[no]; } /* GUESS: the name */
    u16 getFreeDelCode(); /* 0: all are used */

    u8 m_BgColor[4];                       /* 0x00 the colour behind the picture */
    u8 m_Color1[4];                        /* 0x04 GUESS: the names; five colours, each with a range */
    u8 m_Color2[4];                        /* 0x08 */
    u8 m_Color3[4];                        /* 0x0C */
    f32 m_Range1[2];                       /* 0x10 from, to */
    f32 m_Range2[2];                       /* 0x18 */
    f32 m_Range3[2];                       /* 0x20 */
    u8 field_0x28[0x8];                    /* 0x28 */
    f32 m_ScrColor[4];                     /* 0x30 GUESS: the name; the light on the scenery */
    f32 m_ObjColor[4];                     /* 0x40 GUESS: the name; the light on the objects */
    f32 m_AddColor[4];                     /* 0x50 GUESS: the name */
    u8 m_Color4[4];                        /* 0x60 */
    f32 m_Range4[2];                       /* 0x64 */
    u8 m_Color5[4];                        /* 0x6C */
    f32 m_Range5[2];                       /* 0x70 */
    int m_LightNum;                        /* 0x78 */
    LIGHT_DATA_TBL m_LightTbl[LIGHT_NUM]; /* 0x80 */
    u8 field_0x7080[0xEC80];               /* 0x7080 */
    ROOM_LIGHT_DATA m_RoomLight[ROOM_LIGHT_NUM]; /* 0x15D00 GUESS: the names */
    u8 field_0x16200[0x88];                /* 0x16200 */
    int m_CurrentNo;                       /* 0x16288 GUESS: the name; of m_RoomLight */
};

extern cWorldLight World_light_work;

#endif
