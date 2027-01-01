/* The state of the whole game. */
#ifndef SYS_H
#define SYS_H

#include "pad.h"
#include "types.h"
#include "vec.h"
#include "bit.h"
#include "libgraph.h"

class pl00;
class pl01;

/* rooms with their own place in the game, m_RoomNo. GUESS: the names */
enum {
    ROOM_TITLE = 0x20,
    ROOM_RESULT = 0x21, /* the time and the gold at the end of a stage */
    ROOM_CLEAR = 0x22,  /* what the end of the game opens, and saving */
    ROOM_ENDING = 0x23  /* the film at the end, then ROOM_CLEAR */
};

/* GUESS: the name of this class; the game has none for it */
class cSys {
public:
    enum {
        MASK584_SEPIA = 0x20000,        /* m_Flag584 by its value, as below by the number */
        MASK584_NO_SCENE = 0x2000000,
        MASK584_BATTLE_GAME = 0x8000000,
        MASK584_INTERRUPT = 0x20000000,
        MASK588_JUKE_BOX_1 = 0x4000000, /* m_Flag588: FLAG584_JUKE_BOX_1 */
        FLAG58C_HOST_DLL = 0x400,  /* m_Flag58c[1]: the modules come from the PC of the developer */
        FLAG594_NO_OBJ = 0x10000,  /* m_Flag58c[2]: newObj makes none */
        FLAG594_NO_EM = 0x100000,  /* m_Flag58c[2]: the same for the objects in RoomHeap, first of all the enemies */
        FLAG594_NO_PARTS = 0x20000, /* m_Flag58c[2]: newParts gives none */
        FLAG594_NO_MESH = 0x40000,  /* m_Flag58c[2]: the same for the meshes of the models */
        FLAG594_NO_ALLOC = 0x80000, /* m_Flag58c[2]: no heap gives out memory */
        /* these make cCoreSave give another value than the saved one */
        MASK58C_KEEP_GOD_ITEM = 0x80000, /* m_Flag58c[0]: FLAG58C_KEEP_GOD_ITEM */
        FLAG594_COMBO_ST_MAX = 0x1000000, /* m_Flag58c[2] */
        FLAG594_ALL_SKILL = 0x800000,    /* m_Flag58c[2]: the player has every skill */
        FLAG594_GOLD_MAX = 0x2000000,    /* m_Flag58c[2] */
        FLAG598_ITEM_MAX = 0x8000000,    /* m_Flag58c[3]: the items for the vital, the tension and the reel */
        FLAG59C_CLEAR_GAME = 0x40000,    /* m_Flag58c[4]: as if the game was finished once */
        FLAG59C_CLEAR_STAGE = 0x80000    /* m_Flag58c[4]: as if every stage was cleared */
    };
    /* numbers of the bits of m_Flag584 */
    enum {
        FLAG584_MC_FILE = 2,     /* a saved game was found on the memory card at the start */
        FLAG584_ERR_PACKET = 21, /* cModel::setupModel failed: no memory for the packets, no mesh or no part was left */
        FLAG584_ERR_MESH = 22,
        FLAG584_ERR_PARTS = 23,
        FLAG584_GRAY = 5,        /* GUESS: this and the next: the picture has no colours */
        FLAG584_SEPIA = 17,      /* the picture is brown; r110 for the scene that was reserved */
        FLAG584_KEEP_LOADING = 8, /* GUESS: a jump leaves the messages open and the loading picture on */
        FLAG584_NO_SCENE = 25,   /* the lists of the scene are not drawn */
        FLAG584_HALF = 28,       /* GUESS: the picture has half the height, see makeDispPacket */
        FLAG584_INTERRUPT = 29,  /* GUESS: runs inside an interrupt */
        /* what the saved games have opened, see cMcSys::CheckOmakeFlag; 62 is kept, too, but never asked for */
        FLAG584_CLEAR = 63,      /* the game was finished: the bonus room is open */
        FLAG584_ALL_PAPER = 61,  /* all the papers were found */
        FLAG584_CLEAR_HARD = 60,
        FLAG584_CLEAR_NORMAL = 53, /* hard can be chosen */
        FLAG584_JUKE_BOX_0 = 59, /* the pages of the JukeBox; OBJ_ID_OMCA to OBJ_ID_OMCD open them */
        FLAG584_JUKE_BOX_1 = 58,
        FLAG584_JUKE_BOX_2 = 57,
        FLAG584_JUKE_BOX_3 = 56,
        FLAG584_BONUS_MOVIE = 54 /* GUESS: all films of cSubScrBonus can be seen, else the first only */
    };
    /* numbers of the bits of m_Flag58c */
    enum {
        /* GUESS: the names; the game only asks for these */
        FLAG58C_PL_NO_DAMAGE = 3, /* the player is not hurt, caught and does not fall */
        FLAG58C_KEEP_GOD_ITEM = 19, /* the reel holds every blow in its order, and a god item is not used up */
        FLAG58C_NO_SESCR = 24,   /* cSescr is silent */
        FLAG58C_NO_GAME = 31,    /* no scenario, no cockpit and no sub screen */
        FLAG58C_NO_ROOM_FUNC = 32, /* the functions of the room are not called */
        FLAG58C_NO_MESSAGE = 33, /* MessScript draws nothing and makes no sound */
        FLAG58C_NO_ROOM_SCENE = 53, /* the rooms leave out the scene at their beginning */
        FLAG58C_START_ROOM = 117, /* the game begins in m_RoomNo in place of the title */
        FLAG58C_START_TITLE = 152, /* it begins with the title all the same */
        FLAG58C_FORCE_JUMP = 102, /* behind the game over: the jump asks nothing, and nothing is saved */
        FLAG58C_ALL_GOD_REEL = 65,
        FLAG58C_DRAW_COLL = 91, /* draws the collision of the scenery */
        FLAG58C_NO_TEX = 11, /* no textures are sent */
        FLAG58C_E3 = 75 /* the version for a show, see cE3 */
    };
    enum {
        FLAG584_GAME_OVER = 3 /* number of a bit of m_Flag584. GUESS: the name; set at the end of the death of the player */
    };
    /* numbers of the bits of m_Flag5e4 */
    enum {
        FLAG5E4_SLOW = 14,      /* GUESS: the effects move with m_SpeedRate, too */
        FLAG5E4_KEEP_LEVEL = 22, /* the level of the game does not change */
        FLAG5E4_DOOR_JUMP = 25, /* the player goes through a door */
        FLAG5E4_MOVIE = 18,     /* a film was started and not stopped */
        FLAG5E4_SAVE_LOAD = 62, /* a screen for saving or loading is asked for or open */
        FLAG5E4_MC_TASK = 63    /* the task of the memory card runs */
    };

    enum {
        STOPFLAG_EM_MOVE = 0x40000000, /* m_StopFlag[0]: what hangs on the enemies stands still */
        STOPFLAG_PL_CAMERA = 0x80000000, /* m_StopFlag[0]: the camera behind the player stands still */
        STOPFLAG_CAMERA = 0x800000,      /* m_StopFlag[0]: all cameras that move by themselves stand still */
        STOPFLAG2_EM_DISP = 0x40000000, /* m_StopFlag2: it is not drawn */
        STOPFLAG2_PL01_DISP = 0x200000, /* m_StopFlag2: the hair of the player is not drawn */

        STOP_PICTURE = 15,       /* GUESS: the finished picture is not brought to the screen */
        STOP_SE = 6,             /* GUESS: the volume and the place of the sounds that play stay as they are */
        STOP_LIGHT2 = 83,        /* bit 19 of m_StopFlag2: cWorldLight, as STOP_LIGHT */
        NOSTOP_PICTURE = 16,     /* for bitCkTop(): STOP_PICTURE */
        STOP_KEY_EVENT = 4,      /* number of a bit of m_StopFlag: only the buttons of the system count */
        STOP_REPLAY = 5,         /* number of a bit: a record is played in place of the controller */
        STOP_PAD2 = 24,          /* GUESS: number of a bit: the second controller gives nothing; now it never does */
        STOP_KEY = 25,           /* number of a bit: the same as STOP_KEY_EVENT, but not while a record is played */

        /* for bitCkTop(), which counts from the highest bit */
        NOSTOP_VIB = 5,       /* m_StopFlag: the vibrations wait */
        NOSTOP_KEY = 6,       /* m_StopFlag: STOP_KEY */
        NOSTOP_ACT_BTN = 9,   /* m_StopFlag: the action button stays as it is */
        NOSTOP2_ACT_BTN = 11, /* m_StopFlag2: there is no action button */
        NO584_INTERRUPT = 2,  /* m_Flag584: FLAG584_INTERRUPT */
        NO584_SEPIA = 14,
        NO584_JUKE_BOX_0 = 36,
        NO584_JUKE_BOX_1 = 37,
        NO584_JUKE_BOX_2 = 38,
        NO584_JUKE_BOX_3 = 39,
        NO58C_NO_VIB = 4,     /* m_Flag58c: no vibration */
        NO58C_NO_FOG = 12,    /* m_Flag58c */
        NO598_NO_LIGHT = 107, /* m_Flag58c: the scenery is as bright as its own colours */
        NO594_KEY_TYPE_2 = 20 /* m_Flag58c[2]: the second arrangement of the buttons, whatever m_Language says */
    };

    enum { /* m_StopFlag by the number of the bit: what stands still. GUESS: the names of these and of all that follow */
        STOP_TIME = 13, /* cWorldTime */
        STOP_LIGHT = 14, /* cWorldLight */
        STOP_SCENARIO = 16, /* cScenario: no tasks of the room */
        STOP_OBJ = 17, /* everything that MoveObj moves but the scenery */
        STOP_COCKPIT = 18, /* cCockpit, all but its message */
        STOP_MESSAGE = 19, /* cMessage */
        STOP_SCE_AT = 20, /* the units of cSceAtManager */
        STOP_HIDE_MODEL = 21, /* HideModelMgr */
        STOP_ACT_BTN = 22, /* the action button stays as it is */
        STOP_CAMERA = 23, /* all cameras that move by themselves */
        STOP_VIB = 26, /* the vibrations wait */
        STOP_SCROLL = 27, /* the scenery */
        STOP_EFFECT = 28, /* the effects, and no new ones */
        STOP_OM = 29, /* the objects, cOmBase */
        STOP_EM = 30, /* the enemies */
        STOP_PL = 31 /* the player */
    };
    enum { /* m_StopFlag for bitCkTop(), counted from the highest bit */
        NOSTOP_PL = 0,
        NOSTOP_EM = 1,
        NOSTOP_OM = 2,
        NOSTOP_EFFECT = 3,
        NOSTOP_SCROLL = 4,
        NOSTOP_SCE_AT = 11,
        NOSTOP_MESSAGE = 12,
        NOSTOP_COCKPIT = 13,
        NOSTOP_OBJ = 14,
        NOSTOP_LIGHT = 17,
        NOSTOP_SUB_SCR = 43 /* the sub screen */
    };
    enum { /* m_StopFlag[0] by its value */
        STOPFLAG_MESSAGE = 0x80000,
        STOPFLAG_HIDE_MODEL = 0x200000,
        STOPFLAG_KEY = 0x2000000,
        STOPFLAG_SCROLL = 0x8000000,
        STOPFLAG_EFFECT = 0x10000000,
        STOPFLAG_OM = 0x20000000
    };
    enum { /* m_StopFlag2 by the number of the bit: what is not drawn */
        STOP2_FADE = 17, /* classFADE */
        STOP2_ACT_BTN = 20, /* the action button */
        STOP2_PL01 = 21, /* the hair of the player */
        STOP2_SHADOW = 22, /* the shadows */
        STOP2_MODEL = 23, /* the models */
        STOP2_COCKPIT = 25, /* cCockpit, all but its message */
        STOP2_FILTER = 26, /* the filters */
        STOP2_SCROLL = 27, /* the scenery */
        STOP2_EFFECT = 28, /* the effects */
        STOP2_OM = 29, /* the objects */
        STOP2_EM = 30, /* the enemies */
        STOP2_PL = 31 /* the player */
    };
    enum { /* m_StopFlag2 for bitCkTop() and stopCk() */
        NOSTOP2_PL = 0,
        NOSTOP2_EM = 1,
        NOSTOP2_OM = 2,
        NOSTOP2_EFFECT = 3,
        NOSTOP2_SCROLL = 4,
        NOSTOP2_FILTER = 5,
        NOSTOP2_COCKPIT = 6,
        NOSTOP2_MODEL = 8,
        NOSTOP2_SHADOW = 9,
        NOSTOP2_PL01 = 10,
        NOSTOP2_HP_BAR = 13, /* the bars over the enemies */
        NOSTOP2_FADE = 14
    };
    enum { /* m_StopFlag2 by its value */
        STOPFLAG2_HP_BAR = 0x40000, /* the bars over the enemies */
        STOPFLAG2_MODEL = 0x800000,
        STOPFLAG2_FILTER = 0x4000000,
        STOPFLAG2_OM = 0x20000000
    };
    enum { /* m_Flag5e4 by the number of the bit */
        FLAG5E4_EVENT_MOVE = 0, /* from cEvent::movePlayInit to movePlayQuit */
        FLAG5E4_SKIP = 4, /* a scene is skipped, until skipTask is done */
        FLAG5E4_SOFT_EVENT = 6, /* cScenario::startSoftEvent, until endSoftEvent */
        FLAG5E4_NO_SESCR = 11, /* GUESS: cSescr is silent, until the next cSnd::SetSescr */
        FLAG5E4_TITLE = 14, /* the title, r020 */
        FLAG5E4_ROOM_JUMP = 15, /* from cDoor::jump until the player is placed in the next room */
        FLAG5E4_EFFECT_STOP = 16, /* the effects stand still and are not drawn */
        FLAG5E4_SOFT_EVENT_PLAY = 19, /* the soft event is a scene, SOFT_EVENT_PLAY */
        FLAG5E4_NO_SUB_SCR = 21, /* the sub screen and the shop cannot be opened */
        FLAG5E4_SUSPEND = 24, /* the enemies and the objects are put away for a scene */
        FLAG5E4_EFFECT_MOVE = 26, /* with FLAG5E4_EFFECT_STOP: those that belong to the scene go on */
        FLAG5E4_SUB_SCR = 27, /* a sub screen is open */
        FLAG5E4_EVENT = 29, /* a scene plays, from cEvent::playStart to quit */
        FLAG5E4_UNPLAYABLE = 30 /* cEventEnv::setUnplayable: the player has no control */
    };
    enum { /* m_Flag5e4 counted from the highest bit */
        NO5E4_UNPLAYABLE = 1,
        NO5E4_EVENT = 2,
        NO5E4_SUB_SCR = 4,
        NO5E4_EFFECT_MOVE = 5,
        NO5E4_SUSPEND = 7,
        NO5E4_NO_SUB_SCR = 10,
        NO5E4_EFFECT_STOP = 15,
        NO5E4_SOFT_EVENT = 25,
        NO5E4_SAVE_LOAD = 33
    };
    enum { /* m_Flag5e4 by its value */
        MASK5E4_TITLE = 0x4000,
        MASK5E4_ROOM_JUMP = 0x8000,
        MASK5E4_SOFT_EVENT_PLAY = 0x80000,
        MASK5E4_SUSPEND = 0x1000000,
        MASK5E4_DOOR_JUMP = 0x2000000,
        MASK5E4_SUB_SCR = 0x8000000,
        MASK5E4_EVENT = 0x20000000,
        MASK5E4_UNPLAYABLE = 0x40000000
    };
    enum { /* m_Flag584 by the number of the bit; from 32 on it is in m_Flag588 */
        FLAG584_LOAD_DATA = 1, /* cMcLoad::setLoadData, until the first room */
        FLAG584_GAME_INIT = 4, /* from cGame::gameInit until the first room: no loading picture */
        FLAG584_LOADED = 6, /* a saved game was loaded, until its room is ready */
        FLAG584_PL_DATA = 7, /* the files of the player are known to cDataManager */
        FLAG584_FROM_TITLE = 9, /* until the first room behind the title is ready */
        FLAG584_PL_FILE = 10, /* LoadPlayerTask has read the files of the player */
        FLAG584_LOGO = 11, /* the logos were shown */
        FLAG584_RESET_KEY = 12, /* the buttons of the soft reset are still held */
        FLAG584_TEX_FILE = 13, /* LoadPlayerTask has read what every room needs */
        FLAG584_LOADING = 14, /* one of the tasks of the start reads; the soft reset waits */
        FLAG584_SOFT_RESET = 15, /* asked for */
        FLAG584_PL_BODY = 16, /* the player in his clothes was read */
        FLAG584_COMMON_SE = 18, /* LoadCoreTask has read the common sounds */
        FLAG584_CORE_FILE = 19, /* LoadCoreTask is done */
        FLAG584_EXTRA_GAME_END = 24, /* the player comes back from an extra game, until the room is ready */
        FLAG584_CONTINUE = 26, /* he goes on behind the game over, until the room is ready */
        FLAG584_BATTLE_GAME = 27, /* an extra game or a battle of the casino, the rooms are no check points */
        FLAG584_GAME_TASK = 31, /* gameTask runs */
        FLAG584_AFTER_RESET = 55 /* from a soft reset until the first room is ready */
    };
    enum { /* m_Flag584 counted from the highest bit */
        NO584_PL_BODY = 15,
        NO584_SOFT_RESET = 16,
        NO584_LOAD_DATA = 30
    };
    enum { /* m_Flag584 by its value */
        MASK584_EXTRA_GAME_END = 0x1000000,
        MASK584_CONTINUE = 0x4000000
    };
    enum { /* m_Flag58c by the number of the bit */
        FLAG58C_DRAW_IK = 0, /* draws the lines of IK */
        FLAG58C_TEST = 9, /* the tests of the developers in the casino */
        FLAG58C_NO_OM_SET = 59, /* the objects of the room are not made */
        FLAG58C_NO_EM_SET = 60, /* the enemies of the room are not made */
        FLAG58C_NO_PATH = 115, /* no PathFinding */
        FLAG58C_NO_SAVE = 127, /* nothing is saved or loaded */
        FLAG58C_RESET_OK = 148 /* the soft reset is allowed */
    };
    enum { /* m_Flag58c counted from the highest bit */
        /* GUESS: the names of the next eight */
        NO58C_NO_GAME = 0,      /* FLAG58C_NO_GAME */
        NO58C_NO_SCROLL = 5,    /* the scenery is not drawn */
        NO58C_NO_SCR_CLIP = 16, /* the scenery is drawn outside of the picture, too */
        NO58C_NO_EFFECT = 21,   /* the effects are not drawn */
        NO58C_SCR_NEAR = 24,    /* all pieces of the scenery are drawn as near ones */
        NO58C_EM50_TEST = 144,  /* both: OBJ_ID_EM50 in the room 0x45 has the energy of DebugParam and does not guard */
        NO58C_EM50_TEST2 = 145,
        NO58C_NO_LINE = 1, /* Draw_Line2 draws nothing */
        NO58C_NO_EM_DISP = 9, /* the enemies are not drawn */
        NO58C_DRAW_HIT = 26, /* draws the cylinders of hitCkCylinder */
        NO58C_NO_FILTER = 37, /* no filters */
        NO58C_E3 = 84,
        NO58C_NO_SAVE = 96
    };
    enum { /* m_Flag58c by its value */
        MASK58C_TEST = 0x200,
        MASK58C_NO_GAME = 0x80000000,  /* m_Flag58c[0]: FLAG58C_NO_GAME */
        FLAG590_NO_BIG_HIT = 0x800,    /* m_Flag58c[1]: no effect of cEmManage::SetBigHitEff. GUESS: the names of these three */
        FLAG594_MOJI_2 = 0x4000,       /* m_Flag58c[2]: the other picture with the letters of moji.cpp */
        FLAG594_PRINT_SPU = 0x10000000, /* m_Flag58c[2]: cSeData tells where the sounds go */
        FLAG594_E3 = 0x800
    };

    /* m_Language */
    enum {
        LANGUAGE_JP = 0, /* GUESS: its files have no mark */
        LANGUAGE_US = 1,
        LANGUAGE_EN = 2,
        LANGUAGE_FR = 3,
        LANGUAGE_GE = 4,
        LANGUAGE_IT = 5,
        LANGUAGE_SP = 6
    };

    bool isPal() const { return m_IsPal == 1; } /* GUESS: the name */
    u8 getStage() const { return m_Stage; } /* GUESS: the name */
    u16 getRoomNo() const { return m_RoomNo; } /* GUESS: the name */

    PAD_INFO m_Pad[2];                /* 0x000 the two controllers */
    u8 m_UnknownF8[0x80];             /* 0x0F8 */
    KEY_INFO m_Key;                   /* 0x178 what the player does, with the buttons in the order that the options give them */
    u8 m_Unknown208[0x8];             /* 0x208 */
    int m_FrameNo;                    /* 0x210 */
    int m_Field;                      /* 0x214 the half picture that is shown, 0 or 1 */
    u8 m_Unknown218[0x8];             /* 0x218 */
    sceGsDBuffDc m_DBuff;             /* 0x220 */
    u32 *m_pRoomHead;                 /* 0x550 GUESS: the name; the data of the room, it begins with the places of its parts */
    u32 *m_pTex;                      /* 0x554 GUESS: textures that are always there; [2] is the offset of the one for the parts of the screen */
    u32 *m_pSysData;                  /* 0x558 GUESS: the name; the file of what is always there, for SearchData */
    f32 m_FrameStep;                  /* 0x55C GUESS: a speed for each frame is multiplied by it */
    int m_Unknown560;                 /* 0x560 4, or 2 with 60 frames in a second */
    int m_FrameShift;                 /* 0x564 1 with 60 frames in a second, else 0: a time in frames is shifted to the left by it */
    u8 m_FramesPerSec;                /* 0x568 30 or 60 */
    u8 m_FrameRate;                   /* 0x569 GUESS: 1: 60 frames in a second, else 30 */
    int m_Language;                   /* 0x56C LANGUAGE_..., also the arrangement of the buttons: the first one for LANGUAGE_JP */
    u32 m_EventFrame;                 /* 0x570 how long a frame of a scene lasts, see SetEventFrame */
    f32 m_SpeedRate;                  /* 0x574 GUESS: how fast the game runs, 1: as usual; 0.1 after the battle of r406 */
    int m_IsPal;                      /* 0x578 1: the picture for PAL, see sceGsResetGraph; here never */
    int m_DispX;                      /* 0x57C GUESS: the names; moves the picture on the screen */
    int m_DispY;                      /* 0x580 */
    u32 m_Flag584;                    /* 0x584 FLAG584_... */
    u32 m_Flag588;                    /* 0x588 goes on with the bits of m_Flag584 */
    u32 m_Flag58c[5];                 /* 0x58C FLAG58C_...: tests of the developers; empty at the start of every frame */
    int m_SoftResetTime;              /* 0x5A0 frames for which its buttons are held */
    u32 *m_pRoomJumpTbl;              /* 0x5A4 where the player can appear in each room, see cRoomJump */
    u8 m_Unknown5A8[0x4];             /* 0x5A8 */
    u32 *m_pRoomData;                 /* 0x5AC the file of the room, for SearchData */
    union {
        u16 m_RoomNo;                 /* 0x5B0 the room that is played */
        struct {
            u8 m_Room;                /* 0x5B0 */
            u8 m_Stage;               /* 0x5B1 */
        };
    };
    u8 m_Unknown5B2[0x2];             /* 0x5B2 */
    u16 m_NextRoomNo;                 /* 0x5B4 */
    union {
        u16 m_LastRoomNo;                 /* 0x5B6 the room before this one; goes into the saved game */
        struct {
            u8 m_LastRoom;            /* 0x5B6 */
            u8 m_LastStage;           /* 0x5B7 */
        };
    };
    u8 m_JumpKind;                    /* 0x5B8 GUESS: the name; DOOR_JUMP::m_Kind of the way that led here */
    u8 m_DoorNo;                      /* 0x5B9 the door at which the player came in, 0xFF: none; DOOR_JUMP::m_DoorNo */
    u8 m_NextDoorNo;                  /* 0x5BA the same for m_NextRoomNo */
    u8 m_LastDoorNo;                  /* 0x5BB the same for m_LastRoomNo */
    u8 m_Unknown5BC[0x4];             /* 0x5BC */
    cVec m_NextPos;                   /* 0x5C0 where the player appears in the next room */
    f32 m_NextAngY;                   /* 0x5D0 */
    u16 m_ScrNearDist;                /* 0x5D4 how near a piece of the scenery is to be drawn as a near one; 20 at the start of a room */
    u8 m_Unknown5D6[0x2];             /* 0x5D6 */
    u32 m_StopFlag[2];                /* 0x5D8 GUESS: the bits that a sub screen sets while the game waits behind it */
    u32 m_StopFlag2;                  /* 0x5E0 GUESS: like m_StopFlag */
    u32 m_Flag5e4[2];                 /* 0x5E4 asked for by the number of the bit, FLAG5E4_... */
    u32 m_RoomWorkFlag;               /* 0x5EC the bits belong to the room that is played, which begins with none; the saved ones are in cRoomSave */
    u8 m_Unknown5F0[0x4];             /* 0x5F0 cleared with m_RoomWorkFlag */
    pl00 *m_pPlayer;                  /* 0x5F4 */
    pl01 *m_pHair;                    /* 0x5F8 GUESS: the name; the hair of the player */
    const void *m_pExtraTex;          /* 0x5FC GUESS: textures that the meshes get in place of their own ones */
    u8 m_ScrollMeshNum;               /* 0x600 how many of ScrollMesh are used */
    f32 m_Rand;                       /* 0x604 a new number from -1 to 1 for each frame */
    u32 *m_pEnv;                      /* 0x608 GUESS: the name; the part "ENV" of the file of the room */
    u32 m_BgColor;                    /* 0x60C 0x00BBGGRR, for BG_MODE_COLOR */
    u32 m_PickUpId;                   /* 0x610 GUESS: the name; the object that the player has just picked up, for one frame, else OBJ_ID_NONE */
};

extern cSys Sys;
inline cSys *getSys() { return &Sys; } /* GUESS: the name */

/* GUESS: the name; 14: classFADE stands still */
inline bool stopCk(u32 no) { return bitCkTop(&Sys.m_StopFlag2, no); }

/* one of the flags by its number. GUESS: the names */
inline bool isFlag58c(int no) { return bitCk(Sys.m_Flag58c, no); }
inline bool isFlag5e4(int no) { return bitCk(Sys.m_Flag5e4, no); }

#endif
