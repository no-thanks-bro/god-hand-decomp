#include <new>
#include "cOm24.h"
#include "cDamageUnit.h"

cOm24::cOm24() {
}

cOm24::~cOm24() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm24::Initialize() {
    cOmBase::Initialize();

    cVec size(2.0f, 1.2f, 0.2f);
    cVec sizeModel = size;
    if (m_pOmData) {
        switch (m_pOmData->m_SizeNo) {
        case 0:
            break;
        case 1:
            size.x = 1.0f;
            size.y = 1.4f;
            size.z = 0.2f;
            break;
        case 2:
            size.x = 0.9f;
            size.y = 0.9f;
            size.z = 0.2f;
            break;
        }
    }

    cVec box(sizeModel.x, sizeModel.y, sizeModel.z);
    cVec ofs(0.0f, box.y * -0.5f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
    }

    initHp(this, 1);
    cVec scale;
    scale.x = size.x / sizeModel.x;
    scale.y = size.y / sizeModel.y;
    scale.z = size.z / sizeModel.z;
    scale.w = 1.0f;
    m_Scale = scale;
    cOmGlass::Initialize();
    return 1;
}

void cOm24::Move() {
    cOmGlass::Move();
}
