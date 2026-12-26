#include <new>
#include "include_asm.h"
#include "mesh.h"
#include "cClassPool.h"
#include "fpu.h"
#include "motion_math.h"
#include "mtx.h"
#include "Sys.h"
#include "texture.h"

extern "C" {
int func_00155138(MESH *mesh);
int func_00155248(MESH *mesh);
int func_00155358(MESH *mesh, void *buf, cHeap *heap);
int func_00154A90(MESH *mesh, void *buf, cHeap *heap);
void func_00155AE8(MESH *mesh, int no, int frame);
}

/* the register ALPHA of the GS for each kind of blending */
static u64 BlendTbl[8] = {
    0x8000000044LL, 0x8000000041LL, 0x8000000049LL, 0x80000000A1LL, 0x8000000009LL, 0x8000000048LL, 0x8000000042LL, 0x8000000006LL
};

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
    field_0x384 = 0;
    m_Flag = flag;
    m_Flag2 = 0;
    m_pData = pData;
    cMeshData data(pData);
    m_Type = data.getType();
    if (m_pPacket) {
        cHeap::owner(m_pPacket)->free(m_pPacket);
    }
    if (data.isFloat()) {
        int size = func_00155138(this);
        if (!pHeap) {
            m_pPacket = _MemoryAlloc(size, 16, *MemDefalutHeapPtr);
            if (!m_pPacket) {
                return false;
            }
            func_00154A90(this, m_pPacket, NULL);
        } else {
            m_pPacket = _MemoryAlloc(size, 16, *pHeap);
            if (!m_pPacket) {
                return false;
            }
            func_00154A90(this, m_pPacket, pHeap);
        }
    } else {
        int size = func_00155248(this);
        if (!pHeap) {
            m_pPacket = _MemoryAlloc(size, 16, *MemDefalutHeapPtr);
        } else {
            m_pPacket = _MemoryAlloc(size, 16, *pHeap);
        }
        if (!m_pPacket) {
            return false;
        }
        func_00155358(this, m_pPacket, NULL);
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
    field_0x384 = 0;
    m_Flag = flag;
    m_Flag2 = 0;
    m_pData = pData;
    cMeshData data(pData);
    m_Type = data.getType();
    if (data.isFloat()) {
        int size = func_00155138(this);
        m_pPacket = pBuf;
        func_00154A90(this, pBuf, NULL);
        pBuf += size;
    } else {
        int size = func_00155248(this);
        m_pPacket = pBuf;
        func_00155358(this, pBuf, NULL);
        pBuf += size;
    }
    if (flag & VERTEX_16) {
        calcBox16(data, pBox);
    } else {
        calcBox(data, pBox);
    }
    return pBuf;
}

INCLUDE_ASM(setTexture__4MESHiPCUci);

void MESH::setTexture(int no, const void *pTexFile, int func) {
    cMeshData data(m_pData);
    int num = data.getPartNum();
    int first = cVram_work.load(pTexFile, no);
    int frame = Sys.m_FrameNo & 1;
    for (int i = 0; i < num; i++) {
        cMeshPart part(data.getPart(i));
        if (part.getTexNo() != MESH_DATA::TEX_NONE) {
            TEX_PACKET *pTex = m_pTex[frame][i];
            pTex->tex0 = cVram_work.getTex0(first);
            pTex->tex0Bits.CBP += m_ClutOfs;
            pTex->tex0Bits.TFX = func;
        }
    }
}

INCLUDE_ASM(setExtraTexture__4MESHi);

void MESH::setRefTag(int no) {
    func_00155AE8(this, no, Sys.m_FrameNo & 1);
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

INCLUDE_ASM(setTexMtx__4MESHRC7cMatrix);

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
