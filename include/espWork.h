#ifndef ESPWORK_H
#define ESPWORK_H

#include "Sys.h"
#include "bit.h"
#include "cNode.h"
#include "cObj.h"
#include "cOtManager.h"
#include "effEvent.h"
#include "espSys.h"
#include "libvu0.h"
#include "packet.h"
#include "types.h"
#include "vec.h"

/* bit: its value, not its number. GUESS: the name */
inline bool isFlagOn(u32 flag, u32 bit) { return (flag & bit) != 0; }

/* A value at a time; time: 0 to 1, the part of m_PatNum. GUESS: the names of both */
struct ESP_KEY {
    f32 time;
    f32 value;
};

struct ESP_COLOR_KEY {
    f32 time;
    f32 r;
    f32 g;
    f32 b;
};

/* so many times and values describe a change */
enum {
    ESP_KEY_NUM = 4
};

/* How the emitter of an effect moves. The times are parts of m_Frame, 0 to 1. GUESS: all names */
struct EST_EMITTER {
    u8 field_0x00[0x4];      /* 0x00 */
    int m_DetachFrame;       /* 0x04 then it leaves its parent, below 0: never */
    int m_Frame;             /* 0x08 how long the movement lasts, 0: the times do not count */
    f32 m_Rot[3];            /* 0x0C */
    f32 m_RotStart;          /* 0x18 from here on it turns by m_RotSpeed */
    f32 m_RotSpeed[3];       /* 0x1C */
    f32 m_RotKeepStart;      /* 0x28 from here on m_RotSpeed is multiplied by m_RotKeep */
    f32 m_RotKeep[3];        /* 0x2C */
    f32 m_TransStart;        /* 0x38 */
    f32 m_TransSpeed[3];     /* 0x3C along its own axes */
    f32 m_TransEnd;          /* 0x48 */
    f32 m_TransAccel[3];     /* 0x4C from m_TransStart to m_TransEnd */
    f32 m_TransKeepStart;    /* 0x58 */
    f32 m_TransKeep[3];      /* 0x5C */
    f32 m_OffsetStart;       /* 0x68 */
    f32 m_Offset[3];         /* 0x6C */
    f32 m_OffsetEnd;         /* 0x78 */
    f32 m_OffsetSpeed[3];    /* 0x7C from m_OffsetStart to m_OffsetEnd */
    f32 m_OffsetKeepStart;   /* 0x88 */
    f32 m_OffsetKeep[3];     /* 0x8C */
    f32 m_Dir[3];            /* 0x98 */
    f32 m_Speed;             /* 0xA4 along m_Dir */
    f32 m_SpeedKeep;         /* 0xA8 m_Speed is multiplied by it in each frame, 0: not */
    f32 m_Gravity;           /* 0xAC */
    /* espEmitter02: the effects stand on a circle */
    f32 m_Radius;            /* 0xB0 */
    f32 m_RadiusSpeed;       /* 0xB4 */
    f32 m_RadiusAccel;       /* 0xB8 */
    f32 m_RadiusLoss;        /* 0xBC the part of m_RadiusSpeed that is lost in each frame */
    f32 m_EndScale;          /* 0xC0 the size of the effects at the end, 0: it stays */
    u8 field_0xc4[0x20];     /* 0xC4 */
    u8 m_CircleAxis;         /* 0xE4 espEmitter02::eAxis */
    u8 field_0xe5[0xB];      /* 0xE5 */
    /* size 0xF0 */
};

/* One effect of the effect data. The rest of it is read by the class of the effect. */
struct EST_DATA {
    enum eFlag
    {
        FLAG_NO_DEPTH_TEST = 1,            /* espBase::FLAG_NO_DEPTH_TEST */
        FLAG_NO_DEPTH_WRITE = 8,      /* GUESS: the name */
        FLAG_ROT_RAND_Z = 0x10,
        FLAG_ROT_RAND_Y = 0x20,
        FLAG_ROT_RAND_X = 0x40,
        FLAG_MOVE = 0x80,             /* the emitter moves by itself, see EST_EMITTER */
        FLAG_DETACHED_POS = 0x100,
        FLAG_2D = 0x200,              /* the picture lies on the screen */
        FLAG_SCALE_KEY = 0x800,
        FLAG_PIC_RAND = 0x1000,       /* any of the pictures is the first one */
        FLAG_FLIP_T = 0x2000,
        FLAG_FLIP_S = 0x4000,
        FLAG_SQUARE = 0x8000,         /* as high as wide */
        FLAG_MAKE_RAND = 0x10000,     /* each second time, by chance, the emitter makes nothing */
        FLAG_FACE_CAMERA = 0x20000,
        FLAG_KEEP_ROT = 0x40000,
        FLAG_NO_CAMERA_ROT = 0x80000,
        FLAG_PIC_LOOP = 0x100000,
        FLAG_PIC = 0x200000,
        FLAG_FLIP_T_RAND = 0x400000,
        FLAG_FLIP_S_RAND = 0x800000,
        FLAG_ROT_SPEED_RAND = 0x1000000, /* turns to the left or to the right */
        FLAG_DIR_RAND_Z = 0x4000000,
        FLAG_DIR_RAND_Y = 0x8000000,
        FLAG_DIR_RAND_X = 0x10000000,
        FLAG_TRANS_RAND_Z = 0x20000000,
        FLAG_TRANS_RAND_Y = 0x40000000,
        FLAG_TRANS_RAND_X = (int)0x80000000
    };

    enum eFlag2
    {
        FLAG2_NOT_IN_AREA = 0x400,    /* only drawn while the player is not in the area for it, espSys::m_IsInArea */
        FLAG2_ONLY_IN_AREA = 0x800,   /* only drawn while the player is in it */
        FLAG2_WRITE_ALPHA = 0x1000,          /* GUESS: also the alpha of the picture is drawn */
        FLAG2_OWN_SPEED = 0x2000,     /* espSys::m_SpeedRate does not count */
        FLAG2_COLOR_START_RAND = 0x4000,
        FLAG2_END_WITH_STATE = 0x8000, /* like the next one. GUESS: how they differ is open */
        FLAG2_END_WITH_STATE2 = 0x40000, /* it ends when its object is defeated */
        FLAG2_OWN_ALPHA = 0x80000,
        FLAG2_ORBIT_DRIFT = 0x100000, /* the circle stays where it was left */
        FLAG2_ORBIT = 0x200000,       /* it moves on a circle around its path */
        FLAG2_PARTS_POS = 0x400000,   /* only the place comes from the part, the rotation from the object */
        FLAG2_SCREEN_POS = 0x800000,  /* with PARTS_SCREEN: the place is one on the screen already */
        FLAG2_SCREEN_SIZE = 0x1000000, /* espBase::FLAG_SCREEN_SIZE */
        FLAG2_LOOP_PAT = 0x2000000,
        FLAG2_STAY_PAT = 0x4000000,
        FLAG2_SUB_TIM2 = 0x8000000,   /* the second picture has its own texture, m_Tim2SubNo */
        FLAG2_SUB_ALPHA = 0x10000000, /* its alpha does not depend on the first one */
        FLAG2_SUB_COLOR = 0x20000000, /* its colour does not depend on the first one */
        FLAG2_SUB_BEHIND = 0x40000000, /* it is drawn before the first one */
        FLAG2_SUB = 0x80000000        /* there is a second picture around the first one, for example a glow */
    };

    /* the numbers of some bits of m_Flag, for flagTest */
    enum
    {
        BIT_NO_DEPTH_WRITE = 3,
        BIT_ROT_RAND_Z = 4,
        BIT_ROT_RAND_Y = 5,
        BIT_ROT_RAND_X = 6,
        BIT_MOVE = 7
    };

    /* m_RotType and m_TransType: what chance adds to the rotation and the place at the start. GUESS: the names */
    enum
    {
        ROT_TYPE_RANGE, /* one value from m_RotRand, the same for each axis that has its flag */
        ROT_TYPE_AXIS   /* for each axis its own, up to m_RotRand to both sides; the speed too, by m_RotSpeedRand */
    };
    enum
    {
        TRANS_TYPE_RANGE, /* for each axis that has its flag a value from m_TransRand */
        TRANS_TYPE_AXIS   /* for each axis up to its m_TransRand to both sides */
    };

    /* m_PartsNo: these stand for no part of the object. GUESS: the names */
    enum
    {
        PARTS_OBJ = -1,       /* the object itself */
        PARTS_OBJ_PARENT = -2, /* the same; the object is the parent like a part */
        PARTS_INVALID = -3,   /* no effect is made */
        PARTS_SCREEN = -4     /* no parent, the place is one on the screen */
    };

    int checkFlag(int flag) const { return m_Flag & flag; } /* flag: a value of eFlag. GUESS: the name */
    int checkFlag2(int flag) const { return m_Flag2 & flag; } /* flag: a value of eFlag2. GUESS: the name */
    u32 m_Flag;              /* 0x000 */
    int m_Flag2;             /* 0x004 */
    f32 m_WidthRate;         /* 0x008 */
    s16 m_PatNum;            /* 0x00C 0: no end */
    f32 m_PivotX;            /* 0x010 */
    f32 m_PivotY;            /* 0x014 */
    /* the size, by m_ScaleType. GUESS: the names of this and of all below up to m_ColorRand */
    f32 m_Scale[2];          /* 0x018 */
    f32 m_ScaleAdd[2];       /* 0x020 SCALE_TYPE_ADD: in each frame, a part of m_Scale; the others: how much m_Scale changes from one effect to the next */
    union {
        struct {
            f32 limit[2];    /* 0x028 a part of m_Scale */
            f32 randX[2];    /* 0x030 the smallest and the largest */
            f32 randY[2];    /* 0x038 */
        } m_ScaleLimit;      /* SCALE_TYPE_ADD */
        ESP_KEY m_ScaleKey[ESP_KEY_NUM]; /* 0x028 SCALE_TYPE_KEY */
        struct {
            f32 add[2];        /* 0x028 */
            f32 addKeep[2];    /* 0x030 */
            s16 swing[2];      /* 0x038 */
            s16 swingSpeed[2]; /* 0x03C */
        } m_ScaleSwing;      /* SCALE_TYPE_SWING */
    };
    f32 m_Rot[3];            /* 0x048 */
    f32 m_RotSpeed[3];       /* 0x054 */
    u8 field_0x60[0x4];      /* 0x060 */
    f32 m_RotRand[3];        /* 0x064 ROT_TYPE_RANGE: the smallest and the largest, for the axes of FLAG_ROT_RAND_X.. */
    f32 m_RotSpeedRand[3];   /* 0x070 */
    f32 m_Trans[3];          /* 0x07C */
    f32 m_TransRand[3];      /* 0x088 TRANS_TYPE_RANGE: the smallest and the largest, for the axes of FLAG_TRANS_RAND_X.. */
    /* the speed, by m_SpeedType */
    union {
        struct {
            f32 dir[3];      /* 0x094 */
            f32 speed;       /* 0x0A0 */
            f32 keep;        /* 0x0A4 */
            f32 gravity;     /* 0x0A8 */
            f32 dirRand;     /* 0x0AC */
            f32 speedRand;   /* 0x0B0 */
        } m_SpeedDir;        /* SPEED_TYPE_DIR */
        struct {
            f32 speed[3];    /* 0x094 */
            f32 randX;       /* 0x0A0 */
            f32 keep;        /* 0x0A4 */
            f32 randY;       /* 0x0A8 */
            f32 randZ;       /* 0x0AC */
            f32 accel[3];    /* 0x0B0 */
        } m_SpeedAxis;       /* SPEED_TYPE_AXIS */
    };
    s8 m_MakeNum;            /* 0x0BC so many effects the emitter makes at a time */
    u8 m_Interval;           /* 0x0BD frames between two times, 0: in each frame */
    s8 m_PartsNo;            /* 0x0BE a part of the object or PARTS_... */
    s8 m_DetachFrame;        /* 0x0BF */
    u16 m_StartFrame;        /* 0x0C0 the emitter begins */
    u16 m_LastFrame;         /* 0x0C2 and stops; 0: not */
    /* by m_ColorType */
    union {
        struct {
            ESP_KEY alpha[ESP_KEY_NUM];       /* 0x0C4 */
            ESP_COLOR_KEY color[ESP_KEY_NUM]; /* 0x0E4 */
        } m_ColorKey;               /* COLOR_TYPE_KEY */
        struct {
            f32 color[4];           /* 0x0C4 */
            f32 keep[4];            /* 0x0D4 */
            f32 field_0xe4[4];      /* 0x0E4 */
        } m_ColorFade;              /* COLOR_TYPE_FADE */
    };
    f32 m_ColorRand;         /* 0x124 this part of the colour is left to chance */
    u8 m_EmitterId;          /* 0x128 */
    u8 m_BlendId;            /* 0x129 */
    u8 m_Layer;              /* 0x12A espBase::m_Layer */
    u8 field_0x12b;          /* 0x12B */
    u8 m_PatCols;            /* 0x12C */
    u8 m_PatRows;            /* 0x12D */
    u8 m_Tim2No;             /* 0x12E */
    s8 m_PatPicNo;           /* 0x12F the first picture, below 0: 0 */
    u8 m_PicFrame;           /* 0x130 */
    u8 field_0x131[0x2];     /* 0x131 */
    u8 m_EspId;              /* 0x133 eEspId */
    u8 m_NearFade;           /* 0x134 */
    u8 m_FadeWidth;          /* 0x135 */
    u8 m_Group;              /* 0x136 */
    s8 m_IntervalAdd;        /* 0x137 m_Interval is so much longer at m_LastFrame */
    f32 m_DepthOffset;       /* 0x138 */
    f32 m_ParamF[12];        /* 0x13C the parameters: what they mean is up to the class of the effect */
    int m_ParamI[8];         /* 0x16C */
    s8 m_ParamB[12];         /* 0x18C some classes read them as u8 */
    EST_EMITTER m_Emitter;   /* 0x198 */
    u8 field_0x288[0x4];     /* 0x288 */
    s16 m_Tim2Type;          /* 0x28C eEffDataType */
    u8 m_RandSeed;           /* 0x28E 0: the effect looks different each time */
    u8 m_SpeedType;          /* 0x28F espBase::eSpeedType */
    u8 m_ScaleType;          /* 0x290 espBase::eScaleType */
    u8 m_TransType;          /* 0x291 TRANS_TYPE_... */
    u8 m_RotType;            /* 0x292 ROT_TYPE_... */
    u8 m_ColorType;          /* 0x293 espBase::eColorType */
    u8 m_SubFlick;           /* 0x294 how much the size of the second picture changes */
    u8 m_SubFlickSpeed;      /* 0x295 0: not at all */
    u8 m_SubBlendId;         /* 0x296 m_BlendId of the second picture */
    u8 m_Tim2SubNo;          /* 0x297 */
    u8 m_SubColor[4];        /* 0x298 its colour and alpha; alpha 0 stands for 255 */
    f32 m_SubScale;          /* 0x29C so much larger it is, in twentieths */
    u32 m_EventObjId;        /* 0x2A0 for getEventObjPtr */
    /* FLAG2_ORBIT. GUESS: all names */
    f32 m_OrbitSize[3];      /* 0x2A4 */
    s8 m_OrbitSpeed[3];      /* 0x2B0 */
    s8 m_OrbitAng;           /* 0x2B3 in hundredths of half a turn */
    s8 m_OrbitSpeedGrow;     /* 0x2B4 in thousandths, like the two below */
    s8 m_OrbitGrow;          /* 0x2B5 */
    s16 m_OrbitAdd;          /* 0x2B6 */
    s8 m_OrbitAngRand;       /* 0x2B8 */
    s8 m_OrbitScaleRand;     /* 0x2B9 */
    s8 m_OrbitSpeedRand;     /* 0x2BA */
    f32 m_OrbitSpeedRate;    /* 0x2BC */
    u32 m_FadeStart;         /* 0x2C0 COLOR_TYPE_FADE: until this picture it comes, */
    u32 m_FadeStay;          /* 0x2C4 so long it stays, then it goes */
    u8 field_0x2c8;          /* 0x2C8 */
    s8 m_PicNum;             /* 0x2C9 0 or less: all */
    u16 m_FarFade;           /* 0x2CA */
    u8 field_0x2cc[0x24];    /* 0x2CC */
    /* size 0x2F0 */
};

enum eEspId {
    eEspId_0
};

class cObj;
struct tagEFF_PARAM;
struct PACKET_REG;
struct ESP_CONTROL;

/* What an effect checks of each corner before it is drawn. GUESS: all names */
enum {
    ESP_CLIP_MARGIN = 0x400 /* a corner may lie so many pixels outside of the picture; a triangle with one farther away is left out */
};
/* for a strip of triangles: a bit for each of the last three corners, moved on by one with each new corner */
enum {
    ESP_OUT_NEWEST = 1,
    ESP_OUT_ANY = 7 /* the triangle that the newest corner completes is left out */
};

/* With this the owner of an effect changes it while it is there. GUESS: all names */
struct ESP_CONTROL {
    enum {
        MAGIC = 0xCDCDCDCD
    };

    /* m_Flag */
    enum {
        FLAG_SCALE = 1, /* m_Scale counts */
        BIT_ALPHA = 1   /* the number of the bit for m_Alpha */
    };

    int isValid(); /* 1: m_Magic is right */

    u32 m_Magic;         /* 0x00 MAGIC */
    f32 m_Scale;         /* 0x04 only with FLAG_SCALE */
    f32 m_Alpha;         /* 0x08 only with BIT_ALPHA */
    cObj *m_pObj;        /* 0x0C */
    int m_Flag;          /* 0x10 */
};

class espWork : public cNode {
public:
    espWork();
    virtual ~espWork();
    virtual int setup(tagEFF_PARAM *pParam); /* 0: it is not made */
    virtual void Move();
    virtual void update();
    virtual void Trans();
    virtual void vanish(int frame); /* gets fainter and is gone after so many frames */
    virtual void setEndFrame(int frame, int mode);
    void kill();
    /* size 0x100 */
};

/* in a function of espBase: it moves slower or faster with the speed of the game. GUESS: the name */
#define ESP_IS_SCALED ((!(m_pEst->m_Flag2 & EST_DATA::FLAG2_OWN_SPEED) && isFlagOn(m_Flag, FLAG_SPEED_RATE)) || bitCkTop(Sys.m_Flag5e4, cSys::FLAG5E4_SLOW))

class espBase : public espWork {
public:
    enum eFlag
    {
        FLAG_SPEED_RATE = 0x100,   /* moves with espSys::m_SpeedRate, see scaleSpeed */
        FLAG_SCREEN_SIZE = 0x200,  /* its size is one on the screen, the same at each distance. GUESS: the name */
        FLAG_LOOP_PAT = 0x400,     /* m_PatNo begins again at 0 */
        FLAG_STAY_PAT = 0x800,     /* m_PatNo stays at the last one */
        FLAG_NO_DEPTH_TEST = 0x1000, /* also what stands in front does not hide it. GUESS: the names of these three */
        FLAG_OT_2 = 0x2000,        /* drawn at the place 2 of the list OT_TYPE_3, with the next one at 1 */
        FLAG_OT_5 = 0x4000,        /* at the place 5 */
        FLAG_DETACHED = 0x8000,    /* has left its parent */
        FLAG_DETACHED_POS = 0x100000, /* GUESS: the name; m_Speed is not turned when it leaves its parent */
        FLAG_NO_DEPTH_WRITE = 0x80000, /* GUESS: the name */
        FLAG_SCALE_KEY = 0x400000,    /* like SCALE_TYPE_KEY */
        FLAG_STOP = 0x10000,       /* does not move */
        FLAG_HIDE = 0x800000,      /* is not drawn */
        FLAG_DEPTH = 0x1000000,    /* GUESS: a strip without it lies in front of everything */
        FLAG_PIC_LOOP = 0x2000000, /* the pictures begin again */
        FLAG_PIC = 0x4000000,      /* the picture in the texture changes */
        FLAG_FLIP_T = 0x8000000,   /* the picture of a strip lies the other way round */
        FLAG_FLIP_S = 0x10000000,
        FLAG_FACE_CAMERA = 0x20000000,  /* with the two below: always faces the camera. GUESS: the names of this one and the last one */
        FLAG_KEEP_ROT = 0x40000000,     /* keeps its own rotation when it leaves its parent */
        FLAG_CAMERA_ROT = (int)0x80000000 /* turns with the camera */
    };

    enum
    {
        BIT_OWN_ALPHA = 7,    /* the numbers of two bits of m_Flag, for isFlag: does not fade with its object */
        BIT_SPEED_RATE = 8    /* FLAG_SPEED_RATE */
    };

    /* m_Layer from here on: in front of the picture, drawn with what the cockpit has. GUESS: the names */
    enum
    {
        LAYER_COCKPIT = 3,
        LAYER_COCKPIT_TOP = 4
    };

    /* m_BlendId: how the picture is mixed with what stands behind it; ..._FULL: its alpha does not count.
       GUESS: the names */
    enum eBlend
    {
        BLEND_NORMAL = 0,
        BLEND_ADD = 1,
        BLEND_INVERT_FULL = 2, /* what stands behind it without the picture, nothing else stays */
        BLEND_INVERT = 3,
        BLEND_BRIGHTEN = 4,    /* what stands behind it gets brighter by the alpha, the colour does not count */
        BLEND_ADD_FULL = 5,
        BLEND_COVER_ADD = 6,   /* the whole colour and a part of what stands behind it */
        BLEND_DARKEN = 7,      /* the other way round than BLEND_BRIGHTEN */
        BLEND_DIFF_FULL = 8,   /* the picture without what stands behind it */
        BLEND_SUB = 9,
        BLEND_COVER_SUB = 10
    };

    /* the same for the effects with a model (esp20, esp25), which count in another way */
    enum eModelBlend
    {
        MODEL_BLEND_NORMAL = 0,
        MODEL_BLEND_ADD = 1,
        MODEL_BLEND_INVERT_FULL = 2,
        MODEL_BLEND_INVERT = 3,
        MODEL_BLEND_ADD_FULL = 4,
        MODEL_BLEND_DIFF_FULL = 5,
        MODEL_BLEND_COVER_ADD = 6,
        MODEL_BLEND_SUB = 7,
        MODEL_BLEND_COVER_SUB = 8
    };

    enum eScaleType
    {
        SCALE_TYPE_ADD,
        SCALE_TYPE_KEY,
        SCALE_TYPE_SWING
    };

    enum eColorType
    {
        COLOR_TYPE_KEY,
        COLOR_TYPE_FADE
    };

    enum eSpeedType /* GUESS: the names */
    {
        SPEED_TYPE_DIR,  /* a direction and how fast, EST_DATA::m_SpeedDir */
        SPEED_TYPE_AXIS, /* a speed for each axis, m_SpeedAxis; m_Accel turns with the parent, too */
        SPEED_TYPE_NUM
    };

    /* m_ColorFlag */
    enum
    {
        COLOR_FLAG_TINT = 1 /* m_Tint counts */
    };

    espBase();
    virtual ~espBase();
    virtual void Move();
    virtual int setup(tagEFF_PARAM *pParam); /* 0: it is not made */
    virtual void update();
    virtual void Trans();
    virtual void vanish(int frame); /* gets fainter and is gone after so many frames */
    virtual void setEndFrame(int frame, int mode);
    virtual void vfunc_08();
    virtual int stepPattern(); /* 1: it has ended */
    virtual void leaveParent(); /* return type ? */
    /* GUESS: the names of the five */
    virtual void stepPic();
    virtual void stepScale();
    virtual void stepRot();
    virtual void stepPos();
    virtual void stepSpeed(); /* m_SpeedKeep */
    virtual void draw(); /* return type ? */

    int calcCorner(sceVu0IVECTOR *pCorner);     /* the four corners on the screen and g_EspCornerQ; returns the depth, below 0: not to be seen. GUESS: the names of both */
    int calcCornerFlat(sceVu0IVECTOR *pCorner); /* the same without the camera: the place is one on the screen */
    /* when addScreenCopy runs, before the packet of addOt is drawn or after it (what is added later to a list is drawn first). GUESS: the names */
    enum eCopy
    {
        COPY_BEFORE = 1,
        COPY_AFTER = 2
    };
    void addOt(int z, void *pPacket, void *pLast); /* puts the packets up to pLast into the drawing list, 0: only the one. GUESS: the name */
    /* the same for a picture that changes what is drawn so far; copy: eCopy */
    void addOt(int z, void *pPacket, void *pLast, int copy, int notUsed);
    inline void setAlphaReg(PACKET_REG *pReg);            /* by m_BlendId */
    void step();      /* the work of one frame: the picture, the colour, the movement. GUESS: the name */
    int stepColor();  /* 1: it is gone now. GUESS: the name */
    int stepVanish(); /* 1: it is gone now */
    void detach();    /* leaves its parent at once. GUESS: the name */
    void killOf(cObj *pOwner, int ownerId);
    /* fills it in for the emitter pParent. GUESS: the name */
    void init(cNode *pParent, EST_DATA *pEst, tagEFF_PARAM *pParam, int effId, cObj *pObj, cObj *pOwner, int ownerId, int paramFlag, int dataType,
              int emitterFlag, u32 seed, u16 endFrame);
    /* GUESS: the names of both */
    bool isControlled() {
        if (m_pControl) {
            if (m_pControl->m_pObj->m_ModelFlag & cObj::MODEL_RELEASED) {
                m_pControl = 0;
            } else if (m_pControl->isValid() == 1) {
                return true;
            }
        }
        return false;
    }
    void setPat(u8 cols, u8 rows) {
        m_PatCols = cols;
        m_PatRows = rows;
    }
    void setPivot(f32 x, f32 y) {
        m_PivotX = x;
        m_PivotY = y;
    }
    void setPatNum(s16 num) { m_PatNum = num; }
    void setDetachFrame(s8 frame) { m_DetachFrame = frame; }
    void setPicFrame(u8 frame) {
        m_PicFrame = frame;
        field_0x23e = frame;
        m_PicCnt = frame;
    }
    void setScaleAdd(f32 x, f32 y) {
        m_ScaleAdd[0].add = x;
        m_ScaleAdd[1].add = y;
    }
    void setScaleLimit(f32 x, f32 y) {
        m_ScaleAdd[0].limit = x;
        m_ScaleAdd[1].limit = y;
    }
    void setSpeed(const cVec &speed) {
        m_Speed[0] = speed.x;
        m_Speed[1] = speed.y;
        m_Speed[2] = speed.z;
    }
    void setRotSpeed(const cVec &speed) {
        m_RotSpeed[0] = speed.x;
        m_RotSpeed[1] = speed.y;
        m_RotSpeed[2] = speed.z;
    }
    void setCameraRot(int on) {
        if (on) {
            m_Flag |= (u32)FLAG_CAMERA_ROT;
        } else {
            m_Flag &= ~(u32)FLAG_CAMERA_ROT;
        }
    }
    void setKeepRot(int on) {
        if (on) {
            m_Flag |= FLAG_KEEP_ROT;
        } else {
            m_Flag &= ~FLAG_KEEP_ROT;
        }
    }
    void setFaceCamera(int on) {
        if (on) {
            m_Flag |= FLAG_FACE_CAMERA;
        } else {
            m_Flag &= ~FLAG_FACE_CAMERA;
        }
    }
    void setDepth(int on) {
        if (on) {
            m_Flag |= FLAG_DEPTH;
        } else {
            m_Flag &= ~FLAG_DEPTH;
        }
    }
    void setHide(int on) {
        if (on) {
            m_Flag |= FLAG_HIDE;
        } else {
            m_Flag &= ~FLAG_HIDE;
        }
    }
    void setDetachedPos(int on) {
        if (on) {
            m_Flag |= FLAG_DETACHED_POS;
        } else {
            m_Flag &= ~FLAG_DETACHED_POS;
        }
    }
    void setNoDepthWrite(int on) {
        if (on) {
            m_Flag |= FLAG_NO_DEPTH_WRITE;
        } else {
            m_Flag &= ~FLAG_NO_DEPTH_WRITE;
        }
    }
    void setNoDepthTest(int on) {
        if (on) {
            m_Flag |= FLAG_NO_DEPTH_TEST;
        } else {
            m_Flag &= ~FLAG_NO_DEPTH_TEST;
        }
    }
    void setStayPat(int on) {
        if (on) {
            m_Flag |= FLAG_STAY_PAT;
        } else {
            m_Flag &= ~FLAG_STAY_PAT;
        }
    }
    void setLoopPat(int on) {
        if (on) {
            m_Flag |= FLAG_LOOP_PAT;
        } else {
            m_Flag &= ~FLAG_LOOP_PAT;
        }
    }
    void setScreenSize(int on) {
        if (on) {
            m_Flag |= FLAG_SCREEN_SIZE;
        } else {
            m_Flag &= ~FLAG_SCREEN_SIZE;
        }
    }
    void setSpeedRate(int on) {
        if (on) {
            m_Flag |= FLAG_SPEED_RATE;
        } else {
            m_Flag &= ~FLAG_SPEED_RATE;
        }
    }
    void setOwnAlpha(int on) {
        if (on) {
            m_Flag |= (1 << BIT_OWN_ALPHA);
        } else {
            m_Flag &= ~(1 << BIT_OWN_ALPHA);
        }
    }
    void setFlipS(int on) {
        if (on) {
            m_Flag |= FLAG_FLIP_S;
        } else {
            m_Flag &= ~FLAG_FLIP_S;
        }
    }
    void setFlipT(int on) {
        if (on) {
            m_Flag |= FLAG_FLIP_T;
        } else {
            m_Flag &= ~FLAG_FLIP_T;
        }
    }
    void setPic(int on) {
        if (on) {
            m_Flag |= FLAG_PIC;
        } else {
            m_Flag &= ~FLAG_PIC;
        }
    }
    void setPicLoop(int on) {
        if (on) {
            m_Flag |= FLAG_PIC_LOOP;
        } else {
            m_Flag &= ~FLAG_PIC_LOOP;
        }
    }
    bool isFlag(int no) { return bitTest(m_Flag, no); } /* GUESS: the name */
    bool checkFlag(int flag) { return (m_Flag & flag) != 0; } /* flag: a value of eFlag. GUESS: the name */
    /* a speed in the units of the usual speed -> the one of this frame. GUESS: the name */
    void scaleSpeed(cVec &speed) {
        if (ESP_IS_SCALED) {
            sceVu0ScaleVector(speed, (const cVec &)speed, EspSys.m_SpeedRate * Sys.m_SpeedRate);
        }
    }
    /* the size for m_PatCnt, between two keys. GUESS: the name */
    f32 getKeyScale() {
        for (u32 i = 0; i < ESP_KEY_NUM - 1; i++) {
            if ((int)(m_ScaleKey.key[i + 1].time * m_PatNum) >= (int)m_PatCnt) {
                f32 rate = (m_PatCnt / m_PatNum - m_ScaleKey.key[i].time) / (m_ScaleKey.key[i + 1].time - m_ScaleKey.key[i].time);
                return m_ScaleKey.key[i].value * (1.0f - rate) + m_ScaleKey.key[i + 1].value * rate;
            }
        }
        return 1.0f;
    }
    /* the color for a value of m_PatCnt, between two keys. GUESS: the names of all three */
    s16 getPatNum() const { return m_PatNum; }
    ESP_COLOR getKeyColor(f32 cnt) {
        if (m_ColorKey.color[0].time == 1.0f) {
            return ESP_COLOR(m_ColorKey.color[0].r, m_ColorKey.color[0].g, m_ColorKey.color[0].b, 1.0f);
        }
        int frame = (int)cnt;
        for (u32 i = 0; i < ESP_KEY_NUM - 1; i++) {
            if (m_ColorRand > 0.0f) {
                return m_BaseColor;
            }
            f32 now;
            if (m_ColorStart) {
                now = (frame + m_ColorStart) % getPatNum();
            } else {
                now = frame;
            }
            f32 end = (int)(m_ColorKey.color[i + 1].time * getPatNum() + 0.0001f);
            if (now <= end) {
                f32 rate = (cnt / getPatNum() - m_ColorKey.color[i].time) / (m_ColorKey.color[i + 1].time - m_ColorKey.color[i].time);
                ESP_COLOR a(m_ColorKey.color[i].r, m_ColorKey.color[i].g, m_ColorKey.color[i].b, 1.0f);
                ESP_COLOR b(m_ColorKey.color[i + 1].r, m_ColorKey.color[i + 1].g, m_ColorKey.color[i + 1].b, 1.0f);
                return a * (1.0f - rate) + b * rate;
            }
        }
        return ESP_COLOR(1.0f, 1.0f, 1.0f, 1.0f);
    }
    f32 getKeyAlpha(f32 cnt) {
        if (m_ColorKey.alpha[0].time == 1.0f) {
            return m_ColorKey.alpha[0].value;
        }
        for (u32 i = 0; i < ESP_KEY_NUM - 1; i++) {
            if ((int)(m_ColorKey.alpha[i + 1].time * getPatNum() + 0.0001f) >= (int)cnt) {
                f32 rate = (cnt / getPatNum() - m_ColorKey.alpha[i].time) / (m_ColorKey.alpha[i + 1].time - m_ColorKey.alpha[i].time);
                return m_ColorKey.alpha[i].value * (1.0f - rate) + m_ColorKey.alpha[i + 1].value * rate;
            }
        }
        return 1.0f;
    }
    f32 getFadeRate() {
        f32 rate = 1.0f;
        if (m_VanishFrame) {
            rate = (f32)(m_VanishFrame - m_VanishCnt) / (f32)m_VanishFrame;
        }
        if (isControlled() == true && (m_pControl->m_Flag >> ESP_CONTROL::BIT_ALPHA) & 1) {
            rate *= m_pControl->m_Alpha;
        }
        return rate;
    }

    u8 field_0x100[0x1];     /* 0x100 */
    s8 m_Layer;              /* 0x101 -2 to LAYER_COCKPIT_TOP: the place in the drawing list, the highest is drawn last; below 3 it counts only without FLAG_DEPTH */
    u8 m_EspId;              /* 0x102 eEspId */
    s8 m_DetachFrame;        /* 0x103 at this m_PatNo it leaves its parent, below 0: never */
    int m_ParamFlag;         /* 0x104 tagEFF_PARAM::m_Flag */
    cObj *m_pOwner;          /* 0x108 with m_OwnerId for KillEffect */
    int m_OwnerId;           /* 0x10C */
    EST_DATA *m_pEst;        /* 0x110 */
    cObj *m_pObj;            /* 0x114 the object it belongs to, may be 0 */
    void *m_pTim2;           /* 0x118 */
    int m_Flag;              /* 0x11C eFlag */
    ESP_CONTROL *m_pControl; /* 0x120 may be 0 */
    f32 m_Speed[3];          /* 0x124 added to the place in each frame */
    f32 m_SpeedKeep;         /* 0x130 m_Speed is multiplied by it in each frame */
    f32 m_Accel[3];          /* 0x134 added to m_Speed in each frame */
    u8 m_ScaleType;          /* 0x140 eScaleType */
    u8 m_SpeedType;          /* 0x141 eSpeedType */
    /* 0x144 how the size changes, x and y. GUESS: all names */
    union {
        struct {
            f32 add;   /* in each frame */
            f32 limit; /* 0: none */
        } m_ScaleAdd[2];        /* SCALE_TYPE_ADD */
        struct {
            f32 x;
            f32 y;
            ESP_KEY key[ESP_KEY_NUM];
        } m_ScaleKey;           /* SCALE_TYPE_KEY */
        struct {
            f32 scale[2];
            f32 add[2];
            f32 addKeep[2];     /* add is multiplied by it in each frame */
            s16 swing[2];       /* in hundredths */
            s16 swingSpeed[2];
            s16 swingAng[2];    /* 0x800 a full turn */
        } m_ScaleSwing;         /* SCALE_TYPE_SWING */
        u8 field_0x144[0x34];
    };
    f32 m_RotSpeed[3];    /* 0x178 */
    u8 field_0x184[0x1];  /* 0x184 */
    u8 m_ColorStart;      /* 0x185 the picture that the keys of the colour begin with */
    u8 m_ColorFlag;       /* 0x186 COLOR_FLAG_TINT */
    u8 m_ColorType;       /* 0x187 eColorType */
    ESP_COLOR m_Color;    /* 0x188 */
    /* 0x198 how the colour changes. GUESS: all names */
    union {
        struct {
            ESP_KEY alpha[ESP_KEY_NUM];       /* 0x198 */
            ESP_COLOR_KEY color[ESP_KEY_NUM]; /* 0x1B8 */
        } m_ColorKey;           /* COLOR_TYPE_KEY */
        struct {
            f32 color[4];        /* 0x198 at the end of the time in which it comes */
            f32 keep[4];         /* 0x1A8 what is left after each frame */
            f32 field_0x1b8[4];  /* 0x1B8 */
            f32 sub[4];          /* 0x1C8 taken away in each frame */
        } m_ColorFade;          /* COLOR_TYPE_FADE */
    };
    ESP_COLOR m_BaseColor; /* 0x1F8 1 at first, like m_Color */
    f32 m_ColorRand;       /* 0x208 above 0: m_BaseColor stays */
    u8 m_Tint[4];          /* 0x20C */
    f32 m_WidthRate;       /* 0x210 the picture is so much wider than high */
    f32 m_PivotX;          /* 0x214 the point of the picture that lies at the place of the effect */
    f32 m_PivotY;          /* 0x218 */
    u8 field_0x21c[0x4];   /* 0x21C */
    u32 m_RandSeed;        /* 0x220 */
    u16 m_Frame;           /* 0x224 whole part of m_FrameCnt */
    f32 m_FrameCnt;        /* 0x228 */
    u16 m_EndFrame;        /* 0x22C 0: no end */
    s16 m_PatNo;           /* 0x22E picture that is shown, whole part of m_PatCnt */
    s16 m_OldPatNo;        /* 0x230 */
    f32 m_PatCnt;          /* 0x234 */
    s16 m_PatNum;          /* 0x238 0 or less: no end */
    s16 m_DataType;        /* 0x23A eEffDataType */
    u16 m_EffId;           /* 0x23C eEffId */
    u8 field_0x23e;        /* 0x23E ? */
    s8 m_PicFrame;         /* 0x23F so many frames each picture is shown */
    f32 m_PicCnt;          /* 0x240 */
    s8 m_PatPicNo;         /* 0x244 number of the picture in the texture */
    u8 m_PatCols;          /* 0x245 pictures beside each other in the texture */
    u8 m_PatRows;          /* 0x246 pictures below each other */
    u8 m_BlendId;          /* 0x247 eBlend or eModelBlend */
    u8 field_0x248[0x1];   /* 0x248 */
    s8 m_PointNum;         /* 0x249 points of a strip (espStrip) */
    u8 m_NearFade;         /* 0x24A nearer than this (in 2 units of the depth list) it is not drawn, 0: always */
    u8 m_FadeWidth;        /* 0x24B so far behind m_NearFade and before m_FarFade it is fainter, in the same units */
    u8 m_VanishFrame;      /* 0x24C 0: does not vanish */
    u8 m_VanishCnt;        /* 0x24D whole part of m_VanishTimer */
    f32 m_VanishTimer;     /* 0x250 */
    f32 m_DepthOffset;     /* 0x254 so far behind its place it is drawn */
    f32 m_SubFlickAng;     /* 0x258 */
    void *m_pTim2Sub;      /* 0x25C */
    /* the circle around its path, see EST_DATA::m_OrbitSize. GUESS: the names */
    f32 m_OrbitAng[3];    /* 0x260 */
    f32 m_OrbitScale;     /* 0x26C */
    f32 m_OrbitSpeedRate; /* 0x270 */
    u8 m_StartRno0;       /* 0x274 cObj::m_Rno0 and m_Rno1 at the start, FLAG2_END_WITH_STATE */
    u8 m_StartRno1;       /* 0x275 */
    u16 m_FarFade;        /* 0x276 farther than this it is not drawn, 0: always */
    cVec m_OrbitStep;     /* 0x280 how far it moves on the circle in one picture */
    cVec m_OrbitPos;      /* 0x290 the way on the circle since then */
    s8 m_PicNum;          /* 0x2A0 */
    u8 field_0x2a1;       /* 0x2A1 ? */
    /* size 0x2B0 or more */
};

/* Is a place on the screen? The place 0, 0, 0 of a matrix; its place in the drawing list goes to *pZ: 50 and 10 for each unit of distance; 0: yes, -1: no. GUESS: the names of both */
int calcDepth(const cMatrix &mtx, int *pZ);
/* also: so much farther away (*pOffset) it is when it is moved by offset away from the camera; pos: the place in the world */
int calcDepthOffset(const cMatrix &mtx, const cVec &pos, f32 offset, int *pZ, f32 *pOffset);

extern int g_iObjCnt; /* 0x3C3BB8 ? */
extern int g_EspMaxZ; /* 0x3C3BBC the depth that is farthest away. GUESS: the name */
/* for the sprite that is being drawn. GUESS: the names */
extern sceVu0FVECTOR g_EspCenter;    /* 0x61B700 its middle on the screen */
extern sceVu0FVECTOR g_EspOrigin;    /* 0x61B710 */
extern sceVu0FVECTOR g_EspPlace[4];  /* 0x61B720 its corners: around the middle, then on the screen */
extern sceVu0IVECTOR g_EspCorner[4]; /* 0x61B760 the place of each corner on the screen */
extern u16 *g_pEspGifTag;            /* 0x61B7A0 the open GIF tag of a packet, or 0. GUESS: the names of both */
extern f32 g_EspCornerQ[4];          /* 0x61B7A8 1 / w of the four corners */

/* a packet that copies the picture as it is so far to addr (in the memory of the GS). GUESS: the name */
void addScreenCopy(eOtType type, u32 no, u32 addr);
void InitEspWork();
espWork *PullEsp(eEspId id);
espWork *PullEspLast(eEspId id); /* the same from the end of the buffer. GUESS: the name */
void PushEsp(espWork *pEsp);
bool isEspUsed(espWork *pEsp); /* false also when it is about to be removed. GUESS: the name */
void MoveEsp();
void TransEsp();
void KillEventEsp();
/* GUESS: the names of the six */
void KillEspOf(cObj *pOwner, int ownerId);
void KillEspOfType(eEffDataType type);
void KillEspOfFlag(int flag); /* of tagEFF_PARAM::m_Flag */
void KillEsp(eEffDataType type, eEffId id);
void VanishEspOf(cObj *pOwner, int ownerId, u8 frame);
void VanishEsp(eEffDataType type, eEffId id, u8 frame, int isOthers); /* isOthers: all but those of type and id */
void EspAllKill();

/* GUESS: the name; a tag ends the packet of the one before it */
inline void closeGifTag() {
    if (g_pEspGifTag) {
        *g_pEspGifTag &= ~1;
    }
}

/* a GIF tag behind the packet of the one before it. GUESS: the names of the two */
inline void nextGifTag(u64 *&p, u64 tag) {
    closeGifTag();
    putGifTag(p, tag);
}

inline void putGsReg(u64 *&p, u64 no, u64 value) {
    p[0] = value;
    p[1] = no;
    p += 2;
}

/* GUESS: the name; a place of the drawing hardware as a point, counted from the middle of the screen */
inline int gsToPixel(int pos) {
    return (pos >> 4) - 0x800;
}

/* GUESS: the name; a parameter of EST_DATA that is 0 stands for the usual value */
inline f32 getParamOr(f32 param, f32 usual) {
    if (param == 0.0f) {
        return usual;
    }
    return param;
}

#endif
