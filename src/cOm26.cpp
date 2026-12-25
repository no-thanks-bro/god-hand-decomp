#include <new>
#include "bit.h"
#include "cOm26.h"
#include "cDamageUnit.h"

cOm26::cOm26() {
}

cOm26::~cOm26() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm26::Initialize() {
    cOmBase::Initialize();

    cVec size(2.0f, 2.0f, 0.4f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, box.y * -0.5f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
    }

    initHp(this, 1);
    cOmGlass::Initialize();
    bitOn(m_OmFlag, 9);
    return 1;
}

void cOm26::Move() {
    cOmGlass::Move();
}
