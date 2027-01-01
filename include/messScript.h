/* A message on the screen: a script of words of 16 bits. */
#ifndef MESSSCRIPT_H
#define MESSSCRIPT_H

#include "types.h"

class cObj;

/* The codes in a text: the high byte of a word from 0x8000 on, the arguments follow it. GUESS: the names; the others are only passed over */
enum eMessCode {
    MESS_CODE_MASK = 0xFF00,
    MESS_CODE_END = 0x8000, /* the end of the message */
    MESS_CODE_SPEAKER = 0x8100, /* the next ones begin the part of a speaker: his name follows */
    MESS_CODE_SPEAKER_NO_SE = 0x8200, /* the same without his voice */
    MESS_CODE_FREE = 0x8300, /* a text without a window */
    MESS_CODE_BALLOON = 0x8500, /* at a place of its own */
    MESS_CODE_WAIT_KEY = 0x8700, /* so long until a button counts */
    MESS_CODE_END2 = 0x8900, /* ends like END */
    MESS_CODE_NO_KEY = 0x8A00, /* it goes on by itself */
    MESS_CODE_NEXT_MESS = 0x9000, /* goes on with another message */
    MESS_CODE_NUMBER = 0x9300, /* cMessage::m_Number */
    MESS_CODE_SCROLL_MESS = 0x9400, /* the message cMessage::m_ScrollMessNo */
    MESS_CODE_LINE = 0xA000, /* the end of a line */
    MESS_CODE_NEW_PAGE = 0xA100,
    MESS_CODE_SPEED = 0xA200, /* in hundredths */
    MESS_CODE_WAIT_BUTTON = 0xA300,
    MESS_CODE_WAIT_TIME = 0xA400,
    MESS_CODE_SELECT = 0xA600,
    MESS_CODE_SELECT2 = 0xA700,
    MESS_CODE_ANSWER = 0xA800, /* one of the answers of a question */
    MESS_CODE_WAIT_TIME2 = 0xA900, /* as long as WAIT_KEY said */
    MESS_CODE_STOP = 0xAB00,
    MESS_CODE_WAIT = 0xAD00,
    MESS_CODE_FONT_SCALE = 0xB000, /* in hundredths */
    MESS_CODE_FONT_COLOR = 0xB200,
    MESS_CODE_FONT_COLOR_OFF = 0xB300, /* the usual colour of the font */
    MESS_CODE_FONT_PALETTE = 0xB600,
    MESS_CODE_FONT_BOLD = 0xB700,
    MESS_CODE_FONT_BOLD_OFF = 0xB800,
    MESS_CODE_SE = 0xD000,
    MESS_CODE_EFFECT = 0xD100,
    MESS_CODE_BGM = 0xD400,
    MESS_CODE_CAMERA = 0xDA00,
    MESS_CODE_CUT = 0xE400,
    MESS_CODE_WAIT_CUT_FRAME = 0xE500,
    MESS_CODE_CUT_FRAME = 0xE700,
    MESS_CODE_WAIT_CUT_FRAME2 = 0xE800
};

/* GUESS: the name; the game shows no class for it.
   A word without the highest bit is a letter. The others are codes: the high byte says which, the low 4 bits are the length in words. */
struct MessScript {
    enum eState {
        STATE_START,      /* the codes in front of the text */
        STATE_OPEN,       /* the window grows */
        STATE_TEXT,
        STATE_WAIT_KEY,
        STATE_SELECT,     /* a question with answers */
        STATE_SELECT2,    /* the same with the other two buttons */
        STATE_CLOSE,
        STATE_END
    };

    /* what a code gives back */
    enum {
        CODE_NEXT = 0,
        CODE_WAIT = 1,    /* the same code again in the next frame */
        CODE_BREAK = 2    /* in front of the text: the text begins */
    };

    enum {
        FLAG_SKIP = 0x1,          /* GUESS: the text runs without waiting */
        FLAG_SPEAK = 0x2,         /* the next letter makes the sound of the voice */
        FLAG_NO_VOICE = 0x4,
        FLAG_OPEN = 0x8,
        FLAG_OPENED = 0x10,
        FLAG_SELECT = 0x20,
        FLAG_CLOSE = 0x40,        /* GUESS: it ends with its window */
        FLAG_WAIT_KEY = 0x80,
        FLAG_GO = 0x100,          /* ends FLAG_STOP */
        FLAG_200 = 0x200,
        FLAG_SELECTED = 0x400,
        FLAG_STOP = 0x800,        /* the text waits for FLAG_GO */
        FLAG_USED = 0x1000,       /* set by init(), cleared by end() */
        FLAG_4000 = 0x4000,
        FLAG_WAIT = 0x8000        /* m_WaitTime counts */
    };

    /* how it is drawn. GUESS: the names */
    enum {
        KIND_NORMAL = 0,  /* at the lower edge of the screen */
        KIND_NONE = 1,    /* GUESS: not at all; when the speaker is the object 0x102 */
        KIND_FREE = 2,    /* at m_PosX, m_PosY */
        KIND_BALLOON = 3, /* the same with a window */
        KIND_HIGH = 4,
        KIND_HIGHER = 5
    };

    /* GUESS: the corner of the window at which the arrow to the speaker stands */
    enum {
        ARROW_LEFT_TOP = 1,
        ARROW_RIGHT_TOP = 2,
        ARROW_LEFT_BOTTOM = 3,
        ARROW_RIGHT_BOTTOM = 4
    };

    /* m_VoiceKind. GUESS: the names */
    enum {
        VOICE_OBJ,    /* the speaker makes the sound */
        VOICE_NO_OBJ, /* there is a speaker, but the sound comes from nowhere */
        VOICE_FREE    /* no speaker */
    };

    enum {
        VOICE_NUM = 3,
        OPEN_FRAMES = 6
    };

    void move();
    bool isEnd() { return m_State == STATE_END; }
    int moveStart();
    void initStart();
    int readStart();
    int runStartCode();
    int startSpeaker();
    int startSpeakerNoSe();
    void setSpeaker();
    int startKind2();
    int startPos();
    int startSelect();
    int startSelect2();
    int startCut();
    int waitCutFrame();
    int startWaitKey();
    int startNoKey();
    int startWait();
    int startCutFrame();
    void beginPage();
    int codeSpeed();
    int codeE100();
    int codeE000();
    int codeE200();
    int codeD300();
    int code8800();
    int code8B00();
    int codeD500();
    int codeAC00();
    int codeD600();
    int codeD700();
    int codeD800();
    int code8C00();
    int code8E00();
    int code8F00();
    int codeCamera();
    void moveOpen();
    void initOpen();
    int open();                /* 1: it has its full size */
    int isVoiceReady();
    void endOpen();
    void moveText();
    void readText();           /* as far as m_Time */
    void readLetter();
    void playVoice();
    int runCode();
    int codeSe();
    int codeNewPage();
    int codeWait();
    int codeSelect();
    int codeEnd();
    int codeStop();
    int codeEffect();
    int codeBgm();
    void moveWaitKey();
    void moveSelect();
    void moveSelect2();
    void moveClose();
    void initClose();
    int close();               /* 1: it is gone */
    void endClose();
    void pauseCamera();
    void clearCamera();
    int setCamera(int kind, u32 *data); /* 0: nothing changed */
    int isCamera(int kind);
    void setCameraName(const char *name);
    void stopCameraMove();
    void stopCamera();
    void startCamera();
    /* they do nothing. GUESS: the names of the six, by the places of their calls */
    void onOpen();
    void onTextStart();
    void onTextMove();
    void execD300(int no);
    void onPageEnd();
    void onClose();
    int isCodeAhead(const u16 *script, u16 code); /* in this message */
    cObj *getSpeaker(const char *name);
    void playSe(int blk, s16 no, cObj *pObj);
    void nextCode(int *time, const u16 **script);
    int codeWaitCutFrame();

    void setMessage(u16 no);
    /* GUESS: the names of these six */
    void init(u16 no, u8 group, cObj *pObj);
    void clear();
    void draw();
    /* GUESS: the names of these seven */
    void drawNormal();
    void drawFree();
    void drawBalloon();
    void drawWindow();
    void drawHigh();
    void drawHigher();
    void drawText();
    void link(MessScript *pPrev, MessScript *pNext, s16 priority, u16 id);
    MessScript *unlink(); /* the one behind it */
    void end();
    void startClose();
    void setObj(cObj *pObj);

    void setState(int state) {
        m_State = state;
        m_Step = 0;
        m_StepSub = 0;
        m_StateSub = 0;
    }

    /* GUESS: the names of these three */
    void setPos(s16 x, s16 y) {
        m_PosX = x;
        m_PosY = y;
    }
    void setFontScale(f32 x, f32 y) {
        m_FontScaleX = x;
        m_FontScaleY = y;
    }
    void setSpace(s16 x, s16 y) {
        m_SpaceX = x;
        m_SpaceY = y;
    }

    u16 m_Id;                    /* 0x00 */
    s16 m_Priority;              /* 0x02 */
    MessScript *m_pPrev;         /* 0x04 */
    MessScript *m_pNext;         /* 0x08 */
    u8 m_State;                  /* 0x0C eState */
    u8 m_Step;                   /* 0x0D inside the state */
    u8 m_StepSub;                /* 0x0E */
    u8 m_StateSub;               /* 0x0F */
    int m_Frame;                 /* 0x10 frames since the window began to grow or to go */
    int m_Flag;                  /* 0x14 FLAG_... */
    cObj *m_pObj;                /* 0x18 the speaker */
    u32 *m_pVoiceData;           /* 0x1C the sounds of the speaker */
    int m_VoiceId;               /* 0x20 what cSnd gave for them */
    u16 m_VoiceQueue[VOICE_NUM]; /* 0x24 GUESS; 0xFFFF: none */
    u8 field_0x2a[0x2];          /* 0x2A */
    u8 m_Group;                  /* 0x2C GUESS */
    u8 field_0x2d;               /* 0x2D */
    u16 m_Wait;                  /* 0x2E frames until a button counts */
    s8 m_Page;                   /* 0x30 */
    u8 field_0x31;               /* 0x31 */
    int m_KeyMode;               /* 0x34 1: the text goes on by itself */
    s16 field_0x38;              /* 0x38 */
    u16 m_WaitTime;              /* 0x3A */
    u8 field_0x3c;               /* 0x3C */
    u32 *m_pCamData;             /* 0x40 */
    u8 m_StartCut;               /* 0x44 the cut of the scene in which it begins */
    int m_StartFrame;            /* 0x48 */
    u8 m_EndCut;                 /* 0x4C */
    int m_EndFrame;              /* 0x50 */
    f32 m_FontScaleX;            /* 0x54 */
    f32 m_FontScaleY;            /* 0x58 */
    s16 m_SpaceX;                /* 0x5C between the letters */
    s16 m_SpaceY;                /* 0x5E between the lines */
    s8 m_FontKind;               /* 0x60 */
    u16 m_Arrow;                 /* 0x62 ARROW_... */
    u16 m_No;                    /* 0x64 the number of the message */
    int m_Time;                  /* 0x68 */
    f32 m_Speed;                 /* 0x6C factor for cMessage::m_Speed */
    u8 m_VoiceKind;              /* 0x70 VOICE_... */
    const u16 *m_pText;          /* 0x74 */
    const u16 *m_pRuby;          /* 0x78 */
    const u16 *m_pPage;          /* 0x7C where the page begins */
    const u16 *m_pPageRuby;      /* 0x80 the first of this page */
    int m_PageTime;              /* 0x84 */
    u16 field_0x88;              /* 0x88 */
    const u16 *m_pScript;        /* 0x8C the word that is next; the arguments of a code follow it */
    int m_ScriptTime;            /* 0x90 when it is reached */
    s16 m_Select;                /* 0x94 */
    s16 m_SelectNum;             /* 0x96 */
    f32 m_ScaleX;                /* 0x98 GUESS: which of the two is X */
    f32 m_ScaleY;                /* 0x9C */
    f32 m_Rate;                  /* 0xA0 */
    u8 m_Kind;                   /* 0xA4 */
    s16 m_PosX;                  /* 0xA6 */
    s16 m_PosY;                  /* 0xA8 */
    s16 m_Width;                 /* 0xAA GUESS */
    s16 m_Height;                /* 0xAC GUESS */
    s16 m_TextX;                 /* 0xAE */
    s16 m_TextY;                 /* 0xB0 */
    u8 m_WaitCount;              /* 0xB2 */
    int m_CamKind;               /* 0xB4 1: a camera of its own */
    int m_CamStop;               /* 0xB8 */
};

extern MessScript MessScriptEmpty; /* what a script is set to before its use. GUESS: the name */

#endif
