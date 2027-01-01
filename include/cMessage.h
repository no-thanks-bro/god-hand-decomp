/* The messages on the screen: a list of them, sorted by their priority. */
#ifndef CMESSAGE_H
#define CMESSAGE_H

#include "messScript.h"
#include "types.h"

class cObj;

/* GUESS: that these are static functions of it */
class cMessCommon {
public:
    /* GUESS: the name; a word that stands for no letter and takes no place in the line */
    static int isSpaceCode(u16 code);
    static int isPageEndCode(u16 code);
    static int getCodeSize(u16 code);        /* words, with the arguments */
    static u16 getCodeTime(const u16 *code); /* GUESS: the name; how much later the text goes on behind it */
    static int getDigitNum(int no);          /* GUESS: the name */
    static int getLetterNum(u16 no);         /* GUESS: the name; the letters of a message */
};

class cMessage {
public:
    enum { MESS_NONE = 0xFFFF };
    enum { MESS_NUM = 16 };
    /* the files with the texts; the number of a message holds it in its highest 4 bits */
    enum {
        DATA_SYSTEM = 0,
        DATA_ROOM = 1,
        DATA_ID = 2, /* a group of cIDBase */
        DATA_SYSTEM2 = 3 /* GUESS */
    };

    /* texts of DATA_SYSTEM2, for all screens of the game */
    enum {
        TEXT_TEMPORARY = 0x3000, /* "It is a temporary message.": stands in a part without a text of its own */
        TEXT_ROSARY = 0x3002,     /* the rosary opens a sealed door */
        TEXT_SEALED = 0x3003,
        TEXT_ASK_SWITCH = 0x3006, /* "Use the switch?" */
        TEXT_UNLOCKED = 0x300B,
        TEXT_LOCKED = 0x300C,
        TEXT_YES = 0x300D,
        TEXT_NO = 0x300E,
        TEXT_SKILL = 0x304E,     /* the names of the blows, SKILL_DATA::m_NameNo is added */
        TEXT_LINE_EMPTY = 0x30C1, /* a line of strokes */
        TEXT_TECHNIQUE = 0x30C5,
        TEXT_COMMAND = 0x30D1,   /* the names of the blows of the god reel, eCommandNo is added */
        TEXT_GET = 0x30F0,       /* "... Acquired!" */
        TEXT_ROULETTE = 0x30F1,
        TEXT_ROULETTE_KEYS = 0x30F2 /* select, OK, cancel */
    };

    /* m_Answer, when the text asks for yes or no */
    enum {
        ANSWER_YES = 0,
        ANSWER_NO = 1
    };

    void systemInit();
    void roomInit();
    int getWorkNum(u8 group); /* GUESS: the name; the messages with this number at 0x2C */
    u8 isCamKeep();

    const u16 *getMessageAddr(u16 no) const;
    const u16 *getRubyAddr(u16 no) const; /* 0: it has none; only the Japanese texts do */
    int create(u32 no, cObj *pObj, u8 group, s16 priority); /* MESS_NONE: it could not be made */
    u16 getMessNo(u16 kind, u16 no); /* GUESS: the name; the number of a message of the room */
    bool ckMessage(u16 no);
    int deleteMessNo(u16 no);
    void deleteAll();
    int deleteWorkId(u16 id);
    int searchWorkId(u16 id) const; /* 0: it is gone */
    void closeAll();
    int closeMessNo(u16 no);

    /* GUESS: the names of these seven */
    MessScript *searchMessNo(u16 no);
    void closeGroup(u8 group);
    MessScript *newWork(s16 priority);          /* 0: all are in use */
    MessScript *deleteWork(MessScript *pMess);   /* the one behind it */
    void clearCamKeep();
    void move();
    void draw();

    struct MESS_DATA {
        u16 field_0x0;
        u16 m_RoomTop; /* 0x2 GUESS: where the messages of the room itself begin */
        struct {
            int m_Text; /* 0x0 from the start of the file */
            int m_Ruby; /* 0x4 the small letters above the text; 0: none */
        } m_Entry[1];   /* 0x4 */
    };

    MESS_DATA *m_pData[4];          /* 0x000 DATA_... */
    MessScript *m_pTop;             /* 0x010 those on the screen */
    MessScript *m_pFree;            /* 0x014 */
    MessScript m_Mess[MESS_NUM];    /* 0x018 */
    u16 m_NextId;                   /* 0xBD8 */
    s16 m_Speed;                    /* 0xBDA time that passes in a frame */
    int m_Number[4];                /* 0xBDC GUESS: the name; numbers that stand in a text (code 0x9300) */
    s16 m_Answer;                   /* 0xBEC GUESS: what the player chose; 0: yes */
    u16 m_ScrollMessNo;             /* 0xBEE the line that cCockScroll shows */
    u8 m_IsCamKeep;                 /* 0xBF0 GUESS: the camera of a message stays when the message ends, once */
};

enum eMessDrawFontPosAttr {
    MESS_DRAW_FONT_LEFT = 0, /* GUESS: the names */
    MESS_DRAW_FONT_RIGHT = 1,
    MESS_DRAW_FONT_CENTER = 3
};

/* GUESS: the name; how a letter looks, the codes in the text change it */
struct MESS_FONT_ENV {
    enum { FLAG_BOLD = 0x1 };

    f32 m_Scale; /* 0x0 */
    u32 m_Color; /* 0x4 */
    u32 m_Flag;  /* 0x8 */
};

/* Draws a text without a message for it, with the small letters (ruby) above it. */
class cMessDrawFont {
public:
    /* GUESS: the names */
    enum {
        FLAG_RUBY = 0x1,
        FLAG_SHADOW = 0x2,
        FLAG_FIXED_WIDTH = 0x4
    };
    /* m_FontKind: the colors of the text, a row of MessFontColor; named after the first one. GUESS: the names */
    enum {
        FONT_WHITE = 0,
        FONT_WHITE_RED = 1,    /* a stronger red */
        FONT_LIGHT_BLUE = 2,
        FONT_BLACK = 3,        /* the shadow of another text: everything is black, and no icon is drawn */
        FONT_BEIGE = 4,
        FONT_GREY = 5,
        FONT_BROWN = 6,
        FONT_GREY_STRONG = 7,  /* covers more of what lies behind */
        FONT_BEIGE_BRIGHT = 8, /* brighter palettes */
        FONT_DARK_GREY = 9
    };

    void setEnvInit();
    void setMessage(u16 no); /* GUESS: the name */
    void setBodyData(const u16 *text, const u16 *start, const u16 *end);
    void setRubyData(const u16 *ruby, const u16 *start);
    void setDrawCounter(int from, int to);
    void setDrawPos(f32 x, f32 y, eMessDrawFontPosAttr attr);
    /* GUESS: the names from here on */
    void setSpace(f32 x, f32 y);
    void setRubySpace(f32 x, f32 y);
    void setBaseScale(f32 x, f32 y);
    void setScale(f32 x, f32 y);
    void setFont(int kind, int palette);
    void setRuby(int on);
    void setShadow(int on);
    void setSelect(int no);
    void setOt(int type, u32 no);
    void setZ(f32 z);
    void setFlag(int flag, int on);
    void draw(f32 *pW, f32 *pH);

    const u16 *drawLetter(MESS_FONT_ENV *pEnv);
    const u16 *drawLetter(f32 x, f32 y, const u16 *text, const u16 *code, const u16 *ruby, MESS_FONT_ENV *pEnv, int time);
    void drawMessage(u16 no, MESS_FONT_ENV *pEnv, f32 x, f32 y, int time);
    void drawCode(MESS_FONT_ENV *pEnv);
    void drawSelect();
    void drawNumber(MESS_FONT_ENV *pEnv);
    void drawScrollMess(MESS_FONT_ENV *pEnv);
    void initEnv(MESS_FONT_ENV *pEnv);
    int setEnvCode(const u16 *code, MESS_FONT_ENV *pEnv); /* 0: the code changes nothing of the look */
    void getTextSize(const u16 *code, f32 *pW, f32 *pH);
    const u16 *getLineSize(const u16 *code, MESS_FONT_ENV *pEnv, f32 *pW, f32 *pH); /* the code that ends the line */
    const u16 *getLineScale(const u16 *code, MESS_FONT_ENV *pEnv, f32 *pScale); /* the one of the highest letter */
    f32 getCodeWidth(const u16 *code, MESS_FONT_ENV *pEnv);
    f32 getCodeHeight(const u16 *code, MESS_FONT_ENV *pEnv);
    f32 getCodeLetterHeight(const u16 *code, MESS_FONT_ENV *pEnv);
    f32 getNumberWidth(int no, MESS_FONT_ENV *pEnv);
    int isDigit(const u16 *code);
    f32 getNumberHeight(int no, MESS_FONT_ENV *pEnv);
    f32 getMessageWidth(u16 no, MESS_FONT_ENV *pEnv);
    f32 getMessageHeight(u16 no, MESS_FONT_ENV *pEnv);
    int getNumber(const u16 *code);
    u16 getScrollMessNo();

    f32 getScaleX(const MESS_FONT_ENV *pEnv) const { return pEnv->m_Scale * m_BaseScaleX * m_ScaleX; }
    f32 getScaleY(const MESS_FONT_ENV *pEnv) const { return pEnv->m_Scale * m_BaseScaleY * m_ScaleY; }

    int m_Flag;                  /* 0x00 */
    const u16 *m_pText;          /* 0x04 */
    const u16 *m_pRuby;          /* 0x08 */
    const u16 *m_pStart;         /* 0x0C the text begins to be drawn here */
    const u16 *m_pEnd;           /* 0x10 0: at its end */
    const u16 *m_pRubyStart;     /* 0x14 */
    int m_From;                  /* 0x18 the time of the first letter */
    int m_To;                    /* 0x1C */
    f32 m_PosX;                  /* 0x20 */
    f32 m_PosY;                  /* 0x24 */
    eMessDrawFontPosAttr m_Attr; /* 0x28 */
    f32 m_SpaceX;                /* 0x2C between the letters */
    f32 m_SpaceY;                /* 0x30 between the lines */
    f32 m_RubySpaceX;            /* 0x34 */
    f32 m_RubySpaceY;            /* 0x38 */
    f32 m_BaseScaleX;            /* 0x3C */
    f32 m_BaseScaleY;            /* 0x40 */
    f32 m_ScaleX;                /* 0x44 */
    f32 m_ScaleY;                /* 0x48 */
    int m_FontKind;              /* 0x4C */
    int m_Palette;               /* 0x50 */
    s16 m_Select;                /* 0x54 the answer with the sign; -1: none */
    int m_OtType;                /* 0x58 */
    u32 m_OtNo;                  /* 0x5C */
    f32 m_Z;                     /* 0x60 */
    /* while it draws */
    const u16 *m_pCode;          /* 0x64 */
    const u16 *m_pRubyCode;      /* 0x68 */
    int m_Time;                  /* 0x6C */
    f32 m_Width;                 /* 0x70 */
    f32 m_Height;                /* 0x74 */
    f32 m_LineWidth;             /* 0x78 */
    f32 m_LineHeight;            /* 0x7C */
    f32 m_LineX;                 /* 0x80 where a line begins */
    f32 m_StartY;                /* 0x84 */
    f32 m_X;                     /* 0x88 */
    f32 m_Y;                     /* 0x8C */
    /* size 0x90 */
};

extern cMessDrawFont MessDrawFont;

/* GUESS: the names of these two; the window behind a text, nine parts and the arrow to the speaker */
struct MESS_WINDOW_PART {
    int m_Tex;    /* 0x00 -1: the one of the window */
    f32 m_Uv[4];  /* 0x04 left, top, right, bottom */
};

struct MESS_WINDOW {
    void drawRect(int no, u32 color, f32 left, f32 top, f32 right, f32 bottom);
    void drawPart(int no, u32 color, f32 x, f32 y, f32 width, f32 height);

    int m_Tex;                       /* 0x0 */
    const MESS_WINDOW_PART *m_pPart; /* 0x4 */
};

extern cMessage *Message;
inline cMessage *&getMessage() { return Message; }

#endif
