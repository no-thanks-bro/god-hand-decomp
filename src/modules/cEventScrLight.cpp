#include <new>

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
    m_Origin.m_ScrColor[0] = World_light_work.m_ScrColor[0];
    m_Origin.m_ScrColor[1] = World_light_work.m_ScrColor[1];
    m_Origin.m_ScrColor[2] = World_light_work.m_ScrColor[2];
    m_Origin.m_ScrColor[3] = World_light_work.m_ScrColor[3];
    m_Origin.m_AddColor[0] = World_light_work.m_AddColor[0];
    m_Origin.m_AddColor[1] = World_light_work.m_AddColor[1];
    m_Origin.m_AddColor[2] = World_light_work.m_AddColor[2];
    m_Origin.m_AddColor[3] = World_light_work.m_AddColor[3];
    m_Origin.m_BgColor[0] = World_light_work.m_BgColor[0];
    m_Origin.m_BgColor[1] = World_light_work.m_BgColor[1];
    m_Origin.m_BgColor[2] = World_light_work.m_BgColor[2];
    m_Origin.m_BgColor[3] = World_light_work.m_BgColor[3];
    m_Origin.m_Color1[0] = World_light_work.m_Color1[0];
    m_Origin.m_Color1[1] = World_light_work.m_Color1[1];
    m_Origin.m_Color1[2] = World_light_work.m_Color1[2];
    m_Origin.m_Color1[3] = World_light_work.m_Color1[3];
    m_Origin.m_Color4[0] = World_light_work.m_Color4[0];
    m_Origin.m_Color4[1] = World_light_work.m_Color4[1];
    m_Origin.m_Color4[2] = World_light_work.m_Color4[2];
    m_Origin.m_Color4[3] = World_light_work.m_Color4[3];
    m_Origin.m_Color2[0] = World_light_work.m_Color2[0];
    m_Origin.m_Color2[1] = World_light_work.m_Color2[1];
    m_Origin.m_Color2[2] = World_light_work.m_Color2[2];
    m_Origin.m_Color2[3] = World_light_work.m_Color2[3];
    m_Origin.m_Color3[0] = World_light_work.m_Color3[0];
    m_Origin.m_Color3[1] = World_light_work.m_Color3[1];
    m_Origin.m_Color3[2] = World_light_work.m_Color3[2];
    m_Origin.m_Color3[3] = World_light_work.m_Color3[3];
    m_Origin.m_Range1[0] = World_light_work.m_Range1[0];
    m_Origin.m_Range1[1] = World_light_work.m_Range1[1];
    m_Origin.m_Range4[0] = World_light_work.m_Range4[0];
    m_Origin.m_Range4[1] = World_light_work.m_Range4[1];
    m_Origin.m_Range2[0] = World_light_work.m_Range2[0];
    m_Origin.m_Range2[1] = World_light_work.m_Range2[1];
    m_Origin.m_Range3[0] = World_light_work.m_Range3[0];
    m_Origin.m_Range3[1] = World_light_work.m_Range3[1];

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
    CoreSave.m_pSave->m_Flag &= ~0x80000000;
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
        CoreSave.m_pSave->m_Flag |= 0x80000000;
    }
}

void cEventScrLight::movePlayDirect(const cEventSeqScrLight *pSeq) const {
    World_light_work.m_ScrColor[0] = pSeq->m_ScrColor[0];
    World_light_work.m_ScrColor[1] = pSeq->m_ScrColor[1];
    World_light_work.m_ScrColor[2] = pSeq->m_ScrColor[2];
    World_light_work.m_ScrColor[3] = 1.0f;
    World_light_work.m_AddColor[0] = pSeq->m_AddColor[0];
    World_light_work.m_AddColor[1] = pSeq->m_AddColor[1];
    World_light_work.m_AddColor[2] = pSeq->m_AddColor[2];
    World_light_work.m_AddColor[3] = 1.0f;
    World_light_work.m_BgColor[0] = pSeq->m_BgColor[0];
    World_light_work.m_BgColor[1] = pSeq->m_BgColor[1];
    World_light_work.m_BgColor[2] = pSeq->m_BgColor[2];
    World_light_work.m_BgColor[3] = pSeq->m_BgColor[3];
    World_light_work.m_Color1[0] = pSeq->m_Color1[0];
    World_light_work.m_Color1[1] = pSeq->m_Color1[1];
    World_light_work.m_Color1[2] = pSeq->m_Color1[2];
    World_light_work.m_Color1[3] = pSeq->m_Color1[3];
    World_light_work.m_Color4[0] = pSeq->m_Color4[0];
    World_light_work.m_Color4[1] = pSeq->m_Color4[1];
    World_light_work.m_Color4[2] = pSeq->m_Color4[2];
    World_light_work.m_Color4[3] = pSeq->m_Color4[3];
    World_light_work.m_Color2[0] = pSeq->m_Color2[0];
    World_light_work.m_Color2[1] = pSeq->m_Color2[1];
    World_light_work.m_Color2[2] = pSeq->m_Color2[2];
    World_light_work.m_Color2[3] = pSeq->m_Color2[3];
    World_light_work.m_Color3[0] = pSeq->m_Color3[0];
    World_light_work.m_Color3[1] = pSeq->m_Color3[1];
    World_light_work.m_Color3[2] = pSeq->m_Color3[2];
    World_light_work.m_Color3[3] = pSeq->m_Color3[3];
    World_light_work.m_Range1[0] = pSeq->m_Range1[0];
    World_light_work.m_Range1[1] = pSeq->m_Range1[1];
    World_light_work.m_Range4[0] = pSeq->m_Range4[0];
    World_light_work.m_Range4[1] = pSeq->m_Range4[1];
    World_light_work.m_Range2[0] = pSeq->m_Range2[0];
    World_light_work.m_Range2[1] = pSeq->m_Range2[1];
    World_light_work.m_Range3[0] = pSeq->m_Range3[0];
    World_light_work.m_Range3[1] = pSeq->m_Range3[1];
}

void cEventScrLight::movePlayInter(const cEventSeqScrLight *pSeq, const cEventSeqScrLight *pNext) const {
    f32 rate = getInterRate(pSeq, pNext);

    cWorldLight *pWork = &World_light_work;

    pWork->m_ScrColor[0] = EventInterpolateFloat(pSeq->m_ScrColor[0], pNext->m_ScrColor[0], rate);
    pWork->m_ScrColor[1] = EventInterpolateFloat(pSeq->m_ScrColor[1], pNext->m_ScrColor[1], rate);
    pWork->m_ScrColor[2] = EventInterpolateFloat(pSeq->m_ScrColor[2], pNext->m_ScrColor[2], rate);
    pWork->m_ScrColor[3] = 1.0f;
    pWork->m_AddColor[0] = EventInterpolateFloat(pSeq->m_AddColor[0], pNext->m_AddColor[0], rate);
    pWork->m_AddColor[1] = EventInterpolateFloat(pSeq->m_AddColor[1], pNext->m_AddColor[1], rate);
    pWork->m_AddColor[2] = EventInterpolateFloat(pSeq->m_AddColor[2], pNext->m_AddColor[2], rate);
    pWork->m_AddColor[3] = 1.0f;
    pWork->m_BgColor[0] = (int)EventInterpolateFloat(pSeq->m_BgColor[0], pNext->m_BgColor[0], rate);
    pWork->m_BgColor[1] = (int)EventInterpolateFloat(pSeq->m_BgColor[1], pNext->m_BgColor[1], rate);
    pWork->m_BgColor[2] = (int)EventInterpolateFloat(pSeq->m_BgColor[2], pNext->m_BgColor[2], rate);
    pWork->m_BgColor[3] = (int)EventInterpolateFloat(pSeq->m_BgColor[3], pNext->m_BgColor[3], rate);
    pWork->m_Color1[0] = (int)EventInterpolateFloat(pSeq->m_Color1[0], pNext->m_Color1[0], rate);
    pWork->m_Color1[1] = (int)EventInterpolateFloat(pSeq->m_Color1[1], pNext->m_Color1[1], rate);
    pWork->m_Color1[2] = (int)EventInterpolateFloat(pSeq->m_Color1[2], pNext->m_Color1[2], rate);
    pWork->m_Color1[3] = (int)EventInterpolateFloat(pSeq->m_Color1[3], pNext->m_Color1[3], rate);
    pWork->m_Color4[0] = (int)EventInterpolateFloat(pSeq->m_Color4[0], pNext->m_Color4[0], rate);
    pWork->m_Color4[1] = (int)EventInterpolateFloat(pSeq->m_Color4[1], pNext->m_Color4[1], rate);
    pWork->m_Color4[2] = (int)EventInterpolateFloat(pSeq->m_Color4[2], pNext->m_Color4[2], rate);
    pWork->m_Color4[3] = (int)EventInterpolateFloat(pSeq->m_Color4[3], pNext->m_Color4[3], rate);
    pWork->m_Color2[0] = (int)EventInterpolateFloat(pSeq->m_Color2[0], pNext->m_Color2[0], rate);
    pWork->m_Color2[1] = (int)EventInterpolateFloat(pSeq->m_Color2[1], pNext->m_Color2[1], rate);
    pWork->m_Color2[2] = (int)EventInterpolateFloat(pSeq->m_Color2[2], pNext->m_Color2[2], rate);
    pWork->m_Color2[3] = (int)EventInterpolateFloat(pSeq->m_Color2[3], pNext->m_Color2[3], rate);
    pWork->m_Color3[0] = (int)EventInterpolateFloat(pSeq->m_Color3[0], pNext->m_Color3[0], rate);
    pWork->m_Color3[1] = (int)EventInterpolateFloat(pSeq->m_Color3[1], pNext->m_Color3[1], rate);
    pWork->m_Color3[2] = (int)EventInterpolateFloat(pSeq->m_Color3[2], pNext->m_Color3[2], rate);
    pWork->m_Color3[3] = (int)EventInterpolateFloat(pSeq->m_Color3[3], pNext->m_Color3[3], rate);
    pWork->m_Range1[0] = EventInterpolateFloat(pSeq->m_Range1[0], pNext->m_Range1[0], rate);
    pWork->m_Range1[1] = EventInterpolateFloat(pSeq->m_Range1[1], pNext->m_Range1[1], rate);
    pWork->m_Range4[0] = EventInterpolateFloat(pSeq->m_Range4[0], pNext->m_Range4[0], rate);
    pWork->m_Range4[1] = EventInterpolateFloat(pSeq->m_Range4[1], pNext->m_Range4[1], rate);
    pWork->m_Range2[0] = EventInterpolateFloat(pSeq->m_Range2[0], pNext->m_Range2[0], rate);
    pWork->m_Range2[1] = EventInterpolateFloat(pSeq->m_Range2[1], pNext->m_Range2[1], rate);
    pWork->m_Range3[0] = EventInterpolateFloat(pSeq->m_Range3[0], pNext->m_Range3[0], rate);
    pWork->m_Range3[1] = EventInterpolateFloat(pSeq->m_Range3[1], pNext->m_Range3[1], rate);
}

void cEventScrLight::quitPlay() {
    CoreSave.m_pSave->m_Flag &= ~0x80000000;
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
    const ROOM_LIGHT_DATA *pLight = &World_light_work.m_RoomLight[no];

    pSeq->m_ScrColor[0] = pLight->m_ScrColor[0];
    pSeq->m_ScrColor[1] = pLight->m_ScrColor[1];
    pSeq->m_ScrColor[2] = pLight->m_ScrColor[2];
    pSeq->m_ScrColor[3] = pLight->m_ScrColor[3];
    pSeq->m_AddColor[0] = pLight->m_AddColor[0];
    pSeq->m_AddColor[1] = pLight->m_AddColor[1];
    pSeq->m_AddColor[2] = pLight->m_AddColor[2];
    pSeq->m_AddColor[3] = pLight->m_AddColor[3];
    pSeq->m_BgColor[0] = pLight->m_BgColor[0];
    pSeq->m_BgColor[1] = pLight->m_BgColor[1];
    pSeq->m_BgColor[2] = pLight->m_BgColor[2];
    pSeq->m_BgColor[3] = pLight->m_BgColor[3];
    pSeq->m_Color1[0] = pLight->m_Color1[0];
    pSeq->m_Color1[1] = pLight->m_Color1[1];
    pSeq->m_Color1[2] = pLight->m_Color1[2];
    pSeq->m_Color1[3] = pLight->m_Color1[3];
    pSeq->m_Color4[0] = pLight->m_Color4[0];
    pSeq->m_Color4[1] = pLight->m_Color4[1];
    pSeq->m_Color4[2] = pLight->m_Color4[2];
    pSeq->m_Color4[3] = pLight->m_Color4[3];
    pSeq->m_Color2[0] = pLight->m_Color2[0];
    pSeq->m_Color2[1] = pLight->m_Color2[1];
    pSeq->m_Color2[2] = pLight->m_Color2[2];
    pSeq->m_Color2[3] = pLight->m_Color2[3];
    pSeq->m_Color3[0] = pLight->m_Color3[0];
    pSeq->m_Color3[1] = pLight->m_Color3[1];
    pSeq->m_Color3[2] = pLight->m_Color3[2];
    pSeq->m_Color3[3] = pLight->m_Color3[3];
    pSeq->m_Range1[0] = pLight->m_Range1[0];
    pSeq->m_Range1[1] = pLight->m_Range1[1];
    pSeq->m_Range4[0] = pLight->m_Range4[0];
    pSeq->m_Range4[1] = pLight->m_Range4[1];
    pSeq->m_Range2[0] = pLight->m_Range2[0];
    pSeq->m_Range2[1] = pLight->m_Range2[1];
    pSeq->m_Range3[0] = pLight->m_Range3[0];
    pSeq->m_Range3[1] = pLight->m_Range3[1];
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
