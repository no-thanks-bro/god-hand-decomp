#include <new>

#include "cOmSetParam.h"
#include "cCollisionScroll.h"
#include "cDataManager.h"
#include "cEmManage.h"
#include "cOmItem.h"
#include "cRoomSave.h"
#include "dbObj.h"
#include "memory.h"

int cOmSetParam::checkData(void *pData) {
    if (pData == 0) {
        return 0;
    }
    OM_SET_FILE *pFile = (OM_SET_FILE *)pData;
    m_pFile = pFile;
    if (pFile->magic != OM_SET_FILE::MAGIC) {
        m_pFile = 0;
        return 0;
    }
    if (pFile->num == 0) {
        m_pFile = 0;
        return 0;
    }
    if (pFile->version < 2) {
        m_pSet = (OM_SET_DATA *)pFile->oldSet;
    } else {
        m_pSet = (OM_SET_DATA *)(pFile + 1);
    }
    return 1;
}

int cOmSetParam::setOmData(void *pData) {
    if (!checkData(pData)) {
        return 0;
    }
    for (u16 i = 0; i < m_pFile->num; i++) {
        OM_SET_DATA *pSet = &m_pSet[i];
        u64 name = 0;
        int group;
        if (m_pFile->version >= 2) {
            name = pSet->m_SaveName;
            if (RoomSave().isOmBreak(name) == true) {
                CollScr().SetCollEnable(pSet->m_ScrName, false);
                continue;
            }
            group = 0x300;
            if (pSet->m_GroupFlag & OM_SET_DATA::GROUP_400) {
                group = 0x400;
            }
        } else {
            group = 0x300;
        }
        cOmBase *pOm = (cOmBase *)CreateObj((eObjId)(pSet->m_Id | group), OBJ_ID_NONE);
        if (pOm != 0) {
            if (pOm->isItem() == true) {
                bitOn(pOm->m_OmStat, cOmBase::OM_STAT_FIX_POS);
                ((cOmItem *)pOm)->setFixPos(pSet->m_Pos);
            }
            pOm->setOmData(pSet);
            pOm->setPos(pSet->m_Pos);
            pOm->setRot(pSet->m_Rot);
            if (pSet->m_DropItem == 707) {
                SET_EM_DATA em;
                if (EmManage().getItemEmId(&em) != 0xFFFF) {
                    if (!g_EmdManager.isLoaded(em.m_Id)) {
                        g_EmdManager.loadWait(em.m_Id, RoomHeap, true);
                    }
                    g_EmdManager.loadSeWait(em.m_Id, (eObjId)em.m_Kind, em.m_KindFlag);
                }
            }
            if (m_pFile->version != 0) {
                if (pSet->m_FadeFar > 0.001f) {
                    pOm->m_FadeFar = (s16)pSet->m_FadeFar;
                }
                if (m_pFile->version >= 2) {
                    pOm->m_SaveName = name;
                    pOm->m_ScrName = pSet->m_ScrName;
                    pOm->m_Layer = pSet->m_Layer;
                }
            }
        }
    }
    return 1;
}
