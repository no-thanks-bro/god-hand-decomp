/* The camera behind the player. */
#ifndef CPLCAMERA_H
#define CPLCAMERA_H

#include "types.h"
#include "cMotCamera.h"

class cObj;

/* where the camera is against an object */
struct SET_PL_CAM_ZOOM_OUT_PARAM {
    cObj *m_pObj;  /* 0x00 */
    cVec m_Offset; /* 0x10 the point it looks at */
    cVec m_Rot;    /* 0x20 added to the rotation of the object */
    f32 m_Dist;    /* 0x30 from that point */
    /* size 0x40 */
};

class cPlCamera : public cMotCamera {
public:
    /* m_Mode. GUESS: the names */
    enum {
        MODE_NORMAL,
        MODE_SUBJECTIVE /* through the eyes of the player */
    };
    /* m_SubjectiveStep */
    enum {
        SUBJECTIVE_START, /* the camera goes to the eyes */
        SUBJECTIVE_LOOK
    };
    /* the numbers of the bits of m_PlFlag */
    enum {
        PL_FLAG_SUBJECTIVE_START, /* GUESS: SUBJECTIVE_START still runs */
        PL_FLAG_1
    };

    cPlCamera();
    virtual void calc();
    virtual ~cPlCamera();

    void SetNormalZoomOutMode(SET_PL_CAM_ZOOM_OUT_PARAM *pParam, bool keep); /* pParam 0: as usual; keep: starts from the last camera */
    void setCamUpdate(u32 keep);
    /* GUESS: all names that follow */
    void moveNormal();
    void calcNormal();
    void calcFixedAngle();
    void dispParam();
    void moveSubjective();
    void startSubjective();
    void lookSubjective();

    SET_PL_CAM_ZOOM_OUT_PARAM m_Now;        /* 0x3F0 */
    SET_PL_CAM_ZOOM_OUT_PARAM m_Normal;     /* 0x430 what m_Now goes to */
    SET_PL_CAM_ZOOM_OUT_PARAM m_Subjective; /* 0x470 */
    SET_PL_CAM_ZOOM_OUT_PARAM field_0x4b0;  /* 0x4B0 */
    int m_SubjectiveStep;                   /* 0x4F0 */
    cVec m_SubjectivePos;                   /* 0x500 */
    f32 m_AddHeight;                        /* 0x510 */
    f32 m_AddHeightWall;                    /* 0x514 */
    int m_KindOffTime;                      /* 0x518: GUESS: the name; frames in which no row of the tables counts, only m_Normal; nothing sets it */
    int m_KindTime;                         /* 0x51C: frames for which the row of the tables counts; at 0 the camera goes back to m_Normal */
    int m_Mode;                             /* 0x520 */
    int m_ModeOld;                          /* 0x524 */
    int m_PlFlag;                           /* 0x528 */
    int m_SubjectiveTime;                   /* 0x52C */
    /* size 0x530 */
};

#endif
