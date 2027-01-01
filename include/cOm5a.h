/* A door with a face: while the face is awake it bites and can be beaten. */
#ifndef COM5A_H
#define COM5A_H

#include "cOmBase.h"
#include "cOmSub.h"

class cDamageGive;
class cDamageTake;

class cOm5a : public cOmBase {
public:
    enum eOpenType {
        OPEN_TYPE_0, /* it opens upwards */
        OPEN_TYPE_1  /* downwards */
    };

    enum {
        PARTS_JAW_LEFT = 1,
        PARTS_JAW_RIGHT = 2
    };

    /* the layers of the meshes. GUESS: the names */
    enum {
        LAYER_SLEEP = 1,
        LAYER_FACE_0 = 2, /* the more it was hurt since it last bit, the angrier */
        LAYER_FACE_1 = 3,
        LAYER_FACE_2 = 4,
        LAYER_DEAD = 5
    };

    /* values of m_FaceStep */
    enum {
        FACE_STAY = 0,
        FACE_OPEN = 1,
        FACE_CLOSE = 2
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_OPEN = 1,
        R0_CLOSE = 2,
        R0_END = 3,
        R0_DIE = 4
    };

    /* values of m_Rno1 in R0_wait */
    enum {
        R1_WAIT = 0,
        R1_BITE = 1
    };

    /* values of m_Rno1 in R0_open and R0_close: the jaws fall open, then the whole thing moves away */
    enum {
        OPEN_INIT = 0,
        OPEN_JAW = 1,
        OPEN_WAIT = 2, /* until m_Timer is over */
        OPEN_MOVE = 3,
        CLOSE_INIT = 0,
        CLOSE_MOVE = 1
    };

    /* values of m_Rno2 in R1_bite */
    enum {
        BITE_INIT = 0,
        BITE_WAIT = 1,
        BITE_SHAKE_OPEN = 2, /* the jaws tremble before it bites */
        BITE_SHAKE_CLOSE = 3,
        BITE_OPEN = 4,
        BITE_CLOSE = 5,
        BITE_END = 6
    };

    cOm5a();
    virtual ~cOm5a();
    virtual int Initialize();
    virtual void Move();
    void setClose();
    void setOpenFix();  /* open at once */
    void setCloseFix(); /* closed at once */
    u8 isOpen();
    u8 isActive(); /* it moves */
    void setOpenType(eOpenType type);
    void setFaceOpen();
    void setFaceClose();
    /* GUESS: the names from here on */
    void updateMesh();
    void moveShake();
    void R0_wait();
    void R1_wait();
    void R1_bite();
    void R0_open();
    void R0_close();
    void R0_end();
    void R0_die();
    void setOpenHeight(f32 height);

    eOpenType m_OpenType;       /* 0x600 */
    f32 m_FaceRate;             /* 0x604 from 0 to 1 while the face changes */
    int m_FaceStep;             /* 0x608 */
    u8 m_IsFaceOpen;            /* 0x60C */
    u8 m_IsOpen;                /* 0x60D */
    u8 m_IsActive;              /* 0x60E */
    s16 m_ShakeTimer;           /* 0x610 frames */
    f32 m_ShakePosY;            /* 0x614 the height before it shakes */
    int m_DamageSum;            /* 0x618 since it last bit */
    s16 m_Timer;                /* 0x61C */
    s16 m_BiteTimer;            /* 0x61E */
    s8 m_BiteNum;               /* 0x620 how often it has bitten without a pause */
    s8 m_HealTimer;             /* 0x621 frames until the next hit point comes back */
    cDamageTake *m_pDamageTake; /* 0x624 */
    cDamageGive *m_pDamageGive; /* 0x628 */
    cOmSub m_Sub;               /* 0x630 */
    f32 m_OpenHeight;           /* 0x790 how far it moves */
    f32 m_JawAng;               /* 0x794 */
    f32 m_JawSpeed;             /* 0x798 */
    /* size 0x7A0 */
};

#endif
