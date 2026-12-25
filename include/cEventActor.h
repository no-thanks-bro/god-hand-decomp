/* The figures of a scene. */
#ifndef CEVENTACTOR_H
#define CEVENTACTOR_H

#include "types.h"
#include "objId.h"

struct cEventActorCut;
struct cEventActorInfo;
class cEventActorWork;
class cGameObj;
class cObjBase;
class cOmWeapon;
class pl01;

struct cEventActorCut {
    u8 field_0x00; /* 0x000 */
    u8 field_0x01[0x3]; /* 0x001 */
    void *field_0x04;   /* 0x004 */
    void *field_0x08;   /* 0x008 */
    u8 field_0x0c;      /* 0x00C */
    u8 field_0x0d;      /* 0x00D */
    s16 field_0x0e;     /* 0x00E */
    void *field_0x10;   /* 0x010 */
    void *field_0x14;   /* 0x014 ? */
    u8 field_0x18;      /* 0x018 ? */
    u8 field_0x19;      /* 0x019 */
    s16 field_0x1a;     /* 0x01A */
    u8 field_0x1c[0x4]; /* 0x01C */
    int field_0x20;     /* 0x020 */
    /* size 0x24 or more */
};

struct cEventActorInfo {
    u8 field_0x00[0x4]; /* 0x000 */
    u8 field_0x04;      /* 0x004 ? */
    u8 field_0x05[0x3]; /* 0x005 */
    /* size 0x8 or more */
};

class cEventActor {
public:
    void setActorInfo(cEventActorInfo *, int);
    void setActorCut(cEventActorCut *, u32);
    void mapActorCut(cEventActorCut *, int, u32);
    int allocateWork();
    void suspendUnneededObj();
    void unsuspendAllObj();
    void startCreateObj();
    void threadCreateObj(void *);
    void moveCreateObj();
    int isEndCreateObj() const;
    int isEndNormal() const;
    void startReleaseObj();
    int isEndReleaseObj() const;
    void releaseWork();
    int getCrntCreateObjNo() const;
    void initPlay();
    void movePlay();
    void quitPlay();
    int getObjIndex(u16, u8) const;
    cObjBase *getObjPtr(u16, u8) const;
    int isMotionFrame(s8, u8, u8, f32) const;
    f32 getMotMainPassing(s8, u8, u8, f32) const;
    f32 getMotMainPassing(s8) const;
    int searchObj(eObjId);
    int getMainMotionLength(s8, int) const;
    int getLoopMotionLength(s8, int) const;
    int getLoopMotionLengthNoRepeat(s8, int) const;
    int isRepeatMotion(s8, int) const;
    int isHaveMainMotion(s8, int) const;
    void setSoftColor(u16, u8);
    int debugGetMotionLength(s8, u8, u8) const;
    int debugGetLoopMotionNo(s8, int) const;
    int ExtraInitialize(eObjId, int);
    void ExtraRelease(int);

    int field_0x00;              /* 0x000 */
    int field_0x04;              /* 0x004 */
    u8 crntCreateObjNo;          /* 0x008 */
    u8 field_0x09[0x3];          /* 0x009 */
    cEventActorInfo *field_0x0c; /* 0x00C ? */
    cEventActorCut *field_0x10;  /* 0x010 */
    cEventActorWork *field_0x14; /* 0x014 */
    u8 field_0x18[0x4];          /* 0x018 */
    /* size 0x1C */
};

class cEventActorWork {
public:
    void initPlay();
    void movePlay(int, f32);
    void movePlaySetMotionParam(int, f32);
    void movePlaySetColorParam(int, f32);
    void movePlayMotion();
    void movePlayColor();
    void movePlayPendulum();
    void movePlaySuspend();
    void quitPlay();
    int isMotionFrame(u8, u8, f32) const;
    f32 getMotMainPassing(u8, u8, f32) const;
    int getMainMotionLength(int) const;
    int getLoopMotionLength(int) const;
    int getMainColorLength(int) const;
    int getLoopColorLength(int) const;
    void ctrlChildObj(bool, bool);

    cObjBase *field_0x00;       /* 0x000 */
    int field_0x04;             /* 0x004 */
    u8 field_0x08;              /* 0x008 */
    s8 field_0x09;              /* 0x009 ? */
    s16 field_0x0a;             /* 0x00A ? */
    int field_0x0c;             /* 0x00C ? */
    f32 field_0x10;             /* 0x010 */
    int field_0x14;             /* 0x014 */
    int field_0x18;             /* 0x018 */
    f32 field_0x1c;             /* 0x01C */
    int field_0x20;             /* 0x020 */
    u16 field_0x24;             /* 0x024 */
    u8 field_0x26[0x2];         /* 0x026 */
    cGameObj *field_0x28;       /* 0x028 */
    pl01 *field_0x2c;           /* 0x02C */
    int field_0x30;             /* 0x030 */
    int field_0x34;             /* 0x034 ? */
    pl01 *field_0x38;           /* 0x038 ? */
    cOmWeapon *field_0x3c;      /* 0x03C */
    int field_0x40;             /* 0x040 */
    cEventActorCut *field_0x44; /* 0x044 ? */
    int field_0x48;             /* 0x048 ? */
    int field_0x4c;             /* 0x04C ? */
    /* size 0x50 or more */
};

extern cEventActor EventActor;

#endif
