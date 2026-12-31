#include "scroll_set.h"
#include "include_asm.h"
#include "Sys.h"
#include "cBoundingBox.h"
#include "cModel.h"
#include "cObjPtrArrayWrapper.h"
#include "dbObj.h"
#include "mesh.h"
#include "mtx.h"
#include "objScroll.h"
#include "stageData.h"

enum {
    SCROLL_MESH_NUM = 32
};

SCROLL_MESH ScrollMesh[SCROLL_MESH_NUM];
u32 D_007559A8[SCROLL_MESH_NUM];

void initScroll() {
    Sys.m_Unknown600[0] = 0;
    for (u32 i = SCROLL_MESH_NUM; i > 0; i--) {
        ScrollMesh[i - 1].m_pData = 0;
        ScrollMesh[i - 1].m_pTex = 0;
        D_007559A8[i - 1] = 0;
    }
    bool isTexArchive = true;
    u32 *data = SearchData(Sys.m_pRoomData, "SCP", 0);
    Sys.m_pExtraTex = SearchData(data, "T3L", 0);
    if (Sys.m_pExtraTex == 0) {
        isTexArchive = false;
        Sys.m_pExtraTex = SearchData(data, "TM3", 0);
    }
    int no = 0;
    for (;;) {
        const SCR_HEADER *header = (const SCR_HEADER *)SearchData(data, "SCR", no);
        if (header) {
            createScrolls(header, isTexArchive);
            no++;
        } else {
            break;
        }
    }
}

void addScrollMesh(const MESH_DATA *pData, const void *pTex) {
    ScrollMesh[Sys.m_Unknown600[0]].m_pData = pData;
    ScrollMesh[Sys.m_Unknown600[0]].m_pTex = pTex;
    Sys.m_Unknown600[0]++;
}

void setScrollMesh(objScroll *pScr, int no) {
    const MESH_DATA *data = ScrollMesh[no].m_pData;
    const void *tex = ScrollMesh[no].m_pTex;
    if (data == 0 || tex == 0) {
        return;
    }
    MESH *mesh = newMesh();
    cBoundingBox box;
    mesh->setup(data, tex, 0x1001000, 1, &box, (cHeap *)0);
    mesh->setup(data, tex, 0x1001000, 1, &box, (u8 *)pScr->field_0x288);
    pScr->addMesh(mesh, box);
}

void createScroll(const MESH_INFO *pInfo, const MESH_DATA *pData, int no, u8 isTexArchive) {
    objScroll *scr = dynamic_cast<objScroll *>(CreateObj(OBJ_ID_SCROLL, OBJ_ID_NONE));
    const MESH_DATA *list[4]; /* not used */
    list[0] = pData;
    u32 texFlag = isTexArchive ? MESH::TEX_ARCHIVE : 0;
    u32 flag = texFlag | 0x1000;
    u8 layer = pInfo->m_LayerNo;
    MESH *mesh = newMesh();
    flag |= MESH::VERTEX_16;
    cBoundingBox box;
    mesh->setup(pData, 0, flag, 1, &box, (cHeap *)0);
    scr->addMesh(mesh, box);
    mesh->m_pInfo = (MESH_INFO *)pInfo;
    scr->m_pInfo = pInfo;
    if (Sys.m_pExtraTex) {
        scr->m_ModelFlag |= cModel::MODEL_EXTRA_TEX | cModel::MODEL_NO_MATERIAL;
    }
    if (scr->m_pInfo->m_Flag & 0x400000) {
        addScrollMesh(pData, 0);
    }
    scr->field_0x2f8 = no;
    scr->field_0x2fd = layer;
    scr->m_ModelFlag |= cModel::MODEL_NO_FAR_MESH;
    scr->m_Scale = cVec(pInfo->m_Scale[0], pInfo->m_Scale[1], pInfo->m_Scale[2]);
    scr->m_Rot = cVec(pInfo->m_Rot[0], pInfo->m_Rot[1], pInfo->m_Rot[2]);
    *scr->m_pPos = cVec(pInfo->m_Pos[0], pInfo->m_Pos[1], pInfo->m_Pos[2]);
    Adjust_theta_vec(scr->m_Rot);
    scr->makePacketScr();
    scr->Initialize();
    scr->calcParts();
    if (scr->m_ScrollFlag[0] & 0x20000000) {
        scrMoveArray.push_back(scr);
    }
}

int createScrolls(const SCR_HEADER *pHeader, u8 isTexArchive) {
    for (int i = 0; i < pHeader->m_MeshNum; i++) {
        const MESH_INFO *info = (const MESH_INFO *)(pHeader->m_MeshOffset[i] + (u32)pHeader);
        createScroll(info, (const MESH_DATA *)(info->m_Offset + (u32)info), i, isTexArchive);
    }
    return pHeader->m_MeshNum;
}
