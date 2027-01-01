#include <new>
#include "cOl40.h"
#include "cCollisionScroll.h"
#include "cDamageUnit.h"
#include "cHeatSys.h"
#include "cPlBase.h"
#include "cSnd.h"
#include "capVu0.h"
#include "espSys.h"
#include "rnd.h"
#include "turn.h"

static const s16 PartHp[cOl40::PART_NUM] = { 10000, 200, 200, 200, 200, 100, 100 };

static void (cOl40::*R0_func[])() = { &cOl40::R0_wait, &cOl40::R0_die };

cOl40::cOl40() {}

cOl40::~cOl40() {
    for (u32 i = 0; i < PART_NUM; i++) {
        if (m_pDamageTake[i]) {
            g_DmgManage.ReleaseDamageTake(m_pDamageTake[i]);
            m_pDamageTake[i] = 0;
        }
    }
    EspSys.effDataRelease(eEffDataType_Ol40);
}

int cOl40::Initialize() {
    cOmBase::Initialize();

    cVec size(2.2f, 1.8f, 5.0f);
    {
        cVec box(size.x, size.y, size.z);
        cVec ofs(0.0f, 0.0f, 0.0f);

        m_pDamageTake[PART_ALL] = g_DmgManage.CreateDamageTake(this, DMG_KIND_ENEMY);
        if (m_pDamageTake[PART_ALL]) {
            m_pDamageTake[PART_ALL]->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
            bitOn(m_pDamageTake[PART_ALL]->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
        }
    }
    {
        cVec box(size.x, size.y, 1.5f);
        cVec ofs(0.0f, 0.0f, 1.75f);
        m_pDamageTake[PART_FRONT] = g_DmgManage.CreateDamageTake(this, DMG_KIND_ENEMY);
        if (m_pDamageTake[PART_FRONT]) {
            m_pDamageTake[PART_FRONT]->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
            bitOn(m_pDamageTake[PART_FRONT]->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
        }
    }
    {
        cVec box(size.x, size.y, 1.2f);
        cVec ofs(0.0f, 0.0f, -1.9f);
        m_pDamageTake[PART_BACK] = g_DmgManage.CreateDamageTake(this, DMG_KIND_ENEMY);
        if (m_pDamageTake[PART_BACK]) {
            m_pDamageTake[PART_BACK]->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
            bitOn(m_pDamageTake[PART_BACK]->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
        }
    }
    {
        cVec box(0.5f, size.y, 2.3f);
        cVec ofs(-0.85f, 0.0f, -0.15f);
        m_pDamageTake[PART_LEFT] = g_DmgManage.CreateDamageTake(this, DMG_KIND_ENEMY);
        if (m_pDamageTake[PART_LEFT]) {
            m_pDamageTake[PART_LEFT]->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
            bitOn(m_pDamageTake[PART_LEFT]->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
        }
    }
    {
        cVec box(0.5f, size.y, 2.3f);
        cVec ofs(0.85f, 0.0f, -0.15f);
        m_pDamageTake[PART_RIGHT] = g_DmgManage.CreateDamageTake(this, DMG_KIND_ENEMY);
        if (m_pDamageTake[PART_RIGHT]) {
            m_pDamageTake[PART_RIGHT]->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
            bitOn(m_pDamageTake[PART_RIGHT]->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
        }
    }
    {
        cVec box(size.x - 0.2f, 1.0f, 1.2f);
        cVec ofs(0.0f, 1.0f, 0.9f);
        m_pDamageTake[PART_TOP_FRONT] = g_DmgManage.CreateDamageTake(this, DMG_KIND_ENEMY);
        if (m_pDamageTake[PART_TOP_FRONT]) {
            m_pDamageTake[PART_TOP_FRONT]->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
            bitOn(m_pDamageTake[PART_TOP_FRONT]->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
        }
    }
    {
        cVec box(size.x - 0.2f, 1.0f, 1.7f);
        cVec ofs(0.0f, 1.0f, -0.5f);
        m_pDamageTake[PART_TOP_BACK] = g_DmgManage.CreateDamageTake(this, DMG_KIND_ENEMY);
        if (m_pDamageTake[PART_TOP_BACK]) {
            m_pDamageTake[PART_TOP_BACK]->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
            bitOn(m_pDamageTake[PART_TOP_BACK]->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
        }
    }
    {
        cVec box(size.x, 20.0f, size.z);
        box += 0.1f;
        cVec ofs(0.0f, 10.0f, 0.0f);
        cVec rot(0.0f, 0.0f, 0.0f);
        AK_HIT_INFO attr[] = {
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_FLOOR, AK_HIT_INFO::FLAG_OBJECT },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_CEILING, AK_HIT_INFO::FLAG_OBJECT },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_OBJECT },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_OBJECT },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_OBJECT },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_OBJECT }
        };
        const cMatrix *mtx = &m_Mtx;
        g_CollScr.createBox(this, mtx, ofs, rot, box, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
    }
    m_ModelFlag |= MODEL_CLIP_OFF;
    m_OmFlag |= 0x1588;
    KageInit(m_Kage, Ol40ShadowList);
    m_BaseFlag |= BASE_SHADOW_PARTS;
    initHp(PartHp[PART_ALL]);
    for (u32 i = 0; i < PART_NUM; i++) {
        setPartHp(i, PartHp[i]);
    }
    setBodyLook(LOOK_WHOLE);
    setFrontLook(LOOK_WHOLE);
    setBackLook(LOOK_WHOLE);
    setLeftLook(LOOK_WHOLE);
    setRightLook(LOOK_WHOLE);
    setTopFrontLook(LOOK_WHOLE);
    setBackGlassLook(LOOK_WHOLE);
    setLeftGlassLook(LOOK_WHOLE);
    setRightGlassLook(LOOK_WHOLE);
    setTopBackLook(LOOK_WHOLE);
    for (u32 i = 0; i < PART_NUM; i++) {
        m_PartStep[i] = 0;
        m_IsBroken[i] = 0;
    }
    EspSys.effDataRegist(eEffDataType_Ol40, (void *)DATA(3));
    if (getParts(PARTS_BODY)) {
        m_BodyPos = getParts(PARTS_BODY)->getLocalTranslation();
        m_BodyRot = cVec(getParts(PARTS_BODY)->m_Rot);
    }
    return 1;
}

void cOl40::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOl40::R0_wait() {
    if (!isDead()) {
        checkPartDamage();
        moveShake();
        f32 front = Adjust_theta(getRot()->y + 0.0f);
        f32 right = Adjust_theta(getRot()->y + PI / 2.0f);
        f32 left = Adjust_theta(getRot()->y + -PI / 2.0f);
        if (Dest_ck(*getPos(), front, *Getplayer()->getPos(), PI / 4.0f)) {
            if (!m_IsBroken[PART_FRONT]) {
                setPickUpButton(3.5f);
            }
        } else if (Dest_ck(*getPos(), right, *Getplayer()->getPos(), PI / 4.0f)) {
            if (!m_IsBroken[PART_RIGHT]) {
                setPickUpButton(3.5f);
            }
        } else if (Dest_ck(*getPos(), left, *Getplayer()->getPos(), PI / 4.0f)) {
            if (!m_IsBroken[PART_LEFT]) {
                setPickUpButton(3.5f);
            }
        } else {
            if (!m_IsBroken[PART_BACK]) {
                setPickUpButton(3.5f);
            }
        }
    }
    if (!m_IsBroken[PART_FRONT] || !m_IsBroken[PART_BACK] || !m_IsBroken[PART_LEFT] || !m_IsBroken[PART_RIGHT] ||
        !m_IsBroken[PART_TOP_FRONT] || !m_IsBroken[PART_TOP_BACK]) {
        moveFront();
        moveBack();
        moveLeft();
        moveRight();
        moveTopFront();
        moveTopBack();
    } else {
        breakAll();
    }
    for (u32 i = 0; i < PIECE_NUM; i++) {
        m_Piece[i].move();
    }
}

/* GUESS: the name */
inline bool isTaken(cDamageTake *p) { return bitTest(p->m_TakeFlag, cDamageTake::TAKE_HIT); }

void cOl40::checkPartDamage() {
    for (u32 i = PART_FRONT; i < PART_NUM; i++) {
        if (m_PartWait[i] > 0.0f) {
            m_PartWait[i] -= m_MotionSpeed * Sys.m_SpeedRate;
            if (m_PartWait[i] < 0.0f) {
                m_PartWait[i] = 0.0f;
            }
        }
    }
    if (m_pDamageTake[PART_ALL] && checkDamage(m_pDamageTake[PART_ALL])) {
        setHp(PartHp[PART_ALL]);
        setPartHp(PART_ALL, PartHp[PART_ALL]);
        int damage = m_pDamageTake[PART_ALL]->m_Damage;
        m_Damage = damage;
        if (g_HeatSys.m_HeatMode) {
            m_Damage = damage * 2;
        }
        startShake(m_Damage);
        for (u32 i = PART_FRONT; i < PART_NUM; i++) {
            if (m_pDamageTake[i] && m_PartWait[i] == 0.0f && isTaken(m_pDamageTake[i])) {
                subPartHp(i, m_Damage);
                /* how long the part cannot be hit again, by the kind of the blow */
                switch (m_pDamageTake[PART_ALL]->m_DamageNo) {
                case DAMAGE_NO_RUN:
                case DAMAGE_NO_RUN_SIDE:
                case DAMAGE_NO_LAUNCH_GOD:
                case DAMAGE_NO_BLOW_FAR_GOD:
                case DAMAGE_NO_BLOW_AWAY:
                case DAMAGE_NO_FLOAT:
                case DAMAGE_NO_FLOAT_SHORT:
                case DAMAGE_NO_FLAT:
                case DAMAGE_NO_ESCAPED:
                case DAMAGE_NO_KEEP_UP:
                case DAMAGE_NO_KEEP_UP_NO_KILL:
                case DAMAGE_NO_HEAD:
                case DAMAGE_NO_FLOAT_NEXT:
                case DAMAGE_NO_BLOW_BACK_GOD:
                    m_PartWait[i] = 15.0f;
                    break;
                default:
                    m_PartWait[i] = 3.0f;
                    break;
                }
                switch (i) {
                case PART_FRONT:
                    if (!m_IsBroken[PART_FRONT]) {
                        SetEffect(eEffDataType_Ol40, eEffId_0D, this, 0, -1, EFF_OWNER_SAME);
                        Snd.SeCall(SE_BLK_ROOM, SE_HIT, *this, 0, 0, 0, 0);
                        Snd.SeCall(SE_BLK_CORE, SE_NO_HIT, *this, 0, 0, 0, 0);
                    } else {
                        Snd.SeCall(SE_BLK_ROOM, SE_HIT_BROKEN, *this, 0, 0, 0, 0);
                    }
                    break;
                case PART_BACK:
                    if (!m_IsBroken[PART_BACK]) {
                        SetEffect(eEffDataType_Ol40, eEffId_0E, this, 0, -1, EFF_OWNER_SAME);
                        Snd.SeCall(SE_BLK_ROOM, SE_HIT, *this, 0, 0, 0, 0);
                        Snd.SeCall(SE_BLK_CORE, SE_NO_HIT, *this, 0, 0, 0, 0);
                    } else {
                        Snd.SeCall(SE_BLK_ROOM, SE_HIT_BROKEN, *this, 0, 0, 0, 0);
                    }
                    break;
                case PART_LEFT:
                    if (!m_IsBroken[PART_LEFT]) {
                        SetEffect(eEffDataType_Ol40, eEffId_10, this, 0, -1, EFF_OWNER_SAME);
                        Snd.SeCall(SE_BLK_ROOM, SE_HIT, *this, 0, 0, 0, 0);
                        Snd.SeCall(SE_BLK_CORE, SE_NO_HIT, *this, 0, 0, 0, 0);
                    } else {
                        Snd.SeCall(SE_BLK_ROOM, SE_HIT_BROKEN, *this, 0, 0, 0, 0);
                    }
                    break;
                case PART_RIGHT:
                    if (!m_IsBroken[PART_RIGHT]) {
                        SetEffect(eEffDataType_Ol40, eEffId_0F, this, 0, -1, EFF_OWNER_SAME);
                        Snd.SeCall(SE_BLK_ROOM, SE_HIT, *this, 0, 0, 0, 0);
                        Snd.SeCall(SE_BLK_CORE, SE_NO_HIT, *this, 0, 0, 0, 0);
                    } else {
                        Snd.SeCall(SE_BLK_ROOM, SE_HIT_BROKEN, *this, 0, 0, 0, 0);
                    }
                    break;
                }
            }
        }
    }
}

void cOl40::R0_die() {
    dieCommon();
}

void cOl40::moveFront() {
    f32 rate = (f32)m_PartHp[PART_FRONT] / (f32)m_PartHpMax[PART_FRONT];
    switch (m_PartStep[PART_FRONT]) {
    case LOOK_WHOLE:
        if (rate <= 0.75f) {
            setFrontLook(LOOK_DAMAGE_1);
            m_PartStep[PART_FRONT]++;
        }
        break;
    case LOOK_DAMAGE_1:
        if (rate <= 0.5f) {
            setFrontLook(LOOK_DAMAGE_2);
            m_PartStep[PART_FRONT]++;
        }
        break;
    case LOOK_DAMAGE_2:
        if (rate <= 0.25f) {
            setFrontLook(LOOK_DAMAGE_3);
            m_PartStep[PART_FRONT]++;
        }
        break;
    case LOOK_DAMAGE_3:
        if (rate <= 0.0f) {
            setFrontLook(LOOK_BROKEN);
            m_PartStep[PART_FRONT]++;
        }
        break;
    case LOOK_BROKEN:
        m_IsBroken[PART_FRONT] = 1;
        break;
    }
}

void cOl40::moveBack() {
    f32 rate = (f32)m_PartHp[PART_BACK] / (f32)m_PartHpMax[PART_BACK];
    switch (m_PartStep[PART_BACK]) {
    case STEP_GLASS_WHOLE:
        if (rate <= 0.95f) {
            setBackGlassLook(LOOK_DAMAGE_1);
            m_PartStep[PART_BACK]++;
        }
        break;
    case STEP_GLASS_DAMAGE:
        if (rate <= 0.9f) {
            setBackGlassLook(LOOK_BROKEN);
            m_PartStep[PART_BACK]++;
        }
        break;
    case STEP_WHOLE:
        if (rate <= 0.75f) {
            setBackLook(LOOK_DAMAGE_1);
            m_PartStep[PART_BACK]++;
        }
        break;
    case STEP_DAMAGE_1:
        if (rate <= 0.5f) {
            setBackLook(LOOK_DAMAGE_2);
            m_PartStep[PART_BACK]++;
        }
        break;
    case STEP_DAMAGE_2:
        if (rate <= 0.25f) {
            setBackLook(LOOK_DAMAGE_3);
            m_PartStep[PART_BACK]++;
        }
        break;
    case STEP_DAMAGE_3:
        if (rate <= 0.0f) {
            setBackLook(LOOK_BROKEN);
            m_PartStep[PART_BACK]++;
        }
        break;
    case STEP_BROKEN:
        m_IsBroken[PART_BACK] = 1;
        break;
    }
}

void cOl40::moveLeft() {
    f32 rate = (f32)m_PartHp[PART_LEFT] / (f32)m_PartHpMax[PART_LEFT];
    switch (m_PartStep[PART_LEFT]) {
    case STEP_GLASS_WHOLE:
        if (rate <= 0.95f) {
            setLeftGlassLook(LOOK_DAMAGE_1);
            m_PartStep[PART_LEFT]++;
        }
        break;
    case STEP_GLASS_DAMAGE:
        if (rate <= 0.9f) {
            setLeftGlassLook(LOOK_BROKEN);
            m_PartStep[PART_LEFT]++;
        }
        break;
    case STEP_WHOLE:
        if (rate <= 0.75f) {
            setLeftLook(LOOK_DAMAGE_1);
            m_PartStep[PART_LEFT]++;
        }
        break;
    case STEP_DAMAGE_1:
        if (rate <= 0.5f) {
            setLeftLook(LOOK_DAMAGE_2);
            m_PartStep[PART_LEFT]++;
        }
        break;
    case STEP_DAMAGE_2:
        if (rate <= 0.25f) {
            setLeftLook(LOOK_DAMAGE_3);
            m_PartStep[PART_LEFT]++;
        }
        break;
    case STEP_DAMAGE_3:
        if (rate <= 0.0f) {
            setLeftLook(LOOK_BROKEN);
            m_PartStep[PART_LEFT]++;
        }
        break;
    case STEP_BROKEN:
        m_IsBroken[PART_LEFT] = 1;
        break;
    }
}

void cOl40::moveRight() {
    f32 rate = (f32)m_PartHp[PART_RIGHT] / (f32)m_PartHpMax[PART_RIGHT];
    switch (m_PartStep[PART_RIGHT]) {
    case STEP_GLASS_WHOLE:
        if (rate <= 0.95f) {
            setRightGlassLook(LOOK_DAMAGE_1);
            m_PartStep[PART_RIGHT]++;
        }
        break;
    case STEP_GLASS_DAMAGE:
        if (rate <= 0.9f) {
            setRightGlassLook(LOOK_BROKEN);
            m_PartStep[PART_RIGHT]++;
        }
        break;
    case STEP_WHOLE:
        if (rate <= 0.75f) {
            setRightLook(LOOK_DAMAGE_1);
            m_PartStep[PART_RIGHT]++;
        }
        break;
    case STEP_DAMAGE_1:
        if (rate <= 0.5f) {
            setRightLook(LOOK_DAMAGE_2);
            m_PartStep[PART_RIGHT]++;
        }
        break;
    case STEP_DAMAGE_2:
        if (rate <= 0.25f) {
            setRightLook(LOOK_DAMAGE_3);
            m_PartStep[PART_RIGHT]++;
        }
        break;
    case STEP_DAMAGE_3:
        if (rate <= 0.0f) {
            setRightLook(LOOK_BROKEN);
            m_PartStep[PART_RIGHT]++;
        }
        break;
    case STEP_BROKEN:
        m_IsBroken[PART_RIGHT] = 1;
        break;
    }
}

void cOl40::moveTopFront() {
    f32 rate = (f32)m_PartHp[PART_TOP_FRONT] / (f32)m_PartHpMax[PART_TOP_FRONT];
    switch (m_PartStep[PART_TOP_FRONT]) {
    case STEP_TOP_WHOLE:
        if (rate <= 0.5f) {
            setTopFrontLook(LOOK_DAMAGE_1);
            m_PartStep[PART_TOP_FRONT]++;
        }
        break;
    case STEP_TOP_DAMAGE:
        if (rate <= 0.0f) {
            setTopFrontLook(LOOK_BROKEN);
            m_PartStep[PART_TOP_FRONT]++;
        }
        break;
    case STEP_TOP_BROKEN:
        m_IsBroken[PART_TOP_FRONT] = 1;
        break;
    }
}

void cOl40::moveTopBack() {
    f32 rate = (f32)m_PartHp[PART_TOP_BACK] / (f32)m_PartHpMax[PART_TOP_BACK];
    switch (m_PartStep[PART_TOP_BACK]) {
    case STEP_TOP_WHOLE:
        if (rate <= 0.5f) {
            setTopBackLook(LOOK_DAMAGE_1);
            m_PartStep[PART_TOP_BACK]++;
        }
        break;
    case STEP_TOP_DAMAGE:
        if (rate <= 0.0f) {
            setTopBackLook(LOOK_BROKEN);
            m_PartStep[PART_TOP_BACK]++;
        }
        break;
    case STEP_TOP_BROKEN:
        m_IsBroken[PART_TOP_BACK] = 1;
        break;
    }
}

void cOl40::breakAll() {
    if (!m_IsBroken[PART_ALL]) {
        setBodyLook(LOOK_BROKEN);
        m_IsBroken[PART_ALL] = 1;
    }
}

void cOl40::setBodyLook(int look) {
    setMeshDispFromLayer(LAYER_BODY, false);
    setMeshDispFromLayer(LAYER_BODY_BROKEN, false);
    switch (look) {
    case LOOK_WHOLE:
        setMeshDispFromLayer(LAYER_BODY, true);
        break;
    case LOOK_BROKEN:
        startPiece(16);
        startPiece(17);
        startPiece(18);
        startPiece(19);
        setMeshDispFromLayer(LAYER_BODY_BROKEN, true);
        SetEffect(eEffDataType_Ol40, eEffId_1, this, 0, -1, EFF_OWNER_SAME);
        Snd.SeCall(SE_BLK_ROOM, SE_BODY_BREAK, *this, 0, 0, 0, 0);
        Snd.SeCall(SE_BLK_CORE, SE_NO_BOMB, *this, 0, 0, 0, 0);
        break;
    }
}

void cOl40::setFrontLook(int look) {
    setMeshDispFromLayer(LAYER_FRONT, false);
    setMeshDispFromLayer(LAYER_FRONT + LOOK_DAMAGE_1, false);
    setMeshDispFromLayer(LAYER_FRONT + LOOK_DAMAGE_2, false);
    setMeshDispFromLayer(LAYER_FRONT + LOOK_DAMAGE_3, false);
    setMeshDispFromLayer(LAYER_FRONT_2, false);
    setMeshDispFromLayer(LAYER_FRONT_2 + LOOK_DAMAGE_1, false);
    setMeshDispFromLayer(LAYER_FRONT_2 + LOOK_DAMAGE_2, false);
    switch (look) {
    case LOOK_WHOLE:
        setMeshDispFromLayer(LAYER_FRONT, true);
        setMeshDispFromLayer(LAYER_FRONT_2, true);
        break;
    case LOOK_DAMAGE_1:
        Snd.SeCall(SE_BLK_ROOM, SE_DENT, *this, 0, 0, 0, 0);
        setMeshDispFromLayer(LAYER_FRONT + LOOK_DAMAGE_1, true);
        setMeshDispFromLayer(LAYER_FRONT_2 + LOOK_DAMAGE_1, true);
        break;
    case LOOK_DAMAGE_2:
        Snd.SeCall(SE_BLK_ROOM, SE_DENT, *this, 0, 0, 0, 0);
        setMeshDispFromLayer(LAYER_FRONT + LOOK_DAMAGE_2, true);
        setMeshDispFromLayer(LAYER_FRONT_2 + LOOK_DAMAGE_2, true);
        break;
    case LOOK_DAMAGE_3:
        SetEffect(eEffDataType_Ol40, eEffId_7, this, 0, -1, EFF_OWNER_SAME);
        Snd.SeCall(SE_BLK_ROOM, SE_TEAR, *this, 0, 0, 0, 0);
        setMeshDispFromLayer(LAYER_FRONT + LOOK_DAMAGE_3, true);
        setMeshDispFromLayer(LAYER_FRONT_2 + LOOK_DAMAGE_2, true);
        startPiece(0);
        startPiece(1);
        startPiece(2);
        break;
    case LOOK_BROKEN:
        SetEffect(eEffDataType_Ol40, eEffId_8, this, 0, -1, EFF_OWNER_SAME);
        Snd.SeCall(SE_BLK_ROOM, SE_TEAR, *this, 0, 0, 0, 0);
        Snd.SeCall(SE_BLK_ROOM, SE_FRONT_BREAK, *this, 0, 0, 0, 0);
        setMeshDispFromLayer(LAYER_FRONT + LOOK_DAMAGE_3, true);
        setMeshDispFromLayer(LAYER_FRONT_2 + LOOK_DAMAGE_2, true);
        startPiece(3);
        startPiece(4);
        startPiece(5);
        startPiece(6);
        break;
    }
}

void cOl40::setBackGlassLook(int look) {
    setMeshDispFromLayer(LAYER_BACK_GLASS, false);
    setMeshDispFromLayer(LAYER_BACK_GLASS + LOOK_DAMAGE_1, false);
    switch (look) {
    case LOOK_WHOLE:
        setMeshDispFromLayer(LAYER_BACK_GLASS, true);
        break;
    case LOOK_DAMAGE_1:
        setMeshDispFromLayer(LAYER_BACK_GLASS + LOOK_DAMAGE_1, true);
        break;
    case LOOK_BROKEN:
        SetEffect(eEffDataType_Ol40, eEffId_3, this, 0, -1, EFF_OWNER_SAME);
        Snd.SeCall(SE_BLK_ROOM, SE_GLASS, *this, 0, 0, 0, 0);
        break;
    }
}

void cOl40::setBackLook(int look) {
    setMeshDispFromLayer(LAYER_BACK, false);
    setMeshDispFromLayer(LAYER_BACK + LOOK_DAMAGE_1, false);
    setMeshDispFromLayer(LAYER_BACK + LOOK_DAMAGE_2, false);
    setMeshDispFromLayer(LAYER_BACK + LOOK_DAMAGE_3, false);
    setMeshDispFromLayer(LAYER_BACK_2, false);
    setMeshDispFromLayer(LAYER_BACK_2 + LOOK_DAMAGE_1, false);
    setMeshDispFromLayer(LAYER_BACK_2 + LOOK_DAMAGE_2, false);
    switch (look) {
    case LOOK_WHOLE:
        setMeshDispFromLayer(LAYER_BACK, true);
        setMeshDispFromLayer(LAYER_BACK_2, true);
        break;
    case LOOK_DAMAGE_1:
        Snd.SeCall(SE_BLK_ROOM, SE_DENT, *this, 0, 0, 0, 0);
        setMeshDispFromLayer(LAYER_BACK + LOOK_DAMAGE_1, true);
        setMeshDispFromLayer(LAYER_BACK_2 + LOOK_DAMAGE_1, true);
        break;
    case LOOK_DAMAGE_2:
        Snd.SeCall(SE_BLK_ROOM, SE_DENT, *this, 0, 0, 0, 0);
        setMeshDispFromLayer(LAYER_BACK + LOOK_DAMAGE_2, true);
        setMeshDispFromLayer(LAYER_BACK_2 + LOOK_DAMAGE_2, true);
        break;
    case LOOK_DAMAGE_3:
        SetEffect(eEffDataType_Ol40, eEffId_9, this, 0, -1, EFF_OWNER_SAME);
        Snd.SeCall(SE_BLK_ROOM, SE_TEAR, *this, 0, 0, 0, 0);
        setMeshDispFromLayer(LAYER_BACK + LOOK_DAMAGE_3, true);
        setMeshDispFromLayer(LAYER_BACK_2 + LOOK_DAMAGE_2, true);
        startPiece(7);
        break;
    case LOOK_BROKEN:
        SetEffect(eEffDataType_Ol40, eEffId_0A, this, 0, -1, EFF_OWNER_SAME);
        Snd.SeCall(SE_BLK_ROOM, SE_TEAR, *this, 0, 0, 0, 0);
        setMeshDispFromLayer(LAYER_BACK + LOOK_DAMAGE_3, true);
        setMeshDispFromLayer(LAYER_BACK_2 + LOOK_DAMAGE_2, true);
        startPiece(8);
        startPiece(9);
        startPiece(10);
        startPiece(11);
        break;
    }
}

void cOl40::setLeftGlassLook(int look) {
    setMeshDispFromLayer(LAYER_LEFT_GLASS, false);
    setMeshDispFromLayer(LAYER_LEFT_GLASS + LOOK_DAMAGE_1, false);
    switch (look) {
    case LOOK_WHOLE:
        setMeshDispFromLayer(LAYER_LEFT_GLASS, true);
        break;
    case LOOK_DAMAGE_1:
        setMeshDispFromLayer(LAYER_LEFT_GLASS + LOOK_DAMAGE_1, true);
        break;
    case LOOK_BROKEN:
        Snd.SeCall(SE_BLK_ROOM, SE_LEFT_GLASS_BREAK, *this, 0, 0, 0, 0);
        Snd.SeCall(SE_BLK_ROOM, SE_GLASS, *this, 0, 0, 0, 0);
        SetEffect(eEffDataType_Ol40, eEffId_5, this, 0, -1, EFF_OWNER_SAME);
        break;
    }
}

void cOl40::setLeftLook(int look) {
    setMeshDispFromLayer(LAYER_LEFT, false);
    setMeshDispFromLayer(LAYER_LEFT + LOOK_DAMAGE_1, false);
    setMeshDispFromLayer(LAYER_LEFT + LOOK_DAMAGE_2, false);
    setMeshDispFromLayer(LAYER_LEFT + LOOK_DAMAGE_3, false);
    switch (look) {
    case LOOK_WHOLE:
        setMeshDispFromLayer(LAYER_LEFT, true);
        break;
    case LOOK_DAMAGE_1:
        Snd.SeCall(SE_BLK_ROOM, SE_DENT, *this, 0, 0, 0, 0);
        setMeshDispFromLayer(LAYER_LEFT + LOOK_DAMAGE_1, true);
        break;
    case LOOK_DAMAGE_2:
        Snd.SeCall(SE_BLK_ROOM, SE_DENT, *this, 0, 0, 0, 0);
        setMeshDispFromLayer(LAYER_LEFT + LOOK_DAMAGE_2, true);
        break;
    case LOOK_DAMAGE_3:
        Snd.SeCall(SE_BLK_ROOM, SE_DENT, *this, 0, 0, 0, 0);
        setMeshDispFromLayer(LAYER_LEFT + LOOK_DAMAGE_3, true);
        break;
    case LOOK_BROKEN:
        SetEffect(eEffDataType_Ol40, eEffId_0C, this, 0, -1, EFF_OWNER_SAME);
        Snd.SeCall(SE_BLK_ROOM, SE_TEAR, *this, 0, 0, 0, 0);
        setMeshDispFromLayer(LAYER_LEFT + LOOK_DAMAGE_3, true);
        startPiece(12);
        startPiece(13);
        break;
    }
}

void cOl40::setRightGlassLook(int look) {
    setMeshDispFromLayer(LAYER_RIGHT_GLASS, false);
    setMeshDispFromLayer(LAYER_RIGHT_GLASS + LOOK_DAMAGE_1, false);
    switch (look) {
    case LOOK_WHOLE:
        setMeshDispFromLayer(LAYER_RIGHT_GLASS, true);
        break;
    case LOOK_DAMAGE_1:
        setMeshDispFromLayer(LAYER_RIGHT_GLASS + LOOK_DAMAGE_1, true);
        break;
    case LOOK_BROKEN:
        Snd.SeCall(SE_BLK_ROOM, SE_GLASS, *this, 0, 0, 0, 0);
        SetEffect(eEffDataType_Ol40, eEffId_4, this, 0, -1, EFF_OWNER_SAME);
        break;
    }
}

void cOl40::setRightLook(int look) {
    setMeshDispFromLayer(LAYER_RIGHT, false);
    setMeshDispFromLayer(LAYER_RIGHT + LOOK_DAMAGE_1, false);
    setMeshDispFromLayer(LAYER_RIGHT + LOOK_DAMAGE_2, false);
    setMeshDispFromLayer(LAYER_RIGHT + LOOK_DAMAGE_3, false);
    switch (look) {
    case LOOK_WHOLE:
        setMeshDispFromLayer(LAYER_RIGHT, true);
        break;
    case LOOK_DAMAGE_1:
        Snd.SeCall(SE_BLK_ROOM, SE_DENT, *this, 0, 0, 0, 0);
        setMeshDispFromLayer(LAYER_RIGHT + LOOK_DAMAGE_1, true);
        break;
    case LOOK_DAMAGE_2:
        Snd.SeCall(SE_BLK_ROOM, SE_DENT, *this, 0, 0, 0, 0);
        setMeshDispFromLayer(LAYER_RIGHT + LOOK_DAMAGE_2, true);
        break;
    case LOOK_DAMAGE_3:
        Snd.SeCall(SE_BLK_ROOM, SE_DENT, *this, 0, 0, 0, 0);
        setMeshDispFromLayer(LAYER_RIGHT + LOOK_DAMAGE_3, true);
        break;
    case LOOK_BROKEN:
        SetEffect(eEffDataType_Ol40, eEffId_0B, this, 0, -1, EFF_OWNER_SAME);
        Snd.SeCall(SE_BLK_ROOM, SE_TEAR, *this, 0, 0, 0, 0);
        setMeshDispFromLayer(LAYER_RIGHT + LOOK_DAMAGE_3, true);
        startPiece(14);
        startPiece(15);
        break;
    }
}

void cOl40::setTopFrontLook(int look) {
    setMeshDispFromLayer(LAYER_TOP_FRONT, false);
    setMeshDispFromLayer(LAYER_TOP_FRONT + LOOK_DAMAGE_1, false);
    switch (look) {
    case LOOK_WHOLE:
        setMeshDispFromLayer(LAYER_TOP_FRONT, true);
        break;
    case LOOK_DAMAGE_1:
        setMeshDispFromLayer(LAYER_TOP_FRONT + LOOK_DAMAGE_1, true);
        break;
    case LOOK_BROKEN:
        SetEffect(eEffDataType_Ol40, eEffId_2, this, 0, -1, EFF_OWNER_SAME);
        Snd.SeCall(SE_BLK_ROOM, SE_GLASS, *this, 0, 0, 0, 0);
        break;
    }
}

void cOl40::setTopBackLook(int look) {
    setMeshDispFromLayer(LAYER_TOP_BACK, false);
    setMeshDispFromLayer(LAYER_TOP_BACK + LOOK_DAMAGE_1, false);
    switch (look) {
    case LOOK_WHOLE:
        setMeshDispFromLayer(LAYER_TOP_BACK, true);
        break;
    case LOOK_DAMAGE_1:
        setMeshDispFromLayer(LAYER_TOP_BACK + LOOK_DAMAGE_1, true);
        break;
    case LOOK_BROKEN:
        SetEffect(eEffDataType_Ol40, eEffId_6, this, 0, -1, EFF_OWNER_SAME);
        Snd.SeCall(SE_BLK_ROOM, SE_GLASS, *this, 0, 0, 0, 0);
        break;
    }
}

void cOl40::startPiece(int no) {
    int parts = -1;
    switch (no) {
    case 0:
        parts = 30;
        break;
    case 1:
        parts = 8;
        break;
    case 2:
        parts = 7;
        break;
    case 3:
        parts = 9;
        break;
    case 4:
        parts = 10;
        break;
    case 5:
        parts = 11;
        break;
    case 6:
        parts = 12;
        break;
    case 7:
        parts = 35;
        break;
    case 8:
        parts = 23;
        break;
    case 9:
        parts = 24;
        break;
    case 10:
        parts = 25;
        break;
    case 11:
        parts = 26;
        break;
    case 12:
        parts = 31;
        break;
    case 13:
        parts = 33;
        break;
    case 14:
        parts = 32;
        break;
    case 15:
        parts = 34;
        break;
    case 16:
        parts = 1;
        break;
    case 17:
        parts = 3;
        break;
    case 18:
        parts = 2;
        break;
    case 19:
        parts = 4;
        break;
    case 20:
        break;
    }
    if (parts != -1 && getParts(parts)) {
        bitOn(getParts(parts)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOn(getParts(parts)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
        cVec speed = ZeroVec;
        cVec rotSpeed = ZeroVec;
        speed.x += fRand1_1() * 0.05f;
        speed.y += fRand0_1() * 0.15f + 0.1f;
        speed.z += fRand1_1() * 0.05f;
        rotSpeed.x += fRand1_1() * 0.1f;
        rotSpeed.y += fRand1_1() * 0.1f;
        rotSpeed.z += fRand1_1() * 0.1f;
        m_Piece[no].start(&getParts(parts)->m_Mtx, speed, rotSpeed, -0.016f);
    }
}

/* GUESS: the name */
static inline void setPartsRot(cParts *pParts, const cVec &rot) { pParts->m_Rot = rot; }

void cOl40::moveShake() {
    if (getParts(PARTS_BODY)) {
        cVec pos = getParts(PARTS_BODY)->getLocalTranslation();
        cVec rot = getParts(PARTS_BODY)->m_Rot;
        pos.y = m_BodyPos.y + m_ShakeHeight * capVu0Sin(m_ShakeAng);
        rot.x = m_BodyRot.x + m_ShakeRotX * capVu0Sin(m_ShakeAng);
        rot.z = m_BodyRot.z + m_ShakeRotZ * capVu0Sin(m_ShakeAng);
        m_ShakeAng = Adjust_theta(m_ShakeAng + PI / 4.0f);
        m_ShakeHeight *= 0.9f;
        m_ShakeRotX *= 0.9f;
        m_ShakeRotZ *= 0.9f;
        *getParts(PARTS_BODY)->m_pLocalPos = pos;
        setPartsRot(getParts(PARTS_BODY), rot);
    }
}

void cOl40::startShake(f32 damage) {
    if (damage > 20.0f) {
        damage = 20.0f;
    }
    if (damage < 5.0f) {
        damage = 5.0f;
    }
    f32 rate = damage / 20.0f;
    m_ShakeHeight = rate * 0.09f;
    m_ShakeRotX = rate * (PI / 90.0f) * fRndNot0();
    m_ShakeRotZ = rate * (PI / 90.0f) * fRndNot0();
    if (irand() & 1) {
        m_ShakeAng = 0.0f;
    } else {
        m_ShakeAng = PI;
    }
}

int cOl40::isDead() {
    return m_IsBroken[PART_ALL];
}

void cOl40::setVitalMax(int vital) {
    setPartHp(PART_FRONT, vital);
    setPartHp(PART_BACK, vital);
    setPartHp(PART_LEFT, vital);
    setPartHp(PART_RIGHT, vital);
}

void cOl40::Trans_Extra() {
    KageDraw();
}
