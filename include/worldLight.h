/* The lights of a room. */
#ifndef WORLDLIGHT_H
#define WORLDLIGHT_H

#include "types.h"
#include "cArea.h"
#include "cObj.h"
#include "string.h"
#include "vec.h"

/* one light */
struct LIGHT_DATA_TBL {
    enum eFlag {
        FLAG_PARTS = 0x40000,        /* GUESS: it goes round a part of m_pObj */
        FLAG_EVENT = 0x80000,        /* only for this cut of a scene */
        FLAG_ANIM = 0x100000,        /* m_AnimType counts */
        FLAG_SHADOW = 0x200000,      /* GUESS: only for m_ShadowDir */
        FLAG_HIGHLIGHT = 0x400000,   /* GUESS: only for m_HighlightDir */
        FLAG_EL = 0x800000,          /* it shines on the objects with this cModel::m_IdFlag, so do the last four */
        FLAG_CAMERA = 0x1000000,     /* with the next one: m_Pos turns with the camera */
        FLAG_AREA = 0x2000000,       /* weaker by cWorldLight::getAreaRate */
        FLAG_OFFSET = 0x4000000,     /* GUESS: m_Pos counts from m_pObj */
        FLAG_ALWAYS = 0x8000000,     /* comes before all others */
        FLAG_EF = 0x10000000,
        FLAG_OM = 0x20000000,
        FLAG_EM = 0x40000000,
        FLAG_PL = 0x80000000
    };

    /* GUESS: the names */
    enum eAnimType {
        ANIM_STEADY = 0,
        ANIM_FLICKER = 1
    };

    /* the numbers of these bits */
    enum {
        BIT_EVENT = 19,
        BIT_ANIM = 20,
        BIT_SHADOW = 21,
        BIT_HIGHLIGHT = 22,
        BIT_EL = 23,
        BIT_OFFSET = 26,
        BIT_EF = 28,
        BIT_OM = 29,
        BIT_EM = 30,
        BIT_PL = 31
    };

    enum {
        TYPE_DIR = 0,    /* m_Dir is the direction, but the distance counts */
        TYPE_POINT = 1,
        TYPE_SUN = 2,    /* the same everywhere */
        TYPE_OFF = 3,    /* GUESS: it is there and does not shine */
        TYPE_NONE = 0xFF
    };

    /* m_Area */
    enum {
        AREA_NO,  /* only for objects with this cModel::m_LightAreaNo; with FLAG_OFFSET the part of the player that it hangs on */
        AREA_ALL, /* not 0: AREA_NO does not count */
        AREA_NUM
    };

    void setType(const int &type) { m_Type = type; } /* GUESS: the name, and where it is used */

    u16 m_Type;           /* 0x00 ? */
    u16 m_DelCode;        /* 0x02 with m_pObj for cWorldLight::Del_LightData, never 0 */
    int m_Time;           /* 0x04 frames until it goes out, 0: it stays */
    cVec m_Pos;           /* 0x10 */
    cVec m_Dir;           /* 0x20 TYPE_DIR, TYPE_SUN */
    cVec m_Color;         /* 0x30 1.0f is the full colour */
    f32 m_AttenSq;        /* 0x40 power: 1 / (square of the distance * m_AttenSq + distance * m_Atten) + m_PowerAdd */
    f32 m_Atten;          /* 0x44 */
    f32 m_PowerAdd;       /* 0x48 */
    int m_Area[AREA_NUM]; /* 0x4C AREA_... */
    cParts *m_pObj;       /* 0x54 the object it belongs to, or one of its parts, may be 0 */
    u32 m_Flag;           /* 0x58 eFlag */
    u16 m_AnimAng;        /* 0x5C LIGHT_ANIM::m_Ang, from F32toF16 */
    u16 m_AnimDark;       /* 0x5E LIGHT_ANIM::m_Dark in hundredths */
    u8 m_AnimType;        /* 0x60 eAnimType */
    u8 m_AnimDarkRand;    /* 0x61 ANIM_FLICKER: in hundredths, so much is added to m_AnimDark at random */
    u16 m_AnimAngRand;    /* 0x62 ANIM_FLICKER: from F32toF16, the same for m_AnimAng */
    /* size 0x70 */
};

/* how a light moves on its own. GUESS: the names */
struct LIGHT_ANIM {
    f32 m_AngTo;    /* 0x00 GUESS: an angle in degrees */
    f32 m_Ang;      /* 0x04 */
    f32 m_DarkTo;   /* 0x08 ANIM_FLICKER: m_Dark goes towards it */
    f32 m_Dark;     /* 0x0C how much darker the light gets with each turn */
    u8 m_Turn;      /* 0x10 it goes on by m_Ang in each frame, 256 is a full turn */
    u8 field_0x11;  /* 0x11 */
    u8 m_Time;      /* 0x12 frames until the next change at random */
    /* size 0x14 */
};

/* the light in one part of a room: cWorldLight::Light_curent_set copies it to the members with the same names */
struct ROOM_LIGHT_DATA {
    cVec m_ScrColor;           /* 0x00 */
    cVec m_ObjColor;           /* 0x10 */
    cVec m_AddColor;           /* 0x20 */
    u8 m_BgR;                  /* 0x30 */
    u8 m_BgG;                  /* 0x31 */
    u8 m_BgB;                  /* 0x32 */
    u8 m_BgA;                  /* 0x33 */
    u8 m_R1;                   /* 0x34 */
    u8 m_G1;                   /* 0x35 */
    u8 m_B1;                   /* 0x36 */
    u8 m_A1;                   /* 0x37 */
    u8 m_R2;                   /* 0x38 */
    u8 m_G2;                   /* 0x39 */
    u8 m_B2;                   /* 0x3A */
    u8 m_A2;                   /* 0x3B */
    u8 m_R3;                   /* 0x3C */
    u8 m_G3;                   /* 0x3D */
    u8 m_B3;                   /* 0x3E */
    u8 m_A3;                   /* 0x3F */
    f32 m_Near1;               /* 0x40 */
    f32 m_Far1;                /* 0x44 */
    f32 m_Near2;               /* 0x48 */
    f32 m_Far2;                /* 0x4C */
    f32 m_Near3;               /* 0x50 */
    f32 m_Far3;                /* 0x54 */
    u8 m_R4;                   /* 0x58 */
    u8 m_G4;                   /* 0x59 */
    u8 m_B4;                   /* 0x5A */
    u8 m_A4;                   /* 0x5B */
    f32 m_Near4;               /* 0x5C */
    f32 m_Far4;                /* 0x60 */
    u8 m_R5;                   /* 0x64 */
    u8 m_G5;                   /* 0x65 */
    u8 m_B5;                   /* 0x66 */
    u8 m_A5;                   /* 0x67 */
    f32 m_Near5;               /* 0x68 */
    f32 m_Far5;                /* 0x6C */
    int m_LightNum;            /* 0x70 */
    LIGHT_DATA_TBL *m_pLight;  /* 0x74 m_LightNum of them in RoomHeap */
    /* size 0x80 */
};

/* the fog in the areas of a room. GUESS: the names */
struct LIGHT_FOG {
    u8 m_R;       /* 0x0 */
    u8 m_G;       /* 0x1 */
    u8 m_B;       /* 0x2 */
    f32 m_Near;   /* 0x4 */
    f32 m_Far;    /* 0x8 */
    u32 m_AreaNo; /* 0xC LIGHT_AREA::m_No of the areas with it */
};

struct LIGHT_FOG_TBL {
    u32 m_Num;           /* 0x000 */
    LIGHT_FOG m_Fog[16]; /* 0x004 */
    /* size 0x104 */
};

/* one area of the file "FAR", the fog, or "LAR", the light on the objects. GUESS: the names */
struct LIGHT_AREA {
    u8 field_0x00[2];    /* 0x00 */
    u8 m_No;             /* 0x02 never 0 */
    f32 m_Rate;          /* 0x04 */
    u8 field_0x08[0x18]; /* 0x08 */
    cArea m_Area;        /* 0x20 */
    /* size 0x50 */
};

struct LIGHT_AREA_TBL {
    u32 m_Num;            /* 0x00 */
    u8 field_0x04[0xC];   /* 0x04 */
    LIGHT_AREA m_Area[1]; /* 0x10 m_Num of them */
};

/* the file "LI3" of a room, as LightData_Load() takes it apart */
struct LIGHT_1ROOM_SAVE_DATA {
    enum { LIGHT_NUM = 8, DATA_SIZE = 0x70 }; /* GUESS: DATA_SIZE, so much of each m_Light comes from the file */

    char m_Mark[4];                     /* 0x000 "LI33" */
    ROOM_LIGHT_DATA m_Light[LIGHT_NUM]; /* 0x010 */
    LIGHT_FOG_TBL *m_pFog[LIGHT_NUM];   /* 0x410 in the file */
    /* size 0x430 */
};

/* The light that is on. GUESS: the name; the game only shows that all of this is copied as one */
struct LIGHT_WORK {
    enum { LIGHT_NUM = 256, ANIM_NUM = 48 };

    LIGHT_WORK &operator=(LIGHT_WORK &o); /* all of it */

    u8 m_BgR;                             /* 0x00 the colour behind the picture */
    u8 m_BgG;                             /* 0x01 */
    u8 m_BgB;                             /* 0x02 */
    u8 m_BgA;                             /* 0x03 */
    u8 m_R1;                              /* 0x04 GUESS: the names; five colours, each with a range */
    u8 m_G1;                              /* 0x05 */
    u8 m_B1;                              /* 0x06 */
    u8 m_A1;                              /* 0x07 */
    u8 m_R2;                              /* 0x08 */
    u8 m_G2;                              /* 0x09 */
    u8 m_B2;                              /* 0x0A */
    u8 m_A2;                              /* 0x0B */
    u8 m_R3;                              /* 0x0C */
    u8 m_G3;                              /* 0x0D */
    u8 m_B3;                              /* 0x0E */
    u8 m_A3;                              /* 0x0F */
    f32 m_Near1;                          /* 0x10 */
    f32 m_Far1;                           /* 0x14 */
    f32 m_Near2;                          /* 0x18 */
    f32 m_Far2;                           /* 0x1C */
    f32 m_Near3;                          /* 0x20 */
    f32 m_Far3;                           /* 0x24 */
    cVec m_ScrColor;                      /* 0x30 GUESS: the name; the light on the scenery */
    cVec m_ObjColor;                      /* 0x40 GUESS: the name; the light on the objects */
    cVec m_AddColor;                      /* 0x50 GUESS: the name */
    u8 m_R4;                              /* 0x60 */
    u8 m_G4;                              /* 0x61 */
    u8 m_B4;                              /* 0x62 */
    u8 m_A4;                              /* 0x63 */
    f32 m_Near4;                          /* 0x64 */
    f32 m_Far4;                           /* 0x68 */
    u8 m_R5;                              /* 0x6C */
    u8 m_G5;                              /* 0x6D */
    u8 m_B5;                              /* 0x6E */
    u8 m_A5;                              /* 0x6F */
    f32 m_Near5;                          /* 0x70 */
    f32 m_Far5;                           /* 0x74 */
    int m_LightNum;                       /* 0x78 */
    LIGHT_DATA_TBL m_LightTbl[LIGHT_NUM]; /* 0x0080 */
    LIGHT_ANIM m_Anim[ANIM_NUM];          /* 0x7080 of the first lights */
    int field_0x7440;                     /* 0x7440 */
    /* size 0x7450 */
};

/* GUESS: the base class */
class cWorldLight : public LIGHT_WORK {
public:
    /* bits of m_Flag */
    enum {
        FLAG_CHANGE = 0x10,    /* the light of m_NextNo comes up */
        FLAG_0x00000020 = 0x20
    };
    enum { AREA_NONE = 0xFF };

    cWorldLight();
    void roomInit();
    void roomExit();
    void Move();
    ROOM_LIGHT_DATA *Light_curent_set(u32 no);  /* the light of the room no from now on */
    ROOM_LIGHT_DATA *Light_curent_set2(u32 no); /* only its single lights */
    /* GUESS: the names of all functions from here on that a comment does not describe otherwise */
    /* the same with m_LightDir and m_LightColor */
    void setLightMatrix(cModel *pModel, cMatrix &light, cMatrix &color, const cVec &pos, cVec &rate, u8 areaNo);
    void setLightColor(cMatrix &light, cMatrix &color, const cVec &pos, const cVec &rate);
    void getFogColor(cVec *pFog, u64 *pColor, f32 depth); /* pFog[1].w: 255 without fog, 0 all fog */
    void getFogRate(cVec *pFog, u64 *pColor);             /* the same for a depth of 0, and how much it is less for each unit */
    void saveCurrent(ROOM_LIGHT_DATA *pRoom, cWorldLight *pWork);
    ROOM_LIGHT_DATA *setCurrentColor(u32 no);   /* only the colours */
    void changeColor(u32 no, f32 rate);         /* the colours go towards those of the room no */
    void Gaibu_set_off();
    void startChange(u32 no, s16 time);         /* to the light of the room no in so many frames */
    LIGHT_FOG *getFog();                        /* where the player is, 0: none of its own */
    int getLightNum();
    LIGHT_DATA_TBL *getLight(int no);
    LIGHT_ANIM *getAnim(int no);
    LIGHT_DATA_TBL *Get_LightData2(u16 delCode, u32 obj); /* 0: there is none */
    int Set_LightData(LIGHT_DATA_TBL *pLight);            /* 0: there is no place left */
    void Del_LightData(u16 delCode, u32 obj);
    f32 getAreaRate(int no);                    /* m_Rate of the light area no */
    u16 getFreeDelCode();                       /* 0: all are used */
    /* the light on the player in a sub screen */
    void setSubScrLight();
    void resetSubScrLight();
    void Init_SatanLight(cObj *pObj);
    /* no lights at all */
    void clearLight() {
        m_LightNum = 0;
        memset(m_LightTbl, 0, sizeof(m_LightTbl));
        for (int i = 0; i < LIGHT_NUM; i++) {
            m_LightTbl[i].m_Type = LIGHT_DATA_TBL::TYPE_NONE;
        }
    }

    LIGHT_WORK field_0x7450;           /* 0x07450 */
    LIGHT_WORK m_Save;                 /* 0x0E8A0 the light of the room while a sub screen is open */
    LIGHT_1ROOM_SAVE_DATA m_RoomData;  /* 0x15CF0 */
    LIGHT_AREA_TBL *m_pFogArea;        /* 0x16120 */
    u32 m_FogAreaNo;                   /* 0x16124 the one with the player, 0: none */
    u32 m_FogAreaNoLast;               /* 0x16128 for which m_FogNo was found */
    u32 m_FogNo;                       /* 0x1612C */
    LIGHT_AREA_TBL *m_pObjArea;        /* 0x16130 */
    int field_0x16134[4];              /* 0x16134 ? [1] to [3]: 0xFF */
    int field_0x16144[3];              /* 0x16144 ? field_0x16134[1] to [3] of the last frame */
    f32 m_FogNear;                     /* 0x16150 the fog of this frame */
    f32 m_FogFar;                      /* 0x16154 */
    f32 m_FogR;                        /* 0x16158 0 to 255 */
    f32 m_FogG;                        /* 0x1615C */
    f32 m_FogB;                        /* 0x16160 */
    u8 field_0x16164[4];               /* 0x16164 */
    u8 m_NextNo;                       /* 0x16168 */
    f32 m_ChangeRate;                  /* 0x1616C 0 to 1 */
    u8 field_0x16170;                  /* 0x16170 */
    u8 field_0x16171[8];               /* 0x16171 0 to 7 */
    u8 field_0x16179[0x1B];            /* 0x16179 */
    int field_0x16194;                 /* 0x16194 */
    u8 field_0x16198[4];               /* 0x16198 */
    u8 field_0x1619c;                  /* 0x1619C */
    cVec m_LightDir[cModel::LIGHT_NUM];   /* 0x161A0 three lights that the characters always have */
    cVec m_LightColor[cModel::LIGHT_NUM]; /* 0x161D0 */
    cVec m_HighlightDir;               /* 0x16200 LIGHT_DATA_TBL::FLAG_HIGHLIGHT: the light on the meshes that shine */
    cVec m_HighlightColor;             /* 0x16210 */
    cVec m_ShadowDir;                  /* 0x16220 LIGHT_DATA_TBL::FLAG_SHADOW */
    cVec m_ShadowColor;                /* 0x16230 x: how dark the shadows are */
    cMatrix m_LightCameraMtx;          /* 0x16240 turns a light with the camera, in cModel::selectLight. GUESS: the name */
    s16 m_ChangeCount;                 /* 0x16280 */
    s16 m_ChangeTime;                  /* 0x16282 */
    u32 m_Flag;                        /* 0x16284 FLAG_CHANGE... */
    int m_CurrentNo;                   /* 0x16288 GUESS: the name; of m_RoomData.m_Light */
    /* size 0x16290 */
};

extern cWorldLight World_light_work;

#endif
