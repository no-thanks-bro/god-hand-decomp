/* An enemy of the room, found by its number: a room can use it before the enemy exists and after it is gone. */
#ifndef CEMWRAP_H
#define CEMWRAP_H

#include "types.h"
#include "cObj.h"
#include "cEm00.h"
#include "vec.h"

class cEmBase;

class cEmWrap {
public:
    cEmWrap(u8 no) { m_No = no; }

    u8 getNo() const { return m_No; } /* GUESS: the name */
    bool searchEm(); /* sets m_pEm; false: there is no such enemy */
    void setPos(const cVec &pos);
    void setPos(const cVec &pos, f32 angY);
    cVec &getPos();
    cVec &getRot();
    int release(); /* 0: there was none */
    void setMutekiTimer(f32 time); /* cannot be hurt for that time */
    void setSuspend(bool on);
    void setLockOff(bool on);
    void setDead();
    bool isDead(); /* also when there is no such enemy */
    void StartAction();
    void SetVital(int vital);
    void SetVitalMax(int vital);
    int GetVital();
    int GetVitalMax();
    void setDropItem(eObjId id);
    void setScrCollEnable(bool on);
    void SetRaderType(s8 type);
    bool CkActive();
    void setGoto(const cVec &pos, EM00_GOTO_TYPE type, u32 isStart, f32 time);
    int ckGoto();
    void SetKeepPos(const cVec &pos);
    void SetKeepLength(f32 length);
    void clearNoMove();
    void StartEscape();
    void SetEscPos(const cVec &pos);
    void setAlphaMode(bool on);

    u8 m_No;        /* 0x0 */
    cEmBase *m_pEm; /* 0x4 */
};

#endif
