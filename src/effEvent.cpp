#include "effEvent.h"
#include "cEvent.h"
#include "cObj.h"
#include "cObjPtrArrayWrapper.h"
#include "espEmitter.h"
#include "espSys.h"
#include "espWork.h"
#include "fpu.h"
#include "Sys.h"

void EffEventDataRegist(void *pData) {
    if (pData) {
        EspSys.m_IsEventData = 1;
        EspSys.effDataRegist(eEffDataType_Event, pData);
    }
}

void EffEventDataRelease() {
    if (EspSys.m_IsEventData == 1) {
        EspSys.m_IsEventData = 0;
        EspSys.effDataRelease(eEffDataType_Event);
    }
}

int EffEventIsCutDataExist(u32 cut) {
    return EspSys.getEst(eEffDataType_Event, cut + 1) != 0;
}

void SetEventCutEffect(u32 cut) {
    KillEffectOfFlag(tagEFF_PARAM::FLAG_EVENT_CUT, eEspEraseMode_Both);
    if (EffEventIsCutDataExist(cut) == 1) {
        tagEFF_PARAM param;
        param.m_Flag |= tagEFF_PARAM::FLAG_EVENT | tagEFF_PARAM::FLAG_EVENT_CUT | tagEFF_PARAM::FLAG_EVENT_OBJ;
        SetEffect(eEffDataType_Event, (eEffId)(cut + 1), 0, &param, cut + 0x2500, EFF_OWNER_SAME);
    }
}

cObj *getEventObjPtr(u32 id) {
    u32 objId = id >> 16;
    if (objId == 0) {
        return 0;
    }
    if (objId == OBJ_ID_EL05) {
        u8 no = id;
        cObj *pObj = (cObj *)Event.getObjPtr(OBJ_ID_EL05, no);
        if (pObj == 0) {
            pObj = (cObj *)Event.getObjPtr(OBJ_ID_EL00, no);
        }
        return pObj;
    }
    if (objId == OBJ_ID_ITEM_GOLD_3D6) {
        u8 no = id;
        cObj *pObj = (cObj *)Event.getObjPtr(OBJ_ID_ITEM_GOLD_3D6, no);
        if (pObj == 0) {
            pObj = (cObj *)Event.getObjPtr(OBJ_ID_EL68, no);
        }
        return pObj;
    }
    return (cObj *)Event.getObjPtr((eObjId)objId, id);
}

void EffectEventEndProc() {
    KillEventEsp();
    KillEventEmitter();
    EspSys.sstClearSetFlag();
    EspSys.checkArea();
}

/* the count is kept as a number of hundredths, so that the errors do not add up */
void addFrameRate(f32 *pCount) {
    *pCount *= 100.0f;
    int count = ftoi(*pCount);
    if (*pCount - count != 0.0f) {
        count++;
    }
    f32 sum = count + ftoi(EspSys.m_SpeedRate * Sys.m_SpeedRate * 100.0f);
    *pCount = sum / 100.0f;
}

void subFrameRate(f32 *pCount) {
    *pCount *= 100.0f;
    int count = ftoi(*pCount);
    if (*pCount - count != 0.0f) {
        count++;
    }
    f32 sum = count - ftoi(EspSys.m_SpeedRate * Sys.m_SpeedRate * 100.0f);
    *pCount = sum / 100.0f;
}

void SuspendEffObj(bool suspend) {
    for (cObj **p = objArray.begin(); p != objArray.end(); p++) {
        cObj *pObj = *p;
        if (isIdInRange(pObj->m_Id, OBJ_ID_EF, OBJ_ID_EL00)) {
            if (suspend) {
                pObj->m_ModelFlag |= cObj::MODEL_SUSPEND;
            } else {
                pObj->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
            }
        }
    }
}
