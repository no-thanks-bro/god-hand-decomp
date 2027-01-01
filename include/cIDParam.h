/* One two-dimensional part of the screen: how a file describes it, and its state while it is shown. */
#ifndef CIDPARAM_H
#define CIDPARAM_H

#include "types.h"
#include "vec.h"

/* what a part shows (cIDParam::m_Type, cIDWork::m_Type) */
enum eIdType {
    ID_TYPE_SPRITE = 0,
    ID_TYPE_SPRITE_NUM = 1,    /* GUESS: a sprite that shows a number */
    ID_TYPE_MESSAGE = 2,
    ID_TYPE_BOARD = 3,         /* a picture that stands in the room and always faces the camera */
    ID_TYPE_MESSAGE_WINDOW = 4 /* GUESS: a message that is there already gets the place of the part */
};

/* how the pictures of an animated texture follow each other (cIDParam::m_TexAnimType) */
enum eIdTexAnim {
    ID_TEX_ANIM_FORWARD = 0,
    ID_TEX_ANIM_FORWARD_BACK = 1,
    ID_TEX_ANIM_BACK = 2,
    ID_TEX_ANIM_BACK_FORWARD = 3
};

/* the way between the points of cIDParam::m_Pos (cIDParam::m_PosAnimType) */
enum eIdPosAnim {
    ID_POS_ANIM_CURVE = 0,
    ID_POS_ANIM_LINE = 1
};

/* where a part lies in the lists of what is drawn, if nothing else is set */
enum {
    ID_OT_TYPE_DEFAULT = 6,
    ID_OT_NO_DEFAULT = 5,
    ID_COLOR_DEFAULT = 0x80808080
};

/* one point of a curve over time */
struct cIDKey {
    f32 value;               /* 0x0 at this frame */
    s16 speedIn;             /* 0x4 how steep the curve comes to it, 4096: 1 */
    s16 speedOut;            /* 0x6 and goes on */
    s16 frame;               /* 0x8 */
    u8 field_0xa[2];         /* 0xA */
};

struct cIDPoint {
    f32 x;
    f32 y;
};

union cIDColor {
    u32 rgba;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } c;
};

/* A part as it stands in a file. */
class cIDParam {
public:
    enum {
        POS_KEY_NUM = 16,
        KEY_NUM = 8
    };

    /* bits of m_Flag; an animation without its loop bit ends with the last key */
    enum {
        COLOR_LOOP = 0x00010000,
        ROT_LOOP = 0x00020000,
        SCALE_LOOP = 0x00040000,
        POS_LOOP = 0x00080000,
        TEX_LOOP = 0x00100000,
        COLOR_ANIM = 0x00200000,
        ROT_ANIM = 0x00400000,
        SCALE_ANIM = 0x00800000,
        POS_ANIM = 0x01000000,
        TEX_ANIM = 0x02000000
    };

    cIDParam();
    void initialize();

    u8 field_0x00;                /* 0x000 */
    u8 m_No;                      /* 0x001 the parts of a group name their parent by it */
    s8 m_ParentNo;                /* 0x002 -1: none */
    s8 m_Id;                      /* 0x003 the program finds the part by it, -1: none */
    u32 m_Flag;                   /* 0x004 */
    f32 m_X;                      /* 0x008 */
    f32 m_Y;                      /* 0x00C */
    f32 field_0x10;               /* 0x010 */
    f32 m_W;                      /* 0x014 */
    f32 m_H;                      /* 0x018 */
    u8 field_0x1c[8];             /* 0x01C */
    f32 m_Rot;                    /* 0x024 */
    f32 m_ScaleX;                 /* 0x028 */
    f32 m_ScaleY;                 /* 0x02C */
    f32 field_0x30;               /* 0x030 */
    u8 field_0x34[0xC];           /* 0x034 */
    f32 m_U0;                     /* 0x040 */
    f32 m_V0;                     /* 0x044 */
    f32 m_U1;                     /* 0x048 */
    f32 m_V1;                     /* 0x04C */
    cIDColor m_Color;             /* 0x050 */
    u8 m_Align;                   /* 0x054 eSpriteRot: which point of the part lies at m_X, m_Y */
    u8 m_TexData;                 /* 0x055 eIdData of the file with the texture */
    u8 m_TexNo;                   /* 0x056 */
    u8 field_0x57;                /* 0x057 */
    u8 m_OtType;                  /* 0x058 */
    u8 m_Layer;                   /* 0x059 */
    s16 m_OtNo;                   /* 0x05A */
    s8 m_TexAnimOff;              /* 0x05C an animation with this mark stands still */
    s8 m_PosAnimOff;              /* 0x05D */
    s8 m_ScaleAnimOff;            /* 0x05E */
    s8 m_RotAnimOff;              /* 0x05F */
    f32 m_ScreenRate;             /* 0x060 the picture is so much wider, seen from the middle of the screen */
    s8 m_ColorAnimOff;            /* 0x064 */
    s8 m_Digit;                   /* 0x065 */
    u8 m_Type;                    /* 0x066 eIdType */
    u8 m_PosAnimType;             /* 0x067 eIdPosAnim */
    u8 m_TexAnimType;             /* 0x068 eIdTexAnim */
    u8 m_TexAnimWait;             /* 0x069 frames for each picture */
    u8 m_TexAnimColumns;          /* 0x06A */
    u8 m_TexAnimRows;             /* 0x06B */
    s16 m_PosKeyNum;              /* 0x06C */
    s16 m_PosNum;                 /* 0x06E GUESS: the number of points in use */
    cIDKey m_PosKey[POS_KEY_NUM]; /* 0x070 how far on the way */
    cIDPoint m_Pos[POS_KEY_NUM];  /* 0x130 the way */
    s16 m_ScaleKeyNum;            /* 0x1B0 */
    cIDKey m_ScaleKey[KEY_NUM];   /* 0x1B4 */
    s16 m_RotKeyNum;              /* 0x214 */
    cIDKey m_RotKey[KEY_NUM];     /* 0x218 parts of a full turn */
    s16 m_ColorKeyNum;            /* 0x278 */
    cIDKey m_ColorKey[KEY_NUM];   /* 0x27C from m_Color to m_ColorEnd */
    cIDColor m_ColorEnd;          /* 0x2DC */
};

enum { ID_FILE_MARK = 'I' | 'D' << 8 | 'P' << 16 };

/* A group of parts in a file. GUESS: the name */
struct ID_FILE {
    u32 mark;                     /* 0x00 ID_FILE_MARK */
    u32 num;                      /* 0x04 */
    u8 field_0x08[8];             /* 0x08 */
    cIDParam param[1];            /* 0x10 num of them */
};

/* A part that is shown. */
struct cIDWork {
    /* bits of m_Flag */
    enum {
        FLAG_MESSAGE_ON = 0x00000002,  /* the text of the part is there */
        FLAG_STOP = 0x00000020,        /* no animation goes on */
        FLAG_RANDOM_START = 0x00000040, /* each animation begins somewhere */
        FLAG_NUMBER_ZERO = 0x00000100, /* GUESS: a number with all its digits */
        FLAG_COMMON = 0x00000200,      /* GUESS: the only ones that the common manager takes */
        /* an animation without its loop bit has come to its last key */
        FLAG_COLOR_END = 0x00000400,
        FLAG_ROT_END = 0x00000800,
        FLAG_SCALE_END = 0x00001000,
        FLAG_POS_END = 0x00002000,
        FLAG_TEX_END = 0x00004000,
        FLAG_SCALE_POS = 0x04000000,   /* the size of the parents moves the part too */
        HIDE = 0x08000000,
        FLAG_OWN_COLOR = 0x10000000,   /* the colour does not go on to the children, nor come from a parent */
        FLAG_HIDE_FAMILY = 0x20000000, /* cIDBase::setDispFamily() */
        FLAG_PARENT_SCALE = 0x40000000 /* it grows with its parents */
    };
    enum {
        FLAG_USED = 0x80000000
    };
    /* numbers of bits of m_Flag */
    enum {
        NO_MESSAGE_ON = 1,
        NO_MESSAGE_LETTER = 2, /* GUESS: a flag of cMessDrawFont */
        NO_3 = 3, /* HIDE counts for the children too; set for a cursor that is not on a place */
        NO_CHILD_TYPE = 4, /* the children take its type */
        NO_STOP = 5,
        NO_RANDOM_START = 6,
        NO_OWN_ROT = 7, /* it does not turn with its parents */
    };

    cIDWork();
    void initialize();
    /* GUESS: the names of these */
    void onFlag(int bit) { m_Flag |= bit; }
    void offFlag(int bit) { m_Flag &= ~bit; }
    void setFlag(int bit, bool isOn) {
        if (isOn) {
            onFlag(bit);
        } else {
            offFlag(bit);
        }
    }
    int isHide() const { return m_Flag & HIDE; }
    void show() { m_Flag &= ~HIDE; }
    void hide() { m_Flag |= HIDE; }
    void setHide(bool isHide) {
        if (isHide) {
            hide();
        } else {
            show();
        }
    }
    /* the same for the part with all that hangs on it */
    void showFamily() { m_Flag &= ~FLAG_HIDE_FAMILY; }
    void hideFamily() { m_Flag |= FLAG_HIDE_FAMILY; }
    void setHideFamily(bool isHide) {
        if (isHide) {
            hideFamily();
        } else {
            showFamily();
        }
    }
    void setAlpha(u8 alpha) { m_Color.c.a = alpha; } /* GUESS: the name */
    cVec getDispSize() const { return cVec(m_W * m_DispScaleX, m_H * m_DispScaleY, 0.0f); }
    void resetCount() {
        m_TexCount = 0;
        m_PosCount = 0;
        m_RotCount = 0;
        m_ColorCount = 0;
        m_ScaleCount = 0;
    }
    void clearEnd() {
        offFlag(FLAG_TEX_END);
        offFlag(FLAG_POS_END);
        offFlag(FLAG_SCALE_END);
        offFlag(FLAG_ROT_END);
        offFlag(FLAG_COLOR_END);
    }

    cIDPoint *m_pPos;             /* 0x00 */
    cIDKey *m_pPosKey;            /* 0x04 */
    cIDKey *m_pScaleKey;          /* 0x08 */
    cIDKey *m_pRotKey;            /* 0x0C */
    cIDKey *m_pColorKey;          /* 0x10 */
    u8 field_0x14[8];             /* 0x14 */
    cIDParam *m_pParam;           /* 0x1C */
    cIDWork *m_pParent;           /* 0x20 */
    u32 *m_pTex;                  /* 0x24 0: the one of m_TexData and m_TexNo */
    u8 m_No;                      /* 0x28 */
    s8 m_ParentNo;                /* 0x29 */
    s8 m_Id;                      /* 0x2A */
    s8 m_Layer;                   /* 0x2B -4 to 4, the highest is drawn first */
    u32 m_Flag;                   /* 0x2C */
    f32 m_OffsetX;                /* 0x30 added to the place in the picture */
    f32 m_OffsetY;                /* 0x34 */
    f32 m_X;                      /* 0x38 */
    f32 m_Y;                      /* 0x3C */
    f32 m_ScaleX;                 /* 0x40 */
    f32 m_ScaleY;                 /* 0x44 */
    f32 m_Rot;                    /* 0x48 */
    cIDColor m_Color;             /* 0x4C */
    f32 m_DispX;                  /* 0x50 in the picture, with all that comes from the parents */
    f32 m_DispY;                  /* 0x54 */
    f32 m_DispScaleX;             /* 0x58 */
    f32 m_DispScaleY;             /* 0x5C */
    f32 m_DispRot;                /* 0x60 */
    cIDColor m_DispColor;         /* 0x64 */
    f32 m_W;                      /* 0x68 */
    f32 m_H;                      /* 0x6C */
    f32 m_U0;                     /* 0x70 */
    f32 m_V0;                     /* 0x74 */
    f32 m_U1;                     /* 0x78 */
    f32 m_V1;                     /* 0x7C */
    f32 m_ScreenRate;             /* 0x80 */
    int m_Number;                 /* 0x84 GUESS: the number to show, 12345678 at first */
    u8 m_Type;                    /* 0x88 eIdType */
    u8 m_Align;                   /* 0x89 eSpriteRot */
    u8 m_TexData;                 /* 0x8A */
    u8 m_TexNo;                   /* 0x8B */
    s8 m_Digit;                   /* 0x8C digits of the number; a text begins so many times 30 frames later */
    u8 m_OtType;                  /* 0x8D */
    s16 m_OtNo;                   /* 0x8E */
    u16 m_MessageNo;              /* 0x90 */
    f32 m_LocalX;                 /* 0x94 */
    f32 m_LocalY;                 /* 0x98 */
    f32 m_PosLength;              /* 0x9C the whole way through the points */
    u16 m_TexCount;               /* 0xA0 frames of each animation */
    u16 m_PosCount;               /* 0xA2 */
    u16 m_ScaleCount;             /* 0xA4 */
    u16 m_RotCount;               /* 0xA6 */
    u16 m_ColorCount;             /* 0xA8 */
};

#endif
