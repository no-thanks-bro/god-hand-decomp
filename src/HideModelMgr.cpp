#include "HideModelMgr.h"
#include "bit.h"
#include "cCamManager.h"
#include "cCamera.h"
#include "cCollisionScroll.h"
#include "cObjBaseArray.h"
#include "cOmBase.h"
#include "cPlBase.h"
#include "cScrArray.h"
#include "mesh.h"
#include "objId.h"
#include "Quaternion.h"
#include "Sys.h"
#include "vec.h"

HideModelMgr HideModelMgr::g_Singleton;

/* GUESS: the names of these five */
static inline bool isGameObj(const cObj *pObj) {
    int id = pObj->m_Id;
    return isIdInRange(id, OBJ_ID_PL, OBJ_ID_EM - 1) || isIdInRange(id, OBJ_ID_EM, OBJ_ID_OM) || isIdInRange(id, OBJ_ID_OM, OBJ_ID_EF) ||
           isIdInRange(id, OBJ_ID_EF, OBJ_ID_EF + 0x100);
}

static inline bool isHideObj(const cGameObj *pObj) { return bitTest(pObj->m_GameObjFlag, cGameObj::GAMEOBJ_HIDE); }
static inline bool isHideOm(const cOmBase *pOm) { return bitTest(pOm->m_OmFlag, cOmBase::OM_FLAG_HIDE); }

static inline void hideModel(cObj *pObj) {
    for (MESH *pMesh = pObj->getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
        pMesh->m_Flag |= 1;
    }
}

static inline void showModel(cObj *pObj) {
    for (MESH *pMesh = pObj->getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
        pMesh->m_Flag &= ~1;
    }
}

void HideModelMgr::roomInit() {
    AKG_HEADER *pData = g_CollScr.m_pData;
    if (pData) {
        for (int i = 0; i < pData->m_HideModelNum; i++) {
            AKG_HIDE_MODEL *pModel = g_CollScr.getHideModel(i);
            if (pModel && pModel->m_NameLow) {
                cObj *pObj = scrArray.SearchScroll(pModel->m_Name);
                if (pObj) {
                    pModel->m_pObj = pObj;
                    pModel->m_NameLow = 0;
                }
            }
        }
    }
    ClearHiddenModelList();
}

void HideModelMgr::move() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_HIDE_MODEL) {
        return;
    }
    showListed();
    ClearHiddenModelList();
    cPlBase *pPl = Getplayer();
    cVec pos[10];
    int lineNum;
    if (CamManager.isCk_CamClass(cCamManager::CAM_CLASS_PL)) {
        pos[0] = *pPl->m_pPos;
        pos[0].y += 1.2f;
        cVec cam(CamManager.m_PlCamera.m_Pos);
        cam.y += 0.2f;
        cVec dir(cam - pos[0]);
        f32 length = sqrtf(dir.magnitudeSq());
        dir *= 1.0f / length;
        cVec side(dir.cross(cVec(*(const cVec *)V0101)).normalize());
        pos[1] = cam;
        pos[2] = pos[0];
        Quaternion q(cVec(*(const cVec *)V0101), -PI / 10.0f);
        pos[3] = pos[0] + q.Rotate(dir) * length / 1.4f;
        pos[4] = pos[0];
        q.SetRotationAxis(cVec(*(const cVec *)V0101), PI / 10.0f);
        pos[5] = pos[0] + q.Rotate(dir) * length / 1.4f;
        pos[6] = pos[0] + side * 0.35f * 1.0f;
        pos[7] = pos[1] + side * 0.45f * 1.0f;
        pos[8] = pos[0] - side * 0.35f * 1.0f;
        pos[9] = pos[1] - side * 0.45f * 1.0f;
        lineNum = 5;
    } else {
        pos[0] = CamWork()->m_Target;
        pos[1] = CamWork()->m_Pos;
        cVec dir(CamWork()->m_Pos - pos[0]);
        dir *= 1.0f / sqrtf(dir.magnitudeSq());
        dir = dir.cross(cVec(*(const cVec *)V0101)).normalize();
        pos[2] = pos[0] + dir * 0.5f * 1.0f;
        pos[4] = pos[0] - dir * 0.5f * 1.0f;
        pos[3] = pos[1] + dir * 0.5f * 1.0f;
        pos[5] = pos[1] - dir * 0.5f * 1.0f;
        lineNum = 3;
    }
    for (int i = 0; i < lineNum; i++) {
        AK_HIT_INFO *pInfo[8];
        cGameObj *pHitObj[8];
        u32 infoNum;
        u32 objNum;
        if (ChkLine(pos[i * 2], pos[i * 2 + 1], 0, 0, AK_HIT_INFO::KIND_ANY, 0, pInfo, 8, &infoNum, 0, 0, 0, false)) {
            for (u32 j = 0; j < infoNum; j++) {
                AKG_HIDE_MODEL *pModel = g_CollScr.getHideModel(pInfo[j]->m_HideNo);
                for (int k = 0; k < pInfo[j]->m_HideScrNum; k++) {
                    AKG_HIDE_MODEL *pScr = &pModel[k];
                    if (pScr->m_NameLow == 0) {
                        cObj *pObj = pScr->m_pObj;
                        if (pObj && add(pObj)) {
                            hideModel(pObj);
                        }
                    }
                }
                pModel += pInfo[j]->m_HideScrNum;
                for (int k = 0; k < pInfo[j]->m_HideObjNum; k++) {
                    for (cObjBase **ppObj = objbaseArray.begin(); ppObj < objbaseArray.end(); ppObj++) {
                        if (isGameObj(*ppObj)) {
                            cGameObj *pObj = (cGameObj *)*ppObj;
                            if (pObj->m_SaveName == pModel[k].m_Name) {
                                bitOn(pObj->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_1);
                            }
                        }
                    }
                }
            }
        }
        if (ChkLine(pos[i * 2], pos[i * 2 + 1], 0, 0, AK_HIT_INFO::KIND_ANY, 0, 0, 0, 0, pHitObj, 8, &objNum, false)) {
            for (u32 j = 0; j < objNum; j++) {
                cOmBase *pOm = (cOmBase *)pHitObj[j];
                if (pOm && isIdInRange(pOm->m_Id, OBJ_ID_OM, OBJ_ID_EF) && isHideOm(pOm)) {
                    bitOn(pOm->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_1);
                }
            }
        }
    }
    for (cObjBase **ppObj = objbaseArray.begin(); ppObj < objbaseArray.end(); ppObj++) {
        if (isGameObj(*ppObj)) {
            cGameObj *pObj = (cGameObj *)*ppObj;
            if (isHideObj(pObj) && pObj->m_Box.isHitLine(pObj->m_Mtx, pos, lineNum)) {
                bitOn(pObj->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_1);
            }
        }
    }
}

bool HideModelMgr::add(cObj *pObj) {
    for (int i = 0; i < MODEL_MAX; i++) {
        if (m_pModel[i] == pObj) {
            return true;
        }
        if (!m_pModel[i]) {
            m_pModel[i] = pObj;
            return true;
        }
    }
    return false;
}

void HideModelMgr::ResetHiddenModels() {
    for (cObj **ppObj = scrArray.begin(); ppObj < scrArray.end(); ppObj++) {
        showModel(*ppObj);
    }
    for (cObjBase **ppObj = objbaseArray.begin(); ppObj < objbaseArray.end(); ppObj++) {
        if (isGameObj(*ppObj)) {
            cGameObj *pObj = (cGameObj *)*ppObj;
            bitOff(pObj->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_1);
        }
    }
}

void HideModelMgr::showListed() {
    for (int i = 0; i < MODEL_MAX; i++) {
        if (m_pModel[i]) {
            showModel(m_pModel[i]);
        }
    }
    for (cObjBase **ppObj = objbaseArray.begin(); ppObj < objbaseArray.end(); ppObj++) {
        if (isGameObj(*ppObj)) {
            cGameObj *pObj = (cGameObj *)*ppObj;
            bitOff(pObj->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_1);
        }
    }
}

void HideModelMgr::ClearHiddenModelList() {
    for (int i = 0; i < MODEL_MAX; i++) {
        m_pModel[i] = 0;
    }
}

bool HideModelMgr::isHidden(cObj *pObj) {
    for (int i = 0; i < MODEL_MAX; i++) {
        if (!m_pModel[i]) {
            return false;
        }
        if (m_pModel[i] == pObj) {
            return true;
        }
    }
    return false;
}

bool HideModelMgr::isHitHidden(const cVec &from, const cVec &to) {
    AK_HIT_INFO *pInfo[8];
    u32 infoNum;
    if (g_CollScr.checkLine(from, to, 0, 0, 7, 300, pInfo, 8, &infoNum, 0, 0, 0, false)) {
        for (u32 i = 0; i < infoNum; i++) {
            AKG_HIDE_MODEL *pModel = g_CollScr.getHideModel(pInfo[i]->m_HideNo);
            if (pInfo[i]->m_HideScrNum == 0) {
                return true;
            }
            for (int j = 0; j < pInfo[i]->m_HideScrNum; j++) {
                if (pModel[j].m_NameLow == 0 && pModel[j].m_pObj && !isHidden(pModel[j].m_pObj)) {
                    return true;
                }
            }
        }
    }
    return false;
}
