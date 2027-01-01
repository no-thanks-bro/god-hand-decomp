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

/* pHeap: 0 = the default heap. GUESS: the name */
inline void *allocFrom(u32 size, u32 align, cHeap *pHeap) {
    if (pHeap) {
        return _MemoryAlloc(size, align, *pHeap);
    }
    return _MemoryAlloc(size, align, *MemDefalutHeapPtr);
}

cModel::cModel() : m_Color(1.0f, 1.0f, 1.0f), m_ModelFlag(0), m_pMesh(0) {
    m_OtType = OT_NUM;
    m_TexType = cVram::TYPE_3;
    m_MeshNum = 0;
    m_PartsNum = 0;
    m_OtOffset = 0;
    m_TransFlag = 0;
    m_IKFlag = 0;
    m_pPacket[0] = 0;
    m_pPacket[1] = 0;
    m_pMtxPacket[0] = 0;
    m_pMtxPacket[1] = 0;
    m_pSkinPacket[0] = 0;
    m_pSkinPacket[1] = 0;
    m_pPacketMem = 0;
    m_pHeap = 0;
    m_pMeshBuf = 0;
    for (u8 i = 2; i > 0; i--) {
        m_pExtraPacket[i - 1][0] = 0;
        m_pExtraPacket[i - 1][1] = 0;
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
    m_FogType = FOG_TYPE_ROOM;
}

cModel::~cModel() {
    if (m_pPacketMem) {
        cHeap::owner(m_pPacketMem)->free(m_pPacketMem);
    }
    removeMesh();
    removeParts();
}

int cModel::setupModel(const SCR_HEADER *pData, u32 tex, bool unused, bool isArchive) {
    m_pPos->set(0.0f, 0.0f, 0.0f);
    bitOff(Sys.m_Flag584, cSys::FLAG584_ERR_PARTS);
    bitOff(Sys.m_Flag584, cSys::FLAG584_ERR_MESH);
    bitOff(Sys.m_Flag584, cSys::FLAG584_ERR_PACKET);
    m_TexType = cVram::TYPE_ALPHA;
    if (!pData) {
        return 0;
    }
    u32 flag = isArchive == true ? MESH::TEX_ARCHIVE : 0;
    m_pScrHeader = pData;
    m_TexFile = tex;
    if (!flag && ((const char *)tex)[0] == 'T' && ((const char *)tex)[2] == '3') {
        flag = ((const int *)tex)[3] ? MESH::TEX_ONE : MESH::TEX_PACKED;
    }
    for (int i = 0; i < pData->m_MeshNum; i++) {
        const MESH_INFO *pInfo = pData->getMesh(i);
        const MESH_DATA *meshData = (const MESH_DATA *)(pInfo->m_Offset + (u32)pInfo);
        if (i == 0) {
            removeMesh();
            removeParts();
            if (!createParts((const MODEL_DATA *)meshData)) {
                bitOn(Sys.m_Flag584, cSys::FLAG584_ERR_PARTS);
                return 0;
            }
        }
        MESH *pMesh = newMesh();
        if (!pMesh) {
            bitOn(Sys.m_Flag584, cSys::FLAG584_ERR_MESH);
            return 0;
        }
        cBoundingBox box;
        if (!pMesh->setup(meshData, (const void *)tex, flag | 0x1080, unused, &box, m_pHeap)) {
            bitOn(Sys.m_Flag584, cSys::FLAG584_ERR_PACKET);
            return 0;
        }
        pMesh->m_pInfo = (MESH_INFO *)pInfo;
        if (pInfo->m_Highlight) {
            pMesh->m_Flag |= MESH::HIGHLIGHT;
            m_TransFlag |= TRANS_HIGHLIGHT;
        }
        if (pInfo->m_Flag & MESH_INFO::ENV_MAP) {
            pMesh->m_Flag |= MESH::ENV_MAP;
        }
        pMesh->m_Layer = pInfo->m_LayerNo;
        if (isFlag(pInfo->m_Flag, MESH_INFO::NO_LIGHT)) {
            pMesh->m_Flag |= MESH::NO_LIGHT;
        }
        if (flagTest(pInfo->m_Flag, MESH_INFO::BIT_SCR_LIGHT)) {
            pMesh->m_Flag2 |= MESH::SCR_LIGHT;
        }
        addMesh(pMesh, box);
    }
    int isFar = 0;
    for (MESH *pMesh = getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
        if (pMesh->m_pInfo->m_Flag & MESH_INFO::FAR_MESH) {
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
    for (MESH *pMesh = getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
        if (flagTest(pMesh->m_pInfo->m_Flag, MESH_INFO::BIT_NO_DISP)) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
    }
    return 1;
}

int cModel::setTextureExchange(const u32 *pTex, const void *pExchange, int no) {
    const TEX_EXCHANGE *pData = (const TEX_EXCHANGE *)pExchange;
    if (!pTex || !pData) {
        return 0;
    }
    if (pData->m_Magic != *(const int *)"TXE\0") {
        return 0;
    }
    if (no >= pData->m_Num) {
        return 0;
    }
    const u64 *names = pData->m_Name;
    const u8 *p = (const u8 *)(names + pData->m_NameNum);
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
            return 0;
        }
    }
    return p;
}

int cModel::createParts(const MODEL_DATA *pData) {
    cModelData modelData(pData);
    m_PartsNum = modelData.getJointNum();
    cParts *pLast = this;
    for (int i = 0; i < m_PartsNum; i++) {
        cParts *p = newParts();
        if (!p) {
            return 0;
        }
        pLast->m_pNext = p;
        const JOINT *pJoint = modelData.getJoint(i);
        *p->m_pLocalPos = cVec(pJoint->m_Pos[0], pJoint->m_Pos[1], pJoint->m_Pos[2]);
        if (pJoint->m_ParentNo < 0) {
            p->m_pParentParts = this;
        } else {
            p->m_pParentParts = searchParts(pJoint->m_ParentNo);
        }
        pLast = pLast->m_pNext;
    }
    for (int i = 0; i < m_PartsNum; i++) {
        cParts *p = searchParts(i);
        const JOINT *pJoint = modelData.getJoint(i);
        if (pJoint->m_PairNo < 0) {
            p->m_pLinked = p;
        } else {
            p->m_pLinked = searchParts(pJoint->m_PairNo);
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
    m_pNext = 0;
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
    MESH *pMesh = getMeshPtr(name);
    if (!pMesh) {
        return 0;
    }
    if (disp) {
        pMesh->m_Flag &= ~MESH::NO_DISP;
    } else {
        pMesh->m_Flag |= MESH::NO_DISP;
    }
    return 1;
}

void cModel::setLayerDisplay(int layer, bool disp) {
    for (MESH *pMesh = m_pMesh; pMesh; pMesh = pMesh->m_pNext) {
        if (layer == pMesh->m_Layer) {
            if (disp) {
                pMesh->m_Flag &= ~MESH::NO_DISP;
            } else {
                pMesh->m_Flag |= MESH::NO_DISP;
            }
        }
    }
}

/* flag: m_Flag of the first mesh */
static inline void addOtExtra(cModel *pModel, u32 flag, void *packet, s16 no) {
    if (pModel->m_OtType == OT_NUM) {
        if (flag & MESH::SORT) {
            OtManager.add(OT_TYPE_2, no, packet);
        } else {
            OtManager.add(OT_TYPE_1, 13, packet);
        }
    } else {
        OtManager.add((eOtType)pModel->m_OtType, pModel->m_OtNo, packet);
    }
}

/* flag: m_Flag of the first mesh */
static inline void addOtPacket(cModel *pModel, u32 flag, void *first, void *last, s16 no) {
    if (pModel->m_OtType == OT_NUM) {
        if (flag & MESH::SORT) {
            ADD_OT(OT_TYPE_2, no, first, last)
        } else {
            ADD_OT(OT_TYPE_1, 13, first, last)
        }
    } else {
        ADD_OT(pModel->m_OtType, pModel->m_OtNo, first, last)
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
    MESH *pMesh = getMeshPtr(0);
    if (!pMesh) {
        return;
    }
    if (!(pMesh->m_Flag & MESH::NO_TRANS)) {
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
    if (!(pMesh->m_Flag & MESH::NO_TRANS) && (m_TransFlag & TRANS_FADE_NEAR) && m_FadeNear > 0.0f) {
        f32 dist = m_OtNo / 10.0f;
        f32 rate = limit2((dist - m_FadeNear) / min(m_FadeNear, 2.0f) + 1.0f, 0.0f, 1.0f);
        m_AlphaNear = (int)(rate * rate * rate * 255.0f);
    }
    if (!bitCk(Sys.m_Flag58c, 3 * 32 + 20)) {
        if (!(pMesh->m_Flag & MESH::NO_TRANS) && no < -50) {
            return;
        }
        if (no <= 0) {
            no = 1;
        }
        if (no > m_FadeFar && !bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_EVENT)) {
            no = m_FadeFar;
            if (!(pMesh->m_Flag & MESH::NO_TRANS) && m_AlphaFar == 0) {
                return;
            }
        }
        if (no >= 0x3FF) {
            no = 0x3FE;
        }
        if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_EVENT)) {
            m_AlphaFar = 0xFF;
        }
    } else {
        m_AlphaFar = 0xFF;
        if (no >= 0x3FF) {
            no = 0x3FE;
        }
    }
    cMeshData meshData(pMesh->m_pData);
    if (!meshData.isFloat()) {
        Tag_set_scr(no, isFar);
    } else {
        if (!(pMesh->m_Flag & MESH::NO_TRANS) && World_light_work.m_Far1 * 10.0f < m_OtNo) {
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
    MESH *pMesh = getMeshPtr(0);
    if (pMesh) {
        if (!(m_ModelFlag & MODEL_NO_MATERIAL)) {
            setMeshMaterial(pMesh);
        }
        cMeshData meshData(pMesh->m_pData);
        if (!meshData.isFloat()) {
            Tag_set_scr(no, false);
            do {
                addOtMeshScreen(pMesh, no);
                pMesh = pMesh->m_pNext;
            } while (pMesh);
            addOtScr(no);
        } else {
            Tag_set_rate(no, false);
            do {
                addOtMeshRate(pMesh, no);
                pMesh = pMesh->m_pNext;
            } while (pMesh);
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
    for (MESH *pMesh = getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
        updateMeshPacket(this, pMesh);
    }
    setModelRefTag(this, PRG_ONLY_START, frame);
    MESH *pLast = 0;
    int lastPrg = 0;
    for (MESH *pMesh = getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
        if (pMesh->m_Flag & MESH::NO_DISP) {
            continue;
        }
        if (!(m_ModelFlag & MODEL_NO_FAR_MESH) && isFar != isFlag(pMesh->m_pInfo->m_Flag, MESH_INFO::FAR_MESH)) {
            continue;
        }
        if (!(m_ModelFlag & MODEL_NO_MATERIAL)) {
            setMeshMaterial(pMesh);
        }
        if (m_ModelFlag & MODEL_EXTRA_TEX) {
            setMeshMaterial2(pMesh);
        }
        int prg = getPrgNoScr(pMesh);
        setMeshRefTag(pMesh, prg | PRG_ONLY_START, frame);
        if (lastPrg != prg && pLast) {
            setMeshRefTag(pLast, lastPrg, frame);
        }
        pLast = pMesh;
        lastPrg = prg;
        addOtMeshScr(pLast, no);
    }
    if (pLast) {
        setMeshRefTag(pLast, lastPrg, frame);
    }
    addOtScr(no);
}

void cModel::Tag_set_rate(int no, bool isFar) {
    int frame = Sys.m_FrameNo & 1;
    int alpha = max((int)(getAlpha() * 128.0f) - 1, 0);
    if (m_ModelFlag & MODEL_FADE) {
        setTestReg(SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, alpha, 0, 0, 0, 1, SCE_GS_ZGEQUAL), frame);
    } else {
        bool isSort = flagTest(getMeshPtr(0)->m_Flag, 7);
        for (MESH *pMesh = getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
            if (isSort) { /* both branches do the same */
                setMeshTestReg(pMesh, SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, alpha, 1, 0, 0, 1, SCE_GS_ZGEQUAL), frame);
            } else {
                setMeshTestReg(pMesh, SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, alpha, 1, 0, 0, 1, SCE_GS_ZGEQUAL), frame);
            }
        }
    }
    makeTagRate();
    for (MESH *pMesh = getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
        bool isDisp = !(pMesh->m_Flag & MESH::NO_DISP);
        if (isDisp) {
            updateMeshPacketSkin(this, pMesh);
        }
    }
    setModelRefTag(this, PRG_ONLY_START, frame);
    MESH *pLast = 0;
    int lastPrg = 0;
    for (MESH *pMesh = getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
        if (pMesh->m_Flag & MESH::NO_DISP) {
            continue;
        }
        if (!(m_ModelFlag & MODEL_NO_FAR_MESH) && isFar != isFlag(pMesh->m_pInfo->m_Flag, MESH_INFO::FAR_MESH)) {
            continue;
        }
        if (!(pMesh->m_Flag & MESH::FOG_OFF)) {
            f32 dist = World_light_work.m_Far1;
            if (pMesh->m_Flag & MESH::FOG_4) {
                dist = World_light_work.m_Far4;
            }
            if (pMesh->m_Flag & MESH::FOG_2) {
                dist = World_light_work.m_Far2;
            }
            if (pMesh->m_Flag & MESH::FOG_3) {
                dist = World_light_work.m_Far3;
            }
            if (!m_Box.isNear(m_Mtx, dist)) {
                continue;
            }
        }
        if (!(m_ModelFlag & MODEL_NO_MATERIAL)) {
            setMeshMaterial(pMesh);
        }
        if (m_ModelFlag & MODEL_EXTRA_TEX) {
            setMeshMaterial2(pMesh);
        }
        int prg = getPrgNoRate(pMesh);
        setMeshRefTag(pMesh, prg | PRG_ONLY_START, frame);
        if (lastPrg != prg && pLast) {
            setMeshRefTag(pLast, lastPrg, frame);
        }
        pLast = pMesh;
        lastPrg = prg;
        addOtPacket(this, pLast->m_Flag, &pLast->m_Gs[frame], &pLast->m_Gs[frame].last, no);
    }
    if (pLast) {
        setMeshRefTag(pLast, lastPrg, frame);
    }
    addOtRate(no);
    if (m_ModelFlag & MODEL_FADE) {
        /* The lists are drawn from the last packet to the first: first the meshes only into the depth buffer,
           then the model itself, so that it does not show through itself. This one: the colours count again */
        PACKET_TAG *p = (PACKET_TAG *)Gp_alloc(sizeof(PACKET_TAG) * 3);
        {
            PACKET_TAG *pTop = p;
            p->set(2, VIF1_FLUSH, VIF1_DIRECT | 2);
            p++;
            p->set(SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD, 0);
            p++;
            ((PACKET_REG *)p)->set(SCE_GS_SET_FRAME(DISP_TEX_PAGE, DisplayW() / 64, SCE_GS_PSMCT32, 0), SCE_GS_FRAME_1);
            p++;
            addOtExtra(this, getMeshPtr(0)->m_Flag, pTop, no);
        }
        for (MESH *pMesh = getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
            if (pMesh->m_Flag & MESH::NO_DISP) {
                continue;
            }
            if (!(m_ModelFlag & MODEL_NO_FAR_MESH) && isFar != isFlag(pMesh->m_pInfo->m_Flag, MESH_INFO::FAR_MESH)) {
                continue;
            }
            addOtMeshFade(pMesh, no);
        }
        /* no colours, and the matrices for the meshes above */
        {
            s16 otNo = no;
            p = (PACKET_TAG *)Gp_alloc(sizeof(PACKET_TAG) * 9);
            PACKET_TAG *pTop = p;
            p->set(DMA_TAG_CNT | 5, VIF1_FLUSH, VIF1_DIRECT | 5);
            p++;
            p->set(SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD, 0);
            p++;
            ((PACKET_REG *)p)->set(SCE_GS_SET_FRAME(DISP_TEX_PAGE, DisplayW() / 64, SCE_GS_PSMCT32, 0xFFFFFFFF), SCE_GS_FRAME_1);
            p++;
            ((PACKET_REG *)p)->set(SCE_GS_SET_TEX1(0, 0, 1, 5, 1, 0, -200), SCE_GS_TEX1_1);
            p++;
            ((PACKET_REG *)p)->set(SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0x7F, 0, 0, 0, 1, SCE_GS_ZGEQUAL), SCE_GS_TEST_1);
            p++;
            ((PACKET_REG *)p)->set(SCE_GS_SET_ALPHA(0, 1, 0, 1, 128), SCE_GS_ALPHA_1);
            p++;
            p->set(dmaRef(m_pSkinPacket[frame], getSkinPacketQwc(m_PartsNum)), VIF1_NOP, VIF1_NOP);
            p++;
            p->set(dmaRef(m_pMtxPacket[frame], 21), VIF1_NOP, VIF1_NOP);
            p++;
            p->set(0, VIF1_NOP, VIF1_NOP);
            addOtPacket(this, getMeshPtr(0)->m_Flag, pTop, p, otNo);
        }
    }
}

bool cModel::isClip() const {
    if ((Sys.m_StopFlag2 & cSys::STOPFLAG2_MODEL) || (m_ModelFlag & MODEL_NO_CLIP_OUT)) {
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
        pMesh->setTexture(m_TexType, (const void *)Sys.m_pEnv, func);
    } else if (m_TransFlag & TRANS_TEX_EXCHANGE) {
        pMesh->setTexture(m_TexType, m_TexExchange, func);
    } else {
        pMesh->setTexture(m_TexType, (const u8 *)0, func);
    }
}

void cModel::setMeshMaterial2(MESH *pMesh) {
    if ((pMesh->m_pInfo->m_Flag & MESH_INFO::EXTRA_ENV_MAP) && Sys.m_pEnv) {
        pMesh->setTexture(m_TexType, (const void *)Sys.m_pEnv, 0);
    } else {
        pMesh->setExtraTexture(m_TexType);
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
    int frame = Sys.m_FrameNo & 1;
    addOtPacket(this, pMesh->m_Flag, &pMesh->m_Gs[frame], &pMesh->m_Gs[frame].last, no);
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
    int prg = (m_ModelFlag & MODEL_2000) ? PRG_MODEL_2000 : PRG_SKIN;
    setModelRefTag(this, prg, frame);
    PACKET_TAG *p = (PACKET_TAG *)Gp_alloc(sizeof(PACKET_TAG) * 5 + sizeof(MESH::VU_PACKET));
    PACKET_TAG *pTop = p;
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
    sceVu0CopyMatrix(VU_PACKET(p)->clipMtx, ScreenMtx);
    sceVu0UnitMatrix(VU_PACKET(p)->clipMtx);
    sceVu0FVECTOR scroll = {pMesh->m_ScrollU, pMesh->m_ScrollV, 0.0f, 1.0f};
    VU_PACKET(p)->clipMtx[3] = scroll;
    p = (PACKET_TAG *)(VU_PACKET(p) + 1);
    PACKET_TAG *pPrgTag = p;
    p->set(DMA_TAG_CNT, VIF1_NOP, VIF1_NOP);
    p++;
    PACKET_TAG *pStartTag = p;
    p->set(DMA_TAG_CNT, VIF1_NOP, VIF1_NOP);
    p++;
    MESH::GS_PACKET *pGs = &pMesh->m_Gs[frame];
    p->set(pGs->tex.dma, VIF1_NOP, VIF1_NOP);
    p++;
    p->set(0, VIF1_NOP, VIF1_NOP);
    setRefTag(&pPrgTag->dma, &pStartTag->dma, prg);
    addOtPacket(this, pMesh->m_Flag, pTop, p, no);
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
    int no = (m_ModelFlag & MODEL_2000) ? PRG_MODEL_2000 : PRG_SKIN;
    if ((pMesh->m_Flag & MESH::HIGHLIGHT) && getAlpha() == 1.0f) {
        no = PRG_SKIN_HIGHLIGHT;
    }
    if ((pMesh->m_Flag & MESH::ENV_MAP) && Sys.m_pEnv) {
        no = PRG_SKIN_ENV_MAP;
    }
    return no;
}

int cModel::getPrgNoScr(MESH *pMesh) {
    if (m_PrgNo != PRG_AUTO) {
        return m_PrgNo;
    }
    int no = !(pMesh->m_Flag & MESH::VERTEX_16) ? PRG_CLIP_CENTI : PRG_CENTI;
    if (m_ModelFlag & MODEL_2000) {
        no = PRG_MODEL_2000;
    }
    if ((pMesh->m_Flag & MESH::HIGHLIGHT) && getAlpha() == 1.0f) {
        no = PRG_SKIN_HIGHLIGHT;
    }
    if ((pMesh->m_pInfo->m_Flag & MESH_INFO::EXTRA_ENV_MAP) && Sys.m_pEnv) {
        no = PRG_CLIP_CENTI_ENV_MAP;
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
    cParts *pParts = m_pNext;
    int i = 0;
    do {
        if (i >= m_PartsNum) {
            break;
        }
        m_ppParts[i] = pParts;
        pParts = pParts->m_pNext;
        i++;
    } while (pParts);
    do {
        PACKET *pPacket = m_pPacket[frame];
        MTX_PACKET *pMtx = m_pMtxPacket[frame];
        if (!pPacket || !pMtx) {
            return 0;
        }
        pPacket->m_Mtx.dma = DMA_ADDR(pMtx) | DMA_TAG_REF | 21;
        pPacket->m_Mtx.vif[0] = VIF1_NOP;
        pPacket->m_Mtx.vif[1] = VIF1_NOP;
        pMtx->vif[0] = VIF1_NOP;
        pMtx->vif[1] = VIF1_NOP;
        pMtx->vif[2] = VIF1_STCYCL | VIF1_CYCLE(4, 4);
        pMtx->vif[3] = VIF1_UNPACK_V4_32 | 20 << 16 | 192;
        pPacket->m_Direct.dma = DMA_TAG_CNT | 2;
        pPacket->m_Direct.vif[0] = VIF1_FLUSH;
        pPacket->m_Direct.vif[1] = VIF1_DIRECT | 2;
        pPacket->m_Gif = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
        pPacket->m_GifRegs[0] = SCE_GIF_PACKED_AD;
        pPacket->m_GifRegs[1] = 0;
        pPacket->m_FogCol = SCE_GS_SET_FOGCOL(World_light_work.m_R1, World_light_work.m_G1, World_light_work.m_B1);
        pPacket->m_FogColAddr = SCE_GS_FOGCOL;
        if (!m_pSkinPacket[frame]) {
            return 0;
        }
        m_pSkinPacket[frame]->vif[0] = VIF1_NOP;
        m_pSkinPacket[frame]->vif[1] = VIF1_NOP;
        m_pSkinPacket[frame]->vif[2] = VIF1_STCYCL | VIF1_CYCLE(4, 4);
        m_pSkinPacket[frame]->vif[3] = vif1Unpack(VIF1_UNPACK_V4_32, getSkinQwc(num));
        pPacket->m_Skin.dma = dmaRef(m_pSkinPacket[frame], getSkinPacketQwc(num));
        pPacket->m_Skin.vif[0] = VIF1_NOP;
        pPacket->m_Skin.vif[1] = VIF1_NOP;
        pPacket->m_Prg[0].dma = DMA_TAG_CNT;
        pPacket->m_Prg[0].vif[0] = VIF1_NOP;
        pPacket->m_Prg[0].vif[1] = VIF1_NOP;
        pPacket->m_Prg[1].dma = DMA_TAG_CNT;
        pPacket->m_Prg[1].vif[0] = VIF1_NOP;
        pPacket->m_Prg[1].vif[1] = VIF1_NOP;
        setModelRefTag(this, PRG_SKIN, frame);
        for (MESH *pMesh = getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
            setMeshRefTag(pMesh, PRG_SKIN | PRG_ONLY_START, frame);
        }
        pPacket->m_Last.dma = DMA_TAG_END;
        pPacket->m_Last.vif[0] = VIF1_NOP;
        pPacket->m_Last.vif[1] = VIF1_FLUSH;
    } while (++frame != MESH::FRAME_NUM);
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
    cParts *pParts = m_pNext;
    int i = 0;
    do {
        if (i >= m_PartsNum) {
            break;
        }
        m_ppParts[i] = pParts;
        pParts = pParts->m_pNext;
        i++;
    } while (pParts);
    do {
        PACKET *pPacket = m_pPacket[frame];
        MTX_PACKET *pMtx = m_pMtxPacket[frame];
        if (!pPacket || !pMtx) {
            return 0;
        }
        pPacket->m_Mtx.dma = DMA_ADDR(pMtx) | DMA_TAG_REF | 21;
        pPacket->m_Mtx.vif[0] = VIF1_NOP;
        pPacket->m_Mtx.vif[1] = VIF1_NOP;
        pMtx->vif[0] = VIF1_NOP;
        pMtx->vif[1] = VIF1_NOP;
        pMtx->vif[2] = VIF1_STCYCL | VIF1_CYCLE(4, 4);
        pMtx->vif[3] = VIF1_UNPACK_V4_32 | 20 << 16;
        pPacket->m_Direct.dma = DMA_TAG_CNT | 2;
        pPacket->m_Direct.vif[0] = VIF1_FLUSH;
        pPacket->m_Direct.vif[1] = VIF1_DIRECT | 2;
        pPacket->m_Gif = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
        pPacket->m_GifRegs[0] = SCE_GIF_PACKED_AD;
        pPacket->m_GifRegs[1] = 0;
        pPacket->m_FogCol = SCE_GS_SET_FOGCOL(World_light_work.m_R1, World_light_work.m_G1, World_light_work.m_B1);
        pPacket->m_FogColAddr = SCE_GS_FOGCOL;
        pPacket->m_Skin.dma = DMA_TAG_CNT;
        pPacket->m_Skin.vif[0] = VIF1_NOP;
        pPacket->m_Skin.vif[1] = VIF1_NOP;
        pPacket->m_Prg[0].dma = DMA_TAG_CNT;
        pPacket->m_Prg[0].vif[0] = VIF1_NOP;
        pPacket->m_Prg[0].vif[1] = VIF1_NOP;
        pPacket->m_Prg[1].dma = DMA_TAG_CNT;
        pPacket->m_Prg[1].vif[0] = VIF1_NOP;
        pPacket->m_Prg[1].vif[1] = VIF1_NOP;
        setModelRefTag(this, PRG_CLIP, frame);
        for (MESH *pMesh = getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
            setMeshRefTag(pMesh, PRG_CLIP | PRG_ONLY_START, frame);
        }
        pPacket->m_Last.dma = DMA_TAG_END;
        pPacket->m_Last.vif[0] = VIF1_NOP;
        pPacket->m_Last.vif[1] = VIF1_FLUSH;
    } while (++frame != MESH::FRAME_NUM);
    return 1;
}

void cModel::addOtRate(s16 no) {
    int frame = Sys.m_FrameNo & 1;
    addOtPacket(this, getMeshPtr(0)->m_Flag, m_pPacket[frame], &m_pPacket[frame]->m_Last, no);
}

void cModel::addOtScr(s16 no) {
    PACKET *pPacket = m_pPacket[Sys.m_FrameNo & 1];
    u32 flag = getMeshPtr(0)->m_Flag;
    if (m_OtType == OT_NUM) {
        if (flag & MESH::SORT) {
            ADD_OT(OT_TYPE_2, no, pPacket, &pPacket->m_Last)
        } else {
            ADD_OT(OT_TYPE_1, 13, pPacket, &pPacket->m_Last)
        }
    } else {
        ADD_OT(m_OtType, m_OtNo, pPacket, &pPacket->m_Last)
    }
}

void cModel::makeTagRate() {
    int frame = Sys.m_FrameNo & 1;
    MTX_PACKET *pPacket = m_pMtxPacket[frame];
    sceVu0CopyMatrix(pPacket->m_ClipMtx, CamWork()->m_ScreenMtx);
    sceVu0UnitMatrix(pPacket->m_ScreenMtx);
    sceVu0CopyMatrix(pPacket->m_CamClipMtx, CamWork()->m_ClipMtxWide);
    if (m_ModelFlag & MODEL_2000) {
        sceVu0CopyMatrix(pPacket->m_CamClipMtx, CamClipMtx);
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
        sceVu0CopyMatrix(pPacket->m_ClipMtx, mtx);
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
        vu0MulMatrix(pPacket->m_CamClipMtx, clip, m_Mtx);
        sceVu0CopyMatrix(pPacket->m_ScreenMtx, screen);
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
        sceVu0CopyMatrix(pPacket->m_ClipMtx, mtx);
        vu0MulMatrix(pPacket->m_ClipMtx, m_LocalMtx, pPacket->m_ClipMtx);
        vu0MulMatrix(pPacket->m_ClipMtx, pPacket->m_ClipMtx, m_Mtx);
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
        vu0MulMatrix(pPacket->m_CamClipMtx, clip, m_Mtx);
        sceVu0CopyMatrix(pPacket->m_ScreenMtx, screen);
    }
    int i = 0;
    int num = getPartsNum();
    cParts *pFirst = getParts(0);
    cParts *pParts = pFirst;
    do {
        pParts->getSkinMtx(*(cMatrix *)m_pSkinPacket[frame]->m_Mtx[i]);
        pParts = pParts->m_pNext;
        i++;
    } while (--num);
}

void cModel::makeTag() {
    MTX_PACKET *pPacket = m_pMtxPacket[Sys.m_FrameNo & 1];
    if (!(getMeshPtr(0)->m_pInfo->m_Flag & MESH_INFO::EXTRA_ENV_MAP)) {
        vu0MulMatrix(pPacket->m_ClipMtx, CamWork()->m_ScreenMtx, m_Mtx);
        vu0MulMatrix(pPacket->m_CamClipMtx, CamClipMtx, m_Mtx);
        sceVu0CopyMatrix(pPacket->m_ScreenMtx, ScreenMtx);
    } else {
        sceVu0CopyMatrix(pPacket->m_ClipMtx, CamWork()->m_ScreenMtx);
        sceVu0CopyMatrix(pPacket->m_CamClipMtx, CamClipMtx);
        sceVu0CopyMatrix(pPacket->m_ScreenMtx, ScreenMtx);
    }
    sceVu0UnitMatrix(pPacket->m_TexMtx);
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
        sceVu0CopyMatrix(pPacket->m_ClipMtx, mtx);
        vu0MulMatrix(pPacket->m_ClipMtx, pPacket->m_ClipMtx, m_Mtx);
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
        vu0MulMatrix(pPacket->m_CamClipMtx, clip, m_Mtx);
        sceVu0CopyMatrix(pPacket->m_ScreenMtx, screen);
    }
}

void cModel::setAlphaReg(u64 alpha, int context) {
    for (MESH *pMesh = getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
        setMeshAlphaReg(pMesh, alpha, context);
    }
}

void cModel::setTestReg(u64 test, int context) {
    for (MESH *pMesh = getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
        setMeshTestReg(pMesh, test, context);
    }
}

void cModel::setPrgNo() {
    cMeshData meshData(getMeshPtr(0)->m_pData);
    if (meshData.isFloat()) {
        m_PrgNo = PRG_SKIN_TEX_MTX;
    } else {
        m_PrgNo = PRG_CLIP_TEX_MTX;
    }
}

void cModel::selectLight(cWorldLight *pWork) {
    if (m_ModelFlag & MODEL_NO_CLIP_OUT) {
        return;
    }
    for (int i = 0; i < LIGHT_NUM; i++) {
        m_LightNo[i] = 0xFF;
    }
    int num = pWork->getLightNum();
    f32 powers[LIGHT_NUM] = {0.0f, 0.0f, 0.0f};
    cVec poses[LIGHT_NUM];
    f32 minPower = -1.0f;
    LIGHT_DATA_TBL *pHighlight = 0;
    LIGHT_ANIM *pHighlightAnim = 0;
    f32 highlightPower = -1.0f;
    LIGHT_DATA_TBL *pShadow = 0;
    LIGHT_ANIM *pShadowAnim = 0;
    f32 shadowPower = -1.0f;
    int minNo = 0;
    for (int i = 0; i < num; i++) {
        LIGHT_DATA_TBL *pLight = pWork->getLight(i);
        if (pLight->m_Type == LIGHT_DATA_TBL::TYPE_NONE) {
            break;
        }
        if (!pLight->m_Area[LIGHT_DATA_TBL::AREA_ALL] && pLight->m_Area[LIGHT_DATA_TBL::AREA_NO] != m_LightAreaNo) {
            continue;
        }
        if (!(pLight->m_Flag & LIGHT_DATA_TBL::FLAG_PARTS)) {
            if (!(pLight->m_Flag & m_IdFlag)) {
                continue;
            }
        } else if (pLight->m_pObj != this) {
            continue;
        }
        cVec pos(pLight->m_Pos);
        if (pLight->m_Flag & LIGHT_DATA_TBL::FLAG_OFFSET) {
            cParts *pParts = getParts(0);
            if (pLight->m_Flag & LIGHT_DATA_TBL::FLAG_CAMERA) {
                cVec rot(pCamWork->m_Rot);
                cVec trans(pParts ? (const cVec &)pParts->getWorldTranslation() : *(const cVec *)V0001);
                MtxInitRotVec(World_light_work.m_LightCameraMtx, rot, 0);
                pos *= World_light_work.m_LightCameraMtx;
                pos += trans;
            } else {
                pos *= pParts->m_Mtx;
            }
        }
        f32 power = 0.0f;
        switch (pLight->m_Type) {
        case LIGHT_DATA_TBL::TYPE_DIR:
        case LIGHT_DATA_TBL::TYPE_POINT: {
            f32 sq = (*m_pPos - pos).magnitudeSq();
            power = 1.0f / (pLight->m_AttenSq * sq + pLight->m_Atten * fpuSqrt(sq)) + pLight->m_PowerAdd;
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
        if (pLight->m_Flag & LIGHT_DATA_TBL::FLAG_ALWAYS) {
            power = FLT_MAX;
        }
        if (isFlag(pLight->m_Flag, LIGHT_DATA_TBL::FLAG_HIGHLIGHT) == true) {
            if ((m_TransFlag & TRANS_HIGHLIGHT) && highlightPower < power) {
                highlightPower = power;
                pWork->m_HighlightDir = pos;
                pHighlight = pLight;
                if (isFlag(pLight->m_Flag, LIGHT_DATA_TBL::FLAG_ANIM)) {
                    pHighlightAnim = pWork->getAnim(i);
                }
            }
        } else if (isFlag(pLight->m_Flag, LIGHT_DATA_TBL::FLAG_SHADOW) == true) {
            if (shadowPower < power) {
                shadowPower = power;
                pWork->m_ShadowDir = pos;
                pShadow = pLight;
                if (isFlag(pLight->m_Flag, LIGHT_DATA_TBL::FLAG_ANIM)) {
                    pShadowAnim = pWork->getAnim(i);
                }
            }
        } else if (minPower < power) {
            powers[minNo] = power;
            m_LightNo[minNo] = i;
            poses[minNo] = pos;
            minPower = power;
            for (int j = 0; j < LIGHT_NUM; j++) {
                if (m_LightNo[j] == 0xFF || powers[j] < minPower) {
                    minPower = powers[j];
                    minNo = j;
                }
            }
        }
    }
    int count = 0;
    for (int i = 0; i < LIGHT_NUM; i++) {
        if (m_LightNo[i] != 0xFF) {
            LIGHT_DATA_TBL *pLight = pWork->getLight(m_LightNo[i]);
            LIGHT_ANIM *pAnim = 0;
            if (isFlag(pLight->m_Flag, LIGHT_DATA_TBL::FLAG_ANIM)) {
                pAnim = pWork->getAnim(m_LightNo[i]);
            }
            calcLight(pLight, pAnim, poses[i], powers[i], pWork->m_LightDir[count], pWork->m_LightColor[count], pWork);
            count++;
        }
    }
    for (int i = count; i < LIGHT_NUM; i++) {
        pWork->m_LightColor[i].set(0.0f, 0.0f, 0.0f);
    }
    if (m_TransFlag & TRANS_HIGHLIGHT) {
        if (pHighlight) {
            calcLight(pHighlight, pHighlightAnim, pWork->m_HighlightDir, highlightPower, pWork->m_HighlightDir, pWork->m_HighlightColor, pWork);
        } else {
            f32 maxPower = -1.0f;
            int maxNo = 0;
            for (int i = 0; i < LIGHT_NUM; i++) {
                if (maxPower < powers[i]) {
                    maxPower = powers[i];
                    maxNo = i;
                }
            }
            if (m_LightNo[maxNo] != 0xFF) {
                pHighlightAnim = pWork->getAnim(m_LightNo[maxNo]);
            }
            calcLight(pWork->getLight(m_LightNo[maxNo]), pHighlightAnim, poses[maxNo], powers[maxNo], pWork->m_HighlightDir, pWork->m_HighlightColor, pWork);
        }
    }
    if (pShadow) {
        calcLight(pShadow, pShadowAnim, pWork->m_ShadowDir, shadowPower, pWork->m_ShadowDir, pWork->m_ShadowColor, pWork);
    } else {
        pWork->m_ShadowDir.set(-0.16f, -0.95f, -0.26f);
        pWork->m_ShadowColor.set(0.5f, 0.5f, 0.5f, 1.0f);
    }
}

void cModel::calcLight(const LIGHT_DATA_TBL *pLight, const LIGHT_ANIM *pAnim, const cVec &pos, f32 power, cVec &dir, cVec &color, cWorldLight *pWork) {
    cVec dark(*(const cVec *)V0001);
    if (pLight->m_Flag & LIGHT_DATA_TBL::FLAG_ANIM) {
        f32 rate = 0.0f;
        if (pAnim->m_Dark != 0.0f) {
            rate = (capVu0Sin(pAnim->m_Turn * (1.0f / 256.0f) * (2.0f * PI) - PI) * 0.5f + 0.5f) * pAnim->m_Dark;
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
    for (MESH *pMesh = getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
        pMesh->scrollTexture(speed);
    }
}
