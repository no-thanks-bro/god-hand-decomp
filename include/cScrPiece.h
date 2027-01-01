/* The pieces of the objects of the scenery that break. */
#ifndef CSCRPIECE_H
#define CSCRPIECE_H

#include "types.h"
#include "cEmManage.h"
#include "mtx.h"
#include "vec.h"

/* One piece of a broken object while it flies away.
   GUESS: the names of this class and of its members; the game has none for them */
class cScrPiece {
public:
    cScrPiece() { setActive(0); }
    /* lets the piece fly from where its joint is */
    void start(cMatrix *mtx, const cVec &speed, const cVec &rotSpeed, f32 gravity) {
        setActive(1);
        setMat(mtx);
        MtxGetTrans(m_Pos, *mtx);
        MtxGetRotVec(m_Rot, *mtx, 0);
        setSpeed(speed);
        setRotSpeed(rotSpeed);
        setScale(cVec(1.0f, 1.0f, 1.0f));
        m_Gravity = gravity;
    }
    void move() {
        if (isActive() == true) {
            f32 rate = g_EmManage.GetSpeedRate();
            m_Pos += m_Speed * rate;
            m_Rot += m_RotSpeed * rate;
            Adjust_theta_vec(m_Rot);
            cMatrix mtx;
            MtxInitRotVec(mtx, m_Rot, 0);
            MtxSetTrans(mtx, m_Pos);
            MtxMulScaleVec(mtx, mtx, m_Scale);
            MtxCopy(*m_pMat, mtx);
            m_Speed.y += m_Gravity * rate;
            if (m_Speed.y < -1000.0f) {
                setActive(0);
            }
        }
    }
    void setActive(u8 active) { m_Active = active; }
    u8 isActive() { return m_Active; }
    void setSpeed(const cVec &speed) { m_Speed = speed; }
    void setRotSpeed(const cVec &rotSpeed) { m_RotSpeed = rotSpeed; }
    void setScale(const cVec &scale) { m_Scale = scale; }
    void setMat(cMatrix *mtx) { m_pMat = mtx; }
    void changeScale(cVec scale) { m_Scale = scale; }
    cVec getPos() { return m_Pos; }
    /* puts the piece at a place, without its speed */
    void setPosRot(const cVec &pos, const cVec &rot) {
        m_Pos = pos;
        m_Rot = rot;
        Adjust_theta_vec(m_Rot);
        cMatrix mtx;
        MtxInitRotVec(mtx, m_Rot, 0);
        MtxSetTrans(mtx, m_Pos);
        MtxMulScaleVec(mtx, mtx, m_Scale);
        MtxCopy(*m_pMat, mtx);
    }

    cVec m_Pos;           /* 0x00 */
    cVec m_Rot;           /* 0x10 */
    cVec m_Speed;         /* 0x20 */
    cVec m_RotSpeed;      /* 0x30 */
    cVec m_Scale;         /* 0x40 */
    cMatrix *m_pMat;      /* 0x50 the matrix of the joint that the piece moves */
    u8 m_Active;          /* 0x54 */
    f32 m_Gravity;        /* 0x58 added to the speed in each frame */
    /* size 0x60 */
};

#endif
