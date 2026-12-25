#include <new>
#include "cOl09.h"
#include "cDamageUnit.h"

cOl09::cOl09() {
}

cOl09::~cOl09() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOl09::Initialize() {
    cOmBase::Initialize();

    cVec size(3.292f, 0.774f, 0.698f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, box.y * -0.5f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
    }

    initHp(this, 1);
    cOmGlass::Initialize();
    return 1;
}

void cOl09::Move() {
    cOmGlass::Move();
}
