#include "cAreaCamManager.h"
#include "cPlBase.h"
#include "cPlCamera.h"
#include "libvu0.h"
#include "mtx.h"
#include "string.h"

cAreaCamManager::cAreaCamManager() {
    m_pArea = 0;
    m_pHit = 0;
    memset(&m_Head, 0, sizeof(m_Head));
    m_Head.m_Height = 1.06f;
}

void cAreaCamManager::clear() {
    m_pArea = 0;
    m_pHit = 0;
    memset(&m_Head, 0, sizeof(m_Head));
    m_Head.m_Height = 1.06f;
}

int cAreaCamManager::SetData(u32 data) {
    if (data) {
        memcpy(&m_Head, (u8 *)data, sizeof(m_Head));
        if (m_Head.m_Magic == AREA_CAM_HEAD::MAGIC) {
            if (m_Head.m_Version == AREA_CAM_HEAD::VERSION_1) {
                m_Head.m_Height = 1.06f;
                m_pArea = (AREA_CAM *)(data + 0x18);
            } else {
                m_pArea = (AREA_CAM *)(data + sizeof(AREA_CAM_HEAD));
            }
            return 1;
        }
    }
    clear();
    return 0;
}

int cAreaCamManager::search(const cVec &pos) {
    if (!m_pArea) {
        return 0;
    }
    AREA_CAM *pHit = false;
    u8 priority = 0xFF;
    for (u32 i = 0; i < m_Head.m_Num; i++) {
        AREA_CAM *area = &m_pArea[i];
        if (area == m_pHit) {
            if (area->isIn(pos, area->m_LeaveScale) && area->m_Priority < priority) {
                pHit = area;
                priority = area->m_Priority;
            }
        } else {
            if (area->isIn(pos) && area->m_Priority < priority) {
                pHit = area;
                priority = area->m_Priority;
            }
        }
    }
    if (pHit) {
        m_pHit = pHit;
        return 1;
    }
    m_pHit = 0;
    return 0;
}

void cAreaCamManager::calcLookAt(f32 *pAngle, f32 *pDist, const cVec &pos, const cVec &rot) {
    AREA_CAM *area = m_pHit;
    if (area->m_Kind == AREA_CAM::KIND_LOOK_AT) {
        cVec dir;
        cVec flat;
        int up = 0;
        memcpy(&dir, area->m_Pos, sizeof(area->m_Pos));
        dir = dir - pos;
        flat = dir;
        if (flat.y > 0.0f) {
            up = 1;
        }
        flat.y = 0.0f;
        sceVu0Normalize(dir, dir);
        sceVu0Normalize(flat, flat);
        f32 ang = capVu0Acos(sceVu0InnerProduct(dir, flat));
        f32 rate = calcLookAtRate(flat, rot);
        if (up == 1) {
            *pAngle = -ang * rate;
        } else {
            *pAngle = ang * rate;
        }
        *pDist = (area->m_Dist - m_Head.m_Dist) * rate + m_Head.m_Dist;
    }
}

f32 cAreaCamManager::calcLookAtRate(cVec dir, cVec rot) {
    AREA_CAM *area = m_pHit;
    cVec front;
    front.set(V0001[0], V0001[1], 1.0f);
    cMatrix mtx;
    MtxInitUnit(mtx);
    MtxRotVec(mtx, rot);
    front *= mtx;
    f32 ang = capVu0Acos(sceVu0InnerProduct(dir, front));
    if (area->m_Angle < ang) {
        return 0.0f;
    }
    return (area->m_Angle - ang) / area->m_Angle;
}

void cAreaCamManager::move(cPlCamera *camera) {
    cPlBase *pPl = Getplayer();
    search(*pPl->m_pPos);
    f32 angle = camera->m_Normal.m_Rot.x;
    f32 dist = camera->m_Normal.m_Dist;
    AREA_CAM *area = m_pHit;
    if (area) {
        switch (area->m_Kind) {
        case AREA_CAM::KIND_FIXED:
            angle += (area->m_Angle - angle) * area->m_Rate;
            camera->m_Normal.m_Rot.x = angle;
            camera->m_Normal.m_Dist = area->m_Dist;
            camera->m_Normal.m_Offset.y = m_Head.m_Height;
            break;
        case AREA_CAM::KIND_LOOK_AT: {
            cVec pos = *pPl->m_pPos;
            cVec rot = pPl->m_Rot;
            f32 newAngle;
            f32 newDist;
            calcLookAt(&newAngle, &newDist, pos, rot);
            angle += (newAngle - angle) * area->m_Rate;
            dist += (newDist - dist) * area->m_Rate;
            camera->m_Normal.m_Rot.x = angle;
            camera->m_Normal.m_Dist = dist;
            camera->m_Normal.m_Offset.y = m_Head.m_Height;
            break;
        }
        case AREA_CAM::KIND_FIXED_HEIGHT:
            angle += (area->m_Angle - angle) * area->m_Rate;
            camera->m_Normal.m_Rot.x = angle;
            camera->m_Normal.m_Dist = area->m_Dist;
            camera->m_Normal.m_Offset.y = area->m_Height;
            break;
        }
    } else {
        angle += (m_Head.m_Angle - angle) * m_Head.m_Rate;
        dist += (m_Head.m_Dist - dist) * m_Head.m_Rate;
        camera->m_Normal.m_Rot.x = angle;
        camera->m_Normal.m_Dist = dist;
        camera->m_Normal.m_Offset.y = m_Head.m_Height;
    }
}
