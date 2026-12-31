#include "cEventScrLight.h"
#include "cCoreSave.h"
#include "cEventConfig.h"
#include "cEventEnv.h"
#include "cScrArray.h"
#include "string.h"
#include "worldLight.h"

void cEventScrLight::initPlay() {
    mappingSeq("SCRLIGHT");
    m_LightNo = World_light_work.m_CurrentNo;
    World_light_work.Gaibu_set_off();
    World_light_work.Light_curent_set(0);
    scrArray.setDarkWorld(0, 0);
    memset(&m_Origin, 0, sizeof(m_Origin));
    m_Origin.m_ScrColor[0] = World_light_work.m_ScrColor.x;
    m_Origin.m_ScrColor[1] = World_light_work.m_ScrColor.y;
    m_Origin.m_ScrColor[2] = World_light_work.m_ScrColor.z;
    m_Origin.m_ScrColor[3] = World_light_work.m_ScrColor.w;
    m_Origin.m_AddColor[0] = World_light_work.m_AddColor.x;
    m_Origin.m_AddColor[1] = World_light_work.m_AddColor.y;
    m_Origin.m_AddColor[2] = World_light_work.m_AddColor.z;
    m_Origin.m_AddColor[3] = World_light_work.m_AddColor.w;
    m_Origin.m_BgColor[0] = World_light_work.m_BgR;
    m_Origin.m_BgColor[1] = World_light_work.m_BgG;
    m_Origin.m_BgColor[2] = World_light_work.m_BgB;
    m_Origin.m_BgColor[3] = World_light_work.m_BgA;
    m_Origin.m_Color1[0] = World_light_work.m_R1;
    m_Origin.m_Color1[1] = World_light_work.m_G1;
    m_Origin.m_Color1[2] = World_light_work.m_B1;
    m_Origin.m_Color1[3] = World_light_work.m_A1;
    m_Origin.m_Color4[0] = World_light_work.m_R4;
    m_Origin.m_Color4[1] = World_light_work.m_G4;
    m_Origin.m_Color4[2] = World_light_work.m_B4;
    m_Origin.m_Color4[3] = World_light_work.m_A4;
    m_Origin.m_Color2[0] = World_light_work.m_R2;
    m_Origin.m_Color2[1] = World_light_work.m_G2;
    m_Origin.m_Color2[2] = World_light_work.m_B2;
    m_Origin.m_Color2[3] = World_light_work.m_A2;
    m_Origin.m_Color3[0] = World_light_work.m_R3;
    m_Origin.m_Color3[1] = World_light_work.m_G3;
    m_Origin.m_Color3[2] = World_light_work.m_B3;
    m_Origin.m_Color3[3] = World_light_work.m_A3;
    m_Origin.m_Range1[0] = World_light_work.m_Near1;
    m_Origin.m_Range1[1] = World_light_work.m_Far1;
    m_Origin.m_Range4[0] = World_light_work.m_Near4;
    m_Origin.m_Range4[1] = World_light_work.m_Far4;
    m_Origin.m_Range2[0] = World_light_work.m_Near2;
    m_Origin.m_Range2[1] = World_light_work.m_Far2;
    m_Origin.m_Range3[0] = World_light_work.m_Near3;
    m_Origin.m_Range3[1] = World_light_work.m_Far3;

    /* a row without a light of its own keeps the one of the room */
    cEventSeqScrLight *pSeq = m_pSeq;
    u32 num = m_SeqNum;
    for (u32 i = 0; i < num; i++, pSeq++) {
        if (pSeq->m_AddColor[0] == 0.0f && pSeq->m_AddColor[1] == 0.0f && pSeq->m_AddColor[2] == 0.0f && pSeq->m_AddColor[3] == 0.0f) {
            pSeq->m_AddColor[0] = m_Origin.m_AddColor[0];
            pSeq->m_AddColor[1] = m_Origin.m_AddColor[1];
            pSeq->m_AddColor[2] = m_Origin.m_AddColor[2];
            pSeq->m_AddColor[3] = m_Origin.m_AddColor[3];
        }
        if (pSeq->m_Range1[0] == 0.0f && pSeq->m_Range1[1] == 0.0f) {
            pSeq->m_Color1[0] = m_Origin.m_Color1[0];
            pSeq->m_Color1[1] = m_Origin.m_Color1[1];
            pSeq->m_Color1[2] = m_Origin.m_Color1[2];
            pSeq->m_Color1[3] = m_Origin.m_Color1[3];
            pSeq->m_Range1[0] = m_Origin.m_Range1[0];
            pSeq->m_Range1[1] = m_Origin.m_Range1[1];
        }
        if (pSeq->m_Range4[0] == 0.0f && pSeq->m_Range4[1] == 0.0f) {
            pSeq->m_Color4[0] = m_Origin.m_Color4[0];
            pSeq->m_Color4[1] = m_Origin.m_Color4[1];
            pSeq->m_Color4[2] = m_Origin.m_Color4[2];
            pSeq->m_Color4[3] = m_Origin.m_Color4[3];
            pSeq->m_Range4[0] = m_Origin.m_Range4[0];
            pSeq->m_Range4[1] = m_Origin.m_Range4[1];
        }
        if (pSeq->m_Range2[0] == 0.0f && pSeq->m_Range2[1] == 0.0f) {
            pSeq->m_Color2[0] = m_Origin.m_Color2[0];
            pSeq->m_Color2[1] = m_Origin.m_Color2[1];
            pSeq->m_Color2[2] = m_Origin.m_Color2[2];
            pSeq->m_Color2[3] = m_Origin.m_Color2[3];
            pSeq->m_Range2[0] = m_Origin.m_Range2[0];
            pSeq->m_Range2[1] = m_Origin.m_Range2[1];
        }
        if (pSeq->m_Range3[0] == 0.0f && pSeq->m_Range3[1] == 0.0f) {
            pSeq->m_Color3[0] = m_Origin.m_Color3[0];
            pSeq->m_Color3[1] = m_Origin.m_Color3[1];
            pSeq->m_Color3[2] = m_Origin.m_Color3[2];
            pSeq->m_Color3[3] = m_Origin.m_Color3[3];
            pSeq->m_Range3[0] = m_Origin.m_Range3[0];
            pSeq->m_Range3[1] = m_Origin.m_Range3[1];
        }
    }
    CoreSave.m_pSave->m_Flag &= ~CORE_SAVE::FLAG_DARK_ON;
}

void cEventScrLight::movePlay() {
    cEventSeqScrLight *pSeq = getPrevSeqPtr(CAMERA);
    cEventSeqScrLight *pNext = getNextSeqPtr(CAMERA);

    if (pSeq == 0) {
        pSeq = &m_Origin;
    }
    if (pSeq && (pSeq->m_Flag & cEventSeqScrLight::FLAG_COPY)) {
        copyFrom(pSeq);
    }
    if (pNext && (pNext->m_Flag & cEventSeqScrLight::FLAG_COPY)) {
        copyFrom(pNext);
    }
    if ((pSeq->m_Flag & cEventSeqScrLight::FLAG_INTER) && pNext && pSeq != pNext) {
        movePlayInter(pSeq, pNext);
    } else {
        movePlayDirect(pSeq);
    }
    if ((pSeq->m_Flag & cEventSeqScrLight::FLAG_COPY) && pSeq->m_CopyNo == 1) {
        CoreSave.m_pSave->m_Flag |= CORE_SAVE::FLAG_DARK_ON;
    }
}

void cEventScrLight::movePlayDirect(const cEventSeqScrLight *pSeq) const {
    World_light_work.m_ScrColor.x = pSeq->m_ScrColor[0];
    World_light_work.m_ScrColor.y = pSeq->m_ScrColor[1];
    World_light_work.m_ScrColor.z = pSeq->m_ScrColor[2];
    World_light_work.m_ScrColor.w = 1.0f;
    World_light_work.m_AddColor.x = pSeq->m_AddColor[0];
    World_light_work.m_AddColor.y = pSeq->m_AddColor[1];
    World_light_work.m_AddColor.z = pSeq->m_AddColor[2];
    World_light_work.m_AddColor.w = 1.0f;
    World_light_work.m_BgR = pSeq->m_BgColor[0];
    World_light_work.m_BgG = pSeq->m_BgColor[1];
    World_light_work.m_BgB = pSeq->m_BgColor[2];
    World_light_work.m_BgA = pSeq->m_BgColor[3];
    World_light_work.m_R1 = pSeq->m_Color1[0];
    World_light_work.m_G1 = pSeq->m_Color1[1];
    World_light_work.m_B1 = pSeq->m_Color1[2];
    World_light_work.m_A1 = pSeq->m_Color1[3];
    World_light_work.m_R4 = pSeq->m_Color4[0];
    World_light_work.m_G4 = pSeq->m_Color4[1];
    World_light_work.m_B4 = pSeq->m_Color4[2];
    World_light_work.m_A4 = pSeq->m_Color4[3];
    World_light_work.m_R2 = pSeq->m_Color2[0];
    World_light_work.m_G2 = pSeq->m_Color2[1];
    World_light_work.m_B2 = pSeq->m_Color2[2];
    World_light_work.m_A2 = pSeq->m_Color2[3];
    World_light_work.m_R3 = pSeq->m_Color3[0];
    World_light_work.m_G3 = pSeq->m_Color3[1];
    World_light_work.m_B3 = pSeq->m_Color3[2];
    World_light_work.m_A3 = pSeq->m_Color3[3];
    World_light_work.m_Near1 = pSeq->m_Range1[0];
    World_light_work.m_Far1 = pSeq->m_Range1[1];
    World_light_work.m_Near4 = pSeq->m_Range4[0];
    World_light_work.m_Far4 = pSeq->m_Range4[1];
    World_light_work.m_Near2 = pSeq->m_Range2[0];
    World_light_work.m_Far2 = pSeq->m_Range2[1];
    World_light_work.m_Near3 = pSeq->m_Range3[0];
    World_light_work.m_Far3 = pSeq->m_Range3[1];
}

void cEventScrLight::movePlayInter(const cEventSeqScrLight *pSeq, const cEventSeqScrLight *pNext) const {
    f32 rate = getInterRate(pSeq, pNext);

    cWorldLight *pWork = &World_light_work;

    pWork->m_ScrColor.x = EventInterpolateFloat(pSeq->m_ScrColor[0], pNext->m_ScrColor[0], rate);
    pWork->m_ScrColor.y = EventInterpolateFloat(pSeq->m_ScrColor[1], pNext->m_ScrColor[1], rate);
    pWork->m_ScrColor.z = EventInterpolateFloat(pSeq->m_ScrColor[2], pNext->m_ScrColor[2], rate);
    pWork->m_ScrColor.w = 1.0f;
    pWork->m_AddColor.x = EventInterpolateFloat(pSeq->m_AddColor[0], pNext->m_AddColor[0], rate);
    pWork->m_AddColor.y = EventInterpolateFloat(pSeq->m_AddColor[1], pNext->m_AddColor[1], rate);
    pWork->m_AddColor.z = EventInterpolateFloat(pSeq->m_AddColor[2], pNext->m_AddColor[2], rate);
    pWork->m_AddColor.w = 1.0f;
    pWork->m_BgR = (int)EventInterpolateFloat(pSeq->m_BgColor[0], pNext->m_BgColor[0], rate);
    pWork->m_BgG = (int)EventInterpolateFloat(pSeq->m_BgColor[1], pNext->m_BgColor[1], rate);
    pWork->m_BgB = (int)EventInterpolateFloat(pSeq->m_BgColor[2], pNext->m_BgColor[2], rate);
    pWork->m_BgA = (int)EventInterpolateFloat(pSeq->m_BgColor[3], pNext->m_BgColor[3], rate);
    pWork->m_R1 = (int)EventInterpolateFloat(pSeq->m_Color1[0], pNext->m_Color1[0], rate);
    pWork->m_G1 = (int)EventInterpolateFloat(pSeq->m_Color1[1], pNext->m_Color1[1], rate);
    pWork->m_B1 = (int)EventInterpolateFloat(pSeq->m_Color1[2], pNext->m_Color1[2], rate);
    pWork->m_A1 = (int)EventInterpolateFloat(pSeq->m_Color1[3], pNext->m_Color1[3], rate);
    pWork->m_R4 = (int)EventInterpolateFloat(pSeq->m_Color4[0], pNext->m_Color4[0], rate);
    pWork->m_G4 = (int)EventInterpolateFloat(pSeq->m_Color4[1], pNext->m_Color4[1], rate);
    pWork->m_B4 = (int)EventInterpolateFloat(pSeq->m_Color4[2], pNext->m_Color4[2], rate);
    pWork->m_A4 = (int)EventInterpolateFloat(pSeq->m_Color4[3], pNext->m_Color4[3], rate);
    pWork->m_R2 = (int)EventInterpolateFloat(pSeq->m_Color2[0], pNext->m_Color2[0], rate);
    pWork->m_G2 = (int)EventInterpolateFloat(pSeq->m_Color2[1], pNext->m_Color2[1], rate);
    pWork->m_B2 = (int)EventInterpolateFloat(pSeq->m_Color2[2], pNext->m_Color2[2], rate);
    pWork->m_A2 = (int)EventInterpolateFloat(pSeq->m_Color2[3], pNext->m_Color2[3], rate);
    pWork->m_R3 = (int)EventInterpolateFloat(pSeq->m_Color3[0], pNext->m_Color3[0], rate);
    pWork->m_G3 = (int)EventInterpolateFloat(pSeq->m_Color3[1], pNext->m_Color3[1], rate);
    pWork->m_B3 = (int)EventInterpolateFloat(pSeq->m_Color3[2], pNext->m_Color3[2], rate);
    pWork->m_A3 = (int)EventInterpolateFloat(pSeq->m_Color3[3], pNext->m_Color3[3], rate);
    pWork->m_Near1 = EventInterpolateFloat(pSeq->m_Range1[0], pNext->m_Range1[0], rate);
    pWork->m_Far1 = EventInterpolateFloat(pSeq->m_Range1[1], pNext->m_Range1[1], rate);
    pWork->m_Near4 = EventInterpolateFloat(pSeq->m_Range4[0], pNext->m_Range4[0], rate);
    pWork->m_Far4 = EventInterpolateFloat(pSeq->m_Range4[1], pNext->m_Range4[1], rate);
    pWork->m_Near2 = EventInterpolateFloat(pSeq->m_Range2[0], pNext->m_Range2[0], rate);
    pWork->m_Far2 = EventInterpolateFloat(pSeq->m_Range2[1], pNext->m_Range2[1], rate);
    pWork->m_Near3 = EventInterpolateFloat(pSeq->m_Range3[0], pNext->m_Range3[0], rate);
    pWork->m_Far3 = EventInterpolateFloat(pSeq->m_Range3[1], pNext->m_Range3[1], rate);
}

void cEventScrLight::quitPlay() {
    CoreSave.m_pSave->m_Flag &= ~CORE_SAVE::FLAG_DARK_ON;
    if (!EventConfig.flagCk(cEventConfig::KEEP_FILTER)) {
        World_light_work.clearLight();
        World_light_work.Light_curent_set(0);
        scrArray.setDarkWorld(0, 0);
    }
}

void cEventScrLight::copyFrom(cEventSeqScrLight *pSeq) {
    if (pSeq->m_CopyNo == cEventSeqScrLight::COPY_ORIGIN) {
        copyFromOrigin(pSeq);
    } else {
        copyFromRoomData(pSeq, pSeq->m_CopyNo);
    }
}

void cEventScrLight::copyFromRoomData(cEventSeqScrLight *pSeq, int no) {
    if (no >= cEventSeqScrLight::ROOM_LIGHT_NUM) {
        no = cEventSeqScrLight::ROOM_LIGHT_NUM - 1;
    }
    const ROOM_LIGHT_DATA *pLight = &World_light_work.m_RoomData.m_Light[no];

    pSeq->m_ScrColor[0] = pLight->m_ScrColor.x;
    pSeq->m_ScrColor[1] = pLight->m_ScrColor.y;
    pSeq->m_ScrColor[2] = pLight->m_ScrColor.z;
    pSeq->m_ScrColor[3] = pLight->m_ScrColor.w;
    pSeq->m_AddColor[0] = pLight->m_AddColor.x;
    pSeq->m_AddColor[1] = pLight->m_AddColor.y;
    pSeq->m_AddColor[2] = pLight->m_AddColor.z;
    pSeq->m_AddColor[3] = pLight->m_AddColor.w;
    pSeq->m_BgColor[0] = pLight->m_BgR;
    pSeq->m_BgColor[1] = pLight->m_BgG;
    pSeq->m_BgColor[2] = pLight->m_BgB;
    pSeq->m_BgColor[3] = pLight->m_BgA;
    pSeq->m_Color1[0] = pLight->m_R1;
    pSeq->m_Color1[1] = pLight->m_G1;
    pSeq->m_Color1[2] = pLight->m_B1;
    pSeq->m_Color1[3] = pLight->m_A1;
    pSeq->m_Color4[0] = pLight->m_R4;
    pSeq->m_Color4[1] = pLight->m_G4;
    pSeq->m_Color4[2] = pLight->m_B4;
    pSeq->m_Color4[3] = pLight->m_A4;
    pSeq->m_Color2[0] = pLight->m_R2;
    pSeq->m_Color2[1] = pLight->m_G2;
    pSeq->m_Color2[2] = pLight->m_B2;
    pSeq->m_Color2[3] = pLight->m_A2;
    pSeq->m_Color3[0] = pLight->m_R3;
    pSeq->m_Color3[1] = pLight->m_G3;
    pSeq->m_Color3[2] = pLight->m_B3;
    pSeq->m_Color3[3] = pLight->m_A3;
    pSeq->m_Range1[0] = pLight->m_Near1;
    pSeq->m_Range1[1] = pLight->m_Far1;
    pSeq->m_Range4[0] = pLight->m_Near4;
    pSeq->m_Range4[1] = pLight->m_Far4;
    pSeq->m_Range2[0] = pLight->m_Near2;
    pSeq->m_Range2[1] = pLight->m_Far2;
    pSeq->m_Range3[0] = pLight->m_Near3;
    pSeq->m_Range3[1] = pLight->m_Far3;
}

void cEventScrLight::copyFromOrigin(cEventSeqScrLight *pSeq) {
    pSeq->m_ScrColor[0] = m_Origin.m_ScrColor[0];
    pSeq->m_ScrColor[1] = m_Origin.m_ScrColor[1];
    pSeq->m_ScrColor[2] = m_Origin.m_ScrColor[2];
    pSeq->m_ScrColor[3] = m_Origin.m_ScrColor[3];
    pSeq->m_AddColor[0] = m_Origin.m_AddColor[0];
    pSeq->m_AddColor[1] = m_Origin.m_AddColor[1];
    pSeq->m_AddColor[2] = m_Origin.m_AddColor[2];
    pSeq->m_AddColor[3] = m_Origin.m_AddColor[3];
    pSeq->m_BgColor[0] = m_Origin.m_BgColor[0];
    pSeq->m_BgColor[1] = m_Origin.m_BgColor[1];
    pSeq->m_BgColor[2] = m_Origin.m_BgColor[2];
    pSeq->m_BgColor[3] = m_Origin.m_BgColor[3];
    pSeq->m_Color1[0] = m_Origin.m_Color1[0];
    pSeq->m_Color1[1] = m_Origin.m_Color1[1];
    pSeq->m_Color1[2] = m_Origin.m_Color1[2];
    pSeq->m_Color1[3] = m_Origin.m_Color1[3];
    pSeq->m_Color4[0] = m_Origin.m_Color4[0];
    pSeq->m_Color4[1] = m_Origin.m_Color4[1];
    pSeq->m_Color4[2] = m_Origin.m_Color4[2];
    pSeq->m_Color4[3] = m_Origin.m_Color4[3];
    pSeq->m_Color2[0] = m_Origin.m_Color2[0];
    pSeq->m_Color2[1] = m_Origin.m_Color2[1];
    pSeq->m_Color2[2] = m_Origin.m_Color2[2];
    pSeq->m_Color2[3] = m_Origin.m_Color2[3];
    pSeq->m_Color3[0] = m_Origin.m_Color3[0];
    pSeq->m_Color3[1] = m_Origin.m_Color3[1];
    pSeq->m_Color3[2] = m_Origin.m_Color3[2];
    pSeq->m_Color3[3] = m_Origin.m_Color3[3];
    pSeq->m_Range1[0] = m_Origin.m_Range1[0];
    pSeq->m_Range1[1] = m_Origin.m_Range1[1];
    pSeq->m_Range4[0] = m_Origin.m_Range4[0];
    pSeq->m_Range4[1] = m_Origin.m_Range4[1];
    pSeq->m_Range2[0] = m_Origin.m_Range2[0];
    pSeq->m_Range2[1] = m_Origin.m_Range2[1];
    pSeq->m_Range3[0] = m_Origin.m_Range3[0];
    pSeq->m_Range3[1] = m_Origin.m_Range3[1];
}

cEventScrLight EventScrLight;
