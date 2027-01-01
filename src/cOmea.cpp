#include <new>
#include "cOmea.h"
#include "cActionButton.h"
#include "cCockScroll.h"
#include "cCockpit.h"
#include "cCoreSave.h"
#include "cEmManage.h"
#include "cMessage.h"
#include "cOme9.h"
#include "cParts.h"
#include "cPlBase.h"
#include "cSkillListManager.h"
#include "cSnd.h"
#include "dbObj.h"
#include "pad.h"
#include "rnd.h"

static void (cOmea::*R0_func[])() = {
    &cOmea::R0_wait,
    &cOmea::R0_open,
    &cOmea::R0_damage,
    &cOmea::R0_close,
    &cOmea::R0_die
};

cOmea::cOmea() {
    m_Item = OBJ_ID_OME9;
    m_BoxFlag = 0;
}

cOmea::~cOmea() {
}

int cOmea::Initialize() {
    cOmBase::Initialize();
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    return 1;
}

void cOmea::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOmea::R0_wait() {
}

void cOmea::R0_die() {
    dieCommon();
}

void cOmea::ChkTreasureBox() {
    if (!bitTest(m_BoxFlag, BOX_OPEN)) {
        cVec vec = *Getplayer()->getPos() - *getPos();
        if (vec.magnitudeSq() < 1.0f && CoreSave.getCasinoTicketNum()) {
            g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_OPEN, ACT_BTN_TYPE_0, (void *)actOpen, this, ACT_FUNC_CALL);
        }
    }
}

void cOmea::actOpen(cOmea *pObj) {
    KeyStop();
    CoreSave.addCasinoTicket(-1);
    Cockpit->m_Item.setTicketNum(CoreSave.getCasinoTicketNum());
    pObj->m_Rno0 = R0_OPEN;
    pObj->m_Rno1 = 0;
    bitOn(pObj->m_BoxFlag, BOX_OPEN);
}

void cOmea::R0_open() {
    switch (m_Rno1) {
    case OPEN_LID:
        if (getParts(PARTS_LID)) {
            getParts(PARTS_LID)->m_Rot.x += RAD(-10.0f);
            if (getParts(PARTS_LID)->m_Rot.x < -PI / 2.0f) {
                getParts(PARTS_LID)->m_Rot.x = -PI / 2.0f;
                m_Rno1++;
            }
        }
        break;
    case OPEN_ITEM: {
        Snd.SeCall(SE_BLK_CORE, SE_NO_ITEM, *this, 0, 0, 0, 0);
        eObjId item[] = {
            (eObjId)(OBJ_ID_ITEM_SKILL + PL_SKILL_FLYING_TRIPLE),
            (eObjId)(ITEM_REEL + COMMAND_GOD_CHARGE),
            (eObjId)(ITEM_REEL + COMMAND_ENLIGHTENMENT),
            (eObjId)(ITEM_REEL + COMMAND_SPIRIT_OF_GOD),
            OBJ_ID_ITEM_GOLD_2000,
            OBJ_ID_OME9,
            OBJ_ID_OMCB,
            (eObjId)(OBJ_ID_ITEM_SKILL + PL_SKILL_PUNCH_RUSH),
            OBJ_ID_ITEM_GOLD_3D2
        };
        u32 r = irand() % 10;
        if (r < 5) {
            PL_SKILL skill7 = (PL_SKILL)(item[7] - OBJ_ID_ITEM_SKILL);
            PL_SKILL skill0 = (PL_SKILL)(item[0] - OBJ_ID_ITEM_SKILL);
            eCommandNo reel1 = (eCommandNo)(item[1] - ITEM_REEL);
            eCommandNo reel2 = (eCommandNo)(item[2] - ITEM_REEL);
            eCommandNo reel3 = (eCommandNo)(item[3] - ITEM_REEL);
            if (CoreSave.getClearNum() == 0 && CoreSave.getSkill(skill7) < 0) {
                m_Item = item[7];
            } else if (CoreSave.getClearNum() == 0 && CoreSave.ckClearStage(3) && CoreSave.getSkill(skill0) < 0) {
                m_Item = item[0];
            } else if ((CoreSave.getClearNum() != 0 && !(Sys.m_Flag588 & cSys::MASK588_JUKE_BOX_1)) ||
                       (CoreSave.ckClearStage(3) && CoreSave.getClearNum() == 0 && !(Sys.m_Flag588 & cSys::MASK588_JUKE_BOX_1))) {
                m_Item = item[6];
            } else if (CoreSave.getClearNum() == 0 && CoreSave.ckClearStage(3) && !CoreSave.ckGodReel(reel1)) {
                m_Item = item[1];
            } else if (CoreSave.getClearNum() == 0 && CoreSave.ckClearStage(3) && !CoreSave.ckGodReel(reel2)) {
                m_Item = item[2];
            } else if (CoreSave.getClearNum() == 0 && CoreSave.ckClearStage(3) && !CoreSave.ckGodReel(reel3)) {
                m_Item = item[3];
            } else {
                m_Item = item[8];
            }
        } else if (r >= 5 && r <= 6) {
            m_Item = item[8];
        } else if (r >= 7 && r <= 8) {
            m_Item = item[4];
        } else {
            m_Item = item[5];
        }
        if (m_Item < ITEM_REEL) {
            cGameObj *pObj = g_EmManage.CreateItem(*m_pPos, (eObjId)m_Item, 0);
            if (m_Item == OBJ_ID_OME9) {
                pObj->m_pPos->y += 0.3f;
                pObj->m_Rot.y = m_Rot.y;
                pObj->m_Scale.set(2.0f, 2.0f, 2.0f);
                ((cOme9 *)pObj)->setSwell();
                m_Timer = 90;
            } else {
                m_Timer = 60;
            }
            m_Rno1 = OPEN_END;
        } else if (m_Item < ITEM_REEL_END) {
            if (CoreSave.ckGodReel((eCommandNo)(m_Item - ITEM_REEL))) {
                g_EmManage.CreateItem(*m_pPos, OBJ_ID_ITEM_GOLD_1000_3D7, 0);
                m_Timer = 60;
                m_Rno1 = OPEN_END;
            } else {
                m_Rno1++;
            }
        } else if (m_Item < ITEM_SKILL_END) {
            if (CoreSave.getSkill((PL_SKILL)(m_Item - OBJ_ID_ITEM_SKILL)) >= 0) {
                g_EmManage.CreateItem(*m_pPos, OBJ_ID_ITEM_GOLD_1000_3D7, 0);
                m_Timer = 60;
                m_Rno1 = OPEN_END;
            } else {
                m_Rno1++;
            }
        }
        break;
    }
    case OPEN_SCROLL:
        m_pScroll = 0;
        if (m_Item < ITEM_REEL_END) {
            m_pScroll = (cOmBase *)CreateObj(OBJ_ID_OMC7, OBJ_ID_NONE);
        } else {
            m_pScroll = (cOmBase *)CreateObj(OBJ_ID_OMC6, OBJ_ID_NONE);
        }
        if (m_pScroll) {
            m_pScroll->Initialize();
            bitOff(m_pScroll->m_OmFlag, OM_FLAG_NO_SUSPEND);
            m_pScroll->setPos(*getPos());
            if (m_Item < ITEM_REEL_END) {
                m_pScroll->m_Rot.x = PI / 4.0f;
                m_pScroll->m_Rot.y = -PI / 4.0f;
            } else {
                m_pScroll->m_Rot.x = RAD(80.0f);
            }
        }
        m_Timer = 30;
        m_Rno1++;
        break;
    case OPEN_GET:
        if (stepTimer()) {
            if (m_Item < ITEM_REEL_END) {
                eCommandNo reel = (eCommandNo)(m_Item - ITEM_REEL);
                CoreSave.setGodReel(reel);
                getCockpit()->m_Scroll.OnScroll(reel, 0);
            } else {
                PL_SKILL skill = (PL_SKILL)(m_Item - OBJ_ID_ITEM_SKILL);
                g_SkillList.AddSkill(skill, 1);
                getCockpit()->m_Scroll.OnScroll(skill, 1);
            }
            m_Timer = 120;
            m_Rno1++;
        }
        if (m_pScroll) {
            m_pScroll->m_pPos->y += 0.18f;
        }
    case OPEN_WAIT:
        if (stepTimer()) {
            if (m_pScroll) {
                ReleaseObj(m_pScroll);
                getMessage()->deleteMessNo(0x30F0);
            }
            m_Rno1 = OPEN_END;
        }
        break;
    case OPEN_END:
        if (stepTimer()) {
            m_Rno0 = R0_CLOSE;
            m_Rno1 = 0;
        }
        break;
    }
}

void cOmea::R0_damage() {
}

void cOmea::R0_close() {
    switch (m_Rno1) {
    case CLOSE_LID:
        if (getParts(PARTS_LID)) {
            getParts(PARTS_LID)->m_Rot.x += RAD(10.0f);
            if (getParts(PARTS_LID)->m_Rot.x > 0.0f) {
                getParts(PARTS_LID)->m_Rot.x = 0.0f;
                m_Rno1++;
            }
        }
        break;
    case CLOSE_END:
        bitOff(Sys.m_StopFlag, cSys::STOP_KEY);
        m_Rno0 = R0_WAIT;
        m_Rno1 = 0;
        bitOff(m_BoxFlag, BOX_OPEN);
        break;
    }
}
