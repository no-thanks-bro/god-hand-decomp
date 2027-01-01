#include "cCamera.h"
#include "cObjPtrArrayWrapper.h"
#include "cSnd.h"
#include "capVu0.h"
#include "dbObj.h"
#include "espSys.h"
#include "libvu0.h"
#include "math.h"
#include "mtx.h"
#include "objId.h"
#include "r301CannonBall.h"
#include "rnd.h"
#include "types.h"
#include "vec.h"

cR301CannonBall::cR301CannonBall() {
    m_Flag = 0;
    m_pObj = 0;
}

cR301CannonBall::~cR301CannonBall() {
}

int cR301CannonBall::Create(const cVec &pos, const cVec &rot, f32 scale, const cVec &move, f32 gravity, u16 cannon) {
    cOmb2 *pObj = (cOmb2 *)CreateObj(OBJ_ID_OMB2, OBJ_ID_NONE);
    if (!pObj) {
        return 0;
    }
    m_pObj = pObj;
    pObj->Initialize();
    *m_pObj->m_pPos = pos;
    m_pObj->m_Scale.x = m_pObj->m_Scale.y = m_pObj->m_Scale.z = scale;
    m_pObj->SetMove(rot, move, gravity);
    m_Cannon = cannon;
    eEffId effId[] = {eEffId_1, eEffId_3, eEffId_4, eEffId_2}; /* the fire of each cannon */
    m_Flag = 1 << BIT_USED;
    SetEffect(eEffDataType_Room, effId[m_Cannon], 0, 0, -1, EFF_OWNER_SAME);
    Snd.SeCall(SE_BLK_CORE, SE_NO_SHOT, *m_pObj, 0, 0, 0, 0);
    return 1;
}

void cR301CannonBall::Delete() {
    if (m_pObj) {
        for (cObj **p = objArray.begin(); p != objArray.end(); p++) {
            cObj *pObj = *p;
            if (pObj->m_Id == OBJ_ID_OMB2 && m_pObj == pObj) {
                if (!(m_pObj->m_ModelFlag & cObj::MODEL_RELEASED)) {
                    m_pObj->m_Rno0 = cOmb2::R0_DIE;
                }
                m_pObj = 0;
                m_Cannon = 0;
                m_Flag = 0;
            }
        }
    }
}

void cR301CannonBall::Main() {
    ScaleCtrl();
}

void cR301CannonBall::ScaleCtrl() {
    if (m_pObj && pCamWork) {
        cVec diff = pCamWork->m_Pos - *m_pObj->m_pPos;
        f32 dist = sqrtf(diff.magnitudeSq());
        if (dist > 25.0f) {
            dist = 25.0f;
        } else if (dist < 0.0f) {
            dist = 0.0f;
        }
        f32 scale = (25.0f - dist) / 25.0f + 1.0f;
        m_pObj->m_Scale.x = m_pObj->m_Scale.y = m_pObj->m_Scale.z = scale;
    }
}

void cR301CannonBall::SetReflect() {
    cVec mastPos(MAST_POS_X, MAST_POS_Y, MAST_POS_Z);
    cVec diff = mastPos - *m_pObj->m_pPos;
    cVec rot(0.0f, capVu0Atan2(diff.x, diff.z), 0.0f);
    cVec dir(0.0f, 0.0f, 70.0f / 30.0f);
    cVec move;
    cMatrix mtx;
    MtxInitRotVec(mtx, rot, 0);
    sceVu0ApplyMatrix(move, mtx, dir);
    move.y = ((int)(Rnd() % 5) * 0.3f + 10.0f) / 30.0f;
    m_pObj->SetMove(rot, move, -0.02f);
    bitOn(m_Flag, BIT_REFLECT);
}
