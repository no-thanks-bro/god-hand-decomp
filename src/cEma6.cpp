#include <new>
#include "cEma6.h"
#include "Sys.h"
#include "bit.h"
#include "cEm53.h"
#include "cEm57.h"
#include "cEm7a.h"
#include "cEmManage.h"
#include "cEmdManager.h"
#include "cOmWeapon.h"
#include "capVu0.h"
#include "dbObj.h"
#include "espSys.h"
#include "fpu.h"
#include "mesh.h"
#include "motion.h"
#include "mtx.h"
#include "pl01.h"

cEma6::cEma6() {
    m_pClassName = "cEma6";
}

cEma6::~cEma6() {
    Release();
}

int cEma6::setup(const SET_EM_DATA *pSet, cEmBase *pParent) {
    MESH *pMesh;

    m_Set = *pSet;
    m_EmKind = pSet->m_Kind;
    if (!initModel()) {
        return 0;
    }
    cEmBase::setup(pSet, pParent);
    m_RaderMark = 0;
    entryPartsData();
    initCloth();
    m_Scale.x = m_Scale.y = m_Scale.z = 1.04f;
    switch (m_EmKind) {
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.2f;
        break;
    case OBJ_ID_EM23:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.0f;
        break;
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.2f;
        break;
    case OBJ_ID_EM60:
        m_Scale.x = m_Scale.y = m_Scale.z = 2.0f;
        break;
    case OBJ_ID_EM64:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.5f;
        break;
    case OBJ_ID_EM65:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.5f;
        break;
    case OBJ_ID_EM6A:
        m_Scale.x = m_Scale.y = m_Scale.z = 20.0f;
        break;
    case OBJ_ID_EM3B:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.15f;
        break;
    case OBJ_ID_EM05:
    case OBJ_ID_EM06:
    case OBJ_ID_EM07:
    case OBJ_ID_EM09:
    case OBJ_ID_EM0A:
    case OBJ_ID_EM0C:
    case OBJ_ID_EM0D:
    case OBJ_ID_EM0F:
    case OBJ_ID_EM11:
    case OBJ_ID_EM1F:
    case OBJ_ID_EM24:
    case OBJ_ID_EM45:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.0f;
        break;
    case OBJ_ID_EM47:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.15f;
        break;
    case OBJ_ID_EM41:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.08f;
        break;
    case OBJ_ID_EM10:
    case OBJ_ID_EM26:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.25f;
        break;
    case OBJ_ID_EM1C:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.02f;
        if (Sys.m_Stage == 8) {
            m_Scale.x = m_Scale.y = m_Scale.z = 1.15f;
        }
        break;
    case OBJ_ID_EM08:
    case OBJ_ID_EM0B:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.0f;
        break;
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.3f;
        break;
    case OBJ_ID_EM04:
    case OBJ_ID_EM27:
    case OBJ_ID_EM28:
    case OBJ_ID_EM29:
    case OBJ_ID_EM2A:
    case OBJ_ID_EM2B:
    case OBJ_ID_EM3A:
    case OBJ_ID_EM43:
    case OBJ_ID_EM44:
    case OBJ_ID_EM4B:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.2f;
        break;
    case OBJ_ID_EM2C:
    case OBJ_ID_EM2D:
    case OBJ_ID_EM2E:
    case OBJ_ID_EM2F:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.15f;
        break;
    case OBJ_ID_EM4A:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.2f;
        break;
    case OBJ_ID_EM49:
    case OBJ_ID_EM4E:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.15f;
        break;
    case OBJ_ID_EM25:
    case OBJ_ID_EM4D:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.2f;
        break;
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.2f;
        break;
    case OBJ_ID_EM0E:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.0f;
        break;
    case OBJ_ID_EM18:
    case OBJ_ID_EM46:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.2f;
        break;
    case OBJ_ID_EM56:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.1f;
    case OBJ_ID_EM13:
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
    case OBJ_ID_EM17:
    case OBJ_ID_EM4F:
    case OBJ_ID_EM52:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.1f;
        break;
    }
    switch (m_Set.m_AppPattern) {
    case 0:
    default:
        SetMotion(this, m_pData[DATA_MOTION] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 1:
        SetMotion(this, m_pData[DATA_MOTION + 1] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 2:
        SetMotion(this, m_pData[DATA_MOTION + 2] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 3:
        SetMotion(this, m_pData[DATA_MOTION + 3] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 4:
        SetMotion(this, m_pData[DATA_MOTION + 4] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 5:
        SetMotion(this, m_pData[DATA_MOTION + 5] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 6:
        SetMotion(this, m_pData[DATA_MOTION + 6] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 7:
        SetMotion(this, m_pData[DATA_MOTION + 7] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 8:
        SetMotion(this, m_pData[DATA_MOTION + 8] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 9:
        SetMotion(this, m_pData[DATA_MOTION + 9] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 10:
        SetMotion(this, m_pData[DATA_MOTION + 10] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 11:
        SetMotion(this, m_pData[DATA_MOTION + 11] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 12:
        SetMotion(this, m_pData[DATA_MOTION + 12] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 13:
        SetMotion(this, m_pData[DATA_MOTION + 13] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 14:
        SetMotion(this, m_pData[DATA_MOTION + 14] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 15:
        SetMotion(this, m_pData[DATA_MOTION + 15] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 16:
        SetMotion(this, m_pData[DATA_MOTION + 16] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 17:
        SetMotion(this, m_pData[DATA_MOTION + 17] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 18:
        SetMotion(this, m_pData[DATA_MOTION + 18] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 19:
        SetMotion(this, m_pData[DATA_MOTION + 19] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 20:
        SetMotion(this, m_pData[DATA_MOTION + 20] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 21:
        SetMotion(this, m_pData[DATA_MOTION + 21] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 22:
        SetMotion(this, m_pData[DATA_MOTION + 22] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 23:
        SetMotion(this, m_pData[DATA_MOTION + 23] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 24:
        SetMotion(this, m_pData[DATA_MOTION + 24] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 25:
        SetMotion(this, m_pData[DATA_MOTION + 25] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    case 26:
        SetMotion(this, m_pData[DATA_MOTION + 26] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        break;
    }
    moveMotion(this);
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    setRotationOrder(4);
    KageInit(m_KageWork, HUMAN_SHADOWLIST);
    m_pHandR[0] = getMeshPtr("RH_00");
    m_pHandR[1] = getMeshPtr("RH_01");
    m_pHandR[2] = getMeshPtr("RH_02");
    m_pHandR[3] = getMeshPtr("RH_03");
    m_pHandL[0] = getMeshPtr("LH_00");
    m_pHandL[1] = getMeshPtr("LH_01");
    m_pHandL[2] = getMeshPtr("LH_02");
    m_pHandL[3] = getMeshPtr("LH_03");
    if (m_pHandR[0]) {
        m_pHandR[0]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandR[2]) {
        m_pHandR[2]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandR[3]) {
        m_pHandR[3]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandL[0]) {
        m_pHandL[0]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandL[2]) {
        m_pHandL[2]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandL[3]) {
        m_pHandL[3]->m_Flag |= MESH::NO_DISP;
    }
    m_pHead[0] = getMeshPtr("HD_00");
    m_pHead[1] = getMeshPtr("head_mip");
    m_pHead[2] = getMeshPtr("HD_01");
    if (m_pHead[2]) {
        m_pHead[2]->m_Flag |= MESH::NO_DISP;
    }
    m_pBody = getMeshPtr("body");
    switch (m_EmKind) {
    case OBJ_ID_EM2B:
        pMesh = getMeshPtr("eyeP");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("eyeP_mip");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("eyeP2");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM04:
        pMesh = getMeshPtr("eyeP2");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM4A:
        pMesh = getMeshPtr("visor");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("visor_mip");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("visor_cut");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM40:
        pMesh = getMeshPtr("visor_cut");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM01:
    case OBJ_ID_EM28:
        pMesh = getMeshPtr("MOHI_01");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM42:
        pMesh = getMeshPtr("ben_01");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("ben_00");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("ben_mip");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM43:
        pMesh = getMeshPtr("ben_01");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM44:
        pMesh = getMeshPtr("ben_01");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM56:
    default:
        break;
    }
    m_pNoseMesh = getMeshPtr("z_hana");
    if (m_pNoseMesh) {
        m_pNoseMesh->m_Flag |= MESH::NO_DISP;
    }
    m_pWeapon2[0] = 0;
    m_pWeapon2[1] = 0;
    m_pWeaponBack = 0;
    m_pWeaponBody = 0;
    switch (m_EmKind) {
    case OBJ_ID_EM05:
    case OBJ_ID_EM07:
    case OBJ_ID_EM24:
        m_pWeapon2[0] = createWeapon(OBJ_ID_OM65);
        holdWeapon(m_pWeapon2[0], 0);
        m_pWeapon2[1] = createWeapon(OBJ_ID_OM65);
        holdWeapon(m_pWeapon2[1], 1);
        break;
    case OBJ_ID_EM25:
    case OBJ_ID_EM4D:
        m_pWeapon2[0] = createWeapon(OBJ_ID_OM7D);
        holdWeapon(m_pWeapon2[0], 0);
        m_pWeapon2[1] = createWeapon(OBJ_ID_OM7D);
        holdWeapon(m_pWeapon2[1], 1);
        break;
    case OBJ_ID_EM08:
        m_pWeaponBack = createWeapon(OBJ_ID_OM67);
        attachWeapon(m_pWeaponBack, 0);
        break;
    case OBJ_ID_EM1E:
        m_pWeaponBack = createWeapon(OBJ_ID_OM6C);
        attachWeapon(m_pWeaponBack, 2);
        break;
    case OBJ_ID_EM2F:
        m_pWeaponBack = createWeapon(OBJ_ID_OM70);
        attachWeapon(m_pWeaponBack, 2);
        break;
    case OBJ_ID_EM17:
        m_pWeaponBody = createWeapon(OBJ_ID_OM6F);
        attachWeapon(m_pWeaponBody, 5);
        if (m_pWeaponBody) {
            m_pWeaponBody->setActB0();
        }
        break;
    case OBJ_ID_EM13:
        m_pWeaponBody = createWeapon(OBJ_ID_OM7A);
        attachWeapon(m_pWeaponBody, 5);
        if (m_pWeaponBody) {
            m_pWeaponBody->setActB0();
        }
        break;
    }
    if (m_Set.m_Flag & SET_FLAG_OM7F) {
        m_pWeaponBack = createWeapon(OBJ_ID_OM7F);
        attachWeapon(m_pWeaponBack, 10);
    }
    m_pWeaponLoop = 0;
    if (m_Set.m_Flag & SET_FLAG_OM69) {
        cOmWeapon *pWeapon = createWeapon(OBJ_ID_OM69);
        setWeapon(pWeapon, OBJ_ID_OM69);
    }
    m_pPl01 = 0;
    if (m_EmKind == 0x2FF) {
        m_pPl01 = (pl01 *)CreateObj(OBJ_ID_PL01, OBJ_ID_NONE);
        if (m_pPl01) {
            if (m_pPl01->Initialize()) {
                m_pPl01->SetParent(this, 17);
                m_pPl01->m_IdFlag &= ~ID_FLAG_PL;
                m_pPl01->m_IdFlag |= ID_FLAG_EM;
            } else {
                m_pPl01 = 0;
            }
        }
    }
    m_pEm7a = 0;
    if (m_EmKind == OBJ_ID_EM79) {
        m_pEm7a = (cEm7a *)CreateObj(OBJ_ID_EM7A, OBJ_ID_NONE);
        if (m_pEm7a) {
            if (m_pEm7a->Initialize()) {
                m_pEm7a->SetParent(this, 2);
            } else {
                m_pEm7a = 0;
            }
        }
    }
    m_pEm53 = 0;
    if (m_EmKind == OBJ_ID_EM52) {
        m_pEm53 = (cEm53 *)CreateObj(OBJ_ID_EM53, OBJ_ID_NONE);
        if (m_pEm53) {
            if (m_pEm53->Initialize()) {
                m_pEm53->SetParent(this, 2);
            } else {
                m_pEm53 = 0;
            }
        }
    }
    m_pEm57 = 0;
    if (m_EmKind == OBJ_ID_EM56) {
        if (m_Id == OBJ_ID_EM58) {
            m_pEm57 = (cEm57 *)CreateObj(OBJ_ID_EM59, OBJ_ID_NONE);
        } else {
            m_pEm57 = (cEm57 *)CreateObj(OBJ_ID_EM57, OBJ_ID_NONE);
        }
        if (m_pEm57) {
            if (m_pEm57->Initialize()) {
                m_pEm57->SetParent(this, 17);
            } else {
                m_pEm57 = 0;
            }
        }
    }
    return 1;
}

void cEma6::Release() {
    releaseCloth();
}

void cEma6::Move() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE) {
        return;
    }
    switch (m_Rno2) {
    case 0: {
        f32 frame;
        switch ((u16)(m_DeadFlagNo % 15)) {
        case 0:
        default:
            frame = 14.0f;
            break;
        case 1:
            frame = 13.0f;
            break;
        case 2:
            frame = 12.0f;
            break;
        case 3:
            frame = 11.0f;
            break;
        case 4:
            frame = 10.0f;
            break;
        case 5:
            frame = 9.0f;
            break;
        case 6:
            frame = 8.0f;
            break;
        case 7:
            frame = 7.0f;
            break;
        case 8:
            frame = 6.0f;
            break;
        case 9:
            frame = 5.0f;
            break;
        case 10:
            frame = 4.0f;
            break;
        case 11:
            frame = 3.0f;
            break;
        case 12:
            frame = 2.0f;
            break;
        case 13:
            frame = 1.0f;
            break;
        case 14:
            frame = 0.0f;
            break;
        }
        switch (m_Set.m_AppPattern) {
        case 0:
        default:
            SetMotion(this, m_pData[DATA_MOTION] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 1:
            SetMotion(this, m_pData[DATA_MOTION + 1] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 2:
            SetMotion(this, m_pData[DATA_MOTION + 2] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 3:
            SetMotion(this, m_pData[DATA_MOTION + 3] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 4:
            SetMotion(this, m_pData[DATA_MOTION + 4] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 5:
            SetMotion(this, m_pData[DATA_MOTION + 5] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 6:
            SetMotion(this, m_pData[DATA_MOTION + 6] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 7:
            SetMotion(this, m_pData[DATA_MOTION + 7] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 8:
            SetMotion(this, m_pData[DATA_MOTION + 8] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 9:
            SetMotion(this, m_pData[DATA_MOTION + 9] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 10:
            SetMotion(this, m_pData[DATA_MOTION + 10] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 11:
            SetMotion(this, m_pData[DATA_MOTION + 11] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 12:
            SetMotion(this, m_pData[DATA_MOTION + 12] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 13:
            SetMotion(this, m_pData[DATA_MOTION + 13] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 14:
            SetMotion(this, m_pData[DATA_MOTION + 14] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 15:
            SetMotion(this, m_pData[DATA_MOTION + 15] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 16:
            SetMotion(this, m_pData[DATA_MOTION + 16] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 17:
            SetMotion(this, m_pData[DATA_MOTION + 17] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 18:
            SetMotion(this, m_pData[DATA_MOTION + 18] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 19:
            SetMotion(this, m_pData[DATA_MOTION + 19] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 20:
            SetMotion(this, m_pData[DATA_MOTION + 20] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 21:
            SetMotion(this, m_pData[DATA_MOTION + 21] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 22:
            SetMotion(this, m_pData[DATA_MOTION + 22] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 23:
            SetMotion(this, m_pData[DATA_MOTION + 23] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 24:
            SetMotion(this, m_pData[DATA_MOTION + 24] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 25:
            SetMotion(this, m_pData[DATA_MOTION + 25] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        case 26:
            SetMotion(this, m_pData[DATA_MOTION + 26] + (u32)m_pData, 0, 0, frame, 0, 0);
            break;
        }
        m_Rno2++;
    }
    case 1:
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        break;
    }
    SetSeqEffect();
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    moveCloth();
    dispHands();
    moveHang();
    m_PosOld = *m_pPos;
}

bool cEma6::isClip() const {
    if (stopCk(cSys::NOSTOP2_EM)) {
        return true;
    }
    if (cGameObj::isClip()) {
        return true;
    }
    return bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_EM_DISP);
}

void cEma6::vfunc_20() {
}

int cEma6::initModel() {
    u32 pModel;
    u32 pTex;

    switch (m_EmKind) {
    case OBJ_ID_EM04:
    default:
        pModel = m_pData[86] + (u32)m_pData;
        pTex = m_pData[85] + (u32)m_pData;
        break;
    case OBJ_ID_EM07:
        pModel = m_pData[64] + (u32)m_pData;
        pTex = m_pData[63] + (u32)m_pData;
        break;
    case OBJ_ID_EM08:
        pModel = m_pData[104] + (u32)m_pData;
        pTex = m_pData[103] + (u32)m_pData;
        break;
    case OBJ_ID_EM09:
        pModel = m_pData[116] + (u32)m_pData;
        pTex = m_pData[115] + (u32)m_pData;
        break;
    case OBJ_ID_EM0B:
        pModel = m_pData[106] + (u32)m_pData;
        pTex = m_pData[105] + (u32)m_pData;
        break;
    case OBJ_ID_EM0D:
        pModel = m_pData[68] + (u32)m_pData;
        pTex = m_pData[67] + (u32)m_pData;
        break;
    case OBJ_ID_EM0E:
        pModel = m_pData[124] + (u32)m_pData;
        pTex = m_pData[123] + (u32)m_pData;
        break;
    case OBJ_ID_EM0F:
        pModel = m_pData[82] + (u32)m_pData;
        pTex = m_pData[81] + (u32)m_pData;
        break;
    case OBJ_ID_EM13:
        pModel = m_pData[120] + (u32)m_pData;
        pTex = m_pData[119] + (u32)m_pData;
        break;
    case OBJ_ID_EM14:
        pModel = m_pData[108] + (u32)m_pData;
        pTex = m_pData[107] + (u32)m_pData;
        break;
    case OBJ_ID_EM15:
        pModel = m_pData[110] + (u32)m_pData;
        pTex = m_pData[109] + (u32)m_pData;
        break;
    case OBJ_ID_EM16:
        pModel = m_pData[74] + (u32)m_pData;
        pTex = m_pData[73] + (u32)m_pData;
        break;
    case OBJ_ID_EM17:
        pModel = m_pData[122] + (u32)m_pData;
        pTex = m_pData[121] + (u32)m_pData;
        break;
    case OBJ_ID_EM1A:
        pModel = m_pData[90] + (u32)m_pData;
        pTex = m_pData[89] + (u32)m_pData;
        break;
    case OBJ_ID_EM1B:
        pModel = m_pData[80] + (u32)m_pData;
        pTex = m_pData[79] + (u32)m_pData;
        break;
    case OBJ_ID_EM1C:
        pModel = m_pData[102] + (u32)m_pData;
        pTex = m_pData[101] + (u32)m_pData;
        break;
    case OBJ_ID_EM1D:
        pModel = m_pData[70] + (u32)m_pData;
        pTex = m_pData[69] + (u32)m_pData;
        break;
    case OBJ_ID_EM1E:
        pModel = m_pData[88] + (u32)m_pData;
        pTex = m_pData[87] + (u32)m_pData;
        break;
    case OBJ_ID_EM1F:
        pModel = m_pData[118] + (u32)m_pData;
        pTex = m_pData[117] + (u32)m_pData;
        break;
    case OBJ_ID_EM40:
        pModel = m_pData[60] + (u32)m_pData;
        pTex = m_pData[59] + (u32)m_pData;
        break;
    case OBJ_ID_EM41:
        pModel = m_pData[98] + (u32)m_pData;
        pTex = m_pData[97] + (u32)m_pData;
        break;
    case OBJ_ID_EM42:
        pModel = m_pData[76] + (u32)m_pData;
        pTex = m_pData[75] + (u32)m_pData;
        break;
    case OBJ_ID_EM45:
        pModel = m_pData[92] + (u32)m_pData;
        pTex = m_pData[91] + (u32)m_pData;
        break;
    case OBJ_ID_EM46:
        pModel = m_pData[78] + (u32)m_pData;
        pTex = m_pData[77] + (u32)m_pData;
        break;
    case OBJ_ID_EM49:
        pModel = m_pData[62] + (u32)m_pData;
        pTex = m_pData[61] + (u32)m_pData;
        break;
    case OBJ_ID_EM50:
        pModel = m_pData[126] + (u32)m_pData;
        pTex = m_pData[125] + (u32)m_pData;
        break;
    case OBJ_ID_EM52:
        pModel = m_pData[128] + (u32)m_pData;
        pTex = m_pData[127] + (u32)m_pData;
        break;
    case OBJ_ID_EM54:
        pModel = m_pData[130] + (u32)m_pData;
        pTex = m_pData[129] + (u32)m_pData;
        break;
    case OBJ_ID_EM56:
        pModel = m_pData[132] + (u32)m_pData;
        pTex = m_pData[131] + (u32)m_pData;
        break;
    case OBJ_ID_EM70:
        pModel = m_pData[112] + (u32)m_pData;
        pTex = m_pData[111] + (u32)m_pData;
        break;
    case OBJ_ID_EM74:
        pModel = m_pData[114] + (u32)m_pData;
        pTex = m_pData[113] + (u32)m_pData;
        break;
    case OBJ_ID_EM75:
        pModel = m_pData[66] + (u32)m_pData;
        pTex = m_pData[65] + (u32)m_pData;
        break;
    case OBJ_ID_EM78:
        pModel = m_pData[94] + (u32)m_pData;
        pTex = m_pData[93] + (u32)m_pData;
        break;
    case OBJ_ID_EM79:
        pModel = m_pData[96] + (u32)m_pData;
        pTex = m_pData[95] + (u32)m_pData;
        break;
    case OBJ_ID_EMA2:
        pModel = m_pData[72] + (u32)m_pData;
        pTex = m_pData[71] + (u32)m_pData;
        break;
    case OBJ_ID_EMA5:
        pModel = m_pData[100] + (u32)m_pData;
        pTex = m_pData[99] + (u32)m_pData;
        break;
    case OBJ_ID_EMA7:
        pModel = m_pData[84] + (u32)m_pData;
        pTex = m_pData[83] + (u32)m_pData;
        break;
    case 0x2FF:
        pModel = m_pData[134] + (u32)m_pData;
        pTex = m_pData[133] + (u32)m_pData;
        break;
    }
    switch (m_EmKind) {
    case OBJ_ID_EM00:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[1] + (u32)m_pData), 0);
            m_EmKind = OBJ_ID_EM27;
        }
        break;
    case OBJ_ID_EM01:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[2] + (u32)m_pData), 0);
            m_EmKind = OBJ_ID_EM28;
        }
        break;
    case OBJ_ID_EM02:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[3] + (u32)m_pData), 0);
            m_EmKind = OBJ_ID_EM29;
        }
        break;
    case OBJ_ID_EM03:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[4] + (u32)m_pData), 0);
            m_EmKind = OBJ_ID_EM2A;
        }
        break;
    case OBJ_ID_EM04:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[5] + (u32)m_pData), 0);
            m_EmKind = OBJ_ID_EM2B;
        }
        break;
    case OBJ_ID_EM40:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[9] + (u32)m_pData), 0);
            m_EmKind = OBJ_ID_EM4A;
        }
        break;
    case OBJ_ID_EM1A:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[6] + (u32)m_pData), 0);
            m_EmKind = OBJ_ID_EM2C;
        }
        break;
    case OBJ_ID_EM1D:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[12] + (u32)m_pData), 0);
            m_EmKind = OBJ_ID_EM2E;
        }
        break;
    case OBJ_ID_EM1E:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[10] + (u32)m_pData), 0);
            m_EmKind = OBJ_ID_EM2F;
        }
        break;
    case OBJ_ID_EM48:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[13] + (u32)m_pData), 0);
            m_EmKind = OBJ_ID_EM4C;
        }
        break;
    case OBJ_ID_EM49:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[18] + (u32)m_pData), 0);
            m_EmKind = OBJ_ID_EM4E;
        }
        break;
    case OBJ_ID_EM16:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[11] + (u32)m_pData), 0);
            m_EmKind = OBJ_ID_EM4B;
        }
        break;
    case OBJ_ID_EM1B:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[14] + (u32)m_pData), 0);
            m_EmKind = OBJ_ID_EM2D;
        }
        break;
    case OBJ_ID_EM25:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[15] + (u32)m_pData), 0);
            m_EmKind = OBJ_ID_EM4D;
        }
        break;
    case OBJ_ID_EM42:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[16] + (u32)m_pData), 0);
            m_EmKind = OBJ_ID_EM43;
        }
        break;
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[7] + (u32)m_pData), 0);
            m_EmKind = OBJ_ID_EM71;
        }
        if (m_Set.m_KindFlag & 2) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[7] + (u32)m_pData), 1);
            m_EmKind = OBJ_ID_EM72;
        }
        if (m_Set.m_KindFlag & 4) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)pTex, (const void *)(m_pData[7] + (u32)m_pData), 2);
            m_EmKind = OBJ_ID_EM73;
        }
        break;
    }
    if (pTex) {
        return setupModel((const SCR_HEADER *)pModel, pTex, false, false);
    }
    return 0;
}

void cEma6::moveHang() {
    switch (m_EmKind) {
    case OBJ_ID_EM1A:
    case OBJ_ID_EM1B:
    case OBJ_ID_EM1C:
    case OBJ_ID_EM1D:
    case OBJ_ID_EM1E:
    case OBJ_ID_EM25:
    case OBJ_ID_EM2C:
    case OBJ_ID_EM2D:
    case OBJ_ID_EM2E:
    case OBJ_ID_EM2F:
    case OBJ_ID_EM48:
    case OBJ_ID_EM49:
    case OBJ_ID_EM4C:
    case OBJ_ID_EM4D:
    case OBJ_ID_EM4E:
    case OBJ_ID_EM52: {
        cParts *pParts = getParts(29);
        if (pParts) {
            cMatrix inv;
            cVec dir;

            MtxInverse(inv, pParts->m_Mtx);
            dir = inv * m_HangPos;
            f32 ang = -capVu0Atan2(dir.y, fpuSqrt(dir.x * dir.x + dir.z * dir.z));

            if (ang > PI / 6.0f) {
                ang = PI / 6.0f;
            }
            if (ang < -PI / 6.0f) {
                ang = -PI / 6.0f;
            }
            ang *= 0.5f;
            pParts->m_Rot.x += ang;
            pParts->m_Rot.x += m_HangSpeed;
            if (pParts->m_Rot.x > PI / 6.0f) {
                pParts->m_Rot.x = PI / 6.0f;
                m_HangSpeed = 0.0f;
            }
            if (pParts->m_Rot.x < -PI / 6.0f) {
                pParts->m_Rot.x = -PI / 6.0f;
                m_HangSpeed = 0.0f;
            }
            m_HangSpeed *= 1.0f - m_MotionSpeed * 0.2f;
            m_HangSpeed += -pParts->m_Rot.x * 0.5f * m_MotionSpeed;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 0.03f;
            dir *= pParts->m_Mtx;
            m_HangPos = dir;
        }
        break;
    }
    }
}

void cEma6::initCloth() {
    switch (m_EmKind) {
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
    case OBJ_ID_EM1C:
    case OBJ_ID_EM23:
    case OBJ_ID_EM43:
    case OBJ_ID_EM44:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM52:
    case OBJ_ID_EM56:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
        m_pPen = new PEN_INFO[44];
        if (m_pPen) {
            EmClothInit((eObjId)m_EmKind, this, m_pPen, &m_Cloth);
        }
        break;
    }
}

void cEma6::releaseCloth() {
    if (m_pPen) {
        delete[] m_pPen;
        m_pPen = 0;
    }
}

void cEma6::moveCloth() {
    if (m_pPen) {
        EmClothMove((eObjId)m_EmKind, this, m_pPen, &m_Cloth);
    }
}

void cEma6::entryPartsData() {
    switch (m_EmKind) {
    case OBJ_ID_EM08:
    case OBJ_ID_EM25:
    case OBJ_ID_EM4D:
        break;
    case OBJ_ID_EM79:
        g_EmdManager.setData(OBJ_ID_EM7A, (void *)(m_pData[27] + (u32)m_pData));
    case OBJ_ID_EM52:
        g_EmdManager.setData(OBJ_ID_EM53, (void *)(m_pData[23] + (u32)m_pData));
        g_EmdManager.setData(OBJ_ID_OM69, (void *)(m_pData[24] + (u32)m_pData));
        break;
    case OBJ_ID_EM56:
        g_EmdManager.setData(OBJ_ID_EM57, (void *)(m_pData[22] + (u32)m_pData));
        break;
    case OBJ_ID_EM1E:
        g_EmdManager.setData(OBJ_ID_OM6C, (void *)(m_pData[28] + (u32)m_pData));
        break;
    case OBJ_ID_EM13:
    case OBJ_ID_EM17:
        g_EmdManager.setData(OBJ_ID_OM6F, (void *)(m_pData[25] + (u32)m_pData));
        g_EmdManager.setData(OBJ_ID_OM7A, (void *)(m_pData[25] + (u32)m_pData));
        break;
    case OBJ_ID_EM2F:
        g_EmdManager.setData(OBJ_ID_OM70, (void *)(m_pData[29] + (u32)m_pData));
        break;
    case OBJ_ID_EM1B:
        g_EmdManager.setData(OBJ_ID_OM7F, (void *)(m_pData[30] + (u32)m_pData));
        break;
    case OBJ_ID_EM2D:
        g_EmdManager.setData(OBJ_ID_OM7F, (void *)(m_pData[30] + (u32)m_pData));
        break;
    }
}

cOmWeapon *cEma6::createWeapon(eObjId id) {
    switch (id) {
    case OBJ_ID_OM61:
    case OBJ_ID_OM62:
    case OBJ_ID_OM63:
    case OBJ_ID_OM65:
    case OBJ_ID_OM66:
    case OBJ_ID_OM67:
    case OBJ_ID_OM68:
    case OBJ_ID_OM69:
    case OBJ_ID_OM6A:
    case OBJ_ID_OM6B:
    case OBJ_ID_OM6C:
    case OBJ_ID_OM6D:
    case OBJ_ID_OM6E:
    case OBJ_ID_OM6F:
    case OBJ_ID_OM70:
    case OBJ_ID_OM72:
    case OBJ_ID_OM73:
    case OBJ_ID_OM74:
    case OBJ_ID_OM75:
    case OBJ_ID_OM77:
    case OBJ_ID_OM78:
    case OBJ_ID_OM79:
    case OBJ_ID_OM7A:
    case OBJ_ID_OM7D:
    case OBJ_ID_OM7E:
    case OBJ_ID_OM7F:
    case OBJ_ID_OM80:
    case OBJ_ID_OMB7:
    {
        cGameObj *pObj = (cGameObj *)CreateObj(id, OBJ_ID_NONE);

        if (pObj && pObj->Initialize()) {
            *pObj->m_pPos = *m_pPos;
            pObj->m_PosOld = *pObj->m_pPos;
            pObj->m_Rot.set(0.0f, 0.0f, 0.0f);
            return (cOmWeapon *)pObj;
        }
        break;
    }
    }
    return 0;
}

void cEma6::setWeapon(cOmWeapon *pWeapon, eObjId id) {
    if (pWeapon == 0) {
        return;
    }
    cVec pos;
    cVec rot;
    int parts = PARTS_HAND_R;
    switch (id) {
    case OBJ_ID_OM61:
    case OBJ_ID_OM62:
    case OBJ_ID_OM65:
    case OBJ_ID_OM67:
    case OBJ_ID_OM68:
    case OBJ_ID_OM6A:
    case OBJ_ID_OM6B:
    case OBJ_ID_OM6C:
    case OBJ_ID_OM6E:
    case OBJ_ID_OM6F:
    case OBJ_ID_OM70:
    case OBJ_ID_OM72:
    case OBJ_ID_OM73:
    case OBJ_ID_OM74:
    case OBJ_ID_OM75:
    case OBJ_ID_OM79:
    case OBJ_ID_OM7A:
    case OBJ_ID_OM7D:
    case OBJ_ID_OM7E:
    case OBJ_ID_OM7F:
    case OBJ_ID_OM80:
    case OBJ_ID_OMB7:
    default:
        pos.set(0.2f, -0.03f, 0.3f);
        rot.x = 0.0f;
        rot.y = 20.0f * (PI / 180.0f);
        rot.z = 0.0f;
        break;
    case OBJ_ID_OM63:
        pos.set(0.3f, -0.07f, 0.6f);
        rot.x = 0.0f;
        rot.y = 20.0f * (PI / 180.0f);
        rot.z = 0.0f;
        break;
    case OBJ_ID_OM66:
    case OBJ_ID_OM69:
        pos.set(0.0f, 0.0f, 0.0f);
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        break;
    case OBJ_ID_OM6D:
        if (m_EmKind != OBJ_ID_EM23) {
            parts = PARTS_HAND_R;
        } else {
            parts = 12;
        }
        pos.set(-0.5452f, -0.0683f, 0.6069f);
        rot.x = 0.4714501f;
        rot.y = 0.17922088f;
        rot.z = -2.014021f;
        break;
    case OBJ_ID_OM77:
    case OBJ_ID_OM78:
        parts = PARTS_HAND_R;
        pos.set(0.57f, -0.04f, 0.47f);
        rot.x = 0.0f;
        rot.y = PI / 4.0f;
        rot.z = 0.0f;
        break;
    }
    if (m_EmKind == OBJ_ID_EM79) {
        parts = PARTS_HAND_L;
        pos.x = -pos.x;
        rot.y = -rot.y;
    }
    if (isMirror()) {
        switch (m_EmKind) {
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            break;
        case OBJ_ID_EM23:
            parts = 18;
            pos.x = -pos.x;
            rot.y = -rot.y;
            break;
        case OBJ_ID_EM79:
            parts = PARTS_HAND_R;
            pos.x = -pos.x;
            rot.y = -rot.y;
            break;
        default:
            parts = PARTS_HAND_L;
            pos.x = -pos.x;
            rot.y = -rot.y;
            break;
        }
    }
    pWeapon->setParent(this, parts, pos, rot);
    switch (id) {
    default:
        m_pWeapon = pWeapon;
        break;
    case OBJ_ID_OM69:
        pWeapon->setLoop();
        m_pWeaponLoop = pWeapon;
        break;
    }
}

void cEma6::holdWeapon(cOmWeapon *pWeapon, int other) {
    if (pWeapon == 0) {
        return;
    }
    cVec pos;
    cVec rot;
    int parts;
    switch (m_EmKind) {
    default:
        parts = PARTS_HAND_L;
        pos.set(-0.28f, -0.035f, 0.185f);
        rot.x = 0.0f;
        rot.y = -PI / 4.0f;
        rot.z = 0.0f;
        if (other) {
            parts = PARTS_HAND_R;
            pos.x = 0.28f;
            rot.y = PI / 4.0f;
        }
        break;
    case OBJ_ID_EM25:
    case OBJ_ID_EM4D:
        parts = PARTS_HAND_L;
        pos.set(-0.08f, -0.03f, 0.0f);
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        if (other) {
            parts = PARTS_HAND_R;
            pos.x = 0.08f;
            rot.z = PI;
        }
        break;
    }
    pWeapon->setParent(this, parts, pos, rot);
}

void cEma6::attachWeapon(cOmWeapon *pWeapon, int place) {
    if (pWeapon == 0) {
        return;
    }
    cVec pos;
    cVec rot;
    int parts;
    switch (place) {
    case 0:
    default:
        parts = 2;
        pos.set(-0.36f, 0.43f, -0.17f);
        rot.x = PI / 2.0f;
        rot.y = 0.0f;
        rot.z = 40.0f * (PI / 180.0f);
        break;
    case 1:
        parts = PARTS_HAND_R;
        pos.set(0.71f, -0.044f, -0.054f);
        rot.x = 0.0f;
        rot.y = -PI / 6.0f;
        rot.z = 0.0f;
        break;
    case 2:
        parts = 4;
        pos.set(0.0f, 0.0975f, 0.019f);
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        break;
    case 3:
        parts = PARTS_HAND_R;
        pos.set(0.18f, -0.05f, 0.12f);
        rot.x = -165.0f * (PI / 180.0f);
        rot.y = -54.0f * (PI / 180.0f);
        rot.z = 134.0f * (PI / 180.0f);
        break;
    case 4:
        pos.set(0.0f, 0.0f, 0.0f);
        parts = 4;
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        break;
    case 5:
        pos.set(0.0f, 0.0f, 0.0f);
        parts = 2;
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        break;
    case 6:
        pos.set(0.0f, 0.0f, 0.0f);
        parts = 4;
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        break;
    case 7:
        pos.set(0.0f, 0.0f, 0.0f);
        parts = 2;
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        break;
    case 8:
        parts = 2;
        pos.set(0.01f, 0.15f, -0.17f);
        rot.x = PI / 2.0f;
        rot.y = 0.0f;
        rot.z = 35.0f * (PI / 180.0f);
        break;
    case 9:
        parts = PARTS_HAND_R;
        pos.set(0.435f, -0.037f, 0.297f);
        rot.x = 0.0f;
        rot.y = -PI / 4.0f;
        rot.z = -PI;
        break;
    case 10:
        parts = PARTS_HAND_R;
        pos.set(0.1f, -0.027f, 0.01f);
        rot.x = 0.0f;
        rot.y = PI / 2.0f;
        rot.z = 0.0f;
        break;
    }
    pWeapon->setParent(this, parts, pos, rot);
}

void cEma6::dispHands() {
    tagEFF_PARAM param;
    MESH *pMesh;
    MESH *pHand;
    u32 no;

    param.m_SizeRate = m_Scale.y;
    switch (m_EmKind) {
    case OBJ_ID_EM0B:
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
        return;
    }
    if (m_pHandR[0]) {
        m_pHandR[0]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandR[1]) {
        m_pHandR[1]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandR[2]) {
        m_pHandR[2]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandL[0]) {
        m_pHandL[0]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandL[1]) {
        m_pHandL[1]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandL[2]) {
        m_pHandL[2]->m_Flag |= MESH::NO_DISP;
    }
    switch (m_EmKind) {
    case OBJ_ID_EM76:
        pMesh = getMeshPtr("magic-h");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
    case OBJ_ID_EM75:
        pMesh = getMeshPtr("misso_h");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("misso_1");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("misso_2");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("misso_3");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("misso_4");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("dolil1");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("dolil2");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("Z_te_DR");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("A_te_DR");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("Z_te_DL");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("A_te_DL");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("Z_te_DR");
        if (pMesh) {
            pMesh->m_Flag &= ~MESH::NO_DISP;
        }
        pMesh = getMeshPtr("A_te_DR");
        if (pMesh) {
            pMesh->m_Flag &= ~MESH::NO_DISP;
        }
        pMesh = getMeshPtr("Z_te_DL");
        if (pMesh) {
            pMesh->m_Flag &= ~MESH::NO_DISP;
        }
        pMesh = getMeshPtr("A_te_DL");
        if (pMesh) {
            pMesh->m_Flag &= ~MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM42:
    case OBJ_ID_EM43:
    case OBJ_ID_EM44:
        if (m_pHandR[1]) {
            m_pHandR[1]->m_Flag &= ~MESH::NO_DISP;
        }
        if (m_pHandL[1]) {
            m_pHandL[1]->m_Flag &= ~MESH::NO_DISP;
        }
        return;
    case OBJ_ID_EM52:
        pMesh = getMeshPtr("RH_00a");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("RH_01a");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("LH_00a");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("LH_01a");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM56:
        pMesh = getMeshPtr("RH_03");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("LH_03");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    }
    if (m_Set.m_Flag & SET_FLAG_HAND_R1) {
        m_SeqFlag |= SEQ_HAND_R1;
    }
    if (m_Set.m_Flag & SET_FLAG_HAND_R2) {
        m_SeqFlag |= SEQ_HAND_R2;
    }
    if (m_Set.m_Flag & SET_FLAG_HAND_L1) {
        m_SeqFlag |= SEQ_HAND_L1;
    }
    if (m_Set.m_Flag & SET_FLAG_HAND_L2) {
        m_SeqFlag |= SEQ_HAND_L2;
    }
    if (isMirror()) {
        no = 0;
        if (m_SeqFlag & SEQ_HAND_L1) {
            no = 1;
        }
        if (m_SeqFlag & SEQ_HAND_L2) {
            no = 2;
        }
        if ((m_SeqFlag & SEQ_HAND_L1) && (m_SeqFlag & SEQ_HAND_L2)) {
            no = 3;
        }
    } else {
        no = 0;
        if (m_SeqFlag & SEQ_HAND_R1) {
            no = 1;
        }
        if (m_SeqFlag & SEQ_HAND_R2) {
            no = 2;
        }
        if ((m_SeqFlag & SEQ_HAND_R1) && (m_SeqFlag & SEQ_HAND_R2)) {
            no = 3;
        }
    }
    switch (no) {
    case 0:
    default:
        pHand = m_pHandR[0];
        break;
    case 1:
        pHand = m_pHandR[1];
        break;
    case 2:
        pHand = m_pHandR[2];
        break;
    case 3:
        pHand = m_pHandR[3];
        break;
    }
    if (pHand) {
        pHand->m_Flag &= ~MESH::NO_DISP;
    }
    if (m_EmKind == OBJ_ID_EM52) {
        switch (no) {
        case 0:
        default:
            pMesh = getMeshPtr("RH_00a");
            if (pMesh) {
                pMesh->m_Flag &= ~MESH::NO_DISP;
            }
            break;
        case 1:
            pMesh = getMeshPtr("RH_01a");
            if (pMesh) {
                pMesh->m_Flag &= ~MESH::NO_DISP;
            }
            break;
        case 2:
        case 3:
            break;
        }
    }
    if (isMirror()) {
        no = 0;
        if (m_SeqFlag & SEQ_HAND_R1) {
            no = 1;
        }
        if (m_SeqFlag & SEQ_HAND_R2) {
            no = 2;
        }
        if ((m_SeqFlag & SEQ_HAND_R1) && (m_SeqFlag & SEQ_HAND_R2)) {
            no = 3;
        }
    } else {
        no = 0;
        if (m_SeqFlag & SEQ_HAND_L1) {
            no = 1;
        }
        if (m_SeqFlag & SEQ_HAND_L2) {
            no = 2;
        }
        if ((m_SeqFlag & SEQ_HAND_L1) && (m_SeqFlag & SEQ_HAND_L2)) {
            no = 3;
        }
    }
    switch (no) {
    case 0:
    default:
        pHand = m_pHandL[0];
        break;
    case 1:
        pHand = m_pHandL[1];
        break;
    case 2:
        pHand = m_pHandL[2];
        break;
    case 3:
        pHand = m_pHandL[3];
        break;
    }
    if (pHand) {
        pHand->m_Flag &= ~MESH::NO_DISP;
    }
    if (m_EmKind == OBJ_ID_EM52) {
        switch (no) {
        case 0:
        default:
            pMesh = getMeshPtr("LH_00a");
            if (pMesh) {
                pMesh->m_Flag &= ~MESH::NO_DISP;
            }
            break;
        case 1:
            pMesh = getMeshPtr("LH_01a");
            if (pMesh) {
                pMesh->m_Flag &= ~MESH::NO_DISP;
            }
            break;
        case 2:
            break;
        }
    }
}
