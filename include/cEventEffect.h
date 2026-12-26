/* The effects of a scene. */
#ifndef CEVENTEFFECT_H
#define CEVENTEFFECT_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeq;
struct cEventSeqEffect;

struct cEventSeqEffect : public cEventSeq {
    /* m_Mode */
    enum {
        MODE_SET = 0,
        MODE_KILL_OBJ = 1,  /* those of the object go, slowly */
        MODE_KILL_OBJ0 = 2, /* at once */
        MODE_VANISH = 3
    };
    /* m_Flag */
    enum {
        FLAG_POS = 0x01,        /* place, part and size are given */
        FLAG_FIRST_LOOP = 0x02, /* only when the motion runs for the first time */
        FLAG_4 = 0x04
    };

    u16 m_SrcObjId;     /* 0x08 the object that it belongs to */
    u8 m_SrcObjNo;      /* 0x0A */
    s8 m_PartsNo;       /* 0x0B */
    int m_EffId;        /* 0x0C */
    u8 m_DataType;      /* 0x10 number in EffDataTypeTbl */
    u8 m_OwnerId;       /* 0x11 for KillEffect() */
    u8 m_Mode;          /* 0x12 */
    u8 m_Flag;          /* 0x13 */
    f32 m_Pos[3];       /* 0x14 */
    f32 m_Scale;        /* 0x20 */
    u8 field_0x24[0x4]; /* 0x24 */
    u8 m_VanishTime;    /* 0x28 GUESS: the name */
    u8 field_0x29[0x3]; /* 0x29 */
};

class cEventEffect : public cEventSeqPlayer<cEventSeqEffect> {
public:
    void registEffData(void *);
    void initPlay();
    void movePlay() const;
    void movePlaySeqDel(const cEventSeqEffect *) const;
    void movePlaySeqSet(const cEventSeqEffect *) const;
    void quitPlay();

    /* size 0x18 */
};

extern cEventEffect EventEffect;

#endif
