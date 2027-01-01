/* The game in the room r301: four cannons shoot at the player, who kicks the balls back at the mast of the ship. */
#ifndef R301CANNONGAME_H
#define R301CANNONGAME_H

#include "types.h"
#include "cCamera.h"
#include "cObj.h"
#include "r301CannonBall.h"
#include "r301CannonGameId.h"
#include "vec.h"

static const cVec MastPos(MAST_POS_X, MAST_POS_Y, MAST_POS_Z);

class cR301CannonGame {
public:
    enum {
        CANNON_NUM = 4,
        BALL_NUM = 5
    };
    enum eCannon {
        CANNON_UP,
        CANNON_DOWN,
        CANNON_RIGHT,
        CANNON_LEFT
    };
    /* m_Mode */
    enum eMode {
        MODE_START_WAIT,
        MODE_START,
        MODE_GAME,
        MODE_MAST_BREAK_DOWN,
        MODE_GAME_END
    };
    /* m_Step of each mode */
    enum { /* MODE_START */
        START_INIT,
        START_PLAYER, /* he goes to his place */
        START_SCENE,
        START_SCENE_WAIT,
        START_FADE_OUT_WAIT,
        START_FADE_IN,
        START_HELP,
        START_HELP_WAIT,
        START_COUNT_DOWN
    };
    enum { /* MODE_GAME */
        GAME_START,
        GAME_WAVE,
        GAME_SHOOT,
        GAME_WAVE_END /* waits until all balls are gone */
    };
    enum { /* MODE_MAST_BREAK_DOWN */
        BREAK_START,
        BREAK_SCENE_WAIT,
        BREAK_FADE_OUT_WAIT,
        BREAK_FADE_IN,
        BREAK_END
    };
    enum { /* MODE_GAME_END */
        END_START,
        END_PLAYER, /* he can move as usual again */
        END_WAIT
    };
    /* the numbers of the bits in m_Flag */
    enum {
        BIT_END = 0,         /* the mast is down */
        BIT_READY = 1,       /* the player stands at the place; the room shows its scene */
        BIT_SCENE_END = 2,   /* that scene is over; from the room */
        BIT_PL_DAMAGE = 3,   /* a ball hit the player in this frame */
        BIT_BREAK = 4,       /* the mast falls; the room shows its scene */
        BIT_BREAK_END = 5,   /* that scene is over; from the room */
        BIT_ID = 6           /* m_Id is there */
    };
    /* ChkReflectKeyInput */
    enum {
        KEY_INPUT_FAR,   /* the ball is too far away */
        KEY_INPUT_NONE,
        KEY_INPUT_NEAR,  /* too late */
        KEY_INPUT_OK,
        KEY_INPUT_WRONG
    };

    cR301CannonGame();
    ~cR301CannonGame();
    void Initialize();
    void Main();
    void ExecStartWait();
    void ExecStart();
    void ExecGame();
    void ExecMastBreakDown();
    void ExecGameEnd();
    void ChkMastCannonBallHit();
    cR301CannonBall *CreateCannonBall(u16 cannon);
    void DeleteCannonBall(u16 no);
    int ChkReflectKeyInput(cR301CannonBall *pBall);
    void ChkPlCannonBallHit();
    void ChkCannonBallReflect();
    void SetCannonGameCamera(cVec pos, cVec target);
    void ClearCannonGameCamera();

    /* GUESS: the name */
    void SetMode(int mode) {
        m_Step = 0;
        m_Mode = mode;
        m_Flag = 0;
    }

    const cVec &getMove(u16 cannon) const { return m_Move[cannon]; } /* GUESS: the name */

    cObj *m_pCannon[CANNON_NUM];        /* 0x000 */
    cR301CannonBall m_Ball[BALL_NUM];   /* 0x010 */
    cR301CannonBall *m_pBall[BALL_NUM]; /* 0x04C those of this wave, in the order in which they came */
    cCamera *m_pCamera;                 /* 0x060 */
    cObj *m_pMast;                      /* 0x064 */
    int m_MastHitNum;                   /* 0x068 */
    int m_MastHitMax;                   /* 0x06C so many hits bring it down */
    int m_MastHitTimer;                 /* 0x070 until the next ball counts */
    int m_WaveTimer;                    /* 0x074 until the next wave */
    int m_BallTimer;                    /* 0x078 until the next ball */
    int m_WaveBallNum;                  /* 0x07C */
    int m_WaveBallCount;                /* 0x080 how many of them were shot */
    int m_WaveHitNum;                   /* 0x084 how many of them hit the mast */
    int m_BallInterval;                 /* 0x088 */
    u8 m_Wave;                          /* 0x08C */
    u8 m_WaveMax;                       /* 0x08D */
    int m_BreakTimer;                   /* 0x090 */
    int m_Mode;                         /* 0x094 */
    int m_Step;                         /* 0x098 of the mode, START_INIT ... */
    u32 m_Flag;                         /* 0x09C */
    int m_HelpTimer;                    /* 0x0A0 */
    cVec m_Move[CANNON_NUM];            /* 0x0B0 how a ball leaves each cannon */
    f32 m_Gravity;                      /* 0x0F0 */
    r301CannonGameId m_Id;              /* 0x100 */
    u8 field_0x450;                     /* 0x450 */
    /* size 0x460 */
};

#endif
