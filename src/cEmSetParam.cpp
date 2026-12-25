#include "cEmSetParam.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cRoomSave.h"
#include "cScenario.h"
#include "Sys.h"
#include "include_asm.h"
#include "string.h"

extern "C" cEmBase *func_002951B0(cEmSetParam *pSet, EM_SAVE *pSave); /* 0: it could not be made */

void cEmSetParam::roomInit() {
    field_0x08 = 0;
    field_0x0c = 0;
    initSlot();
}

void cEmSetParam::rewriteDataSet(void *data) {
    g_RoomSave.m_pSave->field_0x00 &= ~0x80000000;
    setData(data);
}

INCLUDE_ASM(setData__11cEmSetParamPv);

void cEmSetParam::setEmData(void *data) {
    if (setData(data)) {
        setEmAll();
    }
}

INCLUDE_ASM(setEmAll__11cEmSetParam);

INCLUDE_ASM(func_00294F70);

INCLUDE_ASM(func_002951B0);

int cEmSetParam::setEm(u8 no) {
    if (!(g_RoomSave.m_pSave->field_0x00 & 0x80000000)) {
        return 0;
    }
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave == 0) {
        return 0;
    }
    if (!pSave->isAlive() || g_EmManage.GetEm(pSave->m_No)) {
        return 0;
    }
    if (pSave->m_Flag & 0x80000000) {
        pSave->m_Flag &= ~0x80000000;
    }
    return (int)func_002951B0(this, pSave);
}

INCLUDE_ASM(updateSetDataPos__11cEmSetParamUiRC4cVec);

void cEmSetParam::updateSetDataRot(u32 no, f32 angY) {
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave) {
        pSave->m_AngY = (s16)(angY * (180.0f / PI));
    }
}

void cEmSetParam::updateSetDataAppPattern(u32 no, u8 pattern) {
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave) {
        pSave->m_AppPattern = pattern;
    }
}

void cEmSetParam::updateSetDataFlag(u32 no, u32 flag) {
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave) {
        pSave->m_Flag = flag;
    }
}

void cEmSetParam::updateSetDataHp(u32 no, int hp) {
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave) {
        if (hp > 0) {
            pSave->m_Hp = hp;
        } else {
            pSave->m_Hp = 0;
        }
    }
}

INCLUDE_ASM(getSetDataPos__11cEmSetParamUi);

void cEmSetParam::stopEmSet1Time() {
    m_Stop1Time = 1;
}

void cEmSetParam::initSlot() {
    if (!(Sys.m_Flag584 & 0x1000000) && (u8)g_Sce->field_0x14 != 1) {
        memset(m_Keep, 0, sizeof(m_Keep));
        field_0x04 = 0xFFFF;
    }
}

EM_SAVE *cEmSetParam::getFreeSlot() {
    for (u32 i = 0; i < 2; i++) {
        if (m_Keep[i].m_No == 0) {
            return &m_Keep[i];
        }
    }
    return 0;
}

void cEmSetParam::saveHp(cEmBase *pEm) {
    u32 no = pEm->m_DeadFlagNo;
    if (no < 0x40) {
        int hp = pEm->m_Hp;
        if (hp > 0) {
            updateSetDataHp(no, hp);
        } else {
            updateSetDataHp(no, 1);
        }
    }
}

INCLUDE_ASM(keepEm__11cEmSetParamP7cEmBase);

INCLUDE_ASM(func_00295860);

INCLUDE_ASM(func_00295928);

INCLUDE_ASM(func_00295958);
