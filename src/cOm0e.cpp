#include <new>
#include "cOm0e.h"
#include "cDamageUnit.h"

cOm0e::cOm0e() {
}

cOm0e::~cOm0e() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm0e::Initialize() {
    cOmBase::Initialize();

    cVec size(0.90639997f, 2.0f, 0.2f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, size.y * -0.5f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
    }

    initHp(this, 1);
    cOmGlass::Initialize();
    return 1;
}

void cOm0e::Move() {
    cOmGlass::Move();
}
