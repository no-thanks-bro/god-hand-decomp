#include <new>
#include "cObj.h"
#include "capVu0.h"
#include "cDataManager.h"
#include "include_asm.h"

extern "C" void func_00155D60(MESH *pMesh, u64 test, int context);

cObj::cObj() {
}

cObj::~cObj() {
    if (m_Id) {
        if (g_EmdManager.isLoaded((eObjId)m_Id) == 1) {
            g_EmdManager.release((eObjId)m_Id, false);
        } else if (g_DataManager.isLoaded((eObjId)m_Id) == 1) {
            g_DataManager.release((eObjId)m_Id, false);
        }
    }
}

void cObj::setId(eObjId id) {
    m_Id = id;
    m_IdFlag = 0;
    if (isIdInRange(m_Id, OBJ_ID_PL, OBJ_ID_EM - 1)) {
        m_IdFlag = 0x80000000;
    } else if (isIdInRange(m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
        m_IdFlag = 0x40000000;
    } else if (isIdInRange(m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
        m_IdFlag = 0x20000000;
    } else if (isIdInRange(m_Id, OBJ_ID_EF, OBJ_ID_EL)) {
        m_IdFlag = 0x10000000;
    } else if (isIdInRange(m_Id, OBJ_ID_EL, 0x700)) {
        m_IdFlag = 0x800000;
    }
}

void cObj::R0_scenario() {
}

void cObj::setTestReg(u64 test) {
    int num = getMeshNum();
    for (int i = 0; i < num; i++) {
        MESH *mesh = getMeshPtr(i);
        func_00155D60(mesh, test, 0);
        func_00155D60(mesh, test, 1);
    }
}

void cObj::turnTo(const cVec &pos, f32 speed) {
    cVec dir(pos - *m_pPos);
    f32 ang = Adjust_theta(capVu0Atan2(dir.x, dir.z) - m_Rot.y);
    f32 step;
    if (ang < -speed) {
        step = -speed;
    } else if (ang > speed) {
        step = speed;
    } else {
        step = ang;
    }
    m_Rot.y += step;
    m_Rot.y = Adjust_theta(m_Rot.y);
}
