#include <new>
#include "cOm5a.h"
#include "cCollisionScroll.h"
#include "cDamageUnit.h"
#include "cParts.h"
#include "cSnd.h"
#include "rnd.h"
#include "Sys.h"

static void (cOm5a::*R0_func[])() = {
    &cOm5a::R0_wait,
    &cOm5a::R0_open,
    &cOm5a::R0_close,
    &cOm5a::R0_end,
    &cOm5a::R0_die
};

static void (cOm5a::*R1_func[])() = {
    &cOm5a::R1_wait,
    &cOm5a::R1_bite
};

cOm5a::cOm5a() {
}

cOm5a::~cOm5a() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive);
        m_pDamageGive = 0;
    }
}

int cOm5a::Initialize() {
    cOmBase::Initialize();

    cVec size(5.0f, 3.0f, 0.6f);
    {
        cVec ofs(0.0f, 0.5f, 0.0f);
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        if (m_pDamageTake) {
            m_pDamageTake->AddDamageCollSphere(getParts(0)->m_Mtx, ofs, 0.7f);
            m_pDamageTake->m_Flag |= 1;
            m_pDamageTake->SetDamageCollActive(false);
        }

        f32 rate;
        switch (Sys.m_Stage) {
        case 1:
        default:
            rate = 1.0f;
            break;
        case 2:
            rate = 1.4f;
            break;
        case 3:
            rate = 1.8000001f;
            break;
        case 4:
            rate = 2.3f;
            break;
        case 5:
            rate = 2.7f;
            break;
        case 6:
            rate = 3.1f;
            break;
        case 7:
            rate = 3.6f;
            break;
        case 8:
            rate = 4.0f;
            break;
        }
        int hp = (u32)(rate * 80.0f);
        m_HpMax = hp;
        setHp(hp);

        cVec giveSize(2.3f, 0.4f, 1.4f);
        cVec giveOfs(0.0f, 0.4f, 0.7f);
        m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_2, this);
        if (m_pDamageGive) {
            m_pDamageGive->AddDamageCollBox(getParts(0)->m_Mtx, giveOfs, cVec(0.0f, 0.0f, 0.0f), giveSize);
            m_pDamageGive->m_DamageNo = DAMAGE_NO_PL_HEAVY;
            m_pDamageGive->m_Damage = 20;
            m_pDamageGive->SetDamageCollActive(false);
        }
    }
    {
        cVec box(size.x, size.y, size.z);
        box += 0.1f;
        cVec ofs(0.0f, size.y * 0.5f, 0.0f);
        cVec rot(0.0f, 0.0f, 0.0f);
        AK_HIT_INFO attr[] = {
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_FLOOR },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_CEILING },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL }
        };
        const cMatrix *mtx = &m_Mtx;
        g_CollScr.createBox(this, mtx, ofs, rot, box, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
    }
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    bitOn(m_OmFlag, 7);
    bitOn(m_OmFlag, OM_FLAG_TARGET);
    setOpenHeight(3.1f);
    setFaceOpen();
    if (m_pOmData) {
        switch (m_pOmData->m_SizeNo) {
        case 0:
        default:
            setOpenType(OPEN_TYPE_0);
            break;
        case 1:
            setOpenType(OPEN_TYPE_1);
            break;
        }
    } else {
        setOpenType(OPEN_TYPE_0);
    }
    m_IsActive = 0;
    m_ShakeTimer = 0;
    bitOn(m_GameObjFlag, 4);
    return 1;
}

/* The colour of the face goes from blue over green to red. */
void cOm5a::updateMesh() {
    switch (m_FaceStep) {
    case FACE_STAY:
        if (m_IsFaceOpen == 0) {
            setMeshDispFromLayer(LAYER_SLEEP, true);
            setMeshDispFromLayer(LAYER_FACE_0, false);
            setMeshDispFromLayer(LAYER_FACE_1, false);
            setMeshDispFromLayer(LAYER_FACE_2, false);
            setMeshDispFromLayer(LAYER_DEAD, false);
        } else {
            setMeshDispFromLayer(LAYER_SLEEP, false);
            if (m_Hp > 0) {
                if (m_DamageSum < 20) {
                    setMeshDispFromLayer(LAYER_FACE_0, true);
                    setMeshDispFromLayer(LAYER_FACE_1, false);
                    setMeshDispFromLayer(LAYER_FACE_2, false);
                    setMeshDispFromLayer(LAYER_DEAD, false);
                } else if (m_DamageSum < 40) {
                    setMeshDispFromLayer(LAYER_FACE_0, false);
                    setMeshDispFromLayer(LAYER_FACE_1, true);
                    setMeshDispFromLayer(LAYER_FACE_2, false);
                    setMeshDispFromLayer(LAYER_DEAD, false);
                } else {
                    setMeshDispFromLayer(LAYER_FACE_0, false);
                    setMeshDispFromLayer(LAYER_FACE_1, false);
                    setMeshDispFromLayer(LAYER_FACE_2, true);
                    setMeshDispFromLayer(LAYER_DEAD, false);
                }
            } else {
                setMeshDispFromLayer(LAYER_FACE_0, false);
                setMeshDispFromLayer(LAYER_FACE_1, false);
                setMeshDispFromLayer(LAYER_FACE_2, false);
                setMeshDispFromLayer(LAYER_DEAD, true);
                setMeshColorFromLayer(LAYER_DEAD, 0.8f, 0.2f, 0.2f);
            }
        }
        break;
    case FACE_OPEN:
        setMeshDispFromLayer(LAYER_SLEEP, true);
        setMeshDispFromLayer(LAYER_FACE_0, true);
        setMeshDispFromLayer(LAYER_FACE_1, false);
        setMeshDispFromLayer(LAYER_FACE_2, false);
        setMeshDispFromLayer(LAYER_DEAD, false);
        m_FaceRate += 0.05f;
        if (m_FaceRate >= 1.0f) {
            m_FaceRate = 1.0f;
            m_IsFaceOpen = 1;
            if (m_pDamageTake) {
                m_pDamageTake->SetDamageCollActive(true);
            }
            m_FaceStep = FACE_STAY;
        }
        setMeshAlphaFromLayer(LAYER_SLEEP, 1.0f - m_FaceRate);
        setMeshAlphaFromLayer(LAYER_FACE_0, m_FaceRate);
        break;
    case FACE_CLOSE:
        setMeshDispFromLayer(LAYER_SLEEP, true);
        setMeshDispFromLayer(LAYER_FACE_0, true);
        setMeshDispFromLayer(LAYER_FACE_1, false);
        setMeshDispFromLayer(LAYER_FACE_2, false);
        setMeshDispFromLayer(LAYER_DEAD, false);
        m_FaceRate += 0.02f;
        if (m_FaceRate >= 1.0f) {
            m_FaceRate = 1.0f;
            m_IsFaceOpen = 0;
            m_FaceStep = FACE_STAY;
        }
        setMeshAlphaFromLayer(LAYER_SLEEP, m_FaceRate);
        setMeshAlphaFromLayer(LAYER_FACE_0, 1.0f - m_FaceRate);
        break;
    }

    f32 colorRate = (f32)m_Hp / m_HpMax;
    if (colorRate >= 0.7f) {
        f32 r = 0.2f;
        colorRate = (1.0f - colorRate) / 0.3f;
        f32 g = colorRate * 0.8f + 0.2f;
        f32 b = 1.0f - g;
        setMeshColorFromLayer(LAYER_FACE_0, r, g, b);
        setMeshColorFromLayer(LAYER_FACE_1, r, g, b);
        setMeshColorFromLayer(LAYER_FACE_2, r, g, b);
    } else {
        f32 b = 0.2f;
        colorRate = (0.7f - colorRate) / 0.7f;
        f32 r = colorRate * 0.8f + 0.2f;
        f32 g = 1.0f - r;
        setMeshColorFromLayer(LAYER_FACE_0, r, g, b);
        setMeshColorFromLayer(LAYER_FACE_1, r, g, b);
        setMeshColorFromLayer(LAYER_FACE_2, r, g, b);
    }
}

void cOm5a::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        moveShake();
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOm5a::moveShake() {
    if (m_ShakeTimer > 0) {
        if (--m_ShakeTimer != 0) {
            m_pPos->y = m_ShakePosY + fRand1_1() * 0.015f;
        } else {
            m_pPos->y = m_ShakePosY;
        }
    }
}

void cOm5a::R0_wait() {
    (this->*R1_func[m_Rno1])();

    if (--m_HealTimer <= 0) {
        m_HealTimer = 5;
        setHp(m_Hp + 1);
    }
    if (!m_IsOpen) {
        if (m_pDamageTake && bitTest(m_pDamageTake->m_TakeFlag, 0)) {
            int damage = m_pDamageTake->m_Damage;
            int hp = m_Hp;
            hp -= damage;
            m_MutekiTime = 3.0f;
            setHp(hp);
            m_DamageSum += damage;
            if (m_Hp <= 0) {
                m_Rno0 = R0_OPEN;
                m_Rno1 = 0;
                m_Rno2 = 0;
                m_Rno3 = 0;
            } else {
                m_ShakeTimer = 8;
                m_ShakePosY = m_pPos->y;
            }
            Snd.SeCall(SE_BLK_0, 10, *this, 0, 0, 0, 0);
        }
    }
    updateMesh();
    if (m_IsFaceOpen == 1) {
        setPickUpButton(2.0f);
    }
}

void cOm5a::R1_wait() {
    if (m_DamageSum > 40) {
        m_Rno1 = R1_BITE;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOm5a::R1_bite() {
    switch (m_Rno2) {
    case 0:
        m_JawAng = 0.0f;
        m_BiteTimer = (irand() & 15) + 15;
        m_BiteNum = 0;
        m_Rno2 = 1;
        m_Rno3 = 0;
    case 1:
        if (--m_BiteTimer <= 0) {
            m_BiteTimer = 8;
            m_BiteNum++;
            m_Rno2 = 2;
            m_Rno3 = 0;
        }
        break;
    case 2:
        m_JawAng += 5.0f * (PI / 180.0f);
        if (getParts(PARTS_JAW_LEFT)) {
            getParts(PARTS_JAW_LEFT)->m_Rot.y = -m_JawAng;
        }
        if (getParts(PARTS_JAW_RIGHT)) {
            getParts(PARTS_JAW_RIGHT)->m_Rot.y = m_JawAng;
        }
        m_Rno2 = 3;
        m_Rno3 = 0;
        break;
    case 3:
        m_JawAng -= 5.0f * (PI / 180.0f);
        if (getParts(PARTS_JAW_LEFT)) {
            getParts(PARTS_JAW_LEFT)->m_Rot.y = -m_JawAng;
        }
        if (getParts(PARTS_JAW_RIGHT)) {
            getParts(PARTS_JAW_RIGHT)->m_Rot.y = m_JawAng;
        }
        if (--m_BiteTimer > 0) {
            m_Rno2 = 2;
            m_Rno3 = 0;
        } else {
            m_Rno2 = 4;
            m_Rno3 = 0;
        }
        break;
    case 4:
        m_JawAng += 20.0f * (PI / 180.0f);
        if (getParts(PARTS_JAW_LEFT)) {
            getParts(PARTS_JAW_LEFT)->m_Rot.y = -m_JawAng;
        }
        if (getParts(PARTS_JAW_RIGHT)) {
            getParts(PARTS_JAW_RIGHT)->m_Rot.y = m_JawAng;
        }
        if (m_JawAng >= PI / 2.0f) {
            if (m_pDamageGive) {
                m_pDamageGive->SetDamageCollFlashActive(true, 2);
                Snd.SeCall(SE_BLK_0, 0x111, *this, 0, 0, 0, 0);
            }
            m_Rno2 = 5;
            m_Rno3 = 0;
        }
        break;
    case 5:
        m_JawAng -= 5.0f * (PI / 180.0f);
        if (getParts(PARTS_JAW_LEFT)) {
            getParts(PARTS_JAW_LEFT)->m_Rot.y = -m_JawAng;
        }
        if (getParts(PARTS_JAW_RIGHT)) {
            getParts(PARTS_JAW_RIGHT)->m_Rot.y = m_JawAng;
        }
        if (m_JawAng <= 0.0f) {
            if (getParts(PARTS_JAW_LEFT)) {
                getParts(PARTS_JAW_LEFT)->m_Rot.y = 0.0f;
            }
            if (getParts(PARTS_JAW_RIGHT)) {
                getParts(PARTS_JAW_RIGHT)->m_Rot.y = 0.0f;
            }
            if ((irand() & 1) || m_BiteNum >= 2) {
                m_Rno2 = 6;
                m_Rno3 = 0;
            } else {
                m_JawAng = 0.0f;
                m_BiteTimer = 4;
                m_Rno2 = 1;
                m_Rno3 = 0;
            }
        }
        break;
    case 6:
        m_Rno1 = R1_WAIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
        m_DamageSum = 0;
        break;
    }
}

void cOm5a::R0_open() {
    switch (m_Rno1) {
    case 0:
        if (m_IsOpen == 1) {
            break;
        }
        m_IsActive = 1;
        if (m_OpenType == OPEN_TYPE_0) {
            cVec move(0.0f, m_OpenHeight, 0.0f);
            m_Sub.initMove1_pos(this, -1, 60, move, 0.2f, 0.0f);
            m_Sub.setVibration(0, 5, 0.0f, 1.0f, 2.0f);
        } else {
            cVec move(0.0f, -m_OpenHeight, 0.0f);
            m_Sub.initMove1_pos(this, -1, 60, move, 0.2f, 0.0f);
            m_Sub.setVibration(0, 5, 0.0f, 1.0f, 2.0f);
        }
        bitOff(m_OmFlag, OM_FLAG_TARGET);
        if (getParts(PARTS_JAW_LEFT)) {
            getParts(PARTS_JAW_LEFT)->m_Rot.y = 0.0f;
        }
        if (getParts(PARTS_JAW_RIGHT)) {
            getParts(PARTS_JAW_RIGHT)->m_Rot.y = 0.0f;
        }
        m_Timer = 20;
        m_JawSpeed = 2.25f * (PI / 180.0f);
        if (getParts(PARTS_JAW_LEFT) && getParts(PARTS_JAW_RIGHT)) {
            m_Rno1 = 1;
            m_Rno2 = 0;
            m_Rno3 = 0;
        } else {
            m_Rno1 = 2;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
    case 1:
        m_JawSpeed += 3.0f * (PI / 180.0f);
        getParts(PARTS_JAW_LEFT)->m_Rot.z -= m_JawSpeed;
        getParts(PARTS_JAW_RIGHT)->m_Rot.z += m_JawSpeed;
        if (getParts(PARTS_JAW_LEFT)->m_Rot.z < -55.0f * (PI / 180.0f)) {
            getParts(PARTS_JAW_LEFT)->m_Rot.z = -55.0f * (PI / 180.0f);
            getParts(PARTS_JAW_RIGHT)->m_Rot.z = 55.0f * (PI / 180.0f);
            m_JawSpeed *= -0.5f;
        }
        if (m_Timer < 0) {
            getParts(PARTS_JAW_LEFT)->m_Rot.z = -55.0f * (PI / 180.0f);
            getParts(PARTS_JAW_RIGHT)->m_Rot.z = 55.0f * (PI / 180.0f);
            m_Timer = 10;
            m_Rno1 = 2;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        m_Timer--;
        break;
    case 2:
        if (m_Timer < 0) {
            m_Rno1 = 3;
            m_Rno2 = 0;
            m_Rno3 = 0;
            Snd.SeCall(SE_BLK_2, 0x84, *this, 0, 0, 0, 0);
        }
        m_Timer--;
        break;
    case 3:
        if (!m_Sub.move()) {
            m_IsOpen = 1;
            m_IsActive = 0;
            m_Rno0 = R0_END;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cOm5a::R0_close() {
    switch (m_Rno1) {
    case 0:
        if (!m_IsOpen) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
            break;
        }
        m_IsActive = 1;
        if (m_OpenType == OPEN_TYPE_0) {
            m_Sub.initMove3_y(this, -1, ZeroVec, -0.02f, -m_OpenHeight, 0.2f);
        } else {
            cVec move(0.0f, m_OpenHeight, 0.0f);
            m_Sub.initMove1_pos(this, -1, 60, move, 0.2f, 0.0f);
            m_Sub.setVibration(0, 5, 0.0f, 1.0f, 2.0f);
        }
        bitOn(m_OmFlag, OM_FLAG_TARGET);
        if (getParts(PARTS_JAW_LEFT)) {
            getParts(PARTS_JAW_LEFT)->m_Rot.y = 0.0f;
        }
        if (getParts(PARTS_JAW_RIGHT)) {
            getParts(PARTS_JAW_RIGHT)->m_Rot.y = 0.0f;
        }
        m_Rno1 = 1;
        m_Rno2 = 0;
        m_Rno3 = 0;
        Snd.SeCall(SE_BLK_2, 0x82, *this, 0, 0, 0, 0);
    case 1:
        if (!m_Sub.move()) {
            m_IsOpen = 0;
            m_IsActive = 0;
            Snd.SeCall(SE_BLK_2, 0x83, *this, 0, 0, 0, 0);
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cOm5a::R0_end() {
    if (getParts(PARTS_JAW_LEFT)) {
        getParts(PARTS_JAW_LEFT)->m_Rot.y = 0.0f;
    }
    if (getParts(PARTS_JAW_RIGHT)) {
        getParts(PARTS_JAW_RIGHT)->m_Rot.y = 0.0f;
    }
}

void cOm5a::R0_die() {
    dieCommon();
}

void cOm5a::setClose() {
    if (m_IsOpen == 1) {
        m_IsActive = 1;
        m_Rno0 = R0_CLOSE;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOm5a::setOpenFix() {
    if (!m_IsOpen) {
        cVec pos = *getPos();
        if (m_OpenType == OPEN_TYPE_0) {
            pos.y += m_OpenHeight;
        } else {
            pos.y -= m_OpenHeight;
        }
        setPos(pos);
        m_IsOpen = 1;
        bitOff(m_OmFlag, OM_FLAG_TARGET);
        m_Rno0 = R0_END;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOm5a::setCloseFix() {
    if (m_IsOpen == 1) {
        cVec pos = *getPos();
        if (m_OpenType == OPEN_TYPE_0) {
            pos.y -= m_OpenHeight;
        } else {
            pos.y += m_OpenHeight;
        }
        setPos(pos);
        m_IsOpen = 0;
        bitOn(m_OmFlag, OM_FLAG_TARGET);
        m_Rno0 = R0_WAIT;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOm5a::setOpenHeight(f32 height) {
    m_OpenHeight = height;
}

u8 cOm5a::isOpen() {
    return m_IsOpen;
}

u8 cOm5a::isActive() {
    return m_IsActive;
}

void cOm5a::setOpenType(eOpenType type) {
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

void cOm5a::setFaceOpen() {
    m_FaceRate = 0.0f;
    m_FaceStep = FACE_OPEN;
}

void cOm5a::setFaceClose() {
    m_FaceStep = FACE_CLOSE;
    m_FaceRate = 0.0f;
    if (m_pDamageTake) {
        m_pDamageTake->SetDamageCollActive(false);
    }
}
