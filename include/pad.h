/* The controllers: what they give, and their vibration. */
#ifndef PAD_H
#define PAD_H

#include "libpad.h"
#include "types.h"

/* the buttons in PAD_INFO */
enum {
    PAD_L2 = 0x1,
    PAD_R2 = 0x2,
    PAD_L1 = 0x4,
    PAD_R1 = 0x8,
    PAD_TRIANGLE = 0x10,
    PAD_CIRCLE = 0x20,
    PAD_CROSS = 0x40,
    PAD_SQUARE = 0x80,
    PAD_SELECT = 0x100,
    PAD_L3 = 0x200,
    PAD_R3 = 0x400,
    PAD_START = 0x800,
    PAD_UP = 0x1000,
    PAD_RIGHT = 0x2000,
    PAD_DOWN = 0x4000,
    PAD_LEFT = 0x8000,
    PAD_RSTICK_UP = 0x10000,
    PAD_RSTICK_DOWN = 0x20000,
    PAD_RSTICK_LEFT = 0x40000,
    PAD_RSTICK_RIGHT = 0x80000,
    PAD_LSTICK_UP = 0x100000,
    PAD_LSTICK_DOWN = 0x200000,
    PAD_LSTICK_LEFT = 0x400000,
    PAD_LSTICK_RIGHT = 0x800000,
    PAD_ACTION = PAD_TRIANGLE | PAD_CIRCLE | PAD_CROSS | PAD_SQUARE, /* GUESS: the names of these two */
    PAD_LSTICK = PAD_LSTICK_UP | PAD_LSTICK_DOWN | PAD_LSTICK_LEFT | PAD_LSTICK_RIGHT
};

/* GUESS: the name. One controller */
struct PAD_INFO {
    u32 m_On;           /* 0x00 the buttons that are held */
    u32 m_OnOld;        /* 0x04 in the frame before */
    u32 m_Push;         /* 0x08 pressed in this frame */
    u32 m_Rel;          /* 0x0C released in this frame */
    int m_StickToCross; /* 0x10 the left stick counts as the direction buttons too */
    u8 m_Connected;     /* 0x14 */
    u32 m_Rep;          /* 0x18 m_On, repeated after a pause */
    u32 m_Onon;         /* 0x1C GUESS: m_On, repeated after a shorter pause */
    s8 m_RepTime[32];   /* 0x20 frames to the next one, for each bit */
    s8 m_OnonTime[32];  /* 0x40 */
    u8 m_RawRx;         /* 0x60 the sticks, turned round: 0xFF is left and up */
    u8 m_RawRy;         /* 0x61 */
    u8 m_RawLx;         /* 0x62 */
    u8 m_RawLy;         /* 0x63 */
    u8 m_PressUp;       /* 0x64 how hard the buttons are pressed */
    u8 m_PressDown;     /* 0x65 */
    u8 m_PressLeft;     /* 0x66 */
    u8 m_PressRight;    /* 0x67 */
    u8 m_PressTriangle; /* 0x68 */
    u8 m_PressCross;    /* 0x69 */
    u8 m_PressSquare;   /* 0x6A */
    u8 m_PressCircle;   /* 0x6B */
    u8 m_PressL1;       /* 0x6C */
    u8 m_PressR1;       /* 0x6D */
    u8 m_PressL2;       /* 0x6E */
    u8 m_PressR2;       /* 0x6F */
    s8 m_Lx;            /* 0x70 the sticks, 0 near the middle */
    s8 m_Ly;            /* 0x71 */
    s8 m_Rx;            /* 0x72 */
    s8 m_Ry;            /* 0x73 */
    f32 m_Angle;        /* 0x74 of the left stick */
    f32 m_WorldAngle;   /* 0x78 the same, seen from the camera */
};

/* the direction of the left stick and the right stick in KEY_INFO */
enum {
    STICK_R_UP = 0x1,
    STICK_R_DOWN = 0x2,
    STICK_R_LEFT = 0x4,
    STICK_R_RIGHT = 0x8,
    STICK_L_UP = 0x10,
    STICK_L_DOWN = 0x20,
    STICK_L_LEFT = 0x40,
    STICK_L_RIGHT = 0x80
};

/* the meanings that count while the player cannot act */
#define KEY_MASK_SYSTEM 0x000F00807FF00000UL

/* the meanings that the menus use; a direction counts for the direction buttons and for the left stick */
#define KEY_MENU_START 0x0000000000200000UL /* closes them, too */
#define KEY_EVENT_SKIP 0x0000000000800000UL /* ends a scene */
#define KEY_MENU_UP 0x0001000001000000UL
#define KEY_MENU_DOWN 0x0002000002000000UL
#define KEY_MENU_RIGHT 0x0008000004000000UL
#define KEY_MENU_LEFT 0x0004000008000000UL
/* a direction without the one of the other stick, and two more buttons that turn a page */
#define KEY_LIST_UP 0x0001100001000000UL /* GUESS: the names; also with the button that turns a page */
#define KEY_LIST_DOWN 0x0002200002000000UL
#define KEY_LIST_RIGHT 0x0008800004000000UL
#define KEY_LIST_LEFT 0x0004400008000000UL
#define KEY_CURSOR_UP 0x0000000001000000UL
#define KEY_CURSOR_DOWN 0x0000000002000000UL
#define KEY_CURSOR_RIGHT 0x0000000004000000UL
#define KEY_CURSOR_LEFT 0x0000000008000000UL
#define KEY_PAGE_PREV 0x0000001000000000UL
#define KEY_PAGE_NEXT 0x0000010000000000UL
#define KEY_MENU_NEXT 0x0000010000000000UL /* the next page or picture, and the one before */
#define KEY_MENU_PREV 0x0000001000000000UL
#define KEY_MENU_DECIDE 0x0000000010000000UL
#define KEY_MENU_CANCEL 0x0000000020000000UL
#define KEY_MENU_CLEAR 0x0000000040000000UL /* GUESS: the name; a blow goes out of the combination */

#define KEY_MENU_DECIDE2 0x0000008000000000UL /* GUESS: the name; decides, too, in the title and for the memory card */
#define KEY_REEL_NEXT 0x0003010000000000UL /* GUESS: the name; the next blow of the reel */

#define KEY_TEST_GOLD 0x0000033000000000UL /* GUESS: the name; the games of the casino give gold in the test mode */

/* the four buttons that a sign on the screen can ask for, and all that act */
#define KEY_ACT_0 0x0000000800000000UL
#define KEY_ACT_1 0x0000000100000000UL
#define KEY_ACT_2 0x0000000200000000UL
#define KEY_ACT_3 0x0000000400000000UL
#define KEY_ACT_ALL 0x0000077F00000000UL

/* GUESS: the name. The first controller, by the meaning of the buttons; a bit for each of the 64 meanings */
struct KEY_INFO {
    u64 m_On;             /* 0x00 like m_Now, without those that are blocked */
    u32 m_Stick;          /* 0x08 */
    u32 m_StickOld;       /* 0x0C */
    u32 m_StickPush;      /* 0x10 */
    u64 m_Now;            /* 0x18 */
    u64 m_Old;            /* 0x20 */
    u64 m_Push;           /* 0x28 */
    u64 m_Rel;            /* 0x30 */
    u64 m_Onon;           /* 0x38 */
    u64 m_Rep;            /* 0x40 */
    u8 m_Unknown48[0x20]; /* 0x48 */
    u8 m_RawRx;           /* 0x68 */
    u8 m_RawRy;           /* 0x69 */
    u8 m_RawLx;           /* 0x6A */
    u8 m_RawLy;           /* 0x6B */
    u8 m_PressUp;         /* 0x6C */
    u8 m_PressDown;       /* 0x6D */
    u8 m_PressLeft;       /* 0x6E */
    u8 m_PressRight;      /* 0x6F */
    u8 m_PressTriangle;   /* 0x70 */
    u8 m_PressCross;      /* 0x71 */
    u8 m_PressSquare;     /* 0x72 */
    u8 m_PressCircle;     /* 0x73 */
    u8 m_PressL1;         /* 0x74 */
    u8 m_PressR1;         /* 0x75 */
    u8 m_PressL2;         /* 0x76 */
    u8 m_PressR2;         /* 0x77 */
    s8 m_Lx;              /* 0x78 */
    s8 m_Ly;              /* 0x79 */
    s8 m_Rx;              /* 0x7A */
    s8 m_Ry;              /* 0x7B */
    f32 m_Angle;          /* 0x7C */
    f32 m_WorldAngle;     /* 0x80 */
    u8 m_Unknown84[4];    /* 0x84 */
    f32 m_AngleOld;       /* 0x88 */
    int m_Turn;           /* 0x8C how far the left stick was turned in this frame, 0 to 8 */
};

/* GUESS: the name. What scePadRead() gives */
union PAD_DATA {
    enum {
        SIZE = 32
    };
    u8 m_Byte[SIZE];
    struct {
        u8 m_Error;    /* 0x0 */
        u8 m_Id;       /* 0x1 */
        u16 m_Button;  /* 0x2 a bit is 0 while the button is held */
        u32 m_Stick;   /* 0x4 */
    };
};

/* GUESS: the name. How far a controller has been set up */
struct PAD_SETUP {
    /* m_Step */
    enum {
        STEP_FIND = 0,
        STEP_MODE_CHECK = 1,
        STEP_MODE_SET = 2,    /* to ID_ANALOG, for good */
        STEP_MODE_WAIT = 3,
        STEP_ALIGN_SET = 4,   /* which motor has which byte */
        STEP_ALIGN_WAIT = 5,
        STEP_PRESS_CHECK = 6,
        STEP_PRESS_SET = 7,   /* how hard the buttons are pressed comes with the data */
        STEP_PRESS_WAIT = 8,
        STEP_END = 9
    };
    enum {
        FLAG_READY = 0x1,
        FLAG_FOUND = 0x2,
        FLAG_ANALOG = 0x4,
        FLAG_MODE = 0x8,
        FLAG_MODE_SET = 0x10,
        FLAG_ALIGN = 0x20,
        FLAG_PRESS = 0x40
    };
    /* what scePadInfoMode() gives as InfoModeCurID */
    enum {
        ID_DIGITAL = 4,
        ID_ANALOG = 7
    };

    u16 m_Step;       /* 0x00 */
    u16 m_Id;         /* 0x02 */
    u8 m_Unknown4[8]; /* 0x04 */
    u32 m_Flag;       /* 0x0C */
    u8 m_Align[6];    /* 0x10 */
};

/* GUESS: the name. One vibration */
struct PAD_ACT {
    enum {
        FLAG_SMALL = 0x1, /* the small motor */
        FLAG_LARGE = 0x2, /* the large motor */
        FLAG_FADE = 0x4   /* from m_Start to m_End */
    };

    u8 m_Flag;        /* 0x0 */
    u8 m_Power;       /* 0x1 */
    u8 m_Start;       /* 0x2 */
    u8 m_End;         /* 0x3 */
    u16 m_Delay;      /* 0x4 */
    u16 m_Time;       /* 0x6 */
    u8 m_Unknown8[2]; /* 0x8 */
    s16 m_Step;       /* 0xA in sixteenths */
    s16 m_Sum;        /* 0xC */
    u8 m_UnknownE[2]; /* 0xE */
};

/* GUESS: the name. The file with the programs for the other processor (IOP) */
struct IRX_FILE {
    struct ENTRY {
        char m_Name[16];    /* 0x00 */
        u32 m_Offset;       /* 0x10 from the start of the file */
        u32 m_Size;         /* 0x14 */
        u8 field_0x18[0x8]; /* 0x18 */
    };

    u8 field_0x00[0x8]; /* 0x00 */
    int m_Num;          /* 0x08 */
    u8 field_0x0c[0x4]; /* 0x0C */
    ENTRY m_Entry[1];   /* 0x10 m_Num of them */
};

class classPAD_WORK {
public:
    enum {
        ACT_NUM = 32
    };

    classPAD_WORK() { m_pIrx = 0; }
    /* GUESS: the names of the next five */
    void rebootIop();
    void loadModules();
    int loadModule(const char *name, int argLen, const char *arg); /* from the file, else from the disc; below 0: failed */
    void loadIrxFile();
    void freeIrxFile();
    void systemInit(); /* loads the modules for the controllers. GUESS: the names of this and the next */
    void update();     /* move(), but not while the disc has an error */
    void init();
    void move();
    bool isConnected(int port);
    void setKey(KEY_INFO *pKey, PAD_INFO *pPad);
    int setTurn(KEY_INFO *pKey);
    void stopKey(KEY_INFO *pKey);
    void stopKeyEvent(KEY_INFO *pKey);
    void setPad(PAD_INFO *pPad, int port);
    void Pad_act_set(u32 act, u32 time);
    void moveAct();
    void moveAct(u32 no);
    void stopAct(u32 no);
    void Pad_act_all_stop();
    void replay();

    u8 m_Buffer[scePadDmaBufferMax] __attribute__((aligned(64)));  /* 0x000 */
    PAD_DATA m_Data;                                               /* 0x100 */
    u8 m_Unknown120[0x20];                                         /* 0x120 */
    int m_State[2];                                                /* 0x140 */
    PAD_SETUP m_Setup;                                             /* 0x148 */
    PAD_ACT m_Act[ACT_NUM];                                        /* 0x160 */
    u8 m_Motor[6];                                                 /* 0x360 */
    u8 m_Buffer2[scePadDmaBufferMax] __attribute__((aligned(64))); /* 0x380 */
    PAD_DATA m_Data2;                                              /* 0x480 */
    PAD_SETUP m_Setup2;                                            /* 0x4A0 */
    u8 m_ActOn;                                                    /* 0x4B8 the option for the vibration */
    u8 m_Unknown4B9[7];                                            /* 0x4B9 */
    IRX_FILE *m_pIrx;                                              /* 0x4C0 */
    /* size 0x500 */
};

extern classPAD_WORK g_ps2;

void KeyStop();

/* GUESS: the bits of KEY_INFO that count as three of the buttons; they follow the language */
extern u64 KeyMask0;
extern u64 KeyMask1;
extern u64 KeyMask2;

#endif
