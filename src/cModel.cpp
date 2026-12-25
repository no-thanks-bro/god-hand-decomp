#include "cModel.h"
#include "bit.h"
#include "capVu0.h"
#include "cObjBaseArray.h"
#include "cOtManager.h"
#include "include_asm.h"
#include "mtx.h"
#include "Sys.h"

extern "C" {
void func_00155D60(MESH *pMesh, u64 test, int context);
void func_00155D98(MESH *pMesh, u64 alpha, int context);
}

/* into one drawing list; last: 0 = it is one packet */
#define ADD_OT(type, no, first, last)                        \
    if (!(last)) {                                           \
        OtManager.add((eOtType)(type), no, first);           \
    } else {                                                 \
        OtManager.add((eOtType)(type), no, first, last);     \
    }

cModel::cModel() : m_Color(1.0f, 1.0f, 1.0f), m_ModelFlag(0), m_pMesh(NULL) {
    m_OtType = OT_NUM;
    field_0x2c4 = 3;
    m_MeshNum = 0;
    m_PartsNum = 0;
    m_OtOffset = 0;
    m_TransFlag = 0;
    field_0x258 = 0;
    m_pPacket[0] = NULL;
    m_pPacket[1] = NULL;
    field_0x228[0] = NULL;
    field_0x228[1] = NULL;
    field_0x230[0] = NULL;
    field_0x230[1] = NULL;
    m_pPacketMem = NULL;
    m_pHeap = NULL;
    field_0x288 = 0;
    for (u8 i = 2; i > 0; i--) {
        m_pExtraPacket[i - 1][0] = NULL;
        m_pExtraPacket[i - 1][1] = NULL;
        field_0x29c[i - 1][0] = 0;
        field_0x29c[i - 1][1] = 0;
    }
    m_Alpha = 0xFF;
    m_AlphaNear = 0xFF;
    m_AlphaFar = 0xFF;
    m_FadeFar = 1000;
    m_FadeWidth = 200;
    field_0x2b2 = 180;
    m_PrgNo = PRG_AUTO;
    field_0x2bd = 0;
}

cModel::~cModel() {
    if (m_pPacketMem) {
        cHeap::owner(m_pPacketMem)->free(m_pPacketMem);
    }
    removeMesh();
    removeParts();
}

INCLUDE_ASM(setupModel__6cModelPC10SCR_HEADERUibT3);

INCLUDE_ASM(setTextureExchange__6cModelPCUiPCvi);

cParts *cModel::searchParts(int no) {
    cParts *p = m_pNext;
    while (no--) {
        p = p->m_pNext;
        if (!p) {
            return NULL;
        }
    }
    return p;
}

INCLUDE_ASM(createParts__6cModelPC10MODEL_DATA);

void cModel::removeParts() {
    cParts *p = m_pNext;
    while (p) {
        cParts *pNext = p->m_pNext;
        deleteParts(p);
        p = pNext;
    }
    m_pNext = NULL;
}

INCLUDE_ASM(calcParts__6cModel);

INCLUDE_ASM(calcWorldParts__6cModel);

void cModel::calcPartsNoBlend() {
    if (!(m_ModelFlag & MODEL_NO_CALC)) {
        MtxInitCoord(m_Mtx, *m_pPos, m_Rot, m_Scale, m_RotOrder);
    }
    cParts *p = m_pNext;
    for (int i = 0; i < m_PartsNum; i++) {
        Adjust_theta_vec(p->m_Rot);
        cVec rot(p->m_Rot.x + p->m_RotAdd.x, p->m_Rot.y + p->m_RotAdd.y, p->m_Rot.z + p->m_RotAdd.z);
        Adjust_theta_vec(rot);
        if (!flagTest(p->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL)) {
            MtxInitTransVec(p->m_LocalMtx, *p->m_pLocalPos);
            MtxMulRotVec(p->m_LocalMtx, p->m_LocalMtx, rot, 0);
            MtxMulScaleVec(p->m_LocalMtx, p->m_LocalMtx, p->m_Scale);
        }
        if (!flagTest(p->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD)) {
            MtxMultiply(p->m_Mtx, p->m_pParentParts->m_Mtx, p->m_LocalMtx);
        }
        p = p->m_pNext;
    }
}

void cModel::calcNullPart() {
    if (!(m_ModelFlag & MODEL_NO_CALC)) {
        MtxInitCoord(m_Mtx, *m_pPos, m_Rot, m_Scale, m_RotOrder);
        m_WorldScale = m_Scale;
    }
}

int cModel::setMeshDisplay(const char *name, bool disp) {
    MESH *mesh = getMeshPtr(name);
    if (!mesh) {
        return 0;
    }
    if (disp) {
        mesh->m_Flag &= ~MESH::NO_DISP;
    } else {
        mesh->m_Flag |= MESH::NO_DISP;
    }
    return 1;
}

void cModel::setLayerDisplay(int layer, bool disp) {
    for (MESH *mesh = m_pMesh; mesh; mesh = mesh->m_pNext) {
        if (layer == mesh->m_Layer) {
            if (disp) {
                mesh->m_Flag &= ~MESH::NO_DISP;
            } else {
                mesh->m_Flag |= MESH::NO_DISP;
            }
        }
    }
}

INCLUDE_ASM(Trans__6cModel);

void cModel::Trans_screen() {
    int frame = Sys.m_FrameNo & 1;
    if (isClip()) {
        return;
    }
    int no = m_OtNo;
    m_ModelFlag &= ~MODEL_200000;
    MESH *mesh = getMeshPtr(0);
    if (mesh) {
        if (!(m_ModelFlag & MODEL_NO_MATERIAL)) {
            setMeshMaterial(mesh);
        }
        cMeshData meshData(mesh->m_pData);
        if (!meshData.isFloat()) {
            Tag_set_scr(no, false);
            do {
                addOtMeshScreen(mesh, no);
                mesh = mesh->m_pNext;
            } while (mesh);
            addOtScr(no);
        } else {
            Tag_set_rate(no, false);
            do {
                addOtMeshRate(mesh, no);
                mesh = mesh->m_pNext;
            } while (mesh);
            addOtRate(no);
        }
    }
    for (u8 i = 2; i > 0; i--) {
        if (m_pExtraPacket[i - 1][frame]) {
            OtManager.add(OT_TYPE_4, 5, m_pExtraPacket[i - 1][frame]);
        }
    }
}

INCLUDE_ASM(Tag_set_scr__6cModelib);

INCLUDE_ASM(Tag_set_rate__6cModelib);

bool cModel::isClip() const {
    if ((Sys.m_StopFlag2 & 0x800000) || (m_ModelFlag & MODEL_NO_CLIP_OUT)) {
        return true;
    }
    if (m_ModelFlag & MODEL_CLIP_OFF) {
        return false;
    }
    return !m_Box.isInView(m_Mtx);
}

INCLUDE_ASM(setMeshMaterial__6cModelP4MESH);

INCLUDE_ASM(setMeshMaterial2__6cModelP4MESH);

int cModel::getMeshNum() const {
    return m_MeshNum;
}

void cModel::addMesh(MESH *pMesh, const cBoundingBox &box) {
    int num = getMeshNum();
    if (num == 0) {
        m_pMesh = pMesh;
    } else {
        getMeshPtr(num - 1)->m_pNext = pMesh;
    }
    m_MeshNum++;
    if (m_MeshNum == 1) {
        m_Box = box;
    } else {
        m_Box.add(box);
    }
}

MESH *cModel::getMeshPtr(int no) {
    MESH *p = m_pMesh;
    while (no--) {
        p = p->m_pNext;
        if (!p) {
            return m_pMesh;
        }
    }
    return p;
}

MESH *cModel::getMeshPtr(const char *name) {
    u64 id = nameToU64(name);
    MESH *p = m_pMesh;
    for (;;) {
        if (!p || p->m_pInfo->m_Name == id) {
            break;
        }
        p = p->m_pNext;
    }
    return p;
}

void cModel::removeMesh() {
    MESH *p = m_pMesh;
    while (p) {
        MESH *pNext = p->m_pNext;
        m_MeshNum--;
        deleteMesh(p);
        m_pMesh = pNext;
        p = pNext;
    }
    m_Box.set(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
}

void cModel::addOtMeshScr(MESH *pMesh, s16 no) {
    u32 flag = pMesh->m_Flag;
    MESH::GS_PACKET *packet = &pMesh->m_Gs[flagTest(Sys.m_FrameNo, 0)];
    /* FAKE: &m_Gs[..].last in one expression gives other code */
    u8 *last = (u8 *)&pMesh->m_Gs[flagTest(Sys.m_FrameNo, 0)];
    last += sizeof(MESH::GS_PACKET) - sizeof(packet->last);
    if (m_OtType == OT_NUM) {
        if (flag & MESH::SORT) {
            ADD_OT(OT_TYPE_2, no, packet, last)
        } else {
            ADD_OT(OT_TYPE_1, 13, packet, last)
        }
    } else {
        ADD_OT(m_OtType, m_OtNo, packet, last)
    }
}

void cModel::addOtMeshScreen(MESH *pMesh, s16 no) {
    int frame = Sys.m_FrameNo & 1;
    if (pMesh->m_Flag & MESH::NO_DISP) {
        return;
    }
    if (m_OtType == OT_NUM) {
        OtManager.add(OT_TYPE_6, 4, &pMesh->m_Gs[frame], &pMesh->m_Gs[frame].last);
    } else {
        OtManager.add((eOtType)m_OtType, m_OtNo, &pMesh->m_Gs[frame], &pMesh->m_Gs[frame].last);
    }
}

INCLUDE_ASM(func_0014B9A0);

void cModel::addOtMeshRate(MESH *pMesh, s16 no) {
    int frame = Sys.m_FrameNo & 1;
    if (pMesh->m_Flag & MESH::NO_DISP) {
        return;
    }
    if (m_OtType == OT_NUM) {
        OtManager.add(OT_TYPE_4, 5, &pMesh->m_Gs[frame], &pMesh->m_Gs[frame].last);
    } else {
        OtManager.add((eOtType)m_OtType, m_OtNo, &pMesh->m_Gs[frame], &pMesh->m_Gs[frame].last);
    }
}

INCLUDE_ASM(getPrgNoRate__6cModelP4MESH);

INCLUDE_ASM(getPrgNoScr__6cModelP4MESH);

INCLUDE_ASM(makePacketRate__6cModel);

INCLUDE_ASM(makePacketScr__6cModel);

void cModel::addOtRate(s16 no) {
    int frame = Sys.m_FrameNo & 1;
    u32 flag = getMeshPtr(0)->m_Flag;
    PACKET *packet = m_pPacket[frame];
    void *last = packet->m_Last;
    if (m_OtType == OT_NUM) {
        if (flag & MESH::SORT) {
            ADD_OT(OT_TYPE_2, no, packet, last)
        } else {
            ADD_OT(OT_TYPE_1, 13, packet, last)
        }
    } else {
        ADD_OT(m_OtType, m_OtNo, packet, last)
    }
}

void cModel::addOtScr(s16 no) {
    PACKET *packet = m_pPacket[Sys.m_FrameNo & 1];
    u32 flag = getMeshPtr(0)->m_Flag;
    if (m_OtType == OT_NUM) {
        if (flag & MESH::SORT) {
            ADD_OT(OT_TYPE_2, no, packet, packet->m_Last)
        } else {
            ADD_OT(OT_TYPE_1, 13, packet, packet->m_Last)
        }
    } else {
        ADD_OT(m_OtType, m_OtNo, packet, packet->m_Last)
    }
}

INCLUDE_ASM(func_0014C7E8);

INCLUDE_ASM(makeTag__6cModel);

void cModel::setAlphaReg(u64 alpha, int context) {
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        func_00155D98(mesh, alpha, context);
    }
}

void cModel::setTestReg(u64 test, int context) {
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        func_00155D60(mesh, test, context);
    }
}

void cModel::setPrgNo() {
    cMeshData meshData(getMeshPtr(0)->m_pData);
    if (meshData.isFloat()) {
        m_PrgNo = 0x16;
    } else {
        m_PrgNo = 0x18;
    }
}

INCLUDE_ASM(func_0014D828);

INCLUDE_ASM(func_0014DFD8);

void cModel::Trans_Extra() {
}

void cModel::ScrollTexture(f32 speed) {
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        mesh->scrollTexture(speed);
    }
}
