#include "cEm00.h"
#include "cCoreSave.h"
#include "cSnd.h"
#include "capVu0.h"
#include "cCollisionScroll.h"
#include "cObjBaseArray.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEm57.h"
#include "cEm53.h"
#include "cEm12.h"
#include "cEm63.h"
#include "cEm66.h"
#include "cEm6b.h"
#include "cEm6c.h"
#include "pl00.h"
#include "setScrollFlagScrollLayer.h"
#include "cDataManager.h"
#include "cHeatSys.h"
#include "cOm60.h"
#include "cOmItem.h"
#include "cOmbb.h"
#include "cOmWeapon.h"
#include "cOmbb.h"
#include "cActionButton.h"
#include "cCamManager.h"
#include "cEm63.h"
#include "cEm66.h"
#include "cPlBase.h"
#include "pl00.h"
#include "cSceAtManager.h"
#include "espSys.h"
#include "memory.h"
#include "mesh.h"
#include "motion.h"
#include "mtx.h"
#include "rnd.h"
#include "Sys.h"
#include "dbObj.h"
#include "fpu.h"
#include "math.h"
#include "cCamera.h"
#include "cCamManager.h"
#include "cCollisionSolidManage.h"
#include "cDamageUnit.h"
#include "stageData.h"
#include "turn.h"
#include "include_asm.h"

int GetEm00CharIndex(eObjId id, eObjId kind);
int func_0028FE58(cDataManager *pManager);         /* the number of the kinds that are loaded */
int func_0028FED8(cDataManager *pManager, u32 no); /* the kind, 0xFFFF: no more */

extern cVec ArenaCenter; /* the middle of the arena, the origin */

f32 func_002DB6D0(const cVec &pos); /* the height of the ground below pos */
void func_002DC260(cEm00 *pEm);     /* the buttons that it offers the player */
void func_002DC390(cEm00 *pEm);
void func_002DC5E0(cEm00 *pEm);

/* ---- constructor and destructor ---- */

cEm00::cEm00() {
    m_pClassName = "cEm00";
}

INCLUDE_ASM(_$_5cEm00);

/* ---- setup: kind, model, clothes, weapon ---- */

INCLUDE_ASM(func_002022D0);

/* ---- clothes and model; Release, Move ---- */

void cEm00::entryPartsData() {
    switch (field_0x564) {
    case OBJ_ID_EM11:
        g_EmdManager.setData(OBJ_ID_EM12, (void *)(m_pData[2318] + (u32)m_pData));
        g_EmdManager.setData(OBJ_ID_OMB8, (void *)(m_pData[2319] + (u32)m_pData));
        g_EmdManager.setData(OBJ_ID_OMB9, (void *)(m_pData[2320] + (u32)m_pData));
        g_EmdManager.setData(OBJ_ID_OMBA, (void *)(m_pData[2321] + (u32)m_pData));
        break;
    case OBJ_ID_EM79:
        g_EmdManager.setData(OBJ_ID_EM7A, (void *)(m_pData[2026] + (u32)m_pData));
    case OBJ_ID_EM52:
        g_EmdManager.setData(OBJ_ID_EM53, (void *)(m_pData[2359] + (u32)m_pData));
        g_EmdManager.setData((eObjId)0x103, (void *)(m_pData[2360] + (u32)m_pData));
        g_EmdManager.setData(OBJ_ID_OM69, (void *)(m_pData[2361] + (u32)m_pData));
        break;
    case OBJ_ID_EM64:
        g_EmdManager.setData(OBJ_ID_EM63, (void *)(m_pData[3225] + (u32)m_pData));
        break;
    case OBJ_ID_EM65:
        g_EmdManager.setData(OBJ_ID_EM66, (void *)(m_pData[3526] + (u32)m_pData));
        g_EmdManager.setData(OBJ_ID_OM7E, (void *)(m_pData[3527] + (u32)m_pData));
        break;
    case OBJ_ID_EM60:
        g_EmdManager.setData(OBJ_ID_OM74, (void *)(m_pData[3085] + (u32)m_pData));
        break;
    case OBJ_ID_EM56:
    case OBJ_ID_EM7E:
        g_EmdManager.setData(OBJ_ID_EM57, (void *)(m_pData[2404] + (u32)m_pData));
        g_EmdManager.setData(OBJ_ID_EM59, (void *)(m_pData[2405] + (u32)m_pData));
        g_EmdManager.setData(OBJ_ID_EM7F, (void *)(m_pData[2406] + (u32)m_pData));
    case OBJ_ID_EM08:
        g_EmdManager.setData(OBJ_ID_OM67, (void *)(m_pData[1945] + (u32)m_pData));
        break;
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
        g_EmdManager.setData(OBJ_ID_OM6A, (void *)(m_pData[2200] + (u32)m_pData));
        g_EmdManager.setData(OBJ_ID_OM6B, (void *)(m_pData[2201] + (u32)m_pData));
        g_EmdManager.setData(OBJ_ID_OM73, (void *)(m_pData[2202] + (u32)m_pData));
        g_EmdManager.setData(OBJ_ID_OM6E, (void *)(m_pData[2203] + (u32)m_pData));
        break;
    case OBJ_ID_EM1E:
        g_EmdManager.setData(OBJ_ID_OM6C, (void *)(m_pData[1348] + (u32)m_pData));
        break;
    case OBJ_ID_EM25:
    case OBJ_ID_EM4D:
        g_EmdManager.setData(OBJ_ID_OM7D, (void *)(m_pData[3873] + (u32)m_pData));
        break;
    case OBJ_ID_EM13:
    case OBJ_ID_EM17:
        g_EmdManager.setData(OBJ_ID_OM6F, (void *)(m_pData[3010] + (u32)m_pData));
        g_EmdManager.setData(OBJ_ID_OM7A, (void *)(m_pData[3011] + (u32)m_pData));
        break;
    case OBJ_ID_EM2F:
        g_EmdManager.setData(OBJ_ID_OM70, (void *)(m_pData[1349] + (u32)m_pData));
        break;
    case OBJ_ID_EM1B:
        g_EmdManager.setData(OBJ_ID_OM7F, (void *)(m_pData[1344] + (u32)m_pData));
        break;
    case OBJ_ID_EM2D:
        g_EmdManager.setData(OBJ_ID_OM7F, (void *)(m_pData[1344] + (u32)m_pData));
        break;
    case OBJ_ID_EM09:
        g_EmdManager.setData((eObjId)0x42A, (void *)(m_pData[3333] + (u32)m_pData));
        break;
    case OBJ_ID_EM1F:
        g_EmdManager.setData(OBJ_ID_OM78, (void *)(m_pData[3394] + (u32)m_pData));
        break;
    case OBJ_ID_EM6A:
        g_EmdManager.setData(OBJ_ID_EM6B, (void *)(m_pData[3914] + (u32)m_pData));
        g_EmdManager.setData(OBJ_ID_EM6C, (void *)(m_pData[3915] + (u32)m_pData));
    default:
        break;
    }
}

INCLUDE_ASM(func_00208260__5cEm00);

int cEm00::setupKindModel() {
    int no = GetEm00CharIndex((eObjId)m_Id, (eObjId)field_0x564);
    u32 *pModel = SearchData(m_pData, "MD", no);
    u32 *pTex = SearchData(m_pData, "TM3", no);

    switch (field_0x564) {
    case OBJ_ID_EM00:
        if (m_Set.field_0x2c & 1) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[17] + (u32)m_pData), 0);
            field_0x564 = OBJ_ID_EM27;
        }
        break;
    case OBJ_ID_EM01:
        if (m_Set.field_0x2c & 1) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[18] + (u32)m_pData), 0);
            field_0x564 = OBJ_ID_EM28;
        }
        break;
    case OBJ_ID_EM02:
        if (m_Set.field_0x2c & 1) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[19] + (u32)m_pData), 0);
            field_0x564 = OBJ_ID_EM29;
        }
        break;
    case OBJ_ID_EM03:
        if (m_Set.field_0x2c & 1) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[20] + (u32)m_pData), 0);
            field_0x564 = OBJ_ID_EM2A;
        }
        break;
    case OBJ_ID_EM04:
        if (m_Set.field_0x2c & 1) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[21] + (u32)m_pData), 0);
            field_0x564 = OBJ_ID_EM2B;
        }
        break;
    case OBJ_ID_EM40:
        if (m_Set.field_0x2c & 1) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[25] + (u32)m_pData), 0);
            field_0x564 = OBJ_ID_EM4A;
        }
        break;
    case OBJ_ID_EM1A:
        if (m_Set.field_0x2c & 1) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[22] + (u32)m_pData), 0);
            field_0x564 = OBJ_ID_EM2C;
        }
        break;
    case OBJ_ID_EM1D:
        if (m_Set.field_0x2c & 1) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[28] + (u32)m_pData), 0);
            field_0x564 = OBJ_ID_EM2E;
        }
        break;
    case OBJ_ID_EM1E:
        if (m_Set.field_0x2c & 1) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[26] + (u32)m_pData), 0);
            field_0x564 = OBJ_ID_EM2F;
        }
        break;
    case OBJ_ID_EM48:
        if (m_Set.field_0x2c & 1) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[29] + (u32)m_pData), 0);
            field_0x564 = OBJ_ID_EM4C;
        }
        break;
    case OBJ_ID_EM49:
        if (m_Set.field_0x2c & 1) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[34] + (u32)m_pData), 0);
            field_0x564 = OBJ_ID_EM4E;
        }
        break;
    case OBJ_ID_EM16:
        if (m_Set.field_0x2c & 1) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[27] + (u32)m_pData), 0);
            field_0x564 = OBJ_ID_EM4B;
        }
        break;
    case OBJ_ID_EM1B:
        if (m_Set.field_0x2c & 1) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[30] + (u32)m_pData), 0);
            field_0x564 = OBJ_ID_EM2D;
        }
        break;
    case OBJ_ID_EM25:
        if (m_Set.field_0x2c & 1) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[31] + (u32)m_pData), 0);
            field_0x564 = OBJ_ID_EM4D;
        }
        break;
    case OBJ_ID_EM42:
        if (m_Set.field_0x2c & 1) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[32] + (u32)m_pData), 0);
            field_0x564 = OBJ_ID_EM43;
        }
        break;
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
        if (m_Set.field_0x2c & 1) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[23] + (u32)m_pData), 0);
            field_0x564 = OBJ_ID_EM71;
        }
        if (m_Set.field_0x2c & 2) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[23] + (u32)m_pData), 1);
            field_0x564 = OBJ_ID_EM72;
        }
        if (m_Set.field_0x2c & 4) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[23] + (u32)m_pData), 2);
            field_0x564 = OBJ_ID_EM73;
        }
        break;
    case OBJ_ID_EM5A:
        if (m_Set.field_0x2c & 1) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[37] + (u32)m_pData), 0);
        }
        if (m_Set.field_0x2c & 2) {
                        m_TransFlag |= TRANS_TEX_EXCHANGE;
                        setTextureExchange(pTex, (void *)(m_pData[37] + (u32)m_pData), 1);
        }
        break;
    }
    if (pTex) {
        return setupModel((SCR_HEADER *)pModel, (u32)pTex, 0, 0);
    }
    return 0;
}

void cEm00::Release() {
    int i;

    func_00208260();
    releaseCloth();
    if (g_DmgManage.ReleaseDamageTake(m_pDamageTake)) {
        m_pDamageTake = 0;
        for (i = 0; i < 5; i++) {
            m_DamageTakeColl[i] = -1;
        }
    }
    if (g_DmgManage.ReleaseDamageGive(field_0x670)) {
        field_0x670 = 0;
        field_0x674 = -1;
    }
    if (g_DmgManage.ReleaseDamageGive(field_0x678)) {
        field_0x678 = 0;
        field_0x67c = -1;
    }
    if (g_DmgManage.ReleaseDamageGive(field_0x680)) {
        field_0x680 = 0;
        field_0x684 = -1;
    }
    if (g_DmgManage.ReleaseDamageGive(field_0x688)) {
        field_0x688 = 0;
        field_0x68c = -1;
    }
    if (g_DmgManage.ReleaseDamageGive(field_0x690)) {
        field_0x690 = 0;
        field_0x694 = -1;
    }
    if (field_0x6ec) {
        field_0x6ec->dieCommon();
        field_0x6ec = 0;
    }
    if (field_0x6f0) {
        field_0x6f0->dieCommon();
        field_0x6f0 = 0;
    }
    if (field_0x6f8) {
        field_0x6f8->dieCommon();
        field_0x6f8 = 0;
    }
    if (field_0x6fc) {
        field_0x6fc->dieCommon();
        field_0x6fc = 0;
    }
    if (field_0x700) {
        field_0x700->dieCommon();
        field_0x700 = 0;
    }
    if (field_0x704) {
        field_0x704->dieCommon();
        field_0x704 = 0;
    }
    if (field_0x708) {
        field_0x708->dieCommon();
        field_0x708 = 0;
    }
    if (field_0x734) {
        field_0x734->dieCommon();
        field_0x734 = 0;
    }
    if (field_0x6f4) {
        field_0x6f4->dieCommon();
        field_0x6f4 = 0;
    }
    if (field_0x70c) {
        field_0x70c->dieCommon();
        field_0x70c = 0;
    }
    if (field_0x730) {
        field_0x730->dieCommon();
        field_0x730 = 0;
    }
    if (field_0x738) {
        field_0x738->dieCommon();
        field_0x738 = 0;
    }
    if (field_0x1964) {
        ReleaseObj(field_0x1964);
        field_0x1964 = 0;
    }
    if (field_0x1968) {
        ReleaseObj(field_0x1968);
        field_0x1968 = 0;
    }
    if (field_0x196c) {
        ReleaseObj(field_0x196c);
        field_0x196c = 0;
    }
    if (field_0x1970) {
        ReleaseObj(field_0x1970);
        field_0x196c = 0;
    }
    if (field_0x1974) {
        ReleaseObj(field_0x1974);
        field_0x196c = 0;
    }
    if (field_0x196c) {
        ReleaseObj(field_0x196c);
        field_0x196c = 0;
    }
    if (field_0x73c) {
        ReleaseObj(field_0x73c);
        field_0x73c = 0;
    }
    if (m_pEm63) {
        ReleaseObj(m_pEm63);
        m_pEm63 = 0;
    }
    if (m_pEm66) {
        ReleaseObj(m_pEm66);
        m_pEm66 = 0;
    }
    if (m_pEm6b) {
        ReleaseObj(m_pEm6b);
        m_pEm6b = 0;
    }
    if (m_pEm6c) {
        ReleaseObj(m_pEm6c);
        m_pEm6c = 0;
    }
    if (m_pEm6c2) {
        ReleaseObj(m_pEm6c2);
        m_pEm6c2 = 0;
    }
    for (i = 0; i < 2; i++) {
        if (field_0x754[i]) {
            ReleaseObj(field_0x754[i]);
            field_0x754[i] = 0;
        }
    }
    g_CollSolidManage.ReleaseUnit(this);
}

INCLUDE_ASM(Move__5cEm00);

/* ---- what it does next ---- */

INCLUDE_ASM(ckDamage__5cEm00);

int cEm00::func_0020CAC8(int a) {
    pl00 *pPl = (pl00 *)Getplayer();
    int isOk;

    switch (field_0x17bc) {
    case 0:
    default:
        return 0;
    case 1:
        if (irand() & 1) {
            return 0;
        }
        break;
    case 2:
        break;
    }
    if (g_HeatSys.m_HeatMode) {
        return 0;
    }
    if (pPl->func_0012C748()) {
        return 0;
    }
    if (isDizzy()) {
        return 0;
    }
    if (field_0x3ac & 0x100) {
        return 0;
    }
    if (m_HpOld <= 0) {
        return 0;
    }
    if (m_PlayerAngAbs > PI * 0.75f) {
        return 0;
    }
    if (m_MotionSpeed < 1.0f) {
        return 0;
    }
    if (field_0x1740 > 0.0f) {
        return 0;
    }
    if (field_0x3ac & 8) {
        return 0;
    }
    if (field_0x3ac & 0x20) {
        return 0;
    }
    if (field_0x3ac & 4) {
        return 0;
    }
    switch (m_pDamageTake->getNo46()) {
    case 23:
    case 24:
    case 27:
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            isOk = irand() % 8 == 0;
            break;
        case 2:
            isOk = irand() % 6 == 0;
            break;
        case 3:
        case 4:
            isOk = irand() % 4 == 0;
            break;
        case 5:
            isOk = irand() % 3 == 0;
            break;
        }
        if (a == 1) {
            isOk = 1;
        }
        if (isOk) {
            setRno(0, 70, 0, 0);
            return 1;
        }
        return 0;
    default:
        return 0;
    }
}

int cEm00::func_0020CD00() {
    pl00 *pPl = (pl00 *)Getplayer();
    int isOk;

    if (!(m_Flag2 & FLAG2_SUNGLASS_OFF)) {
        if (g_HeatSys.m_HeatMode) {
            return 0;
        }
        if (pPl->func_0012C748()) {
            return 0;
        }
    }
    if (isDizzy()) {
        return 0;
    }
    if (field_0x3ac & 0x100) {
        return 0;
    }
    if (m_HpOld <= 0) {
        return 0;
    }
    if (m_PlayerAngAbs > PI * 0.75f) {
        return 0;
    }
    if (m_MotionSpeed < 1.0f) {
        return 0;
    }
    if (field_0x1740 > 0.0f) {
        return 0;
    }
    if (field_0x3ac & 8) {
        return 0;
    }
    if (field_0x3ac & 0x20) {
        return 0;
    }
    if (field_0x3ac & 4) {
        return 0;
    }
    switch (m_pDamageTake->getNo46()) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
    case 12:
    case 13:
    case 14:
    case 15:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 43:
    case 45:
        break;
    case 28:
    case 44:
    case 48:
    case 54:
    case 82:
    case 85:
    default:
        return 0;
    }
    switch (field_0x564) {
    default:
        switch (m_pDamageTake->getNo46()) {
        default:
            switch (field_0x17b9) {
            case 0:
            default:
                isOk = 0;
                break;
            case 1:
                if (CoreSave.getGameLevel() >= 2) {
                    if (irand() % 32 == 3) {
                        isOk = 1;
                    } else {
                        isOk = 0;
                    }
                } else {
                    isOk = 0;
                }
                break;
            case 2:
            case 3:
                if (CoreSave.getGameLevel() >= 2) {
                    if (irand() % 16 == 3) {
                        isOk = 1;
                    } else {
                        isOk = 0;
                    }
                } else {
                    if (irand() % 32 == 3) {
                        isOk = 1;
                    } else {
                        isOk = 0;
                    }
                }
                break;
            }
            break;
        case 12:
        case 13:
        case 15:
            switch (field_0x17b9) {
            case 0:
            default:
                isOk = 0;
                break;
            case 1:
                if (CoreSave.getGameLevel() >= 2) {
                    if (irand() % 32 == 3) {
                        isOk = 1;
                    } else {
                        isOk = 0;
                    }
                } else {
                    isOk = 0;
                }
                break;
            case 2:
                if (CoreSave.getGameLevel() >= 2) {
                    if (irand() % 16 == 3) {
                        isOk = 1;
                    } else {
                        isOk = 0;
                    }
                } else {
                    if (irand() % 32 == 3) {
                        isOk = 1;
                    } else {
                        isOk = 0;
                    }
                }
                break;
            case 3:
                if (CoreSave.getGameLevel() >= 2) {
                    if (irand() % 3 == 2) {
                        isOk = 1;
                    } else {
                        isOk = 0;
                    }
                } else {
                    if (irand() % 8 == 3) {
                        isOk = 1;
                    } else {
                        isOk = 0;
                    }
                }
                break;
            }
            if (m_Flag2 & FLAG2_SUNGLASS_OFF) {
                isOk = 1;
            }
            break;
        case 21:
        case 22:
        case 23:
        case 24:
        case 27:
            switch (field_0x17b9) {
            case 0:
            default:
                isOk = 0;
                break;
            case 1:
                if (CoreSave.getGameLevel() >= 2) {
                    if (irand() % 8 == 0) {
                        isOk = 1;
                    } else {
                        isOk = 0;
                    }
                } else {
                    isOk = 0;
                }
                break;
            case 2:
            case 3:
                if (irand() % 4 == 0) {
                    isOk = 1;
                } else {
                    isOk = 0;
                }
                break;
            }
            if (m_Flag2 & FLAG2_SUNGLASS_OFF) {
                isOk = 1;
            }
            break;
        case 28:
        case 44:
        case 48:
        case 54:
        case 82:
        case 85:
            isOk = 0;
            break;
        }
        if (isOk) {
            setHp(m_HpOld);
            field_0x17c4 = -1;
            field_0x17c8 = 0;
            setRno(0, 10, 0, 0);
            return 1;
        }
        return 0;
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
        if (irand() % 8 == 3) {
            setHp(m_HpOld);
            field_0x17c4 = -1;
            field_0x17c8 = 0;
            setRno(0, 18, 0, 1);
            return 1;
        }
        return 0;
    }
}

INCLUDE_ASM(func_0020D138__5cEm00);

/* ---- what it does next; the choice of the state while it acts (m_Rno0 0 and 3) ---- */

INCLUDE_ASM(func_0020D140__5cEm00);

INCLUDE_ASM(func_0020D398__5cEm00);

int cEm00::func_0020DA18() {
    pl00 *pPl = (pl00 *)Getplayer();
    int isOk;
    int num;
    u32 max;

    if (g_HeatSys.m_HeatMode) {
        return 0;
    }
    if (isDizzy()) {
        return 0;
    }
    if (field_0x3ac & 0x100) {
        return 0;
    }
    if (m_HpOld <= 0) {
        return 0;
    }
    if (field_0x1740 > 0.0f) {
        return 0;
    }
    if (pPl->func_0012C748()) {
        return 0;
    }
    if (bitCkTop(Sys.m_Flag58c, 144) || bitCkTop(Sys.m_Flag58c, 145)) {
        if (Sys.m_RoomNo == 0x45 && field_0x564 == OBJ_ID_EM50) {
            return 0;
        }
    }
    switch (m_pDamageTake->getNo46()) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 14:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 43:
    case 45:
        switch (field_0x17b8) {
        case 0:
        default:
            isOk = 0;
            break;
        case 1:
            if (irand() % 6 == 0) {
                isOk = 1;
            } else {
                isOk = 0;
            }
            break;
        case 2:
            if (irand() % 4 == 0) {
                isOk = 1;
            } else {
                isOk = 0;
            }
            break;
        }
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        switch (field_0x17b8) {
        case 0:
        default:
            isOk = 0;
            break;
        case 1:
            max = 10;
            switch (field_0x1867) {
            case 0:
                num = 1;
                break;
            case 1:
                num = 3;
                break;
            case 2:
                num = 7;
                break;
            case 3:
            case 4:
            default:
                num = 8;
                break;
            }
            isOk = irand() % max < num;
            break;
        case 2:
            max = 10;
            switch (field_0x1867) {
            case 0:
                num = 3;
                break;
            case 1:
                num = 5;
                break;
            case 2:
                num = 8;
                break;
            default:
                num = 9;
                break;
            }
            isOk = irand() % max < num;
            break;
        }
        break;
    case 28:
    case 44:
    case 48:
    case 54:
    case 82:
    case 85:
    default:
        isOk = 0;
        break;
    }
    if (isOk) {
        setHp(m_HpOld);
        m_MutekiTime = 2.0f;
        field_0x17c4 = -1;
        field_0x17c8 = 0;
        field_0x1867 = 0;
        if (field_0x564 == OBJ_ID_EM60) {
            setRno(0, 10, 0, 0);
        } else {
            setRno(1, 9, 0, 0);
        }
        return 1;
    }
    return 0;
}

INCLUDE_ASM(func_0020DCF0__5cEm00);

INCLUDE_ASM(func_0020E480__5cEm00);

INCLUDE_ASM(func_0020EF08__5cEm00);

void cEm00::clearBlows() {
    field_0x670->setNo46(0);
    field_0x670->m_Damage = 0;
    field_0x670->SetDamageCollActive(false);
    field_0x678->setNo46(0);
    field_0x678->m_Damage = 0;
    field_0x678->SetDamageCollActive(false);
    field_0x680->setNo46(0);
    field_0x680->m_Damage = 0;
    field_0x680->SetDamageCollActive(false);
    field_0x688->setNo46(0);
    field_0x688->m_Damage = 0;
    field_0x688->SetDamageCollActive(false);
    field_0x690->setNo46(0);
    field_0x690->m_Damage = 0;
    field_0x690->SetDamageCollActive(false);
}

INCLUDE_ASM(func_0020F3C0__5cEm00);

/* ---- acting: states 0 to 3 ---- */

INCLUDE_ASM(func_0020FBB8__5cEm00);

void cEm00::func_00210EE8() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_Flag |= FLAG_LOOK_PLAYER;
    g_CollSolidManage.SetActive(this, 0);
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        m_Flag |= 0x8000;
        switch (field_0x564) {
        default:
            motion = m_pData[38] + (u32)m_pData;
            seq = m_pData[39] + (u32)m_pData;
            break;
        case OBJ_ID_EM02:
        case OBJ_ID_EM03:
        case OBJ_ID_EM13:
        case OBJ_ID_EM16:
        case OBJ_ID_EM17:
        case OBJ_ID_EM29:
        case OBJ_ID_EM2A:
        case OBJ_ID_EM4B:
            motion = m_pData[402] + (u32)m_pData;
            seq = m_pData[39] + (u32)m_pData;
            break;
        case OBJ_ID_EM42:
        case OBJ_ID_EM43:
        case OBJ_ID_EM44:
            motion = m_pData[3443] + (u32)m_pData;
            seq = m_pData[3444] + (u32)m_pData;
            break;
        case OBJ_ID_EM56:
        case OBJ_ID_EM7E:
            motion = m_pData[2411] + (u32)m_pData;
            seq = m_pData[2412] + (u32)m_pData;
            break;
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
        case OBJ_ID_EM1A:
        case OBJ_ID_EM1B:
        case OBJ_ID_EM1C:
        case OBJ_ID_EM1D:
        case OBJ_ID_EM1E:
        case OBJ_ID_EM2C:
        case OBJ_ID_EM2D:
        case OBJ_ID_EM2E:
        case OBJ_ID_EM2F:
        case OBJ_ID_EM48:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4C:
        case OBJ_ID_EM4E:
        case OBJ_ID_EM5A:
            motion = m_pData[1066] + (u32)m_pData;
            seq = m_pData[1067] + (u32)m_pData;
            break;
        case OBJ_ID_EM25:
        case OBJ_ID_EM4D:
            motion = m_pData[3874] + (u32)m_pData;
            seq = m_pData[3875] + (u32)m_pData;
            break;
        case OBJ_ID_EM52:
            motion = m_pData[2363] + (u32)m_pData;
            seq = m_pData[2364] + (u32)m_pData;
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
            motion = m_pData[522] + (u32)m_pData;
            seq = m_pData[523] + (u32)m_pData;
            break;
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[2028] + (u32)m_pData;
            seq = m_pData[2029] + (u32)m_pData;
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            motion = m_pData[1596] + (u32)m_pData;
            seq = m_pData[1597] + (u32)m_pData;
            break;
        case OBJ_ID_EM60:
            motion = m_pData[3086] + (u32)m_pData;
            seq = m_pData[3087] + (u32)m_pData;
            break;
        case OBJ_ID_EM64:
            motion = m_pData[3227] + (u32)m_pData;
            seq = m_pData[3228] + (u32)m_pData;
            break;
        case OBJ_ID_EM65:
            motion = m_pData[3529] + (u32)m_pData;
            seq = m_pData[3530] + (u32)m_pData;
            if (m_pEm66) {
                m_pEm66->setMotion(0);
            }
            break;
        case OBJ_ID_EM6A:
            motion = m_pData[3917] + (u32)m_pData;
            seq = m_pData[3918] + (u32)m_pData;
            break;
        case OBJ_ID_EM0C:
        case OBJ_ID_EM4F:
            motion = m_pData[1963] + (u32)m_pData;
            seq = m_pData[1964] + (u32)m_pData;
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
            motion = m_pData[1368] + (u32)m_pData;
            seq = m_pData[1369] + (u32)m_pData;
            break;
        case OBJ_ID_EM41:
            motion = m_pData[3712] + (u32)m_pData;
            seq = m_pData[3713] + (u32)m_pData;
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            motion = m_pData[3334] + (u32)m_pData;
            seq = m_pData[3335] + (u32)m_pData;
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            seq = m_pData[1007] + (u32)m_pData;
            motion = seq;
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            motion = m_pData[1776] + (u32)m_pData;
            seq = m_pData[1777] + (u32)m_pData;
            break;
        case OBJ_ID_EM23:
            motion = m_pData[2894] + (u32)m_pData;
            seq = m_pData[2895] + (u32)m_pData;
            break;
        case OBJ_ID_EM75:
        case OBJ_ID_EM76:
            motion = m_pData[2205] + (u32)m_pData;
            seq = m_pData[2206] + (u32)m_pData;
            break;
        }
        if (field_0x6ec) {
            m_Rno3 = 0;
            motion = m_pData[275] + (u32)m_pData;
            seq = m_pData[276] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 0, 0.0f, flag, 0);
        m_WorkVec[0] = *m_pPos;
        m_Rno2++;
    case 1:
        if (m_Color.w > 0.0f) {
            moveMotion(this);
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
            m_pPos->x = (m_pPos->x * 0.99f) + (m_WorkVec[0].x * 0.01f);
            m_pPos->z = (m_pPos->z * 0.99f) + (m_WorkVec[0].z * 0.01f);
        }
        if (m_Flag & FLAG_START_ACTION) {
            field_0x6d0 = *m_pPos;
            field_0x6e0 = m_Rot.y;
            setRno(0, 0x75, 0, 0);
        }
        if (field_0x16c0 > 0.0f) {
            field_0x6d0 = *m_pPos;
            field_0x6e0 = m_Rot.y;
            setRno(0, 0x75, 0, 0);
        }
        break;
    }
}

INCLUDE_ASM(func_002112F0__5cEm00);

INCLUDE_ASM(func_00211C08__5cEm00);

/* ---- acting: states 4 to 10 ---- */

INCLUDE_ASM(func_00212C08__5cEm00);

void cEm00::func_002130C8() {
    u16 flag;
    u32 motion;
    u32 seq;
    f32 distSq;
    int isNext = 1;

    switch (field_0x564) {
    case OBJ_ID_EM0F:
    case OBJ_ID_EM10:
    case OBJ_ID_EM11:
    case OBJ_ID_EM26:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
        break;
    default:
        m_Flag |= FLAG_LOOK_PLAYER;
        break;
    }
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            motion = m_pData[44] + (u32)m_pData;
            seq = m_pData[45] + (u32)m_pData;
            break;
        case OBJ_ID_EM02:
        case OBJ_ID_EM03:
        case OBJ_ID_EM13:
        case OBJ_ID_EM16:
        case OBJ_ID_EM17:
        case OBJ_ID_EM29:
        case OBJ_ID_EM2A:
        case OBJ_ID_EM4B:
            motion = m_pData[404] + (u32)m_pData;
            seq = m_pData[405] + (u32)m_pData;
            break;
        case OBJ_ID_EM42:
        case OBJ_ID_EM43:
        case OBJ_ID_EM44:
            motion = m_pData[3445] + (u32)m_pData;
            seq = m_pData[3446] + (u32)m_pData;
            break;
        case OBJ_ID_EM56:
        case OBJ_ID_EM7E:
            motion = m_pData[2423] + (u32)m_pData;
            seq = m_pData[2424] + (u32)m_pData;
            break;
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
        case OBJ_ID_EM1A:
        case OBJ_ID_EM1B:
        case OBJ_ID_EM1C:
        case OBJ_ID_EM1D:
        case OBJ_ID_EM1E:
        case OBJ_ID_EM2C:
        case OBJ_ID_EM2D:
        case OBJ_ID_EM2E:
        case OBJ_ID_EM2F:
        case OBJ_ID_EM48:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4C:
        case OBJ_ID_EM4E:
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            motion = m_pData[1068] + (u32)m_pData;
            seq = m_pData[1069] + (u32)m_pData;
            break;
        case OBJ_ID_EM25:
        case OBJ_ID_EM4D:
            motion = m_pData[3876] + (u32)m_pData;
            seq = m_pData[3877] + (u32)m_pData;
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
            motion = m_pData[524] + (u32)m_pData;
            seq = m_pData[525] + (u32)m_pData;
            break;
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[2030] + (u32)m_pData;
            seq = m_pData[2031] + (u32)m_pData;
            break;
        case OBJ_ID_EM0C:
        case OBJ_ID_EM4F:
            motion = m_pData[1965] + (u32)m_pData;
            seq = m_pData[1966] + (u32)m_pData;
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
            motion = m_pData[1370] + (u32)m_pData;
            seq = m_pData[1371] + (u32)m_pData;
            break;
        case OBJ_ID_EM41:
            motion = m_pData[3714] + (u32)m_pData;
            seq = m_pData[3715] + (u32)m_pData;
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            motion = m_pData[3336] + (u32)m_pData;
            seq = m_pData[3337] + (u32)m_pData;
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            motion = m_pData[1598] + (u32)m_pData;
            seq = m_pData[1599] + (u32)m_pData;
            break;
        case OBJ_ID_EM60:
            motion = m_pData[3088] + (u32)m_pData;
            seq = m_pData[3089] + (u32)m_pData;
            break;
        case OBJ_ID_EM64:
            motion = m_pData[3229] + (u32)m_pData;
            seq = m_pData[3230] + (u32)m_pData;
            break;
        case OBJ_ID_EM65:
            motion = m_pData[3533] + (u32)m_pData;
            if (m_TgtDistSq > 64.0f && (irand() & 1)) {
                seq = m_pData[3535] + (u32)m_pData;
                if (m_pEm66) {
                    m_pEm66->setMotion(5);
                }
            } else {
                seq = m_pData[3534] + (u32)m_pData;
                if (m_pEm66) {
                    m_pEm66->setMotion(4);
                }
            }
            break;
        case OBJ_ID_EM6A:
            motion = m_pData[3917] + (u32)m_pData;
            seq = m_pData[3918] + (u32)m_pData;
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            motion = m_pData[832] + (u32)m_pData;
            seq = m_pData[833] + (u32)m_pData;
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
            motion = m_pData[1778] + (u32)m_pData;
            seq = m_pData[1779] + (u32)m_pData;
            break;
        case OBJ_ID_EM23:
            motion = m_pData[2898] + (u32)m_pData;
            seq = m_pData[2899] + (u32)m_pData;
            break;
        case OBJ_ID_EM75:
        case OBJ_ID_EM76:
            motion = m_pData[2207] + (u32)m_pData;
            seq = m_pData[2208] + (u32)m_pData;
            break;
        }
        if (field_0x6ec) {
            motion = m_pData[277] + (u32)m_pData;
            seq = m_pData[278] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_WorkI[1] = irand() % 60 + 120;
        m_Rno2++;
    case 1:
        SetTgtTurn(field_0x16a0, m_MotionSpeed * (PI / 32.0f));
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & 0x20) {
            isNext = 0;
        }
        if (isNext) {
            distSq = 16.0f;
            switch (field_0x564) {
            case OBJ_ID_EM64:
                distSq = 1.0f;
                if (m_PlayerAng < 0.34906584f) {
                    distSq = 9.0f;
                }
                break;
            case OBJ_ID_EM65:
                distSq = 1.0f;
                break;
            case OBJ_ID_EM6A:
            default:
                break;
            }
            switch (CoreSave.getGameLevel()) {
            case 1:
            default:
                if (field_0x16d8 < 1) {
                    distSq = 2.25f;
                }
                break;
            case 2:
                if (field_0x16d8 < 2) {
                    distSq = 2.25f;
                }
                break;
            case 3:
                if (field_0x16d8 < 3) {
                    distSq = 2.25f;
                }
                break;
            case 4:
                if (field_0x16d8 < 3) {
                    distSq = 2.25f;
                }
                break;
            case 5:
                if (field_0x16d8 < 3) {
                    distSq = 2.25f;
                }
                break;
            }
            if (field_0x16d8 >= 3) {
                distSq = 49.0f;
            }
            if (field_0x16d8 >= 6) {
                distSq = 121.0f;
            }
            if (field_0x564 == OBJ_ID_EM64) {
                distSq = 64.0f;
            }
            if (m_TgtDistSq < distSq) {
                setNextAfterAttack();
                return;
            }
        }
        switch (field_0x564) {
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            if (m_WorkI[1]) {
                m_WorkI[1]--;
            } else {
                m_WorkI[1] = irand() % 60 + 120;
                Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
            }
            break;
        }
        break;
    }
    if (Getplayer()->m_Hp <= 0 || g_EmManage.field_0x5b5 || g_EmManage.CkPlCatched()) {
        setNextAfterAttack();
        return;
    }
    if (isNext && setNextAttack()) {
        return;
    }
    if (m_AngerTime > 0) {
        if (m_TgtDistSq > 64.0f && (field_0x564 == OBJ_ID_EM50 || field_0x564 == OBJ_ID_EM51)) {
            setRno(0, 11, 0, 0);
        } else {
            setRno(0, 6, 0, 0);
        }
        return;
    }
    if (ckClimbWall()) {
        return;
    }
    ckJumpUp();
}

void cEm00::func_00213710() {
    u16 flag;
    u32 motion;
    u32 seq;
    f32 distSq;

    m_Flag |= FLAG_LOOK_PLAYER;
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            motion = m_pData[48] + (u32)m_pData;
            seq = m_pData[49] + (u32)m_pData;
            break;
        case OBJ_ID_EM02:
        case OBJ_ID_EM03:
        case OBJ_ID_EM13:
        case OBJ_ID_EM16:
        case OBJ_ID_EM17:
        case OBJ_ID_EM29:
        case OBJ_ID_EM2A:
        case OBJ_ID_EM4B:
            motion = m_pData[408] + (u32)m_pData;
            seq = m_pData[409] + (u32)m_pData;
            break;
        case OBJ_ID_EM42:
        case OBJ_ID_EM43:
        case OBJ_ID_EM44:
            motion = m_pData[3449] + (u32)m_pData;
            seq = m_pData[3450] + (u32)m_pData;
            break;
        case OBJ_ID_EM56:
        case OBJ_ID_EM7E:
            if (m_Flag2 & FLAG2_SUNGLASS_OFF) {
                motion = m_pData[2429] + (u32)m_pData;
                seq = m_pData[2430] + (u32)m_pData;
            } else {
                motion = m_pData[2427] + (u32)m_pData;
                seq = m_pData[2428] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
        case OBJ_ID_EM1A:
        case OBJ_ID_EM1B:
        case OBJ_ID_EM1C:
        case OBJ_ID_EM1D:
        case OBJ_ID_EM1E:
        case OBJ_ID_EM2C:
        case OBJ_ID_EM2D:
        case OBJ_ID_EM2E:
        case OBJ_ID_EM2F:
        case OBJ_ID_EM48:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4C:
        case OBJ_ID_EM4E:
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            motion = m_pData[1072] + (u32)m_pData;
            seq = m_pData[1073] + (u32)m_pData;
            break;
        case OBJ_ID_EM25:
        case OBJ_ID_EM4D:
            motion = m_pData[3880] + (u32)m_pData;
            seq = m_pData[3881] + (u32)m_pData;
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
            motion = m_pData[528] + (u32)m_pData;
            seq = m_pData[529] + (u32)m_pData;
            break;
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[2034] + (u32)m_pData;
            seq = m_pData[2035] + (u32)m_pData;
            break;
        case OBJ_ID_EM0C:
        case OBJ_ID_EM4F:
            motion = m_pData[1969] + (u32)m_pData;
            seq = m_pData[1970] + (u32)m_pData;
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
            motion = m_pData[1374] + (u32)m_pData;
            seq = m_pData[1375] + (u32)m_pData;
            break;
        case OBJ_ID_EM41:
            motion = m_pData[3718] + (u32)m_pData;
            seq = m_pData[3719] + (u32)m_pData;
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            motion = m_pData[3340] + (u32)m_pData;
            seq = m_pData[3341] + (u32)m_pData;
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            motion = m_pData[1602] + (u32)m_pData;
            seq = m_pData[1603] + (u32)m_pData;
            break;
        case OBJ_ID_EM60:
            motion = m_pData[3092] + (u32)m_pData;
            seq = m_pData[3093] + (u32)m_pData;
            break;
        case OBJ_ID_EM64:
            motion = m_pData[3229] + (u32)m_pData;
            seq = m_pData[3230] + (u32)m_pData;
            break;
        case OBJ_ID_EM65:
            motion = m_pData[3533] + (u32)m_pData;
            if (m_TgtDistSq > 64.0f && (irand() & 1)) {
                seq = m_pData[3535] + (u32)m_pData;
                if (m_pEm66) {
                    m_pEm66->setMotion(5);
                }
            } else {
                seq = m_pData[3534] + (u32)m_pData;
                if (m_pEm66) {
                    m_pEm66->setMotion(4);
                }
            }
            break;
        case OBJ_ID_EM6A:
            motion = m_pData[3917] + (u32)m_pData;
            seq = m_pData[3918] + (u32)m_pData;
            break;
        case OBJ_ID_EM0F:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 6, *this, 0, 0, 0, 0);
            motion = m_pData[836] + (u32)m_pData;
            seq = m_pData[837] + (u32)m_pData;
            break;
        case OBJ_ID_EM10:
        case OBJ_ID_EM26:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 6, *this, 0, 0, 0, 0);
            motion = m_pData[846] + (u32)m_pData;
            seq = m_pData[847] + (u32)m_pData;
            break;
        case OBJ_ID_EM11:
            motion = m_pData[2325] + (u32)m_pData;
            seq = m_pData[2326] + (u32)m_pData;
            break;
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            motion = m_pData[2133] + (u32)m_pData;
            seq = m_pData[2134] + (u32)m_pData;
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
            motion = m_pData[1780] + (u32)m_pData;
            seq = m_pData[1781] + (u32)m_pData;
            break;
        case OBJ_ID_EM23:
            motion = m_pData[2901] + (u32)m_pData;
            seq = m_pData[2902] + (u32)m_pData;
            break;
        case OBJ_ID_EM75:
        case OBJ_ID_EM76:
            motion = m_pData[2211] + (u32)m_pData;
            seq = m_pData[2212] + (u32)m_pData;
            break;
        }
        if (field_0x6ec) {
            motion = m_pData[302] + (u32)m_pData;
            seq = m_pData[303] + (u32)m_pData;
            if (field_0x6ec->m_Id == OBJ_ID_OMB7) {
                motion = m_pData[317] + (u32)m_pData;
                seq = m_pData[318] + (u32)m_pData;
                Snd.SeCall(SE_BLK_2, 100, *this, 0, 0, 0, 0);
            }
        }
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_WorkI[0] = 90;
        m_WorkI[1] = irand() % 60 + 120;
        m_Rno2++;
    case 1:
        distSq = 16.0f;
        SetTgtTurn(field_0x16a0, m_MotionSpeed * (PI / 12.0f));
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            if (field_0x16d8 < 1) {
                distSq = 2.25f;
            }
            break;
        case 2:
            if (field_0x16d8 < 2) {
                distSq = 2.25f;
            }
            break;
        case 3:
            if (field_0x16d8 < 3) {
                distSq = 2.25f;
            }
            break;
        case 4:
            if (field_0x16d8 < 3) {
                distSq = 2.25f;
            }
            break;
        case 5:
            if (field_0x16d8 < 3) {
                distSq = 2.25f;
            }
            break;
        }
        if (field_0x16d8 >= 3) {
            distSq = 49.0f;
        }
        if (field_0x16d8 >= 6) {
            distSq = 121.0f;
        }
        switch (field_0x564) {
        case OBJ_ID_EM64:
            distSq = 1.0f;
            if (m_PlayerAng < 0.34906584f) {
                distSq = 9.0f;
            }
            break;
        case OBJ_ID_EM65:
            distSq = 1.0f;
            break;
        }
        if (m_TgtDistSq < distSq) {
            setNextAfterAttack();
        }
        if (m_WorkI[0]) {
            m_WorkI[0]--;
        } else {
            switch (field_0x564) {
            case OBJ_ID_EM0A:
            case OBJ_ID_EM45:
            case OBJ_ID_EM50:
            case OBJ_ID_EM78:
            case OBJ_ID_EM79:
                setRno(0, 102, 0, 0);
                break;
            }
        }
        switch (field_0x564) {
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            if (m_WorkI[1]) {
                m_WorkI[1]--;
            } else {
                m_WorkI[1] = irand() % 60 + 120;
                Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 6, *this, 0, 0, 0, 0);
            }
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            if (m_WorkI[1]) {
                m_WorkI[1]--;
            } else {
                m_WorkI[1] = irand() % 60 + 120;
                Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
            }
            break;
        }
        break;
    }
    if (Getplayer()->m_Hp <= 0 || g_EmManage.field_0x5b5 || g_EmManage.CkPlCatched()) {
        setNextAfterAttack();
        return;
    }
    if (setNextAttack()) {
        return;
    }
    if (ckClimbWall()) {
        return;
    }
    ckJumpUp();
}

void cEm00::func_00213EA8() {
    u16 flag;
    u32 motion;
    u32 seq;
    int isNext = 1;

    switch (field_0x564) {
    case OBJ_ID_EM0F:
    case OBJ_ID_EM10:
    case OBJ_ID_EM11:
    case OBJ_ID_EM26:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
        break;
    default:
        m_Flag |= FLAG_LOOK_PLAYER;
        break;
    }
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            motion = m_pData[46] + (u32)m_pData;
            seq = m_pData[47] + (u32)m_pData;
            break;
        case OBJ_ID_EM02:
        case OBJ_ID_EM03:
        case OBJ_ID_EM13:
        case OBJ_ID_EM16:
        case OBJ_ID_EM17:
        case OBJ_ID_EM29:
        case OBJ_ID_EM2A:
        case OBJ_ID_EM4B:
            motion = m_pData[406] + (u32)m_pData;
            seq = m_pData[407] + (u32)m_pData;
            break;
        case OBJ_ID_EM42:
        case OBJ_ID_EM43:
        case OBJ_ID_EM44:
            motion = m_pData[3447] + (u32)m_pData;
            seq = m_pData[3448] + (u32)m_pData;
            break;
        case OBJ_ID_EM56:
        case OBJ_ID_EM7E:
            motion = m_pData[2425] + (u32)m_pData;
            seq = m_pData[2426] + (u32)m_pData;
            break;
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
        case OBJ_ID_EM1A:
        case OBJ_ID_EM1B:
        case OBJ_ID_EM1C:
        case OBJ_ID_EM1D:
        case OBJ_ID_EM1E:
        case OBJ_ID_EM2C:
        case OBJ_ID_EM2D:
        case OBJ_ID_EM2E:
        case OBJ_ID_EM2F:
        case OBJ_ID_EM48:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4C:
        case OBJ_ID_EM4E:
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            motion = m_pData[1070] + (u32)m_pData;
            seq = m_pData[1071] + (u32)m_pData;
            break;
        case OBJ_ID_EM25:
        case OBJ_ID_EM4D:
            motion = m_pData[3878] + (u32)m_pData;
            seq = m_pData[3879] + (u32)m_pData;
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
            motion = m_pData[526] + (u32)m_pData;
            seq = m_pData[527] + (u32)m_pData;
            break;
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[2032] + (u32)m_pData;
            seq = m_pData[2033] + (u32)m_pData;
            break;
        case OBJ_ID_EM0C:
        case OBJ_ID_EM4F:
            motion = m_pData[1967] + (u32)m_pData;
            seq = m_pData[1968] + (u32)m_pData;
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
            motion = m_pData[1372] + (u32)m_pData;
            seq = m_pData[1373] + (u32)m_pData;
            break;
        case OBJ_ID_EM41:
            motion = m_pData[3716] + (u32)m_pData;
            seq = m_pData[3717] + (u32)m_pData;
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            motion = m_pData[3338] + (u32)m_pData;
            seq = m_pData[3339] + (u32)m_pData;
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            motion = m_pData[1600] + (u32)m_pData;
            seq = m_pData[1601] + (u32)m_pData;
            break;
        case OBJ_ID_EM60:
            motion = m_pData[3090] + (u32)m_pData;
            seq = m_pData[3091] + (u32)m_pData;
            break;
        case OBJ_ID_EM64:
            motion = m_pData[3227] + (u32)m_pData;
            seq = m_pData[3228] + (u32)m_pData;
            break;
        case OBJ_ID_EM65:
            motion = m_pData[3529] + (u32)m_pData;
            seq = m_pData[3530] + (u32)m_pData;
            break;
        case OBJ_ID_EM6A:
            motion = m_pData[3917] + (u32)m_pData;
            seq = m_pData[3918] + (u32)m_pData;
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            motion = m_pData[834] + (u32)m_pData;
            seq = m_pData[835] + (u32)m_pData;
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            motion = m_pData[1792] + (u32)m_pData;
            seq = m_pData[1793] + (u32)m_pData;
            break;
        case OBJ_ID_EM23:
            motion = m_pData[2907] + (u32)m_pData;
            seq = m_pData[2908] + (u32)m_pData;
            break;
        case OBJ_ID_EM75:
        case OBJ_ID_EM76:
            motion = m_pData[2209] + (u32)m_pData;
            seq = m_pData[2210] + (u32)m_pData;
            break;
        }
        if (field_0x6ec) {
            motion = m_pData[279] + (u32)m_pData;
            seq = m_pData[280] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & 0x20) {
            isNext = 0;
        }
        break;
    }
    if (isNext) {
        if (m_Rno3 == 0 && m_TgtDistSq > 9.0f) {
            setNextAfterAttack();
            return;
        }
        if (canAttackAtLevel()) {
            setNextAttack();
        }
    }
}

void cEm00::func_00214298() {
    u16 flag;
    u32 motion;
    u32 seq;
    f32 ang;
    int side;

    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        ang = Turn_dest(*m_pPos, m_Rot.y, field_0x16a0, PI);
        side = 0;
        if (ang > 0.0f) {
            side = 1;
        }
        if (field_0x17c3) {
            side ^= 1;
        }
        m_WorkTime[0] = absF(ang) * (2.0f / PI);
        if (side) {
            switch (field_0x564) {
            case OBJ_ID_EM00:
            default:
                motion = m_pData[57] + (u32)m_pData;
                seq = m_pData[58] + (u32)m_pData;
                break;
            case OBJ_ID_EM02:
            case OBJ_ID_EM03:
            case OBJ_ID_EM13:
            case OBJ_ID_EM16:
            case OBJ_ID_EM17:
            case OBJ_ID_EM29:
            case OBJ_ID_EM2A:
            case OBJ_ID_EM4B:
                motion = m_pData[417] + (u32)m_pData;
                seq = m_pData[418] + (u32)m_pData;
                break;
            case OBJ_ID_EM56:
            case OBJ_ID_EM7E:
                motion = m_pData[2409] + (u32)m_pData;
                seq = m_pData[2410] + (u32)m_pData;
                break;
            case OBJ_ID_EM42:
            case OBJ_ID_EM43:
            case OBJ_ID_EM44:
                motion = m_pData[57] + (u32)m_pData;
                seq = m_pData[58] + (u32)m_pData;
                break;
            case OBJ_ID_EM14:
            case OBJ_ID_EM15:
            case OBJ_ID_EM1A:
            case OBJ_ID_EM1B:
            case OBJ_ID_EM1C:
            case OBJ_ID_EM1D:
            case OBJ_ID_EM1E:
            case OBJ_ID_EM2C:
            case OBJ_ID_EM2D:
            case OBJ_ID_EM2E:
            case OBJ_ID_EM2F:
            case OBJ_ID_EM48:
            case OBJ_ID_EM49:
            case OBJ_ID_EM4C:
            case OBJ_ID_EM4E:
            case OBJ_ID_EM52:
            case OBJ_ID_EM5A:
                motion = m_pData[1077] + (u32)m_pData;
                seq = m_pData[1078] + (u32)m_pData;
                break;
            case OBJ_ID_EM25:
            case OBJ_ID_EM4D:
                motion = m_pData[3888] + (u32)m_pData;
                seq = m_pData[3889] + (u32)m_pData;
                break;
            case OBJ_ID_EM0A:
            case OBJ_ID_EM0B:
            case OBJ_ID_EM0C:
            case OBJ_ID_EM0D:
            case OBJ_ID_EM0E:
            case OBJ_ID_EM18:
            case OBJ_ID_EM45:
            case OBJ_ID_EM46:
            case OBJ_ID_EM47:
            case OBJ_ID_EM4F:
                motion = m_pData[537] + (u32)m_pData;
                seq = m_pData[538] + (u32)m_pData;
                break;
            case OBJ_ID_EM78:
            case OBJ_ID_EM79:
                motion = m_pData[2043] + (u32)m_pData;
                seq = m_pData[2044] + (u32)m_pData;
                break;
            case OBJ_ID_EM05:
            case OBJ_ID_EM06:
            case OBJ_ID_EM07:
            case OBJ_ID_EM08:
            case OBJ_ID_EM24:
                motion = m_pData[1383] + (u32)m_pData;
                seq = m_pData[1384] + (u32)m_pData;
                break;
            case OBJ_ID_EM41:
                motion = m_pData[3726] + (u32)m_pData;
                seq = m_pData[3727] + (u32)m_pData;
                break;
            case OBJ_ID_EM09:
            case OBJ_ID_EM1F:
                motion = m_pData[3347] + (u32)m_pData;
                seq = m_pData[3348] + (u32)m_pData;
                break;
            case OBJ_ID_EM0F:
                if (m_Rno3) {
                    motion = m_pData[850] + (u32)m_pData;
                    seq = m_pData[851] + (u32)m_pData;
                } else {
                    motion = m_pData[844] + (u32)m_pData;
                    seq = m_pData[845] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM10:
            case OBJ_ID_EM11:
            case OBJ_ID_EM26:
            case OBJ_ID_EM70:
            case OBJ_ID_EM71:
            case OBJ_ID_EM72:
            case OBJ_ID_EM73:
            case OBJ_ID_EM74:
                motion = m_pData[850] + (u32)m_pData;
                seq = m_pData[851] + (u32)m_pData;
                break;
            case OBJ_ID_EM50:
            case OBJ_ID_EM51:
                motion = m_pData[1611] + (u32)m_pData;
                seq = m_pData[1612] + (u32)m_pData;
                break;
            case OBJ_ID_EM60:
                motion = m_pData[3100] + (u32)m_pData;
                seq = m_pData[3101] + (u32)m_pData;
                break;
            case OBJ_ID_EM64:
                motion = m_pData[3233] + (u32)m_pData;
                seq = m_pData[3234] + (u32)m_pData;
                break;
            case OBJ_ID_EM65:
                if (m_Flag2 & 0x20000000) {
                    motion = m_pData[3638] + (u32)m_pData;
                    seq = m_pData[3639] + (u32)m_pData;
                } else {
                    motion = m_pData[3540] + (u32)m_pData;
                    seq = m_pData[3541] + (u32)m_pData;
                    if (m_pEm66) {
                        m_pEm66->setMotion(29);
                    }
                }
                break;
            case OBJ_ID_EM75:
            case OBJ_ID_EM76:
                motion = m_pData[2219] + (u32)m_pData;
                seq = m_pData[2220] + (u32)m_pData;
                break;
            case OBJ_ID_EM23:
                motion = m_pData[2905] + (u32)m_pData;
                seq = m_pData[2906] + (u32)m_pData;
                break;
            }
        } else {
            switch (field_0x564) {
            case OBJ_ID_EM00:
            default:
                motion = m_pData[55] + (u32)m_pData;
                seq = m_pData[56] + (u32)m_pData;
                break;
            case OBJ_ID_EM02:
            case OBJ_ID_EM03:
            case OBJ_ID_EM13:
            case OBJ_ID_EM16:
            case OBJ_ID_EM17:
            case OBJ_ID_EM29:
            case OBJ_ID_EM2A:
            case OBJ_ID_EM4B:
                motion = m_pData[415] + (u32)m_pData;
                seq = m_pData[416] + (u32)m_pData;
                break;
            case OBJ_ID_EM56:
            case OBJ_ID_EM7E:
                motion = m_pData[2407] + (u32)m_pData;
                seq = m_pData[2408] + (u32)m_pData;
                break;
            case OBJ_ID_EM42:
            case OBJ_ID_EM43:
            case OBJ_ID_EM44:
                motion = m_pData[55] + (u32)m_pData;
                seq = m_pData[56] + (u32)m_pData;
                break;
            case OBJ_ID_EM14:
            case OBJ_ID_EM15:
            case OBJ_ID_EM1A:
            case OBJ_ID_EM1B:
            case OBJ_ID_EM1C:
            case OBJ_ID_EM1D:
            case OBJ_ID_EM1E:
            case OBJ_ID_EM2C:
            case OBJ_ID_EM2D:
            case OBJ_ID_EM2E:
            case OBJ_ID_EM2F:
            case OBJ_ID_EM48:
            case OBJ_ID_EM49:
            case OBJ_ID_EM4C:
            case OBJ_ID_EM4E:
            case OBJ_ID_EM52:
            case OBJ_ID_EM5A:
                motion = m_pData[1075] + (u32)m_pData;
                seq = m_pData[1076] + (u32)m_pData;
                break;
            case OBJ_ID_EM25:
            case OBJ_ID_EM4D:
                motion = m_pData[3886] + (u32)m_pData;
                seq = m_pData[3887] + (u32)m_pData;
                break;
            case OBJ_ID_EM0A:
            case OBJ_ID_EM0B:
            case OBJ_ID_EM0C:
            case OBJ_ID_EM0D:
            case OBJ_ID_EM0E:
            case OBJ_ID_EM18:
            case OBJ_ID_EM45:
            case OBJ_ID_EM46:
            case OBJ_ID_EM47:
            case OBJ_ID_EM4F:
                motion = m_pData[535] + (u32)m_pData;
                seq = m_pData[536] + (u32)m_pData;
                break;
            case OBJ_ID_EM78:
            case OBJ_ID_EM79:
                motion = m_pData[2041] + (u32)m_pData;
                seq = m_pData[2042] + (u32)m_pData;
                break;
            case OBJ_ID_EM05:
            case OBJ_ID_EM06:
            case OBJ_ID_EM07:
            case OBJ_ID_EM08:
            case OBJ_ID_EM24:
                motion = m_pData[1381] + (u32)m_pData;
                seq = m_pData[1382] + (u32)m_pData;
                break;
            case OBJ_ID_EM41:
                motion = m_pData[3724] + (u32)m_pData;
                seq = m_pData[3725] + (u32)m_pData;
                break;
            case OBJ_ID_EM09:
            case OBJ_ID_EM1F:
                motion = m_pData[3349] + (u32)m_pData;
                seq = m_pData[3350] + (u32)m_pData;
                break;
            case OBJ_ID_EM0F:
                if (m_Rno3) {
                    motion = m_pData[848] + (u32)m_pData;
                    seq = m_pData[849] + (u32)m_pData;
                } else {
                    motion = m_pData[842] + (u32)m_pData;
                    seq = m_pData[843] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM10:
            case OBJ_ID_EM11:
            case OBJ_ID_EM26:
            case OBJ_ID_EM70:
            case OBJ_ID_EM71:
            case OBJ_ID_EM72:
            case OBJ_ID_EM73:
            case OBJ_ID_EM74:
                motion = m_pData[848] + (u32)m_pData;
                seq = m_pData[849] + (u32)m_pData;
                break;
            case OBJ_ID_EM50:
            case OBJ_ID_EM51:
                motion = m_pData[1609] + (u32)m_pData;
                seq = m_pData[1610] + (u32)m_pData;
                break;
            case OBJ_ID_EM60:
                motion = m_pData[3098] + (u32)m_pData;
                seq = m_pData[3099] + (u32)m_pData;
                break;
            case OBJ_ID_EM64:
                motion = m_pData[3231] + (u32)m_pData;
                seq = m_pData[3232] + (u32)m_pData;
                break;
            case OBJ_ID_EM65:
                if (m_Flag2 & 0x20000000) {
                    motion = m_pData[3636] + (u32)m_pData;
                    seq = m_pData[3637] + (u32)m_pData;
                } else {
                    motion = m_pData[3538] + (u32)m_pData;
                    seq = m_pData[3539] + (u32)m_pData;
                    if (m_pEm66) {
                        m_pEm66->setMotion(28);
                    }
                }
                break;
            case OBJ_ID_EM75:
            case OBJ_ID_EM76:
                motion = m_pData[2217] + (u32)m_pData;
                seq = m_pData[2218] + (u32)m_pData;
                break;
            case OBJ_ID_EM23:
                motion = m_pData[2903] + (u32)m_pData;
                seq = m_pData[2904] + (u32)m_pData;
                break;
            }
        }
        SetMotion(this, motion, seq, 5, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        m_Flag2 |= 1;
        if (moveMotion(this)) {
            if (setNextAttack()) {
                return;
            }
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(m_WorkTime[0]);
        addNullSpeed(1.0f);
        break;
    }
    if (m_Rno3 == 0 && canAttackAtLevel()) {
        setNextAttack();
    }
}

void cEm00::func_002147D0() {
    u16 flag;
    u32 motion;
    u32 seq;
    int side;
    pl00 *pPl = (pl00 *)Getplayer();

    m_Flag |= FLAG_LOOK_PLAYER;
    switch (m_Rno2) {
    case 0:
        side = m_Rno3;
        if (side == 2) {
            side = irand() & 1;
        }
        if (field_0x17c3) {
            side ^= 1;
        }
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            if (side) {
                motion = m_pData[53] + (u32)m_pData;
                seq = m_pData[54] + (u32)m_pData;
            } else {
                motion = m_pData[51] + (u32)m_pData;
                seq = m_pData[52] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM02:
        case OBJ_ID_EM03:
        case OBJ_ID_EM13:
        case OBJ_ID_EM16:
        case OBJ_ID_EM17:
        case OBJ_ID_EM29:
        case OBJ_ID_EM2A:
        case OBJ_ID_EM4B:
        case OBJ_ID_EM56:
        case OBJ_ID_EM7E:
            if (side) {
                motion = m_pData[413] + (u32)m_pData;
                seq = m_pData[414] + (u32)m_pData;
            } else {
                motion = m_pData[411] + (u32)m_pData;
                seq = m_pData[412] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM42:
        case OBJ_ID_EM43:
        case OBJ_ID_EM44:
            if (side) {
                motion = m_pData[3453] + (u32)m_pData;
                seq = m_pData[3454] + (u32)m_pData;
            } else {
                motion = m_pData[3451] + (u32)m_pData;
                seq = m_pData[3452] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
        case OBJ_ID_EM1A:
        case OBJ_ID_EM1B:
        case OBJ_ID_EM1C:
        case OBJ_ID_EM1D:
        case OBJ_ID_EM1E:
        case OBJ_ID_EM2C:
        case OBJ_ID_EM2D:
        case OBJ_ID_EM2E:
        case OBJ_ID_EM2F:
        case OBJ_ID_EM48:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4C:
        case OBJ_ID_EM4E:
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            if (side) {
                motion = m_pData[1083] + (u32)m_pData;
                seq = m_pData[1084] + (u32)m_pData;
            } else {
                motion = m_pData[1081] + (u32)m_pData;
                seq = m_pData[1082] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM25:
        case OBJ_ID_EM4D:
            if (side) {
                motion = m_pData[3884] + (u32)m_pData;
                seq = m_pData[3885] + (u32)m_pData;
            } else {
                motion = m_pData[3882] + (u32)m_pData;
                seq = m_pData[3883] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
            if (side) {
                motion = m_pData[533] + (u32)m_pData;
                seq = m_pData[534] + (u32)m_pData;
            } else {
                motion = m_pData[531] + (u32)m_pData;
                seq = m_pData[532] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM0C:
        case OBJ_ID_EM4F:
            if (side) {
                motion = m_pData[1974] + (u32)m_pData;
                seq = m_pData[1975] + (u32)m_pData;
            } else {
                motion = m_pData[1972] + (u32)m_pData;
                seq = m_pData[1973] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM78:
            if (side) {
                motion = m_pData[2039] + (u32)m_pData;
                seq = m_pData[2040] + (u32)m_pData;
            } else {
                motion = m_pData[2037] + (u32)m_pData;
                seq = m_pData[2038] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM79:
            if (side) {
                motion = m_pData[2047] + (u32)m_pData;
                seq = m_pData[2048] + (u32)m_pData;
            } else {
                motion = m_pData[2045] + (u32)m_pData;
                seq = m_pData[2046] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
            if (side) {
                motion = m_pData[1379] + (u32)m_pData;
                seq = m_pData[1380] + (u32)m_pData;
            } else {
                motion = m_pData[1377] + (u32)m_pData;
                seq = m_pData[1378] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM41:
            if (side) {
                motion = m_pData[3722] + (u32)m_pData;
                seq = m_pData[3723] + (u32)m_pData;
            } else {
                motion = m_pData[3720] + (u32)m_pData;
                seq = m_pData[3721] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            if (side) {
                motion = m_pData[3343] + (u32)m_pData;
                seq = m_pData[3344] + (u32)m_pData;
            } else {
                motion = m_pData[3345] + (u32)m_pData;
                seq = m_pData[3346] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            if (side) {
                motion = m_pData[1607] + (u32)m_pData;
                seq = m_pData[1608] + (u32)m_pData;
            } else {
                motion = m_pData[1605] + (u32)m_pData;
                seq = m_pData[1606] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM60:
            if (side) {
                motion = m_pData[3096] + (u32)m_pData;
                seq = m_pData[3097] + (u32)m_pData;
            } else {
                motion = m_pData[3094] + (u32)m_pData;
                seq = m_pData[3095] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM64:
            if (side) {
                motion = m_pData[3227] + (u32)m_pData;
                seq = m_pData[3228] + (u32)m_pData;
            } else {
                motion = m_pData[3227] + (u32)m_pData;
                seq = m_pData[3228] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM65:
            if (side) {
                motion = m_pData[3529] + (u32)m_pData;
                seq = m_pData[3530] + (u32)m_pData;
            } else {
                motion = m_pData[3529] + (u32)m_pData;
                seq = m_pData[3530] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            if (side) {
                motion = m_pData[840] + (u32)m_pData;
                seq = m_pData[841] + (u32)m_pData;
            } else {
                motion = m_pData[838] + (u32)m_pData;
                seq = m_pData[839] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            if (side) {
                motion = m_pData[1784] + (u32)m_pData;
                seq = m_pData[1785] + (u32)m_pData;
            } else {
                motion = m_pData[1782] + (u32)m_pData;
                seq = m_pData[1783] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM23:
            if (side) {
                motion = m_pData[2894] + (u32)m_pData;
                seq = m_pData[2895] + (u32)m_pData;
            } else {
                motion = m_pData[2894] + (u32)m_pData;
                seq = m_pData[2895] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM75:
        case OBJ_ID_EM76:
            if (side) {
                motion = m_pData[2215] + (u32)m_pData;
                seq = m_pData[2216] + (u32)m_pData;
            } else {
                motion = m_pData[2213] + (u32)m_pData;
                seq = m_pData[2214] + (u32)m_pData;
            }
            break;
        }
        if (field_0x6ec) {
            if (side) {
                motion = m_pData[283] + (u32)m_pData;
                seq = m_pData[284] + (u32)m_pData;
            } else {
                motion = m_pData[281] + (u32)m_pData;
                seq = m_pData[282] + (u32)m_pData;
            }
        }
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_WorkTime[0] = 90.0f;
        m_WorkTime[1] = 90.0f;
        m_Rno2++;
    case 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        if (moveMotion(this) && m_Rno3 != 2) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    switch (field_0x564) {
    default:
        if (canAttackAtLevel()) {
            setNextAttack();
        }
        break;
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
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
    case OBJ_ID_EM52:
    case OBJ_ID_EM5A:
        break;
    case OBJ_ID_EM79:
        if (m_TgtDistSq > 36.0f) {
            m_WorkTime[0] = 0.0f;
            m_WorkTime[1] = 0.0f;
        }
        if (m_WorkTime[0] > 0.0f) {
            m_WorkTime[0] -= m_MotionSpeed;
        } else if (pPl->isDamage() || !setNextAttack()) {
            if (m_WorkTime[1] > 0.0f) {
                m_WorkTime[1] -= m_MotionSpeed;
            } else {
                setNextAfterAttack();
            }
        }
        break;
    }
}

INCLUDE_ASM(func_00214DE0__5cEm00);

/* ---- acting: states 11 to 18 ---- */

void cEm00::func_00215D40() {
    u16 flag;
    f32 ang;

    m_Flag |= FLAG_LOOK_PLAYER;
    switch (m_Rno2) {
    case 0:
        field_0x17d0 = irand() % 5;
        flag = getMotionFlag();
        SetMotion(this, m_pData[1613] + (u32)m_pData, m_pData[1614] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        SetTgtTurn(field_0x16a0, m_MotionSpeed * (PI / 32.0f));
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        flag = getMotionFlag();
        SetMotion(this, m_pData[1615] + (u32)m_pData, m_pData[1616] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_Rno3 = irand() & 1;
        m_Rno2++;
    case 3:
        SetTgtTurn(field_0x16a0, m_MotionSpeed * (PI / 16.0f));
        moveMotion(this);
        if (CoreSave.getGameLevel() == 5) {
            field_0x330.z = m_MotionSpeed * 0.6f;
        } else {
            field_0x330.z = m_MotionSpeed * 0.3f;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        ang = Turn_dest(*m_pPos, m_Rot.y, field_0x1690, PI);
        if (ang < 0.0f) {
            ang = -ang;
        }
        if ((m_Rno3 != 0) && (m_TgtDistSq < 25.0f)) {
            setNextAfterAttack();
        }
        if ((ang > PI / 2.0f) || (m_TgtDistSq < 6.25f)) {
            setNextAfterAttack();
        }
        break;
    case 4:
        flag = getMotionFlag();
        SetMotion(this, m_pData[1617] + (u32)m_pData, m_pData[1618] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    setNextAttack();
}

void cEm00::func_00216078() {
    u32 seq;
    u32 motion;
    u16 flag;

    cVec from = *m_pPos;
    cVec to = *m_pPos;
    cVec ground;

    m_Flag |= FLAG_LOOK_PLAYER;
    switch (m_Rno2) {
    case 0:
        field_0x17d0 = irand() % 5;
        flag = getMotionFlag();
        SetMotion(this, m_pData[1415] + (u32)m_pData, m_pData[1416] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_WorkI[2] = 0;
        m_WorkI[3] = 0;
        m_Rno2++;
    case 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        flag = getMotionFlag();
        SetMotion(this, m_pData[1417] + (u32)m_pData, m_pData[1418] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_WorkVec[0].x = 0.0f;
        m_WorkVec[0].y = 0.112f;
        m_WorkVec[0].z = 0.0f;
        m_Rno2++;
    case 3:
        m_pPos->y += m_WorkVec[0].y * m_MotionSpeed;
        m_WorkVec[0].y -= (m_MotionSpeed * 0.007f);
        if (m_WorkVec[0].y <= 0.0f) {
            m_Rno2 = 6;
            from.y += 0.5f;
            to.y = m_pPos->y - 10.0f;
            if (ChkLine(from, to, &ground, 0, 2, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
                if (m_pPos->y <= (ground.y + 0.01f)) {
                    m_pPos->y = ground.y;
                    m_Rno2 = 4;
                }
            }
        } else {
            cVec ceiling;
            to.y = m_pPos->y + 10.0f;
            if (ChkLine(from, to, &ceiling, 0, 7, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
                if (ceiling.y - 1.5f < m_pPos->y) {
                    m_pPos->y = ceiling.y - 1.5f;
                    m_WorkVec[0].y = 0.0f;
                }
            }
        }
        m_Flag |= 0x10000;
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        field_0x434 |= 8;
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        flag = getMotionFlag();
        SetMotion(this, m_pData[1419] + (u32)m_pData, m_pData[1420] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        block_18:
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        flag = getMotionFlag();
        motion = m_pData[1421] + (u32)m_pData;
        seq = m_pData[1422] + (u32)m_pData;
        m_WorkI[2] = 1;
        m_WorkI[3] = 1;
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 7:
        if (field_0x3ac & SEQ_NEXT) {
            m_pPos->y += m_WorkVec[0].y * m_MotionSpeed;
            if (m_WorkVec[0].y <= 0.0f) {
                m_WorkVec[0].y -= m_MotionSpeed * 0.007f;
            } else {
                m_WorkVec[0].y -= m_MotionSpeed * 0.007f;
            }
            if (m_WorkVec[0].y <= 0.0f) {
                from.y += 0.5f;
                to.y = m_pPos->y - 10.0f;
                if (ChkLine(from, to, &ground, 0, 2, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
                    if (m_pPos->y <= (ground.y + 0.01f)) {
                        m_pPos->y = ground.y;
                        m_Rno2 = 4;
                    }
                }
            } else {
                cVec ceiling;
                to.y = m_pPos->y + 10.0f;
                if (ChkLine(from, to, &ceiling, 0, 7, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
                    if (ceiling.y - 1.5f < m_pPos->y) {
                        m_pPos->y = ceiling.y - 1.5f;
                        m_WorkVec[0].y = 0.0f;
                    }
                }
            }
        }
        m_Flag |= 0x10000;
        SetTgtTurn(field_0x16a0, m_MotionSpeed * (PI / 16.0f));
        field_0x434 |= 8;
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_BLOW1) {
        if (m_WorkI[2]) {
            m_WorkI[2] = 0;
            cOmWeapon *pWeapon = createWeapon(OBJ_ID_OM65);
            if (pWeapon) {
                throwWeapon(pWeapon, OBJ_ID_OM65, 10);
            }
        }
    } else {
        m_WorkI[2] = 1;
    }
    if (field_0x3ac & SEQ_BLOW2) {
        if (m_WorkI[3]) {
            m_WorkI[3] = 0;
            cOmWeapon *pWeapon = createWeapon(OBJ_ID_OM65);
            if (pWeapon) {
                throwWeapon(pWeapon, OBJ_ID_OM65, 16);
            }
        }
    } else {
        m_WorkI[3] = 1;
    }
}

void cEm00::func_00216760() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_Flag |= FLAG_LOOK_PLAYER;
    switch (m_Rno2) {
    case 0:
        field_0x17d0 = irand() % 5;
        flag = getMotionFlag();
        SetMotion(this, m_pData[1425] + (u32)m_pData, m_pData[1426] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 8.0f));
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        flag = getMotionFlag();
        motion = m_pData[1427] + (u32)m_pData;
        seq = m_pData[1428] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[1429] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkTime[0] = 3.0f;
        m_Rno2++;
    case 3:
        if (m_WorkTime[0] > 0.0f) {
            m_WorkTime[0] -= m_MotionSpeed;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 8.0f));
        }
        field_0x434 |= 8;
        if (moveMotion(this)) {
            m_Rno2 = 6;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_NEXT) {
            f32 val = Turn_dest(*Getplayer()->m_pPos, Getplayer()->m_Rot.y, *m_pPos, PI);
            if (absF(val) < PI / 6.0f) {
                val = capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, *m_pPos);
                if (val < 1.0f) {
                    m_Rno2 = 4;
                }
            }
        }
        break;
    case 4:
        flag = getMotionFlag();
        motion = m_pData[1430] + (u32)m_pData;
        seq = m_pData[1431] + (u32)m_pData;
        setAttack(5, 0, 61, 0, 240);
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this) || (field_0x3ac & SEQ_NEXT)) {
            m_Rno2 = 6;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        flag = getMotionFlag();
        SetMotion(this, m_pData[1393] + (u32)m_pData, m_pData[1394] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 7:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
}

void cEm00::func_00216B58() {
    u16 flag;
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        switch (field_0x564) {
        case OBJ_ID_EM00:
        default:
            motion = m_pData[1946] + (u32)m_pData;
            seq = m_pData[1947] + (u32)m_pData;
            break;
        case OBJ_ID_EM1E:
        case OBJ_ID_EM2F:
            motion = m_pData[1350] + (u32)m_pData;
            seq = m_pData[1351] + (u32)m_pData;
            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[1352] + (u32)m_pData;
            }
            break;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[0] = 10;
        scaleTurnTime();
        m_WorkI[1] = 1;
        m_WorkTime[0] = m_Rot.y;
        m_Rno2++;
    case 1:
        if (field_0x3ac & SEQ_NEXT) {
            m_Flag |= 0x80000000;
        }
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            f32 ang = Turn_dest(*m_pPos, m_WorkTime[0], *Getplayer()->m_pPos, m_MotionSpeed * (PI / 8.0f));
            m_WorkTime[0] += ang;
            m_WorkTime[0] = Adjust_theta(m_WorkTime[0]);
            m_Rot.y += ang;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        field_0x17d0 = irand() % 5;
        flag = getMotionFlag();
        switch (field_0x564) {
        case OBJ_ID_EM00:
        default:
            motion = m_pData[1368] + (u32)m_pData;
            seq = m_pData[1369] + (u32)m_pData;
            break;
        case OBJ_ID_EM1E:
        case OBJ_ID_EM2F:
            motion = m_pData[1066] + (u32)m_pData;
            seq = m_pData[1067] + (u32)m_pData;
            break;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x700 != 0) && (capVu0MagnitudeSqXZ(*field_0x700->m_pPos, *m_pPos) < 2.25f)) {
            m_Rno2++;
        } else {
            setNextAttack();
        }
        break;
    case 4:
        flag = getMotionFlag();
        switch (field_0x564) {
        case OBJ_ID_EM00:
        default:
            m_MutekiTime = 10.0f;
            motion = m_pData[1385] + (u32)m_pData;
            seq = m_pData[1386] + (u32)m_pData;
            attachWeapon(field_0x700, 1);
            break;
        case OBJ_ID_EM1E:
        case OBJ_ID_EM2F:
            motion = m_pData[1353] + (u32)m_pData;
            seq = m_pData[1354] + (u32)m_pData;
            attachWeapon(field_0x700, 3);
            break;
        }
        m_Flag |= 0x80000000;
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 5:
        switch (field_0x564) {
        case OBJ_ID_EM00:
        default:
            m_Flag |= 0x80000000;
            break;
        case OBJ_ID_EM1E:
        case OBJ_ID_EM2F:
            if (field_0x3ac & SEQ_NEXT) {
                m_Flag |= 0x80000000;
            }
            break;
        }
        if (moveMotion(this)) {
            switch (field_0x564) {
            case OBJ_ID_EM00:
            default:
                attachWeapon(field_0x700, 0);
                break;
            case OBJ_ID_EM1E:
            case OBJ_ID_EM2F:
                attachWeapon(field_0x700, 2);
                break;
            }
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((field_0x3ac & SEQ_BLOW1) && (m_WorkI[1] != 0)) {
        m_WorkI[1] = 0;
        throwBoomerang();
    }
}

void cEm00::func_002170B8() {
    u16 flag;
    MESH *pMesh;

    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        SetMotion(this, m_pData[114] + (u32)m_pData, m_pData[115] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_WorkI[0] = 30;
        scaleTurnTime();
        m_WorkTime[0] = m_Rot.y;
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            f32 ang = Turn_dest(*m_pPos, m_WorkTime[0], *Getplayer()->m_pPos, m_MotionSpeed * (PI / 8.0f));
            m_WorkTime[0] += ang;
            m_WorkTime[0] = Adjust_theta(m_WorkTime[0]);
            m_Rot.y += ang;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((field_0x3ac & SEQ_BLOW1) && !(m_Flag2 & 8)) {
        shoot(8, 0);
        m_Flag2 |= 8;
        pMesh = getMeshPtr("MOHI_00");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("MOHI_mip");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
    }
}

void cEm00::func_00217310() {
    u16 flag;
    MESH *pMesh;

    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        SetMotion(this, m_pData[117] + (u32)m_pData, m_pData[118] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_WorkI[0] = 30;
        scaleTurnTime();
        m_WorkTime[0] = m_Rot.y;
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            f32 ang = Turn_dest(*m_pPos, m_WorkTime[0], *Getplayer()->m_pPos, m_MotionSpeed * (PI / 8.0f));
            m_WorkTime[0] += ang;
            m_WorkTime[0] = Adjust_theta(m_WorkTime[0]);
            m_Rot.y += ang;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_BLOW1) {
        m_Flag2 &= 0xFFFFFFF7;
        pMesh = getMeshPtr("MOHI_00");
        if (pMesh) {
            pMesh->m_Flag &= 0xFFFFFFFE;
        }
        pMesh = getMeshPtr("MOHI_mip");
        if (pMesh) {
            pMesh->m_Flag &= 0xFFFFFFFE;
        }
    }
}

void cEm00::func_00217560() {
    u16 flag;
    u32 motion;
    u32 seq;
    f32 ang;

    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
                ang = Turn_dest(*Getplayer()->m_pPos, Getplayer()->m_Rot.y, *m_pPos, PI);
        if (field_0x564 != OBJ_ID_EM56 && field_0x564 != OBJ_ID_EM7E) {
            if (ang > 0.0f) {
                if (field_0x17c3) {
                    motion = m_pData[1436] + (u32)m_pData;
                    seq = m_pData[1437] + (u32)m_pData;
                } else {
                    motion = m_pData[1432] + (u32)m_pData;
                    seq = m_pData[1433] + (u32)m_pData;
                }
            } else {
                if (field_0x17c3) {
                    motion = m_pData[1432] + (u32)m_pData;
                    seq = m_pData[1433] + (u32)m_pData;
                } else {
                    motion = m_pData[1436] + (u32)m_pData;
                    seq = m_pData[1437] + (u32)m_pData;
                }
            }
        } else {
            if (ang > 0.0f) {
                if (field_0x17c3 == 0) {
                    motion = m_pData[2417] + (u32)m_pData;
                    seq = m_pData[2418] + (u32)m_pData;
                } else {
                    motion = m_pData[2415] + (u32)m_pData;
                    seq = m_pData[2416] + (u32)m_pData;
                }
            } else {
                if (field_0x17c3) {
                    motion = m_pData[2417] + (u32)m_pData;
                    seq = m_pData[2418] + (u32)m_pData;
                } else {
                    motion = m_pData[2415] + (u32)m_pData;
                    seq = m_pData[2416] + (u32)m_pData;
                }
            }
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_MutekiTime = 5.0f;
        m_Rno2++;
    case 1:
        SetTgtTurn(field_0x16a0, m_MotionSpeed * (PI / 32.0f));
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_NEXT) {
            if (field_0x564 != OBJ_ID_EM56 && field_0x564 != OBJ_ID_EM7E) {
                ang = Turn_dest(*Getplayer()->m_pPos, Getplayer()->m_Rot.y, *m_pPos, PI);
                if (absF(ang) < PI / 6.0f) {
                    m_Rno2 = 2;
                }
            } else {
                if (m_TgtDistSq < 4.0f) {
                    setRno(0, 22, 0, 0);
                } else if (m_TgtDistSq < 25.0f) {
                    setRno(0, 23, 0, 0);
                } else {
                    setNextAttack();
                }
            }
        }
        return;
    case 2:
        flag = getMotionFlag();
        m_IsAttackHit = 0;
        ang = Turn_dest(*Getplayer()->m_pPos, Getplayer()->m_Rot.y, *m_pPos, PI);
        SetMotion(this, m_pData[1434] + (u32)m_pData, m_pData[1435] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 3:
        SetTgtTurn(field_0x16a0, m_MotionSpeed * (PI / 32.0f));
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_BLOW) && !m_IsAttackHit) {
            m_IsAttackHit = 1;
            cOmWeapon *pWeapon = createWeapon(OBJ_ID_OM65);
            if (pWeapon) {
                throwWeapon(pWeapon, OBJ_ID_OM65, 10);
            }
            pWeapon = createWeapon(OBJ_ID_OM65);
            if (pWeapon) {
                throwWeapon(pWeapon, OBJ_ID_OM65, 16);
            }
        }
        break;
    }
}

INCLUDE_ASM(func_00217980__5cEm00);

/* ---- acting: states 19 and 20 ---- */

INCLUDE_ASM(func_00218C48__5cEm00);

void cEm00::func_0021A218() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_Flag |= FLAG_LOOK_PLAYER;
    switch (m_Rno2) {
    case 0:
        m_Flag |= 2;
        m_Flag &= ~0x8000;
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            motion = m_pData[38] + (u32)m_pData;
            seq = m_pData[39] + (u32)m_pData;
            break;
        case OBJ_ID_EM02:
        case OBJ_ID_EM03:
        case OBJ_ID_EM13:
        case OBJ_ID_EM16:
        case OBJ_ID_EM17:
        case OBJ_ID_EM29:
        case OBJ_ID_EM2A:
        case OBJ_ID_EM4B:
            motion = m_pData[402] + (u32)m_pData;
            seq = m_pData[403] + (u32)m_pData;
            break;
        case OBJ_ID_EM42:
        case OBJ_ID_EM43:
        case OBJ_ID_EM44:
            motion = m_pData[3443] + (u32)m_pData;
            seq = m_pData[3444] + (u32)m_pData;
            break;
        case OBJ_ID_EM56:
        case OBJ_ID_EM7E:
            motion = m_pData[2411] + (u32)m_pData;
            seq = m_pData[2412] + (u32)m_pData;
            break;
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
        case OBJ_ID_EM1A:
        case OBJ_ID_EM1B:
        case OBJ_ID_EM1C:
        case OBJ_ID_EM1D:
        case OBJ_ID_EM1E:
        case OBJ_ID_EM2C:
        case OBJ_ID_EM2D:
        case OBJ_ID_EM2E:
        case OBJ_ID_EM2F:
        case OBJ_ID_EM48:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4C:
        case OBJ_ID_EM4E:
        case OBJ_ID_EM5A:
            motion = m_pData[1066] + (u32)m_pData;
            seq = m_pData[1067] + (u32)m_pData;
            break;
        case OBJ_ID_EM25:
        case OBJ_ID_EM4D:
            motion = m_pData[3874] + (u32)m_pData;
            seq = m_pData[3875] + (u32)m_pData;
            break;
        case OBJ_ID_EM52:
            motion = m_pData[2363] + (u32)m_pData;
            seq = m_pData[2364] + (u32)m_pData;
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
            motion = m_pData[522] + (u32)m_pData;
            seq = m_pData[523] + (u32)m_pData;
            break;
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[2028] + (u32)m_pData;
            seq = m_pData[2029] + (u32)m_pData;
            break;
        case OBJ_ID_EM0C:
        case OBJ_ID_EM4F:
            motion = m_pData[1963] + (u32)m_pData;
            seq = m_pData[1964] + (u32)m_pData;
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
            motion = m_pData[1368] + (u32)m_pData;
            seq = m_pData[1369] + (u32)m_pData;
            break;
        case OBJ_ID_EM41:
            motion = m_pData[3712] + (u32)m_pData;
            seq = m_pData[3713] + (u32)m_pData;
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            motion = m_pData[3334] + (u32)m_pData;
            seq = m_pData[3335] + (u32)m_pData;
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            motion = m_pData[1596] + (u32)m_pData;
            seq = m_pData[1597] + (u32)m_pData;
            break;
        case OBJ_ID_EM60:
            motion = m_pData[3086] + (u32)m_pData;
            seq = m_pData[3087] + (u32)m_pData;
            break;
        case OBJ_ID_EM64:
            motion = m_pData[3227] + (u32)m_pData;
            seq = m_pData[3228] + (u32)m_pData;
            break;
        case OBJ_ID_EM65:
            motion = m_pData[3529] + (u32)m_pData;
            seq = m_pData[3530] + (u32)m_pData;
            if (m_pEm66) {
                m_pEm66->setMotion(0);
            }
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            motion = m_pData[830] + (u32)m_pData;
            seq = m_pData[831] + (u32)m_pData;
            break;
        case OBJ_ID_EM11:
            motion = m_pData[2323] + (u32)m_pData;
            seq = m_pData[2324] + (u32)m_pData;
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            motion = m_pData[1776] + (u32)m_pData;
            seq = m_pData[1777] + (u32)m_pData;
            break;
        case OBJ_ID_EM23:
            motion = m_pData[2894] + (u32)m_pData;
            seq = m_pData[2895] + (u32)m_pData;
            break;
        case OBJ_ID_EM75:
        case OBJ_ID_EM76:
            motion = m_pData[2205] + (u32)m_pData;
            seq = m_pData[2206] + (u32)m_pData;
            break;
        }
        if (field_0x6ec) {
            motion = m_pData[275] + (u32)m_pData;
            seq = m_pData[276] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x16c0 > 0.0f) {
        setRno(0, 19, 0, 0);
    } else if (m_Flag & FLAG_START_ACTION) {
        setNextAfterAttack();
    }
}

/* ---- acting: state 21 ---- */

INCLUDE_ASM(func_0021A538__5cEm00);

/* ---- acting: state 22 ---- */

INCLUDE_ASM(func_0021FD50__5cEm00);

/* ---- acting: states 24 to 32 ---- */

void cEm00::func_00223470() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        motion = m_pData[442] + (u32)m_pData;
        seq = m_pData[443] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[444] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[1] = 0;
        m_WorkI[3] = 0;
        m_WorkI[0] = 15;
        setAttackWait(0, 0);
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            setAttackWait(0, 0);
            if (setNextAttack()) {
                return;
            }
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_WorkI[1] == 0 && (field_0x3ac & SEQ_BLOW2)) {
            SetEffect(eEffDataType_58, (eEffId)0x29, this, 0, -1, (cObj *)-1);
            m_WorkI[1] = 1;
        }
        break;
    }
    setAttack(0, 15, 74, -1, 0);
    if (field_0x3ac & SEQ_BLOW1) {
        moveAttack();
    }
    if (CoreSave.getGameLevel() >= 3 && isDizzy() == 0 && (field_0x3ac & SEQ_NEXT) && setNextAttack()) {
        return;
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_002236E8() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            motion = m_pData[611] + (u32)m_pData;
            seq = m_pData[612] + (u32)m_pData;
            if (CoreSave.getGameLevel() >= 2) {
                seq = m_pData[613] + (u32)m_pData;
            }
            setAttack(40, 10, 65, 0, 245);
            m_WorkVec[0].x = 0.0f;
            m_WorkVec[0].y = 0.0f;
            m_WorkVec[0].z = 0.5f;
            m_WorkVec[0].w = 1.0f;
            switch (CoreSave.getGameLevel()) {
            case 1:
            default:
                m_WorkVec[0].z = 0.5f;
                break;
            case 2:
                m_WorkVec[0].z = 0.75f;
                break;
            case 3:
                m_WorkVec[0].z = 0.75f;
                break;
            case 4:
                m_WorkVec[0].z = 0.75f;
                break;
            case 5:
                m_WorkVec[0].z = 1.0f;
                break;
            }
            switch (CoreSave.getGameLevel()) {
            case 1:
            default:
                m_WorkI[0] = 30;
                break;
            case 2:
                m_WorkI[0] = 35;
                break;
            case 3:
                m_WorkI[0] = 40;
                break;
            case 4:
                m_WorkI[0] = 40;
                break;
            case 5:
                m_WorkI[0] = 999;
                break;
            }
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            motion = m_pData[1661] + (u32)m_pData;
            seq = m_pData[1662] + (u32)m_pData;
            m_WorkVec[0].z = 0.4f;
            if (CoreSave.getGameLevel() >= 5) {
                seq = m_pData[1663] + (u32)m_pData;
                m_WorkVec[0].z = 0.75f;
            }
            setAttack(60, 10, 68, 0, 245);
            m_WorkVec[0].x = 0.0f;
            m_WorkVec[0].y = 0.0f;
            m_WorkVec[0].z = 0.5f;
            m_WorkVec[0].w = 1.0f;
            switch (CoreSave.getGameLevel()) {
            case 1:
            default:
                m_WorkVec[0].z = 0.8f;
                break;
            case 2:
                m_WorkVec[0].z = 1.2f;
                break;
            case 3:
                m_WorkVec[0].z = 1.2f;
                break;
            case 4:
                m_WorkVec[0].z = 1.2f;
                break;
            case 5:
                m_WorkVec[0].z = 1.6f;
                break;
            }
            switch (CoreSave.getGameLevel()) {
            case 1:
            default:
                m_WorkI[0] = 20;
                break;
            case 2:
                m_WorkI[0] = 25;
                break;
            case 3:
                m_WorkI[0] = 30;
                break;
            case 4:
                m_WorkI[0] = 30;
                break;
            case 5:
                m_WorkI[0] = 25;
                break;
            }
            break;
        }
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_WorkI[3] = 0;
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            motion = m_pData[614] + (u32)m_pData;
            seq = m_pData[615] + (u32)m_pData;
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            motion = m_pData[1664] + (u32)m_pData;
            seq = m_pData[1665] + (u32)m_pData;
            break;
        case OBJ_ID_EM0C:
        case OBJ_ID_EM4F:
            motion = m_pData[2010] + (u32)m_pData;
            seq = m_pData[2011] + (u32)m_pData;
            break;
        }
        SetMotion(this, motion, seq, 2, 0.0f, flag, 0);
        m_WorkI[0] = 4;
        m_WorkVec[1].x = 99999.9f;
        m_WorkVec[1].y = 99999.9f;
        m_WorkVec[1].z = 99999.9f;
        m_WorkI[1] = 0;
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            m_WorkI[0]--;
            if (m_WorkI[0] <= 0) {
                switch (field_0x564) {
                case OBJ_ID_EM0C:
                case OBJ_ID_EM4F:
                case OBJ_ID_EM50:
                case OBJ_ID_EM51:
                    m_Rno2 = 6;
                    break;
                default:
                    m_Rno2 = 4;
                    break;
                }
            }
        }
        field_0x330 = m_WorkVec[0] * m_MotionSpeed;
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x670->m_pHitObj) {
            switch (field_0x564) {
            case OBJ_ID_EM50:
            case OBJ_ID_EM51:
                break;
            default:
                m_Rno2 = 6;
                break;
            }
        }
        if (m_IsAttackHit) {
            m_Rno2 = 6;
        }
        if (g_EmManage.CkPlSorry() || g_EmManage.CkPlCatched()) {
            m_Rno2 = 6;
        }
        if (ckFrontWall(2.0f)) {
            m_Rno2 = 6;
            if (field_0x564 == OBJ_ID_EM50 || field_0x564 == OBJ_ID_EM51) {
                if ((CoreSave.getGameLevel() == 5) && (m_TgtDistSq > 64.0f) && (m_Rno3 == 0)) {
                    m_Rno3 = 1;
                    m_Rno2 = 8;
                }
            }
        }
        setAreaBlow(1);
        break;
    case 4:
        flag = getMotionFlag();
        SetMotion(this, m_pData[616] + (u32)m_pData, m_pData[617] + (u32)m_pData, 2, 0.0f, flag, 0);
        m_WorkI[0] = 5;
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            setNextAfterDamage();
            return;
        }
        if (field_0x670->m_pHitObj) {
            m_Rno2 = 6;
        }
        m_WorkVec[0].z *= 0.95f;
        field_0x330 = m_WorkVec[0];
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        flag = getMotionFlag();
        switch (field_0x564) {
        case OBJ_ID_EM0C:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            motion = m_pData[828] + (u32)m_pData;
            seq = m_pData[829] + (u32)m_pData;
            break;
        default:
            motion = m_pData[618] + (u32)m_pData;
            seq = m_pData[619] + (u32)m_pData;
            break;
        }
        SetMotion(this, motion, seq, 2, 0.0f, flag, 0);
        m_WorkI[0] = 5;
        m_Rno2++;
    case 7:
        if (moveMotion(this) || ((field_0x3ac & SEQ_NEXT) && (CoreSave.getGameLevel() >= 2))) {
            switch (field_0x564) {
            case OBJ_ID_EM0C:
            case OBJ_ID_EM4F:
            case OBJ_ID_EM50:
            case OBJ_ID_EM51:
                setNextAfterAttack();
                break;
            default:
                setNextAfterDamage();
                break;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 8:
        flag = getMotionFlag();
        Snd.SeCall(SE_BLK_EM, (s16)(GetSeqSEBase(this) + 6), *this, 0, 0, 0, 0);
        SetMotion(this, m_pData[1666] + (u32)m_pData, m_pData[1667] + (u32)m_pData, 2, 0.0f, flag, 0);
        m_WorkI[0] = 5;
        m_Rno2++;
    case 9:
        if (field_0x3ac & SEQ_NEXT) {
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 8.0f));
        }
        if (moveMotion(this)) {
            m_Rno2 = 2;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & SEQ_BLOW) {
        field_0x16f8 = 10;
        m_WorkI[3] = 1;
        m_Flag |= 0x1000;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_00224090() {
    u16 flag;
    u32 motion;
    u32 seq;
    f32 ang;
    f32 length;
    tagEFF_PARAM param;

    m_TexTime = 2;
    param.field_0x40 = m_Scale.y;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            setAttack(40, 10, 66, 0, 245);
            motion = m_pData[596] + (u32)m_pData;
            seq = m_pData[597] + (u32)m_pData;
            if (field_0x564 == OBJ_ID_EM50 || field_0x564 == OBJ_ID_EM51) {
                seq = m_pData[598] + (u32)m_pData;
            }
            SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
            SetEffect(eEffDataType_58, (eEffId)0x1A, this, &param, -1, (cObj *)-1);
            break;
        case OBJ_ID_EM60:
            setAttack(60, 50, 67, 0, 245);
            SetMotion(this, m_pData[3137] + (u32)m_pData, m_pData[3138] + (u32)m_pData, 10, 0.0f, flag, 0);
            break;
        case OBJ_ID_EM64:
            setAttack(110, 51, 67, 0, 245);
            motion = m_pData[3238] + (u32)m_pData;
            seq = m_pData[3239] + (u32)m_pData;
            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[3240] + (u32)m_pData;
            }
            SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
            if (m_pEm63) {
                m_pEm63->setShootWait(90.0f);
            }
            break;
        }
        m_WorkI[3] = 0;
        m_Rno2++;
    case 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            switch (CoreSave.getGameLevel()) {
            default:
            case 1:
            case 2:
                motion = m_pData[599] + (u32)m_pData;
                seq = m_pData[600] + (u32)m_pData;
                break;
            case 3:
            case 4:
                motion = m_pData[599] + (u32)m_pData;
                seq = m_pData[601] + (u32)m_pData;
                break;
            case 5:
                motion = m_pData[599] + (u32)m_pData;
                seq = m_pData[602] + (u32)m_pData;
                break;
            }
            if (field_0x564 == OBJ_ID_EM50 || field_0x564 == OBJ_ID_EM51) {
                motion = m_pData[599] + (u32)m_pData;
                seq = m_pData[602] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM60:
            motion = m_pData[3139] + (u32)m_pData;
            seq = m_pData[3140] + (u32)m_pData;
            break;
        case OBJ_ID_EM64:
            motion = m_pData[3241] + (u32)m_pData;
            seq = m_pData[3242] + (u32)m_pData;
            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[3243] + (u32)m_pData;
            }
            break;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[0] = 8;
        m_WorkI[1] = 0;
        m_WorkVec[1].x = 99999.9f;
        m_WorkVec[1].y = 99999.9f;
        m_WorkVec[1].z = 99999.9f;
        m_Rno2++;
    case 3:
        ang = Turn_dest(*m_pPos, m_Rot.y, *Getplayer()->m_pPos, PI);
        ang = absF(ang);
        if (field_0x564 != OBJ_ID_EM60) {
            if (ang < PI / 6.0f) {
                if (m_TgtDistSq > 16.0f) {
                    switch (CoreSave.getGameLevel()) {
                    case 1:
                    default:
                        ang = PI / 256.0f;
                        break;
                    case 2:
                        ang = PI / 128.0f;
                        break;
                    case 3:
                        ang = PI / 64.0f;
                        break;
                    case 4:
                    case 5:
                        ang = PI / 32.0f;
                        break;
                    }
                    SetTgtTurn(*Getplayer()->m_pPos, ang * m_MotionSpeed);
                }
            }
        } else if (ang < PI / 6.0f) {
            if (m_TgtDistSq > 16.0f) {
                switch (CoreSave.getGameLevel()) {
                case 1:
                default:
                    ang = PI / 128.0f;
                    break;
                case 2:
                    ang = PI / 64.0f;
                    break;
                case 3:
                    ang = PI / 32.0f;
                    break;
                case 4:
                case 5:
                    ang = PI / 16.0f;
                    break;
                }
                SetTgtTurn(*Getplayer()->m_pPos, ang * m_MotionSpeed);
            }
        }
        if ((m_TgtDistSq < 16.0f) && (m_WorkI[0] >= 3)) {
            m_WorkI[0] = 2;
        }
        if (field_0x670->m_pHitObj) {
            m_Rno2 = 4;
        }
        if (g_EmManage.CkPlSorry() || g_EmManage.CkPlCatched()) {
            m_Rno2 = 4;
        }
        if (moveMotion(this)) {
            m_WorkI[0]--;
            if (m_WorkI[0] <= 0) {
                m_Rno2 = 4;
            }
            if (m_WorkI[0] < 4) {
                if (field_0x564 == OBJ_ID_EM0A || field_0x564 == OBJ_ID_EM45) {
                    if (irand() % 3 == 0) {
                        setRno(0, 102, 0, 1);
                        return;
                    }
                }
            }
        }
        if (field_0x564 == OBJ_ID_EM60) {
            field_0x330.z = m_MotionSpeed * 0.3f;
            if (CoreSave.getGameLevel() == 5) {
                field_0x330.z = m_MotionSpeed * 0.5f;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        switch (field_0x564) {
        default:
            length = 2.0f;
            break;
        case OBJ_ID_EM60:
            length = 3.0f;
            break;
        case OBJ_ID_EM64:
            length = 5.0f;
            break;
        }
        if (ckFrontWall(length)) {
            m_Rno2 = 4;
        }
        setAreaBlow(1);
        break;
    case 4:
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            motion = m_pData[603] + (u32)m_pData;
            seq = m_pData[604] + (u32)m_pData;
            SetEffect(eEffDataType_58, (eEffId)0x1C, this, &param, -1, (cObj *)-1);
            break;
        case OBJ_ID_EM60:
            motion = m_pData[3141] + (u32)m_pData;
            seq = m_pData[3142] + (u32)m_pData;
            break;
        case OBJ_ID_EM64:
            motion = m_pData[3244] + (u32)m_pData;
            seq = m_pData[3245] + (u32)m_pData;
            if (m_pEm63) {
                m_pEm63->setShootWait(2.0f);
            }
            break;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[0] = 5;
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & SEQ_BLOW) {
        field_0x16f8 = 10;
        m_WorkI[3] = 1;
        m_Flag |= 0x1000;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_00224A28() {
    u16 flag;
    u32 motion;
    u32 seq;
    tagEFF_PARAM param;
    f32 ang;

    m_TexTime = 2;
    param.field_0x40 = m_Scale.y;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        motion = m_pData[1925] + (u32)m_pData;
        seq = m_pData[1926] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[1927] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[3] = 0;
        m_WorkTime[0] = 15.0f;
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_WorkTime[0] = 15.0f;
            break;
        case 2:
            m_WorkTime[0] = 20.0f;
            break;
        case 3:
            m_WorkTime[0] = 25.0f;
            break;
        case 4:
        case 5:
            m_WorkTime[0] = 30.0f;
            break;
        }
        m_Rno2++;
    case 1:
        m_AngerTime = 2;
        field_0x16e8 = 0;
        m_Flag |= FLAG_ARMOR;
        if (m_WorkTime[0] > 0.0f) {
            m_WorkTime[0] -= m_MotionSpeed;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        }
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        flag = getMotionFlag();
        motion = m_pData[1928] + (u32)m_pData;
        seq = m_pData[1929] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[1930] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[0] = 8;
        m_Rno2++;
    case 3:
        m_AngerTime = 2;
        field_0x16e8 = 0;
        m_Flag |= FLAG_ARMOR;
        ang = Turn_dest(*m_pPos, m_Rot.y, *Getplayer()->m_pPos, PI);
        if (absF(ang) < PI / 6.0f) {
            if (m_TgtDistSq > 16.0f) {
                switch (CoreSave.getGameLevel()) {
                case 1:
                default:
                    ang = PI / 256.0f;
                    break;
                case 2:
                    ang = PI / 128.0f;
                    break;
                case 3:
                    ang = PI / 64.0f;
                    break;
                case 4:
                case 5:
                    ang = PI / 32.0f;
                    break;
                }
                SetTgtTurn(*Getplayer()->m_pPos, ang * m_MotionSpeed);
            }
        }
        if ((m_TgtDistSq < 16.0f) && (m_WorkI[0] >= 3)) {
            m_WorkI[0] = 2;
        }
        if (g_EmManage.CkPlSorry() || g_EmManage.CkPlCatched()) {
            m_Rno2 = 4;
        }
        if (moveMotion(this)) {
            m_WorkI[0]--;
            if (m_WorkI[0] <= 0) {
                m_Rno2 = 4;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        setAreaBlow(1);
        if ((field_0x3ac & SEQ_BLOW1) && ckCatchPlayer()) {
            pl00 *pPl = (pl00 *)Getplayer();
            m_Rno2 = 6;
            pPl->setCatched(this, 10);
            return;
        }
        if (ckFrontWall(2.0f)) {
            m_Rno2 = 4;
        }
        break;
    case 4:
        flag = getMotionFlag();
        SetMotion(this, m_pData[603] + (u32)m_pData, m_pData[604] + (u32)m_pData, 3, 0.0f, flag, 0);
        SetEffect(eEffDataType_58, (eEffId)0x1C, this, &param, -1, (cObj *)-1);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        flag = getMotionFlag();
        SetMotion(this, m_pData[1931] + (u32)m_pData, m_pData[1932] + (u32)m_pData, 3, 0.0f, flag, 0);
        SetEffect(eEffDataType_58, (eEffId)0x1C, this, &param, -1, (cObj *)-1);
        m_Rno2++;
    case 7:
        field_0x16e8 = 0;
        m_AngerTime = 2;
        m_MutekiTime = 2.0f;
        g_CollSolidManage.SetActive(this, 0);
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_BLOW) {
        field_0x16f8 = 10;
        m_WorkI[3] = 1;
        m_Flag |= 0x1000;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_00225110() {
    u16 flag;
    cVec from = *m_pPos;
    cVec to = *m_pPos;
    cVec ground;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        setAttack(40, 10, 65, 0, 245);
        SetMotion(this, m_pData[605] + (u32)m_pData, m_pData[606] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_WorkI[3] = 0;
        m_Rno2++;
    case 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        flag = getMotionFlag();
        SetMotion(this, m_pData[607] + (u32)m_pData, m_pData[608] + (u32)m_pData, 2, 0.0f, flag, 0);
        field_0x580.x = 0.0f;
        field_0x580.y = field_0x170c * 15.0f;
        field_0x580.z = 0.2f;
        m_WorkTime[0] = 0.0f;
        m_WorkI[0] = 4;
        m_Rno2++;
    case 3:
        m_Flag |= 0x10000;
        moveMotion(this);
        field_0x330 = field_0x580 * m_MotionSpeed;
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x580.y <= 0.0f) {
            from.y += 0.5f;
            to.y = m_pPos->y - 10.0f;
            if (ChkLine(from, to, &ground, 0, 2, 0x400, 0, 0, 0, 0, 0, 0, true) == 1) {
                if (m_pPos->y <= (ground.y + 0.01f)) {
                    m_pPos->y = ground.y;
                    m_WorkTime[0] = 3.0f;
                    field_0x580.y = field_0x170c * 15.0f;
                    m_WorkI[0] -= 1;
                    if (m_WorkI[0] <= 0) {
                        m_Rno2 = 4;
                    }
                }
            }
        } else {
            cVec ceiling;
            to.y = m_pPos->y + 10.0f;
            if (ChkLine(from, to, &ceiling, 0, 7, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
                if (ceiling.y - 1.5f < m_pPos->y) {
                    m_pPos->y = ceiling.y - 1.5f;
                    field_0x580.y = 0.0f;
                }
            }
        }
        field_0x580.y -= field_0x170c * m_MotionSpeed;
        if (m_WorkTime[0] > 0.0f) {
            m_WorkTime[0] -= m_MotionSpeed;
            if (m_TgtDistSq > 36.0f) {
                SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 6.0f));
            }
        }
        if ((m_TgtDistSq < 16.0f) && (m_WorkI[0] >= 2)) {
            m_WorkI[0] = 1;
        }
        if (g_EmManage.CkPlSorry() || g_EmManage.CkPlCatched()) {
            m_IsAttackHit = 1;
        }
        if (m_IsAttackHit) {
            m_WorkI[0] = 0;
        }
        setAreaBlow(1);
        break;
    case 4:
        flag = getMotionFlag();
        SetMotion(this, m_pData[609] + (u32)m_pData, m_pData[610] + (u32)m_pData, 2, 0.0f, flag, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            setNextAfterAttack();
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & SEQ_BLOW) {
        field_0x16f8 = 10;
        m_WorkI[3] = 1;
        m_Flag |= 0x1000;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_002256C8() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        setAttack(40, 11, 66, 0, 245);
        motion = m_pData[825] + (u32)m_pData;
        seq = m_pData[826] + (u32)m_pData;
        m_WorkI[0] = 10;
        if (field_0x564 == OBJ_ID_EM50 || field_0x564 == OBJ_ID_EM51) {
            seq = m_pData[827] + (u32)m_pData;
            m_WorkI[0] = 8;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[3] = 0;
        m_WorkTime[0] = m_Rot.y;
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            f32 ang;

            m_WorkI[0]--;
            ang = Turn_dest(*m_pPos, m_WorkTime[0], *Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
            m_WorkTime[0] += ang;
            m_WorkTime[0] = Adjust_theta(m_WorkTime[0]);
            m_Rot.y += ang;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & SEQ_BLOW1) {
        setAreaBlow(0);
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_002258C0() {
    u16 flag;
    u32 motion;
    u32 seq;
    cOmItem *pItem;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    pItem = searchItem3D1();
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        setAttack(40, 10, 66, 0, 245);
        SetMotion(this, m_pData[2072] + (u32)m_pData, m_pData[2073] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_WorkI[3] = 0;
        m_Rno2++;
    case 1:
        if (pItem) {
            SetTgtTurn(*pItem->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        flag = getMotionFlag();
        motion = m_pData[2074] + (u32)m_pData;
        seq = m_pData[2075] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[2076] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[0] = 8;
        m_WorkTime[0] = 150.0f;
        m_Rno2++;
    case 3:
        if (pItem) {
            SetTgtTurn(*pItem->m_pPos, m_MotionSpeed * (PI / 16.0f));
            if (capVu0MagnitudeSqXZ(*m_pPos, *pItem->m_pPos) < 4.0f) {
                m_Rno2 = 6;
            }
        } else {
            m_Rno2 = 4;
        }
        m_WorkTime[0] -= m_MotionSpeed;
        if (m_WorkTime[0] <= 0.0f) {
            m_Rno2 = 4;
        }
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        setAreaBlow(3);
        moveAttack();
        break;
    case 4:
        flag = getMotionFlag();
        SetMotion(this, m_pData[2077] + (u32)m_pData, m_pData[2078] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            m_Rno2 = 8;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        flag = getMotionFlag();
        SetMotion(this, m_pData[2079] + (u32)m_pData, m_pData[2080] + (u32)m_pData, 3, 0.0f, flag, 0);
        field_0x70c = 0;
        if (pItem) {
            field_0x70c = pItem;
            cVec pos;
            cVec rot;
            pos.set(0.0f, 0.0f, 0.0f);
            rot.set(0.0f, 0.0f, 0.0f);
            if (field_0x17c3) {
                pItem->setParent(this, 10, pos, rot);
            } else {
                pItem->setParent(this, 16, pos, rot);
            }
            field_0x70c->setTaken();
        }
        m_WorkTime[0] = 10.0f;
        m_Rno2++;
    case 7:
        if (m_WorkTime[0] > 0.0f) {
            m_WorkTime[0] -= m_MotionSpeed;
            if (pItem) {
                SetTgtTurn(*pItem->m_pPos, m_MotionSpeed * (PI / 16.0f));
            }
        }
        setAreaBlow(3);
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_BLOW2) && (field_0x70c)) {
            m_Hp += 300;
            if (m_Hp > m_HpMax) {
                m_Hp = m_HpMax;
            }
            field_0x70c->dieCommon();
            field_0x70c = 0;
        }
        break;
    case 8:
        flag = getMotionFlag();
        SetMotion(this, m_pData[2089] + (u32)m_pData, m_pData[2090] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 9:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    field_0x16f8 = 10;
    m_Flag |= 0x1000;
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_00225E30() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        setAttack(40, 0, 62, 0, 273);
        if ((CoreSave.getGameLevel() >= 2) && (irand() & 1)) {
            motion = m_pData[1916] + (u32)m_pData;
            seq = m_pData[1917] + (u32)m_pData;
            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[1918] + (u32)m_pData;
            }
            m_WorkI[1] = 102;
        } else {
            motion = m_pData[1913] + (u32)m_pData;
            seq = m_pData[1914] + (u32)m_pData;
            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[1915] + (u32)m_pData;
            }
            m_WorkI[1] = 44;
        }
        m_WorkI[3] = 0;
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_WorkI[0] = 44;
        scaleTurnTime();
        m_WorkI[2] = 0;
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_BLOW1) {
        moveAttack();
    }
    if (field_0x3ac & SEQ_BLOW2) {
        if (m_WorkI[2] == 0) {
            m_WorkI[2] = 1;
            shoot(4, 0);
        }
        m_WorkI[0] = 30;
        scaleTurnTime();
    } else {
        m_WorkI[2] = 0;
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_002261C8() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        setAttack(40, 10, 62, 0, 245);
        motion = m_pData[1636] + (u32)m_pData;
        seq = m_pData[1637] + (u32)m_pData;
        m_WorkI[0] = 37;
        if (CoreSave.getGameLevel() == 5) {
            if (irand() & 1) {
                seq = m_pData[1638] + (u32)m_pData;
                m_WorkI[0] = 20;
            } else {
                seq = m_pData[1639] + (u32)m_pData;
                m_WorkI[0] = 25;
            }
        }
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_WorkI[3] = 0;
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_WorkI[0] = (int)(m_WorkI[0] * 0.8f);
            break;
        case 2:
            m_WorkI[0] = (int)(m_WorkI[0] * 0.9f);
            break;
        case 3:
        case 4:
            m_WorkI[0] = (int)(m_WorkI[0] * 1.0f);
            break;
        case 5:
            break;
        }
        m_WorkI[1] = 50;
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (m_WorkI[1]) {
            m_WorkI[1]--;
            m_Flag |= FLAG_ARMOR;
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

/* ---- acting: states 33 to 45 ---- */

void cEm00::func_00226450() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        setAttack(0, 16, 75, -1, 0);
        motion = m_pData[1645] + (u32)m_pData;
        seq = m_pData[1646] + (u32)m_pData;
        m_WorkI[0] = 15;
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        scaleTurnTime();
        m_WorkI[3] = 0;
        m_WorkI[1] = 100;
        setAttackWait(0, 0);
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if ((field_0x3ac & SEQ_BLOW1) && m_WorkI[1] > 10) {
            m_WorkI[1] = 10;
        }
        if (m_WorkI[1]) {
            m_WorkI[1]--;
            m_Flag |= FLAG_ARMOR;
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    setAttack(0, 16, 75, -1, 0);
    moveAttack();
    if ((field_0x3ac & SEQ_NEXT) && setNextAttack()) {
        return;
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_002266F0() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        switch (field_0x564) {
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
        default:
            setAttack(80, 30, 62, -1, 0);
            motion = m_pData[1643] + (u32)m_pData;
            seq = m_pData[1644] + (u32)m_pData;
            m_WorkI[0] = 100;
            break;
        case OBJ_ID_EM60:
            setAttack1(70, 31, 62, -1, 0);
            setAttack2(70, 32, 62, -1, 0);
            motion = m_pData[3119] + (u32)m_pData;
            seq = m_pData[3120] + (u32)m_pData;
            m_WorkI[0] = 100;
            break;
        case OBJ_ID_EM23:
            setAttack(50, 33, 62, -1, 0);
            motion = m_pData[2947] + (u32)m_pData;
            seq = m_pData[2948] + (u32)m_pData;
            m_WorkI[0] = 0;
            break;
        }
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_WorkI[0] = 70;
            break;
        case 2:
            m_WorkI[0] = 80;
            break;
        case 3:
        case 4:
            m_WorkI[0] = 90;
            break;
        case 5:
            break;
        }
        m_WorkI[3] = 0;
        m_WorkI[1] = 100;
        setAttackWait(0, 0);
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if ((field_0x3ac & SEQ_BLOW1) && m_WorkI[1] > 10) {
            m_WorkI[1] = 10;
        }
        if (m_WorkI[1]) {
            m_WorkI[1]--;
            m_Flag |= FLAG_ARMOR;
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if ((field_0x3ac & SEQ_NEXT) && setNextAttack()) {
        return;
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_002269F0() {
    u16 flag;
    u32 motion;
    u32 seq;
    u32 kind;
    pl00 *pPl = (pl00 *)Getplayer();

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        m_WorkI[1] = 0;
        switch (field_0x564) {
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            if (m_Rno3) {
                motion = m_pData[1641] + (u32)m_pData;
                seq = m_pData[1642] + (u32)m_pData;
            } else {
                motion = m_pData[1650] + (u32)m_pData;
                seq = m_pData[1651] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
            m_WorkI[1] = 60;
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
        default:
            if (m_HpMax / 2 >= m_Hp) {
                motion = m_pData[1847] + (u32)m_pData;
                seq = m_pData[1848] + (u32)m_pData;
                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[1849] + (u32)m_pData;
                }
            } else {
                motion = m_pData[1844] + (u32)m_pData;
                seq = m_pData[1845] + (u32)m_pData;
                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[1846] + (u32)m_pData;
                }
            }
            m_WorkI[0] = 25;
            m_Rno3 = 2;
            break;
        case OBJ_ID_EM52:
            if (pPl->isPl03() == 0) {
                kind = irand() % 3;
            } else {
                kind = irand() % 2;
            }
            switch (kind) {
            case 0:
            default:
                motion = m_pData[2371] + (u32)m_pData;
                seq = m_pData[2372] + (u32)m_pData;
                m_Rno3 = 3;
                m_WorkI[0] = 52;
                break;
            case 1:
                motion = m_pData[2373] + (u32)m_pData;
                seq = m_pData[2374] + (u32)m_pData;
                m_Rno3 = 4;
                m_WorkI[0] = 52;
                break;
            case 2:
                motion = m_pData[2367] + (u32)m_pData;
                seq = m_pData[2368] + (u32)m_pData;
                m_Rno3 = 5;
                m_WorkI[0] = 32;
                break;
            }
            break;
        case OBJ_ID_EM56:
            if (field_0x186b != 4 && (irand() & 1)) {
                if (field_0x564 == OBJ_ID_EM56) {
                    motion = m_pData[2531] + (u32)m_pData;
                    seq = m_pData[2532] + (u32)m_pData;
                    m_WorkI[0] = 80;
                    m_WorkI[1] = 80;
                    m_Rno3 = 9;
                } else {
                    motion = m_pData[2680] + (u32)m_pData;
                    seq = m_pData[2681] + (u32)m_pData;
                    m_WorkI[0] = 80;
                    m_WorkI[1] = 80;
                    m_Rno3 = 11;
                }
            } else {
                if ((irand() & 1) || CoreSave.getGameLevel() < 2) {
                    motion = m_pData[2602] + (u32)m_pData;
                    seq = m_pData[2603] + (u32)m_pData;
                    m_Rno3 = 6;
                } else {
                    motion = m_pData[2628] + (u32)m_pData;
                    seq = m_pData[2629] + (u32)m_pData;
                    m_Rno3 = 7;
                }
                m_WorkI[0] = 25;
                m_WorkI[1] = 30;
            }
            break;
        case OBJ_ID_EM7E:
            if (irand() % 3 == 0) {
                if (field_0x564 == OBJ_ID_EM56) {
                    motion = m_pData[2531] + (u32)m_pData;
                    seq = m_pData[2532] + (u32)m_pData;
                    m_WorkI[0] = 80;
                    m_WorkI[1] = 80;
                    m_Rno3 = 9;
                } else {
                    motion = m_pData[2680] + (u32)m_pData;
                    seq = m_pData[2681] + (u32)m_pData;
                    m_WorkI[0] = 80;
                    m_WorkI[1] = 80;
                    m_Rno3 = 11;
                }
            } else {
                if (irand() % 3 != 0) {
                    motion = m_pData[2602] + (u32)m_pData;
                    seq = m_pData[2603] + (u32)m_pData;
                    m_Rno3 = 6;
                } else {
                    motion = m_pData[2628] + (u32)m_pData;
                    seq = m_pData[2629] + (u32)m_pData;
                    m_Rno3 = 7;
                }
                m_WorkI[0] = 25;
                m_WorkI[1] = 30;
            }
            break;
        case OBJ_ID_EM60:
            motion = m_pData[3121] + (u32)m_pData;
            seq = m_pData[3122] + (u32)m_pData;
            m_WorkI[0] = 50;
            m_WorkI[1] = 60;
            m_Rno3 = 8;
            break;
        case OBJ_ID_EM65:
            if (m_Flag2 & 0x20000000) {
                motion = m_pData[3642] + (u32)m_pData;
                seq = m_pData[3643] + (u32)m_pData;
                m_WorkI[0] = 50;
                m_WorkI[1] = 60;
                m_Rno3 = 10;
            } else {
                motion = m_pData[3578] + (u32)m_pData;
                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3580] + (u32)m_pData;
                    if (m_pEm66) {
                        m_pEm66->setMotion(14);
                    }
                } else {
                    seq = m_pData[3579] + (u32)m_pData;
                    if (m_pEm66) {
                        m_pEm66->setMotion(13);
                    }
                }
                m_WorkI[0] = 50;
                m_WorkI[1] = 60;
                m_Rno3 = 10;
            }
            break;
        }
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        scaleTurnTime();
        m_WorkI[2] = 1;
        m_WorkTime[0] = m_Rot.y;
        m_Rno2++;
        m_WorkI[3] = 0;
        m_WorkTime[1] = 0.0f;
        m_StateTimer = 0;
    case 1:
        if (field_0x564 == OBJ_ID_EM56 || field_0x564 == OBJ_ID_EM7E) {
            m_Flag2 |= 0x400000;
        }
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            f32 ang = Turn_dest(*m_pPos, m_WorkTime[0], *Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
            m_WorkTime[0] += ang;
            m_WorkTime[0] = Adjust_theta(m_WorkTime[0]);
            m_Rot.y += ang;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        if ((field_0x3ac & SEQ_BLOW1) && (m_WorkI[1] >= 11)) {
            m_WorkI[1] = 10;
        }
        if (m_WorkI[1]) {
            m_WorkI[1]--;
            m_Flag |= FLAG_ARMOR;
        }
        if (moveMotion(this)) {
            CoreSave.getGameLevel();
            if (field_0x564 == OBJ_ID_EM65) {
                if (setNextAttack()) {
                    return;
                }
                setNextAfterAttack();
                return;
            }
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    switch (m_Rno3) {
    case 0:
    default:
        if ((field_0x3ac & SEQ_BLOW1) && m_WorkI[2]) {
            m_WorkI[2] = 0;
            shoot(0, 0);
        }
        break;
    case 1:
        if ((field_0x3ac & SEQ_BLOW1) && m_WorkI[2]) {
            m_WorkI[2] = 0;
            shoot(1, 0);
        }
        break;
    case 2:
        if ((field_0x3ac & SEQ_BLOW) && m_WorkI[2]) {
            if (field_0x3ac & SEQ_BLOW1) {
                shoot(2, 0);
            }
            if (field_0x3ac & SEQ_BLOW2) {
                shoot(3, 0);
            }
            m_WorkI[2] = 0;
        } else {
            m_WorkI[2] = 1;
        }
        break;
    case 3:
        if (field_0x3ac & SEQ_BLOW1) {
            m_WorkTime[1] -= m_MotionSpeed;
            if (m_WorkTime[1] <= 0.0f) {
                m_WorkI[2] = 0;
                m_WorkTime[1] = 2.0f;
                shoot(7, m_StateTimer);
                m_StateTimer++;
                if (m_StateTimer >= 5) {
                    m_StateTimer = 0;
                }
            }
        }
        break;
    case 4:
        if (field_0x3ac & SEQ_BLOW1) {
            m_WorkTime[1] -= m_MotionSpeed;
            if (m_WorkTime[1] <= 0.0f) {
                m_WorkI[2] = 0;
                m_WorkTime[1] = 3.0f;
                shoot(16, 0);
            }
        }
        break;
    case 5:
        if ((field_0x3ac & SEQ_BLOW1) && m_WorkI[2]) {
            m_WorkI[2] = 0;
            shoot(17, 0);
            if (CoreSave.getGameLevel() == 5) {
                shoot(17, 1);
                shoot(17, 2);
            }
        }
        break;
    case 6:
        if ((field_0x3ac & SEQ_BLOW1) && m_WorkI[2]) {
            m_WorkI[2] = 0;
            shoot(14, 0);
            if (field_0x564 == OBJ_ID_EM7E) {
                shoot(14, 1);
                shoot(14, 2);
            }
        }
        break;
    case 7:
        if ((field_0x3ac & SEQ_BLOW1) && m_WorkI[2]) {
            m_WorkI[2] = 0;
            shoot(15, 0);
        }
        break;
    case 8:
        if ((field_0x3ac & SEQ_BLOW1) && m_WorkI[2]) {
            m_WorkI[2] = 0;
            shoot(20, 0);
        }
        break;
    case 9:
        if ((field_0x3ac & SEQ_BLOW1) && m_WorkI[2]) {
            m_WorkI[2] = 0;
            shoot(23, 0);
        }
        break;
    case 10:
        if ((field_0x3ac & SEQ_BLOW1) && m_WorkI[2]) {
            m_WorkI[2] = 0;
            shoot(24, 0);
        }
        break;
    case 11:
        if ((field_0x3ac & SEQ_BLOW1) && m_WorkI[2]) {
            m_WorkI[2] = 0;
            shoot(27, 0);
            shoot(27, 1);
        }
        break;
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_002274A0() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        setAttack(50, 33, 62, -1, 0);
        motion = m_pData[2947] + (u32)m_pData;
        seq = m_pData[2948] + (u32)m_pData;
        m_WorkI[0] = 0;
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_WorkI[0] = 70;
            break;
        case 2:
            m_WorkI[0] = 80;
            break;
        case 3:
        case 4:
            m_WorkI[0] = 90;
            break;
        case 5:
            break;
        }
        m_WorkI[3] = 0;
        m_StateTimer = 0;
        m_WorkI[1] = 100;
        m_WorkI[2] = 1;
        setAttackWait(0, 0);
        m_Rno2++;
    case 1:
        m_Flag |= FLAG_ARMOR;
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_BLOW1) {
        if (m_WorkI[1]) {
            m_WorkI[1] = 0;
            shoot(21, m_StateTimer);
            m_StateTimer++;
        }
    } else {
        m_WorkI[1] = 1;
    }
    if (field_0x3ac & SEQ_BLOW2) {
        moveAttack();
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_002276B0() {
    u16 flag;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    if ((m_Rno2 == 0) && (m_TgtDistSq < 36.0f)) {
        m_Rno2 = 8;
    }
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[1988] + (u32)m_pData, m_pData[1989] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        m_Flag2 |= FLAG2_TURN_PARTS;
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    case 2:
        flag = getMotionFlag();
        SetMotion(this, m_pData[1990] + (u32)m_pData, m_pData[1991] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 3:
        m_Flag2 |= FLAG2_TURN_PARTS;
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        if (moveMotion(this)) {
            m_Rno2 = 4;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_BLOW1) && (m_WorkI[0] != 0)) {
            m_WorkI[0] = 0;
            shoot(9, 0);
        }
        break;
    case 4:
        flag = getMotionFlag();
        SetMotion(this, m_pData[1995] + (u32)m_pData, m_pData[1996] + (u32)m_pData, 10, 0.0f, flag, 0);
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_WorkTime[0] = 20.0f;
            break;
        case 2:
            m_WorkTime[0] = 10.0f;
            break;
        case 3:
        case 4:
            m_WorkTime[0] = 5.0f;
            break;
        case 5:
            m_WorkTime[0] = 0.0f;
            break;
        }
        m_Rno2++;
    case 5:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_WorkTime[0] -= m_MotionSpeed;
        if (m_WorkTime[0] <= 0.0f) {
            m_Rno2 = 2;
            if (m_TgtDistSq > 225.0f) {
                m_Rno2 = 6;
            }
            if (m_TgtDistSq < 9.0f) {
                m_Rno2 = 6;
                return;
            }
        }
        break;
    case 6:
        flag = getMotionFlag();
        SetMotion(this, m_pData[1993] + (u32)m_pData, m_pData[1994] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_Rno2++;
    case 7:
        if (moveMotion(this)) {
            if (m_TgtDistSq > 25.0f) {
                setRno(0, 108, 0, 0);
            } else {
                setNextAfterAttack();
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 8:
        flag = getMotionFlag();
        SetMotion(this, m_pData[1997] + (u32)m_pData, m_pData[1998] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 9:
        m_Flag2 |= FLAG2_TURN_PARTS;
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_BLOW1) && (m_WorkI[0] != 0)) {
            m_WorkI[0] = 0;
            shoot(9, 0);
        }
        if (field_0x3ac & SEQ_NEXT) {
            setNextAttack();
        }
        break;
    }
}

void cEm00::func_00227BB0() {
    u16 flag;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[1963] + (u32)m_pData, m_pData[1964] + (u32)m_pData, 0, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_TgtDistSq < 484.0f) {
            setRno(0, 37, 0, 0);
        }
        break;
    }
}

void cEm00::func_00227CA8() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        if (m_TgtDistSq > 9.0f) {
            m_Rno3 = 0;
        } else {
            m_Rno3 = 1;
        }
        if ((irand() & 3) == 0) {
            m_Rno3 = 2;
        }
        switch (m_Rno3) {
        case 0:
        default:
            motion = m_pData[3075] + (u32)m_pData;
            seq = m_pData[3076] + (u32)m_pData;
            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[3077] + (u32)m_pData;
            }
            m_WorkTime[0] = 35.0f;
            break;
        case 1:
            motion = m_pData[3078] + (u32)m_pData;
            seq = m_pData[3079] + (u32)m_pData;
            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[3080] + (u32)m_pData;
            }
            m_WorkTime[0] = 25.0f;
            break;
        case 2:
            motion = m_pData[3081] + (u32)m_pData;
            seq = m_pData[3082] + (u32)m_pData;
            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[3083] + (u32)m_pData;
            }
            m_WorkTime[0] = 90.0f;
            break;
        }
        setAttack(20, 27, 62, -1, 0);
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[1] = 0;
        m_Rno2++;
    case 1:
        if (m_WorkTime[0] > 0.0f) {
            m_WorkTime[0] -= m_MotionSpeed;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            if (m_TgtDistSq > 25.0f) {
                setRno(0, 108, 0, 0);
            } else {
                setNextAfterAttack();
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_BLOW2) {
            if (m_WorkI[1]) {
                m_WorkI[1] = 0;
                switch (m_Rno3) {
                case 0:
                default:
                    shoot(10, 0);
                    break;
                case 1:
                    shoot(11, 0);
                    break;
                case 2:
                    shoot(12, 0);
                    break;
                }
            }
        } else {
            m_WorkI[1] = 1;
        }
        if (field_0x3ac & SEQ_BLOW1) {
            moveAttack();
        }
        break;
    }
}

void cEm00::func_00227FE8() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        m_Rno3 = irand() % 3;
        motion = m_pData[3067] + (u32)m_pData;
        seq = m_pData[3068] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[3069] + (u32)m_pData;
        }
        setAttack(40, 0, 62, -1, 0);
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[0] = 30;
        m_WorkTime[0] = 20.0f;
        m_WorkI[1] = 0;
        m_WorkI[3] = 0;
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (m_WorkTime[0] > 0.0f) {
            m_WorkTime[0] -= m_MotionSpeed;
            m_Flag |= FLAG_GUARD;
            m_Flag2 |= FLAG2_COUNTER;
        }
        if (m_Flag2 & FLAG2_COUNTER_HIT) {
            m_WorkI[3] = 1;
            setCounterBlow();
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_NEXT) && m_WorkI[3] == 0) {
            m_Rno2++;
        }
        break;
    case 2:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[3070] + (u32)m_pData, m_pData[3071] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
}

void cEm00::func_002282B8() {
    u16 flag;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        setAttack(20, 3, 70, -1, 0);
        SetMotion(this, m_pData[1404] + (u32)m_pData, m_pData[1405] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_WorkI[0] = 15;
        scaleTurnTime();
        m_WorkI[3] = 0;
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (m_IsAttackHit == 0) {
        moveAttack();
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_002284C8() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[1953] + (u32)m_pData, m_pData[1954] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_WorkI[3] = 0;
        m_Rno2++;
    case 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        setAttack(20, 3, 55, -1, 0);
        motion = m_pData[1955] + (u32)m_pData;
        seq = m_pData[1956] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[1957] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[0] = 15;
        scaleTurnTime();
        m_StateTimer = 1;
        m_WorkTime[0] = m_Rot.y;
        if (CoreSave.getGameLevel() >= 2) {
            m_StateTimer = 2;
        }
        if (CoreSave.getGameLevel() >= 3) {
            m_StateTimer = 2;
        }
        if (CoreSave.getGameLevel() >= 5) {
            m_StateTimer = 3;
        }
        m_Rno2++;
    case 3:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            f32 ang = Turn_dest(*m_pPos, m_WorkTime[0], *Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
            m_WorkTime[0] += ang;
            m_WorkTime[0] = Adjust_theta(m_WorkTime[0]);
            m_Rot.y += ang;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        if (moveMotion(this)) {
            m_WorkI[0] = 15;
            scaleTurnTime();
            m_WorkTime[0] = m_Rot.y;
            if (m_IsAttackHit != 0) {
                m_StateTimer = 0;
            }
            m_StateTimer--;
            if (m_StateTimer <= 0) {
                m_Rno2 = 4;
            }
            if (g_EmManage.CkPlSorry() || g_EmManage.CkPlCatched()) {
                m_Rno2 = 4;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[1958] + (u32)m_pData, m_pData[1959] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_002289B8() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        setAttack(20, 0, 55, -1, 0);
        motion = m_pData[1406] + (u32)m_pData;
        seq = m_pData[1407] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[1408] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[0] = 15;
        scaleTurnTime();
        m_WorkI[3] = 0;
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_NEXT) && m_IsAttackHit == 0 && CoreSave.getGameLevel() >= 2 && (irand() & 1)) {
            m_Rno2++;
        }
        break;
    case 2:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        setAttack(20, 3, 55, -1, 0);
        motion = m_pData[1409] + (u32)m_pData;
        seq = m_pData[1410] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[1411] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 1, 0.0f, flag, 0);
        m_WorkI[0] = 5;
        scaleTurnTime();
        m_Rno2++;
    case 3:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (m_IsAttackHit == 0) {
        moveAttack();
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_00228E18() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        setAttack(40, 0, 55, -1, 0);
        motion = m_pData[2387] + (u32)m_pData;
        seq = m_pData[2388] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[2389] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[0] = 30;
        scaleTurnTime();
        m_WorkI[3] = 0;
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_NEXT) && (m_TgtDistSq < 5.29f)) {
            m_Rno2++;
        }
        break;
    case 2:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        setAttack(40, 3, 55, -1, 0);
        motion = m_pData[2390] + (u32)m_pData;
        seq = m_pData[2391] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[2392] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 1, 0.0f, flag, 0);
        m_WorkI[0] = 20;
        scaleTurnTime();
        m_Rno2++;
    case 3:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (m_IsAttackHit == 0) {
        moveAttack();
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_00229268() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        setAttack(0, 16, 76, -1, 0);
        motion = m_pData[1951] + (u32)m_pData;
        seq = m_pData[1952] + (u32)m_pData;
        m_WorkI[0] = 15;
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        scaleTurnTime();
        m_WorkI[3] = 0;
        setAttackWait(0, 0);
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
            if (m_IsAttackHit && setGotoPlayerSide(6.0f)) {
                return;
            }
            setNextAfterAttack();
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if ((field_0x3ac & SEQ_NEXT) && setNextAttack()) {
        return;
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

/* ---- acting: states 46 to 58 ---- */

INCLUDE_ASM(func_002294E0__5cEm00);

INCLUDE_ASM(func_002299C0__5cEm00);

void cEm00::func_00229D08() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        motion = m_pData[3542] + (u32)m_pData;
        seq = m_pData[3543] + (u32)m_pData;
        if (m_pEm66) {
            m_pEm66->setMotion(17);
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[0] = 1;
        m_StateTimer = 0;
        m_Rno2++;
    case 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        flag = getMotionFlag();
        motion = m_pData[3563] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[3564] + (u32)m_pData;
            if (m_pEm66) {
                m_pEm66->setMotion(18);
            }
        } else {
            seq = m_pData[3565] + (u32)m_pData;
            if (m_pEm66) {
                m_pEm66->setMotion(19);
            }
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        setAttack(40, 56, 62, 0, 240);
        m_WorkVec[1].x = 99999.9f;
        m_WorkVec[1].y = 99999.9f;
        m_WorkVec[1].z = 99999.9f;
        m_StateTimer = 1;
        m_SeTimer = 4;
        m_WorkI[1] = 0;
        m_Rno2++;
    case 3:
        m_Flag |= FLAG_ARMOR;
        if (m_TgtDistSq > 25.0f && m_StateTimer) {
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        } else {
            m_StateTimer = 0;
        }
        if (moveMotion(this)) {
            m_SeTimer--;
            if (m_SeTimer <= 0) {
                m_Rno2 = 10;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        moveAttack();
        if (ckFrontWall(5.0f)) {
            m_Rno2 = 4;
            return;
        }
    default:
        break;
    case 4:
        flag = getMotionFlag();
        motion = m_pData[3566] + (u32)m_pData;
        seq = m_pData[3567] + (u32)m_pData;
        if (m_pEm66) {
            m_pEm66->setMotion(20);
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            field_0x16e4 = 180.0f;
            break;
        case 2:
            field_0x16e4 = 150.0f;
            break;
        case 3:
            field_0x16e4 = 120.0f;
            break;
        case 4:
            field_0x16e4 = 120.0f;
            break;
        case 5:
            field_0x16e4 = 90.0f;
            break;
        }
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        flag = getMotionFlag();
        motion = m_pData[3568] + (u32)m_pData;
        seq = m_pData[3569] + (u32)m_pData;
        if (m_pEm66) {
            m_pEm66->setMotion(21);
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 7:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 8:
        flag = getMotionFlag();
        motion = m_pData[3570] + (u32)m_pData;
        seq = m_pData[3571] + (u32)m_pData;
        if (m_pEm66) {
            m_pEm66->setMotion(22);
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 9:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 10:
        flag = getMotionFlag();
        motion = m_pData[3544] + (u32)m_pData;
        seq = m_pData[3545] + (u32)m_pData;
        if (m_pEm66) {
            m_pEm66->setMotion(23);
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 11:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm00::func_0022A258() {
    cOmWeapon *pWeapon;
    u16 flag;

    m_TexTime = 2;
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        SetMotion(this, m_pData[3653] + (u32)m_pData, m_pData[3654] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_WorkI[0] = 1;
        m_WorkI[1] = 1;
        m_Rno2++;
    case 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        m_Flag |= FLAG_ARMOR;
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_BLOW1) {
            if (m_WorkI[0]) {
                m_WorkI[0] = 0;
                pWeapon = createWeapon(OBJ_ID_OM7E);
                if (pWeapon) {
                    throwWeapon(pWeapon, OBJ_ID_OM7E, 14);
                }
            }
        } else {
            m_WorkI[0] = 1;
        }
        if (field_0x3ac & SEQ_BLOW1) {
            if (m_WorkI[1]) {
                m_WorkI[1] = 0;
                pWeapon = createWeapon(OBJ_ID_OM7E);
                if (pWeapon) {
                    throwWeapon(pWeapon, OBJ_ID_OM7E, 18);
                }
            }
        } else {
            m_WorkI[1] = 1;
        }
        break;
    }
}

void cEm00::func_0022A3F8() {
    f32 ang;
    u16 flag;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[899] + (u32)m_pData, m_pData[900] + (u32)m_pData, 10, 0.0f, flag, 0);
        setAttack(5, 35, 61, 0, 240);
        m_WorkI[3] = 0;
        m_WorkTime[0] = m_Rot.y;
        m_Rno2++;
    case 1:
        ang = Turn_dest(*m_pPos, m_WorkTime[0], *Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        m_WorkTime[0] += ang;
        m_WorkTime[0] = Adjust_theta(m_WorkTime[0]);
        m_Rot.y += ang;
        m_Rot.y = Adjust_theta(m_Rot.y);
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        flag = getMotionFlag();
        SetMotion(this, m_pData[901] + (u32)m_pData, m_pData[902] + (u32)m_pData, 0, 0.0f, flag, 0);
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_StateTimer = 5;
            break;
        case 2:
            m_StateTimer = 6;
            break;
        case 3:
            m_StateTimer = 7;
            break;
        case 4:
            m_StateTimer = 7;
            break;
        case 5:
            m_StateTimer = 8;
            break;
        }
        m_Rno2++;
    case 3:
        if (m_TgtDistSq > 9.0f) {
            ang = Turn_dest(*m_pPos, m_WorkTime[0], *Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
            m_WorkTime[0] += ang;
            m_WorkTime[0] = Adjust_theta(m_WorkTime[0]);
            m_Rot.y += ang;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        if (m_IsAttackHit && m_StateTimer >= 2) {
            m_StateTimer = 1;
        }
        if (moveMotion(this)) {
            if (m_StateTimer) {
                m_StateTimer--;
            } else {
                m_Rno2 = 4;
            }
        }
        if (g_EmManage.CkPlSorry() || g_EmManage.CkPlCatched()) {
            m_Rno2 = 4;
        }
        addNullSpeed_Rotation(1.0f);
        field_0x330.x = 0;
        field_0x330.y = 0;
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            field_0x330.z = 0.15f;
            break;
        case 2:
            field_0x330.z = 0.15f;
            break;
        case 3:
            field_0x330.z = 0.15f;
            break;
        case 4:
            field_0x330.z = 0.15f;
            break;
        case 5:
            field_0x330.z = 0.2f;
            break;
        }
        field_0x330.z *= m_MotionSpeed;
        addNullSpeedDir(m_WorkTime[0], 1.0f);
        break;
    case 4:
        flag = getMotionFlag();
        SetMotion(this, m_pData[903] + (u32)m_pData, m_pData[904] + (u32)m_pData, 0, 0.0f, flag, 0);
        m_WorkI[1] = 0;
        m_WorkVec[1].x = 99999.9f;
        m_WorkVec[1].y = 99999.9f;
        m_WorkVec[1].z = 99999.9f;
        m_Stun = 99999;
        ckStun();
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            setDizzy();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_0022A8D0() {
    f32 ang;
    u16 flag;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[2375] + (u32)m_pData, m_pData[2376] + (u32)m_pData, 3, 0.0f, flag, 0);
        SetMotionEffect(this, (eEffDataType)170, (eEffId)7, 0, (eEspEraseMode)2, 0);
        setAttack1(40, 28, 62, -1, 0);
        setAttack2(60, 27, 62, -1, 0);
        m_WorkI[3] = 0;
        m_WorkTime[0] = m_Rot.y;
        m_Rno2++;
    case 1:
        m_Flag |= FLAG_ARMOR;
        ang = Turn_dest(*m_pPos, m_WorkTime[0], *Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        m_WorkTime[0] += ang;
        m_WorkTime[0] = Adjust_theta(m_WorkTime[0]);
        m_Rot.y += ang;
        m_Rot.y = Adjust_theta(m_Rot.y);
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        flag = getMotionFlag();
        SetMotion(this, m_pData[2377] + (u32)m_pData, m_pData[2378] + (u32)m_pData, 0, 0.0f, flag, 1);
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_StateTimer = 1;
            break;
        case 2:
            m_StateTimer = 2;
            break;
        case 3:
            m_StateTimer = 2;
            break;
        case 4:
            m_StateTimer = 2;
            break;
        case 5:
            m_StateTimer = 3;
            break;
        }
        m_Rno2++;
    case 3:
        m_Flag |= FLAG_ARMOR;
        ang = Turn_dest(*m_pPos, m_WorkTime[0], *Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        m_WorkTime[0] += ang;
        m_WorkTime[0] = Adjust_theta(m_WorkTime[0]);
        m_Rot.y += ang;
        m_Rot.y = Adjust_theta(m_Rot.y);
        if (moveMotion(this)) {
            if (m_StateTimer) {
                m_StateTimer--;
            } else {
                m_Rno2 = 4;
            }
        }
        if (g_EmManage.CkPlSorry() || g_EmManage.CkPlCatched()) {
            m_Rno2 = 4;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        flag = getMotionFlag();
        SetMotion(this, m_pData[2379] + (u32)m_pData, m_pData[2380] + (u32)m_pData, 0, 0.0f, flag, 0);
        SetMotionEffect(this, (eEffDataType)170, (eEffId)8, 0, (eEspEraseMode)2, 0);
        m_Rno2++;
    case 5:
        m_Flag |= FLAG_ARMOR;
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_0022ACE0() {
    u16 flag;
    u32 motion;
    u32 seq;
    int isDrop;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        isDrop = irand() & 1;
        if (m_TgtDistSq > 64.0f) {
            isDrop = 0;
        }
        if (m_TgtDistSq < 16.0f) {
            isDrop = 1;
        }
        if (isDrop) {
            motion = m_pData[884] + (u32)m_pData;
            seq = m_pData[885] + (u32)m_pData;
            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[885] + (u32)m_pData;
            }
            m_Rno3 = 1;
        } else {
            motion = m_pData[881] + (u32)m_pData;
            seq = m_pData[882] + (u32)m_pData;
            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[883] + (u32)m_pData;
            }
            m_Rno3 = 0;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[0] = 100;
        m_WorkI[3] = 0;
        m_Rno2++;
    case 1:
        m_AttackWait = 100;
        field_0x16e0 = 150;
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_BLOW1) {
            if (field_0x17c3) {
                createBomb(1);
            } else {
                createBomb(0);
            }
        }
        if (field_0x3ac & SEQ_BLOW2) {
            if (m_Rno3) {
                dropBomb(0, 0);
                dropBomb(1, 0);
            } else {
                throwBomb(0);
                throwBomb(1);
            }
        }
        break;
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

INCLUDE_ASM(func_0022AF90__5cEm00);

INCLUDE_ASM(func_0022B358__5cEm00);

void cEm00::func_0022B790() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        setAttack(20, 0, 55, -1, 0);
        motion = m_pData[2173] + (u32)m_pData;
        seq = m_pData[2174] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[2175] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 5, 0.0f, flag, 0);
        m_WorkI[0] = 10;
        scaleTurnTime();
        m_WorkI[3] = 0;
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_0022B9E0() {
    u16 flag;

    m_TexTime = 2;
    m_Flag |= FLAG_LOOK_PLAYER;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[2176] + (u32)m_pData, m_pData[2177] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_WorkI[3] = 0;
        m_SeTimer = 0;
        m_Rno2++;
    case 1:
        if (m_Rno3 == 0) {
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[2178] + (u32)m_pData, m_pData[2179] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_WorkTime[0] = 0.0f;
        m_WorkI[2] = 1;
        m_StateTimer = 1;
        m_Rno2++;
    case 3:
        if (m_Rno3 == 0 && m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 64.0f));
        }
        if (moveMotion(this)) {
            m_StateTimer--;
            if (m_StateTimer <= 0) {
                m_Rno2++;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[2180] + (u32)m_pData, m_pData[2181] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            setRno(0, 107, 0, m_Rno3);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (m_WorkTime[0] > 0.0f) {
        m_WorkTime[0] -= m_MotionSpeed;
    } else {
        if (field_0x3ac & SEQ_BLOW1) {
            shoot(6, 0);
            m_WorkTime[0] = 3.0f;
            Snd.SeCall(SE_BLK_EM, 34, *this, NULL, NULL, 0, 0);
        }
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_0022BD10() {
    cOmWeapon *pWeapon;
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag |= FLAG_LOOK_PLAYER;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        m_Rno3 = irand() & 1;
        motion = m_pData[2252] + (u32)m_pData;
        seq = m_pData[2253] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[2254] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[3] = 0;
        m_WorkTime[1] = 35.0f;
        m_WorkI[0] = 1;
        m_StateTimer = 1;
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            if (irand() & 1) {
                m_StateTimer = 2;
            }
            break;
        case 2:
            m_StateTimer = 2;
            if (irand() & 1) {
                m_StateTimer = 3;
            }
            break;
        case 3:
        case 4:
            m_StateTimer = 2;
            if (irand() & 1) {
                m_StateTimer = 4;
            }
            break;
        case 5:
            m_StateTimer = 4;
            break;
        }
        if (field_0x1869 < m_StateTimer) {
            m_StateTimer = field_0x1869;
        }
        m_Rno2++;
    case 1:
        m_Flag |= FLAG_ARMOR;
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        if (moveMotion(this)) {
            m_Rno2 = 2;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        m_Rno3 = irand() & 1;
        motion = m_pData[2255] + (u32)m_pData;
        seq = m_pData[2256] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[2257] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[3] = 0;
        m_WorkI[0] = 1;
        Snd.SeCall(SE_BLK_EM, 35, *this, NULL, NULL, 0, 0);
        m_StateTimer--;
        if (field_0x1869 > 0) {
            pWeapon = createWeapon(OBJ_ID_OM6A);
            if (pWeapon) {
                shootHoming(pWeapon);
            }
        }
        m_Rno2++;
    case 3:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        if (moveMotion(this)) {
            if (m_StateTimer <= 0) {
                m_Rno2 = 4;
            } else {
                m_Rno2 = 2;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        m_Rno3 = irand() & 1;
        motion = m_pData[2258] + (u32)m_pData;
        seq = m_pData[2259] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[2260] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 5:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_0022C1A8() {
    cOmWeapon *pWeapon;
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag |= FLAG_LOOK_PLAYER;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        m_Rno3 = irand() & 1;
        motion = m_pData[2232] + (u32)m_pData;
        seq = m_pData[2233] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[2234] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkI[0] = 1;
        m_WorkTime[1] = 35.0f;
        m_WorkI[3] = 0;
        m_Rno2++;
    case 1:
        if (m_WorkTime[1] > 0.0f) {
            m_Flag |= FLAG_ARMOR;
            m_WorkTime[1] -= m_MotionSpeed;
        }
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_BLOW1) {
        if (m_WorkI[0]) {
            m_WorkI[0] = 0;
            if (field_0x564 == OBJ_ID_EM76) {
                pWeapon = createWeapon(OBJ_ID_OM73);
            } else {
                pWeapon = createWeapon(OBJ_ID_OM6B);
            }
            if (pWeapon) {
                shootHoming2(pWeapon);
                m_Flag2 |= 0x10000;
            }
        }
    } else {
        m_WorkI[0] = 1;
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

/* ---- acting: states 59 to 63 ---- */

INCLUDE_ASM(func_0022C3F8__5cEm00);

INCLUDE_ASM(func_0022CBC8__5cEm00);

INCLUDE_ASM(func_0022D938__5cEm00);

INCLUDE_ASM(func_0022DFF0__5cEm00);

INCLUDE_ASM(func_0022E6A0__5cEm00);

/* ---- acting: states 64 to 67, 23 and 101 ---- */

INCLUDE_ASM(func_0022E9E8__5cEm00);

INCLUDE_ASM(func_0022F698__5cEm00);

INCLUDE_ASM(func_0022FAE0__5cEm00);

void cEm00::func_00230F20() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        if (field_0x564 != OBJ_ID_EM13 && field_0x564 != OBJ_ID_EM17) {
            motion = m_pData[110] + (u32)m_pData;
            seq = m_pData[111] + (u32)m_pData;
        } else {
            motion = m_pData[3035] + (u32)m_pData;
            seq = m_pData[3036] + (u32)m_pData;
            if (field_0x708) {
                field_0x708->setActB22();
            }
        }
        SetMotion(this, motion, seq, 5, 0.0f, flag, 0);
        m_WorkI[0] = 22;
        m_WorkI[2] = 15;
        m_WorkI[1] = 0;
        m_WorkI[3] = 0;
        m_Rno2++;
    case 1:
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            if (field_0x17a0) {
                SetTgtTurn(*field_0x17a0->m_pPos, m_MotionSpeed * (PI / 16.0f));
            } else if (m_WorkI[2] <= 0) {
                SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
            }
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((field_0x3ac & SEQ_BLOW2) && (m_WorkI[1] == 0)) {
        m_WorkI[1] = 1;
        func_0026EC60();
        field_0x17a0 = NULL;
    }
    if (field_0x3ac & 0x20) {
        g_CollSolidManage.SetActive(this, 0);
    }
    if (field_0x3ac & SEQ_BLOW1) {
        setAttack(30, 2, 62, -1, 0);
        moveAttack();
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

void cEm00::func_002311A8() {
    u16 flag;
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            motion = m_pData[112] + (u32)m_pData;
            seq = m_pData[113] + (u32)m_pData;
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[594] + (u32)m_pData;
            seq = m_pData[595] + (u32)m_pData;
            break;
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
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            motion = m_pData[1128] + (u32)m_pData;
            seq = m_pData[1129] + (u32)m_pData;
            break;
        }
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this), *this, NULL, NULL, 0, 0);
        m_MutekiTime = 2.0f;
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

INCLUDE_ASM(func_00231300__5cEm00);

/* ---- acting: states 68 to 73 ---- */

INCLUDE_ASM(func_00231AC0__5cEm00);

INCLUDE_ASM(func_00232500__5cEm00);

void cEm00::func_00233248() {
    f32 ang;
    f32 frame = 0.0f;
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        m_WorkI[1] = 0;
        m_WorkI[3] = 0;
        m_WorkI[0] = 15;
        m_WorkTime[2] = 1.0f;
        setAttack(20, 0, 55, -1, 0);
        m_WorkTime[1] = 0.0f;
        m_WorkTime[3] = 0.0f;
        switch (field_0x564) {
        default:
            setAttack(20, 3, 55, -1, 0);
            motion = m_pData[228] + (u32)m_pData;
            seq = m_pData[229] + (u32)m_pData;
            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[230] + (u32)m_pData;
            }
            frame = 2.0f;
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            setAttack(30, 27, 69, -1, 0);
            motion = m_pData[1658] + (u32)m_pData;
            seq = m_pData[1659] + (u32)m_pData;
            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[1660] + (u32)m_pData;
            }
            frame = 3.0f;
            m_WorkTime[1] = 20.0f;
            break;
        case OBJ_ID_EM60:
            setAttack(70, 27, 69, -1, 0);
            motion = m_pData[3126] + (u32)m_pData;
            seq = m_pData[3127] + (u32)m_pData;
            frame = 3.0f;
            m_WorkTime[1] = 20.0f;
            break;
        }
        scaleTurnTime();
        SetMotion(this, motion, seq, 5, frame, flag, 0);
        if (field_0x6f0) {
            field_0x6f0->setActA0();
        }
        if (field_0x708) {
            field_0x708->setActB0();
        }
        m_MutekiTime = 5.0f;
        m_WorkTime[0] = m_Rot.y;
        m_Rno2++;
    case 1:
        if (m_WorkTime[1] > 0.0f) {
            m_Flag |= FLAG_ARMOR;
            m_WorkTime[1] -= m_MotionSpeed;
        }
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            ang = Turn_dest(*m_pPos, m_WorkTime[0], *Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
            m_WorkTime[0] += ang;
            m_WorkTime[0] = Adjust_theta(m_WorkTime[0]);
            m_Rot.y += ang;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        if (moveMotion(this)) {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
            setNextAfterAttack();
            return;
        }
        field_0x330.z *= m_WorkTime[2];
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x564 == OBJ_ID_EM22 && (field_0x3ac & SEQ_BLOW2)) {
        field_0x3ac &= ~SEQ_BLOW2;
        m_SwellTime = 2;
        m_SwellMax = 6.0f;
    }
    if (field_0x564 == OBJ_ID_EM08 && field_0x700 && field_0x700->isBoomerang() == 0) {
        m_Flag |= 0x80000000;
    }
    moveAttack();
    if (CoreSave.getGameLevel() >= 3 && isDizzy() == 0 && (field_0x3ac & SEQ_NEXT) && m_IsAttackHit == 0 && setNextAttack()) {
        return;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}

INCLUDE_ASM(func_00233738__5cEm00);

INCLUDE_ASM(func_00233DD8__5cEm00);

INCLUDE_ASM(func_00234368__5cEm00);

/* ---- acting: states 74 to 85 ---- */

void cEm00::func_002349F8() {
    cOmWeapon *pWeapon;
    u16 flag;
    u32 motion;
    u32 seq;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        motion = m_pData[2060] + (u32)m_pData;
        seq = m_pData[2061] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[2062] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_WorkI[0] = 30;
        setAttack(40, 18, 58, 0, 274);
        scaleTurnTime();
        m_WorkI[1] = 1;
        m_WorkI[3] = 0;
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
            setNextAfterAttack();
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
        if (field_0x3ac & SEQ_BLOW2) {
            if (m_WorkI[1]) {
                m_WorkI[1] = 0;
                if (field_0x6ec) {
                    dropWeapon();
                } else {
                    pWeapon = createWeapon(OBJ_ID_OM62);
                    field_0x6ec = pWeapon;
                    setWeapon(pWeapon, OBJ_ID_OM62);
                }
            }
        } else {
            m_WorkI[1] = 1;
        }
        field_0x3ac &= ~SEQ_BLOW2;
        moveAttack();
        if (CoreSave.getGameLevel() >= 3 && isDizzy() == 0 && (field_0x3ac & SEQ_NEXT) && m_IsAttackHit == 0 && setNextAttack()) {
            return;
        }
        if (field_0x3ac & SEQ_BLOW) {
            m_WorkI[3] = 1;
        }
        if (m_WorkI[3]) {
            m_Flag2 &= ~FLAG2_BEFORE_BLOW;
        }
}

INCLUDE_ASM(func_00234D30__5cEm00);

INCLUDE_ASM(func_00235DB8__5cEm00);

INCLUDE_ASM(func_00236190__5cEm00);

void cEm00::func_002363E8() {
    cPlBase *pPl;
    u32 motion;
    u32 seq;

    pPl = Getplayer();
    g_CollSolidManage.SetActive(this, 0);
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[506] + (u32)m_pData, m_pData[507] + (u32)m_pData, 0, 0.0f, 0, 0);
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_StateTimer = 20;
            break;
        case 2:
            m_StateTimer = 30;
            break;
        case 3:
        case 4:
            m_StateTimer = 40;
            break;
        case 5:
            m_StateTimer = 50;
            break;
        }
        m_SeTimer = 4;
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        setEscapeActBtn();
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        if (Sys.m_Pad[0].m_Push & 0xF0) {
            m_StateTimer--;
        }
        if (Sys.m_Pad[0].m_Push & 0xF00000) {
            m_StateTimer -= 4;
        }
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[502] + (u32)m_pData, m_pData[503] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        setEscapeActBtn();
        if (Sys.m_Pad[0].m_Push & 0xF0) {
            m_StateTimer--;
        }
        if (Sys.m_Pad[0].m_Push & 0xF00000) {
            m_StateTimer -= 4;
        }
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            if (m_StateTimer <= 0) {
                m_Rno2 = 6;
                pPl->m_Rno2 = 6;
            }
            m_SeTimer--;
            if (m_SeTimer <= 0) {
                m_Rno2 = 6;
                pPl->m_Rno2 = 6;
            }
            if (pPl->m_Hp <= 0) {
                m_Rno2 = 4;
                pPl->m_Rno2 = 4;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        m_IsAttackHit = 0;
        if (pPl->m_Hp <= 0) {
            motion = m_pData[508] + (u32)m_pData;
            seq = m_pData[509] + (u32)m_pData;
        } else {
            motion = m_pData[504] + (u32)m_pData;
            seq = m_pData[505] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 5:
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[504] + (u32)m_pData, m_pData[505] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 7:
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            setNextAfterAttack();
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

INCLUDE_ASM(func_002367C0__5cEm00);

void cEm00::func_00236C60() {
    cPlBase *pPl;

    pPl = Getplayer();
    g_CollSolidManage.SetActive(this, 0);
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[1894] + (u32)m_pData, m_pData[1895] + (u32)m_pData, 0, 0.0f, 0, 0);
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        m_ModelFlag |= 0x40000;
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void cEm00::func_00236D98() {
    cPlBase *pPl;

    pPl = Getplayer();
    g_CollSolidManage.SetActive(this, 0);
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[3006] + (u32)m_pData, m_pData[3007] + (u32)m_pData, 0, 0.0f, 0, 0);
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        m_ModelFlag |= 0x40000;
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void cEm00::func_00236ED0() {
    g_CollSolidManage.SetActive(this, 0);
    m_Flag |= 0x20000;
    m_MutekiTime = 3.0f;
    m_ModelFlag |= 0x10000;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[1768] + (u32)m_pData, m_pData[1769] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[1770] + (u32)m_pData, m_pData[1771] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

INCLUDE_ASM(func_00237078__5cEm00);

INCLUDE_ASM(func_002373B0__5cEm00);

void cEm00::func_002376C0() {
    m_StateTimer = 1;
}

INCLUDE_ASM(func_002376D0__5cEm00);

/* ---- acting: states 86 to 100, 102 and 173 ---- */

INCLUDE_ASM(func_00237AB0__5cEm00);

void cEm00::func_00237E90() {
    g_CollSolidManage.SetActive(this, 0);
    m_Flag |= 0x20000;
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[1364] + (u32)m_pData, m_pData[1365] + (u32)m_pData, 0, 0.0f, 0, 0);
        if (field_0x6f0) {
            field_0x6f0->setActA10();
        }
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void cEm00::func_00237F98() {
    g_CollSolidManage.SetActive(this, 0);
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[1307] + (u32)m_pData, m_pData[1308] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_pPos->y -= ((m_Scale.y - 1.0f) * 1.6f);
        m_Rno2++;
    case 1:
        m_Flag |= 0x10000;
        if (moveMotion(this)) {
            m_Rno1 = 108;
            m_Flag &= ~0x10000;
            m_Rno0 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void cEm00::func_002380D0() {
    cPlBase *pPl;

    pPl = Getplayer();
    g_CollSolidManage.SetActive(this, 0);
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[1320] + (u32)m_pData, m_pData[1321] + (u32)m_pData, 0, 0.0f, 0, 0);
        field_0x56e = 15;
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_StateTimer = 15;
            break;
        case 2:
            m_StateTimer = 20;
            break;
        case 3:
        case 4:
            m_StateTimer = 25;
            break;
        case 5:
            m_StateTimer = 30;
            break;
        }
        if (pPl->m_Hp < 2) {
            m_StateTimer = 25;
        }
        m_SeTimer = 0;
        m_Rno2++;
    case 1:
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_SeTimer > 0) {
            m_SeTimer--;
        } else {
            setEscapeActBtn();
            if (Sys.m_Pad[0].m_Push & 0xF0) {
                m_StateTimer--;
            }
            if (Sys.m_Pad[0].m_Push & 0xF00000) {
                m_StateTimer -= 4;
            }
        }
        if (field_0x3ac & SEQ_NEXT) {
            if (m_StateTimer <= 0) {
                pPl->m_Rno2 = 2;
                m_Rno2 = 2;
            }
            m_SeTimer = 999;
            return;
        }
        break;
    case 2:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[1322] + (u32)m_pData, m_pData[1323] + (u32)m_pData, 0, 0.0f, 0, 0);
        field_0x56e = 15;
        m_Rno2++;
    case 3:
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

INCLUDE_ASM(func_002383D0__5cEm00);

void cEm00::func_002387B8() {
    g_CollSolidManage.SetActive(this, 0);
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[3508] + (u32)m_pData, m_pData[3509] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void cEm00::func_00238898() {
    cPlBase *pPl;

    pPl = Getplayer();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[3209] + (u32)m_pData, m_pData[3210] + (u32)m_pData, 0, 0.0f, 0, 0);
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_StateTimer = 30;
            break;
        case 2:
            m_StateTimer = 35;
            break;
        case 3:
        case 4:
            m_StateTimer = 40;
            break;
        case 5:
            m_StateTimer = 45;
            break;
        }
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        g_CollSolidManage.SetActive(this, 0);
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            m_Rno2 = 2;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[3211] + (u32)m_pData, m_pData[3212] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        g_CollSolidManage.SetActive(this, 0);
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            pPl->m_Rno2 = 4;
            m_Rno2 = 4;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (pPl->m_Hp > 0) {
            setEscapeActBtn();
            if (Sys.m_Pad[0].m_Push & 0xF0) {
                m_StateTimer--;
            }
            if (Sys.m_Pad[0].m_Push & 0xF00000) {
                m_StateTimer -= 4;
            }
            if (m_StateTimer <= 0) {
                m_Rno2 = 6;
                pPl->m_Rno2 = 6;
                return;
            }
        } else {
        default:
            return;
        }
        break;
    case 4:
        SetMotion(this, m_pData[3213] + (u32)m_pData, m_pData[3214] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 5:
        g_CollSolidManage.SetActive(this, 0);
        m_MutekiTime = 3.0f;
        field_0x434 |= 8;
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        SetMotion(this, m_pData[3215] + (u32)m_pData, m_pData[3216] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_StateTimer = 30;
        m_Rno2++;
    case 7:
        if (m_StateTimer) {
            m_StateTimer--;
            g_CollSolidManage.SetActive(this, 0);
            m_MutekiTime = 3.0f;
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm00::func_00238C50() {
    cPlBase *pPl;

    pPl = Getplayer();
    g_CollSolidManage.SetActive(this, 0);
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[3315] + (u32)m_pData, m_pData[3316] + (u32)m_pData, 0, 0.0f, 0, 0);
        if (m_pEm63) {
            m_pEm63->setMove_03();
        }
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        m_MutekiTime = 3.0f;
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[3317] + (u32)m_pData, m_pData[3318] + (u32)m_pData, 0, 0.0f, 0, 0);
        field_0x56e = 15;
        m_MutekiTime = 5.0f;
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            field_0x16e4 = 180.0f;
            break;
        case 2:
            field_0x16e4 = 150.0f;
            break;
        case 3:
            field_0x16e4 = 120.0f;
            break;
        case 4:
            field_0x16e4 = 120.0f;
            break;
        case 5:
            field_0x16e4 = 90.0f;
            break;
        }
        m_Rno2++;
    case 3:
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        if (moveMotion(this)) {
            if (CoreSave.getGameLevel() < 3) {
                setRno(0, 108, 0, 0);
            } else {
                setNextAfterAttack();
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void cEm00::func_00238F10() {
    cPlBase *pPl;

    pPl = Getplayer();
    g_CollSolidManage.SetActive(this, 0);
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[3703] + (u32)m_pData, m_pData[3704] + (u32)m_pData, 0, 0.0f, 0, 0);
        field_0x56e = 15;
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_StateTimer = 15;
            break;
        case 2:
            m_StateTimer = 20;
            break;
        case 3:
        case 4:
            m_StateTimer = 25;
            break;
        case 5:
            m_StateTimer = 30;
            break;
        }
        m_SeTimer = 0;
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_SeTimer) {
            m_SeTimer--;
        } else {
            setEscapeActBtn();
            if (Sys.m_Pad[0].m_Push & 0xF0) {
                m_StateTimer--;
            }
            if (Sys.m_Pad[0].m_Push & 0xF00000) {
                m_StateTimer -= 4;
            }
        }
        if (field_0x3ac & SEQ_NEXT) {
            if (m_StateTimer <= 0) {
                pPl->m_Rno2 = 2;
                m_Rno2 = 2;
            }
            m_SeTimer = 999;
            return;
        }
        break;
    case 2:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[3705] + (u32)m_pData, m_pData[3706] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Flag2 &= ~0x20000000;
        KillEffect(this, 1, (eEspEraseMode)2);
        m_StateTimer = 1;
        field_0x56e = 15;
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            if (m_Hp < 2) {
                m_Hp = 0;
                setRno(2, 0, 0, 0);
                return;
            }
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_BLOW1) {
            if (m_StateTimer) {
                decHp(50, 0, 0, 0);
                if (m_Hp <= 0) {
                    m_Hp = 1;
                }
                m_StateTimer = 0;
            }
        } else {
            m_StateTimer = 1;
        }
        break;
    }
}

INCLUDE_ASM(func_00239240__5cEm00);

void cEm00::func_00239570() {
    cPlBase *pPl;

    pPl = Getplayer();
    g_CollSolidManage.SetActive(this, 0);
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[3790] + (u32)m_pData, m_pData[3791] + (u32)m_pData, 0, 0.0f, 0, 0);
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void cEm00::func_00239698() {
    cPlBase *pPl;

    pPl = Getplayer();
    g_CollSolidManage.SetActive(this, 0);
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[1313] + (u32)m_pData, m_pData[1314] + (u32)m_pData, 0, 0.0f, 0, 0);
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void cEm00::func_002397C0() {
    cPlBase *pPl;

    pPl = Getplayer();
    g_CollSolidManage.SetActive(this, 0);
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[3857] + (u32)m_pData, m_pData[3858] + (u32)m_pData, 0, 0.0f, 0, 0);
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_StateTimer = 15;
            break;
        case 2:
            m_StateTimer = 20;
            break;
        case 3:
        case 4:
            m_StateTimer = 25;
            break;
        case 5:
            m_StateTimer = 30;
            break;
        }
        m_SeTimer = 4;
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[3859] + (u32)m_pData, m_pData[3860] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        setEscapeActBtn();
        if (Sys.m_Pad[0].m_Push & 0xF0) {
            m_StateTimer--;
        }
        if (Sys.m_Pad[0].m_Push & 0xF00000) {
            m_StateTimer -= 4;
        }
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            if (m_StateTimer <= 0) {
                m_Rno2 = 6;
                pPl->m_Rno2 = 6;
            }
            m_SeTimer--;
            if (m_SeTimer <= 0) {
                m_Rno2 = 4;
                pPl->m_Rno2 = 4;
            }
            if (pPl->m_Hp <= 0) {
                m_Rno2 = 4;
                pPl->m_Rno2 = 4;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[3861] + (u32)m_pData, m_pData[3862] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 5:
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        SetMotion(this, m_pData[3863] + (u32)m_pData, m_pData[3864] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_WorkI[0] = 1;
        m_MutekiTime = 5.0f;
        m_Rno2++;
    case 7:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_BLOW1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            decHp(10, pPl, 1, 0);
            if (m_Hp <= 0) {
                m_Hp = 1;
            }
        }
    }
}

INCLUDE_ASM(func_00239B88__5cEm00);

void cEm00::func_0023A010() {
    cPlBase *pPl;

    pPl = Getplayer();
    g_CollSolidManage.SetActive(this, 0);
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[1045] + (u32)m_pData, m_pData[1046] + (u32)m_pData, 0, 0.0f, 0, 0);
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void cEm00::func_0023A138() {
    g_CollSolidManage.SetActive(this, 0);
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[2851] + (u32)m_pData, m_pData[2852] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[2853] + (u32)m_pData, m_pData[2854] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[2855] + (u32)m_pData, m_pData[2856] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[2857] + (u32)m_pData, m_pData[2858] + (u32)m_pData, 0, 0.0f, 0, 0);
        field_0x56e = 15;
        m_Rno2++;
    case 7:
        if (moveMotion(this)) {
            setRno(0, 108, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

INCLUDE_ASM(GetPlMotion__5cEm0015EM00_PLMOT_TYPEff);

void cEm00::func_0023A950() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_Flag |= FLAG_LOOK_PLAYER;
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        switch (m_Rno3) {
        case 0:
        default:
            switch (irand() % 3) {
            case 0:
            default:
                motion = m_pData[768] + (u32)m_pData;
                seq = m_pData[769] + (u32)m_pData;
                break;
            case 1:
                motion = m_pData[774] + (u32)m_pData;
                seq = m_pData[775] + (u32)m_pData;
                break;
            case 2:
                motion = m_pData[776] + (u32)m_pData;
                seq = m_pData[777] + (u32)m_pData;
                break;
            }
            break;
        case 1:
            motion = m_pData[776] + (u32)m_pData;
            seq = m_pData[777] + (u32)m_pData;
            break;
        case 2:
            motion = m_pData[776] + (u32)m_pData;
            seq = m_pData[778] + (u32)m_pData;
            break;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setNextAfterAttack();
        } else {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
        }
        break;
    }
    if (field_0x3ac & SEQ_BLOW1) {
        setAreaBlow(0);
    }
}

/* ---- acting: states 103 to 110 ---- */

INCLUDE_ASM(func_0023AAD0__5cEm00);

void cEm00::func_0023ADB8() {
    u16 flag;

    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, 0);
    m_LockOff = 1;
    m_Flag |= 0x20000;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[762] + (u32)m_pData, m_pData[763] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_Rno2++;
        m_Flag &= ~0x8000;
        m_Flag &= ~2;
        m_Hp = 0;
    case 1:
        m_Flag |= FLAG_NOSE_DISP;
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_Flag & FLAG_START_ACTION) {
            m_Rno2 = 2;
        }
        break;
    case 2:
        flag = getMotionFlag();
        SetMotion(this, m_pData[764] + (u32)m_pData, m_pData[765] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        flag = getMotionFlag();
        SetMotion(this, m_pData[764] + (u32)m_pData, m_pData[765] + (u32)m_pData, 0, 64.0f, flag, 0);
        m_Rno2++;
    case 5:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

INCLUDE_ASM(func_0023AFD8__5cEm00);

INCLUDE_ASM(func_0023B678__5cEm00);

INCLUDE_ASM(func_0023B968__5cEm00);

INCLUDE_ASM(func_0023C620__5cEm00);

void cEm00::func_0023D410() {
    u16 flag;
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        switch (field_0x564) {
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[787] + (u32)m_pData;
            seq = m_pData[788] + (u32)m_pData;
            break;
        default:
            motion = m_pData[787] + (u32)m_pData;
            seq = m_pData[788] + (u32)m_pData;
            break;
        }
        flag = getMotionFlag();
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(0, 110, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & 8) {
        m_Flag |= 0x4000;
    }
}

void cEm00::func_0023D568() {
    u16 flag;
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        switch (field_0x564) {
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[779] + (u32)m_pData;
            seq = m_pData[780] + (u32)m_pData;
            break;
        default:
            motion = m_pData[779] + (u32)m_pData;
            seq = m_pData[780] + (u32)m_pData;
            break;
        }
        flag = getMotionFlag();
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno2 = 2;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_AngerTime > 0) {
            m_Rno2 = 2;
        }
        break;
    case 2:
        switch (field_0x564) {
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[781] + (u32)m_pData;
            seq = m_pData[782] + (u32)m_pData;
            break;
        default:
            motion = m_pData[781] + (u32)m_pData;
            seq = m_pData[782] + (u32)m_pData;
            break;
        }
        flag = getMotionFlag();
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            setAttackWait(0, 0);
            setNextAfterAttack();
        } else {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
        }
        break;
    }
    if (field_0x3ac & 8) {
        m_Flag |= 0x4000;
    }
}

/* ---- acting: states 111 to 116 ---- */

INCLUDE_ASM(func_0023D7D0__5cEm00);

INCLUDE_ASM(func_0023E6B0__5cEm00);

INCLUDE_ASM(func_0023F028__5cEm00);

INCLUDE_ASM(func_0023F5C8__5cEm00);

void cEm00::func_0023F970() {
    u16 flag;
    u32 motion;
    u32 seq;
    cOmWeapon *pWeapon;

    switch (m_Rno2) {
    case 0:
        motion = m_pData[290] + (u32)m_pData;
        seq = m_pData[291] + (u32)m_pData;
        flag = getMotionFlag();
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x6ec == 0 && (field_0x3ac & SEQ_BLOW1)) {
        pWeapon = searchWeapon(*m_pPos, 1.5f, 1);
        if (pWeapon) {
            setWeapon(pWeapon, (eObjId)pWeapon->m_Id);
        }
    }
}

INCLUDE_ASM(func_0023FA88__5cEm00);

/* ---- acting: states 117 to 127 ---- */

INCLUDE_ASM(func_00240548__5cEm00);

INCLUDE_ASM(func_00240FA0__5cEm00);

void cEm00::func_002412A8() {
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[1684] + (u32)m_pData, m_pData[1685] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_StateTimer = 10;
        m_Rno2++;
    case 1:
        m_MutekiTime = 3.0f;
        m_Flag |= 0x10000;
        m_Flag |= 0x20000;
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f / m_Scale.z);
        break;
    case 2:
        SetMotion(this, m_pData[1596] + (u32)m_pData, m_pData[1597] + (u32)m_pData, 0, 10.0f, 0, 0);
        m_StateTimer = 10;
        m_Rno2++;
    case 3:
        m_MutekiTime = 3.0f;
        m_Flag |= 0x10000;
        m_Flag |= 0x20000;
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (!(m_Flag & FLAG_START_ACTION)) {
            if (g_EmManage.func_00291010(*m_pPos, m_Rot.y, 100.0f, PI, this, 2, 0) == 0) {
                m_StateTimer--;
                if (m_StateTimer <= 0) {
                    field_0x6d0 = *m_pPos;
                    field_0x6e0 = m_Rot.y;
                    setRno(0, 117, 0, 0);
                }
            }
        } else {
            field_0x6d0 = *m_pPos;
            field_0x6e0 = m_Rot.y;
            setRno(0, 117, 0, 0);
        }
        break;
    }
}

INCLUDE_ASM(func_00241500__5cEm00);

INCLUDE_ASM(func_00241908__5cEm00);

INCLUDE_ASM(func_00241C18__5cEm00);

INCLUDE_ASM(func_00241EB0__5cEm00);

INCLUDE_ASM(func_00242388__5cEm00);

void cEm00::func_002426A0() {
    u16 flag;
    u32 motion;
    u32 seq;
    f32 frame;

    g_CollSolidManage.SetActive(this, 0);
    m_Flag |= 0x11000;
    m_Flag |= 0x20000;
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        motion = m_pData[253] + (u32)m_pData;
        seq = m_pData[254] + (u32)m_pData;
        frame = 0.0f;
        if (field_0x564 == OBJ_ID_EM15) {
            frame = 25.0f;
        }
        SetMotion(this, motion, seq, 10, frame, flag, 0);
        m_Flag &= ~FLAG_START_ACTION;
        m_Rno2++;
    case 1:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x16c0 > 0.0f) {
            setNextAfterAttack();
        }
        if (m_Flag & FLAG_START_ACTION) {
            m_Rno2 = 2;
        }
        break;
    case 2:
        flag = getMotionFlag();
        SetMotion(this, m_pData[1750] + (u32)m_pData, m_pData[1751] + (u32)m_pData, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

INCLUDE_ASM(func_00242880__5cEm00);

INCLUDE_ASM(func_00242B68__5cEm00);

/* ---- acting: states 128 to 142 ---- */

INCLUDE_ASM(func_00243408__5cEm00);

INCLUDE_ASM(func_002439A0__5cEm00);

INCLUDE_ASM(func_00243FA0__5cEm00);

void cEm00::func_00244398() {
    u16 flag;

    g_CollSolidManage.SetActive(this, 0);
    m_Flag |= 0x10000;
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        SetMotion(this, m_pData[2331] + (u32)m_pData, m_pData[2332] + (u32)m_pData, 3, 0.0f, flag, 0);
        field_0x1730 = 600.0f;
        KillEffect(this, 1, (eEspEraseMode)2);
        m_Flag2 &= ~FLAG2_CLOTH_WIND;
        m_Rno2++;
    case 1:
        m_Flag |= 0x1000;
        setAreaBlow(2);
        m_Flag |= 0x10000;
        if (moveMotion(this)) {
            m_Hp = 0;
            setRno(2, 2, 0, 1);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        cVec from;
        cVec to;
        cVec hit;

        from = m_PosOld;
        to = *m_pPos;
        from.y += 0.5f;
        if (ChkLine(from, to, &hit, 0, 2, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
            m_pPos->y = hit.y;
            decHp(50, 0, 0, 0);
            setRno(1, 8, 2, 0);
        }
        if (field_0x3ac & SEQ_BLOW1) {
            if (field_0x730) {
                field_0x730->setDrop();
                field_0x730 = 0;
            }
        }
    }
}

void cEm00::func_00244610() {
    u16 flag;

    g_CollSolidManage.SetActive(this, 0);
    m_Flag |= 0x10000;
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        SetMotion(this, m_pData[2341] + (u32)m_pData, m_pData[2342] + (u32)m_pData, 3, 0.0f, flag, 0);
        func_002606E8(OBJ_ID_EM00);
        func_002606E8(OBJ_ID_EM03);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void cEm00::func_00244708() {
    u16 flag;
    cOmbb *pBomb = (cOmbb *)g_EmManage.GetOmbb(field_0x17b1);
    cVec pos;

    g_CollSolidManage.SetActive(this, 0);
    m_Flag |= 0x10000;
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        SetMotion(this, m_pData[319] + (u32)m_pData, m_pData[320] + (u32)m_pData, 3, 0.0f, flag, 0);
        Snd.SeCall(SE_BLK_2, 0x64, *this, NULL, NULL, 0, 0);
        m_Rno2++;
    case 1:
        pos = *Getplayer()->m_pPos;
        if (pBomb) {
            pos = pBomb->getPartsPos();
        }
        SetTgtTurn(pos, m_MotionSpeed * (PI / 8.0f));
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((field_0x3ac & SEQ_BLOW1) && pBomb && pBomb->isFire() == 0) {
        pBomb->setFire();
    }
}

INCLUDE_ASM(func_002448E0__5cEm00);

INCLUDE_ASM(func_00244CF8__5cEm00);

INCLUDE_ASM(func_00244FC8__5cEm00);

INCLUDE_ASM(func_00245538__5cEm00);

void cEm00::func_002457D0() {
    m_ModelFlag |= 0x10000;
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[2294] + (u32)m_pData, m_pData[2295] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        SetMotion(this, m_pData[2296] + (u32)m_pData, m_pData[2297] + (u32)m_pData, 0, 0.0f, 0, 0);
        field_0x17be++;
        m_Flag2 &= ~0x10380;
        field_0x17be = field_0x17be % 3;
        switch (field_0x17be) {
        case 0:
            break;
        case 1:
            m_Flag2 |= 0x80;
            if (field_0x564 == OBJ_ID_EM76) {
                m_Flag2 |= 0x200;
            }
            break;
        case 2:
            m_Flag2 |= 0x100;
            if (field_0x564 == OBJ_ID_EM76) {
                m_Flag2 |= 0x200;
            }
            break;
        }
        field_0x1869 = 4;
        field_0x17a8 = 0;
        m_Rno2++;
    case 3:
        m_MutekiTime = 2.0f;
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        SetMotion(this, m_pData[2274] + (u32)m_pData, m_pData[2275] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

INCLUDE_ASM(func_00245A18__5cEm00);

INCLUDE_ASM(func_00246088__5cEm00);

void cEm00::func_002461F0() {
    u16 flag;
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        if (field_0x564 == OBJ_ID_EM56) {
            motion = m_pData[2783] + (u32)m_pData;
            seq = m_pData[2784] + (u32)m_pData;
            m_WorkTime[0] = 45.0f;
        } else {
            motion = m_pData[2828] + (u32)m_pData;
            seq = m_pData[2829] + (u32)m_pData;
            m_WorkTime[0] = 60.0f;
        }
        flag = getMotionFlag();
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        if (m_WorkTime[0] > 0.0f) {
            m_Flag |= FLAG_ARMOR;
            m_WorkTime[0] -= m_MotionSpeed;
        }
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        if (moveMotion(this) || (field_0x3ac & SEQ_NEXT)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void cEm00::func_00246370() {
    u16 flag;
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        if (field_0x564 == OBJ_ID_EM56) {
            motion = m_pData[2785] + (u32)m_pData;
            seq = m_pData[2786] + (u32)m_pData;
        } else {
            motion = m_pData[2830] + (u32)m_pData;
            seq = m_pData[2831] + (u32)m_pData;
        }
        flag = getMotionFlag();
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_WorkTime[0] = 30.0f;
        m_Rno2++;
    case 1:
        if (m_WorkTime[0] > 0.0f) {
            m_Flag |= FLAG_ARMOR;
            m_WorkTime[0] -= m_MotionSpeed;
        }
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        if (moveMotion(this) || (field_0x3ac & SEQ_NEXT)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

/* ---- acting: states 143 to 160 ---- */

void cEm00::func_002464E0() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_MutekiTime = 3.0f;
    m_LockOff = 1;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        motion = m_pData[2369] + (u32)m_pData;
        seq = m_pData[2370] + (u32)m_pData;
        flag = getMotionFlag();
        m_Flag &= ~0x20000000;
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[2363] + (u32)m_pData, m_pData[2364] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_Flag & 0x20000000) {
            setNextAfterAttack();
        }
        break;
    }
}

INCLUDE_ASM(func_00246698__5cEm00);

void cEm00::func_00246D18() {
    u16 flag;

    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[38] + (u32)m_pData, m_pData[39] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_Flag &= ~0x20000000;
        m_Rno2++;
    case 1:
        moveMotion(this);
        if (m_Flag & 0x20000000) {
            m_Rno2++;
        }
        break;
    case 2:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[243] + (u32)m_pData, m_pData[244] + (u32)m_pData, 6, 0.0f, flag, 0);
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            m_Rno2++;
            break;
        }
        break;
    case 4:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[38] + (u32)m_pData, m_pData[39] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_Flag &= ~0x20000000;
        m_Rno2++;
    case 5:
        moveMotion(this);
        if (m_Flag & 0x20000000) {
            m_Rno2++;
            break;
        }
        break;
    case 6:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[249] + (u32)m_pData, m_pData[250] + (u32)m_pData, 6, 0.0f, flag, 0);
        m_Rno2++;
    case 7:
        if (moveMotion(this)) {
            m_Rno2 = 4;
            break;
        }
        break;
    }
    if ((field_0x3ac & SEQ_BLOW) && m_WorkI[0]) {
        m_WorkI[0] = 0;
        func_002744E0();
    }
}

void cEm00::func_00246F40() {
    u16 flag;

    g_CollSolidManage.SetActive(this, 0);
    m_Flag |= 0x20000;
    m_Flag |= 0x10000;
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        SetMotion(this, m_pData[781] + (u32)m_pData, m_pData[782] + (u32)m_pData, 10, 80.0f, flag, 0);
        m_Stun = 99999;
        ckStun();
        m_Rno2++;
    case 1:
        m_Flag |= 0x20000;
        if (moveMotion(this)) {
            setDizzy();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void cEm00::func_00247050() {
    u16 flag;

    m_LockOff = 1;
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        SetMotion(this, m_pData[1066] + (u32)m_pData, m_pData[1067] + (u32)m_pData, 10, 0.0f, flag, 0);
        m_WorkTime[0] = fRand1_1() * 150.0f + 150.0f;
        m_Rno2++;
    case 1:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_WorkTime[0] -= m_MotionSpeed;
        if (m_WorkTime[0] <= 0.0f) {
            m_Rno2 = 2;
        }
        if (field_0x16c0 > 0.0f) {
            setNextAfterAttack();
            return;
        }
        break;
    case 2:
        flag = getMotionFlag();
        SetMotion(this, m_pData[1130] + (u32)m_pData, m_pData[1133] + (u32)m_pData, 10, 0.0f, flag, 0);
        if (field_0x6f0) {
            field_0x6f0->setActA14(0);
        }
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm00::func_00247218() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_LockOff = 1;
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        if (field_0x564 == OBJ_ID_EM4F) {
            motion = m_pData[2012] + (u32)m_pData;
            seq = m_pData[2013] + (u32)m_pData;
        } else {
            motion = m_pData[2014] + (u32)m_pData;
            seq = m_pData[2015] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_StateTimer = 10;
        field_0x623 = 1;
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_StateTimer > 0) {
            m_StateTimer--;
            return;
        }
        field_0x623 = 0;
    }
}

INCLUDE_ASM(func_00247320__5cEm00);

void cEm00::func_00247588() {
    u16 flag;
    cPlBase *pPl;

    pPl = Getplayer();
    m_Flag |= 0x30000;
    m_MutekiTime = 3.0f;
    m_ModelFlag |= 0x10000;
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        SetMotion(this, m_pData[3053] + (u32)m_pData, m_pData[3054] + (u32)m_pData, 0, 0.0f, flag, 0);
        field_0x708->setActB28();
        m_Rno2++;
    case 1:
        CamManager.setPartsCamera(0);
        CamManager.m_PartsCamera.SetParts(this, getParts(27), getParts(28));
        if (moveMotion(this)) {
            ((pl00 *)pPl)->clearMotionCam(0, 1);
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void cEm00::func_00247708() {
    u16 flag;

    m_Flag |= 0x30000;
    m_MutekiTime = 3.0f;
    m_ModelFlag |= 0x10000;
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        SetMotion(this, m_pData[2130] + (u32)m_pData, m_pData[2131] + (u32)m_pData, 0, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void cEm00::func_002477F0() {
    u16 flag;

    m_MutekiTime = 3.0f;
    m_Flag |= 0x20000;
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        SetMotion(this, m_pData[2302] + (u32)m_pData, m_pData[2303] + (u32)m_pData, 0, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void cEm00::endSit(cEm00 *pEm) {
    pEm->setRno(0, 153, 2, 0);
}

void cEm00::func_002478D8() {
    u16 flag;

    switch (m_Rno2) {
    case 0:
        m_Rno3 = 0;
        field_0x580 = *m_pPos;
        m_Rno2++;
    case 1:
        *m_pPos = field_0x580;
        m_LockOff = 1;
        m_MutekiTime = 3.0f;
        flag = getMotionFlag();
        SetMotion(this, m_pData[175] + (u32)m_pData, m_pData[176] + (u32)m_pData, 0, 0.0f, flag, 0);
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        field_0x3ac |= 0x400;
        if (m_BackAngAbs < PI / 4.0f) {
            f32 range = 4.0f;

            if (m_Rno3) {
                range = 9.0f;
            }
            if (m_TgtDistSq < range) {
                m_Rno3 = 1;
                g_ActBtn.set(SCE_PRIORITY_7, ACT_TYPE_42, ACT_BTN_TYPE_0, (void *)endSit, this, ACT_FUNC_CALL);
                break;
            }
        }
        m_Rno3 = 0;
        break;
    case 2:
        flag = getMotionFlag();
        SetMotion(this, m_pData[175] + (u32)m_pData, m_pData[176] + (u32)m_pData, 0, 0.0f, flag, 0);
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

INCLUDE_ASM(func_00247B18__5cEm00);

void cEm00::func_00247E60() {
    u16 flag;
    u32 motion;
    u32 seq;
    MESH *pMesh;

    m_ModelFlag |= 0x40000;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        motion = m_pData[3632] + (u32)m_pData;
        seq = m_pData[3633] + (u32)m_pData;
        m_Flag2 |= 0x20000000;
        field_0x186c = 2;
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        field_0x1768 = 600.0f;
        if (m_pEm66) {
            ReleaseObj(m_pEm66);
            m_pEm66 = NULL;
            setEm65Collision();
        }
        {
            tagEFF_PARAM param;

            param.field_0x40 = m_Scale.y;
            SetEffect((eEffDataType)0xBD, (eEffId)0x19, this, &param, 1, (cObj *)-1);
        }
        pMesh = getMeshPtr("z_02");
        if (pMesh) {
            pMesh->m_Flag &= ~1;
        }
        m_Rno2++;
    case 1:
        m_Flag |= FLAG_ARMOR;
        if (moveMotion(this)) {
            setRno(0, 156, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

INCLUDE_ASM(func_00248058__5cEm00);

INCLUDE_ASM(func_00248738__5cEm00);

INCLUDE_ASM(func_00248D00__5cEm00);

INCLUDE_ASM(func_00248FE0__5cEm00);

INCLUDE_ASM(func_00249250__5cEm00);

/* ---- acting: states 161 to 172; the choice of the state while it is hurt (m_Rno0 1) ---- */

/* the same, but he comes to the edge little by little */
void cEm00::approachArenaEdge(f32 a) {
    cMatrix mtx;
    cVec pos;
    f32 rate = 1.0f - m_MotionSpeed * 0.1f;
    f32 ang;

    pos = *m_pPos - ArenaCenter;
    ang = Adjust_theta(capVu0Atan2(pos.x, pos.z) + a);
    MtxInitRotY(mtx, ang);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 26.0f;
    pos *= mtx;
    pos += ArenaCenter;
    m_pPos->x = m_pPos->x * rate + pos.x * (1.0f - rate);
    m_pPos->z = m_pPos->z * rate + pos.z * (1.0f - rate);
    m_Rot.y += Turn_dest_dir(m_Rot.y, Adjust_theta(ang + PI), m_MotionSpeed * (PI / 256.0f));
    m_Rot.y = Adjust_theta(m_Rot.y);
}

/* he moves along the edge of the arena */
void cEm00::moveArenaEdge(f32 a) {
    cMatrix mtx;
    cVec pos;
    f32 ang;

    pos = *m_pPos - ArenaCenter;
    ang = Adjust_theta(capVu0Atan2(pos.x, pos.z) + a);
    MtxInitRotY(mtx, ang);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 26.0f;
    pos *= mtx;
    pos += ArenaCenter;
    m_pPos->x = pos.x;
    m_pPos->z = pos.z;
    m_Rot.y += Turn_dest_dir(m_Rot.y, Adjust_theta(ang + PI), m_MotionSpeed * (PI / 256.0f));
    m_Rot.y = Adjust_theta(m_Rot.y);
}

/* he stands at the edge of the arena and looks at its middle */
void cEm00::setArenaEdge(f32 a) {
    cMatrix mtx;
    cVec pos;

    m_Rot.y = a + PI;
    m_Rot.y = Adjust_theta(m_Rot.y);
    MtxInitRotY(mtx, a);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 26.0f;
    pos *= mtx;
    pos += ArenaCenter;
    m_pPos->x = pos.x;
    m_pPos->z = pos.z;
}

INCLUDE_ASM(func_00249960__5cEm00);

INCLUDE_ASM(func_00249AB0__5cEm00);

void cEm00::func_00249EF8() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_Flag |= 0x30000;
    m_Flag |= FLAG_LOOK_PLAYER;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        motion = m_pData[3929] + (u32)m_pData;
        seq = m_pData[3930] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[3931] + (u32)m_pData;
            if (m_pEm6b) {
                m_pEm6b->setMove_02(1);
            }
            if (m_pEm6c) {
                m_pEm6c->setMove_02(1);
            }
            if (m_pEm6c2) {
                m_pEm6c2->setMove_00();
            }
        } else {
            if (m_pEm6b) {
                m_pEm6b->setMove_02(0);
            }
            if (m_pEm6c) {
                m_pEm6c->setMove_02(0);
            }
            if (m_pEm6c2) {
                m_pEm6c2->setMove_00();
            }
        }
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(0, 161, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_BLOW1) {
        func_0026DB00(2, 0);
    }
}

INCLUDE_ASM(func_0024A0B0__5cEm00);

void cEm00::func_0024A518() {
    u16 flag;

    m_Flag |= 0x30400;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[3935] + (u32)m_pData, m_pData[3936] + (u32)m_pData, 10, 0.0f, flag, 0);
        if (m_pEm6b) {
            m_pEm6b->setMove_03(1, 0);
        }
        if (m_pEm6c) {
            m_pEm6c->setMove_03(1, 0);
        }
        m_Rno2++;
    case 1:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x176c <= 0.0f) {
            m_Rno2++;
            return;
        }
        break;
    case 2:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[3937] + (u32)m_pData, m_pData[3938] + (u32)m_pData, 10, 0.0f, flag, 0);
        if (m_pEm6b) {
            m_pEm6b->setMove_03(2, 0);
        }
        if (m_pEm6c) {
            m_pEm6c->setMove_03(2, 0);
        }
        m_WorkTime[0] = 30.0f;
        m_Rno2++;
    case 3:
        if (m_WorkTime[0] > 0.0f) {
            m_WorkTime[0] -= m_MotionSpeed;
        } else {
            m_Flag &= ~0x1000000;
        }
        approachArenaEdge(0.0f);
        m_Flag |= FLAG_ARMOR;
        if (moveMotion(this)) {
            m_Flag &= ~0x1000000;
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm00::func_0024A768() {
    u16 flag;

    m_Flag |= 0x30000;
    m_Flag |= FLAG_LOOK_PLAYER;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[3939] + (u32)m_pData, m_pData[3940] + (u32)m_pData, 10, 0.0f, flag, 0);
        if (m_pEm6b) {
            m_pEm6b->setMove_04();
        }
        if (m_pEm6c) {
            m_pEm6c->setMove_04();
        }
        if (m_pEm6c2) {
            m_pEm6c2->setMove_04();
        }
        setAttack(50, 59, 62, -1, 0);
        m_WorkTime[0] = 0.0f;
        m_StateTimer = 0;
        m_Rno2++;
    case 1:
        m_Flag |= FLAG_ARMOR;
        if (moveMotion(this)) {
            if (CoreSave.getGameLevel() < 3 && (irand() & 1) && m_TgtDistSq > 64.0f) {
                setRno(0, 108, 0, 0);
                break;
            }
            setRno(0, 161, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_BLOW1) {
        m_WorkTime[0] -= m_MotionSpeed;
        if (m_WorkTime[0] <= 0.0f) {
            m_WorkTime[0] = 35.0f;
            Snd.SeCall(SE_BLK_EM, 30, *this, 0, 0, 0, 0);
            if (irand() & 1) {
                shoot(25, 0);
                shoot(25, 2);
                if (CoreSave.getGameLevel() >= 3) {
                    shoot(25, 1);
                    shoot(25, 3);
                }
                m_StateTimer = 1;
            } else {
                shoot(25, 4);
                shoot(25, 6);
                if (CoreSave.getGameLevel() >= 3) {
                    shoot(25, 5);
                    shoot(25, 7);
                }
                m_StateTimer = 0;
            }
        }
    }
    if (field_0x3ac & SEQ_BLOW1) {
        func_0026DB00(5, 0);
    }
}

void cEm00::func_0024AA68() {
    u16 flag;

    m_Flag |= 0x30400;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[3941] + (u32)m_pData, m_pData[3942] + (u32)m_pData, 10, 0.0f, flag, 0);
        if (m_pEm6b) {
            m_pEm6b->setMove_05();
        }
        if (m_pEm6c) {
            m_pEm6c->setMove_00();
        }
        if (m_pEm6c2) {
            m_pEm6c2->setMove_00();
        }
        m_WorkTime[0] = 30.0f;
        m_Rno2++;
    case 1:
        if (m_WorkTime[0] > 0.0f) {
            m_Flag |= FLAG_ARMOR;
            m_WorkTime[0] -= m_MotionSpeed;
        }
        if (moveMotion(this)) {
            setRno(0, 161, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void cEm00::func_0024ABC0() {
    u16 flag;

    m_Flag |= 0x30000;
    m_Flag |= FLAG_LOOK_PLAYER;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[3943] + (u32)m_pData, m_pData[3944] + (u32)m_pData, 10, 0.0f, flag, 0);
        if (m_pEm6b) {
            m_pEm6b->setMove_06();
        }
        if (m_pEm6c) {
            m_pEm6c->setMove_05();
        }
        if (m_pEm6c2) {
            m_pEm6c2->setMove_05();
        }
        m_WorkTime[0] = 0.0f;
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_WorkTime[0] = 0.0f;
            break;
        case 2:
            m_WorkTime[0] = 5.0f;
            break;
        case 3:
            m_WorkTime[0] = 10.0f;
            break;
        case 4:
            m_WorkTime[0] = 10.0f;
            break;
        case 5:
            m_WorkTime[0] = 15.0f;
            break;
        }
        m_Rno2++;
    case 1:
        m_Flag |= FLAG_ARMOR;
        if (moveMotion(this)) {
            if (CoreSave.getGameLevel() < 3 && (irand() & 1) && m_TgtDistSq > 64.0f) {
                setRno(0, 108, 0, 0);
                break;
            }
            setRno(0, 161, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_NEXT) {
            if (m_WorkTime[0] > 0.0f) {
                m_WorkTime[0] -= m_MotionSpeed;
            } else {
                func_002DC4B8(this);
            }
        }
        break;
    }
    if (field_0x3ac & SEQ_BLOW1) {
        func_0026DB00(1, 0);
    }
    if (field_0x3ac & SEQ_BLOW2) {
        func_0026DB00(1, 1);
    }
}

INCLUDE_ASM(func_0024AE50__5cEm00);

void cEm00::func_0024B218() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_Flag |= 0x30000;
    m_Flag |= FLAG_LOOK_PLAYER;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        motion = m_pData[3945] + (u32)m_pData;
        seq = m_pData[3946] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[3947] + (u32)m_pData;
            if (m_pEm6b) {
                m_pEm6b->setMove_08(1);
            }
            if (m_pEm6c) {
                m_pEm6c->setMove_07(1);
            }
            if (m_pEm6c2) {
                m_pEm6c2->setMove_00();
            }
        } else {
            if (m_pEm6b) {
                m_pEm6b->setMove_08(0);
            }
            if (m_pEm6c) {
                m_pEm6c->setMove_07(0);
            }
            if (m_pEm6c2) {
                m_pEm6c2->setMove_00();
            }
        }
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(0, 161, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_BLOW1) {
        func_0026DB00(4, 0);
    }
}

void cEm00::func_0024B3D0() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_Flag |= 0x30000;
    m_Flag |= FLAG_LOOK_PLAYER;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        motion = m_pData[3948] + (u32)m_pData;
        seq = m_pData[3949] + (u32)m_pData;
        if (CoreSave.getGameLevel() == 5) {
            seq = m_pData[3950] + (u32)m_pData;
            if (m_pEm6b) {
                m_pEm6b->setMove_09(1);
            }
            if (m_pEm6c) {
                m_pEm6c->setMove_08(1);
            }
            if (m_pEm6c2) {
                m_pEm6c2->setMove_08(1);
            }
        } else {
            if (m_pEm6b) {
                m_pEm6b->setMove_09(0);
            }
            if (m_pEm6c) {
                m_pEm6c->setMove_08(0);
            }
            if (m_pEm6c2) {
                m_pEm6c2->setMove_08(0);
            }
        }
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_WorkTime[0] = 30.0f;
        m_Rno2++;
    case 1:
        if (m_WorkTime[0] > 0.0f) {
            m_WorkTime[0] -= m_MotionSpeed;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 256.0f));
        }
        if (moveMotion(this)) {
            if (CoreSave.getGameLevel() < 3 && (irand() & 1) && m_TgtDistSq > 64.0f) {
                setRno(0, 108, 0, 0);
                break;
            }
            setRno(0, 161, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_BLOW1) {
        func_0026DB00(3, 0);
    }
    if (field_0x3ac & SEQ_BLOW2) {
        func_0026DB00(3, 1);
    }
}

INCLUDE_ASM(func_0024B660__5cEm00);

/* 1: he climbs the wall in front of him */
int cEm00::ckClimbWall() {
    switch (field_0x564) {
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
        break;
    default:
        if ((Sys.m_FrameNo & 7) != (field_0x17d0 & 7)) {
            return 0;
        }
        break;
    }
    f32 ang;

    ang = Turn_dest(m_PosOld, m_Rot.y, field_0x16a0, PI);
    if (absF(ang) > PI / 6.0f) {
        return 0;
    }
    cVec from;
    cVec to;
    cVec hit;
    cVec normal;
    AK_HIT_INFO *pInfo;

    from.x = 0.0f;
    from.y = 0.5f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = 0.5f;
    to.z = 0.8f;
    from *= m_Mtx;
    to *= m_Mtx;
    if (ChkLine(from, to, &hit, &normal, 1, 0, &pInfo, 1, 0, 0, 0, 0, true) == 0 || !(pInfo->m_Flag & AK_HIT_INFO::FLAG_CLIMB)) {
        return 0;
    }

    cMatrix mtx;
    cVec pos;

    ang = capVu0Atan2(-normal.x, -normal.z);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = -0.5f;
    MtxInitRotY(mtx, ang);
    pos *= mtx;
    pos += hit;
    pos.y = m_pPos->y;
    field_0x6d0 = pos;
    field_0x6e0 = ang;
    setRno(0, 117, 0, 0);
    return 1;
}

INCLUDE_ASM(ckJumpUp__5cEm00);

/* 1: a wall is behind him, he hits it */
int cEm00::ckHitBackWall() {
    switch (field_0x564) {
    case OBJ_ID_EM08:
    case OBJ_ID_EM09:
    case OBJ_ID_EM0B:
    case OBJ_ID_EM0E:
    case OBJ_ID_EM0F:
    case OBJ_ID_EM10:
    case OBJ_ID_EM11:
    case OBJ_ID_EM13:
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
    case OBJ_ID_EM17:
    case OBJ_ID_EM1C:
    case OBJ_ID_EM1F:
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
    case OBJ_ID_EM23:
    case OBJ_ID_EM26:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM52:
    case OBJ_ID_EM56:
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
    case OBJ_ID_EM7E:
        return 0;
    default: {
        cVec from;
        cVec to;
        cVec hit;
        cVec normal;
        AK_HIT_INFO *pInfo;

        from.x = 0.0f;
        from.y = 0.5f;
        from.z = 0.0f;
        to.x = 0.0f;
        to.y = 0.5f;
        to.z = -0.8f;
        from *= m_Mtx;
        to *= m_Mtx;
        if (ChkLine(from, to, &hit, &normal, 1, 0, &pInfo, 1, 0, 0, 0, 0, true) == 0 || !(pInfo->m_Flag & 0x120)) {
            return 0;
        }

        cMatrix mtx;
        cVec pos;
        f32 ang;

        ang = capVu0Atan2(normal.x, normal.z);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = -0.5f;
        MtxInitRotY(mtx, ang);
        pos *= mtx;
        pos += hit;
        pos.y = m_pPos->y;
        field_0x6d0 = pos;
        field_0x6e0 = ang;
        setRno(1, 23, 0, 0);
        return 1;
    }
    }
}

INCLUDE_ASM(func_0024C0F0__5cEm00);

/* ---- hurt: states 0 and 1 ---- */

INCLUDE_ASM(func_0024C3C8__5cEm00);

INCLUDE_ASM(func_0024DA80__5cEm00);

/* ---- hurt: states 2 to 4 ---- */

INCLUDE_ASM(func_0024F050__5cEm00);

INCLUDE_ASM(func_0024F638__5cEm00);

INCLUDE_ASM(func_002508D8__5cEm00);

/* ---- hurt: states 5 to 7 ---- */

INCLUDE_ASM(func_00252070__5cEm00);

INCLUDE_ASM(func_00253048__5cEm00);

INCLUDE_ASM(func_00253DE8__5cEm00);

/* ---- hurt: states 8 to 11 ---- */

INCLUDE_ASM(func_00254450__5cEm00);

INCLUDE_ASM(func_002557F8__5cEm00);

INCLUDE_ASM(func_00255EB0__5cEm00);

INCLUDE_ASM(func_00256898__5cEm00);

/* ---- hurt: states 12 to 20 ---- */

void cEm00::func_00257560() {
    u16 flag;
    u32 motion;
    u32 seq;

    cDamageTake *pTake = getDamageTake();
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            if (irand() & 1) {
                motion = m_pData[208] + (u32)m_pData;
                seq = m_pData[209] + (u32)m_pData;
            } else {
                motion = m_pData[206] + (u32)m_pData;
                seq = m_pData[207] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            if (irand() & 1) {
                motion = m_pData[691] + (u32)m_pData;
                seq = m_pData[692] + (u32)m_pData;
            } else {
                motion = m_pData[693] + (u32)m_pData;
                seq = m_pData[694] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM60:
            if (irand() & 1) {
                motion = m_pData[3177] + (u32)m_pData;
                seq = m_pData[3178] + (u32)m_pData;
            } else {
                motion = m_pData[3177] + (u32)m_pData;
                seq = m_pData[3178] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM64:
            motion = m_pData[3308] + (u32)m_pData;
            seq = m_pData[3309] + (u32)m_pData;
            if (m_pEm63) {
                m_pEm63->setMove_10(0);
            }
            break;
        case OBJ_ID_EM65:
            motion = m_pData[3682] + (u32)m_pData;
            seq = m_pData[3683] + (u32)m_pData;
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
        case OBJ_ID_EM41:
            if (irand() & 1) {
                motion = m_pData[1498] + (u32)m_pData;
                seq = m_pData[1499] + (u32)m_pData;
            } else {
                motion = m_pData[1496] + (u32)m_pData;
                seq = m_pData[1497] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            if (irand() & 1) {
                motion = m_pData[1498] + (u32)m_pData;
                seq = m_pData[1499] + (u32)m_pData;
            } else {
                motion = m_pData[1496] + (u32)m_pData;
                seq = m_pData[1497] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            if (irand() & 1) {
                motion = m_pData[963] + (u32)m_pData;
                seq = m_pData[964] + (u32)m_pData;
            } else {
                motion = m_pData[965] + (u32)m_pData;
                seq = m_pData[966] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            motion = m_pData[1858] + (u32)m_pData;
            seq = m_pData[1859] + (u32)m_pData;
            break;
        case OBJ_ID_EM23:
            motion = m_pData[2963] + (u32)m_pData;
            seq = m_pData[2964] + (u32)m_pData;
            break;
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
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            if (irand() & 1) {
                motion = m_pData[1232] + (u32)m_pData;
                seq = m_pData[1233] + (u32)m_pData;
            } else {
                motion = m_pData[1230] + (u32)m_pData;
                seq = m_pData[1231] + (u32)m_pData;
            }
            break;
        }
        SetMotion(this, motion, seq, 5, 0.0f, flag, 0);
        Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this), *this, 0, 0, 0, 0);
        Snd.SeCall(SE_BLK_0, 274, *this, 0, 0, 0, 0);
        if (field_0x17c1 == 0) {
            setHp(0);
        }
        if (m_Hp <= 0) {
            setLostHead();
            if (m_Hp <= 0) {
                pTake->SetDamageCollActive(0);
            }
        }
        m_Rno2++;
    case 1:
        m_MutekiTime = 3.0f;
        field_0x434 |= 8;
        if (moveMotion(this)) {
            if (m_Hp <= 0) {
                if (m_Set.m_Flag & SET_FLAG_DEVIL_EVENT) {
                    setRno(2, 3, 0, 0);
                } else {
                    func_0025FE30(0x1000000, 0);
                    setRno(2, 2, 0, 0);
                }
            } else {
                setNextAfterDamage();
            }
        } else {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
        }
        break;
    }
}

void cEm00::func_00257948() {
    u16 flag;
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            if (field_0x3ac & 0x200) {
                if (isDizzy()) {
                    motion = m_pData[214] + (u32)m_pData;
                    seq = m_pData[215] + (u32)m_pData;
                } else {
                    motion = m_pData[218] + (u32)m_pData;
                    seq = m_pData[219] + (u32)m_pData;
                }
            } else {
                motion = m_pData[216] + (u32)m_pData;
                seq = m_pData[217] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM02:
        case OBJ_ID_EM03:
        case OBJ_ID_EM16:
        case OBJ_ID_EM29:
        case OBJ_ID_EM2A:
        case OBJ_ID_EM4B:
            if (field_0x3ac & 0x200) {
                motion = m_pData[489] + (u32)m_pData;
                seq = m_pData[490] + (u32)m_pData;
            } else {
                motion = m_pData[491] + (u32)m_pData;
                seq = m_pData[492] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM56:
        case OBJ_ID_EM7E:
            if (field_0x3ac & 0x200) {
                if (!isDizzy()) {
                    motion = m_pData[2792] + (u32)m_pData;
                    seq = m_pData[2793] + (u32)m_pData;
                    setAttack(30, 27, 55, -1, 0);
                } else {
                    motion = m_pData[2790] + (u32)m_pData;
                    seq = m_pData[2791] + (u32)m_pData;
                }
            } else {
                if (!isDizzy()) {
                    motion = m_pData[2443] + (u32)m_pData;
                    seq = m_pData[2444] + (u32)m_pData;
                    setAttack(30, 27, 55, -1, 0);
                } else {
                    motion = m_pData[216] + (u32)m_pData;
                    seq = m_pData[217] + (u32)m_pData;
                }
            }
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            if (field_0x3ac & 0x200) {
                if (irand() & 1) {
                    motion = m_pData[705] + (u32)m_pData;
                    seq = m_pData[706] + (u32)m_pData;
                } else {
                    motion = m_pData[709] + (u32)m_pData;
                    seq = m_pData[710] + (u32)m_pData;
                }
            } else {
                motion = m_pData[707] + (u32)m_pData;
                seq = m_pData[708] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            if (field_0x3ac & 0x200) {
                if (irand() & 1) {
                    motion = m_pData[705] + (u32)m_pData;
                    seq = m_pData[706] + (u32)m_pData;
                } else {
                    motion = m_pData[709] + (u32)m_pData;
                    seq = m_pData[710] + (u32)m_pData;
                }
            } else {
                motion = m_pData[707] + (u32)m_pData;
                seq = m_pData[708] + (u32)m_pData;
            }
            Snd.SeCall(SE_BLK_EM, (s16)(GetSeqSEBase(this) + 35), *this, 0, 0, 0, 0);
            break;
        case OBJ_ID_EM60:
            if (field_0x3ac & 0x200) {
                motion = m_pData[705] + (u32)m_pData;
                seq = m_pData[706] + (u32)m_pData;
            } else {
                motion = m_pData[707] + (u32)m_pData;
                seq = m_pData[708] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM64:
            if (field_0x3ac & 0x200) {
                motion = m_pData[3227] + (u32)m_pData;
                seq = m_pData[3228] + (u32)m_pData;
            } else {
                motion = m_pData[3227] + (u32)m_pData;
                seq = m_pData[3228] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM65:
            if (field_0x3ac & 0x200) {
                motion = m_pData[3529] + (u32)m_pData;
                seq = m_pData[3530] + (u32)m_pData;
            } else {
                motion = m_pData[3529] + (u32)m_pData;
                seq = m_pData[3530] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
            if (field_0x3ac & 0x200) {
                motion = m_pData[1506] + (u32)m_pData;
                seq = m_pData[1507] + (u32)m_pData;
            } else {
                motion = m_pData[1508] + (u32)m_pData;
                seq = m_pData[1509] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM41:
            if (field_0x3ac & 0x200) {
                motion = m_pData[3767] + (u32)m_pData;
                seq = m_pData[3768] + (u32)m_pData;
            } else {
                motion = m_pData[3769] + (u32)m_pData;
                seq = m_pData[3770] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            if (field_0x3ac & 0x200) {
                motion = m_pData[1506] + (u32)m_pData;
                seq = m_pData[1507] + (u32)m_pData;
            } else {
                motion = m_pData[1508] + (u32)m_pData;
                seq = m_pData[1509] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            if (field_0x3ac & 0x200) {
                motion = m_pData[973] + (u32)m_pData;
                seq = m_pData[974] + (u32)m_pData;
            } else {
                motion = m_pData[975] + (u32)m_pData;
                seq = m_pData[976] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            if (field_0x3ac & 0x200) {
                motion = m_pData[1872] + (u32)m_pData;
                seq = m_pData[1873] + (u32)m_pData;
            } else {
                motion = m_pData[1874] + (u32)m_pData;
                seq = m_pData[1875] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM23:
            if (field_0x3ac & 0x200) {
                motion = m_pData[2975] + (u32)m_pData;
                seq = m_pData[2976] + (u32)m_pData;
            } else {
                motion = m_pData[2975] + (u32)m_pData;
                seq = m_pData[2976] + (u32)m_pData;
            }
            break;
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
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            if (field_0x3ac & 0x200) {
                motion = m_pData[1240] + (u32)m_pData;
                seq = m_pData[1241] + (u32)m_pData;
            } else {
                motion = m_pData[1242] + (u32)m_pData;
                seq = m_pData[1243] + (u32)m_pData;
            }
            break;
        }
        if (field_0x6ec) {
            if (field_0x3ac & 0x200) {
                motion = m_pData[489] + (u32)m_pData;
                seq = m_pData[490] + (u32)m_pData;
            } else {
                motion = m_pData[491] + (u32)m_pData;
                seq = m_pData[492] + (u32)m_pData;
            }
        }
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        ckStun();
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            if (isDizzy()) {
                setDizzy();
            } else {
                setNextAfterAttack();
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x564 == OBJ_ID_EM56 || field_0x564 == OBJ_ID_EM7E) {
        moveAttack();
    }
    if ((field_0x3ac & 8) && (field_0x564 == OBJ_ID_EM50 || field_0x564 == OBJ_ID_EM51 || field_0x564 == OBJ_ID_EM60)) {
        m_Flag |= FLAG_ARMOR;
    }
    if (field_0x3ac & SEQ_NEXT) {
        setNextAttack();
    }
}

void cEm00::func_00257E90() {
    u32 motion;
    u32 seq;
    u16 flag;

    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        if (field_0x3ac & 0x200) {
            motion = m_pData[1850] + (u32)m_pData;
            seq = m_pData[1851] + (u32)m_pData;
        } else {
            motion = m_pData[1852] + (u32)m_pData;
            seq = m_pData[1853] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        if (irand() & 1) {
            m_WorkI[0] = 5;
        } else {
            m_WorkI[0] = irand() % 90 + 30;
        }
        m_Rno2++;
    case 1:
        moveMotion(this);
        if (m_WorkI[0] > 0) {
            m_WorkI[0]--;
        } else {
            m_Rno2 = 2;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        flag = getMotionFlag();
        if (field_0x3ac & 0x200) {
            motion = m_pData[1872] + (u32)m_pData;
            seq = m_pData[1873] + (u32)m_pData;
        } else {
            motion = m_pData[1874] + (u32)m_pData;
            seq = m_pData[1875] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            if (isDizzy()) {
                Snd.SeCall(SE_BLK_0, 140, *this, 0, 0, 0, 0);
                setDizzy();
            } else {
                setNextAfterAttack();
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

INCLUDE_ASM(func_002580B8__5cEm00);

void cEm00::func_00258C40() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_Flag |= 0x4000;
    switch (m_Rno2) {
    case 0:
        switch (field_0x564) {
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[787] + (u32)m_pData;
            seq = m_pData[788] + (u32)m_pData;
            break;
        default:
            motion = m_pData[787] + (u32)m_pData;
            seq = m_pData[788] + (u32)m_pData;
            break;
        }
        flag = getMotionFlag();
        SetMotion(this, motion, seq, 10, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(0, 110, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm00::func_00258D80() {
    u16 flag;
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            if (irand() & 1) {
                motion = m_pData[382] + (u32)m_pData;
                seq = m_pData[383] + (u32)m_pData;
            } else {
                motion = m_pData[384] + (u32)m_pData;
                seq = m_pData[385] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            if (irand() & 1) {
                motion = m_pData[701] + (u32)m_pData;
                seq = m_pData[702] + (u32)m_pData;
            } else {
                motion = m_pData[703] + (u32)m_pData;
                seq = m_pData[704] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            if (irand() & 1) {
                motion = m_pData[701] + (u32)m_pData;
                seq = m_pData[702] + (u32)m_pData;
            } else {
                motion = m_pData[703] + (u32)m_pData;
                seq = m_pData[704] + (u32)m_pData;
            }
            Snd.SeCall(SE_BLK_EM, (s16)(GetSeqSEBase(this) + 35), *this, 0, 0, 0, 0);
            break;
        case OBJ_ID_EM60:
            if (irand() & 1) {
                motion = m_pData[701] + (u32)m_pData;
                seq = m_pData[702] + (u32)m_pData;
            } else {
                motion = m_pData[703] + (u32)m_pData;
                seq = m_pData[704] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM64:
            if (irand() & 1) {
                motion = m_pData[3264] + (u32)m_pData;
                seq = m_pData[3265] + (u32)m_pData;
            } else {
                motion = m_pData[3264] + (u32)m_pData;
                seq = m_pData[3265] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM65:
            if (irand() & 1) {
                motion = m_pData[3590] + (u32)m_pData;
                seq = m_pData[3591] + (u32)m_pData;
            } else {
                motion = m_pData[3590] + (u32)m_pData;
                seq = m_pData[3591] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
            if (irand() & 1) {
                motion = m_pData[1502] + (u32)m_pData;
                seq = m_pData[1503] + (u32)m_pData;
            } else {
                motion = m_pData[1504] + (u32)m_pData;
                seq = m_pData[1505] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM41:
            if (irand() & 1) {
                motion = m_pData[3763] + (u32)m_pData;
                seq = m_pData[3764] + (u32)m_pData;
            } else {
                motion = m_pData[3765] + (u32)m_pData;
                seq = m_pData[3766] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            if (irand() & 1) {
                motion = m_pData[1502] + (u32)m_pData;
                seq = m_pData[1503] + (u32)m_pData;
            } else {
                motion = m_pData[1504] + (u32)m_pData;
                seq = m_pData[1505] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            if (irand() & 1) {
                motion = m_pData[969] + (u32)m_pData;
                seq = m_pData[970] + (u32)m_pData;
            } else {
                motion = m_pData[971] + (u32)m_pData;
                seq = m_pData[972] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            if (irand() & 1) {
                motion = m_pData[382] + (u32)m_pData;
                seq = m_pData[383] + (u32)m_pData;
            } else {
                motion = m_pData[384] + (u32)m_pData;
                seq = m_pData[385] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM23:
            if (irand() & 1) {
                motion = m_pData[2957] + (u32)m_pData;
                seq = m_pData[2958] + (u32)m_pData;
            } else {
                motion = m_pData[2959] + (u32)m_pData;
                seq = m_pData[2960] + (u32)m_pData;
            }
            break;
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
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            if (irand() & 1) {
                motion = m_pData[1236] + (u32)m_pData;
                seq = m_pData[1237] + (u32)m_pData;
            } else {
                motion = m_pData[1238] + (u32)m_pData;
                seq = m_pData[1239] + (u32)m_pData;
            }
            break;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this), *this, 0, 0, 0, 0);
        m_WorkI[0] = 0;
        if (m_pDamageTake) {
            cGameObj *pHit = m_pDamageTake->m_pHitObj;
            if (pHit) {
                m_WorkI[0] = 10;
                m_WorkVec[1] = *pHit->m_pPos;
            }
        }
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(m_WorkVec[1], m_MotionSpeed * (PI / 8.0f));
        }
        if (moveMotion(this)) {
            switch (field_0x564) {
            case OBJ_ID_EM0E:
            case OBJ_ID_EM13:
            case OBJ_ID_EM17:
                field_0x16e8 += 999;
                startAnger(0);
                break;
            }
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm00::func_002591F8() {
    u16 flag;
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        if (m_Hp <= 0) {
            m_Hp = 1;
        }
        switch (field_0x564) {
        default:
            motion = m_pData[400] + (u32)m_pData;
            seq = m_pData[401] + (u32)m_pData;
            break;
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
            motion = m_pData[1766] + (u32)m_pData;
            seq = m_pData[1767] + (u32)m_pData;
            break;
        case OBJ_ID_EM42:
        case OBJ_ID_EM43:
        case OBJ_ID_EM44:
            motion = m_pData[3500] + (u32)m_pData;
            seq = m_pData[3501] + (u32)m_pData;
            break;
        case OBJ_ID_EM56:
        case OBJ_ID_EM7E:
            motion = m_pData[2800] + (u32)m_pData;
            seq = m_pData[2801] + (u32)m_pData;
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[731] + (u32)m_pData;
            seq = m_pData[732] + (u32)m_pData;
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            motion = m_pData[731] + (u32)m_pData;
            seq = m_pData[732] + (u32)m_pData;
            Snd.SeCall(SE_BLK_EM, (s16)(GetSeqSEBase(this) + 35), *this, 0, 0, 0, 0);
            break;
        case OBJ_ID_EM60:
            motion = m_pData[731] + (u32)m_pData;
            seq = m_pData[732] + (u32)m_pData;
            break;
        case OBJ_ID_EM64:
            motion = m_pData[3227] + (u32)m_pData;
            seq = m_pData[3228] + (u32)m_pData;
            break;
        case OBJ_ID_EM65:
            motion = m_pData[3529] + (u32)m_pData;
            seq = m_pData[3530] + (u32)m_pData;
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
            motion = m_pData[1532] + (u32)m_pData;
            seq = m_pData[1533] + (u32)m_pData;
            break;
        case OBJ_ID_EM41:
            motion = m_pData[3781] + (u32)m_pData;
            seq = m_pData[3782] + (u32)m_pData;
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            motion = m_pData[3357] + (u32)m_pData;
            seq = m_pData[3358] + (u32)m_pData;
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            motion = m_pData[969] + (u32)m_pData;
            seq = m_pData[970] + (u32)m_pData;
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            motion = m_pData[400] + (u32)m_pData;
            seq = m_pData[401] + (u32)m_pData;
            break;
        case OBJ_ID_EM23:
            motion = m_pData[2999] + (u32)m_pData;
            seq = m_pData[3000] + (u32)m_pData;
            break;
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
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            motion = m_pData[1268] + (u32)m_pData;
            seq = m_pData[1269] + (u32)m_pData;
            break;
        }
        SetMotion(this, motion, seq, 5, 0.0f, flag, 0);
        Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this), *this, 0, 0, 0, 0);
        m_WorkI[0] = 0;
        if (m_pDamageTake) {
            cGameObj *pHit = m_pDamageTake->m_pHitObj;
            if (pHit) {
                m_WorkI[0] = 10;
                m_WorkVec[1] = *pHit->m_pPos;
            }
        }
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(m_WorkVec[1], m_MotionSpeed * (PI / 8.0f));
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm00::func_00259548() {
    u16 flag;
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        if (canGetWeapon()) {
            if (irand() & 1) {
                field_0x17c3 = 1;
            } else {
                field_0x17c3 = 0;
            }
        }
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            if (field_0x3ac & 0x200) {
                motion = m_pData[386] + (u32)m_pData;
                seq = m_pData[387] + (u32)m_pData;
            } else {
                motion = m_pData[388] + (u32)m_pData;
                seq = m_pData[389] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            if (field_0x3ac & 0x200) {
                motion = m_pData[711] + (u32)m_pData;
                seq = m_pData[712] + (u32)m_pData;
            } else {
                motion = m_pData[713] + (u32)m_pData;
                seq = m_pData[714] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            if (field_0x3ac & 0x200) {
                motion = m_pData[711] + (u32)m_pData;
                seq = m_pData[712] + (u32)m_pData;
            } else {
                motion = m_pData[713] + (u32)m_pData;
                seq = m_pData[714] + (u32)m_pData;
            }
            Snd.SeCall(SE_BLK_EM, (s16)(GetSeqSEBase(this) + 35), *this, 0, 0, 0, 0);
            break;
        case OBJ_ID_EM60:
            if (field_0x3ac & 0x200) {
                motion = m_pData[711] + (u32)m_pData;
                seq = m_pData[712] + (u32)m_pData;
            } else {
                motion = m_pData[713] + (u32)m_pData;
                seq = m_pData[714] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM64:
            if (field_0x3ac & 0x200) {
                motion = m_pData[3227] + (u32)m_pData;
                seq = m_pData[3228] + (u32)m_pData;
            } else {
                motion = m_pData[3227] + (u32)m_pData;
                seq = m_pData[3228] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM65:
            if (field_0x3ac & 0x200) {
                motion = m_pData[3590] + (u32)m_pData;
                seq = m_pData[3591] + (u32)m_pData;
            } else {
                motion = m_pData[3590] + (u32)m_pData;
                seq = m_pData[3591] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
        case OBJ_ID_EM41:
            if (field_0x3ac & 0x200) {
                motion = m_pData[1510] + (u32)m_pData;
                seq = m_pData[1511] + (u32)m_pData;
            } else {
                motion = m_pData[1512] + (u32)m_pData;
                seq = m_pData[1513] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            if (field_0x3ac & 0x200) {
                motion = m_pData[1510] + (u32)m_pData;
                seq = m_pData[1511] + (u32)m_pData;
            } else {
                motion = m_pData[1512] + (u32)m_pData;
                seq = m_pData[1513] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            if (field_0x3ac & 0x200) {
                motion = m_pData[977] + (u32)m_pData;
                seq = m_pData[978] + (u32)m_pData;
            } else {
                motion = m_pData[979] + (u32)m_pData;
                seq = m_pData[980] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            if (field_0x3ac & 0x200) {
                motion = m_pData[386] + (u32)m_pData;
                seq = m_pData[387] + (u32)m_pData;
            } else {
                motion = m_pData[388] + (u32)m_pData;
                seq = m_pData[389] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM23:
            if (field_0x3ac & 8) {
                if (field_0x3ac & 0x200) {
                    motion = m_pData[2973] + (u32)m_pData;
                    seq = m_pData[2974] + (u32)m_pData;
                } else {
                    motion = m_pData[2973] + (u32)m_pData;
                    seq = m_pData[2974] + (u32)m_pData;
                }
            } else {
                motion = m_pData[2971] + (u32)m_pData;
                seq = m_pData[2972] + (u32)m_pData;
            }
            break;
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
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            if (field_0x3ac & 0x200) {
                motion = m_pData[1244] + (u32)m_pData;
                seq = m_pData[1245] + (u32)m_pData;
            } else {
                motion = m_pData[1246] + (u32)m_pData;
                seq = m_pData[1247] + (u32)m_pData;
            }
            break;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        field_0x1866++;
        Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this), *this, 0, 0, 0, 0);
        m_Rno2++;
    case 1:
        g_CollSolidManage.SetActive(this, 0);
        if (m_Rno3) {
            g_CollSolidManage.SetActive(this, 0);
            m_Flag |= 0x20000;
            m_MutekiTime = 3.0f;
            m_Scale.y -= 0.3f;
            if (m_Scale.y <= 0.3f) {
                m_Scale.y = 0.3f;
            }
        }
        field_0x434 |= 8;
        if (moveMotion(this)) {
            if (m_Hp <= 0) {
                if (m_Rno3) {
                    m_Rno2 = 2;
                } else {
                    if (m_Set.m_Flag & SET_FLAG_DEVIL_EVENT) {
                        setRno(2, 3, 0, 0);
                    } else {
                        func_0025FE30(0x1000000, 0);
                        setRno(2, 2, 0, 0);
                    }
                }
            } else {
                setNextAfterDamage();
            }
        }
        break;
    case 2:
        m_WorkTime[0] = 75.0f;
        m_Rno2++;
    case 3:
        g_CollSolidManage.SetActive(this, 0);
        m_Flag |= 0x20000;
        m_MutekiTime = 3.0f;
        field_0x434 |= 8;
        moveMotion(this);
        m_WorkTime[0] -= m_MotionSpeed;
        if (m_WorkTime[0] <= 0.0f) {
            if (m_Set.m_Flag & SET_FLAG_DEVIL_EVENT) {
                setRno(2, 3, 0, 0);
            } else {
                func_0025FE30(0x1000000, 0);
                setRno(2, 2, 0, 0);
            }
        }
        break;
    }
}

void cEm00::func_00259A88() {
    u16 flag;
    u32 motion;
    u32 seq;

    switch (field_0x564) {
    case OBJ_ID_EM1A:
    case OBJ_ID_EM1B:
    case OBJ_ID_EM1C:
    case OBJ_ID_EM1D:
    case OBJ_ID_EM1E:
    case OBJ_ID_EM2C:
    case OBJ_ID_EM2D:
    case OBJ_ID_EM2E:
    case OBJ_ID_EM2F:
    case OBJ_ID_EM48:
    case OBJ_ID_EM49:
    case OBJ_ID_EM4C:
    case OBJ_ID_EM4E:
    case OBJ_ID_EM5A:
        if (m_Rno2 == 0) {
            if (fRand0_1() < 0.25f) {
                m_Rno2 = 2;
            }
        }
        break;
    case OBJ_ID_EM13:
    case OBJ_ID_EM17:
        if ((m_Rno2 == 0) && (CoreSave.getGameLevel() >= 3)) {
            if (irand() & 1) {
                m_Rno2 = 8;
            }
        }
        break;
    }
    switch (m_Rno2) {
    case 0:
        if (canGetWeapon()) {
            if (irand() & 1) {
                field_0x17c3 = 1;
            } else {
                field_0x17c3 = 0;
            }
        }
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            if (field_0x3ac & 0x200) {
                motion = m_pData[390] + (u32)m_pData;
                seq = m_pData[391] + (u32)m_pData;
            } else {
                motion = m_pData[392] + (u32)m_pData;
                seq = m_pData[393] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            if (field_0x3ac & 0x200) {
                motion = m_pData[715] + (u32)m_pData;
                seq = m_pData[716] + (u32)m_pData;
            } else {
                motion = m_pData[717] + (u32)m_pData;
                seq = m_pData[718] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            if (field_0x3ac & 0x200) {
                motion = m_pData[715] + (u32)m_pData;
                seq = m_pData[716] + (u32)m_pData;
            } else {
                motion = m_pData[717] + (u32)m_pData;
                seq = m_pData[718] + (u32)m_pData;
            }
            Snd.SeCall(SE_BLK_EM, (s16)(GetSeqSEBase(this) + 35), *this, 0, 0, 0, 0);
            break;
        case OBJ_ID_EM60:
            if (field_0x3ac & 0x200) {
                motion = m_pData[715] + (u32)m_pData;
                seq = m_pData[716] + (u32)m_pData;
            } else {
                motion = m_pData[717] + (u32)m_pData;
                seq = m_pData[718] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM64:
            if (field_0x3ac & 0x200) {
                motion = m_pData[3227] + (u32)m_pData;
                seq = m_pData[3228] + (u32)m_pData;
            } else {
                motion = m_pData[3227] + (u32)m_pData;
                seq = m_pData[3228] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM65:
            if (field_0x3ac & 0x200) {
                motion = m_pData[3590] + (u32)m_pData;
                seq = m_pData[3591] + (u32)m_pData;
            } else {
                motion = m_pData[3590] + (u32)m_pData;
                seq = m_pData[3591] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
            if (field_0x3ac & 0x200) {
                motion = m_pData[1514] + (u32)m_pData;
                seq = m_pData[1515] + (u32)m_pData;
            } else {
                motion = m_pData[1514] + (u32)m_pData;
                seq = m_pData[1515] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM41:
            if (field_0x3ac & 0x200) {
                motion = m_pData[3771] + (u32)m_pData;
                seq = m_pData[3772] + (u32)m_pData;
            } else {
                motion = m_pData[3771] + (u32)m_pData;
                seq = m_pData[3772] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            if (field_0x3ac & 0x200) {
                motion = m_pData[1514] + (u32)m_pData;
                seq = m_pData[1515] + (u32)m_pData;
            } else {
                motion = m_pData[1514] + (u32)m_pData;
                seq = m_pData[1515] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            if (field_0x3ac & 0x200) {
                motion = m_pData[981] + (u32)m_pData;
                seq = m_pData[982] + (u32)m_pData;
            } else {
                motion = m_pData[983] + (u32)m_pData;
                seq = m_pData[984] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            if (field_0x3ac & 0x200) {
                motion = m_pData[390] + (u32)m_pData;
                seq = m_pData[391] + (u32)m_pData;
            } else {
                motion = m_pData[390] + (u32)m_pData;
                seq = m_pData[391] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM23:
            if (field_0x3ac & 0x200) {
                motion = m_pData[2975] + (u32)m_pData;
                seq = m_pData[2976] + (u32)m_pData;
            } else {
                motion = m_pData[2975] + (u32)m_pData;
                seq = m_pData[2976] + (u32)m_pData;
            }
            break;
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
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            if (field_0x3ac & 0x200) {
                motion = m_pData[1248] + (u32)m_pData;
                seq = m_pData[1249] + (u32)m_pData;
            } else {
                motion = m_pData[1250] + (u32)m_pData;
                seq = m_pData[1251] + (u32)m_pData;
            }
            break;
        }
        m_WorkTime[0] = 1.0f;
        if (field_0x17c1) {
            m_WorkTime[0] = 1.5f;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(m_WorkTime[0]);
        if (field_0x3ac & 8) {
            m_MutekiTime = 2.0f;
        }
        break;
    case 2:
        SetMotion(this, m_pData[1280] + (u32)m_pData, m_pData[1281] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_MutekiTime = 10.0f;
        m_Rno2++;
    case 3:
        m_Flag2 |= 0x80000;
        if (moveMotion(this)) {
            m_Rno2 = 4;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        SetMotion(this, m_pData[1282] + (u32)m_pData, m_pData[1283] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_StateTimer = 5;
        m_Rno2++;
    case 5:
        m_Flag2 |= 0x80000;
        m_Rot.y += Turn_dest(*Getplayer()->m_pPos, m_Rot.y, *m_pPos, m_MotionSpeed * (PI / 32.0f));
        m_Rot.y = Adjust_theta(m_Rot.y);
        if (moveMotion(this)) {
            m_StateTimer--;
            if (m_StateTimer <= 0) {
                m_Rno2 = 6;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        SetMotion(this, m_pData[1284] + (u32)m_pData, m_pData[1285] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 7:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 8:
        if (field_0x3ac & 0x200) {
            motion = m_pData[3037] + (u32)m_pData;
            seq = m_pData[3038] + (u32)m_pData;
            if (field_0x708) {
                field_0x708->setActB14(1);
            }
        } else {
            motion = m_pData[3039] + (u32)m_pData;
            seq = m_pData[3040] + (u32)m_pData;
            if (field_0x708) {
                field_0x708->setActB14(0);
            }
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_MutekiTime = 10.0f;
        m_Rno2++;
    case 9:
        if (moveMotion(this)) {
            m_Rno2 = 10;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 10:
        SetMotion(this, m_pData[3045] + (u32)m_pData, m_pData[3046] + (u32)m_pData, 3, 0.0f, 0, 0);
        if (field_0x708) {
            field_0x708->setActB20();
        }
        m_Rno2++;
    case 11:
        m_Flag |= FLAG_ARMOR;
        if (moveMotion(this)) {
            m_Rno2 = 12;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 12:
        SetMotion(this, m_pData[3041] + (u32)m_pData, m_pData[3042] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_StateTimer = 5;
        if (field_0x708) {
            field_0x708->setActB16();
        }
        m_WorkTime[0] = 3.0f;
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_WorkTime[1] = 60.0f;
            break;
        case 2:
            m_WorkTime[1] = 90.0f;
            break;
        case 3:
        case 4:
            m_WorkTime[1] = 120.0f;
            break;
        case 5:
            m_WorkTime[1] = 120.0f;
            break;
        }
        m_Rno2++;
    case 13:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 64.0f));
        moveMotion(this);
        field_0x330.z = m_MotionSpeed * -0.05f;
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_WorkTime[0] -= m_MotionSpeed;
        if (m_WorkTime[0] <= 0.0f) {
            shoot(18, 0);
            m_WorkTime[0] = 20.0f;
        }
        m_WorkTime[1] -= m_MotionSpeed;
        if (m_WorkTime[1] <= 0.0f) {
            m_Rno2 = 14;
        }
        break;
    case 14:
        SetMotion(this, m_pData[3043] + (u32)m_pData, m_pData[3044] + (u32)m_pData, 3, 0.0f, 0, 0);
        if (field_0x708) {
            field_0x708->setActB18();
        }
        m_Rno2++;
    case 15:
        if (moveMotion(this)) {
            setRno(0, 73, 2, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

/* ---- hurt: states 21 to 34 ---- */

void cEm00::func_0025A3E8() {
    u16 flag;
    u32 motion;
    u32 seq;

    if (m_Rno2 == 0) {
        switch (field_0x564) {
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            m_Rno2 = 2;
            break;
        }
    }
    switch (m_Rno2) {
    case 0:
        if (canGetWeapon()) {
            if (irand() & 1) {
                field_0x17c3 = 1;
            } else {
                field_0x17c3 = 0;
            }
        }
        flag = getMotionFlag();
        dropWeapon();
        switch (field_0x564) {
        case OBJ_ID_EM56:
        case OBJ_ID_EM7E:
            motion = m_pData[2698] + (u32)m_pData;
            seq = m_pData[2699] + (u32)m_pData;
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[727] + (u32)m_pData;
            seq = m_pData[728] + (u32)m_pData;
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            motion = m_pData[727] + (u32)m_pData;
            seq = m_pData[728] + (u32)m_pData;
            Snd.SeCall(SE_BLK_EM, (s16)(GetSeqSEBase(this) + 35), *this, 0, 0, 0, 0);
            break;
        case OBJ_ID_EM60:
            motion = m_pData[727] + (u32)m_pData;
            seq = m_pData[728] + (u32)m_pData;
            break;
        case OBJ_ID_EM64:
            motion = m_pData[3227] + (u32)m_pData;
            seq = m_pData[3228] + (u32)m_pData;
            m_Rno3 = 1;
            break;
        case OBJ_ID_EM65:
            motion = m_pData[3590] + (u32)m_pData;
            seq = m_pData[3591] + (u32)m_pData;
            m_Rno3 = 1;
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
        case OBJ_ID_EM41:
            motion = m_pData[1524] + (u32)m_pData;
            seq = m_pData[1525] + (u32)m_pData;
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            motion = m_pData[1524] + (u32)m_pData;
            seq = m_pData[1525] + (u32)m_pData;
            break;
        case OBJ_ID_EM15:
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
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            motion = m_pData[1260] + (u32)m_pData;
            seq = m_pData[1261] + (u32)m_pData;
            m_Rno3 = 1;
            break;
        default:
            motion = m_pData[398] + (u32)m_pData;
            seq = m_pData[399] + (u32)m_pData;
            break;
        case OBJ_ID_EM23:
            motion = m_pData[2957] + (u32)m_pData;
            seq = m_pData[2958] + (u32)m_pData;
            m_Rno3 = 1;
            break;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        if (m_Rno3 == 0) {
            Snd.SeCall(SE_BLK_0, 0x2D, *this, 0, 0, 0, 0);
            Snd.SeCall(SE_BLK_0, 0x32, *this, 0, 0, 0, 0);
        }
        if (m_Hp <= 0) {
            m_Hp = 1;
        }
        m_AngerTime = 0;
        m_Rno2++;
    case 1:
        if (m_Rno3 == 0) {
            m_Flag |= 0x40000;
        }
        if (moveMotion(this)) {
            if (m_Rno3 == 0) {
                setNextAfterAttack();
            } else {
                setRno(0, 107, 0, 1);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        if (canGetWeapon()) {
            if (irand() & 1) {
                field_0x17c3 = 1;
            } else {
                field_0x17c3 = 0;
            }
        }
        flag = getMotionFlag();
        dropWeapon();
        SetMotion(this, m_pData[993] + (u32)m_pData, m_pData[994] + (u32)m_pData, 0, 0.0f, flag, 0);
        Snd.SeCall(SE_BLK_0, 0x2D, *this, 0, 0, 0, 0);
        Snd.SeCall(SE_BLK_0, 0x32, *this, 0, 0, 0, 0);
        if (m_Hp <= 0) {
            m_Hp = 1;
        }
        m_AngerTime = 0;
        m_Rno2++;
    case 3:
        m_Flag |= 0x40000;
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        flag = getMotionFlag();
        SetMotion(this, m_pData[995] + (u32)m_pData, m_pData[996] + (u32)m_pData, 0, 0.0f, flag, 0);
        m_WorkTime[0] = 150.0f;
        m_Rno2++;
    case 5:
        m_Flag |= 0x40000;
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_WorkTime[0] -= m_MotionSpeed;
        if (m_WorkTime[0] <= 0.0f) {
            setNextAfterDamage();
        }
        break;
    }
}

void cEm00::func_0025A920() {
    g_CollSolidManage.SetActive(this, 0);
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[1057] + (u32)m_pData, m_pData[1058] + (u32)m_pData, 3, 0.0f, 0, 0);
        Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this), *this, 0, 0, 0, 0);
        field_0x1866++;
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        SetMotion(this, m_pData[1055] + (u32)m_pData, m_pData[1056] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_WorkTime[0] = 150.0f;
        m_Rno2++;
    case 3:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_WorkTime[0] -= m_MotionSpeed;
        if (m_WorkTime[0] <= 0.0f) {
            m_Rno2++;
        }
        break;
    case 4:
        SetMotion(this, m_pData[1061] + (u32)m_pData, m_pData[1062] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_MutekiTime = 5.0f;
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    field_0x3ac |= 0x400;
}

void cEm00::func_0025AB70() {
    u16 flag;
    u32 motion;
    u32 seq;
    m_Flag2 |= 0x40;
    switch (m_Rno2) {
    case 0:
        switch (field_0x564) {
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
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
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            motion = m_pData[1097] + (u32)m_pData;
            seq = m_pData[1098] + (u32)m_pData;
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[549] + (u32)m_pData;
            seq = m_pData[550] + (u32)m_pData;
            break;
        case OBJ_ID_EM60:
            motion = m_pData[549] + (u32)m_pData;
            seq = m_pData[550] + (u32)m_pData;
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
        case OBJ_ID_EM41:
            motion = m_pData[1395] + (u32)m_pData;
            seq = m_pData[1396] + (u32)m_pData;
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            motion = m_pData[1395] + (u32)m_pData;
            seq = m_pData[1396] + (u32)m_pData;
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            motion = m_pData[1776] + (u32)m_pData;
            seq = m_pData[1777] + (u32)m_pData;
            break;
        case OBJ_ID_EM23:
            motion = m_pData[2957] + (u32)m_pData;
            seq = m_pData[2958] + (u32)m_pData;
            break;
        case OBJ_ID_EM00:
        case OBJ_ID_EM7E:
        default:
            motion = m_pData[71] + (u32)m_pData;
            seq = m_pData[72] + (u32)m_pData;
            break;
        }
        g_CollSolidManage.SetPriority(this, (cCollisionSolidManageUnit::ePRIORITY)0);
        field_0x580 = field_0x6d0 - *m_pPos;
        m_Rot.y = field_0x6e0;
        flag = getMotionFlag();
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_WorkTime[0] = 150.0f;
        m_Rno2++;
    case 1:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_WorkTime[0] -= m_MotionSpeed;
        if (m_WorkTime[0] <= 0.0f) {
            g_CollSolidManage.SetPriority(this, (cCollisionSolidManageUnit::ePRIORITY)5);
            if (field_0x17bb && (field_0x1740 <= 0.0f)) {
                setGuard(0);
                return;
            }
            setNextAfterAttack();
        }
        break;
    }
}

void cEm00::func_0025ADC0() {
    u32 motion;
    u32 seq;
    u16 flag;

    cVec speed;

    m_LockOff = 1;
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            motion = m_pData[73] + (u32)m_pData;
            seq = m_pData[74] + (u32)m_pData;
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[551] + (u32)m_pData;
            seq = m_pData[552] + (u32)m_pData;
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            motion = m_pData[551] + (u32)m_pData;
            seq = m_pData[552] + (u32)m_pData;
            break;
        case OBJ_ID_EM60:
            motion = m_pData[551] + (u32)m_pData;
            seq = m_pData[552] + (u32)m_pData;
            break;
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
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
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            motion = m_pData[1099] + (u32)m_pData;
            seq = m_pData[1100] + (u32)m_pData;
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            motion = m_pData[73] + (u32)m_pData;
            seq = m_pData[74] + (u32)m_pData;
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
        case OBJ_ID_EM24:
        case OBJ_ID_EM41:
            motion = m_pData[1397] + (u32)m_pData;
            seq = m_pData[1398] + (u32)m_pData;
            break;
        }
        g_CollSolidManage.SetPriority(this, (cCollisionSolidManageUnit::ePRIORITY)5);
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 1:
        m_MutekiTime = 3.0f;
        m_Flag |= 0x1000;
        setAreaBlow(4);
        m_Flag |= 0x10000;
        m_Flag |= 0x20000;
        speed = field_0x580 * 0.1f * m_MotionSpeed;
        *m_pPos += speed;
        field_0x580 -= speed;
        if (moveMotion(this)) {
            m_Hp = 0;
            setRno(2, 2, 0, 1);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_NEXT) {
            cVec from;
            cVec to;
            cVec hit;
            from = m_PosOld;
            to = *m_pPos;
            from.y += 0.5f;
            if (ChkLine(from, to, &hit, 0, 2, 0x400, 0, 0, 0, 0, 0, 0, true) == 1) {
                m_pPos->y = hit.y;
                decHp(50, 0, 0, 0);
                setRno(1, 8, 2, 0);
            }
        }
        break;
    }
}

void cEm00::func_0025B158() {
    u32 motion;
    u32 seq;

    m_ModelFlag |= 0x10000;
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[2269] + (u32)m_pData, m_pData[2270] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_DizzyTime = 0.0f;
        field_0x17a8 = 0;
        m_Stun = 0;
        m_Hp -= 100;
        if (m_Hp <= 0) {
            m_Hp = 0;
        }
        m_Flag2 &= ~0x10380;
        field_0x17be++;
        field_0x17be %= 3;
        switch (field_0x17be) {
        case 0:
            break;
        case 1:
            m_Flag2 |= 0x80;
            if (field_0x564 == OBJ_ID_EM76) {
                m_Flag2 |= 0x200;
            }
            break;
        case 2:
            m_Flag2 |= 0x100;
            if (field_0x564 == OBJ_ID_EM76) {
                m_Flag2 |= 0x200;
            }
            break;
        }
        field_0x1869 = 4;
        m_WorkTime[0] = fRand1_1() * 45.0f + 45.0f;
        m_Rno2++;
    case 1:
        m_LockOff = 1;
        m_MutekiTime = 3.0f;
        field_0x434 |= 8;
        if (moveMotion(this) && (m_Hp <= 0)) {
            dropItem();
            setRno(2, 2, 0, 1);
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_WorkTime[0] -= m_MotionSpeed;
        if ((m_WorkTime[0] <= 0.0f) && (m_Hp > 0)) {
            m_Rno2++;
            return;
        }
        break;
    case 2:
        motion = m_pData[2271] + (u32)m_pData;
        seq = m_pData[2272] + (u32)m_pData;
        if (CoreSave.getGameLevel() >= 3) {
            seq = m_pData[2273] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 0, 0.0f, 0, 0);
        field_0x580.x = fRand1_1() * 0.2f;
        field_0x580.y = 0.0f;
        field_0x580.z = fRand1_1() * 0.2f;
        m_MutekiTime = 50.0f;
        m_Rno2++;
    case 3:
        if (m_MutekiTime > 0.0f) {
            m_LockOff = 1;
            *m_pPos += field_0x580 * m_MotionSpeed;
        }
        if (moveMotion(this)) {
            if (m_TgtDistSq < 6.25f) {
                m_MutekiTime = 5.0f;
                setRno(0, 10, 0, 0);
                return;
            }
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        SetMotion(this, m_pData[2274] + (u32)m_pData, m_pData[2275] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm00::func_0025B5A8() {
    u16 flag;
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        m_Rno3 = irand() & 1;
        if (m_Rno3) {
            motion = m_pData[3965] + (u32)m_pData;
            seq = m_pData[3966] + (u32)m_pData;
        } else {
            motion = m_pData[3963] + (u32)m_pData;
            seq = m_pData[3964] + (u32)m_pData;
        }
        m_Flag &= ~0x1000000;
        SetMotion(this, motion, seq, 2, 0.0f, flag, 0);
        if (m_pEm6b) {
            m_pEm6b->setMove_13(m_Rno3);
        }
        if (m_pEm6c) {
            m_pEm6c->setMove_10(m_Rno3);
        }
        if (m_pEm6c2) {
            m_pEm6c2->setMove_10(m_Rno3);
        }
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            ckStun();
            if (isDizzy()) {
                setDizzy();
                return;
            }
            setNextAfterAttack();
        }
        break;
    }
}

void cEm00::func_0025B6E8() {
    u16 flag;
    u32 motion;
    u32 seq;

    f32 dir;
    f32 ang;
    switch (m_Rno2) {
    case 0:
        dir = PI;
        flag = getMotionFlag();
        ang = 0.0f;
        if (m_pDamageTake && m_pDamageTake->m_pHitObj) {
            cVec v = m_pDamageTake->m_HitVec;
            f32 z = v.z;
            ang = Turn_dest_dir(m_Rot.y, capVu0Atan2(v.x, z), PI);
            dir = absF(ang);
        }
        if (m_Rno3 == 2) {
            if (ang < 0.0f) {
                m_Rno3 = 2;
            } else {
                m_Rno3 = 3;
            }
            if (dir < PI / 4.0f) {
                m_Rno3 = 4;
            }
            if (dir > PI / 4.0f * 3.0f) {
                m_Rno3 = 5;
            }
        }
        switch (m_Rno3) {
        case 0:
        default:
            motion = m_pData[3953] + (u32)m_pData;
            seq = m_pData[3954] + (u32)m_pData;
            break;
        case 1:
            motion = m_pData[3951] + (u32)m_pData;
            seq = m_pData[3952] + (u32)m_pData;
            break;
        case 2:
            motion = m_pData[3955] + (u32)m_pData;
            seq = m_pData[3956] + (u32)m_pData;
            m_Flag &= ~0x1000000;
            break;
        case 3:
            motion = m_pData[3957] + (u32)m_pData;
            seq = m_pData[3958] + (u32)m_pData;
            m_Flag &= ~0x1000000;
            break;
        case 4:
            motion = m_pData[3959] + (u32)m_pData;
            seq = m_pData[3960] + (u32)m_pData;
            m_Flag &= ~0x1000000;
            break;
        case 5:
            motion = m_pData[3961] + (u32)m_pData;
            seq = m_pData[3962] + (u32)m_pData;
            m_Flag &= ~0x1000000;
            break;
        }
        SetMotion(this, motion, seq, 2, 0.0f, flag, 0);
        if (m_pEm6b) {
            m_pEm6b->setMove_14(m_Rno3);
        }
        if (m_pEm6c) {
            m_pEm6c->setMove_11(m_Rno3);
        }
        if (m_pEm6c2) {
            m_pEm6c2->setMove_00();
        }
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            if (m_Rno3 >= 2) {
                ckStun();
                if (isDizzy()) {
                    setDizzy();
                    return;
                }
            }
            setNextAfterAttack();
        }
        break;
    }
    if (field_0x176c <= 0.0f) {
        setRno(0, 165, 2, 0);
    }
}

void cEm00::func_0025B9F0() {
    u16 flag;
    u32 motion;
    u32 seq;
    cPlBase *pPl = Getplayer();

    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        motion = m_pData[3981] + (u32)m_pData;
        seq = m_pData[3982] + (u32)m_pData;
        m_LookAng = 0.0f;
        m_Flag &= ~0x1000000;
        SetMotion(this, motion, seq, 2, 0.0f, flag, 0);
        if (m_pEm6b) {
            m_pEm6b->setMove_15(0);
        }
        if (m_pEm6c) {
            m_pEm6c->setMove_12(0);
        }
        if (m_pEm6c2) {
            m_pEm6c2->setMove_12(0);
        }
        m_StateTimer = 1;
        m_Stun += 50;
        ckStun();
        m_Rno2++;
    case 1:
        m_MutekiTime = 3.0f;
        if (m_DizzyTime > 0.0f) {
            m_DizzyTime = 150.0f;
        }
        if (moveMotion(this)) {
            setRno(1, 15, 4, 0);
            if (m_Hp < 2) {
                m_Hp = 0;
            }
        }
        if ((field_0x3ac & SEQ_NEXT) && (m_Hp >= 2) && (!isDizzy())) {
            m_Rno2++;
        }
        break;
    case 2:
        flag = getMotionFlag();
        motion = m_pData[3983] + (u32)m_pData;
        seq = m_pData[3984] + (u32)m_pData;
        m_LookAng = 0.0f;
        SetMotion(this, motion, seq, 2, 0.0f, flag, 0);
        if (m_pEm6b) {
            m_pEm6b->setMove_15(1);
        }
        if (m_pEm6c) {
            m_pEm6c->setMove_12(1);
        }
        if (m_pEm6c2) {
            m_pEm6c2->setMove_12(1);
        }
        m_StateTimer = 1;
        ckStun();
        m_Rno2++;
    case 3:
        m_MutekiTime = 3.0f;
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        break;
    }
    if ((field_0x3ac & SEQ_BLOW1) && m_StateTimer) {
        m_StateTimer = 0;
        decHp(200, pPl, 0, 0);
        if (m_Hp <= 0) {
            m_Hp = 1;
        }
    }
}

void cEm00::func_0025BCC0() {
    cPlBase *pPl = Getplayer();
    g_CollSolidManage.SetActive(this, 0);
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0: {
        dropWeapon();
        s16 hp = m_Hp;
        decHp(50, pPl, 1, 0);
        if (m_Hp <= 0) {
            SetMotion(this, m_pData[332] + (u32)m_pData, m_pData[333] + (u32)m_pData, 0, 0.0f, 0, 0);
            m_StateTimer = 1;
        } else {
            SetMotion(this, m_pData[330] + (u32)m_pData, m_pData[331] + (u32)m_pData, 0, 0.0f, 0, 0);
            m_StateTimer = 0;
        }
        m_Hp = hp;
        m_WorkI[0] = 42;
        m_WorkI[1] = 1;
        field_0x56e = 30;
        m_SeTimer = 15;
        m_Rno2++;
        m_AngerTime = 0;
    }
    case 1:
        if (!(field_0x3ac & 8)) {
            m_Flag |= 0x10000;
            m_pPos->y = pPl->m_pPos->y - (m_Scale.y - 1.0f) * 0.1f;
        }
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        if ((field_0x3ac & SEQ_BLOW2) && m_WorkI[1]) {
            m_WorkI[1] = 0;
            decHp(50, pPl, 1, 0);
            if (m_StateTimer) {
                m_Hp = 0;
            }
            g_HeatSys.AddHeatGage(10.0f, 0);
        }
        if (moveMotion(this)) {
            if (m_Hp <= 0) {
                if (m_Set.m_Flag & SET_FLAG_DEVIL_EVENT) {
                    setRno(2, 3, 0, 0);
                    return;
                }
                func_0025FE30(0x1000000, 0);
                setRno(2, 2, 0, 0);
            } else {
                setNextAfterDamage();
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_SeTimer) {
            m_SeTimer--;
        } else {
            m_SeTimer = 999;
            if (field_0x186b >= 5 && m_Rno3 == 1 && (irand() & 1)) {
                setRno(0, 77, 0, m_Rno3);
                ((pl00 *)pPl)->setCatched(this, 2);
            }
        }
        break;
    }
    if (field_0x3ac & SEQ_BLOW1) {
        setAreaBlow(0);
    }
}

void cEm00::func_0025C010() {
    cPlBase *pPl = Getplayer();
    g_CollSolidManage.SetActive(this, 0);
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        SetMotion(this, m_pData[1053] + (u32)m_pData, m_pData[1054] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_WorkI[0] = 42;
        field_0x56e = 15;
        m_Rno2++;
        m_AngerTime = 0;
    case 1:
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            if (m_WorkI[0] <= 0) {
                decHp(50, pPl, 1, 0);
                g_HeatSys.AddHeatGage(10.0f, 0);
            }
        }
        if (moveMotion(this)) {
            if (m_Hp <= 0) {
                setRno(2, 4, 0, 0);
            } else {
                setRno(1, 22, 2, 0);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    field_0x3ac |= 0x400;
}

void cEm00::func_0025C1D0() {
    cPlBase *pPl = Getplayer();
    m_MotionSpeed = pPl->m_MotionSpeed;
    SetMotionStep(this, m_MotionSpeed);
    m_MutekiTime = 3.0f;
    g_CollSolidManage.SetActive(this, 0);
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        SetMotion(this, m_pData[806] + (u32)m_pData, m_pData[807] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_AngerTime = 0;
        m_Rno2++;
    case 1:
        m_Flag |= 0x10000;
        m_pPos->y = pPl->m_pPos->y - (m_Scale.y - 1.0f) * 0.1f;
        *m_pPos += pPl->field_0x550;
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        dropWeapon();
        SetMotion(this, m_pData[808] + (u32)m_pData, m_pData[809] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        m_Flag |= 0x10000;
        m_pPos->y = pPl->m_pPos->y - (m_Scale.y - 1.0f) * 0.1f;
        *m_pPos += pPl->field_0x550;
        if (moveMotion(this)) {
            decHp(8, pPl, 1, 0);
            g_HeatSys.AddHeatGage(0.5f, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_Rno2 = pPl->m_Rno2;
        break;
    case 4:
        dropWeapon();
        SetMotion(this, m_pData[810] + (u32)m_pData, m_pData[811] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_WorkI[0] = 1;
        field_0x56e = 15;
        m_Rno2++;
    case 5:
        if (!(field_0x3ac & 8)) {
            m_Flag |= 0x10000;
            m_pPos->y = pPl->m_pPos->y - (m_Scale.y - 1.0f) * 0.1f;
        }
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        if ((field_0x3ac & SEQ_BLOW1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            decHp(20, pPl, 1, 0);
            g_HeatSys.AddHeatGage(1.0f, 0);
        }
        if (moveMotion(this)) {
            if (m_Hp <= 0) {
                func_0025FE30(0x1000000, 0);
                setRno(2, 2, 0, 0);
                return;
            }
            setNextAfterDamage();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm00::func_0025C5D8() {
    cPlBase *pPl = Getplayer();
    g_CollSolidManage.SetActive(this, 0);
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        SetMotion(this, m_pData[3839] + (u32)m_pData, m_pData[3840] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_WorkI[0] = 42;
        m_WorkI[1] = 1;
        field_0x56e = 30;
        m_Rno2++;
        m_AngerTime = 0;
    case 1:
        if (!(field_0x3ac & 8)) {
            m_Flag |= 0x10000;
            m_pPos->y = pPl->m_pPos->y - (m_Scale.y - 1.0f) * 0.1f;
        }
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        if ((field_0x3ac & SEQ_BLOW2) && m_WorkI[1]) {
            m_WorkI[1] = 0;
            decHp(100, pPl, 1, 0);
            g_HeatSys.AddHeatGage(10.0f, 0);
        }
        if (moveMotion(this)) {
            if (m_Hp <= 0) {
                if (m_Set.m_Flag & SET_FLAG_DEVIL_EVENT) {
                    setRno(2, 3, 0, 0);
                    return;
                }
                func_0025FE30(0x1000000, 0);
                setRno(2, 2, 0, 0);
            } else {
                setNextAfterDamage();
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_BLOW1) {
        setAreaBlow(0);
    }
}

void cEm00::func_0025C830() {
    cPlBase *pPl = Getplayer();
    m_MotionSpeed = pPl->m_MotionSpeed;
    SetMotionStep(this, m_MotionSpeed);
    g_CollSolidManage.SetActive(this, 0);
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        SetMotion(this, m_pData[1544] + (u32)m_pData, m_pData[1545] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_AngerTime = 0;
        m_Rno2++;
    case 1:
        m_MutekiTime = 3.0f;
        m_Flag |= 0x10000;
        m_pPos->y = pPl->m_pPos->y;
        *m_pPos += pPl->field_0x550;
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        dropWeapon();
        SetMotion(this, m_pData[1546] + (u32)m_pData, m_pData[1547] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        m_MutekiTime = 3.0f;
        m_Flag |= 0x10000;
        m_pPos->y = pPl->m_pPos->y;
        *m_pPos += pPl->field_0x550;
        if (moveMotion(this)) {
            decHp(8, pPl, 1, 0);
            g_HeatSys.AddHeatGage(1.0f, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_Rno2 = pPl->m_Rno2;
        break;
    case 4:
        SetMotion(this, m_pData[1550] + (u32)m_pData, m_pData[1551] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_WorkI[0] = 1;
        field_0x56e = 15;
        m_Rno2++;
    case 5:
        m_MutekiTime = 3.0f;
        m_Flag |= 0x10000;
        m_pPos->y = pPl->m_pPos->y;
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        if (moveMotion(this)) {
            if (m_Hp <= 0) {
                func_0025FE30(0x1000000, 0);
                setRno(2, 2, 0, 0);
                return;
            }
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_BLOW1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            decHp(20, pPl, 1, 0);
            g_HeatSys.AddHeatGage(1.0f, 0);
        }
        if ((field_0x3ac & SEQ_NEXT) && (m_Hp > 0)) {
            pPl->m_Rno2 = 6;
            m_Rno2 = 6;
        }
        break;
    case 6:
        SetMotion(this, m_pData[1548] + (u32)m_pData, m_pData[1549] + (u32)m_pData, 0, 0.0f, 0, 0);
        field_0x56e = 15;
        m_MutekiTime = 15.0f;
        m_Rno2++;
    case 7:
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        if (moveMotion(this)) {
            if (m_Hp <= 0) {
                func_0025FE30(0x1000000, 0);
                setRno(2, 2, 0, 0);
                return;
            }
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm00::func_0025CCC0() {
    cPlBase *pPl = Getplayer();
    m_MotionSpeed = pPl->m_MotionSpeed;
    SetMotionStep(this, m_MotionSpeed);
    m_MutekiTime = 3.0f;
    g_CollSolidManage.SetActive(this, 0);
    if ((field_0x770 > 0.0f) && (field_0x770 < 10.0f)) {
        field_0x770 = 10.0f;
    }
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        SetMotion(this, m_pData[1328] + (u32)m_pData, m_pData[1329] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_AngerTime = 0;
        m_WorkI[0] = 1;
        m_WorkI[1] = 1;
        m_Rno2++;
    case 1:
        m_Flag |= 0x10000;
        m_pPos->y = pPl->m_pPos->y - (m_Scale.y - 1.0f) * 0.1f;
        *m_pPos += pPl->field_0x550;
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        SetMotion(this, m_pData[1330] + (u32)m_pData, m_pData[1331] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        m_Flag |= 0x10000;
        m_pPos->y = pPl->m_pPos->y - (m_Scale.y - 1.0f) * 0.1f;
        *m_pPos += pPl->field_0x550;
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_Rno2 = pPl->m_Rno2;
        break;
    case 4:
        SetMotion(this, m_pData[1332] + (u32)m_pData, m_pData[1333] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 5:
        m_Flag |= 0x10000;
        m_pPos->y = pPl->m_pPos->y - (m_Scale.y - 1.0f) * 0.1f;
        if (moveMotion(this)) {
            setRno(1, 35, 0, 0);
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_BLOW1) {
        if (m_WorkI[0]) {
            m_WorkI[0] = 0;
            decHp(6, pPl, 1, 0);
            g_HeatSys.AddHeatGage(0.5f, 0);
        }
    } else {
        m_WorkI[0] = 1;
    }
    if ((field_0x3ac & SEQ_BLOW2) && m_WorkI[1]) {
        m_WorkI[1] = 0;
        decHp(20, pPl, 1, 0);
        g_HeatSys.AddHeatGage(1.0f, 0);
    } else {
        m_WorkI[1] = 1;
    }
}

/* ---- hurt: states 35 to 39; dying (m_Rno0 2): states 0 to 4 ---- */

void cEm00::func_0025D0B8() {
    u16 flag;
    m_Flag |= 0x1000;
    if (m_Rno2 == 2 && !(m_Flag & 0x4000000)) {
        m_Rno2 = 4;
    }
    if (m_Rno2 >= 4 && (m_Flag & 0x4000000)) {
        m_Rno2 = 2;
    }
    switch (m_Rno2) {
    case 0:
        field_0x1710 = 0.0f;
        m_WorkVec[0].x = 0.0f;
        m_WorkVec[0].y = 0.0f;
        m_WorkVec[0].z = 0.5f;
        m_WorkVec[0].w = 1.0f;
        if (canGetWeapon()) {
            if (irand() & 1) {
                field_0x17c3 = 1;
            } else {
                field_0x17c3 = 0;
            }
        }
        flag = getMotionFlag();
        SetMotion(this, m_pData[1334] + (u32)m_pData, m_pData[1335] + (u32)m_pData, 2, 0.0f, flag, 0);
        Snd.SeCall(SE_BLK_EM, (s16)(GetSeqSEBase(this) + 12), *this, 0, 0, 0, 0);
        Snd.SeCall(SE_BLK_0, 0x2B, *this, 0, 0, 0, 0);
        Snd.SeCall(SE_BLK_0, 0x2E, *this, 0, 0, 0, 0);
        SetMotionEffect(this, eEffDataType_58, (eEffId)4, 0, eEspEraseMode_2, 0);
        SetMotionEffect(this, eEffDataType_58, (eEffId)8, 0, eEspEraseMode_2, 0);
        m_Rno2++;
    case 1:
        field_0x434 |= 8;
        if (moveMotion(this)) {
            m_Rno2 = 2;
            if (ckR700Area()) {
                setRno(1, 4, 4, 1);
                return;
            }
        }
        field_0x330 = m_WorkVec[0] * m_MotionSpeed;
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_MutekiTime = 15.0f;
        setAreaBlow(0);
        func_00271EB0();
        break;
    case 2:
        flag = getMotionFlag();
        SetMotion(this, m_pData[1336] + (u32)m_pData, m_pData[1337] + (u32)m_pData, 5, 0.0f, flag, 0);
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            if (m_Hp <= 0) {
                if (m_Flag2 & 0x100000) {
                    setRno(2, 2, 0, 0);
                } else if (m_Set.m_Flag & SET_FLAG_DEVIL_EVENT) {
                    setRno(2, 3, 0, 0);
                } else if (func_0025FE30(0x1000000, 0)) {
                    setRno(2, 2, 0, 0);
                } else {
                    setRno(2, 1, 0, 0);
                }
            } else {
                if (ckR700Area()) {
                    return;
                }
                setNextAfterDamage();
            }
            return;
        }
        m_WorkVec[0].z *= 0.92f;
        field_0x330 = m_WorkVec[0];
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_NEXT) && m_Hp <= 0) {
            if (m_Set.m_Flag & SET_FLAG_DEVIL_EVENT) {
                setRno(2, 3, 0, 0);
            } else if (func_0025FE30(0x1000000, 0)) {
                setRno(2, 2, 0, 0);
            } else {
                setRno(2, 1, 0, 0);
            }
        }
        break;
    case 4:
        m_WorkTime[0] = 0.0f;
        m_Rno2++;
    case 5:
        field_0x434 |= 8;
        moveMotion(this);
        field_0x330 = m_WorkVec[0] * m_MotionSpeed;
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_Rno3 == 0) {
            m_MutekiTime = 15.0f;
            setAreaBlow(0);
        }
        u32 wall;
        if ((wall = func_00271EB0()) == 0 || wall >= 3) {
            m_WorkTime[0] += m_MotionSpeed;
            if (m_WorkTime[0] > 60.0f) {
                setRno(2, 2, 0, 1);
            }
        }
        break;
    }
}

void cEm00::func_0025D678() {
    cPlBase *pPl = Getplayer();
    m_MotionSpeed = pPl->m_MotionSpeed;
    SetMotionStep(this, m_MotionSpeed);
    m_MutekiTime = 3.0f;
    g_CollSolidManage.SetActive(this, 0);
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        SetMotion(this, m_pData[3193] + (u32)m_pData, m_pData[3194] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_AngerTime = 0;
        m_SeTimer = 0;
        m_Rno2++;
    case 1:
        *m_pPos += pPl->field_0x550;
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        dropWeapon();
        SetMotion(this, m_pData[3195] + (u32)m_pData, m_pData[3196] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 3:
        *m_pPos += pPl->field_0x550;
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_BLOW1) {
            if (m_WorkI[0]) {
                m_WorkI[0] = 0;
                decHp(10, pPl, 0, 0);
                g_HeatSys.AddHeatGage(0.5f, 0);
            }
        } else {
            m_WorkI[0] = 1;
        }
        m_Rno2 = pPl->m_Rno2;
        break;
    case 4:
        dropWeapon();
        SetMotion(this, m_pData[3197] + (u32)m_pData, m_pData[3198] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_WorkI[0] = 1;
        field_0x56e = 15;
        m_Rno2++;
    case 5:
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        if ((field_0x3ac & SEQ_BLOW2) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            decHp(30, pPl, 0, 0);
            g_HeatSys.AddHeatGage(1.0f, 0);
            if (m_Hp < 2) {
                m_Hp = 1;
            }
        }
        if (moveMotion(this)) {
            if (m_Hp < 2) {
                m_Hp = 1;
            }
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        dropWeapon();
        SetMotion(this, m_pData[3199] + (u32)m_pData, m_pData[3200] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_WorkI[0] = 1;
        field_0x56e = 15;
        m_Rno2++;
    case 7:
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        if ((field_0x3ac & SEQ_BLOW2) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            m_Hp = 0;
        }
        if (moveMotion(this)) {
            m_Hp = 0;
            setRno(2, 2, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_BLOW) {
        if (m_SeTimer) {
            cParts *pParts = getParts(4);
            if (pParts) {
                cVec pos;
                pos.x = fRand1_1() * 0.1f;
                pos.y = fRand1_1() * 0.1f + 0.1f;
                pos.z = fRand0_1() * 0.1f + 0.2f;
                pos *= pParts->m_Mtx;
                SetEffectPos(eEffDataType_0, (eEffId)0x4F, 0, pos, 1.0f, -1);
            }
        }
        m_SeTimer = 0;
    } else {
        m_SeTimer = 1;
    }
}

void cEm00::func_0025DB70() {
    cPlBase *pPl = Getplayer();
    m_MotionSpeed = pPl->m_MotionSpeed;
    SetMotionStep(this, m_MotionSpeed);
    g_CollSolidManage.SetActive(this, 0);
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[3323] + (u32)m_pData, m_pData[3324] + (u32)m_pData, 0, 0.0f, 0, 0);
        if (m_pEm63) {
            m_pEm63->setMove_08(0);
        }
        m_AngerTime = 0;
        m_SeTimer = 0;
        m_Rno2++;
    case 1:
        m_MutekiTime = 3.0f;
        *m_pPos += pPl->field_0x550;
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_Rno2 = pPl->m_Rno2;
        break;
    case 2:
        if (m_pEm63) {
            m_pEm63->setMove_08(1);
        }
        m_Rno2++;
    case 3:
        m_MutekiTime = 3.0f;
        *m_pPos += pPl->field_0x550;
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_Rno2 = pPl->m_Rno2;
        break;
    case 4:
        if (m_pEm63) {
            m_pEm63->setMove_08(2);
        }
        field_0x56e = 15;
        m_Rno2++;
    case 5:
        m_MutekiTime = 3.0f;
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        moveMotion(this);
        if (m_Rno2 != pPl->m_Rno2) {
            if (m_Hp > 0) {
                m_Rno2 = 6;
            } else {
                m_Hp = 0;
                setRno(2, 2, 0, 0);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        SetMotion(this, m_pData[3300] + (u32)m_pData, m_pData[3301] + (u32)m_pData, 3, 0.0f, 0, 0);
        if (m_pEm63) {
            m_pEm63->setMove_08(3);
        }
        field_0x56e = 15;
        m_Rno2++;
    case 7:
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
            m_MutekiTime = 3.0f;
        }
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm00::func_0025DE58() {
    cPlBase *pPl = Getplayer();
    m_MotionSpeed = pPl->m_MotionSpeed;
    SetMotionStep(this, m_MotionSpeed);
    m_MutekiTime = 3.0f;
    g_CollSolidManage.SetActive(this, 0);
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        SetMotion(this, m_pData[3688] + (u32)m_pData, m_pData[3689] + (u32)m_pData, 0, 0.0f, 0, 0);
        if (m_pEm66) {
            m_pEm66->setMotion(0x19);
        }
        m_AngerTime = 0;
        m_SeTimer = 0;
        m_Rno2++;
    case 1:
        *m_pPos += pPl->field_0x550;
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        dropWeapon();
        SetMotion(this, m_pData[3690] + (u32)m_pData, m_pData[3691] + (u32)m_pData, 0, 0.0f, 0, 0);
        if (m_pEm66) {
            m_pEm66->setMotion(0x1A);
        }
        m_WorkI[0] = 1;
        m_WorkTime[0] = 0.0f;
        m_Rno2++;
    case 3:
        *m_pPos += pPl->field_0x550;
        if (moveMotion(this)) {
            m_WorkTime[0] += 1.0f;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_Rno2 = pPl->m_Rno2;
        break;
    case 4:
        dropWeapon();
        SetMotion(this, m_pData[3692] + (u32)m_pData, m_pData[3693] + (u32)m_pData, 0, 0.0f, 0, 0);
        if (m_pEm66) {
            m_pEm66->setMotion(0x1B);
        }
        m_WorkI[0] = 1;
        field_0x56e = 15;
        m_Rno2++;
    case 5:
        if (field_0x56e) {
            field_0x56e--;
            *m_pPos += pPl->field_0x550;
        }
        if (moveMotion(this)) {
            cParts *pParts = getParts(4);
            if (pParts) {
                cVec pos;
                pos.x = fRand1_1() * 0.1f;
                pos.y = fRand1_1() * 0.1f + 0.1f;
                pos.z = fRand0_1() * 0.1f + 0.2f;
                pos *= pParts->m_Mtx;
                SetEffectPos(eEffDataType_0, (eEffId)0x4F, 0, pos, 1.0f, -1);
            }
            decHp((int)(m_WorkTime[0] * 20.0f), pPl, 0, 0);
            g_HeatSys.AddHeatGage(m_WorkTime[0], 0);
            setRno(1, 4, 0, 2);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm00::func_0025E248() {
    cPlBase *pPl = Getplayer();
    m_MotionSpeed = pPl->m_MotionSpeed;
    SetMotionStep(this, m_MotionSpeed);
    m_MutekiTime = 3.0f;
    g_CollSolidManage.SetActive(this, 0);
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[3987] + (u32)m_pData, m_pData[3988] + (u32)m_pData, 0, 0.0f, 0, 0);
        if (m_pEm6b) {
            m_pEm6b->setMove_17(0);
        }
        if (m_pEm6c) {
            m_pEm6c->setMove_14(0);
        }
        if (m_pEm6c2) {
            m_pEm6c2->setMove_14(0);
        }
        m_SeTimer = 0;
        m_Rno2++;
    case 1:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_Rno2 = pPl->m_Rno2;
        break;
    case 2:
        SetMotion(this, m_pData[3989] + (u32)m_pData, m_pData[3990] + (u32)m_pData, 0, 0.0f, 0, 0);
        if (m_pEm6b) {
            m_pEm6b->setMove_17(1);
        }
        if (m_pEm6c) {
            m_pEm6c->setMove_14(1);
        }
        if (m_pEm6c2) {
            m_pEm6c2->setMove_14(1);
        }
        m_Rno2++;
    case 3:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_Rno2 = pPl->m_Rno2;
        break;
    case 4:
        SetMotion(this, m_pData[3991] + (u32)m_pData, m_pData[3992] + (u32)m_pData, 0, 0.0f, 0, 0);
        if (m_pEm6b) {
            m_pEm6b->setMove_17(2);
        }
        if (m_pEm6c) {
            m_pEm6c->setMove_14(2);
        }
        if (m_pEm6c2) {
            m_pEm6c2->setMove_14(2);
        }
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_BLOW) {
        if (field_0x3ac & SEQ_BLOW1) {
            cVec pos;
            pos.x = fRand1_1() * 0.1f;
            pos.y = fRand1_1() * 0.1f + 1.5f;
            pos.z = fRand0_1() * 0.1f + 0.7f;
            pos *= pPl->m_Mtx;
            SetEffectPos(eEffDataType_0, (eEffId)0x4F, 0, pos, 1.0f, -1);
        }
        if (m_SeTimer) {
            if (field_0x3ac & SEQ_BLOW1) {
                decHp(20, pPl, 0, 0);
                if (m_Hp <= 0) {
                    m_Hp = 1;
                }
                g_HeatSys.AddHeatGage(0.5f, 0);
            }
            if (field_0x3ac & SEQ_BLOW2) {
                decHp(200, pPl, 0, 0);
                g_HeatSys.AddHeatGage(0.5f, 0);
            }
        }
        m_SeTimer = 0;
    } else {
        m_SeTimer = 1;
    }
}

INCLUDE_ASM(func_0025E600__5cEm00);

void cEm00::func_0025E790() {
    u16 flag;
    u32 motion;
    u32 seq;

    tagEFF_PARAM param;
    param.field_0x40 = m_Scale.y;
    cDamageTake *pTake = getDamageTake();
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            if (irand() & 1) {
                motion = m_pData[208] + (u32)m_pData;
                seq = m_pData[209] + (u32)m_pData;
            } else {
                motion = m_pData[206] + (u32)m_pData;
                seq = m_pData[207] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            if (irand() & 1) {
                motion = m_pData[691] + (u32)m_pData;
                seq = m_pData[692] + (u32)m_pData;
            } else {
                motion = m_pData[693] + (u32)m_pData;
                seq = m_pData[694] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            if (irand() & 1) {
                motion = m_pData[691] + (u32)m_pData;
                seq = m_pData[692] + (u32)m_pData;
            } else {
                motion = m_pData[693] + (u32)m_pData;
                seq = m_pData[694] + (u32)m_pData;
            }
            Snd.SeCall(SE_BLK_EM, (s16)(GetSeqSEBase(this) + 35), *this, 0, 0, 0, 0);
            break;
        case OBJ_ID_EM60:
            if (irand() & 1) {
                motion = m_pData[3177] + (u32)m_pData;
                seq = m_pData[3178] + (u32)m_pData;
            } else {
                motion = m_pData[3177] + (u32)m_pData;
                seq = m_pData[3178] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM64:
            if (m_Flag2 & 0x10000000) {
                motion = m_pData[3306] + (u32)m_pData;
                seq = m_pData[3307] + (u32)m_pData;
                if (m_pEm63) {
                    m_pEm63->setMove_10(1);
                }
            } else {
                motion = m_pData[3308] + (u32)m_pData;
                seq = m_pData[3309] + (u32)m_pData;
                if (m_pEm63) {
                    m_pEm63->setMove_10(0);
                }
            }
            break;
        case OBJ_ID_EM65:
            motion = m_pData[3682] + (u32)m_pData;
            seq = m_pData[3683] + (u32)m_pData;
            KillEffect(this, 1, eEspEraseMode_2);
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
        case OBJ_ID_EM41:
            if (irand() & 1) {
                motion = m_pData[1498] + (u32)m_pData;
                seq = m_pData[1499] + (u32)m_pData;
            } else {
                motion = m_pData[1496] + (u32)m_pData;
                seq = m_pData[1497] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            if (irand() & 1) {
                motion = m_pData[1498] + (u32)m_pData;
                seq = m_pData[1499] + (u32)m_pData;
            } else {
                motion = m_pData[1496] + (u32)m_pData;
                seq = m_pData[1497] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            if (irand() & 1) {
                motion = m_pData[963] + (u32)m_pData;
                seq = m_pData[964] + (u32)m_pData;
            } else {
                motion = m_pData[965] + (u32)m_pData;
                seq = m_pData[966] + (u32)m_pData;
            }
            break;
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
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            if (irand() & 1) {
                motion = m_pData[1232] + (u32)m_pData;
                seq = m_pData[1233] + (u32)m_pData;
            } else {
                motion = m_pData[1230] + (u32)m_pData;
                seq = m_pData[1231] + (u32)m_pData;
            }
            break;
        }
        SetMotion(this, motion, seq, 5, 0.0f, flag, 0);
        if (!(m_Set.m_Flag & SET_FLAG_DEVIL_EVENT)) {
            if (func_0025FE30(0, 0)) {
                pTake->SetDamageCollActive(0);
            }
        }
        Snd.SeCall(SE_BLK_EM, (s16)(GetSeqSEBase(this) + 8), *this, 0, 0, 0, 0);
        switch (field_0x564) {
        case OBJ_ID_EM07:
        case OBJ_ID_EM40:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4A:
        case OBJ_ID_EM4E:
            SetEffect(eEffDataType_58, (eEffId)0x9F, this, &param, -1, (cObj *)-1);
            Snd.SeCall(SE_BLK_EM, (s16)(GetSeqSEBase(this) + 34), *this, 0, 0, 0, 0);
            break;
        }
        m_Rno2++;
    case 1:
        m_MutekiTime = 3.0f;
        field_0x434 |= 8;
        if (moveMotion(this)) {
            if (m_Set.m_Flag & SET_FLAG_DEVIL_EVENT) {
                setRno(2, 3, 0, 0);
            } else {
                setRno(2, 2, 0, 0);
            }
        } else {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
        }
        break;
    }
}

void cEm00::func_0025ED00() {
    u16 flag;
    u32 motion;
    u32 seq;

    tagEFF_PARAM param;
    param.field_0x40 = m_Scale.y;
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            if (field_0x3ac & 0x200) {
                if (irand() & 1) {
                    motion = m_pData[224] + (u32)m_pData;
                    seq = m_pData[225] + (u32)m_pData;
                } else {
                    motion = m_pData[226] + (u32)m_pData;
                    seq = m_pData[227] + (u32)m_pData;
                }
            } else {
                if (irand() & 1) {
                    motion = m_pData[220] + (u32)m_pData;
                    seq = m_pData[221] + (u32)m_pData;
                } else {
                    motion = m_pData[222] + (u32)m_pData;
                    seq = m_pData[223] + (u32)m_pData;
                }
            }
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            if (field_0x3ac & 0x200) {
                motion = m_pData[721] + (u32)m_pData;
                seq = m_pData[722] + (u32)m_pData;
            } else {
                motion = m_pData[719] + (u32)m_pData;
                seq = m_pData[720] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            if (field_0x3ac & 0x200) {
                motion = m_pData[721] + (u32)m_pData;
                seq = m_pData[722] + (u32)m_pData;
            } else {
                motion = m_pData[719] + (u32)m_pData;
                seq = m_pData[720] + (u32)m_pData;
            }
            Snd.SeCall(SE_BLK_EM, (s16)(GetSeqSEBase(this) + 35), *this, 0, 0, 0, 0);
            break;
        case OBJ_ID_EM60:
            if (field_0x3ac & 0x200) {
                motion = m_pData[721] + (u32)m_pData;
                seq = m_pData[722] + (u32)m_pData;
            } else {
                motion = m_pData[719] + (u32)m_pData;
                seq = m_pData[720] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM64:
            if (field_0x3ac & 0x200) {
                motion = m_pData[3227] + (u32)m_pData;
                seq = m_pData[3228] + (u32)m_pData;
            } else {
                motion = m_pData[3227] + (u32)m_pData;
                seq = m_pData[3228] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM65:
            if (field_0x3ac & 0x200) {
                motion = m_pData[3590] + (u32)m_pData;
                seq = m_pData[3591] + (u32)m_pData;
            } else {
                motion = m_pData[3590] + (u32)m_pData;
                seq = m_pData[3591] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
        case OBJ_ID_EM41:
            if (field_0x3ac & 0x200) {
                motion = m_pData[1518] + (u32)m_pData;
                seq = m_pData[1519] + (u32)m_pData;
            } else {
                motion = m_pData[1516] + (u32)m_pData;
                seq = m_pData[1517] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            if (field_0x3ac & 0x200) {
                motion = m_pData[1518] + (u32)m_pData;
                seq = m_pData[1519] + (u32)m_pData;
            } else {
                motion = m_pData[1516] + (u32)m_pData;
                seq = m_pData[1517] + (u32)m_pData;
            }
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            if (field_0x3ac & 0x200) {
                motion = m_pData[987] + (u32)m_pData;
                seq = m_pData[988] + (u32)m_pData;
            } else {
                motion = m_pData[985] + (u32)m_pData;
                seq = m_pData[986] + (u32)m_pData;
            }
            break;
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
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            if (field_0x3ac & 0x200) {
                motion = m_pData[1254] + (u32)m_pData;
                seq = m_pData[1255] + (u32)m_pData;
            } else {
                motion = m_pData[1252] + (u32)m_pData;
                seq = m_pData[1253] + (u32)m_pData;
            }
            break;
        }
        SetMotion(this, motion, seq, 5, 0.0f, flag, 0);
        Snd.SeCall(SE_BLK_EM, (s16)(GetSeqSEBase(this) + 8), *this, 0, 0, 0, 0);
        switch (field_0x564) {
        case OBJ_ID_EM07:
        case OBJ_ID_EM40:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4A:
        case OBJ_ID_EM4E:
            SetEffect(eEffDataType_58, (eEffId)0x9F, this, &param, -1, (cObj *)-1);
            Snd.SeCall(SE_BLK_EM, (s16)(GetSeqSEBase(this) + 34), *this, 0, 0, 0, 0);
            break;
        }
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            if (m_Set.m_Flag & SET_FLAG_DEVIL_EVENT) {
                setRno(2, 3, 0, 0);
            } else {
                setRno(2, 2, 0, 0);
            }
        } else {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
        }
        break;
    }
}

INCLUDE_ASM(func_0025F1F0__5cEm00);

void cEm00::func_0025FA18() {
    cPlBase *pPl = Getplayer();
    cDamageTake *pTake = getDamageTake();
    m_MutekiTime = 3.0f;
    if (m_Rno2 == 0) {
        switch (field_0x564) {
        case OBJ_ID_EM1A:
        case OBJ_ID_EM1B:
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
        case OBJ_ID_EM5A:
            m_Rno2 = 2;
            break;
        }
    }
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[273] + (u32)m_pData, m_pData[274] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_LockOff = 1;
        field_0x3ac &= ~0x200;
        func_0025FE30(0x400000, 1);
        pTake->SetDamageCollActive(0);
        m_StateTimer = 221;
        m_Rno2++;
    case 1:
        field_0x434 |= 8;
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_StateTimer) {
            m_StateTimer--;
            return;
        }
        setRno(2, 2, 0, 0);
        break;
    case 2:
        SetMotion(this, m_pData[1359] + (u32)m_pData, m_pData[1360] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_LockOff = 1;
        field_0x3ac &= ~0x200;
        func_0025FE30(0x400000, 1);
        pTake->SetDamageCollActive(0);
        m_StateTimer = 285;
        m_Rno2++;
    case 3:
        CamManager.setPartsCamera(0);
        CamManager.m_PartsCamera.SetParts(this, getParts(27), getParts(28));
        field_0x434 |= 8;
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_StateTimer) {
            m_StateTimer--;
            return;
        }
        ((pl00 *)pPl)->clearMotionCam(0, 1);
        setRno(2, 2, 0, 0);
        break;
    }
}

void cEm00::func_0025FCF8() {
    u16 flag;
    u32 motion;
    u32 seq;

    cDamageTake *pTake = getDamageTake();
    switch (m_Rno2) {
    case 0:
        flag = getMotionFlag();
        motion = m_pData[1059] + (u32)m_pData;
        seq = motion;
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        pTake->SetDamageCollActive(0);
        Snd.SeCall(SE_BLK_EM, (s16)(GetSeqSEBase(this) + 8), *this, 0, 0, 0, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(2, 2, 0, 0);
        } else {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
        }
        break;
    }
    field_0x3ac |= 0x400;
}

INCLUDE_ASM(func_0025FE30__5cEm00Uii);

/* ---- creating other enemies; the volumes of its blows ---- */

void cEm00::createEm20() {
    if (!isKind(OBJ_ID_EM6A)) {
        return;
    }
    if (m_pEm6b == 0) {
        return;
    }
    cParts *pParts = m_pEm6b->getParts(10);
    if (pParts == 0) {
        return;
    }
    cVec pos;
    pos.x = 0.0f;
    pos.y = 0.1f;
    pos.z = 0.05f;
    pos *= pParts->m_Mtx;
    pos.y -= 1.0f;
    int id = OBJ_ID_NONE;
    for (u32 i = 0; i < func_0028FE58(&g_EmdManager); i++) {
        id = func_0028FED8(&g_EmdManager, i);
        if (id == OBJ_ID_EM20) {
            break;
        }
    }
    SET_EM_DATA data;
    if (id == OBJ_ID_EM20) {
        data.m_Id = (eObjId)id;
        data.m_Pos = pos;
        data.m_AngY = m_Rot.y;
        data.m_Flag = 0;
        data.field_0x2c = 0;
        data.field_0x30 = 0x21;
        data.m_No = 0xFF;
        switch (irand() % 3) {
        case 0:
        default:
            data.field_0x28 = id;
            break;
        case 1:
            data.field_0x28 = OBJ_ID_EM21;
            break;
        case 2:
            data.field_0x28 = OBJ_ID_EM22;
            break;
        }
        g_EmManage.EntryEm(&data, 0, this);
    }
}

INCLUDE_ASM(func_00260438__5cEm00);

int cEm00::getChildNum() {
    if (!isKind(OBJ_ID_EM11)) {
        return 0;
    }
    int num = g_EmManage.getKindEmNum(m_Id, OBJ_ID_EM00);
    num += g_EmManage.getKindEmNum(m_Id, OBJ_ID_EM03);
    num += g_EmManage.getKindEmNum(m_Id, OBJ_ID_EM27);
    num += g_EmManage.getKindEmNum(m_Id, OBJ_ID_EM2A);
    return num;
}

INCLUDE_ASM(func_002606E8__5cEm006eObjId);

void cEm00::createEm1F(int no) {
    if (!isKind(OBJ_ID_EM1F)) {
        return;
    }
    cVec pos;
    pos = *m_pPos;
    f32 ang = m_Rot.y;
    SET_EM_DATA data;
    data.m_Id = (eObjId)m_Id;
    data.m_Pos = pos;
    data.m_AngY = ang;
    data.m_Flag = 0x40C0000;
    data.field_0x28 = field_0x564;
    data.field_0x2c = 0;
    data.m_No = 0xFF;
    switch (no) {
    case 0:
    default:
        data.field_0x30 = 0x12;
        break;
    case 1:
        data.field_0x30 = 0x13;
        break;
    case 2:
        data.field_0x30 = 0x14;
        break;
    case 3:
        data.field_0x30 = 0x15;
        break;
    case 4:
        data.field_0x30 = 0x16;
        break;
    }
    g_EmManage.EntryEm(&data, 0, this);
}

void cEm00::setAttack(int a, int b, int c, int d, s16 e) {
    field_0x1874 = a;
    field_0x1870 = b;
    field_0x1878 = c;
    field_0x187c = d;
    field_0x1880 = e;
    field_0x1888 = a;
    field_0x1884 = b;
    field_0x188c = c;
    field_0x1890 = d;
    field_0x1894 = e;
}

void cEm00::setAttack1(int a, int b, int c, int d, s16 e) {
    field_0x1874 = a;
    field_0x1870 = b;
    field_0x1878 = c;
    field_0x187c = d;
    field_0x1880 = e;
}

void cEm00::setAttack2(int a, int b, int c, int d, s16 e) {
    field_0x1888 = a;
    field_0x1884 = b;
    field_0x188c = c;
    field_0x1890 = d;
    field_0x1894 = e;
}

void cEm00::getPartsLocalPos(int parts, cVec *pOut) {
    *pOut = *m_pPos;
    cParts *pParts = getParts(parts);
    if (pParts) {
        cMatrix mtx;
        cMatrix inv;
        cVec pos;
        MtxInitRotY(mtx, m_Rot.y);
        MtxSetTrans(mtx, *m_pPos);
        MtxInverse(inv, mtx);
        pos = inv * *pParts->m_pPos;
        *pOut = pos;
    }
}

INCLUDE_ASM(moveAttack__5cEm00);

void cEm00::setAreaBlow(u32 type) {
    cVec pos;
    cVec size;
    pos.set(0.0f, 0.0f, 0.0f);
    size.x = 1.0f;
    size.y = 1.0f;
    size.z = 1.0f;
    switch (type) {
    case 0:
    default:
        field_0x690->setNo46(0x2E);
        field_0x690->m_Damage = 10;
        field_0x690->SetDamageCollActive(true);
        pos.set(0.0f, 0.0f, 0.0f);
        size.x = 2.0f;
        size.y = 2.0f;
        size.z = 2.0f;
        break;
    case 1:
        field_0x690->setNo46(0x2F);
        field_0x690->m_Damage = 20;
        field_0x690->SetDamageCollActive(true);
        pos.set(0.0f, 0.0f, 0.0f);
        size.x = 2.0f;
        size.y = 2.0f;
        size.z = 2.0f;
        break;
    case 2:
        field_0x690->setNo46(0x2E);
        field_0x690->m_Damage = 1;
        field_0x690->SetDamageCollActive(true);
        pos.set(0.0f, -2.0f, 0.0f);
        size.x = 0.3f;
        size.y = 1.0f;
        size.z = 0.3f;
        break;
    case 3:
        field_0x690->setNo46(0x2F);
        field_0x690->m_Damage = 20;
        field_0x690->SetDamageCollActive(true);
        pos.set(0.0f, 0.0f, 0.0f);
        size.x = 2.5f;
        size.y = 2.5f;
        size.z = 2.5f;
        break;
    case 4:
        field_0x690->setNo46(0x2E);
        field_0x690->m_Damage = 1;
        field_0x690->SetDamageCollActive(true);
        pos.set(0.0f, -0.5f, 0.0f);
        size.x = 1.0f;
        size.y = 1.5f;
        size.z = 1.0f;
        break;
    }
    field_0x690->SetDamageCollOffset(pos);
    field_0x690->SetDamageCollSize(size);
    cVec vec;
    vec = *m_pPos - m_PosOld;
    field_0x690->SetDmgGiveHitVec(vec);
    field_0x690->setHandOn(-1, 0);
}

inline void cEm00::setCounterBlow(f32 radius) {
    field_0x680->setNo46(0x49);
    field_0x680->SetDamageCollRadius(field_0x684, radius);
    field_0x680->m_Damage = 0;
    field_0x680->SetDamageCollActive(true);
    field_0x680->SetDmgGiveHitVec(ZeroVec);
    field_0x680->setHandOn(-1, 0);
}

void cEm00::setCounterBlow() {
    if (field_0x564 != OBJ_ID_EM60) {
        setCounterBlow(2.0f);
    } else {
        setCounterBlow(3.0f);
    }
}

int cEm00::ckAttackHit() {
    if (field_0x670->m_pHitObj && field_0x670->m_pHitObj->m_Id == OBJ_ID_PL) {
        m_IsAttackHit = 1;
        return 1;
    }
    if (field_0x678->m_pHitObj && field_0x678->m_pHitObj->m_Id == OBJ_ID_PL) {
        m_IsAttackHit = 1;
        return 1;
    }
    if (field_0x680->m_pHitObj && field_0x680->m_pHitObj->m_Id == OBJ_ID_PL) {
        m_IsAttackHit = 1;
        return 1;
    }
    if (field_0x688->m_pHitObj && field_0x688->m_pHitObj->m_Id == OBJ_ID_PL) {
        m_IsAttackHit = 1;
        return 1;
    }
    return 0;
}

/* ---- the reaction to a blow ---- */

INCLUDE_ASM(setNextAttack__5cEm00);

/* ---- effects of the body, the parts of the model, weapons in the hand ---- */

INCLUDE_ASM(func_00268068__5cEm00i);

int cEm00::ckR700FloorAction() {
    switch (field_0x564) {
    case OBJ_ID_EM0F:
    case OBJ_ID_EM10:
    case OBJ_ID_EM26:
        break;
    default:
        return 0;
    }
    if (m_FloorAttr != 1 && m_FloorAttr != 9) {
        return 0;
    }
    if (Sys.m_RoomNo != 0x700) {
        return 0;
    }
    if (field_0x1744 > 0.0f) {
        return 0;
    }
    m_Rno0 = 0;
    m_Rno1 = 134;
    m_Rno2 = 0;
    m_Rno3 = 0;
    return 1;
}

bool cEm00::isClip() const {
    if (stopCk(1)) {
        return true;
    }
    if (cGameObj::isClip()) {
        return true;
    }
    return bitCkTop(Sys.m_Flag58c, 9);
}

void cEm00::vfunc_20() {
}

void cEm00::moveDizzyEffect() {
    if (m_DizzyTime > 0.0f) {
        if (!(m_Flag & FLAG_DIZZY_EFFECT)) {
            m_Flag |= FLAG_DIZZY_EFFECT;
            if (field_0x564 != OBJ_ID_EM23) {
                SetEffectParts(eEffDataType_0, eEffId_4, this, 4, 0.0f, 0.0f, 0.0f, 1.0f, EFFECT_NO_DIZZY);
            } else {
                SetEffectParts(eEffDataType_0, eEffId_4, this, 6, 0.0f, 0.0f, 0.0f, 1.0f, EFFECT_NO_DIZZY);
            }
        }
    } else {
        if (m_Flag & FLAG_DIZZY_EFFECT) {
            m_Flag &= ~FLAG_DIZZY_EFFECT;
            KillEffect(this, EFFECT_NO_DIZZY, (eEspEraseMode)2);
        }
    }
}

void cEm00::moveDarkEffect() {
    tagEFF_PARAM param;

    param.field_0x40 = m_Scale.y;
    bool always = false;
    switch (field_0x564) {
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
        always = true;
        break;
    }
    if (g_EmManage.DarkWorldCk() || always) {
        if (!(m_Flag & FLAG_DARK_EFFECT)) {
            m_Flag |= FLAG_DARK_EFFECT;
            switch (field_0x564) {
            case OBJ_ID_EM00:
            default:
                SetEffect(eEffDataType_58, eEffId_0B, this, &param, 4, (cObj *)-1);
                break;
            case OBJ_ID_EM05:
            case OBJ_ID_EM06:
            case OBJ_ID_EM07:
            case OBJ_ID_EM24:
            case OBJ_ID_EM41:
                SetEffect(eEffDataType_58, eEffId_0D, this, &param, 4, (cObj *)-1);
                break;
            case OBJ_ID_EM0F:
            case OBJ_ID_EM10:
            case OBJ_ID_EM26:
                SetEffect(eEffDataType_58, eEffId_0E, this, &param, 4, (cObj *)-1);
                break;
            case OBJ_ID_EM0A:
            case OBJ_ID_EM0C:
            case OBJ_ID_EM0D:
            case OBJ_ID_EM45:
            case OBJ_ID_EM47:
            case OBJ_ID_EM4F:
                SetEffect(eEffDataType_58, eEffId_0C, this, &param, 4, (cObj *)-1);
                break;
            case OBJ_ID_EM1A:
            case OBJ_ID_EM1B:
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
            case OBJ_ID_EM5A:
                SetEffect(eEffDataType_58, eEffId_6D, this, &param, 4, (cObj *)-1);
                break;
            case OBJ_ID_EM08:
            case OBJ_ID_EM09:
            case OBJ_ID_EM0B:
            case OBJ_ID_EM0E:
            case OBJ_ID_EM11:
            case OBJ_ID_EM13:
            case OBJ_ID_EM14:
            case OBJ_ID_EM15:
            case OBJ_ID_EM17:
            case OBJ_ID_EM1C:
            case OBJ_ID_EM1F:
            case OBJ_ID_EM20:
            case OBJ_ID_EM21:
            case OBJ_ID_EM22:
            case OBJ_ID_EM23:
            case OBJ_ID_EM3B:
            case OBJ_ID_EM50:
            case OBJ_ID_EM51:
            case OBJ_ID_EM52:
            case OBJ_ID_EM56:
            case OBJ_ID_EM60:
            case OBJ_ID_EM64:
            case OBJ_ID_EM65:
            case OBJ_ID_EM6A:
            case OBJ_ID_EM70:
            case OBJ_ID_EM71:
            case OBJ_ID_EM72:
            case OBJ_ID_EM73:
            case OBJ_ID_EM74:
            case OBJ_ID_EM75:
            case OBJ_ID_EM76:
            case OBJ_ID_EM78:
            case OBJ_ID_EM79:
            case OBJ_ID_EM7E:
                break;
            }
        }
    } else {
        if (m_Flag & FLAG_DARK_EFFECT) {
            m_Flag &= ~FLAG_DARK_EFFECT;
            KillEffect(this, EFFECT_NO_DARK, (eEspEraseMode)2);
        }
    }
}

/* the colour of the angry enemy, against 1.0f */
static f32 AngerColorR = 0.9f;
static f32 AngerColorG = 0.5f;
static f32 AngerColorB = 0.5f;

/* rate 0: min, 1: 1.0f */
inline f32 mixColor(const f32 &min, const f32 &rate) {
    return min + rate * (1.0f - min);
}

inline void cEm00::setAngerColor(MESH *pMesh) {
    pMesh->m_Color.r = mixColor(AngerColorR, m_AngerColorRate);
    pMesh->m_Color.g = mixColor(AngerColorG, m_AngerColorRate);
    pMesh->m_Color.b = mixColor(AngerColorB, m_AngerColorRate);
}

void cEm00::moveAngerEffect() {
    tagEFF_PARAM param;

    param.field_0x40 = m_Scale.y;
    if (m_AngerTime > 0) {
        if (!(m_Flag & FLAG_ANGER_EFFECT)) {
            m_Flag |= FLAG_ANGER_EFFECT;
            SetEffect(eEffDataType_58, eEffId_7, this, &param, EFFECT_NO_ANGER, (cObj *)-1);
            SetEffect(eEffDataType_58, eEffId_0F, this, &param, -1, (cObj *)-1);
        }
        m_AngerColorRate -= 0.1f;
        if (m_AngerColorRate <= 0.0f) {
            m_AngerColorRate = 0.0f;
        }
    } else {
        if (m_Flag & FLAG_ANGER_EFFECT) {
            m_Flag &= ~FLAG_ANGER_EFFECT;
            KillEffect(this, EFFECT_NO_ANGER, (eEspEraseMode)2);
        }
        m_AngerColorRate += 0.1f;
        if (m_AngerColorRate > 1.0f) {
            m_AngerColorRate = 1.0f;
        }
    }
    switch (field_0x564) {
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
    case OBJ_ID_EM23:
        return;
    }
    MESH *pMesh;
    u32 i;
    for (i = 0; i < 3; i++) {
        pMesh = field_0x178c[i];
        if (pMesh) {
            setAngerColor(pMesh);
            if (m_Flag & 0x40000) {
                pMesh->m_Color.r = 0.6f;
                pMesh->m_Color.g = 0.6f;
                pMesh->m_Color.b = 1.0f;
            }
        }
    }
    if (field_0x564 == OBJ_ID_EM50 || field_0x564 == OBJ_ID_EM51) {
        for (i = 0; i < 3; i++) {
            pMesh = field_0x1774[i];
            if (pMesh) {
                setAngerColor(pMesh);
            }
        }
        for (i = 0; i < 3; i++) {
            pMesh = field_0x1780[i];
            if (pMesh) {
                setAngerColor(pMesh);
            }
        }
    }
    switch (field_0x564) {
    case OBJ_ID_EM0B:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
        pMesh = field_0x1798;
        if (pMesh) {
            setAngerColor(pMesh);
        }
        break;
    }
    if (field_0x564 == OBJ_ID_EM52) {
        pMesh = getMeshPtr("BY_00");
        if (pMesh) {
            setAngerColor(pMesh);
        }
        pMesh = getMeshPtr("RH_00a");
        if (pMesh) {
            setAngerColor(pMesh);
        }
        pMesh = getMeshPtr("RH_01a");
        if (pMesh) {
            setAngerColor(pMesh);
        }
        pMesh = getMeshPtr("LH_00a");
        if (pMesh) {
            setAngerColor(pMesh);
        }
        pMesh = getMeshPtr("LH_01a");
        if (pMesh) {
            setAngerColor(pMesh);
        }
    }
}

INCLUDE_ASM(func_00268DC8__5cEm00);

void cEm00::dispNose() {
    if (m_pNoseMesh) {
        MESH *pMesh = getMeshPtr("z_hana_m");

        if (m_Flag & FLAG_NOSE_DISP) {
            m_pNoseMesh->m_Flag &= ~MESH::NO_DISP;
            if (pMesh) {
                pMesh->m_Flag &= ~MESH::NO_DISP;
            }
        } else {
            m_pNoseMesh->m_Flag |= MESH::NO_DISP;
            if (pMesh) {
                pMesh->m_Flag |= MESH::NO_DISP;
            }
        }
    }
}

void cEm00::moveNeck() {
    cVec pos;

    switch (field_0x564) {
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
        return;
    }
    pos = *m_pPos;
    f32 speed = PI / 16.0f;
    cParts *pParts;
    if (field_0x564 == OBJ_ID_EM6A) {
        pParts = getBodyParts(16);
        if (pParts) {
            pos = *pParts->m_pPos;
        }
        speed = PI / 256.0f;
    }
    f32 ang;
    if (m_Flag & FLAG_LOOK_PLAYER) {
        ang = Turn_dest((const f32 *)&pos, m_Rot.y, (const f32 *)Getplayer()->m_pPos, PI / 3.0f);
    } else {
        ang = 0.0f;
    }
    m_LookAng += Turn_dest_dir(m_LookAng, ang, speed * m_MotionSpeed);
    m_LookAng = Adjust_theta(m_LookAng);
    if (m_Flag2 & FLAG2_NECK_OFF) {
        m_LookAng = 0.0f;
    }
    switch (field_0x564) {
    default:
        pParts = getBodyParts(3);
        if (pParts) {
            bitOn(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
            pParts->m_TurnY = m_LookAng * 0.5f;
        }
        pParts = getBodyParts(4);
        if (pParts) {
            bitOn(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
            pParts->m_TurnY = m_LookAng * 0.5f;
        }
        pParts = getBodyParts(26);
        if (pParts) {
            bitOn(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
            pParts->m_TurnY = 0.0f;
        }
        if (field_0x564 == OBJ_ID_EM56 || field_0x564 == OBJ_ID_EM7E) {
            pParts = getBodyParts(29);
            if (pParts) {
                bitOn(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
                pParts->m_TurnY = 0.0f;
            }
            pParts = getBodyParts(30);
            if (pParts) {
                bitOn(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
                pParts->m_TurnY = 0.0f;
            }
            pParts = getBodyParts(31);
            if (pParts) {
                bitOn(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
                pParts->m_TurnY = 0.0f;
            }
            pParts = getBodyParts(32);
            if (pParts) {
                bitOn(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
                pParts->m_TurnY = 0.0f;
            }
            pParts = getBodyParts(33);
            if (pParts) {
                bitOn(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
                pParts->m_TurnY = 0.0f;
            }
            pParts = getBodyParts(34);
            if (pParts) {
                bitOn(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
                pParts->m_TurnY = 0.0f;
            }
        }
        break;
    case OBJ_ID_EM23:
        pParts = getBodyParts(5);
        if (pParts) {
            bitOn(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
            pParts->m_TurnY = m_LookAng * 0.5f;
        }
        pParts = getBodyParts(6);
        if (pParts) {
            bitOn(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
            pParts->m_TurnY = m_LookAng * 0.5f;
        }
        break;
    case OBJ_ID_EM6A:
        pParts = getBodyParts(16);
        if (pParts) {
            bitOn(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
            pParts->m_TurnY = m_LookAng;
        }
        break;
    }
}

void cEm00::moveEm64Look() {
    if (isKind(OBJ_ID_EM64)) {
        cPlBase *pPl = Getplayer();
        cVec pos;
        cVec dir;
        cVec ang;

        pos = *pPl->m_pPos;
        pos.y += 1.7f;
        cParts *pParts = getParts(37);
        if (pParts) {
            f32 back = Adjust_theta(m_Rot.y + PI);

            dir = pos - *pParts->m_pPos;
            ang.x = -capVu0Atan2(dir.y, fpuSqrt(dir.x * dir.x + dir.z * dir.z));
            ang.y = capVu0Atan2(dir.x, dir.z);
            ang.x = Turn_dest_dir(ang.x, 0.0f, PI / 4.0f);
            ang.y = Turn_dest_dir(back, ang.y, PI / 4.0f);
            pParts->m_Rot.x += Turn_dest_dir(pParts->m_Rot.x, ang.x, m_MotionSpeed * (PI / 60.0f));
            pParts->m_TurnY += Turn_dest_dir(pParts->m_TurnY, ang.y, m_MotionSpeed * (PI / 60.0f));
            bitOn(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
        }
    }
}

void cEm00::moveEm22Swell() {
    u8 partsNo[] = { 29, 30, 31, 32, 33, 34, 35 };

    if (isKind(OBJ_ID_EM22)) {
        if (m_SwellTime) {
            m_SwellTime--;
        }
        for (u32 i = 0; i < 7; i++) {
            cParts *pParts = getParts(partsNo[i]);
            if (pParts) {
                if (m_SwellTime) {
                    pParts->m_Scale.x += m_MotionSpeed;
                    if (pParts->m_Scale.x > m_SwellMax) {
                        pParts->m_Scale.x = m_SwellMax;
                    }
                } else {
                    pParts->m_Scale.x -= m_MotionSpeed * 0.5f;
                    if (pParts->m_Scale.x < 1.0f) {
                        pParts->m_Scale.x = 1.0f;
                    }
                }
                pParts->m_Scale.y = pParts->m_Scale.z = pParts->m_Scale.x;
            }
        }
    }
}

void cEm00::startShake() {
    switch (field_0x564) {
    default:
        if (m_ShakeCount & 1) {
            m_ShakeAng = PI / 12.0f;
        } else {
            m_ShakeAng = -PI / 12.0f;
        }
        break;
    case OBJ_ID_EM23:
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
        if (m_ShakeCount & 1) {
            m_ShakeAng = 7.0f * (PI / 180.0f);
        } else {
            m_ShakeAng = -7.0f * (PI / 180.0f);
        }
        break;
    }
    m_ShakeCount++;
}

void cEm00::moveShake() {
    cParts *pParts = getBodyParts(1);
    if (pParts) {
        if (m_ShakeAng != 0.0f) {
            bitOn(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
            pParts->m_TurnY = m_ShakeAng;
        } else {
            pParts->m_TurnY = 0.0f;
            bitOff(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
        }
    }
    pParts = getBodyParts(2);
    if (pParts) {
        if (m_ShakeAng != 0.0f) {
            bitOn(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
            pParts->m_TurnY = m_ShakeAng;
        } else {
            pParts->m_TurnY = 0.0f;
            bitOff(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
        }
    }
    switch (field_0x564) {
    default:
        m_ShakeAng *= 0.6f;
        break;
    case OBJ_ID_EM23:
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
        m_ShakeAng *= -0.6f;
        break;
    }
    f32 ang = m_ShakeAng;
    if (ang < 0.0f) {
        ang = -ang;
    }
    if (ang <= PI / 180.0f) {
        m_ShakeAng = 0.0f;
    }
}

void cEm00::moveEm51Texture() {
    if (isKind(OBJ_ID_EM51)) {
        if (!(m_Flag2 & 0x10)) {
            if (m_Hp <= m_HpMax / 2) {
                setEyeOff();
            } else {
                setTextureExchange((const u32 *)field_0x284, (const void *)(m_pData[24] + (u32)m_pData), 0);
                if (field_0x17b0 && ((field_0x17b0 & 1) || field_0x17b0 >= 8)) {
                    m_TransFlag |= TRANS_TEX_EXCHANGE;
                } else {
                    m_TransFlag &= ~TRANS_TEX_EXCHANGE;
                }
            }
        }
    }
}

INCLUDE_ASM(createBomb__5cEm00i);

void cEm00::throwBomb(int hand) {
    cVec speed;
    cOm60 *pBomb = field_0x6e4[hand];
    if (pBomb) {
        field_0x6e4[hand] = 0;
        f32 z = (fpuSqrt(m_TgtDistSq) - 3.0f) * 0.02f;
        if (z < 0.05f) {
            z = 0.05f;
        }
        speed.set(fRand1_1() * 0.02f, fRand1_1() * 0.01f + 0.3f, z);
        capVu0ApplyMatrixXYZ(speed, (const cMatrix &)m_Mtx, (const cVec &)speed);
        pBomb->setThrow(speed, 150.0f);
    }
}

void cEm00::dropBomb(int hand, int now) {
    cVec speed;
    cOm60 *pBomb = field_0x6e4[hand];
    if (pBomb) {
        field_0x6e4[hand] = 0;
        speed.set(fRand1_1() * 0.02f, fRand1_1() * 0.01f + 0.2f, fRand1_1() * 0.02f);
        capVu0ApplyMatrixXYZ(speed, (const cMatrix &)m_Mtx, (const cVec &)speed);
        if (now) {
            pBomb->setThrow(speed, 0.0f);
        } else {
            pBomb->setThrow(speed, 150.0f);
        }
    }
}

cOmWeapon *cEm00::createWeapon(eObjId id) {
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

void cEm00::setWeapon(cOmWeapon *pWeapon, eObjId id) {
    if (pWeapon == 0) {
        return;
    }
    cVec pos;
    cVec rot;
    int parts = 16;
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
        if (!isKind(OBJ_ID_EM23)) {
            parts = 16;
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
        parts = 16;
        pos.set(0.57f, -0.04f, 0.47f);
        rot.x = 0.0f;
        rot.y = PI / 4.0f;
        rot.z = 0.0f;
        break;
    }
    if (field_0x564 == OBJ_ID_EM79) {
        parts = 10;
        pos.x = -pos.x;
        rot.y = -rot.y;
    }
    if (field_0x17c3) {
        switch (field_0x564) {
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            break;
        case OBJ_ID_EM23:
            parts = 18;
            pos.x = -pos.x;
            rot.y = -rot.y;
            break;
        case OBJ_ID_EM79:
            parts = 16;
            pos.x = -pos.x;
            rot.y = -rot.y;
            break;
        default:
            parts = 10;
            pos.x = -pos.x;
            rot.y = -rot.y;
            break;
        }
    }
    pWeapon->setParent(this, parts, pos, rot);
    switch (id) {
    default:
        field_0x6ec = pWeapon;
        break;
    case OBJ_ID_OM66:
        pWeapon->setActA0();
        field_0x6f0 = pWeapon;
        break;
    case OBJ_ID_OM69:
        pWeapon->setLoop();
        field_0x734 = pWeapon;
        break;
    case OBJ_ID_OM6D:
        field_0x6f4 = pWeapon;
        break;
    case OBJ_ID_OM75:
    case OBJ_ID_OM77:
    case OBJ_ID_OM78:
        field_0x704 = pWeapon;
        break;
    }
}

void cEm00::holdWeapon(cOmWeapon *pWeapon, int other) {
    if (pWeapon == 0) {
        return;
    }
    cVec pos;
    cVec rot;
    int parts;
    switch (field_0x564) {
    default:
        parts = 10;
        pos.set(-0.28f, -0.035f, 0.185f);
        rot.x = 0.0f;
        rot.y = -PI / 4.0f;
        rot.z = 0.0f;
        if (other) {
            parts = 16;
            pos.x = 0.28f;
            rot.y = PI / 4.0f;
        }
        break;
    case OBJ_ID_EM25:
    case OBJ_ID_EM4D:
        parts = 10;
        pos.set(-0.08f, -0.03f, 0.0f);
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        if (other) {
            parts = 16;
            pos.x = 0.08f;
            rot.z = PI;
        }
        break;
    }
    pWeapon->setParent(this, parts, pos, rot);
}

void cEm00::attachWeapon(cOmWeapon *pWeapon, int place) {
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
        parts = 16;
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
        parts = 10;
        pos.set(-0.2f, -0.1f, 0.08f);
        rot.x = 0.0f;
        rot.y = 155.0f * (PI / 180.0f);
        rot.z = 40.0f * (PI / 180.0f);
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
        parts = 16;
        pos.set(0.435f, -0.037f, 0.297f);
        rot.x = 0.0f;
        rot.y = -PI / 4.0f;
        rot.z = -PI;
        break;
    case 10:
        parts = 16;
        pos.set(0.1f, -0.027f, 0.01f);
        rot.x = 0.0f;
        rot.y = PI / 2.0f;
        rot.z = 0.0f;
        break;
    }
    pWeapon->setParent(this, parts, pos, rot);
}

void cEm00::dropWeapon() {
    if (field_0x6ec) {
        if (field_0x564 == OBJ_ID_EM79) {
            field_0x6ec->SetBreak();
            field_0x6ec = 0;
        } else {
            field_0x6ec->setFall();
            field_0x6ec = 0;
        }
    }
}

/* ---- things that it throws and shoots ---- */

void cEm00::throwWeapon(cOmWeapon *pWeapon, eObjId id, int parts) {
    if (pWeapon == 0) {
        return;
    }
    cParts *pParts = getParts(parts);
    if (pParts == 0) {
        return;
    }
    cVec pos;
    cVec speed;
    pos = *Getplayer()->m_pPos;
    pos.x += fRand1_1() * 0.2f;
    pos.y += fRand1_1() * 0.2f + 1.5f;
    pos.z += fRand1_1() * 0.2f;
    speed = pos - *pParts->m_pPos;
    speed = speed.normalize();
    if (CoreSave.getGameLevel() == 5) {
        speed *= 0.9f;
    } else {
        speed *= 0.6f;
    }
    Snd.SeCall(SE_BLK_EM, 0x1E, *this, 0, 0, 0, 0);
    *pWeapon->m_pPos = *pParts->m_pPos;
    pWeapon->m_PosOld = *pParts->m_pPos;
    pWeapon->setThrow(speed, this);
}

void cEm00::throwBoomerang() {
    cOmWeapon *pWeapon = field_0x700;
    if (pWeapon == 0) {
        return;
    }
    cMatrix mtx;
    cVec speed;
    f32 ang = Turn_dest(*m_pPos, m_Rot.y, *Getplayer()->m_pPos, PI / 3.0f);
    MtxInitRotY(mtx, Adjust_theta(ang + m_Rot.y));
    speed.x = 0.0f;
    speed.y = 0.0f;
    speed.z = 0.3f;
    speed *= mtx;
    *pWeapon->m_pPos = *m_pPos;
    pWeapon->m_pPos->y += 1.5f;
    pWeapon->m_PosOld = *m_pPos;
    pWeapon->setBoomerang(speed, this);
}

void cEm00::createBalls() {
    if (!isKind(OBJ_ID_EM11)) {
        return;
    }
    Snd.SeCall(SE_BLK_0, 0x107, *this, 0, 0, 0, 0);
    for (u32 i = 0; i < 8; i++) {
        eObjId id;
        switch (irand() % 3) {
        case 0:
        default:
            id = OBJ_ID_OMB8;
            break;
        case 1:
            id = OBJ_ID_OMB9;
            break;
        case 2:
            id = OBJ_ID_OMBA;
            break;
        }
        cOmWeapon *pObj = (cOmWeapon *)CreateObj(id, OBJ_ID_NONE);
        if (pObj == 0) {
            return;
        }
        pObj->Initialize();
        *pObj->m_pPos = *m_pPos;
        switch (i & 7) {
        case 0:
        default:
            pObj->m_pPos->x += fRand1_1() * 0.5f + 0.0f;
            pObj->m_pPos->z += fRand1_1() * 0.5f + 5.0f;
            break;
        case 1:
            pObj->m_pPos->x += fRand1_1() * 0.5f + 5.0f;
            pObj->m_pPos->z += fRand1_1() * 0.5f + 0.0f;
            break;
        case 2:
            pObj->m_pPos->x += fRand1_1() * 0.5f + -5.0f;
            pObj->m_pPos->z += fRand1_1() * 0.5f + 0.0f;
            break;
        case 3:
            pObj->m_pPos->x += fRand1_1() * 0.5f + 0.0f;
            pObj->m_pPos->z += fRand1_1() * 0.5f + -5.0f;
            break;
        case 4:
            pObj->m_pPos->x += fRand1_1() * 0.5f + 3.5f;
            pObj->m_pPos->z += fRand1_1() * 0.5f + 3.5f;
            break;
        case 5:
            pObj->m_pPos->x += fRand1_1() * 0.5f + -3.5f;
            pObj->m_pPos->z += fRand1_1() * 0.5f + 3.5f;
            break;
        case 6:
            pObj->m_pPos->x += fRand1_1() * 0.5f + 3.5f;
            pObj->m_pPos->z += fRand1_1() * 0.5f + -3.5f;
            break;
        case 7:
            pObj->m_pPos->x += fRand1_1() * 0.5f + -3.5f;
            pObj->m_pPos->z += fRand1_1() * 0.5f + -3.5f;
            break;
        }
        pObj->m_pPos->y -= 6.0f;
        pObj->m_PosOld = *pObj->m_pPos;
        pObj->m_Rot.set(0.0f, 0.0f, 0.0f);
        pObj->setOrbit(this);
        field_0x710[i] = pObj;
    }
}

void cEm00::createFollowBall() {
    if (!isKind(OBJ_ID_EM11)) {
        return;
    }
    cOmWeapon *pObj = (cOmWeapon *)CreateObj(OBJ_ID_OMB8, OBJ_ID_NONE);
    if (pObj) {
        pObj->Initialize();
        *pObj->m_pPos = *m_pPos;
        pObj->m_pPos->y -= 0.6f;
        pObj->m_PosOld = *pObj->m_pPos;
        pObj->m_Rot.set(0.0f, 0.0f, 0.0f);
        pObj->setFollow(this);
        field_0x730 = pObj;
    }
}

void cEm00::shootBalls(u32 num, int a) {
    if (!isKind(OBJ_ID_EM11)) {
        return;
    }
    u32 count = 0;
    for (u32 i = 0; i < 8 && count < num; i++) {
        if (field_0x710[i]) {
            field_0x710[i]->setShot(a);
            field_0x710[i] = 0;
            count++;
        }
    }
}

void cEm00::breakBalls() {
    if (!isKind(OBJ_ID_EM11)) {
        return;
    }
    for (u32 i = 0; i < 8; i++) {
        if (field_0x710[i]) {
            field_0x710[i]->SetBreak();
            field_0x710[i] = 0;
        }
    }
}

void cEm00::shootHoming(cOmWeapon *pWeapon) {
    if (pWeapon == 0) {
        return;
    }
    cParts *pParts = getParts(8);
    if (pParts == 0) {
        return;
    }
    cMatrix mtx;
    cVec pos;
    cVec speed;
    switch (field_0x1869) {
    case 0:
    default:
        pos.x = -0.4407f;
        pos.y = 0.1209f;
        pos.z = 0.1202f;
        break;
    case 1:
        pos.x = -0.4407f;
        pos.y = -0.1205f;
        pos.z = 0.1209f;
        break;
    case 2:
        pos.x = -0.4407f;
        pos.y = -0.121f;
        pos.z = -0.12f;
        break;
    case 3:
        pos.x = -0.4407f;
        pos.y = 0.1201f;
        pos.z = -0.121f;
        break;
    }
    field_0x1869--;
    if (field_0x1869 <= 0) {
        field_0x1869 = 0;
    }
    pos *= pParts->m_Mtx;
    *pWeapon->m_pPos = pos;
    pWeapon->m_PosOld = pos;
    MtxInitRotY(mtx, m_Rot.y);
    speed.x = 0.0f;
    speed.y = 0.0f;
    speed.z = 0.1f;
    speed *= mtx;
    pWeapon->setHoming(speed, this);
}

void cEm00::shootHoming2(cOmWeapon *pWeapon) {
    if (pWeapon == 0) {
        return;
    }
    cParts *pParts = getParts(10);
    if (pParts == 0) {
        return;
    }
    cMatrix mtx;
    cVec pos;
    cVec speed;
    pos = *pParts->m_pPos;
    *pWeapon->m_pPos = pos;
    pWeapon->m_PosOld = pos;
    MtxInitRotY(mtx, m_Rot.y);
    speed.x = 0.0f;
    speed.y = 0.0f;
    speed.z = 0.1f;
    speed *= mtx;
    pWeapon->setHoming2(speed, this);
}

INCLUDE_ASM(shoot__5cEm00ii);

INCLUDE_ASM(func_0026DB00__5cEm00ii);

/* ---- going to a place; stun and anger; what is around it ---- */

INCLUDE_ASM(setGotoAwayDanger__5cEm00);

int cEm00::setGotoOmbb() {
    if (Sys.m_RoomNo == 0x204) {
        for (u32 i = 0; i < 2; i++) {
            cOmbb *pOmbb = (cOmbb *)g_EmManage.GetOmbb(i);
            if (pOmbb && field_0x6ec && field_0x6ec->isId(OBJ_ID_OMB7) && !pOmbb->isFire() && !pOmbb->isWait()) {
                cVec pos;
                pos = pOmbb->getPartsPos();
                setGoto(pos, EM00_GOTO_OMBB, 0, 300.0f);
                setRno(0, 19, 0, 0);
                field_0x17b1 = i;
                pOmbb->setWait();
                return 1;
            }
        }
    }
    return 0;
}

int cEm00::setGotoKeepPos() {
    if (field_0x16c0 > 0.0f) {
        return 0;
    }
    if (m_Set.m_Flag & 0x40000000) {
        return 0;
    }
    switch (field_0x564) {
    case OBJ_ID_EM08:
    case OBJ_ID_EM09:
    case OBJ_ID_EM0B:
    case OBJ_ID_EM0E:
    case OBJ_ID_EM11:
    case OBJ_ID_EM13:
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
    case OBJ_ID_EM17:
    case OBJ_ID_EM1C:
    case OBJ_ID_EM1F:
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
    case OBJ_ID_EM23:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM52:
    case OBJ_ID_EM56:
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
    case OBJ_ID_EM7E:
        return 0;
    default:
        break;
    }
    if (m_TgtDistSq < 16.0f) {
        return 0;
    }
    if (m_AngerTime > 0) {
        return 0;
    }
    if (capVu0MagnitudeSqXZ(field_0x1660, *Getplayer()->m_pPos) < field_0x16c8 * field_0x16c8) {
        return 0;
    }
    m_Flag &= ~2;
    setGoto(field_0x1660, EM00_GOTO_6, 0, 450.0f);
    setRno(0, 19, 0, 0);
    return 1;
}

int cEm00::setGotoEma2() {
    if (Sys.m_RoomNo != 0x501) {
        return 0;
    }
    if (field_0x16c0 > 0.0f) {
        return 0;
    }
    if (field_0x16d8 && (m_Set.m_Flag & 0x10000)) {
        cEmBase *pEm = g_EmManage.SearchEma2(*m_pPos, 10.0f);
        if (pEm && !g_EmManage.CkWait540()) {
            g_EmManage.m_Wait540 = 10;
            setGoto(*pEm->m_pPos, (EM00_GOTO_TYPE)16, 0, 300.0f);
            setRno(0, 19, 0, 0);
            return 1;
        }
    }
    return 0;
}

INCLUDE_ASM(func_0026E7A0);

void cEm00::SetKeepPos(const cVec &pos) {
    field_0x1660 = pos;
}

int cEm00::setGotoFarPlace() {
    if (!isKind(OBJ_ID_EM11)) {
        return 0;
    }
    if (m_TgtDistSq > 16.0f) {
        return 0;
    }
    if (m_Flag2 & 0x20) {
        return 0;
    }
    cVec places[2] = { cVec(-0.5f, 0.0f, -11.0f), cVec(-1.8f, 0.0f, -32.0f) };
    cVec pos;
    pos = places[0];
    f32 max = 0.0f;
    for (u32 i = 0; i < 2; i++) {
        f32 length = capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, places[i]);
        if (!(length < max)) {
            max = length;
            pos = places[i];
        }
    }
    pos.x += fRand1_1() * 6.0f;
    pos.z += fRand1_1() * 6.0f;
    setGoto(pos, EM00_GOTO_PL_SIDE, 1, 120.0f);
    return 1;
}

void cEm00::setGoto(const cVec &pos, EM00_GOTO_TYPE type, u32 a, f32 b) {
    field_0x16b0 = pos;
    field_0x16c0 = b;
    field_0x16c4 = type;
    if (a) {
        setRno(0, 19, 0, 0);
    }
    if (type == EM00_GOTO_15) {
        setAlphaMode(0);
        m_HpMax = 1;
        m_Hp = 1;
    }
    if (field_0x738) {
        field_0x738->setVanish();
        field_0x738 = 0;
    }
}

int cEm00::ckGoto() {
    return field_0x16c0 <= 0.0f;
}

int cEm00::moveFadeIn() {
    if (field_0x1704 <= 0.0f) {
        return 0;
    }
    g_CollSolidManage.SetActive(this, 0);
    field_0x1704 -= 0.02f;
    m_Color.w = 1.0f - field_0x1704;
    if (m_Color.w >= 1.0f) {
        m_Color.w = 1.0f;
        m_ModelFlag &= ~MODEL_FADE;
    } else {
        m_ModelFlag |= MODEL_FADE;
    }
    return 1;
}

void cEm00::startFadeIn() {
    field_0x1704 = 1.0f;
    m_Color.w = 0.0f;
    m_ModelFlag |= MODEL_FADE;
}

void cEm00::moveSlopeAng() {
    f32 ang;

    if (field_0x3ac & 8) {
        cVec front;
        cVec back;
        front.x = 0.0f;
        front.y = 0.0f;
        front.z = 0.25f;
        front *= m_Mtx;
        front.y = func_002DB6D0(front);
        back.x = 0.0f;
        back.y = 0.0f;
        back.z = -0.25f;
        back *= m_Mtx;
        back.y = func_002DB6D0(back);
        ang = -capVu0Atan2(front.y - back.y, capVu0MagnitudeXZ(front, back));
    } else {
        ang = 0.0f;
    }
    field_0x1708 = field_0x1708 * 0.9f * (ang * 0.1f);
    if (absF(field_0x1708) < 0.01f) {
        field_0x1708 = 0.0f;
    } else {
        m_Rot.x = field_0x1708;
    }
}

void cEm00::func_0026EC60() {
    if (field_0x17a0 && field_0x17a0->m_Id == m_Id && field_0x17a0->m_Rno0 == 0 && !(field_0x17a0->m_MutekiTime > 0.0f)) {
        ::setRno(field_0x17a0, 0, 101, 0, 0);
    }
}

bool cEm00::CkActive() {
    if (m_Flag & 2) {
        return true;
    }
    return false;
}

void cEm00::startAnger(int force) {
    int max;

    switch (field_0x564) {
    default:
        max = 200;
        break;
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM52:
    case OBJ_ID_EM56:
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
    case OBJ_ID_EM7E:
        max = 150;
        break;
    }
    if (field_0x564 == OBJ_ID_EM56 && Sys.m_RoomNo == 0x406) {
        return;
    }
    if (field_0x16e8 > max || force) {
        switch (field_0x564) {
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
        case OBJ_ID_EM23:
            break;
        default:
            Snd.SeCall(SE_BLK_0, 247, *this, 0, 0, 0, 0);
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 20, *this, 0, 0, 0, 0);
            break;
        }
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            m_AngerTime = 150;
            break;
        case 2:
            m_AngerTime = 150;
            break;
        case 3:
            m_AngerTime = 300;
            break;
        case 4:
            m_AngerTime = 300;
            break;
        case 5:
            m_AngerTime = 300;
            break;
        }
        field_0x16e8 = 0;
        setAttackWait(0, 0);
    }
}

void cEm00::setAttackWait(int wait, int waitAll) {
    switch (CoreSave.getGameLevel()) {
    case 1:
    case 2:
    default:
        wait /= 2;
        break;
    case 3:
    case 4:
        wait /= 4;
        break;
    case 5:
        wait = 0;
        break;
    }
    if (wait < 0) {
        wait = 0;
    }
    m_AttackWait = wait;
    switch (CoreSave.getGameLevel()) {
    case 1:
    case 2:
    default:
        waitAll /= 2;
        break;
    case 3:
    case 4:
        waitAll /= 4;
        break;
    case 5:
        waitAll = 0;
        break;
    }
    if (waitAll > 0) {
        g_EmManage.SetEmWait(waitAll);
    }
}

int cEm00::func_0026EF60() {
    cVec pos;
    cVec dir;

    pos = CamWork()->m_Pos;
    dir = CamWork()->m_Target - pos;
    f32 ang = capVu0Atan2(dir.x, dir.z);
    if (m_Rno0 == 2) {
        return 1;
    }
    if (m_Rno0 == 1) {
        return 1;
    }
    if (capVu0MagnitudeSqXZ(*m_pPos, pos) < 100.0f) {
        return 1;
    }
    ang = Turn_dest(pos, ang, *m_pPos, PI);
    ang = absF(ang);
    if (ang < PI / 2.0f) {
        return 1;
    }
    if (capVu0MagnitudeSqXZ(*m_pPos, m_PosOld) > 0.0009f) {
        return 1;
    }
    return 0;
}

int cEm00::ckDown() {
    if ((field_0x3ac & 8) == 0) {
        return 0;
    }
    if (m_Rno0 == 2 && m_Rno1 == 2) {
        return 0;
    }
    return 1;
}

int cEm00::ckStun() {
    if (m_Stun >= 200) {
        m_Stun = 0;
        m_DizzyTime = 150.0f;
        Snd.SeCall(SE_BLK_0, 140, *this, 0, 0, 0, 0);
        field_0x621 = 0;
        switch (field_0x564) {
        case OBJ_ID_EM27:
        case OBJ_ID_EM28:
        case OBJ_ID_EM29:
        case OBJ_ID_EM2A:
        case OBJ_ID_EM2B:
        case OBJ_ID_EM3A:
        case OBJ_ID_EM43:
        case OBJ_ID_EM4A:
        case OBJ_ID_EM4B:
            if (irand() & 1) {
                field_0x621 = 1;
            }
            break;
        }
        return 1;
    }
    return 0;
}

int cEm00::isDizzy() {
    return m_DizzyTime > 0.0f;
}

int cEm00::setAnger() {
    if (field_0x16c0 > 0.0f) {
        return 0;
    }
    if (!ckSeePlayer()) {
        return 0;
    }
    if (m_Flag & 0x40000) {
        return 0;
    }
    if (m_Hp <= 0) {
        return 0;
    }
    if (field_0x564 == OBJ_ID_EM56 && Sys.m_RoomNo == 0x406) {
        return 0;
    }
    if (field_0x564 == OBJ_ID_EM18 && Sys.m_RoomNo == 1) {
        return 0;
    }
    startAnger(1);
    return 1;
}

int cEm00::isDamage() {
    if (m_Rno0 == 1) {
        return 1;
    }
    if (m_Rno0 == 2 && m_Rno1 != 2) {
        return 1;
    }
    return 0;
}

int cEm00::vfunc_26() {
    if (m_Flag & 0x100000) {
        return 1;
    }
    return 0;
}

int cEm00::func_0026F308() {
    if (m_Flag2 & 4) {
        return 1;
    }
    return 0;
}

int cEm00::isDeadHit() {
    if (field_0x3ac & 4) {
        return 1;
    }
    return 0;
}

INCLUDE_ASM(ckSeePlayer__5cEm00);

/* The parts that hang between two others swing: by the angle between those, and by the way they made */
void cEm00::moveSwing() {
    f32 length[2];
    f32 swing;
    f32 pull;

    switch (field_0x564) {
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
        {
            swing = pull = 0.0f;
            cParts *pFrom = getParts(8);
            cParts *pTo = getParts(10);
            if (pFrom && pTo) {
                cVec dir;

                dir = pTo->getWorldTranslation() - pFrom->getWorldTranslation();
                swing = capVu0Sin(-capVu0Atan2(dir.y, fpuSqrt(dir.x * dir.x + dir.z * dir.z))) * 0.03f;
                length[0] = capVu0MagnitudeXZ(pTo->getWorldTranslation(), field_0x18a0[0][0]);
                length[1] = capVu0MagnitudeXZ(pFrom->getWorldTranslation(), field_0x18a0[0][1]);
                cVec move;
                dir = field_0x18a0[0][0] - field_0x18a0[0][1];
                move = pTo->getWorldTranslation() - field_0x18a0[0][0];
                f32 rate = dir.dot(move);
                rate -= 0.5f;
                rate *= 2.0f;
                if (rate > 1.0f) {
                    rate = 1.0f;
                }
                if (rate < -1.0f) {
                    rate = -1.0f;
                }
                pull = -rate * (length[0] * 0.1f);
                field_0x18a0[0][0] = pTo->getWorldTranslation();
                field_0x18a0[0][1] = pFrom->getWorldTranslation();
            }
            swingPart(0, swing, pull);
            swingPart(1, swing, pull);
            swingPart(2, swing, pull);
        }
        {
            swing = pull = 0.0f;
            cParts *pFrom = getParts(14);
            cParts *pTo = getParts(16);
            if (pFrom && pTo) {
                cVec dir;

                dir = pTo->getWorldTranslation() - pFrom->getWorldTranslation();
                swing = capVu0Sin(-capVu0Atan2(dir.y, fpuSqrt(dir.x * dir.x + dir.z * dir.z))) * 0.03f;
                length[0] = capVu0MagnitudeXZ(pTo->getWorldTranslation(), field_0x18a0[1][0]);
                length[1] = capVu0MagnitudeXZ(pFrom->getWorldTranslation(), field_0x18a0[1][1]);
                cVec move;
                dir = field_0x18a0[1][0] - field_0x18a0[1][1];
                move = pTo->getWorldTranslation() - field_0x18a0[1][0];
                f32 rate = dir.dot(move);
                rate -= 0.5f;
                rate *= 2.0f;
                if (rate > 1.0f) {
                    rate = 1.0f;
                }
                if (rate < -1.0f) {
                    rate = -1.0f;
                }
                pull = -rate * (length[0] * 0.1f);
                field_0x18a0[1][0] = pTo->getWorldTranslation();
                field_0x18a0[1][1] = pFrom->getWorldTranslation();
            }
            swingPart(3, swing, pull);
            swingPart(4, swing, pull);
            swingPart(5, swing, pull);
        }
        {
            swing = pull = 0.0f;
            cParts *pFrom = getParts(7);
            cParts *pTo = getParts(8);
            if (pFrom && pTo) {
                cVec dir;

                dir = pTo->getWorldTranslation() - pFrom->getWorldTranslation();
                swing = capVu0Sin(-capVu0Atan2(dir.y, fpuSqrt(dir.x * dir.x + dir.z * dir.z))) * 0.03f;
                length[0] = capVu0MagnitudeXZ(pTo->getWorldTranslation(), field_0x18a0[2][0]);
                length[1] = capVu0MagnitudeXZ(pFrom->getWorldTranslation(), field_0x18a0[2][1]);
                cVec move;
                dir = field_0x18a0[2][0] - field_0x18a0[2][1];
                move = pTo->getWorldTranslation() - field_0x18a0[2][0];
                f32 rate = dir.dot(move);
                rate -= 0.5f;
                rate *= 2.0f;
                if (rate > 1.0f) {
                    rate = 1.0f;
                }
                if (rate < -1.0f) {
                    rate = -1.0f;
                }
                pull = -rate * (length[0] * 0.1f);
                field_0x18a0[2][0] = pTo->getWorldTranslation();
                field_0x18a0[2][1] = pFrom->getWorldTranslation();
            }
            swingPart(6, swing, pull);
        }
        {
            swing = pull = 0.0f;
            cParts *pFrom = getParts(13);
            cParts *pTo = getParts(14);
            if (pFrom && pTo) {
                cVec dir;

                dir = pTo->getWorldTranslation() - pFrom->getWorldTranslation();
                swing = capVu0Sin(-capVu0Atan2(dir.y, fpuSqrt(dir.x * dir.x + dir.z * dir.z))) * 0.03f;
                length[0] = capVu0MagnitudeXZ(pTo->getWorldTranslation(), field_0x18a0[3][0]);
                length[1] = capVu0MagnitudeXZ(pFrom->getWorldTranslation(), field_0x18a0[3][1]);
                cVec move;
                dir = field_0x18a0[3][0] - field_0x18a0[3][1];
                move = pTo->getWorldTranslation() - field_0x18a0[3][0];
                f32 rate = dir.dot(move);
                rate -= 0.5f;
                rate *= 2.0f;
                if (rate > 1.0f) {
                    rate = 1.0f;
                }
                if (rate < -1.0f) {
                    rate = -1.0f;
                }
                pull = -rate * (length[0] * 0.1f);
                field_0x18a0[3][0] = pTo->getWorldTranslation();
                field_0x18a0[3][1] = pFrom->getWorldTranslation();
            }
            swingPart(7, swing, pull);
        }
        field_0x1940 = 0.0f;
        break;
    }
}

static int SwingPartsNo[8] = { 30, 31, 32, 33, 34, 35, 40, 41 };
static f32 SwingRatePlus[8] = { -0.5f, -0.75f, -1.0f, 0.5f, 0.75f, 1.0f, -0.5f, 0.5f };
static f32 SwingRateMinus[8] = { -1.0f, -0.75f, -0.5f, 1.0f, 0.75f, 0.5f, -1.0f, 1.0f };
static f32 SwingMin[8] = { -0.2f, -0.25f, -0.3f, 0.1f, 0.15f, 0.2f, -0.2f, 0.05f };
static f32 SwingMax[8] = { -0.1f, -0.15f, -0.2f, 0.2f, 0.25f, 0.3f, -0.05f, 0.2f };

void cEm00::swingPart(int no, f32 swing, f32 pull) {
    cVec pos;

    if ((u32)no < 8) {
        cParts *pParts = getParts(SwingPartsNo[no]);
        if (pParts) {
            bitOn(pParts->m_PartsFlag, 9);
            bitOn(pParts->m_PartsFlag, cParts::PARTS_NO_BLEND);
            swing += field_0x1940;
            if (swing > 0.0f) {
                swing *= SwingRatePlus[no];
            } else {
                swing *= SwingRateMinus[no];
            }
            field_0x1920[no] += swing;
            if (pull > 0.0f) {
                swing = pull * SwingRatePlus[no];
            } else {
                swing = pull * SwingRateMinus[no];
            }
            field_0x1920[no] += swing;
            pos = cVec(pParts->m_LocalMtx.m[3][0], pParts->m_LocalMtx.m[3][1], pParts->m_LocalMtx.m[3][2]);
            pos.x += field_0x1920[no] * m_MotionSpeed;
            if (pos.x < SwingMin[no]) {
                pos.x = SwingMin[no];
                field_0x1920[no] = 0.0f;
            }
            if (pos.x > SwingMax[no]) {
                pos.x = SwingMax[no];
                field_0x1920[no] = 0.0f;
            }
            *pParts->m_pLocalPos = pos;
        }
    }
}

void cEm00::moveHang() {
    switch (field_0x564) {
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
    case OBJ_ID_EM52:
    case OBJ_ID_EM5A: {
        cParts *pParts = getParts(29);
        if (pParts) {
            cMatrix inv;
            cVec dir;

            dir = *m_pPos - m_PosOld;
            dir.y = 0.0f;
            field_0x1950 += dir;
            MtxInverse(inv, pParts->m_Mtx);
            dir = inv * field_0x1950;
            f32 ang = -capVu0Atan2(dir.y, fpuSqrt(dir.x * dir.x + dir.z * dir.z));

            if (ang > PI / 6.0f) {
                ang = PI / 6.0f;
            }
            if (ang < -PI / 6.0f) {
                ang = -PI / 6.0f;
            }
            ang *= 0.5f;
            pParts->m_Rot.x += ang * m_MotionSpeed;
            pParts->m_Rot.x += field_0x1960 * m_MotionSpeed;
            if (pParts->m_Rot.x > PI / 6.0f) {
                pParts->m_Rot.x = PI / 6.0f;
                field_0x1960 = 0.0f;
            }
            if (pParts->m_Rot.x < -PI / 6.0f) {
                pParts->m_Rot.x = -PI / 6.0f;
                field_0x1960 = 0.0f;
            }
            field_0x1960 *= 1.0f - m_MotionSpeed * 0.2f;
            field_0x1960 += -pParts->m_Rot.x * 0.5f * m_MotionSpeed;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 0.03f;
            dir *= pParts->m_Mtx;
            field_0x1950 = dir;
        }
        break;
    }
    }
}

INCLUDE_ASM(setNextAfterAttack__5cEm00);

void cEm00::setDizzy() {
    if (field_0x564 == OBJ_ID_EM65 && (m_Flag2 & 0x20000000)) {
        setRno(0, 159, 0, 1);
    } else {
        if (field_0x564 == OBJ_ID_EM79) {
            dropWeapon();
        }
        setRno(1, 15, 0, 0);
    }
}

int cEm00::isSameHeight() {
    cPlBase *pPl = Getplayer();

    switch (field_0x564) {
    case OBJ_ID_EM0B:
    case OBJ_ID_EM21:
    case OBJ_ID_EM42:
        return 0;
    }
    f32 y = pPl->m_pPos->y - m_pPos->y;
    y = absF(y);
    if (y > 0.1f) {
        return 0;
    }
    return 1;
}

int cEm00::ckCatchPlayer() {
    cPlBase *pPl = Getplayer();

    if (pPl->m_MutekiTime > 0.0f) {
        return 0;
    }
    if (flagTest(Sys.m_Flag58c[0], 3)) {
        return 0;
    }
    if (pPl->m_Hp <= 0) {
        return 0;
    }
    if (((pl00 *)pPl)->isPl03()) {
        return 0;
    }
    cMatrix mtx;
    cMatrix inv;
    cVec size;
    switch (field_0x564) {
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
        size.x = 0.4f;
        size.y = 0.5f;
        size.z = 1.5f;
        break;
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
    case OBJ_ID_EM23:
        size.x = 1.0f;
        size.y = 0.5f;
        size.z = 2.0f;
        break;
    case OBJ_ID_EM0A:
    case OBJ_ID_EM0B:
    case OBJ_ID_EM0E:
    case OBJ_ID_EM18:
    case OBJ_ID_EM45:
    case OBJ_ID_EM46:
    case OBJ_ID_EM47:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
        size.x = 0.7f;
        size.y = 0.5f;
        size.z = 1.8f;
        break;
    case OBJ_ID_EM60:
    case OBJ_ID_EM65:
        size.x = 1.0f;
        size.y = 0.5f;
        size.z = 2.0f;
        break;
    case OBJ_ID_EM64:
        size.x = 1.0f;
        size.y = 0.5f;
        size.z = 4.0f;
        break;
    case OBJ_ID_EM1C:
        if (field_0x6f0) {
            size.x = 1.5f;
            size.y = 0.5f;
            size.z = 2.5f;
        } else {
            size.x = 0.7f;
            size.y = 0.5f;
            size.z = 1.5f;
        }
        break;
    default:
        size.x = 0.7f;
        size.y = 0.5f;
        size.z = 1.5f;
        break;
    case OBJ_ID_EM11:
        size.x = 1.0f;
        size.y = 10.0f;
        size.z = 1.0f;
        break;
    }
    cVec local;
    MtxInitRotY(mtx, m_Rot.y);
    MtxSetTrans(mtx, *m_pPos);
    MtxInverse(inv, mtx);
    local = inv * *pPl->m_pPos;
    if (local.x < -size.x || local.x > size.x || local.y < -size.y || local.y > size.y || local.z < 0.0f || local.z > size.z) {
        return 0;
    }
    cVec from;
    cVec to;
    from = *m_pPos;
    to = *Getplayer()->m_pPos;
    from.y += 0.5f;
    to.y += 0.5f;
    if (ChkLine(from, to, 0, 0, 1, 0x10, 0, 0, 0, 0, 0, 0, true) == 1) {
        return 0;
    }
    m_MutekiTime = 30.0f;
    g_CollSolidManage.SetActive(this, 0);
    return 1;
}

void cEm00::setBackActBtn() {
    pl00 *pPl = (pl00 *)Getplayer();

    if (pPl->m_MutekiTime > 0.0f) {
        return;
    }
    if (pPl->m_pThrowObj) {
        return;
    }
    f32 ang = Turn_dest(*Getplayer()->m_pPos, Getplayer()->m_Rot.y, *m_pPos, PI);
    ang = absF(ang);
    if (ang < PI / 180.0f * 100.0f) {
        return;
    }
    f32 y = pPl->m_pPos->y - m_pPos->y;
    y = absF(y);
    if (y > 0.5f) {
        return;
    }
    if (m_TgtDistSq < 4.0f) {
        if (field_0x564 != OBJ_ID_EM0F) {
            func_002DC260(this);
        } else {
            func_002DC5E0(this);
        }
    }
}

void cEm00::setFrontActBtn() {
    cParts *pParts = getParts(4);
    pl00 *pPl = (pl00 *)Getplayer();

    if (pPl->m_MutekiTime > 0.0f) {
        return;
    }
    if (pPl->m_pThrowObj) {
        return;
    }
    if (pParts == 0) {
        return;
    }
    f32 ang = Turn_dest(*Getplayer()->m_pPos, Getplayer()->m_Rot.y, *pParts->m_pPos, PI);
    ang = absF(ang);
    if (ang > PI / 4.0f) {
        return;
    }
    f32 y = pPl->m_pPos->y - m_pPos->y;
    y = absF(y);
    if (y > 0.5f) {
        return;
    }
    if (capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, *pParts->m_pPos) < 9.0f) {
        func_002DC390(this);
    }
}

/* ---- clothes, neck, places, items; what events set ---- */

void cEm00::initCloth() {
    switch (field_0x564) {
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
            EmClothInit((eObjId)field_0x564, this, m_pPen, &m_Cloth);
        }
        break;
    }
}

void cEm00::releaseCloth() {
    if (m_pPen) {
        delete[] m_pPen;
        m_pPen = 0;
    }
}

void cEm00::moveCloth() {
    if (m_pPen) {
        EmClothMove((eObjId)field_0x564, this, m_pPen, &m_Cloth);
    }
}

void cEm00::getHitPos(cVec *pOut) {
    cPlBase *pPl = Getplayer();
    f32 length;
    switch (field_0x564) {
    default:
        length = 0.4f;
        break;
    case OBJ_ID_EM60:
        length = 0.8f;
        break;
    case OBJ_ID_EM64:
        length = 0.8f;
        break;
    case OBJ_ID_EM65:
        length = 0.8f;
        break;
    }
    if (m_pDamageTake) {
        cMatrix mtx;
        cVec rel;
        *pOut = m_pDamageTake->getHitPos();
        switch (field_0x564) {
        default: {
            rel = *pOut - *m_pPos;
            MtxInitRotY(mtx, capVu0Atan2(rel.x, rel.z));
            rel.x = fRand1_1() * 0.2f;
            rel.y = fRand1_1() * 0.2f;
            rel.z = length + fRand1_1() * 0.1f;
            rel *= mtx;
            pOut->x = m_pPos->x + rel.x;
            pOut->z = m_pPos->z + rel.z;
            break;
        }
        case OBJ_ID_EM60:
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
        case OBJ_ID_EM6A:
            pOut->x += fRand1_1() * 0.1f;
            pOut->y += fRand1_1() * 0.1f;
            pOut->z += fRand1_1() * 0.1f;
            break;
        }
    } else {
        *pOut = *getParts(4)->m_pPos;
    }
    if (m_pDamageTake->field_0x46 == 33 || m_pDamageTake->field_0x46 == 43) {
        *pOut = *pPl->getParts(20)->m_pPos;
    }
}

void cEm00::func_002717D0() {
    cVec pos;
    getHitPos(&pos);
    SetEffectPos(eEffDataType_0, (eEffId)11, 0, pos, 1.0f, -1);
}

INCLUDE_ASM(func_00271810__5cEm00);

INCLUDE_ASM(func_00271EB0__5cEm00);

void cEm00::StartAction() {
    m_Flag |= FLAG_START_ACTION;
}

int cEm00::setGotoWeapon() {
    if (field_0x6ec) {
        return 0;
    }
    if (field_0x6f0) {
        return 0;
    }
    switch (field_0x564) {
    case OBJ_ID_EM00:
    case OBJ_ID_EM01:
    case OBJ_ID_EM02:
    case OBJ_ID_EM03:
    case OBJ_ID_EM16:
    case OBJ_ID_EM27:
    case OBJ_ID_EM28:
    case OBJ_ID_EM29:
    case OBJ_ID_EM2A:
    case OBJ_ID_EM2B:
    case OBJ_ID_EM3A:
    case OBJ_ID_EM40:
    case OBJ_ID_EM4A:
    case OBJ_ID_EM4B:
        cOmWeapon *pWeapon = searchWeapon(*m_pPos, 10.0f, 0);
        if (pWeapon == 0) {
            return 0;
        }
        if (capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, *pWeapon->m_pPos) < 2.5f * 2.5f) {
            return 0;
        }
        pWeapon->reserve();
        setGoto(*pWeapon->m_pPos, EM00_GOTO_WEAPON, 0, 300.0f);
        m_Rno0 = 0;
        m_Rno1 = 19;
        m_Rno2 = 0;
        m_Rno3 = 0;
        return 1;
    }
    return 0;
}

int cEm00::canLostHead() {
    if (Sys.m_Language == cSys::LANGUAGE_JP && !isKind(OBJ_ID_EM44)) {
        return 0;
    }
    if ((m_Flag2 & FLAG2_NO_LOST) && !isKind(OBJ_ID_EM44)) {
        return 0;
    }
    switch (field_0x564) {
    default:
        return 0;
    case OBJ_ID_EM00:
    case OBJ_ID_EM01:
    case OBJ_ID_EM02:
    case OBJ_ID_EM03:
    case OBJ_ID_EM04:
    case OBJ_ID_EM05:
    case OBJ_ID_EM06:
    case OBJ_ID_EM07:
    case OBJ_ID_EM0A:
    case OBJ_ID_EM0C:
    case OBJ_ID_EM0D:
    case OBJ_ID_EM16:
    case OBJ_ID_EM18:
    case OBJ_ID_EM24:
    case OBJ_ID_EM27:
    case OBJ_ID_EM28:
    case OBJ_ID_EM29:
    case OBJ_ID_EM2A:
    case OBJ_ID_EM2B:
    case OBJ_ID_EM3A:
    case OBJ_ID_EM40:
    case OBJ_ID_EM41:
    case OBJ_ID_EM42:
    case OBJ_ID_EM43:
    case OBJ_ID_EM44:
    case OBJ_ID_EM45:
    case OBJ_ID_EM46:
    case OBJ_ID_EM47:
    case OBJ_ID_EM4A:
    case OBJ_ID_EM4B:
        return 1;
    }
}

void cEm00::setLostHead() {
    if (Sys.m_Language == cSys::LANGUAGE_JP && !isKind(OBJ_ID_EM44)) {
        return;
    }
    if ((m_Flag2 & FLAG2_NO_LOST) && !isKind(OBJ_ID_EM44)) {
        return;
    }
    int no;
    switch (field_0x564) {
    case OBJ_ID_EM00:
    case OBJ_ID_EM01:
    case OBJ_ID_EM02:
    case OBJ_ID_EM03:
    case OBJ_ID_EM04:
    case OBJ_ID_EM05:
    case OBJ_ID_EM07:
    case OBJ_ID_EM16:
    case OBJ_ID_EM24:
    case OBJ_ID_EM27:
    case OBJ_ID_EM28:
    case OBJ_ID_EM29:
    case OBJ_ID_EM2A:
    case OBJ_ID_EM2B:
    case OBJ_ID_EM3A:
    case OBJ_ID_EM40:
    case OBJ_ID_EM41:
    case OBJ_ID_EM42:
    case OBJ_ID_EM43:
    case OBJ_ID_EM4A:
    case OBJ_ID_EM4B:
        no = 29;
        break;
    case OBJ_ID_EM0A:
    case OBJ_ID_EM0C:
    case OBJ_ID_EM0D:
    case OBJ_ID_EM18:
    case OBJ_ID_EM44:
    case OBJ_ID_EM45:
    case OBJ_ID_EM46:
    case OBJ_ID_EM47:
        no = 30;
        break;
    case OBJ_ID_EM06:
        no = 31;
        break;
    default:
        return;
    }
    cParts *pHead = getParts(no);
    if (pHead == 0) {
        return;
    }
    pHead->m_PartsFlag |= 1 << PARTS_NO_CALC_LOCAL | 1 << PARTS_NO_CALC_WORLD | 0x200;
    cMatrix mtx;
    cVec speed;
    MtxInitRotY(mtx, m_Rot.y);
    speed.x = 0.0f;
    speed.y = 0.4f;
    speed.z = -0.1f;
    *pHead->m_pLocalPos = mtx * speed;
    pHead->m_Rot = m_Rot;
    m_RotAdd.x = -PI / 6.0f;
    m_RotAdd.y = 0.0f;
    m_RotAdd.z = 0.0f;
    if (field_0x178c[0]) {
        field_0x178c[0]->m_Flag |= MESH::NO_DISP;
    }
    if (field_0x178c[1]) {
        field_0x178c[1]->m_Flag |= MESH::NO_DISP;
    }
    if (field_0x178c[2]) {
        field_0x178c[2]->m_Flag &= ~MESH::NO_DISP;
    }
    MESH *pMesh;
    switch (field_0x564) {
    case OBJ_ID_EM04:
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
            pMesh->m_Flag &= ~MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM01:
    case OBJ_ID_EM28:
        pMesh = getMeshPtr("MOHI_00");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("MOHI_mip");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        if (m_Flag2 & 8) {
            pMesh = getMeshPtr("MOHI_01");
            if (pMesh) {
                pMesh->m_Flag |= MESH::NO_DISP;
            }
        } else {
            pMesh = getMeshPtr("MOHI_01");
            if (pMesh) {
                pMesh->m_Flag &= ~MESH::NO_DISP;
            }
        }
        break;
    case OBJ_ID_EM40:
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
            pMesh->m_Flag &= ~MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM43:
        pMesh = getMeshPtr("ben_00");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("ben_mip");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("ben_01");
        if (pMesh) {
            pMesh->m_Flag &= ~MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM06:
        pMesh = getMeshPtr("MOHI_00");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("MOHI_mip");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM07:
        pMesh = getMeshPtr("visor");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("visor_mip");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM44:
        pMesh = getMeshPtr("ben_00");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("ben_mip");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("ben_01");
        if (pMesh) {
            pMesh->m_Flag &= ~MESH::NO_DISP;
        }
        pMesh = getMeshPtr("UP_AFRO");
        if (pMesh) {
            pMesh->m_Flag &= ~MESH::NO_DISP;
        }
        pMesh = getMeshPtr("Atooth_u");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("Atooth_d");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM18:
        pMesh = getMeshPtr("glass");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM47:
        pMesh = getMeshPtr("Zmao_mip");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("Zmao2_mip");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("Z_hige");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("Y_hige");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("X_mage");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("W_mage");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("V_mage");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("U_mage");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("T_mage");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("S_mage");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        if (field_0x178c[2]) {
            field_0x178c[2]->m_Flag |= MESH::NO_DISP;
        }
        break;
    }
    m_Flag |= FLAG_HEAD_LOST;
}

void cEm00::moveLostHead() {
    if ((m_Flag & FLAG_HEAD_LOST) == 0) {
        return;
    }
    int no;
    switch (field_0x564) {
    case OBJ_ID_EM00:
    case OBJ_ID_EM01:
    case OBJ_ID_EM02:
    case OBJ_ID_EM03:
    case OBJ_ID_EM04:
    case OBJ_ID_EM05:
    case OBJ_ID_EM07:
    case OBJ_ID_EM16:
    case OBJ_ID_EM24:
    case OBJ_ID_EM27:
    case OBJ_ID_EM28:
    case OBJ_ID_EM29:
    case OBJ_ID_EM2A:
    case OBJ_ID_EM2B:
    case OBJ_ID_EM3A:
    case OBJ_ID_EM40:
    case OBJ_ID_EM41:
    case OBJ_ID_EM42:
    case OBJ_ID_EM43:
    case OBJ_ID_EM4A:
    case OBJ_ID_EM4B:
        no = 29;
        break;
    case OBJ_ID_EM0A:
    case OBJ_ID_EM0C:
    case OBJ_ID_EM0D:
    case OBJ_ID_EM18:
    case OBJ_ID_EM44:
    case OBJ_ID_EM45:
    case OBJ_ID_EM46:
    case OBJ_ID_EM47:
        no = 30;
        break;
    case OBJ_ID_EM06:
        no = 31;
        break;
    default:
        return;
    }
    cParts *pHead = getParts(no);
    if (pHead == 0) {
        return;
    }
    cVec from;
    cVec to;
    cVec hit;
    from = *pHead->m_pPos;
    from.y += 0.2f;
    *pHead->m_pPos += *pHead->m_pLocalPos * m_MotionSpeed;
    to = *pHead->m_pPos;
    to.y -= 10.0f;
    from.x = to.x;
    from.z = to.z;
    if (ChkLine(from, to, &hit, 0, 2, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
        f32 y = hit.y + 0.15f;
        if (pHead->m_pPos->y < y) {
            pHead->m_pPos->y = y;
            f32 speed = pHead->m_pLocalPos->y;
            if (speed < 0.0f) {
                speed = -speed;
            }
            if (speed < field_0x170c * 4.0f) {
                pHead->m_pLocalPos->x = 0.0f;
                pHead->m_pLocalPos->y = 0.0f;
                pHead->m_pLocalPos->z = 0.0f;
                m_RotAdd.x = 0.0f;
                m_RotAdd.y = 0.0f;
                m_RotAdd.z = 0.0f;
            } else {
                pHead->m_pLocalPos->x *= 0.6f;
                pHead->m_pLocalPos->y *= -0.6f;
                pHead->m_pLocalPos->z *= 0.6f;
                m_RotAdd.x *= -0.5f;
                m_RotAdd.y = 0.0f;
                m_RotAdd.z = 0.0f;
            }
        }
    }
    pHead->m_Rot += m_RotAdd * m_MotionSpeed;
    Adjust_theta_vec(pHead->m_Rot);
    MtxInitTransVec(pHead->m_Mtx, *pHead->m_pPos);
    MtxMulRotVec(pHead->m_Mtx, pHead->m_Mtx, pHead->m_Rot, 0);
    if (m_pPos->y + 3.0f < pHead->m_pPos->y) {
        MESH *pMesh;
        if (field_0x564 != OBJ_ID_EM44 && field_0x178c[2]) {
            field_0x178c[2]->m_Flag |= MESH::NO_DISP;
        }
        if (field_0x564 == OBJ_ID_EM04) {
            pMesh = getMeshPtr("eyeP2");
            if (pMesh) {
                pMesh->m_Flag |= MESH::NO_DISP;
            }
        }
        switch (field_0x564) {
        case OBJ_ID_EM01:
        case OBJ_ID_EM28:
            pMesh = getMeshPtr("MOHI_01");
            if (pMesh) {
                pMesh->m_Flag |= MESH::NO_DISP;
            }
            break;
        case OBJ_ID_EM44:
            pMesh = getMeshPtr("UP_AFRO");
            if (pMesh) {
                pMesh->m_Flag |= MESH::NO_DISP;
            }
            break;
        }
    }
}

void cEm00::func_00273230() {
    int value;
    switch (field_0x564) {
    case OBJ_ID_EM00:
    case OBJ_ID_EM01:
    case OBJ_ID_EM02:
    case OBJ_ID_EM03:
    default:
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            value = 50;
            break;
        case 2:
            value = 60;
            break;
        case 3:
        case 4:
            value = 100;
            break;
        case 5:
            value = 150;
            break;
        }
        break;
    case OBJ_ID_EM04:
    case OBJ_ID_EM27:
    case OBJ_ID_EM28:
    case OBJ_ID_EM29:
    case OBJ_ID_EM2A:
    case OBJ_ID_EM2B:
    case OBJ_ID_EM2C:
    case OBJ_ID_EM2D:
    case OBJ_ID_EM2E:
    case OBJ_ID_EM2F:
    case OBJ_ID_EM3A:
    case OBJ_ID_EM43:
    case OBJ_ID_EM44:
    case OBJ_ID_EM4A:
    case OBJ_ID_EM4B:
    case OBJ_ID_EM5A:
    case OBJ_ID_EM5B:
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            value = 200;
            break;
        case 2:
            value = 250;
            break;
        case 3:
        case 4:
            value = 400;
            break;
        case 5:
            value = 600;
            break;
        }
        break;
    case OBJ_ID_EM0F:
    case OBJ_ID_EM10:
    case OBJ_ID_EM26:
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            value = 30;
            break;
        case 2:
            value = 40;
            break;
        case 3:
        case 4:
            value = 60;
            break;
        case 5:
            value = 90;
            break;
        }
        break;
    case OBJ_ID_EM0A:
    case OBJ_ID_EM0C:
    case OBJ_ID_EM0D:
    case OBJ_ID_EM18:
    case OBJ_ID_EM45:
    case OBJ_ID_EM46:
    case OBJ_ID_EM47:
    case OBJ_ID_EM4F:
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            value = 100;
            break;
        case 2:
            value = 120;
            break;
        case 3:
        case 4:
            value = 200;
            break;
        case 5:
            value = 300;
            break;
        }
        break;
    case OBJ_ID_EM05:
    case OBJ_ID_EM06:
    case OBJ_ID_EM07:
    case OBJ_ID_EM24:
    case OBJ_ID_EM41:
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            value = 100;
            break;
        case 2:
            value = 120;
            break;
        case 3:
        case 4:
            value = 200;
            break;
        case 5:
            value = 300;
            break;
        }
        break;
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM52:
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            value = 2000;
            break;
        case 2:
            value = 2400;
            break;
        case 3:
        case 4:
            value = 3000;
            break;
        case 5:
            value = 4000;
            break;
        }
        break;
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            value = 4000;
            break;
        case 2:
            value = 4800;
            break;
        case 3:
        case 4:
            value = 6000;
            break;
        case 5:
            value = 8000;
            break;
        }
        break;
    case OBJ_ID_EM1A:
    case OBJ_ID_EM1B:
    case OBJ_ID_EM1D:
    case OBJ_ID_EM1E:
    case OBJ_ID_EM25:
    case OBJ_ID_EM48:
    case OBJ_ID_EM49:
    case OBJ_ID_EM4C:
    case OBJ_ID_EM4D:
    case OBJ_ID_EM4E:
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            value = 50;
            break;
        case 2:
            value = 60;
            break;
        case 3:
        case 4:
            value = 100;
            break;
        case 5:
            value = 150;
            break;
        }
        break;
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            value = 750;
            break;
        case 2:
            value = 900;
            break;
        case 3:
        case 4:
            value = 1500;
            break;
        case 5:
            value = 2250;
            break;
        }
        break;
    case OBJ_ID_EM08:
    case OBJ_ID_EM0B:
    case OBJ_ID_EM1C:
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            value = 2000;
            break;
        case 2:
            value = 2500;
            break;
        case 3:
        case 4:
            value = 3000;
            break;
        case 5:
            value = 4000;
            break;
        }
        break;
    case OBJ_ID_EM09:
    case OBJ_ID_EM1F:
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
    case OBJ_ID_EM23:
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            value = 500;
            break;
        case 2:
            value = 600;
            break;
        case 3:
        case 4:
            value = 1000;
            break;
        case 5:
            value = 1500;
            break;
        }
        break;
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            value = 2000;
            break;
        case 2:
            value = 2500;
            break;
        case 3:
        case 4:
            value = 3000;
            break;
        case 5:
            value = 4000;
            break;
        }
        break;
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            value = 2000;
            break;
        case 2:
            value = 2500;
            break;
        case 3:
        case 4:
            value = 3000;
            break;
        case 5:
            value = 4000;
            break;
        }
        break;
    case OBJ_ID_EM0E:
    case OBJ_ID_EM11:
    case OBJ_ID_EM13:
    case OBJ_ID_EM17:
    case OBJ_ID_EM56:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
    case OBJ_ID_EM7E:
        switch (CoreSave.getGameLevel()) {
        case 1:
        default:
            value = 2000;
            break;
        case 2:
            value = 2500;
            break;
        case 3:
        case 4:
            value = 3000;
            break;
        case 5:
            value = 4000;
            break;
        }
        break;
    }
    field_0x624 = value;
}

void cEm00::func_00273630() {
    int work[8]; /* not used */
}

INCLUDE_ASM(CkDevilEvent__5cEm00);

void cEm00::setSitChair(const cVec &pos, f32 ang) {
    m_Flag &= ~FLAG_START_ACTION;
    m_AngerTime = 0;
    m_PosOld = pos;
    *m_pPos = m_PosOld;
    m_Rot.y = ang;
    m_Set.field_0x30 = 5;
    m_Rno0 = 0;
    m_Rno1 = 1;
    m_Rno2 = 0;
    m_Rno3 = 0;
}

void cEm00::clearNoMove() {
    m_Set.m_Flag &= ~0x10000000;
    m_Set.m_Flag &= ~0x8000;
    g_EmSet.updateSetDataFlag(m_DeadFlagNo, m_Set.m_Flag);
}

void cEm00::func_00273748() {
    if (field_0x700 == 0) {
        return;
    }
    switch (field_0x564) {
    case OBJ_ID_EM08:
        if (field_0x700->isBoomerang()) {
            if (m_Rno0 == 0 && m_Rno1 == 14) {
                return;
            }
            if (capVu0MagnitudeSqXZ(*field_0x700->m_pPos, *m_pPos) < 0.6f * 0.6f) {
                attachWeapon(field_0x700, 0);
            }
        } else if (m_Flag & 0x80000000) {
            attachWeapon(field_0x700, 1);
        } else {
            attachWeapon(field_0x700, 0);
        }
        break;
    case OBJ_ID_EM2F: {
        int big = 1;
        if (field_0x700->isBoomerang()) {
            if (!(m_Rno0 == 0 && m_Rno1 == 14)) {
                if (capVu0MagnitudeSqXZ(*field_0x700->m_pPos, *m_pPos) < 0.6f * 0.6f) {
                    attachWeapon(field_0x700, 2);
                }
            }
        } else if (m_Flag & 0x80000000) {
            attachWeapon(field_0x700, 3);
        } else {
            big = 0;
            attachWeapon(field_0x700, 2);
        }
        cParts *pParts = field_0x700->getParts(1);
        if (pParts) {
            f32 scale = 1.0f;
            if (big) {
                scale = 4.0f;
            }
            f32 rate = 1.0f - m_MotionSpeed * 0.1f;
            f32 now = pParts->m_Scale.x * rate + scale * (1.0f - rate);
            pParts->m_Scale.x = now;
            pParts->m_Scale.y = now;
            pParts->m_Scale.z = now;
            field_0x700->m_ModelFlag |= MODEL_40000;
        }
        break;
    }
    }
}

INCLUDE_ASM(setGotoPlayerSide__5cEm00f);

int cEm00::isBackFree() {
    cVec from;
    cVec to;
    switch (field_0x564) {
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
        return 0;
    }
    int ret = 1;
    from.x = 0.0f;
    from.y = 0.5f;
    from.z = 0.0f;
    from *= m_Mtx;
    to.x = 0.0f;
    to.y = 0.5f;
    to.z = -6.0f;
    to *= m_Mtx;
    if (ChkLine(from, to, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
        ret = 0;
    }
    return ret;
}

void cEm00::setAlphaMode(bool on) {
    field_0x1868 = on;
}

void cEm00::dropItem() {
    if (m_Flag2 & FLAG2_ITEM_DROPPED) {
        return;
    }
    m_Flag2 |= FLAG2_ITEM_DROPPED;
    switch (field_0x564) {
    case OBJ_ID_EM1F:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM52:
    case OBJ_ID_EM56:
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
    case OBJ_ID_EM75:
    case OBJ_ID_EM7E:
        return;
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
    case OBJ_ID_EM23:
        if (Sys.m_RoomNo == 0x801) {
            u32 rnd = irand() % 100;
            m_DropItem = OBJ_ID_ITEM_3C1;
            if (rnd >= 20) {
                m_DropItem = OBJ_ID_ITEM_LIFE_3C8;
            }
            if (rnd >= 40) {
                m_DropItem = OBJ_ID_ITEM_3D1;
            }
            if (rnd >= 49) {
                m_DropItem = OBJ_ID_ITEM_LIFE_3D0;
            }
            if (rnd >= 50) {
                m_DropItem = OBJ_ID_ITEM_3E0;
            }
            if (rnd >= 65) {
                m_DropItem = OBJ_ID_ITEM_3E1;
            }
            if (rnd >= 59) {
                m_DropItem = OBJ_ID_ITEM_3DE;
            }
            if (rnd >= 80) {
                m_DropItem = OBJ_ID_ITEM_3E2;
            }
            if (rnd >= 90) {
                m_DropItem = OBJ_ID_ITEM_3DF;
            }
        } else {
            m_DropItem = g_EmManage.getSkillItemObjId();
            if (irand() % 100 >= 70) {
                m_DropItem = OBJ_ID_ITEM_GOLD_2000;
            }
        }
        break;
    }
    g_EmManage.CreateItem(*m_pPos, (eObjId)m_DropItem, 1);
}

int cEm00::func_00273EB8() {
    if (field_0x1720 > 0.0f) {
        return 0;
    }
    return 1;
}

int cEm00::func_00273EE0() {
    if (field_0x1724 > 0.0f) {
        return 0;
    }
    return 1;
}

void cEm00::setEyeOff() {
    if (isKind(OBJ_ID_EM51)) {
        m_Flag2 |= FLAG2_EYE_OFF;
        m_TransFlag |= TRANS_TEX_EXCHANGE;
        setTextureExchange((const u32 *)field_0x284, (const void *)(m_pData[24] + (u32)m_pData), 0);
        MESH *pMesh = getMeshPtr("eye");
        if (pMesh) {
            pMesh->m_Flag &= ~MESH::NO_DISP;
        }
    }
}

void cEm00::moveTexture() {
    if (isKind(OBJ_ID_EM65)) {
        if (m_TexTime) {
            m_TexTime--;
            m_TransFlag &= ~TRANS_TEX_EXCHANGE;
        } else {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
        }
        setTextureExchange((const u32 *)field_0x284, (const void *)(m_pData[35] + (u32)m_pData), 0);
    }
}

cOmItem *cEm00::searchItem3D1() {
    cObjBase **pEnd = objbaseArray.m_pList->m_pEnd;
    for (cObjBase **p = objbaseArray.m_pList->m_pBegin; p != pEnd;) {
        cObjBase **pNow = p++;
        cObj *pObj = (cObj *)*pNow;
        if (pObj->m_ModelFlag & MODEL_SUSPEND) continue;
        if (pObj->m_ModelFlag & MODEL_RELEASED) continue;
        if (!isIdInRange(pObj->m_Id, OBJ_ID_OM, OBJ_ID_EF)) continue;
        if (!pObj->isId(OBJ_ID_ITEM_3D1)) continue;
        if (((cOmItem *)pObj)->isLying()) {
            return (cOmItem *)pObj;
        }
    }
    return 0;
}

int cEm00::canGetWeapon() {
    if (field_0x6ec || field_0x6f0 || field_0x700 || field_0x704) {
        return 0;
    }
    switch (field_0x564) {
    case OBJ_ID_EM09:
    case OBJ_ID_EM13:
    case OBJ_ID_EM17:
    case OBJ_ID_EM1F:
    case OBJ_ID_EM21:
    case OBJ_ID_EM23:
    case OBJ_ID_EM24:
    case OBJ_ID_EM42:
    case OBJ_ID_EM43:
    case OBJ_ID_EM44:
    case OBJ_ID_EM52:
    case OBJ_ID_EM56:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
    case OBJ_ID_EM7E:
        return 0;
    }
    return 1;
}

void cEm00::setNoLost() {
    m_Flag2 |= FLAG2_NO_LOST;
}

INCLUDE_ASM(checkFall__5cEm00);

void cEm00::setGuard(u8 a) {
    if (!(m_Flag & 0x2000)) {
        switch (field_0x564) {
        default:
            switch (CoreSave.getGameLevel()) {
            case 1:
            default:
                m_GuardTime = 40.0f;
                break;
            case 2:
                m_GuardTime = 30.0f;
                break;
            case 3:
                m_GuardTime = 20.0f;
                break;
            case 4:
                m_GuardTime = 20.0f;
                break;
            case 5:
                m_GuardTime = 15.0f;
                break;
            }
            if (CoreSave.getGameLevel() < 5) {
                m_GuardTime += fRand0_1() * 4.0f;
            }
            break;
        case OBJ_ID_EM04:
        case OBJ_ID_EM08:
        case OBJ_ID_EM09:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM11:
        case OBJ_ID_EM13:
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
        case OBJ_ID_EM17:
        case OBJ_ID_EM18:
        case OBJ_ID_EM1C:
        case OBJ_ID_EM1F:
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
        case OBJ_ID_EM23:
        case OBJ_ID_EM41:
        case OBJ_ID_EM44:
        case OBJ_ID_EM47:
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
        case OBJ_ID_EM52:
        case OBJ_ID_EM56:
        case OBJ_ID_EM5B:
        case OBJ_ID_EM60:
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
        case OBJ_ID_EM6A:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
        case OBJ_ID_EM75:
        case OBJ_ID_EM76:
        case OBJ_ID_EM7E:
            switch (CoreSave.getGameLevel()) {
            case 1:
            default:
                m_GuardTime = 10.0f;
                break;
            case 2:
                m_GuardTime = 8.0f;
                break;
            case 3:
                m_GuardTime = 6.0f;
                break;
            case 4:
                m_GuardTime = 6.0f;
                break;
            case 5:
                m_GuardTime = 5.0f;
                break;
            }
            if (CoreSave.getGameLevel() < 5) {
                m_GuardTime += fRand0_1() * 4.0f;
            }
            break;
        case OBJ_ID_EM4F:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            m_GuardTime = 0.0f;
            break;
        case OBJ_ID_EM06:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM24:
        case OBJ_ID_EM25:
        case OBJ_ID_EM27:
        case OBJ_ID_EM28:
        case OBJ_ID_EM29:
        case OBJ_ID_EM2A:
        case OBJ_ID_EM2B:
        case OBJ_ID_EM2C:
        case OBJ_ID_EM2D:
        case OBJ_ID_EM2E:
        case OBJ_ID_EM2F:
        case OBJ_ID_EM3A:
        case OBJ_ID_EM46:
        case OBJ_ID_EM4B:
        case OBJ_ID_EM4D:
        case OBJ_ID_EM5A:
            switch (CoreSave.getGameLevel()) {
            case 1:
            default:
                m_GuardTime = 15.0f;
                break;
            case 2:
                m_GuardTime = 13.0f;
                break;
            case 3:
                m_GuardTime = 12.0f;
                break;
            case 4:
                m_GuardTime = 12.0f;
                break;
            case 5:
                m_GuardTime = 10.0f;
                break;
            }
            if (CoreSave.getGameLevel() < 5) {
                m_GuardTime += fRand0_1() * 4.0f;
            }
            break;
        }
    }
    if (field_0x564 == OBJ_ID_EM79) {
        dropWeapon();
    }
    m_Rno0 = 0;
    m_Rno1 = 105;
    m_Rno2 = 0;
    m_Rno3 = a;
    if (a) {
        Snd.SeCall(SE_BLK_0, 124, *this, 0, 0, 0, 0);
    }
}

bool cEm00::isClothWind() {
    if (!isKind(OBJ_ID_EM11)) {
        return false;
    }
    if (m_Flag2 & FLAG2_CLOTH_WIND) {
        return true;
    }
    return false;
}

/* ---- sounds, collision, position; what events set ---- */

INCLUDE_ASM(func_002744E0__5cEm00);

void cEm00::turnPartsToPlayer() {
    if (isKind(OBJ_ID_EM0D)) {
        cParts *pParts = getParts(31);
        if (pParts) {
            if (m_Flag2 & FLAG2_TURN_PARTS) {
                cVec dir;
                cVec pos;
                pos = *Getplayer()->m_pPos;
                pos.y += 1.7f;
                dir = pos - *pParts->m_pPos;
                f32 ang = capVu0Atan2(dir.y, fpuSqrt(dir.x * dir.x + dir.z * dir.z));
                pParts->m_Rot.x = Adjust_theta(pParts->m_Rot.x += Turn_dest_dir(pParts->m_Rot.x, -ang, m_MotionSpeed * (PI / 32.0f)));
            } else {
                pParts->m_Rot.x = Adjust_theta(pParts->m_Rot.x += Turn_dest_dir(pParts->m_Rot.x, 0.0f, m_MotionSpeed * (PI / 32.0f)));
            }
        }
    }
}

int cEm00::ckR700Area() {
    cVec pos;
    f32 radius;
    if (Sys.m_RoomNo != 0x700) {
        return 0;
    }
    switch (field_0x564) {
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
    case OBJ_ID_EM23:
        return 0;
    }
    if (!g_SceAt.isHitAt12(*m_pPos, &pos, &radius)) {
        return 0;
    }
    field_0x580 = pos;
    field_0x590.z = radius;
    m_Rno0 = 0;
    m_Rno1 = 0x88;
    m_Rno2 = 0;
    m_Rno3 = 0;
    return 1;
}

INCLUDE_ASM(ckR403Pair__5cEm00);

INCLUDE_ASM(setNextAfterDamage__5cEm00);

void cEm00::setR302Switch() {
    if (isKind(OBJ_ID_EM52)) {
        m_Rno0 = 0;
        m_Rno1 = ACT_R302_SWITCH;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cEm00::ckWaterSplash() {
    if (!field_0x17c2 && !(m_PosOld.y <= m_pPos->y) && ((field_0x3ac & 4) || field_0x1710 < 0.0f)) {
        cVec hit;
        AK_HIT_INFO *pInfo;
        if (ChkLine(m_PosOld, *m_pPos, &hit, 0, 7, 0, &pInfo, 1, 0, 0, 0, 0, true)) {
            if (pInfo->m_Flag & 0x400) {
                SetEffectPos((eEffDataType)0, (eEffId)0x55, 0, hit, 1.0f, -1);
                Snd.SeCall(SE_BLK_2, 80, *m_pPos, 0, 0);
                field_0x17c2 = 1;
            }
        }
    }
}

INCLUDE_ASM(setSuspend__5cEm00b);

void cEm00::setDevilFlag() {
    switch (field_0x564) {
    case OBJ_ID_EM08:
    case OBJ_ID_EM09:
    case OBJ_ID_EM0B:
    case OBJ_ID_EM0E:
    case OBJ_ID_EM13:
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
    case OBJ_ID_EM17:
    case OBJ_ID_EM1C:
    case OBJ_ID_EM1F:
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
    case OBJ_ID_EM23:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM52:
    case OBJ_ID_EM56:
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
    case OBJ_ID_EM7E:
        break;
    default:
        m_Flag |= FLAG_DEVIL;
        m_Flag2 |= FLAG2_DEVIL;
        break;
    }
}

void cEm00::setDevilEventFlag() {
    m_Set.m_Flag |= SET_FLAG_DEVIL_EVENT;
}

int cEm00::ckBananaDance() {
    if (m_Flag2 & FLAG2_BANANA_DANCE) {
        return 1;
    }
    return 0;
}

void cEm00::sinkOnSlope() {
    f32 rate = 0.5f;
    f32 max = 0.4f;
    switch (field_0x564) {
    case OBJ_ID_EM05:
    case OBJ_ID_EM06:
    case OBJ_ID_EM07:
    case OBJ_ID_EM08:
    case OBJ_ID_EM09:
    case OBJ_ID_EM1F:
    case OBJ_ID_EM24:
    case OBJ_ID_EM41:
        rate = 0.7f;
        max = 0.06f;
        break;
    case OBJ_ID_EM0F:
    case OBJ_ID_EM10:
    case OBJ_ID_EM23:
    case OBJ_ID_EM26:
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
        return;
    }
    cParts *pRoot = getParts(0);
    if (pRoot) {
        rate *= m_Scale.y;
        max *= m_Scale.y;
        field_0x480 = field_0x480.normalize();
        f32 sink;
        if (field_0x480.y == 0.0f || m_Hp <= 0) {
            sink = 0.0f;
        } else {
            sink = (1.0f - field_0x480.y) * rate;
            if (sink > max) {
                sink = max;
            }
            if (field_0x3ac & 0x42C) {
                sink = 0.0f;
            }
            if (m_Rno0 == 2) {
                sink = 0.0f;
            }
        }
        f32 old = 1.0f - m_MotionSpeed * 0.15f;
        m_SlopeSink = m_SlopeSink * old + sink * (1.0f - old);
        if (m_SlopeSink < 0.0f) {
            m_SlopeSink = 0.0f;
        }
        pRoot->m_pLocalPos->y -= m_SlopeSink;
    }
}

INCLUDE_ASM(ckFrontWall__5cEm00f);

INCLUDE_ASM(getLockOnPos__5cEm00);

int cEm00::func_00275D68() {
    if (field_0x564 != OBJ_ID_EM64) {
        return 0;
    }
    if (m_pEm63 == 0) {
        return 0;
    }
    return m_pEm63->isShoot() != 0;
}

void cEm00::setEm65Collision() {
    if (isKind(OBJ_ID_EM65)) {
        if (g_DmgManage.ReleaseDamageTake(m_pDamageTake)) {
            m_pDamageTake = 0;
            for (u32 i = 0; i < 5; i++) {
                m_DamageTakeColl[i] = -1;
            }
        }
        g_CollSolidManage.ReleaseUnit(this);
        g_CollSolidManage.CreateUnit(this, cCollisionSolidManageUnit::PRIORITY_FIXED, 0.2f);
        g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 0.0f), 1.8f);
        g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, -0.8f), 1.0f);
        g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, -1.4f), 1.0f);
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        m_DamageTakeColl[0] = m_pDamageTake->AddDamageCollSphere(getParts(2)->m_Mtx, cVec(0.0f, -0.3f, 0.0f), m_Scale.z * 0.7f);
        m_DamageTakeColl[1] = m_pDamageTake->AddDamageCollSphere(getParts(19)->m_Mtx, cVec(0.0f, -0.3f, 0.4f), m_Scale.z * 0.8f);
        m_DamageTakeColl[2] = m_pDamageTake->AddDamageCollSphere(getParts(32)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), m_Scale.z * 0.7f);
        m_DamageTakeColl[3] = -1;
        m_DamageTakeColl[4] = -1;
    }
}

void cEm00::setLockOff(bool on) {
    if (on) {
        m_Flag2 |= FLAG2_LOCK_OFF;
    } else {
        m_Flag2 &= ~FLAG2_LOCK_OFF;
    }
}

INCLUDE_ASM(offSunglass__5cEm00b);

void cEm00::setR608EventEnd() {
    m_Rno0 = 0;
    m_Rno1 = ACT_R608_EVENT_END;
    m_Rno2 = 4;
    m_Rno3 = 0;
}

void cEm00::setEm65Separate() {
    m_MutekiTime = 3.0f;
    m_Rno0 = 0;
    m_Rno1 = ACT_EM65_SEPARATE;
    m_Rno2 = 0;
    m_Rno3 = 0;
}

void cEm00::setNeckMoveOff() {
    m_Flag2 |= FLAG2_NECK_OFF;
}

void cEm00::setNeckMoveOn() {
    m_Flag2 &= ~FLAG2_NECK_OFF;
}

INCLUDE_ASM(setPos__5cEm00RC4cVec);

int cEm00::getMotionFlag() {
    if (field_0x17c3) {
        return 2;
    }
    return 0;
}

void cEm00::fadeEm6a() {
    if (isKind(OBJ_ID_EM6A)) {
        if (!bitCkTop(Sys.m_Flag5e4, 2) && !bitCkTop(Sys.m_Flag5e4, 1) && !bitCkTop(Sys.m_Flag5e4, 25)) {
            if (CamWork() == 0) {
                return;
            }
            cVec pos;
            pos = CamWork()->m_Pos;
            int isNear = 0;
            cParts *pParts = getParts(16);
            if (pParts) {
                if (capVu0MagnitudeSqXZ(*pParts->m_pPos, pos) < 8.0f * 8.0f) {
                    isNear = 1;
                }
            }
            if (m_Flag & 0x1000000) {
                pParts = getParts(9);
                if (pParts) {
                    if (capVu0MagnitudeSqXZ(*pParts->m_pPos, pos) < 6.0f * 6.0f) {
                        isNear = 1;
                    }
                }
            }
            if (isNear) {
                m_Color.w = 0.3f;
                m_ModelFlag |= MODEL_FADE;
                return;
            }
        }
        m_Color.w = 1.0f;
        m_ModelFlag &= ~MODEL_FADE;
    }
}

INCLUDE_ASM(func_00276618);

INCLUDE_ASM(__tf5cEm00);

INCLUDE_ASM(getDamageTake__5cEm00);

INCLUDE_ASM(func_002767E8);
