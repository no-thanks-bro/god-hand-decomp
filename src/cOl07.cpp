#include <new>
#include "cOl07.h"
#include "cDamageUnit.h"
#include "cSnd.h"

cOl07::cOl07() {
}

cOl07::~cOl07() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOl07::Initialize() {
    cOmBase::Initialize();

    cVec size(3.076f, 0.774f, 0.764f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, box.y * -0.5f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_OBJECT);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
    }

    initHp(1);
    cOmGlass::Initialize();
    return 1;
}

void cOl07::Move() {
    cOmGlass::Move();
}

void cOl07::callBreakSe() {
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_GLASS, *this, 0, 0, 0, 0);
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_BREAK, *this, 0, 0, 0, 0);
}
