/* A message on the screen: a script of words of 16 bits. */
#ifndef MESSSCRIPT_H
#define MESSSCRIPT_H

#include "types.h"

class cObj;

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
        FLAG_4000 = 0x4000,
        FLAG_WAIT = 0x8000        /* m_WaitTime counts */
    };

    enum {
        VOICE_NUM = 3,
        OPEN_FRAMES = 6
    };

    void move();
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
    void func_002B45C8();
    void func_002B45D0();
    void func_002B45D8();
    void func_002B45E0(int no);
    void func_002B45E8();
    void func_002B45F0();
    int isCodeAhead(const u16 *script, u16 code); /* in this message */
    cObj *getSpeaker(const char *name);
    void playSe(int blk, s16 no, cObj *obj);
    void nextCode(int *time, u16 **script);
    int codeWaitCutFrame();

    void setMessage(u16 no);
    void setObj(cObj *obj);

    void setState(int state) {
        m_State = state;
        m_Step = 0;
        m_StepSub = 0;
        m_StateSub = 0;
    }

    u8 field_0x00[0xC];     /* 0x00 */
    u8 m_State;             /* 0x0C eState */
    u8 m_Step;              /* 0x0D inside the state */
    u8 m_StepSub;           /* 0x0E */
    u8 m_StateSub;          /* 0x0F */
    int m_Frame;            /* 0x10 frames since the window began to grow or to go */
    int m_Flag;             /* 0x14 FLAG_... */
    cObj *m_pObj;           /* 0x18 the speaker */
    u32 *m_pVoiceData;      /* 0x1C the sounds of the speaker */
    int m_VoiceId;          /* 0x20 what cSnd gave for them */
    u16 m_VoiceQueue[VOICE_NUM]; /* 0x24 GUESS; 0xFFFF: none */
    u8 field_0x2a[0x2];     /* 0x2A */
    u8 m_Group;             /* 0x2C GUESS */
    u8 field_0x2d;          /* 0x2D */
    u16 m_Wait;             /* 0x2E frames until a button counts */
    u8 m_Page;              /* 0x30 */
    u8 field_0x31;          /* 0x31 */
    u8 field_0x32[0x2];     /* 0x32 */
    int m_KeyMode;          /* 0x34 1: the text goes on by itself */
    s16 field_0x38;         /* 0x38 */
    u16 m_WaitTime;         /* 0x3A */
    u8 field_0x3c;          /* 0x3C */
    u8 field_0x3d[0x3];     /* 0x3D */
    u32 *m_pCamData;        /* 0x40 */
    u8 m_StartCut;          /* 0x44 the cut of the scene in which it begins */
    u8 field_0x45[0x3];     /* 0x45 */
    int m_StartFrame;       /* 0x48 */
    u8 m_EndCut;            /* 0x4C */
    u8 field_0x4d[0x3];     /* 0x4D */
    int m_EndFrame;         /* 0x50 */
    u8 field_0x54[0xE];     /* 0x54 */
    s16 field_0x62;         /* 0x62 */
    u16 m_No;               /* 0x64 the number of the message */
    u8 field_0x66[0x2];     /* 0x66 */
    int m_Time;             /* 0x68 */
    f32 m_Speed;            /* 0x6C factor for cMessage::m_Speed */
    u8 field_0x70;          /* 0x70 0: the speaker makes the sound of the voice */
    u8 field_0x71[0xB];     /* 0x71 */
    u16 *m_pPage;           /* 0x7C where the page begins */
    u8 field_0x80[0x4];     /* 0x80 */
    int m_PageTime;         /* 0x84 */
    u16 field_0x88;         /* 0x88 */
    u8 field_0x8a[0x2];     /* 0x8A */
    u16 *m_pScript;         /* 0x8C the word that is next; the arguments of a code follow it */
    int m_ScriptTime;       /* 0x90 when it is reached */
    s16 m_Select;           /* 0x94 */
    s16 m_SelectNum;        /* 0x96 */
    f32 m_ScaleX;           /* 0x98 GUESS: which of the two is X */
    f32 m_ScaleY;           /* 0x9C */
    f32 m_Rate;             /* 0xA0 */
    u8 m_Kind;              /* 0xA4 */
    u8 field_0xa5;          /* 0xA5 */
    s16 m_PosX;             /* 0xA6 */
    s16 m_PosY;             /* 0xA8 */
    u8 field_0xaa[0x8];     /* 0xAA */
    u8 m_WaitCount;         /* 0xB2 */
    u8 field_0xb3;          /* 0xB3 */
    int m_CamKind;          /* 0xB4 1: a camera of its own */
    int m_CamStop;          /* 0xB8 */
};

#endif
