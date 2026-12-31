#include <new>
#include "cOm51.h"
#include "bit.h"
#include "cActionButton.h"
#include "cCockpit.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cHeatSys.h"
#include "cParts.h"
#include "cPlBase.h"
#include "cScenario.h"
#include "cSnd.h"
#include "capVu0.h"
#include "rnd.h"

cOm51::cOm51() {
}

cOm51::~cOm51() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm51::Initialize() {
    cOmBase::Initialize();

    cVec size(1.6f, 2.24f, 1.6f);
    {
        cVec box(size.x, size.y, size.z);
        cVec ofs(0.0f, 0.0f, 0.0f);
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        if (m_pDamageTake) {
            m_pDamageTake->AddDamageCollCylinder(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box.y, box.x * 0.5f);
        }
    }
    m_PieceStep = PIECE_INIT;
    initHp(40);
    return 1;
}

void cOm51::Move() {
    if (moveBegin()) {
        OM_FUNC R0_func[] = {
            (OM_FUNC)&cOm51::R0_wait,
            (OM_FUNC)&cOm51::R0_damage,
            (OM_FUNC)&cOm51::R0_break,
            (OM_FUNC)&cOm51::R0_die
        };
        (this->*R0_func[m_Rno0])();
        movePiece();
        if (!bitTest(m_OmStat, OM_STAT_NO_BREAK)) {
            fadeNearCamera(0);
        }
        moveEnd();
    }
}

void cOm51::R0_wait() {
    if (checkDamage(m_pDamageTake) == 1) {
        if (m_Hp <= 0) {
            m_IsBreak = 1;
        }
        m_Rno0 = R0_DAMAGE;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOm51::R0_damage() {
    switch (m_Rno1) {
    case 0:
        Snd.SeCall(SE_BLK_2, 0x96, *this, 0, 0, 0, 0);
        m_Speed = m_BreakSpeed;
        m_Speed = m_Speed.normalize();
        m_Speed *= 0.04f;
        m_Speed.x += fRand1_1() * 0.01f;
        m_Speed.z += fRand1_1() * 0.01f;
        m_SwingSpeed.x = 1.5f * (PI / 180.0f);
        m_SwingTimer = 2;
        m_SwingCount = 0;
        m_Rno1 = 1;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case 1:
        m_Rot.x = Adjust_theta(m_Rot.x + m_SwingSpeed.x);
        m_SwingSpeed.x *= 0.9f;
        m_SwingTimer--;
        if (m_SwingTimer <= 0) {
            if (m_SwingCount < 2) {
                m_SwingSpeed.x = -m_SwingSpeed.x;
                m_SwingCount++;
                m_SwingTimer = 2;
                m_Rno1 = 1;
                m_Rno2 = 0;
                m_Rno3 = 0;
            } else {
                m_Rot.x = 0.0f;
                m_Rot.z = 0.0f;
                m_Rno0 = R0_WAIT;
                m_Rno1 = 0;
                m_Rno2 = 0;
                m_Rno3 = 0;
            }
        }
        break;
    }
}

void cOm51::R0_break() {
}

void cOm51::movePiece() {
    switch (m_PieceStep) {
    case PIECE_INIT:
        m_IsBreak = 0;
        m_IsRead = 0;
        m_PieceStep = PIECE_WAIT;
    case PIECE_WAIT:
        if (m_IsBreak == 1) {
            m_PieceStep = PIECE_START;
        }
        break;
    case PIECE_START:
        if (getParts(1)) {
            bitOn(getParts(1)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
            bitOn(getParts(1)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
            cVec speed(0.0f, 0.0f, 0.02f);
            cVec rotSpeed(PI / 180.0f, 0.0f, 0.0f);
            m_Piece.start(&getParts(1)->m_Mtx, speed, rotSpeed, -0.02f);
        }
        m_PieceStep = PIECE_FALL;
    case PIECE_FALL:
        m_Piece.move();
        if (m_Piece.getPos().y <= getPos()->y) {
            cVec pos = m_Piece.getPos();
            pos.y = getPos()->y + 0.05f;
            cVec rot(PI / 2.0f, 0.0f, 0.0f);
            m_Piece.setPosRot(pos, rot);
            m_PieceStep = PIECE_LIE;
            Snd.SeCall(SE_BLK_2, 0x97, *this, 0, 0, 0, 0);
        }
        break;
    case PIECE_LIE: {
        cVec vec = *Getplayer()->getPos() - *getPos();
        if (vec.magnitudeSq() < 9.0f) {
            g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_CHECK, ACT_BTN_TYPE_0, (void *)actRead, this, ACT_FUNC_CALL);
        }
        break;
    }
    case PIECE_READ:
        break;
    }
}

void cOm51::actRead(cOm51 *pObj) {
    pObj->m_PieceStep = PIECE_READ;
    Sce()->startSoftEvent(SOFT_EVENT_0);
    int no = Sce()->taskExec((void *)taskRead, pObj, 1);
    Sce()->setTaskNoStop(no);
}

void cOm51::taskRead(cOm51 *pObj) {
    bitOff(Sys.m_StopFlag, cSys::STOP_COCKPIT);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
    pObj->m_ModelFlag |= MODEL_CLIP_OFF;
    Sce()->execUpCut(0xFFFF, "A00", false, 1, 1);
    Sce()->sleep(10);
    if (pObj->m_IsRead == 0) {
        pObj->m_IsRead = 1;
        Sce()->sleep(20);
        if (g_HeatSys.getHeatGage() < g_HeatSys.getHeatGageMax()) {
            g_HeatSys.AddHeatGage(120.0f, 1);
            Sce()->sleep(60);
        } else {
            int gold = CoreSave.getClearNum() != 0 ? 2000 : 1000;
            CoreSave.addGold(gold, false);
            getCockpit()->m_GetPoint.setData(*pObj->m_pPos, gold, pObj->m_OtNo);
        }
    }
    while (!(Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL))) {
        Sce()->sleep(1);
    }
    pObj->m_PieceStep = PIECE_LIE;
    pObj->m_ModelFlag &= ~MODEL_CLIP_OFF;
    Sce()->endSoftEvent();
    Sce()->exit();
}

void cOm51::R0_die() {
    dieCommon();
}
