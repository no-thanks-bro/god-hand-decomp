#include <new>
#include "cOmDoor.h"
#include "bit.h"
#include "cCollisionScroll.h"
#include "cDamageUnit.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cPlBase.h"
#include "cSnd.h"
#include "espSys.h"
#include "include_asm.h"
#include "rnd.h"
#include "turn.h"

cOmDoor::cOmDoor() {
    m_DoorFlag = 0;
    m_pTouchObj = 0;
    m_TouchCount = 0;
    m_pObjColl = 0;
}

cOmDoor::~cOmDoor() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    releaseObjCollision();
}

int cOmDoor::Initialize() {
    setMeshDispFromLayer(LAYER_WHOLE, true);
    setMeshDispFromLayer(LAYER_BROKEN, false);
    for (int i = 1; i < m_PieceNum && getPartsNum() != i; i++) {
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    bitOn(m_OmFlag, OM_FLAG_HIDE);
    if (m_pDamageTake) {
        m_pDamageTake->m_Flag |= 1;
    }
    return 1;
}

void cOmDoor::Move() {
    if (moveBegin()) {
        if (!bitTest(m_OmStat, OM_STAT_NO_BREAK)) {
            checkTouch();
        }
        OM_FUNC R0_func[] = {
            (OM_FUNC)&cOmDoor::R0_wait,
            (OM_FUNC)&cOmDoor::R0_damage,
            (OM_FUNC)&cOmDoor::R0_break,
            (OM_FUNC)&cOmDoor::R0_die
        };
        (this->*R0_func[m_Rno0])();
        moveEnd();
    }
}

void cOmDoor::R0_wait() {
    OM_FUNC R1_func[] = {
        (OM_FUNC)&cOmDoor::R1_idle,
        (OM_FUNC)&cOmDoor::R1_open,
        (OM_FUNC)&cOmDoor::R1_close
    };
    (this->*R1_func[m_Rno1])();
    if (checkDamage(m_pDamageTake) == 1) {
        if (m_Hp <= 0) {
            m_Rno0 = R0_BREAK;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
            bitOn(m_OmStat, OM_STAT_BREAK);
        } else {
            m_Rno0 = R0_DAMAGE;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
    }
}

void cOmDoor::R1_idle() {
    if (!bitTest(m_DoorFlag, DOOR_FLAG_OPEN)) {
        if (m_pTouchObj && m_TouchCount >= 5) {
            f32 ang = Adjust_theta(m_Rot.y - PI / 2);
            if (Turn_dest(*m_pPos, ang, *m_pTouchObj->m_pPos, PI) >= 0.0f) {
                setOpen(DOOR_OPEN_MINUS, false);
            } else {
                setOpen(DOOR_OPEN_PLUS, false);
            }
        }
    } else {
        f32 dist = m_Size.x + 0.7f;
        f32 range = dist * dist;
        cVec d = *m_pPos - *Getplayer()->m_pPos;
        f32 ang = Adjust_theta(m_CloseAng + -PI / 2);
        if (capVu0LengthSq(d) < range) {
            cPlBase *pl = Getplayer();
            if (Dest_ck(*m_pPos, ang, *pl->m_pPos, PI * 100 / 180) == 1) {
                return;
            }
        }
        bool clear = true;
        for (EM_NODE *node = g_EmManage.m_List.m_pTop; node; node = node->m_pNext) {
            cEmBase *em = node->m_pEm;
            cVec d = *m_pPos - *em->m_pPos;
            if (capVu0LengthSq(d) < range && Dest_ck(*m_pPos, ang, *em->m_pPos, PI * 100 / 180) == 1) {
                clear = false;
                break;
            }
        }
        if (clear == true) {
            setClose(false);
        }
    }
}

void cOmDoor::R1_open() {
    switch (m_Rno2) {
    case 0:
        if (m_Id != OBJ_ID_OM14 && m_Id != OBJ_ID_OM54) {
            Snd.SeCall(SE_BLK_2, 3, *this, 0, 0, 0, 0);
        }
        m_Rno2 = 1;
        m_Rno3 = 0;
    case 1:
        m_Rot.y += Turn_dest_dir(m_Rot.y, m_OpenAng, PI * 8 / 180);
        m_Rot.y = Adjust_theta(m_Rot.y);
        if (m_Rot.y == m_OpenAng) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = R1_IDLE;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cOmDoor::R1_close() {
    switch (m_Rno2) {
    case 0:
        if (m_Id != OBJ_ID_OM14 && m_Id != OBJ_ID_OM54) {
            Snd.SeCall(SE_BLK_2, 3, *this, 0, 0, 0, 0);
        }
        m_Rno2 = 1;
        m_Rno3 = 0;
    case 1:
        m_Rot.y += Turn_dest_dir(m_Rot.y, m_CloseAng, PI * 8 / 180);
        m_Rot.y = Adjust_theta(m_Rot.y);
        if (m_Rot.y == m_CloseAng) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = R1_IDLE;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cOmDoor::R0_damage() {
    switch (m_Rno1) {
    case 0:
        m_Timer = 15;
        m_Rno1 = 1;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case 1:
        if (--m_Timer <= 0) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = R1_IDLE;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cOmDoor::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT: {
        tagEFF_PARAM param;
        if (bitTest(m_OmFlag, 5)) {
            param.m_Flag = tagEFF_PARAM::FLAG_EVENT;
        }
        cVec pos; /* not used */
        pos = *getPos();
        SetEffect(eEffDataType_0, eEffId_26, this, &param, -1, (cObj *)-1);
        Snd.SeCall(SE_BLK_2, 0, *this, 0, 0, 0, 0);
        setAllPiece();
        breakCommon();
        if (m_pObjColl) {
            g_CollScr.release(m_pObjColl);
            m_pObjColl = 0;
        }
        m_Timer = 30;
        m_Rno1 = BREAK_FLY;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case BREAK_FLY:
        if (--m_Timer <= 0) {
            m_Timer = 15;
            m_Rno1 = BREAK_FADE;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_FADE:
        m_Timer--;
        m_Color.w = m_Timer / 15.0f;
        if (m_Timer <= 0) {
            m_Rno1 = BREAK_END;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_END:
        m_Rno0 = R0_DIE;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    }

    for (int i = 1; i < m_PieceNum && m_PartsNum != i; i++) {
        m_pPiece[i].move();
    }
}

void cOmDoor::R0_die() {
    dieCommon();
}

void cOmDoor::setPiece(int no, const cVec &speed, const cVec &rotSpeed) {
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    cVec spd = speed;
    cVec rot = rotSpeed;
    spd.x += fRand1_1() * 0.2f;
    spd.y += fRand0_1() * 0.3f;
    spd.z += fRand1_1() * 0.2f;
    rot.x += fRand1_1() * 0.2f;
    rot.y += fRand1_1() * 0.2f;
    rot.z += fRand1_1() * 0.2f;
    m_pPiece[no].start(&getParts(no)->m_Mtx, spd, rot, -0.02f);
}

void cOmDoor::setAllPiece() {
    if (m_pDamageTake) {
        m_pDamageTake->SetDamageCollActive(false);
    }
    getMeshPtr(MESH_BROKEN)->m_Flag |= MESH::NO_DISP;
    getMeshPtr(MESH_WHOLE)->m_Flag &= ~MESH::NO_DISP;
    getMeshPtr(MESH_WHOLE)->m_Flag |= MESH::NO_TRANS;
    getMeshPtr(MESH_BROKEN)->m_Flag |= MESH::NO_TRANS;
    m_ModelFlag |= 0x10000;
    for (int i = 1; i < m_PieceNum && getPartsNum() != i; i++) {
        bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    calcParts();

    cVec speed = m_BreakSpeed;
    cVec rotSpeed(0.0f, 0.0f, 0.0f);
    speed *= 0.01f;
    speed.y += 0.02f;
    for (u32 i = 1; i < m_PieceNum; i++) {
        if (m_PartsNum == i) {
            break;
        }
        setPiece(i, speed, rotSpeed);
    }
}

void cOmDoor::setOpen(eDoorOpenKind kind, bool now) {
    if (bitTest(m_DoorFlag, DOOR_FLAG_OPEN) == 1 || bitTest(m_DoorFlag, DOOR_FLAG_LOCK) == 1 || m_Rno0 >= R0_BREAK) {
        return;
    }
    m_CloseAng = m_Rot.y;
    switch (kind) {
    case DOOR_OPEN_MINUS:
        switch (m_Id) {
        case OBJ_ID_OM14:
        case OBJ_ID_OM54:
        case OBJ_ID_OL20:
            m_OpenAng = Adjust_theta(m_Rot.y - PI / 2);
            break;
        default:
            m_OpenAng = Adjust_theta(m_Rot.y - PI * 100 / 180);
            break;
        }
        break;
    case DOOR_OPEN_PLUS:
        switch (m_Id) {
        case OBJ_ID_OM14:
        case OBJ_ID_OM54:
        case OBJ_ID_OL20:
            m_OpenAng = Adjust_theta(m_Rot.y + PI / 2);
            break;
        default:
            m_OpenAng = Adjust_theta(m_Rot.y + PI * 100 / 180);
            break;
        }
        break;
    }
    bitOn(m_DoorFlag, DOOR_FLAG_OPEN);
    if (!now) {
        m_Rno0 = R0_WAIT;
        m_Rno1 = R1_OPEN;
        m_Rno2 = 0;
        m_Rno3 = 0;
    } else {
        m_Rot.y = m_OpenAng;
    }
}

void cOmDoor::setClose(bool now) {
    if (!bitTest(m_DoorFlag, DOOR_FLAG_OPEN) || bitTest(m_DoorFlag, DOOR_FLAG_LOCK) == 1 || m_Rno0 >= R0_BREAK) {
        return;
    }
    bitOff(m_DoorFlag, DOOR_FLAG_OPEN);
    m_Rno0 = R0_WAIT;
    m_Rno1 = R1_CLOSE;
    m_Rno2 = 0;
    m_Rno3 = 0;
}

void cOmDoor::setLock(bool lock) {
    if (lock == true) {
        bitOn(m_DoorFlag, DOOR_FLAG_LOCK);
    } else {
        bitOff(m_DoorFlag, DOOR_FLAG_LOCK);
    }
}

void cOmDoor::setBreak() {
    if (!bitTest(m_OmStat, OM_STAT_NO_BREAK)) {
        m_BreakSpeed = *m_pPos - m_PosOld;
        m_Rno0 = R0_BREAK;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        bitOn(m_OmStat, OM_STAT_BREAK);
    }
}

void cOmDoor::setObjCollision() {
    cVec size(m_Size.x, m_Size.y, m_Size.z);
    size += 0.1f;
    cVec ofs(m_Size.x * -0.5f, m_Size.y * 0.5f, 0.0f);
    cVec rot(0.0f, 0.0f, 0.0f);
    AK_HIT_INFO attr[6] = {
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_FLOOR, 0x40 },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_CEILING, 0x40 },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, 0x40 },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, 0x40 },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, 0x40 },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, 0x40 }
    };
    const cMatrix *mtx = &m_Mtx;
    m_pObjColl = g_CollScr.createBox(this, mtx, ofs, rot, size, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
}

void cOmDoor::releaseObjCollision() {
    if (m_pObjColl) {
        g_CollScr.release(m_pObjColl);
        m_pObjColl = 0;
    }
}

void cOmDoor::checkTouch() {
    if (m_pObjColl) {
        cObj **list = m_pObjColl->m_pTouchObj.m_pObj;
        if (list[0]) {
            u32 num = m_pObjColl->m_TouchNum;
            for (u32 i = 0; i < num; i++) {
                int id = list[i]->m_Id;
                if (isIdInRange(id, OBJ_ID_PL, 0x1FF) == true || isIdInRange(id, OBJ_ID_EM, OBJ_ID_OM) == true) {
                    m_pTouchObj = list[i];
                    m_TouchCount++;
                    break;
                }
            }
        } else {
            m_pTouchObj = 0;
            m_TouchCount = 0;
        }
        m_pObjColl->clearTouch();
    } else {
        m_pTouchObj = 0;
        m_TouchCount = 0;
    }
}
