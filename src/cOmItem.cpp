#include <new>
#include "cOmItem.h"
#include "bit.h"
#include "capVu0.h"
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSkillListManager.h"
#include "cActionButton.h"
#include "cEmManage.h"
#include "cHeatSys.h"
#include "cMessage.h"
#include "cSnd.h"
#include "dbObj.h"
#include "pl00.h"
#include "rnd.h"
#include "setScrollFlagScrollLayer.h"
#include "cDamageUnit.h"
#include "cParts.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "turn.h"

static void (cOmItem::*R0_func[])() = {
    &cOmItem::R0_wait,
    &cOmItem::R0_die
};

cOmItem::cOmItem() {
    m_pClassName = "cOmItem";
    m_ItemNo = 0;
    m_ItemFlag.m_Flag = 0;
    m_BlockObj = 0;
    m_pDamageGive = 0;
}

cOmItem::~cOmItem() {
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive);
        m_pDamageGive = 0;
    }
}

int cOmItem::Initialize() {
    cOmBase::Initialize();
    m_Gravity = 0.02f;
    m_Speed.x = 0.0f;
    m_Speed.y = m_Gravity * 10.0f;
    m_Speed.z = 0.0f;
    m_pParent = 0;
    m_ParentPartsNo = 0;
    m_IsTaken = 0;
    m_ActType = ACT_TYPE_NONE;
    m_IsPickUp = 0;
    m_IsNoNearFade = 0;
    switch (m_Id) {
    case OBJ_ID_OMBC:
        m_Scale.x = m_Scale.y = m_Scale.z = 4.0f;
        break;
    case OBJ_ID_ITEM_GOLD_1000:
    case OBJ_ID_ITEM_GOLD_500:
    case OBJ_ID_ITEM_GOLD_200:
    case OBJ_ID_ITEM_GOLD_3D6:
    case OBJ_ID_ITEM_GOLD_1000_3D7:
    case OBJ_ID_ITEM_GOLD_2000:
        m_Scale.x = m_Scale.y = m_Scale.z = 2.0f;
        break;
    case OBJ_ID_ITEM_3DA:
    case OBJ_ID_ITEM_3DB:
    case OBJ_ID_ITEM_3DC:
    case OBJ_ID_OMDD:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.5f;
        m_ActType = ACT_TYPE_OPEN;
        bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
        break;
    case OBJ_ID_OMED:
        m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_ALL, this);
        if (m_pDamageGive) {
            m_pDamageGive->AddDamageCollSphere(m_Mtx, cVec(0.0f, 0.0f, 0.0f), 2.5f);
            m_pDamageGive->m_DamageNo = DAMAGE_NO_BOMB2;
            m_pDamageGive->m_Damage = 80;
            m_pDamageGive->SetDamageCollActive(false);
        }
        break;
    }
    switch (m_Id) {
    case OBJ_ID_OMBC:
    case OBJ_ID_ITEM_KEY:
    case OBJ_ID_ITEM_KEY_CARD:
        m_RaderMark = 1;
        break;
    }
    setGetRangeLong(false);
    setScrCheck(true);
    bitOff(m_OmFlag, OM_FLAG_NO_SUSPEND);
    if (!bitTest(m_OmStat, OM_STAT_FIX_POS) && m_ItemNo == 0) {
        m_ItemNo = CoreSave.addSaveItem((eObjId)m_Id, getPos(), getRot(), m_DropItem, m_ItemFlag);
    }
    m_DropItemOld = m_DropItem;
    m_ItemFlagOld.m_Flag = m_ItemFlag.m_Flag;
    return 1;
}

void cOmItem::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        if (!m_IsNoNearFade) {
            fadeNearCamera(0);
        }
        updateSave();
        moveEnd();
    }
}

void cOmItem::updateSave() {
    if (bitTest(m_OmStat, OM_STAT_FIX_POS) != true) {
        if (m_DropItem != m_DropItemOld || m_ItemFlag.m_Flag != m_ItemFlagOld.m_Flag || m_PosOld != *m_pPos) {
            CoreSave.updateSaveItem(m_ItemNo, getPos(), getRot(), m_DropItem, m_ItemFlag);
        } else if (bitTest(m_ItemFlag.m_Flag, ITEM_FIX_POS) == true && m_RotOld != m_Rot) {
            CoreSave.updateSaveItem(m_ItemNo, getPos(), getRot(), m_DropItem, m_ItemFlag);
        }
        m_DropItemOld = m_DropItem;
        m_ItemFlagOld.m_Flag = m_ItemFlag.m_Flag;
    }
}

/* GUESS: the names of these three */
static inline int getPlayerHp() {
    return Getplayer()->m_Hp;
}

static inline int getPlayerHpMax() {
    return Getplayer()->m_HpMax;
}

static inline void getItemSe(cPlBase *pPlayer, s16 no) {
    if (((pl00 *)pPlayer)->isPl03()) {
        Snd.SeCall(SE_BLK_ROOM, 200, *pPlayer, 0, 0, 0, 0);
    } else {
        Snd.SeCall(SE_BLK_CORE, no, *pPlayer, 0, 0, 0, 0);
    }
}

void cOmItem::R0_wait() {
    cPlBase *pPlayer = Getplayer();
    cVec start;
    cVec end;
    if (isKeyItem() == 1) {
        cVec back;
        if (g_SceAt.isHitFall(*getPos(), &back) == 1) {
            cVec pos = *getPos();
            pos.x = back.x;
            pos.z = back.z;
            setPos(pos);
        }
    }
    switch (m_Rno2) {
    case STEP_INIT:
        if (bitTest(m_ItemFlag.m_Flag, ITEM_FIX_POS) == true) {
            m_Rno2 = STEP_BLOCK;
            break;
        }
        m_SeTimer = irand() % 30 + 30;
        m_StartPosY = m_pPos->y;
        m_Rno2++;
    case STEP_JUMP:
        start = *m_pPos;
        *m_pPos += m_Speed;
        end = *m_pPos;
        m_Speed.y -= m_Gravity;
        if (m_Speed.y < 0.0f && m_pPos->y <= m_StartPosY) {
            cVec hit;
            start.y += 0.5f;
            end.y -= 1.0f;
            if (ChkLine(start, end, &hit, 0, AK_HIT_INFO::KIND_FLOOR, AK_HIT_INFO::FLAG_WATER, 0, 0, 0, 0, 0, 0, true)) {
                f32 y = hit.y + 0.5f;
                if (m_pPos->y < y) {
                    m_pPos->y = y;
                    m_Rno2 = STEP_BLOCK;
                }
            }
        } else {
            cVec hit;
            start.y -= 0.5f;
            end.y += 1.0f;
            if (ChkLine(start, end, &hit, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::FLAG_WATER, 0, 0, 0, 0, 0, 0, true)) {
                f32 y = hit.y - 0.5f;
                if (m_pPos->y > y) {
                    m_pPos->y = y;
                }
            }
        }
        if (getPos()->y < -900.0f) {
            if (isKeyItem() == 1) {
                m_Speed.y = m_Gravity * 10.0f;
                setPos(*Getplayer()->getPos());
                m_Rno2 = STEP_INIT;
            } else {
                setRno(this, R0_DIE, 0, 0, 0);
                return;
            }
        }
        break;
    case STEP_BLOCK:
        if (m_BlockObj == 0 || Sce()->isOmBreak(m_BlockObj) == true) {
            m_Rno2++;
        }
        m_Speed.x = 0.0f;
        m_Speed.y = -m_Gravity;
        m_Speed.z = 0.0f;
        break;
    case STEP_LIE:
        if (!bitTest(m_ItemFlag.m_Flag, ITEM_FIX_POS)) {
            if (m_pParent == 0) {
                start = *m_pPos;
                *m_pPos += m_Speed;
                end = *m_pPos;
                m_Speed.y -= m_Gravity;
                if (m_Speed.y <= 0.0f) {
                    cVec hit;
                    start.y += 0.5f;
                    end.y -= 1.0f;
                    if (ChkLine(start, end, &hit, 0, AK_HIT_INFO::KIND_FLOOR, AK_HIT_INFO::FLAG_WATER, 0, 0, 0, 0, 0, 0, true)) {
                        f32 y = hit.y + 0.5f;
                        if (m_pPos->y < y) {
                            m_pPos->y = y;
                            m_Speed.y = -m_Gravity;
                        }
                    }
                }
            }
            m_Rot.y += RAD(5.0f);
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        if (pPlayer->m_Hp <= 0) {
            return;
        }
        if (Sys.m_PickUpId == OBJ_ID_NONE) {
            if (m_ActType == ACT_TYPE_NONE) {
                if (isInReach() == 1) {
                    switch (m_Id) {
                    default:
                        SetActionPickUpItem(this);
                        break;
                    case OBJ_ID_OMBC:
                    case OBJ_ID_ITEM_GOLD_1000:
                    case OBJ_ID_ITEM_GOLD_500:
                    case OBJ_ID_ITEM_GOLD_200:
                    case OBJ_ID_OMCB:
                    case OBJ_ID_ITEM_GOLD_3D2:
                    case OBJ_ID_ITEM_GOLD_3D6:
                    case OBJ_ID_ITEM_GOLD_1000_3D7:
                    case OBJ_ID_ITEM_GOLD_2000:
                    case OBJ_ID_ITEM_KEY:
                    case OBJ_ID_ITEM_KEY_CARD:
                    case OBJ_ID_OMEC:
                    case OBJ_ID_OMED:
                        setPickedUp();
                        break;
                    }
                }
            } else if (isInReach() == 1) {
                if (!m_IsPickUp) {
                    if (isNear()) {
                        g_ActBtn.set(SCE_PRIORITY_8, (eActType)m_ActType, ACT_BTN_TYPE_0, (void *)cOmItem::pickUp, this, ACT_FUNC_CALL);
                    } else {
                        g_ActBtn.set(SCE_PRIORITY_7, (eActType)m_ActType, ACT_BTN_TYPE_0, (void *)cOmItem::pickUp, this, ACT_FUNC_CALL);
                    }
                } else {
                    m_Rot.y += Turn_dest(*getPos(), getRot()->y, *Getplayer()->getPos(), PI);
                    m_Rot.y = Adjust_theta(m_Rot.y);
                    if (m_DropItem != OBJ_ID_NONE) {
                        m_Rno2 = STEP_OPEN_LID;
                    } else {
                        m_ActType = ACT_TYPE_NONE;
                    }
                    Snd.SeCall(SE_BLK_CORE, 251, *this, 0, 0, 0, 0);
                    m_pParent = 0;
                    if (!bitTest(m_OmStat, OM_STAT_FIX_POS)) {
                        CoreSave.deleteSaveItem(m_ItemNo);
                    } else {
                        g_RoomSave.setOmBreak(m_SaveName);
                    }
                }
            }
        }
        m_SeTimer--;
        if (m_SeTimer <= 0) {
            m_SeTimer = 60;
            SetEffectPos(eEffDataType_Core, eEffId_1B, 0, *m_pPos, 1.0f, -1);
        }
        break;
    case STEP_TAKE: {
        int add;
        int hp;
        m_StateTimer = 30;
        m_IsNoNearFade = 1;
        m_IsTaken = 1;
        switch (m_Id) {
        default: {
            if (getPlayerHp() == getPlayerHpMax()) {
                addGold(1000);
            }
            add = getPlayerHpMax();
            hp = getPlayerHp();
            int hpMax = getPlayerHpMax();
            hp += add;
            if (hp > hpMax) {
                hp = getPlayerHpMax();
            }
            Getplayer()->setHp(hp);
            ((pl00 *)Getplayer())->m_DizzyPoint = 0;
            getItemSe(pPlayer, 0xDC);
            break;
        }
        case OBJ_ID_ITEM_3D1: {
            if (getPlayerHp() == getPlayerHpMax()) {
                addGold(500);
            }
            add = getPlayerHpMax();
            add = (int)(add * 0.5f);
            hp = getPlayerHp();
            int hpMax = getPlayerHpMax();
            hp += add;
            if (hp > hpMax) {
                hp = getPlayerHpMax();
            }
            Getplayer()->setHp(hp);
            ((pl00 *)Getplayer())->m_DizzyPoint = 0;
            getItemSe(pPlayer, 0xDF);
            break;
        }
        case OBJ_ID_ITEM_LIFE_3C8: {
            if (getPlayerHp() == getPlayerHpMax()) {
                addGold(200);
            }
            add = getPlayerHpMax();
            add = (int)(add * 0.3f);
            hp = getPlayerHp();
            int hpMax = getPlayerHpMax();
            hp += add;
            if (hp > hpMax) {
                hp = getPlayerHpMax();
            }
            Getplayer()->setHp(hp);
            ((pl00 *)Getplayer())->m_DizzyPoint = 0;
            getItemSe(pPlayer, 0xD2);
            break;
        }
        case OBJ_ID_ITEM_3C1: {
            if (getPlayerHp() == getPlayerHpMax()) {
                addGold(100);
            }
            add = getPlayerHpMax();
            add = (int)(add * 0.2f);
            hp = getPlayerHp();
            int hpMax = getPlayerHpMax();
            hp += add;
            if (hp > hpMax) {
                hp = getPlayerHpMax();
            }
            Getplayer()->setHp(hp);
            ((pl00 *)Getplayer())->m_DizzyPoint = 0;
            getItemSe(pPlayer, 0xD3);
            break;
        }
        case OBJ_ID_ITEM_3E0:
            if ((u32)CoreSave.getGodItemNum() >= CoreSave.getReelItem()) {
                addGold(300);
            }
            CoreSave.addGodItem(1);
            getItemSe(pPlayer, 0xD4);
            break;
        case OBJ_ID_ITEM_3E1:
            if ((u32)CoreSave.getGodItemNum() >= CoreSave.getReelItem()) {
                addGold(700);
            }
            CoreSave.addGodItem(1);
            CoreSave.addGodItem(1);
            getItemSe(pPlayer, 0xDF);
            break;
        case OBJ_ID_ITEM_3DE:
            if ((u32)CoreSave.getGodItemNum() >= CoreSave.getReelItem()) {
                addGold(1500);
            }
            CoreSave.addGodItem(1);
            CoreSave.addGodItem(1);
            CoreSave.addGodItem(1);
            getItemSe(pPlayer, 0xDF);
            break;
        case OBJ_ID_ITEM_3E2:
            if (g_HeatSys.m_HeatGage == g_HeatSys.m_HeatGageMax) {
                addGold(1000);
            }
            g_HeatSys.AddHeatGage(120.0f, 1);
            getItemSe(pPlayer, 0xDE);
            break;
        case OBJ_ID_ITEM_KEY_CARD:
            CoreSave.addKeyCard(1);
            getItemSe(pPlayer, 0xD3);
            break;
        case OBJ_ID_ITEM_KEY:
            CoreSave.addKey(1);
            getItemSe(pPlayer, 0xD3);
            break;
        case OBJ_ID_ITEM_GOLD_3D2:
            addGold(3000);
            getItemSe(pPlayer, 0xDC);
            break;
        case OBJ_ID_OMD3:
            addGold(200);
            getItemSe(pPlayer, 0xDC);
            break;
        case OBJ_ID_OMD4:
            addGold(200);
            getItemSe(pPlayer, 0xDC);
            break;
        case OBJ_ID_OMD5:
            addGold(1000);
            getItemSe(pPlayer, 0xDC);
            break;
        case OBJ_ID_ITEM_GOLD_3D6:
            addGold(200);
            getItemSe(pPlayer, 0xD4);
            break;
        case OBJ_ID_ITEM_GOLD_1000_3D7:
            addGold(1000);
            getItemSe(pPlayer, 0xDE);
            break;
        case OBJ_ID_ITEM_GOLD_2000:
            addGold(2000);
            getItemSe(pPlayer, 0xDC);
            break;
        case OBJ_ID_ITEM_3DA:
        case OBJ_ID_ITEM_3DB:
        case OBJ_ID_ITEM_3DC:
        case OBJ_ID_OMDD:
            CoreSave.addKeyItem(0, 1);
            getItemSe(pPlayer, 0xDC);
            break;
        case OBJ_ID_ITEM_3DF:
            ((pl00 *)pPlayer)->setPowerUp();
            getItemSe(pPlayer, 0xDF);
            Snd.SeCall(SE_BLK_CORE, 252, *this, 0, 0, 0, 0);
            break;
        case OBJ_ID_OMBC:
            getItemSe(pPlayer, 0xD3);
            break;
        case OBJ_ID_ITEM_GOLD_1000:
            addGold(1000);
            getItemSe(pPlayer, 0xDC);
            break;
        case OBJ_ID_ITEM_GOLD_500:
            addGold(500);
            getItemSe(pPlayer, 0xDE);
            break;
        case OBJ_ID_ITEM_GOLD_200:
            addGold(200);
            getItemSe(pPlayer, 0xD4);
            break;
        case OBJ_ID_OMCA:
            bitOnTop(&Sys.m_Flag584, cSys::NO584_JUKE_BOX_0);
            getItemSe(pPlayer, 0xDF);
            break;
        case OBJ_ID_OMCB:
            bitOnTop(&Sys.m_Flag584, cSys::NO584_JUKE_BOX_1);
            getItemSe(pPlayer, 0xDF);
            break;
        case OBJ_ID_OMCC:
            bitOnTop(&Sys.m_Flag584, cSys::NO584_JUKE_BOX_2);
            getItemSe(pPlayer, 0xDF);
            break;
        case OBJ_ID_OMCD:
            bitOnTop(&Sys.m_Flag584, cSys::NO584_JUKE_BOX_3);
            getItemSe(pPlayer, 0xDF);
            break;
        case OBJ_ID_OMEC:
            if (irand() & 1) {
                Snd.SeCall(SE_BLK_CORE, 248, *pPlayer, 0, 0, 0, 0);
            } else {
                Snd.SeCall(SE_BLK_CORE, 249, *pPlayer, 0, 0, 0, 0);
            }
            Snd.SeCall(SE_BLK_ROOM, 264, *this, 0, 0, 0, 0);
            break;
        case OBJ_ID_OMED:
            if (m_pDamageGive) {
                m_pDamageGive->SetDamageCollFlashActive(true, 3);
            }
            SetEffectPos(eEffDataType_Core, eEffId_12, 0, *getPos(), 1.0f, -1);
            Snd.SeCall(SE_BLK_CORE, SE_NO_BOMB, *this, 0, 0, 0, 0);
            break;
        }
        Sys.m_PickUpId = m_Id;
        m_StateTimer = 5;
        m_Rno2++;
    }
    case STEP_TAKE_FADE:
        m_Rot.y += RAD(30.0f);
        m_Rot.y = Adjust_theta(m_Rot.y);
        if (m_StateTimer != 0) {
            m_StateTimer--;
            m_pPos->y += 0.2f;
        }
        if (m_Color.w > 1.0f) {
            m_Color.w = 1.0f;
        }
        m_Color.w -= 0.02f;
        m_ModelFlag |= MODEL_FADE;
        if (m_Color.w <= 0.15f) {
            m_ModelFlag |= MODEL_NO_CLIP_OUT;
            m_ModelFlag &= ~MODEL_FADE;
            m_Color.w = 0.0f;
            setRno(this, R0_DIE, 0, 0, 0);
        }
        break;
    case STEP_CARRIED:
        m_SeTimer = irand() % 30 + 30;
        m_Rno2++;
        break;
    case STEP_OPEN_LID:
        if (getParts(1)) {
            getParts(1)->m_Rot.x += RAD(-10.0f);
            if (getParts(1)->m_Rot.x < -PI / 2.0f) {
                getParts(1)->m_Rot.x = -PI / 2.0f;
                m_Rno2++;
            }
        } else {
            m_Rno2++;
        }
        break;
    case STEP_OPEN_ITEM: {
        cOmItem *pItem = 0;
        Snd.SeCall(SE_BLK_CORE, SE_NO_ITEM, *this, 0, 0, 0, 0);
        if (m_DropItem < OBJ_ID_ITEM_GOD_REEL) {
            pItem = (cOmItem *)g_EmManage.CreateItem(*m_pPos, (eObjId)m_DropItem, 0);
            m_Rno2++;
        } else if (m_DropItem < 0x940) {
            if (CoreSave.ckGodReel((eCommandNo)(m_DropItem - OBJ_ID_ITEM_GOD_REEL)) == 1) {
                pItem = (cOmItem *)g_EmManage.CreateItem(*m_pPos, OBJ_ID_ITEM_GOLD_1000_3D7, 0);
                m_Rno2++;
            } else {
                m_Rno2 = STEP_GET;
            }
        } else if (m_DropItem < OBJ_ID_ITEM_SKILL) {
            if (m_DropItem == OBJ_ID_ITEM_9C2) {
                pItem = (cOmItem *)g_EmManage.CreateItem(*m_pPos, OBJ_ID_ITEM_GOLD_3D2, 0);
            }
            m_Rno2++;
        } else if (m_DropItem < 0xB00) {
            if (CoreSave.getSkill((PL_SKILL)(m_DropItem - OBJ_ID_ITEM_SKILL)) >= 0) {
                pItem = (cOmItem *)g_EmManage.CreateItem(*m_pPos, OBJ_ID_ITEM_GOLD_1000_3D7, 0);
                m_Rno2++;
            } else {
                m_Rno2 = STEP_GET;
            }
        }
        if (pItem) {
            if (bitTest(m_ItemFlag.m_Flag, ITEM_SCR_CHECK) == true) {
                pItem->m_ItemFlag.m_Flag |= 1 << ITEM_SCR_CHECK;
            } else {
                pItem->m_ItemFlag.m_Flag &= ~(1 << ITEM_SCR_CHECK);
            }
            if (bitTest(m_ItemFlag.m_Flag, ITEM_RANGE_LONG) == true) {
                pItem->m_ItemFlag.m_Flag |= 1 << ITEM_RANGE_LONG;
            } else {
                pItem->m_ItemFlag.m_Flag &= ~(1 << ITEM_RANGE_LONG);
            }
        }
        break;
    }
    case STEP_OPEN_FADE:
        m_IsTaken = 1;
        setScrSollEnable(false);
        m_IsNoNearFade = 1;
        if (m_Color.w > 1.0f) {
            m_Color.w = 1.0f;
        }
        m_Color.w -= 0.02f;
        m_ModelFlag |= MODEL_FADE;
        if (m_Color.w <= 0.15f) {
            m_ModelFlag |= MODEL_NO_CLIP_OUT;
            m_ModelFlag &= ~MODEL_FADE;
            m_Color.w = 0.0f;
            setRno(this, R0_DIE, 0, 0, 0);
        }
        break;
    case STEP_GET:
        m_pContent = 0;
        if (m_DropItem < 0x940) {
            m_pContent = (cOmBase *)CreateObj(OBJ_ID_OMC7, OBJ_ID_NONE);
        } else {
            m_pContent = (cOmBase *)CreateObj(OBJ_ID_OMC6, OBJ_ID_NONE);
        }
        if (m_pContent) {
            m_pContent->Initialize();
            bitOff(m_pContent->m_OmFlag, OM_FLAG_NO_SUSPEND);
            m_pContent->setPos(*getPos());
            if (m_DropItem < 0x940) {
                m_pContent->m_Rot.x = PI / 4.0f;
                m_pContent->m_Rot.y = -PI / 4.0f;
            } else {
                m_pContent->m_Rot.x = RAD(80.0f);
            }
        }
        m_StateTimer = 30;
        m_Rno2++;
        break;
    case STEP_GET_SCROLL:
        if (m_StateTimer < 0) {
            if (m_DropItem < 0x940) {
                eCommandNo no = (eCommandNo)(m_DropItem - OBJ_ID_ITEM_GOD_REEL);
                CoreSave.setGodReel(no);
                getCockpit()->m_Scroll.OnScroll(no, 0);
            } else {
                PL_SKILL skill = (PL_SKILL)(m_DropItem - OBJ_ID_ITEM_SKILL);
                g_SkillList.AddSkill(skill, 1);
                getCockpit()->m_Scroll.OnScroll(skill, 1);
            }
            m_Rno2++;
        }
        m_StateTimer--;
        if (m_pContent) {
            m_pContent->m_pPos->y += 0.18f;
        }
        break;
    case STEP_GET_FADE:
        m_IsTaken = 1;
        setScrSollEnable(false);
        m_IsNoNearFade = 1;
        if (m_Color.w > 1.0f) {
            m_Color.w = 1.0f;
        }
        m_Color.w -= 0.02f;
        m_ModelFlag |= MODEL_FADE;
        if (m_Color.w <= 0.05f) {
            m_ModelFlag |= MODEL_NO_CLIP_OUT;
            m_ModelFlag &= ~MODEL_FADE;
            m_Color.w = 0.0f;
            m_StateTimer = 120;
            m_Rno2++;
        }
        break;
    case STEP_GET_END:
        m_StateTimer--;
        if (m_StateTimer < 0) {
            if (m_pContent) {
                ReleaseObj(m_pContent);
            }
            setRno(this, R0_DIE, 0, 0, 0);
            getMessage()->deleteMessNo(0x30F0);
        }
        break;
    }
    moveParent();
}

void cOmItem::pickUp(cOmItem *pItem) {
    pItem->m_IsPickUp = 1;
}

int cOmItem::isInReach() {
    cVec pos = *getPos();
    cVec plPos = *Getplayer()->getPos();
    cVec diff;
    plPos.y += 0.5f;
    diff = pos - plPos;
    f32 range = 4.0f;
    if (bitTest(m_ItemFlag.m_Flag, ITEM_RANGE_LONG) == true) {
        range = 16.0f;
    }
    switch (m_Id) {
    case OBJ_ID_OMEC:
        range = 1.0f;
        break;
    case OBJ_ID_OMED:
        range = 1.0f;
        break;
    }
    if (diff.magnitudeSq() < range) {
        if (!bitTest(m_ItemFlag.m_Flag, ITEM_SCR_CHECK)) {
            return 1;
        }
        if (!ChkLine(pos, plPos, 0, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::FLAG_FLY | AK_HIT_INFO::FLAG_NO_PLAYER, 0, 0, 0, 0, 0, 0, true)) {
            return 1;
        }
    }
    return 0;
}

void cOmItem::R0_die() {
    dieCommon();
}

void cOmItem::setParent(cObj *pParent, int partsNo, const cVec &pos, const cVec &rot) {
    m_pParent = pParent;
    m_ParentPartsNo = partsNo;
    m_ParentPos = pos;
    m_ParentRot = rot;
    m_Rno2 = STEP_BLOCK;
    moveParent();
    calcParts();
}

void cOmItem::setTaken() {
    m_Rno2 = STEP_CARRIED;
}

void cOmItem::setDrop() {
    m_pParent = 0;
    m_Rno2 = STEP_BLOCK;
}

int cOmItem::isLying() {
    if (m_Rno0 != R0_WAIT) {
        return 0;
    }
    switch (m_Rno2) {
    default:
        return 0;
    case STEP_BLOCK:
    case STEP_LIE:
    case STEP_CARRIED:
    case STEP_CARRIED + 1:
        return 1;
    }
}

void cOmItem::clearParent() {
    m_pParent = 0;
}

void cOmItem::moveParent() {
    if (m_pParent) {
        cParts *pParts = m_pParent->getParts(m_ParentPartsNo);
        *m_pPos = m_ParentPos;
        *m_pPos *= pParts->m_Mtx;
    }
}

void cOmItem::addGold(int gold) {
    if (gold > 0) {
        if (CoreSave.getClearNum()) {
            gold *= 2;
        }
        CoreSave.addGold(gold, false);
        getCockpit()->m_GetPoint.setData(*m_pPos, gold, m_OtNo);
    }
}

bool cOmItem::isTaken() {
    return m_IsTaken != 0;
}

int cOmItem::isKeyItem() {
    switch (m_Id) {
    case OBJ_ID_OMBC:
    case OBJ_ID_ITEM_KEY:
    case OBJ_ID_ITEM_KEY_CARD:
        return 1;
    }
    return 0;
}

void cOmItem::setPickedUp() {
    m_Rno0 = R0_WAIT;
    m_Rno1 = 0;
    m_Rno2 = STEP_TAKE;
    m_IsTaken = 1;
    m_pParent = 0;
    if (!bitTest(m_OmStat, OM_STAT_FIX_POS)) {
        CoreSave.deleteSaveItem(m_ItemNo);
    } else {
        g_RoomSave.setOmBreak(m_SaveName);
    }
}

void cOmItem::setBlockObj(const char *name) {
    u64 packed = 0;
    for (int i = 0; i < 8; i++, name++) {
        if (*name == 0) {
            break;
        }
        packed |= (s64)*name << (i * 8);
    }
    m_BlockObj = packed;
}

void cOmItem::setGetRangeLong(bool on) {
    if (on == true) {
        m_ItemFlag.m_Flag |= 1 << ITEM_RANGE_LONG;
    } else {
        m_ItemFlag.m_Flag &= ~(1 << ITEM_RANGE_LONG);
    }
}

void cOmItem::setScrCheck(bool on) {
    if (on == true) {
        m_ItemFlag.m_Flag |= 1 << ITEM_SCR_CHECK;
    } else {
        m_ItemFlag.m_Flag &= ~(1 << ITEM_SCR_CHECK);
    }
}

void cOmItem::setFixPos(const cVec &pos) {
    setPos(pos);
    m_ItemFlag.m_Flag |= 1 << ITEM_FIX_POS;
}

void cOmItem::setPos(const cVec &pos) {
    *m_pPos = pos;
    updateSave();
    m_PosOld = pos;
    bitOn(m_OmFlag, OM_FLAG_MOVED);
}

int cOmItem::isNear() {
    cPlBase *pPl = Getplayer();
    f32 distance = capVu0MagnitudeSqXZ(*pPl->m_pPos, *m_pPos);
    if (distance < 0.5f) {
        return 1;
    }
    if (distance > 2.0f) {
        return 0;
    }
    f32 ang = Turn_dest(*pPl->m_pPos, pPl->m_Rot.y, *m_pPos, PI);
    ang = absF(ang);
    if (ang < PI / 6.0f) {
        return 1;
    }
    return 0;
}
