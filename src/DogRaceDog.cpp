#include <new>
#include "include_asm.h"
#include "DogRaceDog.h"
#include "dbObj.h"
#include "rnd.h"

DogRaceDog::DogRaceDog() {
    m_Flag = 0;
    m_pObj = NULL;
}

bool DogRaceDog::initialize(u8 no, const DOG_PARAM &param) {
    m_pObj = (cOm71 *)CreateObj(OBJ_ID_OM71, OBJ_ID_NONE);
    if (m_pObj == NULL) {
        return false;
    }
    m_pObj->Initialize();
    m_No = no;
    switch (m_No) {
    case 0:
    default:
        if (m_pObj) {
            m_pObj->setTexChange(1);
        }
        break;
    case 1:
        if (m_pObj) {
            m_pObj->setTexChange(2);
        }
        break;
    case 2:
        if (m_pObj) {
            m_pObj->setTexChange(3);
        }
        break;
    case 3:
        if (m_pObj) {
            m_pObj->setTexChange(0);
        }
        break;
    case 4:
        break;
    }
    m_Param = param;
    m_Condition = frand(m_Param.m_ConditionMin, m_Param.m_ConditionMax);
    m_Param.m_StartSpeed *= m_Condition;
    m_Param.m_SpurtSpeed *= m_Condition;
    if (irand() % 100 <= m_Param.m_FallRate) {
        m_Param.m_FallPos = frand(-43.0f, -25.0f);
    }
    m_Flag = 0;
    m_Odds = 11;
    m_Ability = (int)(m_Param.m_StartSpeed * 100.0f) - m_Param.m_Wait * 10 + (int)(m_Param.m_SpurtPos * 10.0f) + (int)(m_Param.m_SpurtSpeed * 100.0f);
    return true;
}

void DogRaceDog::release() {
    if (m_pObj) {
        m_pObj->m_Rno0 = cOm71::R0_DIE;
        m_pObj = NULL;
    }
    m_No = 0;
    m_Odds = 0;
    m_Flag = 0;
}
