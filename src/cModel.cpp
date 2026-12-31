#include "cModel.h"
#include "bit.h"
#include "cCamera.h"
#include "capVu0.h"
#include "cObjBaseArray.h"
#include "cOtManager.h"
#include "display.h"
#include "float.h"
#include "fpu.h"
#include "gp.h"
#include "include_asm.h"
#include "memory.h"
#include "motion_math.h"
#include "mtx.h"
#include "string.h"
#include "Sys.h"
#include "texture.h"
#include "worldLight.h"

f32 V1110[4] = {1.0f, 1.0f, 1.0f, 0.0f};
f32 V0000[4] = {0.0f, 0.0f, 0.0f, 0.0f};
f32 V0001[4] = {0.0f, 0.0f, 0.0f, 1.0f};
f32 V1111[4] = {1.0f, 1.0f, 1.0f, 1.0f};

/* GUESS: the name; a number without its fraction, never below 0 */
inline int toCount(f32 x) {
    if (x < 0.0f) {
        return 0;
    }
    return ftoi(x);
}

/* pHeap: NULL = the default heap. GUESS: the name */
inline void *allocFrom(u32 size, u32 align, cHeap *pHeap) {
    if (pHeap) {
        return _MemoryAlloc(size, align, *pHeap);
    }
    return _MemoryAlloc(size, align, *MemDefalutHeapPtr);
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
    m_pMtxPacket[0] = NULL;
    m_pMtxPacket[1] = NULL;
    m_pSkinPacket[0] = NULL;
    m_pSkinPacket[1] = NULL;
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
    m_FarMeshNo = 180;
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

int cModel::setupModel(const SCR_HEADER *data, u32 tex, bool arg3, bool isArchive) {
    m_pPos->set(0.0f, 0.0f, 0.0f);
    bitOff(Sys.m_Flag584, cSys::FLAG584_ERR_PARTS);
    bitOff(Sys.m_Flag584, cSys::FLAG584_ERR_MESH);
    bitOff(Sys.m_Flag584, cSys::FLAG584_ERR_PACKET);
    field_0x2c4 = 1;
    if (!data) {
        return 0;
    }
    u32 flag = isArchive == true ? MESH::TEX_ARCHIVE : 0;
    m_pScrHeader = data;
    m_TexFile = tex;
    if (!flag && ((const char *)tex)[0] == 'T' && ((const char *)tex)[2] == '3') {
        flag = ((const int *)tex)[3] ? MESH::TEX_ONE : MESH::TEX_PACKED;
    }
    for (int i = 0; i < data->m_MeshNum; i++) {
        const MESH_INFO *info = data->getMesh(i);
        const MESH_DATA *meshData = (const MESH_DATA *)(info->m_Offset + (u32)info);
        if (i == 0) {
            removeMesh();
            removeParts();
            if (!createParts((const MODEL_DATA *)meshData)) {
                bitOn(Sys.m_Flag584, cSys::FLAG584_ERR_PARTS);
                return 0;
            }
        }
        MESH *mesh = newMesh();
        if (!mesh) {
            bitOn(Sys.m_Flag584, cSys::FLAG584_ERR_MESH);
            return 0;
        }
        cBoundingBox box;
        if (!mesh->setup(meshData, (const void *)tex, flag | 0x1080, arg3, &box, m_pHeap)) {
            bitOn(Sys.m_Flag584, cSys::FLAG584_ERR_PACKET);
            return 0;
        }
        mesh->m_pInfo = (MESH_INFO *)info;
        if (info->m_Highlight) {
            mesh->m_Flag |= MESH::HIGHLIGHT;
            m_TransFlag |= TRANS_HIGHLIGHT;
        }
        if (info->m_Flag & MESH_INFO::ENV_MAP) {
            mesh->m_Flag |= MESH::ENV_MAP;
        }
        mesh->m_Layer = info->m_LayerNo;
        if (isFlag(info->m_Flag, 0x100000)) {
            mesh->m_Flag |= 0x800000;
        }
        if (flagTest(info->m_Flag, 3)) {
            mesh->m_Flag2 |= 0x20000000;
        }
        addMesh(mesh, box);
    }
    int isFar = 0;
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        if (mesh->m_pInfo->m_Flag & MESH_INFO::FAR_MESH) {
            isFar = 1;
            break;
        }
    }
    if (!isFar) {
        m_ModelFlag |= MODEL_NO_FAR_MESH;
    }
    cMeshData meshData(getMeshPtr(0)->m_pData);
    if (!meshData.isFloat()) {
        if (!makePacketScr()) {
            bitOn(Sys.m_Flag584, cSys::FLAG584_ERR_PACKET);
            return 0;
        }
    } else {
        if (!makePacketRate()) {
            bitOn(Sys.m_Flag584, cSys::FLAG584_ERR_PACKET);
            return 0;
        }
    }
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        if (flagTest(mesh->m_pInfo->m_Flag, 4)) {
            mesh->m_Flag |= MESH::NO_DISP;
        }
    }
    return 1;
}

int cModel::setTextureExchange(const u32 *pTex, const void *pExchange, int no) {
    const TEX_EXCHANGE *data = (const TEX_EXCHANGE *)pExchange;
    if (!pTex || !data) {
        return 0;
    }
    if (data->m_Magic != *(const int *)"TXE\0") {
        return 0;
    }
    if (no >= data->m_Num) {
        return 0;
    }
    const u64 *names = data->m_Name;
    const u8 *p = (const u8 *)(names + data->m_NameNum);
    u8 *exchange = m_TexExchange;
    for (int i = 0; i < no; i++) {
        p += *p * 2 + 1;
    }
    memset(exchange, 0xFF, sizeof(m_TexExchange));
    u8 num = *p++;
    for (int i = 0; i < num; i++) {
        int texNo = searchTexNo(pTex, names[p[1]]);
        if (texNo != -1) {
            exchange[texNo] = p[0];
        }
        p += 2;
    }
    return 1;
}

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

int cModel::createParts(const MODEL_DATA *data) {
    cModelData modelData(data);
    m_PartsNum = modelData.getJointNum();
    cParts *pLast = this;
    for (int i = 0; i < m_PartsNum; i++) {
        cParts *p = newParts();
        if (!p) {
            return 0;
        }
        pLast->m_pNext = p;
        const JOINT *joint = modelData.getJoint(i);
        *p->m_pLocalPos = cVec(joint->m_Pos[0], joint->m_Pos[1], joint->m_Pos[2]);
        if (joint->m_ParentNo < 0) {
            p->m_pParentParts = this;
        } else {
            p->m_pParentParts = searchParts(joint->m_ParentNo);
        }
        pLast = pLast->m_pNext;
    }
    for (int i = 0; i < m_PartsNum; i++) {
        cParts *p = searchParts(i);
        const JOINT *joint = modelData.getJoint(i);
        if (joint->m_PairNo < 0) {
            p->m_pLinked = p;
        } else {
            p->m_pLinked = searchParts(joint->m_PairNo);
        }
    }
    /* the pose of the data file, at the origin */
    cVec pos = getLocalTranslation();
    *m_pLocalPos = cVec();
    calcParts();
    cParts *p = m_pNext;
    for (int i = 0; i < m_PartsNum; i++) {
        cMatrix inv;
        MtxInverse(inv, p->m_Mtx);
        p->m_InvBasePos.x = inv.m[3][0];
        p->m_InvBasePos.y = inv.m[3][1];
        p->m_InvBasePos.z = inv.m[3][2];
        p = p->m_pNext;
    }
    *m_pLocalPos = pos;
    return 1;
}

void cModel::removeParts() {
    cParts *p = m_pNext;
    while (p) {
        cParts *pNext = p->m_pNext;
        deleteParts(p);
        p = pNext;
    }
    m_pNext = NULL;
}

void cModel::calcParts() {
    if (!(m_ModelFlag & MODEL_NO_CALC)) {
        MtxInitCoord(m_Mtx, *m_pPos, m_Rot, m_Scale, m_RotOrder);
        m_WorldScale = m_Scale;
    }
    if (m_BlendRate > 0.0f) {
        m_ModelFlag |= MODEL_BLEND;
    } else {
        m_ModelFlag &= ~MODEL_BLEND;
    }
    cParts *p = m_pNext;
    for (int i = 0; i < m_PartsNum; i++) {
        Adjust_theta_vec(p->m_Rot);
        if (!flagTest(p->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL)) {
            p->calcLocalMtx();
        }
        if (m_BlendRate > 0.0f && !(p->m_PartsFlag & (1 << cParts::PARTS_NO_BLEND)) && !(m_ModelFlag & MODEL_BLEND_WORLD)) {
            MtxInterpolate(p->m_LocalMtx, p->m_LocalMtx, p->m_BlendMtx, m_BlendRate);
        }
        if (!flagTest(p->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD)) {
            p->calcWorldMtx(m_ModelFlag);
        }
        p = p->m_pNext;
    }
}

void cModel::calcWorldParts() {
    cMatrix mtx;
    if (!(m_ModelFlag & MODEL_BLEND_WORLD)) {
        return;
    }
    if (!(m_ModelFlag & MODEL_NO_CALC)) {
        MtxInitCoord(m_Mtx, *m_pPos, m_Rot, m_Scale, m_RotOrder);
        m_WorldScale = m_Scale;
    }
    cParts *p = m_pNext;
    for (int i = 0; i < m_PartsNum; i++) {
        if (!flagTest(p->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD)) {
            if (m_BlendRate > 0.0f && !(p->m_PartsFlag & (1 << cParts::PARTS_NO_BLEND))) {
                MtxInverse(mtx, p->m_pParentParts->m_Mtx);
                MtxMul(mtx, p->m_Mtx);
                MtxInterpolate(p->m_LocalMtx, p->m_LocalMtx, p->m_BlendMtx, m_BlendRate);
            }
            p->calcWorldMtx(m_ModelFlag);
        }
        p = p->m_pNext;
    }
}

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

/* flag: m_Flag of the first mesh */
static inline void addOtExtra(cModel *model, u32 flag, void *packet, s16 no) {
    if (model->m_OtType == OT_NUM) {
        if (flag & MESH::SORT) {
            OtManager.add(OT_TYPE_2, no, packet);
        } else {
            OtManager.add(OT_TYPE_1, 13, packet);
        }
    } else {
        OtManager.add((eOtType)model->m_OtType, model->m_OtNo, packet);
    }
}

/* flag: m_Flag of the first mesh */
static inline void addOtPacket(cModel *model, u32 flag, void *first, void *last, s16 no) {
    if (model->m_OtType == OT_NUM) {
        if (flag & MESH::SORT) {
            ADD_OT(OT_TYPE_2, no, first, last)
        } else {
            ADD_OT(OT_TYPE_1, 13, first, last)
        }
    } else {
        ADD_OT(model->m_OtType, model->m_OtNo, first, last)
    }
}

void cModel::Trans() {
    int frame = Sys.m_FrameNo & 1;
    if (m_OtType == OT_NUM) {
        m_OtNo = OtManager.getNo(*m_pPos);
    }
    if (isClip()) {
        return;
    }
    if (m_TransFlag & TRANS_LIGHT) {
        selectLight(&World_light_work);
    }
    int offset = m_OtOffset + 50;
    int no = m_OtNo + offset;
    Trans_Extra();
    m_ModelFlag &= ~MODEL_200000;
    MESH *mesh = getMeshPtr(0);
    if (!mesh) {
        return;
    }
    if (!(mesh->m_Flag & MESH::NO_TRANS)) {
        if (m_TransFlag & TRANS_FADE_FAR) {
            int start = m_FadeFar - m_FadeWidth;
            if (no > start) {
                f32 alpha = (1.0f - (f32)(no - start) / m_FadeWidth) * 255.0f;
                m_AlphaFar = toCount(alpha);
            }
            if (no > m_FadeFar) {
                m_AlphaFar = 0;
            }
            if (no <= m_FadeFar - m_FadeWidth) {
                m_AlphaFar = 0xFF;
            }
        } else {
            f32 dest = 255.0f;
            if (no >= m_FadeFar) {
                dest = 0.0f;
            }
            int alpha = m_AlphaFar * 0.8f + dest * (1.0f - 0.8f);
            m_AlphaFar = limitInt(alpha, 0, 0xFF);
            if (m_AlphaFar < 5) {
                m_AlphaFar = 0;
            } else if (m_AlphaFar >= 0xFA) {
                m_AlphaFar = 0xFF;
            }
        }
    }
    bool isFar = no > m_FarMeshNo;
    if (!(mesh->m_Flag & MESH::NO_TRANS) && (m_TransFlag & TRANS_FADE_NEAR) && m_FadeNear > 0.0f) {
        f32 dist = m_OtNo / 10.0f;
        f32 rate = limit2((dist - m_FadeNear) / min(m_FadeNear, 2.0f) + 1.0f, 0.0f, 1.0f);
        m_AlphaNear = (int)(rate * rate * rate * 255.0f);
    }
    if (!bitCk(Sys.m_Flag58c, 3 * 32 + 20)) {
        if (!(mesh->m_Flag & MESH::NO_TRANS) && no < -50) {
            return;
        }
        if (no <= 0) {
            no = 1;
        }
        if (no > m_FadeFar && !bitCk(Sys.m_Flag5e4, 29)) {
            no = m_FadeFar;
            if (!(mesh->m_Flag & MESH::NO_TRANS) && m_AlphaFar == 0) {
                return;
            }
        }
        if (no >= 0x3FF) {
            no = 0x3FE;
        }
        if (bitCk(Sys.m_Flag5e4, 29)) {
            m_AlphaFar = 0xFF;
        }
    } else {
        m_AlphaFar = 0xFF;
        if (no >= 0x3FF) {
            no = 0x3FE;
        }
    }
    cMeshData meshData(mesh->m_pData);
    if (!meshData.isFloat()) {
        Tag_set_scr(no, isFar);
    } else {
        if (!(mesh->m_Flag & MESH::NO_TRANS) && World_light_work.m_Far1 * 10.0f < m_OtNo) {
            return;
        }
        Tag_set_rate(no, isFar);
    }
    for (u8 i = 2; i > 0; i--) {
        if (m_pExtraPacket[i - 1][frame]) {
            addOtExtra(this, getMeshPtr(0)->m_Flag, m_pExtraPacket[i - 1][frame], no);
        }
    }
}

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

void cModel::Tag_set_scr(int no, bool isFar) {
    int frame = Sys.m_FrameNo & 1;
    makeTag();
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        updateMeshPacket(this, mesh);
    }
    setModelRefTag(this, 0x80000000, frame);
    MESH *last = NULL;
    int lastPrg = 0;
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        if (mesh->m_Flag & MESH::NO_DISP) {
            continue;
        }
        if (!(m_ModelFlag & MODEL_NO_FAR_MESH) && isFar != isFlag(mesh->m_pInfo->m_Flag, MESH_INFO::FAR_MESH)) {
            continue;
        }
        if (!(m_ModelFlag & MODEL_NO_MATERIAL)) {
            setMeshMaterial(mesh);
        }
        if (m_ModelFlag & MODEL_EXTRA_TEX) {
            setMeshMaterial2(mesh);
        }
        int prg = getPrgNoScr(mesh);
        setMeshRefTag(mesh, prg | 0x80000000, frame);
        if (lastPrg != prg && last) {
            setMeshRefTag(last, lastPrg, frame);
        }
        last = mesh;
        lastPrg = prg;
        addOtMeshScr(last, no);
    }
    if (last) {
        setMeshRefTag(last, lastPrg, frame);
    }
    addOtScr(no);
}

void cModel::Tag_set_rate(int no, bool isFar) {
    int frame = Sys.m_FrameNo & 1;
    int alpha = max((int)(getAlpha() * 128.0f) - 1, 0);
    if (m_ModelFlag & MODEL_FADE) {
        setTestReg(SCE_GS_SET_TEST(1, 6, alpha, 0, 0, 0, 1, 2), frame);
    } else {
        bool isSort = flagTest(getMeshPtr(0)->m_Flag, 7);
        for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
            if (isSort) {
                setMeshTestReg(mesh, SCE_GS_SET_TEST(1, 6, alpha, 1, 0, 0, 1, 2), frame);
            } else {
                setMeshTestReg(mesh, SCE_GS_SET_TEST(1, 6, alpha, 1, 0, 0, 1, 2), frame);
            }
        }
    }
    makeTagRate();
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        bool isDisp = !(mesh->m_Flag & MESH::NO_DISP);
        if (isDisp) {
            updateMeshPacketSkin(this, mesh);
        }
    }
    setModelRefTag(this, 0x80000000, frame);
    MESH *last = NULL;
    int lastPrg = 0;
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        if (mesh->m_Flag & MESH::NO_DISP) {
            continue;
        }
        if (!(m_ModelFlag & MODEL_NO_FAR_MESH) && isFar != isFlag(mesh->m_pInfo->m_Flag, MESH_INFO::FAR_MESH)) {
            continue;
        }
        if (!(mesh->m_Flag & 0x200000)) {
            f32 dist = World_light_work.m_Far1;
            if (mesh->m_Flag & 0x20000) {
                dist = World_light_work.m_Far4;
            }
            if (mesh->m_Flag & 0x2) {
                dist = World_light_work.m_Far2;
            }
            if (mesh->m_Flag & 0x40000) {
                dist = World_light_work.m_Far3;
            }
            if (!m_Box.isNear(m_Mtx, dist)) {
                continue;
            }
        }
        if (!(m_ModelFlag & MODEL_NO_MATERIAL)) {
            setMeshMaterial(mesh);
        }
        if (m_ModelFlag & MODEL_EXTRA_TEX) {
            setMeshMaterial2(mesh);
        }
        int prg = getPrgNoRate(mesh);
        setMeshRefTag(mesh, prg | 0x80000000, frame);
        if (lastPrg != prg && last) {
            setMeshRefTag(last, lastPrg, frame);
        }
        last = mesh;
        lastPrg = prg;
        addOtPacket(this, last->m_Flag, &last->m_Gs[frame], &last->m_Gs[frame].last, no);
    }
    if (last) {
        setMeshRefTag(last, lastPrg, frame);
    }
    addOtRate(no);
    if (m_ModelFlag & MODEL_FADE) {
        /* The lists are drawn from the last packet to the first: first the meshes only into the depth buffer,
           then the model itself, so that it does not show through itself. This one: the colours count again */
        PACKET_TAG *p = (PACKET_TAG *)Gp_alloc(sizeof(PACKET_TAG) * 3);
        {
            PACKET_TAG *top = p;
            p->set(2, VIF1_FLUSH, VIF1_DIRECT | 2);
            p++;
            p->set(SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD, 0);
            p++;
            ((PACKET_REG *)p)->set(SCE_GS_SET_FRAME(0x70, DisplayW() / 64, 0, 0), SCE_GS_FRAME_1);
            p++;
            addOtExtra(this, getMeshPtr(0)->m_Flag, top, no);
        }
        for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
            if (mesh->m_Flag & MESH::NO_DISP) {
                continue;
            }
            if (!(m_ModelFlag & MODEL_NO_FAR_MESH) && isFar != isFlag(mesh->m_pInfo->m_Flag, MESH_INFO::FAR_MESH)) {
                continue;
            }
            addOtMeshFade(mesh, no);
        }
        /* no colours, and the matrices for the meshes above */
        {
            s16 otNo = no;
            p = (PACKET_TAG *)Gp_alloc(sizeof(PACKET_TAG) * 9);
            PACKET_TAG *top = p;
            p->set(DMA_TAG_CNT | 5, VIF1_FLUSH, VIF1_DIRECT | 5);
            p++;
            p->set(SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD, 0);
            p++;
            ((PACKET_REG *)p)->set(SCE_GS_SET_FRAME(0x70, DisplayW() / 64, 0, 0xFFFFFFFF), SCE_GS_FRAME_1);
            p++;
            ((PACKET_REG *)p)->set(SCE_GS_SET_TEX1(0, 0, 1, 5, 1, 0, -200), SCE_GS_TEX1_1);
            p++;
            ((PACKET_REG *)p)->set(SCE_GS_SET_TEST(1, 6, 0x7F, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
            p++;
            ((PACKET_REG *)p)->set(SCE_GS_SET_ALPHA(0, 1, 0, 1, 128), SCE_GS_ALPHA_1);
            p++;
            p->set(dmaRef(m_pSkinPacket[frame], getSkinPacketQwc(m_PartsNum)), VIF1_NOP, VIF1_NOP);
            p++;
            p->set(dmaRef(m_pMtxPacket[frame], 21), VIF1_NOP, VIF1_NOP);
            p++;
            p->set(0, VIF1_NOP, VIF1_NOP);
            addOtPacket(this, getMeshPtr(0)->m_Flag, top, p, otNo);
        }
    }
}

bool cModel::isClip() const {
    if ((Sys.m_StopFlag2 & 0x800000) || (m_ModelFlag & MODEL_NO_CLIP_OUT)) {
        return true;
    }
    if (m_ModelFlag & MODEL_CLIP_OFF) {
        return false;
    }
    return !m_Box.isInView(m_Mtx);
}

void cModel::setMeshMaterial(MESH *pMesh) {
    int func = 0;
    if ((pMesh->m_Flag & MESH::HIGHLIGHT) && getAlpha() == 1.0f) {
        func = 3;
    }
    if ((pMesh->m_Flag & MESH::ENV_MAP) && Sys.m_pEnv) {
        pMesh->setTexture(field_0x2c4, (const void *)Sys.m_pEnv, func);
    } else if (m_TransFlag & TRANS_TEX_EXCHANGE) {
        pMesh->setTexture(field_0x2c4, m_TexExchange, func);
    } else {
        pMesh->setTexture(field_0x2c4, (const u8 *)NULL, func);
    }
}

void cModel::setMeshMaterial2(MESH *pMesh) {
    if ((pMesh->m_pInfo->m_Flag & MESH_INFO::EXTRA_ENV_MAP) && Sys.m_pEnv) {
        pMesh->setTexture(field_0x2c4, (const void *)Sys.m_pEnv, 0);
    } else {
        pMesh->setExtraTexture(field_0x2c4);
    }
}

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

/* the packet for the vector unit at p */
#define VU_PACKET(p) ((MESH::VU_PACKET *)(p))

void cModel::addOtMeshFade(MESH *pMesh, s16 no) {
    int frame = Sys.m_FrameNo & 1;
    int prg = (m_ModelFlag & MODEL_2000) ? 0x14 : 2;
    setModelRefTag(this, prg, frame);
    PACKET_TAG *p = (PACKET_TAG *)Gp_alloc(sizeof(PACKET_TAG) * 5 + sizeof(MESH::VU_PACKET));
    PACKET_TAG *top = p;
    if (!p) {
        return;
    }
    p->set(DMA_TAG_CNT | 13, VIF1_NOP, VIF1_NOP);
    p++;
    VU_PACKET(p)->vif[2] = VIF1_STCYCL | VIF1_CYCLE(4, 4);
    VU_PACKET(p)->vif[3] = VIF1_UNPACK_V4_32 | 12 << 16 | 200;
    VU_PACKET(p)->vif[0] = VIF1_NOP;
    VU_PACKET(p)->vif[1] = VIF1_NOP;
    VU_PACKET(p)->mtx[0] = V1110;
    VU_PACKET(p)->mtx[1] = V0000;
    VU_PACKET(p)->mtx[2] = V0000;
    VU_PACKET(p)->mtx[3] = V0001;
    VU_PACKET(p)->texMtx[0] = V0001;
    VU_PACKET(p)->texMtx[1] = V0001;
    VU_PACKET(p)->texMtx[2] = V0001;
    VU_PACKET(p)->texMtx[3] = V1111;
    VU_PACKET(p)->mtx[1][3] = 255.0f;
    sceVu0CopyMatrix(VU_PACKET(p)->clipMtx, ScreenMtx.m);
    sceVu0UnitMatrix(VU_PACKET(p)->clipMtx);
    sceVu0FVECTOR scroll = {pMesh->m_ScrollU, pMesh->m_ScrollV, 0.0f, 1.0f};
    VU_PACKET(p)->clipMtx[3] = scroll;
    p = (PACKET_TAG *)(VU_PACKET(p) + 1);
    PACKET_TAG *prgTag = p;
    p->set(DMA_TAG_CNT, VIF1_NOP, VIF1_NOP);
    p++;
    PACKET_TAG *startTag = p;
    p->set(DMA_TAG_CNT, VIF1_NOP, VIF1_NOP);
    p++;
    MESH::GS_PACKET *gs = &pMesh->m_Gs[frame];
    p->set(gs->tex.dma, VIF1_NOP, VIF1_NOP);
    p++;
    p->set(0, VIF1_NOP, VIF1_NOP);
    setRefTag(&prgTag->dma, &startTag->dma, prg);
    addOtPacket(this, pMesh->m_Flag, top, p, no);
}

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

int cModel::getPrgNoRate(MESH *pMesh) {
    int no = (m_ModelFlag & MODEL_2000) ? 0x14 : 2;
    if ((pMesh->m_Flag & MESH::HIGHLIGHT) && getAlpha() == 1.0f) {
        no = 0x1E;
    }
    if ((pMesh->m_Flag & MESH::ENV_MAP) && Sys.m_pEnv) {
        no = 0x20;
    }
    return no;
}

int cModel::getPrgNoScr(MESH *pMesh) {
    if (m_PrgNo != PRG_AUTO) {
        return m_PrgNo;
    }
    int no = !(pMesh->m_Flag & MESH::VERTEX_16) ? 0xA : 0xE;
    if (m_ModelFlag & MODEL_2000) {
        no = 0x14;
    }
    if ((pMesh->m_Flag & MESH::HIGHLIGHT) && getAlpha() == 1.0f) {
        no = 0x1E;
    }
    if ((pMesh->m_pInfo->m_Flag & MESH_INFO::EXTRA_ENV_MAP) && Sys.m_pEnv) {
        no = 0x22;
    }
    return no;
}

int cModel::makePacketRate() {
    int frame = 0;
    int num = getPartsNum();
    u32 size = sizeof(PACKET) * 2 + sizeof(MTX_PACKET) * 2;
    size += getSkinPacketQwc(num) * 16 * 2;
    size += getPartsNum() * sizeof(cParts *);
    u8 *p = (u8 *)allocFrom(size, 64, m_pHeap);
    if (!p) {
        return 0;
    }
    m_pPacketMem = p;
    m_pPacket[0] = (PACKET *)p;
    p += sizeof(PACKET);
    m_pPacket[1] = (PACKET *)p;
    p += sizeof(PACKET);
    m_pMtxPacket[0] = (MTX_PACKET *)p;
    p += sizeof(MTX_PACKET);
    m_pMtxPacket[1] = (MTX_PACKET *)p;
    p += sizeof(MTX_PACKET);
    m_pSkinPacket[0] = (SKIN_PACKET *)p;
    p += getSkinPacketQwc(num) * 16;
    m_pSkinPacket[1] = (SKIN_PACKET *)p;
    p += getSkinPacketQwc(num) * 16;
    m_ppParts = (cParts **)p;
    cParts *parts = m_pNext;
    int i = 0;
    do {
        if (i >= m_PartsNum) {
            break;
        }
        m_ppParts[i] = parts;
        parts = parts->m_pNext;
        i++;
    } while (parts);
    do {
        PACKET *packet = m_pPacket[frame];
        MTX_PACKET *mtx = m_pMtxPacket[frame];
        if (!packet || !mtx) {
            return 0;
        }
        packet->m_Mtx.dma = DMA_ADDR(mtx) | DMA_TAG_REF | 21;
        packet->m_Mtx.vif[0] = VIF1_NOP;
        packet->m_Mtx.vif[1] = VIF1_NOP;
        mtx->vif[0] = VIF1_NOP;
        mtx->vif[1] = VIF1_NOP;
        mtx->vif[2] = VIF1_STCYCL | VIF1_CYCLE(4, 4);
        mtx->vif[3] = VIF1_UNPACK_V4_32 | 20 << 16 | 192;
        packet->m_Direct.dma = DMA_TAG_CNT | 2;
        packet->m_Direct.vif[0] = VIF1_FLUSH;
        packet->m_Direct.vif[1] = VIF1_DIRECT | 2;
        packet->m_Gif = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
        packet->m_GifRegs[0] = SCE_GIF_PACKED_AD;
        packet->m_GifRegs[1] = 0;
        packet->m_FogCol = SCE_GS_SET_FOGCOL(World_light_work.m_R1, World_light_work.m_G1, World_light_work.m_B1);
        packet->m_FogColAddr = SCE_GS_FOGCOL;
        if (!m_pSkinPacket[frame]) {
            return 0;
        }
        m_pSkinPacket[frame]->vif[0] = VIF1_NOP;
        m_pSkinPacket[frame]->vif[1] = VIF1_NOP;
        m_pSkinPacket[frame]->vif[2] = VIF1_STCYCL | VIF1_CYCLE(4, 4);
        m_pSkinPacket[frame]->vif[3] = vif1Unpack(VIF1_UNPACK_V4_32, getSkinQwc(num));
        packet->m_Skin.dma = dmaRef(m_pSkinPacket[frame], getSkinPacketQwc(num));
        packet->m_Skin.vif[0] = VIF1_NOP;
        packet->m_Skin.vif[1] = VIF1_NOP;
        packet->m_Prg[0].dma = DMA_TAG_CNT;
        packet->m_Prg[0].vif[0] = VIF1_NOP;
        packet->m_Prg[0].vif[1] = VIF1_NOP;
        packet->m_Prg[1].dma = DMA_TAG_CNT;
        packet->m_Prg[1].vif[0] = VIF1_NOP;
        packet->m_Prg[1].vif[1] = VIF1_NOP;
        setModelRefTag(this, 2, frame);
        for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
            setMeshRefTag(mesh, 0x80000002, frame);
        }
        packet->m_Last.dma = DMA_TAG_END;
        packet->m_Last.vif[0] = VIF1_NOP;
        packet->m_Last.vif[1] = VIF1_FLUSH;
    } while (++frame != 2);
    return 1;
}

int cModel::makePacketScr() {
    int frame = 0;
    u32 size = sizeof(PACKET) * 2 + sizeof(MTX_PACKET) * 2 + m_PartsNum * sizeof(cParts *);
    u8 *p = (u8 *)allocFrom(size, 64, m_pHeap);
    if (!p) {
        return 0;
    }
    m_pPacketMem = p;
    m_pPacket[0] = (PACKET *)p;
    p += sizeof(PACKET);
    m_pPacket[1] = (PACKET *)p;
    p += sizeof(PACKET);
    m_pMtxPacket[0] = (MTX_PACKET *)p;
    p += sizeof(MTX_PACKET);
    m_pMtxPacket[1] = (MTX_PACKET *)p;
    p += sizeof(MTX_PACKET);
    m_ppParts = (cParts **)p;
    cParts *parts = m_pNext;
    int i = 0;
    do {
        if (i >= m_PartsNum) {
            break;
        }
        m_ppParts[i] = parts;
        parts = parts->m_pNext;
        i++;
    } while (parts);
    do {
        PACKET *packet = m_pPacket[frame];
        MTX_PACKET *mtx = m_pMtxPacket[frame];
        if (!packet || !mtx) {
            return 0;
        }
        packet->m_Mtx.dma = DMA_ADDR(mtx) | DMA_TAG_REF | 21;
        packet->m_Mtx.vif[0] = VIF1_NOP;
        packet->m_Mtx.vif[1] = VIF1_NOP;
        mtx->vif[0] = VIF1_NOP;
        mtx->vif[1] = VIF1_NOP;
        mtx->vif[2] = VIF1_STCYCL | VIF1_CYCLE(4, 4);
        mtx->vif[3] = VIF1_UNPACK_V4_32 | 20 << 16;
        packet->m_Direct.dma = DMA_TAG_CNT | 2;
        packet->m_Direct.vif[0] = VIF1_FLUSH;
        packet->m_Direct.vif[1] = VIF1_DIRECT | 2;
        packet->m_Gif = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
        packet->m_GifRegs[0] = SCE_GIF_PACKED_AD;
        packet->m_GifRegs[1] = 0;
        packet->m_FogCol = SCE_GS_SET_FOGCOL(World_light_work.m_R1, World_light_work.m_G1, World_light_work.m_B1);
        packet->m_FogColAddr = SCE_GS_FOGCOL;
        packet->m_Skin.dma = DMA_TAG_CNT;
        packet->m_Skin.vif[0] = VIF1_NOP;
        packet->m_Skin.vif[1] = VIF1_NOP;
        packet->m_Prg[0].dma = DMA_TAG_CNT;
        packet->m_Prg[0].vif[0] = VIF1_NOP;
        packet->m_Prg[0].vif[1] = VIF1_NOP;
        packet->m_Prg[1].dma = DMA_TAG_CNT;
        packet->m_Prg[1].vif[0] = VIF1_NOP;
        packet->m_Prg[1].vif[1] = VIF1_NOP;
        setModelRefTag(this, 4, frame);
        for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
            setMeshRefTag(mesh, 0x80000004, frame);
        }
        packet->m_Last.dma = DMA_TAG_END;
        packet->m_Last.vif[0] = VIF1_NOP;
        packet->m_Last.vif[1] = VIF1_FLUSH;
    } while (++frame != 2);
    return 1;
}

void cModel::addOtRate(s16 no) {
    int frame = Sys.m_FrameNo & 1;
    u32 flag = getMeshPtr(0)->m_Flag;
    PACKET *packet = m_pPacket[frame];
    void *last = &packet->m_Last;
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
            ADD_OT(OT_TYPE_2, no, packet, &packet->m_Last)
        } else {
            ADD_OT(OT_TYPE_1, 13, packet, &packet->m_Last)
        }
    } else {
        ADD_OT(m_OtType, m_OtNo, packet, &packet->m_Last)
    }
}

void cModel::makeTagRate() {
    int frame = Sys.m_FrameNo & 1;
    MTX_PACKET *packet = m_pMtxPacket[frame];
    sceVu0CopyMatrix(packet->m_ClipMtx, CamWork()->m_ScreenMtx);
    sceVu0UnitMatrix(packet->m_ScreenMtx);
    sceVu0CopyMatrix(packet->m_CamClipMtx, CamWork()->m_ClipMtxWide);
    if (m_ModelFlag & MODEL_2000) {
        sceVu0CopyMatrix(packet->m_CamClipMtx, CamClipMtx);
    }
    if (m_ModelFlag & MODEL_80000) {
        cMatrix view;
        sceVu0FVECTOR eye;
        sceVu0FVECTOR dir;
        sceVu0FVECTOR up;
        eye[0] = 0.0f;
        eye[1] = 0.0f;
        eye[2] = 50.0f;
        eye[3] = 1.0f;
        dir[0] = 0.0f;
        dir[1] = 0.0f;
        dir[2] = -1.0f;
        dir[3] = 1.0f;
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
        up[3] = 1.0f;
        sceVu0CameraMatrix(view.m, eye, dir, up);
        cMatrix proj;
        sceVu0ViewScreenMatrix(proj.m, calcScreenDist(CamWork()->m_Fov), (f32)DISPLAY_W / 640.0f, DISPLAY_SCALE_Y, m_RotAdd.x + 2048.0f, m_RotAdd.y + 2048.0f, 1.0f, 65535.0f, 0.1f, 600.0f);
        proj.m[0][0] = -proj.m[0][0];
        proj.m[1][1] = -proj.m[1][1];
        cMatrix mtx;
        MtxMultiply(mtx, proj, view);
        sceVu0CopyMatrix(packet->m_ClipMtx, mtx);
        cMatrix clip;
        cMatrix screen;
        cMatrix cam;
        MtxCopy(cam, view);
        f32 dist = tanf(CamWork()->m_Fov * PI / 360.0f);
        f32 scaleY = DISPLAY_SCALE_Y;
        f32 scaleX = (f32)DISPLAY_W / 640.0f;
        dist = DISPLAY_HF / scaleY * 0.5f / dist;
        f32 w = 160.0f / dist;
        calcFrustum(clip, w, w, 0.1f, 600.0f);
        MtxMul(clip, cam);
        sceVu0InversMatrix(screen, clip);
        sceVu0UnitMatrix(screen);
        screen.m[0][0] = dist * scaleX * w / 0.1f;
        screen.m[1][1] = dist * scaleY * w / 0.1f;
        screen.m[2][2] = -32767.0f;
        screen.m[3][2] = 32768.0f;
        screen.m[3][0] = 2048.0f;
        screen.m[3][1] = 2048.0f;
        screen.m[3][3] = 1.0f;
        vu0MulMatrix(packet->m_CamClipMtx, clip, m_Mtx);
        sceVu0CopyMatrix(packet->m_ScreenMtx, screen);
    }
    if (m_ModelFlag & MODEL_1000000) {
        cMatrix view;
        sceVu0FVECTOR eye;
        sceVu0FVECTOR dir;
        sceVu0FVECTOR up;
        eye[0] = 0.0f;
        eye[1] = 0.0f;
        eye[2] = 145.0f;
        eye[3] = 1.0f;
        dir[0] = 0.0f;
        dir[1] = 0.0f;
        dir[2] = -1.0f;
        dir[3] = 1.0f;
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
        up[3] = 1.0f;
        sceVu0CameraMatrix(view.m, eye, dir, up);
        cMatrix proj;
        sceVu0ViewScreenMatrix(proj.m, calcScreenDist(CamWork()->m_Fov), (f32)DISPLAY_W / 640.0f, DISPLAY_SCALE_Y, m_RotAdd.x + 2048.0f, m_RotAdd.y + 2048.0f, 1.0f, 65535.0f, 0.1f, 600.0f);
        proj.m[0][0] = -proj.m[0][0];
        proj.m[1][1] = -proj.m[1][1];
        cMatrix mtx;
        MtxMultiply(mtx, proj, view);
        sceVu0CopyMatrix(packet->m_ClipMtx, mtx);
        vu0MulMatrix(packet->m_ClipMtx, m_LocalMtx, packet->m_ClipMtx);
        vu0MulMatrix(packet->m_ClipMtx, packet->m_ClipMtx, m_Mtx);
        cMatrix clip;
        cMatrix screen;
        cMatrix cam;
        MtxCopy(cam, view);
        f32 dist = tanf(CamWork()->m_Fov * PI / 360.0f);
        f32 scaleY = DISPLAY_SCALE_Y;
        f32 scaleX = (f32)DISPLAY_W / 640.0f;
        dist = DISPLAY_HF / scaleY * 0.5f / dist;
        f32 w = 160.0f / dist;
        calcFrustum(clip, w, w, 0.1f, 600.0f);
        MtxMul(clip, cam);
        sceVu0InversMatrix(screen, clip);
        sceVu0UnitMatrix(screen);
        screen.m[0][0] = dist * scaleX * w / 0.1f;
        screen.m[1][1] = dist * scaleY * w / 0.1f;
        screen.m[2][2] = -32767.0f;
        screen.m[3][2] = 32768.0f;
        screen.m[3][0] = 2048.0f;
        screen.m[3][1] = 2048.0f;
        screen.m[3][3] = 1.0f;
        vu0MulMatrix(packet->m_CamClipMtx, clip, m_Mtx);
        sceVu0CopyMatrix(packet->m_ScreenMtx, screen);
    }
    int i = 0;
    int num = getPartsNum();
    cParts *first = getParts(0);
    cParts *parts = first;
    do {
        parts->getSkinMtx(*(cMatrix *)m_pSkinPacket[frame]->m_Mtx[i]);
        parts = parts->m_pNext;
        i++;
    } while (--num);
}

void cModel::makeTag() {
    MTX_PACKET *packet = m_pMtxPacket[Sys.m_FrameNo & 1];
    if (!(getMeshPtr(0)->m_pInfo->m_Flag & MESH_INFO::EXTRA_ENV_MAP)) {
        vu0MulMatrix(packet->m_ClipMtx, CamWork()->m_ScreenMtx, m_Mtx);
        vu0MulMatrix(packet->m_CamClipMtx, CamClipMtx, m_Mtx);
        sceVu0CopyMatrix(packet->m_ScreenMtx, ScreenMtx);
    } else {
        sceVu0CopyMatrix(packet->m_ClipMtx, CamWork()->m_ScreenMtx);
        sceVu0CopyMatrix(packet->m_CamClipMtx, CamClipMtx);
        sceVu0CopyMatrix(packet->m_ScreenMtx, ScreenMtx);
    }
    sceVu0UnitMatrix(packet->m_TexMtx);
    if (m_ModelFlag & MODEL_80000) {
        cMatrix view;
        sceVu0FVECTOR eye;
        sceVu0FVECTOR dir;
        sceVu0FVECTOR up;
        eye[0] = 0.0f;
        eye[1] = 0.0f;
        eye[2] = 50.0f;
        eye[3] = 1.0f;
        dir[0] = 0.0f;
        dir[1] = 0.0f;
        dir[2] = -1.0f;
        dir[3] = 1.0f;
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
        up[3] = 1.0f;
        sceVu0CameraMatrix(view.m, eye, dir, up);
        cMatrix proj;
        sceVu0ViewScreenMatrix(proj.m, calcScreenDist(CamWork()->m_Fov), (f32)DISPLAY_W / 640.0f, DISPLAY_SCALE_Y, m_RotAdd.x + 2048.0f, m_RotAdd.y + 2048.0f, 1.0f, 65535.0f, 0.1f, 600.0f);
        proj.m[0][0] = -proj.m[0][0];
        proj.m[1][1] = -proj.m[1][1];
        cMatrix mtx;
        MtxMultiply(mtx, proj, view);
        sceVu0CopyMatrix(packet->m_ClipMtx, mtx);
        vu0MulMatrix(packet->m_ClipMtx, packet->m_ClipMtx, m_Mtx);
        cMatrix clip;
        cMatrix screen;
        cMatrix cam;
        MtxCopy(cam, view);
        f32 dist = tanf(CamWork()->m_Fov * PI / 360.0f);
        f32 scaleY = DISPLAY_SCALE_Y;
        f32 scaleX = (f32)DISPLAY_W / 640.0f;
        dist = DISPLAY_HF / scaleY * 0.5f / dist;
        f32 w = 160.0f / dist;
        calcFrustum(clip, w, w, 0.1f, 600.0f);
        MtxMul(clip, cam);
        sceVu0InversMatrix(screen, clip);
        sceVu0UnitMatrix(screen);
        screen.m[0][0] = dist * scaleX * w / 0.1f;
        screen.m[1][1] = dist * scaleY * w / 0.1f;
        screen.m[2][2] = -32767.0f;
        screen.m[3][2] = 32768.0f;
        screen.m[3][0] = 2048.0f;
        screen.m[3][1] = 2048.0f;
        screen.m[3][3] = 1.0f;
        vu0MulMatrix(packet->m_CamClipMtx, clip, m_Mtx);
        sceVu0CopyMatrix(packet->m_ScreenMtx, screen);
    }
}

void cModel::setAlphaReg(u64 alpha, int context) {
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        setMeshAlphaReg(mesh, alpha, context);
    }
}

void cModel::setTestReg(u64 test, int context) {
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        setMeshTestReg(mesh, test, context);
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

void cModel::selectLight(cWorldLight *pWork) {
    if (m_ModelFlag & MODEL_NO_CLIP_OUT) {
        return;
    }
    for (int i = 0; i < 3; i++) {
        m_LightNo[i] = 0xFF;
    }
    int num = pWork->getLightNum();
    f32 powers[3] = {0.0f, 0.0f, 0.0f};
    cVec poses[3];
    f32 minPower = -1.0f;
    LIGHT_DATA_TBL *highlight = NULL;
    LIGHT_ANIM *highlightAnim = NULL;
    f32 highlightPower = -1.0f;
    LIGHT_DATA_TBL *shadow = NULL;
    LIGHT_ANIM *shadowAnim = NULL;
    f32 shadowPower = -1.0f;
    int minNo = 0;
    for (int i = 0; i < num; i++) {
        LIGHT_DATA_TBL *light = pWork->getLight(i);
        if (light->m_Type == LIGHT_DATA_TBL::TYPE_NONE) {
            break;
        }
        if (!light->field_0x4c[1] && light->field_0x4c[0] != m_LightAreaNo) {
            continue;
        }
        if (!(light->m_Flag & LIGHT_DATA_TBL::FLAG_PARTS)) {
            if (!(light->m_Flag & m_IdFlag)) {
                continue;
            }
        } else if (light->m_pObj != this) {
            continue;
        }
        cVec pos(light->m_Pos);
        if (light->m_Flag & LIGHT_DATA_TBL::FLAG_OFFSET) {
            cParts *parts = getParts(0);
            if (light->m_Flag & LIGHT_DATA_TBL::FLAG_CAMERA) {
                cVec rot(pCamWork->m_Rot);
                cVec trans(parts ? (const cVec &)parts->getWorldTranslation() : *(const cVec *)V0001);
                MtxInitRotVec(LightCameraMtx, rot, 0);
                pos *= LightCameraMtx;
                vu0AddVectorXYZ(pos.v, trans.v);
            } else {
                pos *= parts->m_Mtx;
            }
        }
        f32 power = 0.0f;
        switch (light->m_Type) {
        case LIGHT_DATA_TBL::TYPE_DIR:
        case LIGHT_DATA_TBL::TYPE_POINT: {
            f32 sq = (*m_pPos - pos).magnitudeSq();
            power = 1.0f / (light->field_0x40 * sq + light->field_0x44 * fpuSqrt(sq)) + light->field_0x48;
            break;
        }
        case LIGHT_DATA_TBL::TYPE_SUN:
            power = FLT_MAX;
            break;
        case LIGHT_DATA_TBL::TYPE_OFF:
            break;
        default:
            power = 0.0f;
            break;
        }
        if (light->m_Flag & LIGHT_DATA_TBL::FLAG_ALWAYS) {
            power = FLT_MAX;
        }
        if (isFlag(light->m_Flag, LIGHT_DATA_TBL::FLAG_HIGHLIGHT) == true) {
            if ((m_TransFlag & TRANS_HIGHLIGHT) && highlightPower < power) {
                highlightPower = power;
                pWork->m_HighlightDir = pos;
                highlight = light;
                if (isFlag(light->m_Flag, LIGHT_DATA_TBL::FLAG_ANIM)) {
                    highlightAnim = pWork->getAnim(i);
                }
            }
        } else if (isFlag(light->m_Flag, LIGHT_DATA_TBL::FLAG_SHADOW) == true) {
            if (shadowPower < power) {
                shadowPower = power;
                pWork->m_ShadowDir = pos;
                shadow = light;
                if (isFlag(light->m_Flag, LIGHT_DATA_TBL::FLAG_ANIM)) {
                    shadowAnim = pWork->getAnim(i);
                }
            }
        } else if (minPower < power) {
            powers[minNo] = power;
            m_LightNo[minNo] = i;
            poses[minNo] = pos;
            minPower = power;
            for (int j = 0; j < 3; j++) {
                if (m_LightNo[j] == 0xFF || powers[j] < minPower) {
                    minPower = powers[j];
                    minNo = j;
                }
            }
        }
    }
    int count = 0;
    for (int i = 0; i < 3; i++) {
        if (m_LightNo[i] != 0xFF) {
            LIGHT_DATA_TBL *light = pWork->getLight(m_LightNo[i]);
            LIGHT_ANIM *anim = NULL;
            if (isFlag(light->m_Flag, LIGHT_DATA_TBL::FLAG_ANIM)) {
                anim = pWork->getAnim(m_LightNo[i]);
            }
            calcLight(light, anim, poses[i], powers[i], pWork->m_LightDir[count], pWork->m_LightColor[count], pWork);
            count++;
        }
    }
    for (int i = count; i < 3; i++) {
        pWork->m_LightColor[i].set(0.0f, 0.0f, 0.0f);
    }
    if (m_TransFlag & TRANS_HIGHLIGHT) {
        if (highlight) {
            calcLight(highlight, highlightAnim, pWork->m_HighlightDir, highlightPower, pWork->m_HighlightDir, pWork->m_HighlightColor, pWork);
        } else {
            f32 maxPower = -1.0f;
            int maxNo = 0;
            for (int i = 0; i < 3; i++) {
                if (maxPower < powers[i]) {
                    maxPower = powers[i];
                    maxNo = i;
                }
            }
            if (m_LightNo[maxNo] != 0xFF) {
                highlightAnim = pWork->getAnim(m_LightNo[maxNo]);
            }
            calcLight(pWork->getLight(m_LightNo[maxNo]), highlightAnim, poses[maxNo], powers[maxNo], pWork->m_HighlightDir, pWork->m_HighlightColor, pWork);
        }
    }
    if (shadow) {
        calcLight(shadow, shadowAnim, pWork->m_ShadowDir, shadowPower, pWork->m_ShadowDir, pWork->m_ShadowColor, pWork);
    } else {
        pWork->m_ShadowDir.set(-0.16f, -0.95f, -0.26f);
        pWork->m_ShadowColor.set(0.5f, 0.5f, 0.5f, 1.0f);
    }
}

void cModel::calcLight(const LIGHT_DATA_TBL *pLight, const LIGHT_ANIM *pAnim, const cVec &pos, f32 power, cVec &dir, cVec &color, cWorldLight *pWork) {
    cVec dark(*(const cVec *)V0001);
    if (pLight->m_Flag & LIGHT_DATA_TBL::FLAG_ANIM) {
        f32 rate = 0.0f;
        if (pAnim->field_0x0c != 0.0f) {
            rate = (capVu0Sin(pAnim->m_Turn * (1.0f / 256.0f) * (2.0f * PI) - PI) * 0.5f + 0.5f) * pAnim->field_0x0c;
        }
        dark.set(rate, rate, rate);
    }
    switch (pLight->m_Type) {
    case LIGHT_DATA_TBL::TYPE_DIR:
        dir = pLight->m_Dir;
        color = (pLight->m_Color - dark) * limit2(power, 0.0f, 1.0f);
        break;
    case LIGHT_DATA_TBL::TYPE_POINT: {
        cVec center;
        if (pLight->m_Flag & LIGHT_DATA_TBL::FLAG_CAMERA) {
            if (getParts(0)) {
                center = getParts(0)->getWorldTranslation();
            }
        } else {
            center = *m_pPos;
        }
        dir = (center - pos).normalize();
        color = (pLight->m_Color - dark) * limit2(power, 0.0f, 1.0f);
        break;
    }
    case LIGHT_DATA_TBL::TYPE_SUN:
        dir = pLight->m_Dir;
        color = pLight->m_Color - dark;
        break;
    default:
        dir = V0001;
        color = V0001;
        break;
    }
    if (pLight->m_Flag & LIGHT_DATA_TBL::FLAG_AREA) {
        f32 rate = pWork->getAreaRate(m_LightAreaNo);
        color.x *= rate;
        color.y *= rate;
        color.z *= rate;
    }
}

void cModel::Trans_Extra() {
}

void cModel::ScrollTexture(f32 speed) {
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        mesh->scrollTexture(speed);
    }
}
