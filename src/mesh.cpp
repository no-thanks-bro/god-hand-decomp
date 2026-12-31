#include <new>
#include "include_asm.h"
#include "mesh.h"
#include "cClassPool.h"
#include "fpu.h"
#include "motion_math.h"
#include "mtx.h"
#include "Sys.h"
#include "stageData.h"
#include "texture.h"

/* the register ALPHA of the GS for each kind of blending */
static u64 BlendTbl[8] = {
    0x8000000044LL, 0x8000000041LL, 0x8000000049LL, 0x80000000A1LL, 0x8000000009LL, 0x8000000048LL, 0x8000000042LL, 0x8000000006LL
};

/* the order of the colours of a palette in the memory of the GS */
u8 ClutCsmTbl[256] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
    0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
    0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
    0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
    0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
    0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47,
    0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57,
    0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F,
    0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F,
    0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67,
    0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77,
    0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F,
    0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F,
    0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87,
    0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97,
    0x88, 0x89, 0x8A, 0x8B, 0x8C, 0x8D, 0x8E, 0x8F,
    0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D, 0x9E, 0x9F,
    0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7,
    0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7,
    0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF,
    0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF,
    0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7,
    0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7,
    0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF,
    0xD8, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD, 0xDE, 0xDF,
    0xE0, 0xE1, 0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7,
    0xF0, 0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7,
    0xE8, 0xE9, 0xEA, 0xEB, 0xEC, 0xED, 0xEE, 0xEF,
    0xF8, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0xFF
};

/* GUESS: the name; nobody uses it */
u64 ClutCsmEnd = 0xC0;

static cClassPool<MESH> MeshPool;

MESH::MESH() {
    m_ScrollU = 0.0f;
    m_ScrollV = 0.0f;
    m_Vu[0].texMtx[0][0] = 1.0f;
    m_Vu[0].texMtx[0][1] = 0.0f;
    m_Vu[0].texMtx[0][2] = 0.0f;
    m_Vu[0].texMtx[1][0] = 0.0f;
    m_Vu[0].texMtx[1][1] = 1.0f;
    m_Vu[0].texMtx[1][2] = 0.0f;
    m_Vu[0].texMtx[2][0] = 0.0f;
    m_Vu[0].texMtx[2][1] = 0.0f;
    m_Vu[0].texMtx[2][2] = 1.0f;
    m_Vu[1].texMtx[0][0] = 1.0f;
    m_Vu[1].texMtx[0][1] = 0.0f;
    m_Vu[1].texMtx[0][2] = 0.0f;
    m_Vu[1].texMtx[1][0] = 0.0f;
    m_Vu[1].texMtx[1][1] = 1.0f;
    m_Vu[1].texMtx[1][2] = 0.0f;
    m_Vu[1].texMtx[2][0] = 0.0f;
    m_Vu[1].texMtx[2][1] = 0.0f;
    m_Vu[1].texMtx[2][2] = 1.0f;
    m_pNext = NULL;
    m_pPacket = NULL;
    m_Flag2 = 0;
}

MESH::~MESH() {
    if (m_pPacket) {
        cHeap::owner(m_pPacket)->free(m_pPacket);
    }
}

bool MESH::setup(const MESH_DATA *pData, const void *pTexFile, u32 flag, int, cBoundingBox *pBox, cHeap *pHeap) {
    m_pTexFile = pTexFile;
    m_TexWorkTop = 0;
    m_Flag = flag;
    m_Flag2 = 0;
    m_pData = pData;
    cMeshData data(pData);
    m_Type = data.getType();
    if (m_pPacket) {
        cHeap::owner(m_pPacket)->free(m_pPacket);
    }
    if (data.isFloat()) {
        int size = getMeshPacketSizeSkin(this);
        if (!pHeap) {
            m_pPacket = _MemoryAlloc(size, 16, *MemDefalutHeapPtr);
            if (!m_pPacket) {
                return false;
            }
            makeMeshPacketSkin(this, m_pPacket, NULL);
        } else {
            m_pPacket = _MemoryAlloc(size, 16, *pHeap);
            if (!m_pPacket) {
                return false;
            }
            makeMeshPacketSkin(this, m_pPacket, pHeap);
        }
    } else {
        int size = getMeshPacketSize(this);
        if (!pHeap) {
            m_pPacket = _MemoryAlloc(size, 16, *MemDefalutHeapPtr);
        } else {
            m_pPacket = _MemoryAlloc(size, 16, *pHeap);
        }
        if (!m_pPacket) {
            return false;
        }
        makeMeshPacket(this, m_pPacket, NULL);
    }
    if (flag & VERTEX_16) {
        calcBox16(data, pBox);
    } else {
        calcBox(data, pBox);
    }
    return true;
}

u8 *MESH::setup(const MESH_DATA *pData, const void *pTexFile, u32 flag, int, cBoundingBox *pBox, u8 *pBuf) {
    m_pTexFile = pTexFile;
    m_TexWorkTop = 0;
    m_Flag = flag;
    m_Flag2 = 0;
    m_pData = pData;
    cMeshData data(pData);
    m_Type = data.getType();
    if (data.isFloat()) {
        int size = getMeshPacketSizeSkin(this);
        m_pPacket = pBuf;
        makeMeshPacketSkin(this, pBuf, NULL);
        pBuf += size;
    } else {
        int size = getMeshPacketSize(this);
        m_pPacket = pBuf;
        makeMeshPacket(this, pBuf, NULL);
        pBuf += size;
    }
    if (flag & VERTEX_16) {
        calcBox16(data, pBox);
    } else {
        calcBox(data, pBox);
    }
    return pBuf;
}

inline void MESH::TEX_PACKET::setTex0(int texNo) {
    tex0 = cVram_work.getTex0(texNo);
}

inline int MESH::loadPackedTex(u32 texNo, int no) {
    return cVram_work.load(cVram_work.getPicture(m_pTexFile, texNo), no);
}

inline int MESH::loadArchivedTex(u32 texNo, int no) {
    return cVram_work.load(SearchData2((u32 *)m_pTexFile, (const u32 *)"T32", (const u32 *)"TM2", texNo), no);
}

void MESH::setTexture(int no, const u8 *pExchange, int func) {
    cMeshData data(m_pData);
    int num = data.getPartNum();
    if (m_Flag & TEX_ONE) {
        int first = cVram_work.load(m_pTexFile, no);
        int frame = Sys.m_FrameNo & 1;
        for (int i = 0; i < num; i++) {
            cMeshPart part(data.getPart(i));
            u8 texNo = part.getTexNo();
            if (pExchange && pExchange[texNo] != MESH_DATA::TEX_NONE && !(m_Flag2 & TEX_KEEP)) {
                texNo = pExchange[texNo];
            }
            if (m_Flag & TEX_FIRST) {
                texNo = 0;
            }
            if (texNo != MESH_DATA::TEX_NONE) {
                TEX_PACKET *pTex = m_pTex[frame][i];
                pTex->setTex0(first + texNo);
                pTex->tex0Bits.CBP += getClutOfs();
                pTex->setFunc(func);
            }
        }
    } else if (m_Flag & TEX_PACKED) {
        int frame = Sys.m_FrameNo & 1;
        for (int i = 0; i < num; i++) {
            cMeshPart part(data.getPart(i));
            u8 texNo = part.getTexNo();
            if (pExchange && pExchange[texNo] != MESH_DATA::TEX_NONE && !(m_Flag2 & TEX_KEEP)) {
                texNo = pExchange[texNo];
            }
            if (m_Flag & TEX_FIRST) {
                texNo = 0;
            }
            if (texNo != MESH_DATA::TEX_NONE) {
                TEX_PACKET *pTex = m_pTex[frame][i];
                pTex->setTex0(loadPackedTex(texNo, no));
                pTex->tex0Bits.CBP += getClutOfs();
                pTex->setFunc(func);
            }
        }
    } else if (!(m_Flag & TEX_ARCHIVE)) {
        int first = cVram_work.load(m_pTexFile, no);
        int frame = Sys.m_FrameNo & 1;
        for (int i = 0; i < num; i++) {
            cMeshPart part(data.getPart(i));
            u8 texNo = part.getTexNo();
            if (pExchange && pExchange[texNo] != MESH_DATA::TEX_NONE && !(m_Flag2 & TEX_KEEP)) {
                texNo = pExchange[texNo];
            }
            if (m_Flag & TEX_FIRST) {
                texNo = 0;
            }
            if (texNo != MESH_DATA::TEX_NONE) {
                TEX_PACKET *pTex = m_pTex[frame][i];
                pTex->setTex0(first + texNo);
                pTex->tex0Bits.CBP += getClutOfs();
                pTex->setFunc(func);
            }
        }
    } else {
        int frame = Sys.m_FrameNo & 1;
        for (int i = 0; i < num; i++) {
            cMeshPart part(data.getPart(i));
            u8 texNo = part.getTexNo();
            if (pExchange && pExchange[texNo] != MESH_DATA::TEX_NONE && !(m_Flag2 & TEX_KEEP)) {
                texNo = pExchange[texNo];
            }
            if (m_Flag & TEX_FIRST) {
                texNo = 0;
            }
            if (texNo != MESH_DATA::TEX_NONE) {
                TEX_PACKET *pTex = m_pTex[frame][i];
                pTex->setTex0(loadArchivedTex(texNo, no));
                pTex->tex0Bits.CBP += getClutOfs();
                pTex->setFunc(func);
            }
        }
    }
}

void MESH::setTexture(int no, const void *pTexFile, int func) {
    cMeshData data(m_pData);
    int num = data.getPartNum();
    int first = cVram_work.load(pTexFile, no);
    int frame = Sys.m_FrameNo & 1;
    for (int i = 0; i < num; i++) {
        cMeshPart part(data.getPart(i));
        if (part.getTexNo() != MESH_DATA::TEX_NONE) {
            TEX_PACKET *pTex = m_pTex[frame][i];
            pTex->setTex0(first);
            pTex->tex0Bits.CBP += getClutOfs();
            pTex->setFunc(func);
        }
    }
}

void MESH::setExtraTexture(int no) {
    if (!Sys.m_pExtraTex) {
        return;
    }
    if (m_Flag & TEX_ARCHIVE) {
        cMeshData data(m_pData);
        int num = data.getPartNum();
        int frame = Sys.m_FrameNo & 1;
        for (int i = 0; i < num; i++) {
            cMeshPart part(data.getPart(i));
            u8 texNo = part.getTexNo();
            if (texNo != MESH_DATA::TEX_NONE) {
                const void *file = SearchData2((u32 *)Sys.m_pExtraTex, (const u32 *)"T32", (const u32 *)"TM2", texNo);
                m_pTex[frame][i]->setTex0(cVram_work.load(file, no));
            }
        }
    } else {
        cMeshData data(m_pData);
        int num = data.getPartNum();
        int frame = Sys.m_FrameNo & 1;
        for (int i = 0; i < num; i++) {
            cMeshPart part(data.getPart(i));
            u8 texNo = part.getTexNo();
            if (texNo != MESH_DATA::TEX_NONE) {
                const void *file = cVram_work.getPicture(Sys.m_pExtraTex, texNo);
                m_pTex[frame][i]->setTex0(cVram_work.load(file, no));
            }
        }
    }
}

void MESH::setRefTag(int no) {
    setMeshRefTag(this, no, Sys.m_FrameNo & 1);
}

void MESH::setBlend(int no) {
    m_Gs[0].alpha = BlendTbl[no];
    m_Gs[1].alpha = BlendTbl[no];
}

void MESH::calcBox16(const cMeshData &data, cBoundingBox *pBox) {
    f32 minX = 1e9f;
    f32 maxX = -1e9f;
    f32 minY = 1e9f;
    f32 maxY = -1e9f;
    f32 minZ = 1e9f;
    f32 maxZ = -1e9f;
    int num = data.getPartNum();
    for (int i = 0; i < num; i++) {
        cMeshPart part(data.getPart(i));
        const s16 *v = (const s16 *)(part.getVertex());
        for (int n = 0; n < part.getVertexNum(); n++) {
            f32 x = v[0];
            if (x < minX) {
                minX = x;
            }
            if (x > maxX) {
                maxX = x;
            }
            f32 y = v[1];
            if (y < minY) {
                minY = y;
            }
            if (y > maxY) {
                maxY = y;
            }
            f32 z = v[2];
            if (z < minZ) {
                minZ = z;
            }
            if (z > maxZ) {
                maxZ = z;
            }
            v += 4;
        }
    }
    pBox->set(minX / 100.0f, maxX / 100.0f, minY / 100.0f, maxY / 100.0f, minZ / 100.0f, maxZ / 100.0f);
}

void MESH::calcBox(const cMeshData &data, cBoundingBox *pBox) {
    f32 minX = 1e9f;
    f32 maxX = -1e9f;
    f32 minY = 1e9f;
    f32 maxY = -1e9f;
    f32 minZ = 1e9f;
    f32 maxZ = -1e9f;
    int num = data.getPartNum();
    for (int i = 0; i < num; i++) {
        cMeshPart part(data.getPart(i));
        const f32 *v = (const f32 *)(part.getVertex());
        for (int n = 0; n < part.getVertexNum(); n++) {
            f32 x = v[0];
            if (x < minX) {
                minX = x;
            }
            if (x > maxX) {
                maxX = x;
            }
            f32 y = v[1];
            if (y < minY) {
                minY = y;
            }
            if (y > maxY) {
                maxY = y;
            }
            f32 z = v[2];
            if (z < minZ) {
                minZ = z;
            }
            if (z > maxZ) {
                maxZ = z;
            }
            v += 4;
        }
    }
    pBox->set(minX, maxX, minY, maxY, minZ, maxZ);
}

void MESH::setTexMtx(const cMatrix &mtx) {
    u8 frame = Sys.m_FrameNo & 1;
    m_Vu[frame].texMtx[0][0] = mtx.m[0][0];
    m_Vu[frame].texMtx[0][1] = mtx.m[0][1];
    m_Vu[frame].texMtx[1][0] = mtx.m[1][0];
    m_Vu[frame].texMtx[1][1] = mtx.m[1][1];
    m_Vu[frame].texMtx[2][0] = mtx.m[2][0];
    m_Vu[frame].texMtx[2][1] = mtx.m[2][1];
}

void MESH::scrollTexture(f32 step) {
    if (m_Flag2 & NO_SCROLL) {
        return;
    }
    f32 u = F16toF32(m_pInfo->m_ScrollU) * step;
    f32 v = F16toF32(m_pInfo->m_ScrollV) * step;
    m_ScrollU += u;
    m_ScrollV += v;
    m_ScrollU -= fpuTruncate(m_ScrollU);
    m_ScrollV -= fpuTruncate(m_ScrollV);
}

void releaseMeshPool() {
    MeshPool.release();
}

void initMeshPool(u32 num) {
    MeshPool.init(num);
}

MESH *newMesh() {
    if (Sys.m_Flag58c[2] & cSys::FLAG594_NO_MESH) {
        return NULL;
    }
    return MeshPool.create();
}

void deleteMesh(MESH *pMesh) {
    MeshPool.destroy(pMesh);
}
