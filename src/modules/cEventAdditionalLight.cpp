#include <new>

#include "cEventAdditionalLight.h"
#include "bit.h"
#include "cEventCamera.h"
#include "cEventEnv.h"
#include "worldLight.h"

static LIGHT_DATA_TBL s_Light;
cEventAdditionalLight EventAdditionalLight;
static u16 s_LightType[cWorldLight::LIGHT_NUM]; /* the types of the lights that are off */

static void deleteCutLight(int cut) {
    cWorldLight *pWork = &World_light_work;
    for (int i = 0; i < cWorldLight::LIGHT_NUM; i++) {
        LIGHT_DATA_TBL *pLight = &pWork->m_LightTbl[i];
        if (pLight->m_Flag & LIGHT_DATA_TBL::FLAG_EVENT) {
            World_light_work.Del_LightData(pLight->m_DelCode, (u32)pLight->m_pObj);
        }
    }
}

static void ctrlLight(cObj *pObj, u32 delCode, int action) {
    cWorldLight *pWork = &World_light_work;
    if (delCode == 0) {
        return;
    }
    for (int i = 0; i < pWork->m_LightNum; i++) {
        LIGHT_DATA_TBL *pLight = &pWork->m_LightTbl[i];
        if (pLight->m_pObj == pObj && pLight->m_DelCode == delCode) {
            if (action == cEventSeqAdditionalLight::ACTION_OFF) {
                s_LightType[i] = pLight->m_Type;
                pLight->m_Type = LIGHT_DATA_TBL::TYPE_OFF;
            }
            if (action == cEventSeqAdditionalLight::ACTION_ON) {
                pLight->m_Type = s_LightType[i];
            }
            if (action == cEventSeqAdditionalLight::ACTION_DEL) {
                World_light_work.Del_LightData(delCode, (u32)pObj);
            }
        }
    }
}

static void moveLight(const cEventSeqAdditionalLight *pSeq, const cEventSeqAdditionalLight *pNext) {
    if (pNext == 0) {
        return;
    }
    f32 rate = EventAdditionalLight.getInterRate(pSeq, pNext);
    LIGHT_DATA_TBL *pLight = World_light_work.Get_LightData2(pSeq->m_DelCode, 0);
    if (pLight == 0) {
        return;
    }
    pLight->m_Pos.x = EventInterpolateFloat(pSeq->m_Pos[0], pNext->m_Pos[0], rate);
    pLight->m_Pos.y = EventInterpolateFloat(pSeq->m_Pos[1], pNext->m_Pos[1], rate);
    pLight->m_Pos.z = EventInterpolateFloat(pSeq->m_Pos[2], pNext->m_Pos[2], rate);
    pLight->m_Dir.x = EventInterpolateFloat(pSeq->m_Dir[0], pNext->m_Dir[0], rate);
    pLight->m_Dir.y = EventInterpolateFloat(pSeq->m_Dir[1], pNext->m_Dir[1], rate);
    pLight->m_Dir.z = EventInterpolateFloat(pSeq->m_Dir[2], pNext->m_Dir[2], rate);
    pLight->m_Color.x = EventInterpolateFloat(pSeq->m_Color[0], pNext->m_Color[0], rate);
    pLight->m_Color.y = EventInterpolateFloat(pSeq->m_Color[1], pNext->m_Color[1], rate);
    pLight->m_Color.z = EventInterpolateFloat(pSeq->m_Color[2], pNext->m_Color[2], rate);
}

static bool isInter(const cEventSeqAdditionalLight *pSeq) {
    return (pSeq->m_Flag & cEventSeqAdditionalLight::FLAG_INTER) != 0;
}

/* the next row with the same light */
static const cEventSeqAdditionalLight *getNextSeq(int no, int num, const cEventSeqAdditionalLight *pSeq) {
    bool isFound = false;
    const cEventSeqAdditionalLight *pNext = pSeq + 1;

    for (int i = no + 1; i < num; i++, pNext++) {
        if (pSeq->m_DelCode == pNext->m_DelCode) {
            isFound = true;
            break;
        }
    }
    return isFound ? pNext : 0;
}

void cEventAdditionalLight::initPlay() {
    mappingSeq("ADDLIGHT");
    World_light_work.clearLight();
}

void cEventAdditionalLight::movePlay() const {
    const cEventSeqAdditionalLight *pSeq = m_pSeq;
    u32 num = m_SeqNum;

    for (u32 i = 0; i < num; i++, pSeq++) {
        if (isMotionFrame(pSeq) && pSeq->m_Action != cEventSeqAdditionalLight::ACTION_SET &&
            pSeq->m_Action != cEventSeqAdditionalLight::ACTION_ON) {
            movePlaySeqDel(pSeq);
        }
    }
    if (EventEnv.m_CutFrame == 0.0f) {
        deleteCutLight(EventEnv.m_CutNo);
    }
    pSeq = m_pSeq;
    for (u32 i = 0; i < num; i++, pSeq++) {
        if (isMotionFrame(pSeq) && pSeq->m_Action != cEventSeqAdditionalLight::ACTION_DEL &&
            pSeq->m_Action != cEventSeqAdditionalLight::ACTION_OFF) {
            movePlaySeqSet(pSeq);
        }
    }
    movePlayInter();
}

void cEventAdditionalLight::movePlaySeqDel(const cEventSeqAdditionalLight *pSeq) const {
    switch (pSeq->m_Action) {
    case cEventSeqAdditionalLight::ACTION_SET:
        break;
    case cEventSeqAdditionalLight::ACTION_DEL:
    case cEventSeqAdditionalLight::ACTION_OFF:
        ctrlLight(0, pSeq->m_DelCode, pSeq->m_Action);
        break;
    }
}

void cEventAdditionalLight::movePlaySeqSet(const cEventSeqAdditionalLight *pSeq) const {
    switch (pSeq->m_Action) {
    case cEventSeqAdditionalLight::ACTION_SET:
        s_Light.m_pObj = 0;
        s_Light.m_Time = 0;
        s_Light.m_Type = pSeq->m_Type;
        s_Light.m_DelCode = pSeq->m_DelCode;
        s_Light.m_Pos.set(pSeq->m_Pos[0], pSeq->m_Pos[1], pSeq->m_Pos[2], 1.0f);
        s_Light.m_Dir.set(pSeq->m_Dir[0], pSeq->m_Dir[1], pSeq->m_Dir[2], 1.0f);
        s_Light.m_Color.set(pSeq->m_Color[0], pSeq->m_Color[1], pSeq->m_Color[2], 1.0f);
        s_Light.m_AttenSq = pSeq->m_AttenSq;
        s_Light.m_AnimDark = pSeq->m_AnimDark;
        s_Light.m_AnimAng = pSeq->m_AnimAng;
        s_Light.m_AnimType = pSeq->m_AnimType;
        s_Light.m_AnimDarkRand = pSeq->m_AnimDarkRand;
        s_Light.m_AnimAngRand = pSeq->m_AnimAngRand;
        s_Light.m_Area[LIGHT_DATA_TBL::AREA_ALL] = 1;
        s_Light.m_Area[LIGHT_DATA_TBL::AREA_NO] = 0;
        s_Light.m_Flag = 0;
        switch (pSeq->m_Target) {
        case cEventSeqAdditionalLight::TARGET_ALL:
        default:
            bitOn(s_Light.m_Flag, LIGHT_DATA_TBL::BIT_PL);
            bitOn(s_Light.m_Flag, LIGHT_DATA_TBL::BIT_EM);
            bitOn(s_Light.m_Flag, LIGHT_DATA_TBL::BIT_OM);
            bitOn(s_Light.m_Flag, LIGHT_DATA_TBL::BIT_EF);
            bitOn(s_Light.m_Flag, LIGHT_DATA_TBL::BIT_EL);
            break;
        case cEventSeqAdditionalLight::TARGET_PL:
            bitOn(s_Light.m_Flag, LIGHT_DATA_TBL::BIT_PL);
            bitOn(s_Light.m_Flag, LIGHT_DATA_TBL::BIT_EL);
            break;
        case cEventSeqAdditionalLight::TARGET_EM:
            bitOn(s_Light.m_Flag, LIGHT_DATA_TBL::BIT_EM);
            break;
        case cEventSeqAdditionalLight::TARGET_OM:
            bitOn(s_Light.m_Flag, LIGHT_DATA_TBL::BIT_OM);
            break;
        case cEventSeqAdditionalLight::TARGET_EF:
            bitOn(s_Light.m_Flag, LIGHT_DATA_TBL::BIT_EF);
            break;
        }
        if (pSeq->m_Flag & cEventSeqAdditionalLight::FLAG_HIGHLIGHT) {
            bitOn(s_Light.m_Flag, LIGHT_DATA_TBL::BIT_HIGHLIGHT);
        }
        if (pSeq->m_Flag & cEventSeqAdditionalLight::FLAG_SHADOW) {
            bitOn(s_Light.m_Flag, LIGHT_DATA_TBL::BIT_SHADOW);
        }
        if (pSeq->m_Flag & cEventSeqAdditionalLight::FLAG_CUT) {
            bitOn(s_Light.m_Flag, LIGHT_DATA_TBL::BIT_EVENT);
        }
        if (pSeq->m_Flag & cEventSeqAdditionalLight::FLAG_ANIM) {
            bitOn(s_Light.m_Flag, LIGHT_DATA_TBL::BIT_ANIM);
        }
        World_light_work.Del_LightData(s_Light.m_DelCode, (u32)s_Light.m_pObj);
        World_light_work.Set_LightData(&s_Light);
        break;
    case cEventSeqAdditionalLight::ACTION_ON:
        ctrlLight(0, pSeq->m_DelCode, cEventSeqAdditionalLight::ACTION_ON);
        break;
    }
}

void cEventAdditionalLight::quitPlay() {
}

/* the lights that are on their way from one row to the next */
void cEventAdditionalLight::movePlayInter() const {
    u32 lightNum = World_light_work.m_LightNum;
    int cut = EventCamera.m_CutNo;
    f32 frame = EventCamera.m_Frame;
    u32 seqNum = m_SeqNum;

    for (u32 i = 0; i < lightNum; i++) {
        int delCode = World_light_work.m_LightTbl[i].m_DelCode;
        const cEventSeqAdditionalLight *pSeq = m_pSeq;
        const cEventSeqAdditionalLight *pFound = 0;
        int no = 0;
        for (u32 j = 0; j < seqNum; j++, pSeq++) {
            if (delCode == pSeq->m_DelCode) {
                if (pSeq->m_CutNo < cut || (pSeq->m_CutNo == cut && pSeq->m_Frame <= frame)) {
                    no = j;
                    pFound = pSeq;
                }
            }
        }
        if (pFound && isInter(pFound)) {
            moveLight(pFound, getNextSeq(no, seqNum, pFound));
        }
    }
}
