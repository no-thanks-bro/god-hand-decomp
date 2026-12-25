#ifndef CEM00_H
#define CEM00_H

#include "types.h"
#include "cEmBase.h"

/* how an enemy goes to a place; the names are not known yet */
enum EM00_GOTO_TYPE {
    EM00_GOTO_0,
    EM00_GOTO_1,
    EM00_GOTO_2,
    EM00_GOTO_3,
    EM00_GOTO_4,
    EM00_GOTO_6 = 6,
    EM00_GOTO_9 = 9,
    EM00_GOTO_10,
    EM00_GOTO_11,
    EM00_GOTO_12,
    EM00_GOTO_15 = 15
};

/* an enemy that fights like a man; only what other files use so far */
class cEm00 : public cEmBase {
public:
    cEm00();
    virtual ~cEm00();
    virtual bool isClip() const;
    virtual void Release();
    virtual void Move();
    virtual void setSuspend(bool suspend);
    virtual cVec *getLockOnPos();
    virtual void setPos(const cVec &pos);
    virtual int setup(const SET_EM_DATA *pSet, cEmBase *pParent);
    virtual void vfunc_20();
    virtual cDamageTake *getDamageTake() { return m_pDamageTake; }
    virtual int setAnger();
    virtual int isDamage();
    virtual int vfunc_26();
    virtual void StartAction();
    virtual int isDeadHit();
    void offSunglass(bool a);
    void setEm65Separate();
    void setGoto(const cVec &pos, EM00_GOTO_TYPE type, u32 a, f32 b);
    int ckGoto();
    bool CkActive();
    void SetKeepPos(const cVec &pos);
    void SetKeepLength(f32 length);
    void clearNoMove();
    void setLockOff(bool on);
    void setAlphaMode(bool on);
    void setR302Switch(); /* he goes to the switch of the gates in the room r302 */
    void setR608EventEnd(); /* he stands as after the scene with the bridge in the room r608 */
    void setNoLost();
    int ckBananaDance();
    bool isClothWind(); /* GUESS: the name; for the kind OBJ_ID_EM11 only: cEm12 blows its cloth up */

    u8 field_0x670[0x28];       /* 0x670 */
    cDamageTake *m_pDamageTake; /* 0x698 */
    u8 field_0x69c[0x12E4];     /* 0x69C */
    /* size 0x1980 */
};

#endif
