#include <new>
#include "cOl06.h"
#include "cDamageUnit.h"
#include "cSnd.h"

cOl06::cOl06() {
}

cOl06::~cOl06() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOl06::Initialize() {
    cOmBase::Initialize();

    cVec size(3.1f, 2.91f, 0.2f);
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

void cOl06::Move() {
    cOmGlass::Move();
}

void cOl06::callBreakSe() {
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_GLASS, *this, 0, 0, 0, 0);
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_BREAK, *this, 0, 0, 0, 0);
}
