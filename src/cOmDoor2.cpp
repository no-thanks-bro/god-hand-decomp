#include <new>
#include "cOmDoor2.h"
#include "bit.h"
#include "cCollisionScroll.h"
#include "cSnd.h"

static void (cOmDoor2::*R0_func[])() = {
    &cOmDoor2::R0_wait,
    &cOmDoor2::R0_open,
    &cOmDoor2::R0_close,
    &cOmDoor2::R0_die
};

cOmDoor2::cOmDoor2() {
}

cOmDoor2::~cOmDoor2() {
    releaseObjCollision();
}

int cOmDoor2::Initialize() {
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    return 1;
}

void cOmDoor2::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOmDoor2::R0_wait() {
    m_IsMove = 0;
}

void cOmDoor2::R0_open() {
    switch (m_Rno1) {
    case MOVE_INIT:
        if (m_IsOpen == 1) {
            break;
        }
        if (m_OpenType == OPEN_UP) {
            m_Sub.initMove1_pos(this, -1, 30, cVec(0.0f, m_OpenHeight, 0.0f), 0.2f, 0.2f);
        } else {
            m_Sub.initMove3_y(this, -1, cVec(0.0f, 0.0f, 0.0f), -0.02f, -m_OpenHeight, 0.0f);
        }
        Snd.SeCall(SE_BLK_2, 0xBA, -1, -1, 0, 0);
        m_IsMove = 1;
        m_Rno1 = MOVE_WAIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case MOVE_WAIT:
        if (!m_Sub.move()) {
            m_IsOpen = 1;
            m_IsMove = 0;
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cOmDoor2::R0_close() {
    switch (m_Rno1) {
    case MOVE_INIT:
        if (!m_IsOpen) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
            break;
        }
        if (m_OpenType == OPEN_UP) {
            m_Sub.initMove3_y(this, -1, ZeroVec, -0.02f, -m_OpenHeight, 0.2f);
        } else {
            m_Sub.initMove1_pos(this, -1, 30, cVec(0.0f, m_OpenHeight, 0.0f), 0.2f, 0.2f);
        }
        m_IsMove = 1;
        m_Rno1 = MOVE_WAIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case MOVE_WAIT:
        if (!m_Sub.move()) {
            m_IsOpen = 0;
            m_IsMove = 0;
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cOmDoor2::R0_die() {
    dieCommon();
}

void cOmDoor2::setObjCollision() {
    cVec size(m_Size.x, m_Size.y, m_Size.z);
    size += 0.1f;
    cVec ofs(0.0f, m_Size.y * 0.5f, 0.0f);
    cVec rot(0.0f, 0.0f, 0.0f);
    AK_HIT_INFO attr[6] = {
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_FLOOR },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_CEILING },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL }
    };
    const cMatrix *mtx = &m_Mtx;
    m_pObjColl = g_CollScr.createBox(this, mtx, ofs, rot, size, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
}

void cOmDoor2::releaseObjCollision() {
    if (m_pObjColl) {
        g_CollScr.release(m_pObjColl);
        m_pObjColl = 0;
    }
}

void cOmDoor2::setOpen() {
    if (!m_IsOpen) {
        m_Rno0 = R0_OPEN;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOmDoor2::setClose() {
    if (m_IsOpen == 1) {
        m_Rno0 = R0_CLOSE;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOmDoor2::setOpenFix() {
    if (!m_IsOpen) {
        cVec pos = *getPos();
        if (m_OpenType == OPEN_UP) {
            pos.y += m_OpenHeight;
        } else {
            pos.y -= m_OpenHeight;
        }
        setPos(pos);
        m_IsOpen = 1;
        m_Rno0 = R0_WAIT;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOmDoor2::setCloseFix() {
    if (m_IsOpen == 1) {
        cVec pos = *getPos();
        if (m_OpenType == OPEN_UP) {
            pos.y -= m_OpenHeight;
        } else {
            pos.y += m_OpenHeight;
        }
        setPos(pos);
        m_IsOpen = 0;
        m_Rno0 = R0_WAIT;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOmDoor2::setOpenHeight(f32 height) {
    m_OpenHeight = height;
}

u8 cOmDoor2::isOpen() {
    return m_IsOpen;
}

u8 cOmDoor2::isMove() {
    return m_IsMove;
}

void cOmDoor2::setOpenType(eOpenType type) {
    if (m_OpenType != type) {
        if (m_IsOpen == 1) {
            setCloseFix();
            m_OpenType = type;
            setOpenFix();
        } else {
            m_OpenType = type;
        }
    }
}
