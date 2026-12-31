#include "CustomIDWork.h"
#include "bg_mode.h"
#include "bit.h"
#include "capVu0.h"
#include "cObjBaseArray.h"
#include "cPlBase.h"
#include "cSceAtManager.h"
#include "classCFILTER_TAG.h"
#include "fpu.h"
#include "include_asm.h"
#include "libvu0.h"
#include "memory.h"
#include "motion_math.h"
#include "objId.h"
#include "rnd.h"
#include "sifdev.h"
#include "stageData.h"
#include "stdio.h"
#include "Sys.h"
#include "worldLight.h"

#define DEG_TO_RAD(deg) ((deg) * 0.017453292f)

CustomIDWork::CustomIDWork() {
    field_0x00 = 0;
    m_MoveFlag = 0;
    m_OffsetFlag = 0;
    m_ColorFlag = 0;
    m_ScaleFlag = 0;
    m_pWork = 0;
}

CustomIDWork::~CustomIDWork() {
}

void CustomIDWork::Initialize(cIDWork *pWork) {
    if (pWork) {
        m_pWork = pWork;
        m_BaseX = pWork->m_X;
        m_BaseY = pWork->m_Y;
        m_BaseColor.rgba = pWork->m_Color.rgba;
        m_Layer = pWork->m_Layer;
    }
}

void CustomIDWork::Main() {
    if (m_pWork == 0) {
        return;
    }
    if (bitTest(m_MoveFlag, MOVE_ON)) {
        m_MoveCount++;
        f32 rate = (f32)m_MoveCount / m_MoveFrames;
        if (bitTest(m_MoveFlag, MOVE_X)) {
            m_pWork->m_X = m_MoveFromX + (m_MoveToX - m_MoveFromX) * rate;
        }
        if (bitTest(m_MoveFlag, MOVE_Y)) {
            m_pWork->m_Y = m_MoveFromY + (m_MoveToY - m_MoveFromY) * rate;
        }
        if (m_MoveFrames <= m_MoveCount) {
            m_MoveFlag = 0;
        }
    }
    if (bitTest(m_OffsetFlag, OFFSET_ON)) {
        if (bitTest(m_OffsetFlag, OFFSET_X) || bitTest(m_OffsetFlag, OFFSET_Y)) {
            m_OffsetCount++;
            f32 rate = (f32)m_OffsetCount / m_OffsetFrames;
            if (bitTest(m_OffsetFlag, OFFSET_X)) {
                m_pWork->m_OffsetX = m_OffsetFromX + (m_OffsetToX - m_OffsetFromX) * rate;
            }
            if (bitTest(m_OffsetFlag, OFFSET_Y)) {
                m_pWork->m_OffsetY = m_OffsetFromY + (m_OffsetToY - m_OffsetFromY) * rate;
            }
            if (m_OffsetFrames <= m_OffsetCount) {
                m_OffsetFlag = 0;
            }
        } else if (bitTest(m_OffsetFlag, OFFSET_X_SIN) || bitTest(m_OffsetFlag, OFFSET_Y_SIN)) {
            m_OffsetCount += m_OffsetFrames;
            if (m_OffsetCount >= SIN_END) {
                m_OffsetCount -= SIN_END;
            }
            if (bitTest(m_OffsetFlag, OFFSET_X_SIN)) {
                m_pWork->m_OffsetX = capVu0Sin(DEG_TO_RAD(m_OffsetCount)) * m_OffsetSwingX;
            }
            if (bitTest(m_OffsetFlag, OFFSET_Y_SIN)) {
                m_pWork->m_OffsetY = capVu0Sin(DEG_TO_RAD(m_OffsetCount)) * m_OffsetSwingY;
            }
        }
    }
    if (bitTest(m_ColorFlag, ANIM_ON)) {
        if (bitTest(m_ColorFlag, ANIM_NORMAL)) {
            m_ColorCount++;
            f32 rate = (f32)m_ColorCount / m_ColorFrames;
            m_pWork->m_Color.c.r = (u8)(m_ColorFrom.r + (m_ColorTo.r - m_ColorFrom.r) * rate);
            m_pWork->m_Color.c.g = (u8)(m_ColorFrom.g + (m_ColorTo.g - m_ColorFrom.g) * rate);
            m_pWork->m_Color.c.b = (u8)(m_ColorFrom.b + (m_ColorTo.b - m_ColorFrom.b) * rate);
            m_pWork->m_Color.c.a = (u8)(m_ColorFrom.a + (m_ColorTo.a - m_ColorFrom.a) * rate);
            if (m_ColorFrames <= m_ColorCount) {
                m_ColorFlag = 0;
            }
        } else if (bitTest(m_ColorFlag, ANIM_SIN)) {
            m_ColorCount += m_ColorFrames;
            if (m_ColorCount >= SIN_END) {
                m_ColorCount -= SIN_END;
            }
            m_pWork->m_Color.c.r = (u8)(capVu0Sin(DEG_TO_RAD(m_ColorCount)) * (m_ColorTo.r - m_ColorFrom.r) + m_ColorFrom.r);
            m_pWork->m_Color.c.g = (u8)(capVu0Sin(DEG_TO_RAD(m_ColorCount)) * (m_ColorTo.g - m_ColorFrom.g) + m_ColorFrom.g);
            m_pWork->m_Color.c.b = (u8)(capVu0Sin(DEG_TO_RAD(m_ColorCount)) * (m_ColorTo.b - m_ColorFrom.b) + m_ColorFrom.b);
            m_pWork->m_Color.c.a = (u8)(capVu0Sin(DEG_TO_RAD(m_ColorCount)) * (m_ColorTo.a - m_ColorFrom.a) + m_ColorFrom.a);
        }
    }
    if (bitTest(m_ScaleFlag, ANIM_ON)) {
        if (bitTest(m_ScaleFlag, ANIM_NORMAL)) {
            m_ScaleCount++;
            f32 rate = (f32)m_ScaleCount / m_ScaleFrames;
            m_pWork->m_ScaleX = m_ScaleFromX + (m_ScaleToX - m_ScaleFromX) * rate;
            m_pWork->m_ScaleY = m_ScaleFromY + (m_ScaleToY - m_ScaleFromY) * rate;
            if (m_ScaleFrames <= m_ScaleCount) {
                m_ScaleFlag = 0;
            }
        } else if (bitTest(m_ScaleFlag, ANIM_SIN)) {
            m_ScaleCount += m_ScaleFrames;
            if (m_ScaleCount >= SIN_END) {
                m_ScaleCount -= SIN_END;
            }
            m_pWork->m_ScaleX = capVu0Sin(DEG_TO_RAD(m_ScaleCount)) * (m_ScaleToX - m_ScaleFromX) + m_ScaleFromX;
            m_pWork->m_ScaleY = capVu0Sin(DEG_TO_RAD(m_ScaleCount)) * (m_ScaleToY - m_ScaleFromY) + m_ScaleFromY;
        }
    }
}

void CustomIDWork::SetDisp(bool isDisp) {
    if (m_pWork) {
        m_pWork->setHideFamily(!isDisp);
    }
}

void CustomIDWork::SetNoDisp(bool isNoDisp) {
    if (m_pWork) {
        m_pWork->setHide(isNoDisp);
    }
}

void CustomIDWork::SetChildNoDisp(bool isNoDisp) {
    if (m_pWork) {
        if (isNoDisp) {
            bitOn(m_pWork->m_Flag, cIDWork::NO_3);
        } else {
            bitOff(m_pWork->m_Flag, cIDWork::NO_3);
        }
    }
}

void CustomIDWork::SetNumber(int number) {
    if (m_pWork) {
        m_pWork->m_Number = number;
    }
}

void CustomIDWork::SetMessNo(int no) {
    if (m_pWork) {
        m_pWork->m_MessageNo = no;
    }
}

void CustomIDWork::SetW(int w) {
    if (m_pWork) {
        m_pWork->m_W = w;
    }
}

void CustomIDWork::SetH(int h) {
    if (m_pWork) {
        m_pWork->m_H = h;
    }
}

void CustomIDWork::GetH(f32 *pH) {
    if (m_pWork && pH) {
        *pH = m_pWork->m_H;
    }
}

void CustomIDWork::SetUV(f32 u0, f32 v0, f32 u1, f32 v1) {
    if (m_pWork) {
        m_pWork->m_U0 = u0;
        m_pWork->m_V0 = v0;
        m_pWork->m_U1 = u1;
        m_pWork->m_V1 = v1;
    }
}

void CustomIDWork::SetLocalPosX(int x) {
    if (m_pWork) {
        m_MoveFlag = 0;
        m_pWork->m_X = x;
    }
}

void CustomIDWork::SetLocalPosY(int y) {
    if (m_pWork) {
        m_MoveFlag = 0;
        m_pWork->m_Y = y;
    }
}

void CustomIDWork::SetLocalPosXY(int x, int y) {
    if (m_pWork) {
        m_MoveFlag = 0;
        m_pWork->m_X = x;
        m_pWork->m_Y = y;
    }
}

void CustomIDWork::SetOffsetPosX(int x) {
    if (m_pWork) {
        m_OffsetFlag = 0;
        m_pWork->m_OffsetX = x;
    }
}

void CustomIDWork::SetOffsetPosY(int y) {
    if (m_pWork) {
        m_OffsetFlag = 0;
        m_pWork->m_OffsetY = y;
    }
}

void CustomIDWork::SetOffsetPosXY(int x, int y) {
    if (m_pWork) {
        m_OffsetFlag = 0;
        m_pWork->m_OffsetX = x;
        m_pWork->m_OffsetY = y;
    }
}

void CustomIDWork::SetMoveOffsetPosX(int from, int to, u16 frames) {
    if (m_pWork) {
        m_OffsetFlag = 1 << OFFSET_ON | 1 << OFFSET_X;
        m_OffsetFromX = from;
        m_OffsetToX = to;
        m_OffsetFrames = frames;
        m_OffsetCount = 0;
    }
}

void CustomIDWork::SetMoveOffsetPosXSin(int to, u16 frames) {
    if (m_pWork) {
        m_OffsetFlag = 1 << OFFSET_ON | 1 << OFFSET_X_SIN;
        m_OffsetSwingX = to;
        m_OffsetFrames = frames;
        m_OffsetCount = 0;
    }
}

void CustomIDWork::SetMoveOffsetPosY(int from, int to, u16 frames) {
    if (m_pWork) {
        m_OffsetFlag = 1 << OFFSET_ON | 1 << OFFSET_Y;
        m_OffsetFromY = from;
        m_OffsetToY = to;
        m_OffsetFrames = frames;
        m_OffsetCount = 0;
    }
}

void CustomIDWork::SetMoveOffsetPosYSin(int to, u16 frames) {
    if (m_pWork) {
        m_OffsetFlag = 1 << OFFSET_ON | 1 << OFFSET_Y_SIN;
        m_OffsetSwingY = to;
        m_OffsetFrames = frames;
        m_OffsetCount = 0;
    }
}

void CustomIDWork::ResetMoveOffsetPos() {
    if (m_pWork) {
        m_OffsetFlag = 0;
        m_pWork->m_OffsetX = 0.0f;
        m_pWork->m_OffsetY = 0.0f;
    }
}

void CustomIDWork::SetColorAnimNormal(COL to, u16 frames) {
    if (m_pWork) {
        m_ColorFlag = 1 << ANIM_ON | 1 << ANIM_NORMAL;
        m_ColorFrom.rgba = m_pWork->m_Color.rgba;
        m_ColorTo = to;
        m_ColorFrames = frames;
        if (m_ColorFrames == 0) {
            m_ColorFrames = 1;
        }
        m_ColorCount = 0;
    }
}

void CustomIDWork::SetColorAnimNormal(COL from, COL to, u16 frames) {
    if (m_pWork) {
        m_ColorFlag = 1 << ANIM_ON | 1 << ANIM_NORMAL;
        m_ColorFrom = from;
        m_ColorTo = to;
        m_ColorFrames = frames;
        if (m_ColorFrames == 0) {
            m_ColorFrames = 1;
        }
        m_ColorCount = 0;
    }
}

void CustomIDWork::SetColorAnimSin(COL from, COL to, u16 frames) {
    if (m_pWork) {
        m_ColorFlag = 1 << ANIM_ON | 1 << ANIM_SIN;
        m_ColorFrom = from;
        m_ColorTo = to;
        m_ColorFrames = frames;
        if (m_ColorFrames == 0) {
            m_ColorFrames = 1;
        }
        m_ColorCount = 0;
    }
}

void CustomIDWork::ResetColorAnim() {
    if (m_pWork) {
        m_ColorFlag = 0;
        m_pWork->m_Color.rgba = m_BaseColor.rgba;
    }
}

void CustomIDWork::SetScaleAnimNormal(f32 from, f32 to, u16 frames) {
    if (m_pWork) {
        m_ScaleFlag = 1 << ANIM_ON | 1 << ANIM_NORMAL;
        m_ScaleFromX = from;
        m_ScaleToX = to;
        m_ScaleFromY = from;
        m_ScaleToY = to;
        m_ScaleFrames = frames;
        if (m_ScaleFrames == 0) {
            m_ScaleFrames = 1;
        }
        m_ScaleCount = 0;
    }
}

void CustomIDWork::SetScaleXAnimNormal(f32 from, f32 to, u16 frames) {
    if (m_pWork) {
        m_ScaleFlag = 1 << ANIM_ON | 1 << ANIM_NORMAL;
        m_ScaleFromX = from;
        m_ScaleToX = to;
        m_ScaleFromY = m_pWork->m_ScaleY;
        m_ScaleToY = m_pWork->m_ScaleY;
        m_ScaleFrames = frames;
        if (m_ScaleFrames == 0) {
            m_ScaleFrames = 1;
        }
        m_ScaleCount = 0;
    }
}

void CustomIDWork::SetScaleAnimSin(f32 from, f32 to, u16 frames) {
    if (m_pWork) {
        m_ScaleFlag = 1 << ANIM_ON | 1 << ANIM_SIN;
        m_ScaleFromX = from;
        m_ScaleToX = to;
        m_ScaleFromY = from;
        m_ScaleToY = to;
        m_ScaleFrames = frames;
        if (m_ScaleFrames == 0) {
            m_ScaleFrames = 1;
        }
        m_ScaleCount = 0;
    }
}

void CustomIDWork::ResetScaleAnim() {
    if (m_pWork) {
        m_ScaleFlag = 0;
        m_pWork->m_ScaleX = m_BaseScale;
        m_pWork->m_ScaleY = m_BaseScale;
    }
}

/* red, green, blue and alpha. GUESS: the name */
inline void copyColor(u8 *pDst, const u8 *pSrc) { memcpy(pDst, pSrc, 4); }

int LightData_Load(LIGHT_1ROOM_SAVE_DATA *pData); /* 0: the room has no such file */

cWorldLight World_light_work;

int LightData_Load(LIGHT_1ROOM_SAVE_DATA *pData) {
    int i = 0;
    int isLoaded = 0;
    char *pFile = (char *)SearchData(Sys.m_pRoomData, "LI3", 0);
    int pos = 0;
    char *p = pFile;
    if (p && strcmp(p, "") == 0) {
        return 0;
    }
    memcpy(pData->m_Mark, p, sizeof(pData->m_Mark));
    if (memcmp(pData->m_Mark, "LI33", sizeof(pData->m_Mark)) == 0) {
        pos += sizeof(pData->m_Mark);
        p = pFile + pos;
        while (1) {
            if (i >= LIGHT_1ROOM_SAVE_DATA::LIGHT_NUM) {
                isLoaded = 1;
                break;
            }
            memcpy(&pData->m_Light[i], p, LIGHT_1ROOM_SAVE_DATA::DATA_SIZE);
            p += LIGHT_1ROOM_SAVE_DATA::DATA_SIZE;
            pData->m_pFog[i] = (LIGHT_FOG_TBL *)p;
            p += sizeof(LIGHT_FOG_TBL);
            memcpy(&pData->m_Light[i].m_LightNum, p, sizeof(int));
            p += sizeof(int);
            if (pData->m_Light[i].m_pLight == 0 && pData->m_Light[i].m_LightNum > 0) {
                pData->m_Light[i].m_pLight = (LIGHT_DATA_TBL *)_MemoryAlloc(pData->m_Light[i].m_LightNum * sizeof(LIGHT_DATA_TBL), 16, RoomHeap);
                if (pData->m_Light[i].m_pLight == 0) {
                    break;
                }
            }
            for (int j = 0; j < pData->m_Light[i].m_LightNum; j++) {
                memcpy(&pData->m_Light[i].m_pLight[j], p, sizeof(LIGHT_DATA_TBL));
                p += sizeof(LIGHT_DATA_TBL);
            }
            i++;
        }
    }
    return isLoaded;
}

cWorldLight::cWorldLight() {
    m_Flag = 0;
    m_pFogArea = 0;
    m_pObjArea = 0;
    for (int i = 0; i < LIGHT_1ROOM_SAVE_DATA::LIGHT_NUM; i++) {
        m_RoomData.m_pFog[i] = 0;
    }
}

void cWorldLight::roomInit() {
    LIGHT_AREA_TBL *pFogArea = 0;
    LIGHT_AREA_TBL *pObjArea = 0;
    LIGHT_1ROOM_SAVE_DATA *pData = 0;
    field_0x16194 = 0;
    field_0x1619c = 0;
    if (Sys.m_pRoomData) {
        pFogArea = (LIGHT_AREA_TBL *)SearchData(Sys.m_pRoomData, "FAR", 0);
        pObjArea = (LIGHT_AREA_TBL *)SearchData(Sys.m_pRoomData, "LAR", 0);
        for (int i = 0; i < LIGHT_1ROOM_SAVE_DATA::LIGHT_NUM; i++) {
            m_RoomData.m_pFog[i] = 0;
            if (m_RoomData.m_Light[i].m_pLight) {
                m_RoomData.m_Light[i].m_pLight = 0;
            }
        }
        pData = LightData_Load(&m_RoomData) ? &m_RoomData : 0;
    }
    if (pFogArea) {
        m_pFogArea = pFogArea;
    }
    if (pObjArea) {
        m_pObjArea = pObjArea;
    }
    m_NextNo = AREA_NONE;
    m_Flag = 0;
    if (pData) {
        for (u32 i = 0; i < sizeof(field_0x16171); i++) {
            field_0x16171[i] = i;
        }
    } else {
        m_ScrColor = cVec(1.0f, 1.0f, 1.0f);
        m_ObjColor = cVec(1.0f, 1.0f, 1.0f);
        m_AddColor = cVec(1.0f, 1.0f, 1.0f);
        m_BgR = 0x84;
        m_BgG = 0x7B;
        m_BgB = 0x5B;
        m_BgA = 0x80;
        Set_bg_mode(BG_MODE_COLOR, 0x84, 0x7B, 0x5B);
        m_R1 = 0xFF;
        m_G1 = 0xFF;
        m_B1 = 0xFF;
        m_A1 = 0x80;
        m_R2 = 0xFF;
        m_G2 = 0xFF;
        m_B2 = 0xFF;
        m_A2 = 0x80;
        m_R3 = 0xFF;
        m_G3 = 0xFF;
        m_B3 = 0xFF;
        m_A3 = 0x80;
        m_R5 = 0xFF;
        m_G5 = 0xFF;
        m_B5 = 0xFF;
        m_A5 = 0x80;
        m_Near1 = 100.0f;
        m_Far1 = 600.0f;
        m_Near4 = 100.0f;
        m_Far4 = 600.0f;
        m_Near2 = 100.0f;
        m_Far2 = 600.0f;
        m_Near3 = 100.0f;
        m_Far3 = 600.0f;
        m_Near5 = 100.0f;
        m_Far5 = 600.0f;
        clearLight();
        for (int i = 0; i < ANIM_NUM; i++) {
            m_Anim[i].m_AngTo = 0.0f;
            m_Anim[i].m_Ang = 0.0f;
            m_Anim[i].m_DarkTo = 0.0f;
            m_Anim[i].m_Dark = 0.0f;
            m_Anim[i].m_Turn = 0;
            m_Anim[i].field_0x11 = 0;
            m_Anim[i].m_Time = 0;
        }
        for (u8 num = LIGHT_1ROOM_SAVE_DATA::LIGHT_NUM; num != 0; num--) {
            m_RoomData.m_pFog[num - 1] = 0;
            saveCurrent(&m_RoomData.m_Light[num - 1], this);
        }
    }
    m_LightDir[0].set(-0.5f, -0.5f, -0.5f, 0.0f);
    m_LightDir[1].set(0.5f, 0.5f, 0.5f, 0.0f);
    m_LightDir[2].set(0.5f, -0.5f, 0.5f, 0.0f);
    m_LightColor[0].set(1.0f, 1.0f, 1.0f, 1.0f);
    m_LightColor[1].set(0.5f, 0.5f, 0.5f, 1.0f);
    m_LightColor[2].set(0.8f, 0.8f, 0.8f, 1.0f);
    m_FogNear = m_Near1;
    m_FogFar = m_Far1;
    m_FogR = m_R1;
    m_FogG = m_G1;
    m_FogB = m_B1;
    m_FogAreaNoLast = 0;
    field_0x16144[2] = 0xFF;
    field_0x16144[1] = 0xFF;
    field_0x16144[0] = 0xFF;
}

void cWorldLight::roomExit() {
    int i;
    memset(m_LightTbl, 0, sizeof(m_LightTbl));
    for (i = 0; i < LIGHT_NUM; i++) {
        m_LightTbl[i].m_Type = LIGHT_DATA_TBL::TYPE_NONE;
    }
    m_LightNum = 0;
    for (i = 0; i < LIGHT_1ROOM_SAVE_DATA::LIGHT_NUM; i++) {
        if (m_RoomData.m_Light[i].m_pLight) {
            RoomHeap.free(m_RoomData.m_Light[i].m_pLight);
            m_RoomData.m_Light[i].m_pLight = 0;
        }
        m_RoomData.m_pFog[i] = 0;
    }
    m_pObjArea = 0;
    m_pFogArea = 0;
}

/* GUESS: the name; the game only shows the code. min is in the range, max is not */
inline bool isLightId(int id, int min, int max) {
    bool isAbove = id >= min;
    return isAbove && id < max;
}

/* whether the light areas count for an object of this kind */
bool isLightObj(int id) {
    if (isLightId(id, OBJ_ID_PL, OBJ_ID_EM) || isLightId(id, OBJ_ID_EM, OBJ_ID_OM + 1) || isLightId(id, OBJ_ID_OM, OBJ_ID_EF + 1)) {
        return true;
    }
    if (isLightId(id, OBJ_ID_EF, OBJ_ID_EL + 1)) {
        return true;
    }
    return id == OBJ_ID_TEST_SET || id == OBJ_ID_DB;
}

/* GUESS: the name */
inline int lesser(const int &a, const int &b) { return a < b ? a : b; }

void cWorldLight::Move() {
    if (bitCk(Sys.m_StopFlag, cSys::STOP_LIGHT) || bitCk(Sys.m_StopFlag, 83)) {
        return;
    }
    int i;
    m_FogAreaNo = 0;
    if (m_pFogArea) {
        cPlBase *pPlayer = Getplayer();
        cVec pos;
        pos = pPlayer->getWorldTranslation();
        pos.y += 0.5f;
        for (i = 0; i < m_pFogArea->m_Num; i++) {
            if (m_pFogArea->m_Area[i].m_Area.HitCheck(pos) == true) {
                m_FogAreaNo = m_pFogArea->m_Area[i].m_No;
                break;
            }
        }
    }
    if (!(m_Flag & FLAG_CHANGE)) {
        LIGHT_FOG *pFog = getFog();
        f32 rate = 0.04f;
        f32 rateLast = 1.0f - rate;
        if (pFog == 0) {
            m_FogNear = m_FogNear * rateLast + m_Near1 * rate;
            m_FogFar = m_FogFar * rateLast + m_Far1 * rate;
            m_FogR = m_FogR * rateLast + m_R1 * rate;
            m_FogG = m_FogG * rateLast + m_G1 * rate;
            m_FogB = m_FogB * rateLast + m_B1 * rate;
        } else {
            m_FogNear = m_FogNear * rateLast + pFog->m_Near * rate;
            m_FogFar = m_FogFar * rateLast + pFog->m_Far * rate;
            m_FogR = m_FogR * rateLast + pFog->m_R * rate;
            m_FogG = m_FogG * rateLast + pFog->m_G * rate;
            m_FogB = m_FogB * rateLast + pFog->m_B * rate;
        }
    }
    field_0x16134[0] = 0;
    field_0x16134[1] = field_0x16134[2] = field_0x16134[3] = 0xFF;
    cVec pos;
    for (cObjBase **p = objbaseArray.begin(); p != objbaseArray.end(); p++) {
        if (!isLightObj((*p)->m_Id)) {
            continue;
        }
        if ((*p)->m_ModelFlag & cObj::MODEL_RELEASED) {
            continue;
        }
        if ((*p)->m_ModelFlag & cObj::MODEL_SUSPEND) {
            continue;
        }
        (*p)->m_ModelFlag |= cModel::MODEL_200000;
        if ((*p)->m_ModelFlag & 0x80000) {
            continue;
        }
        if (!g_SceAt.isDisp((*p)->m_Layer)) {
            continue;
        }
        pos = (*p)->getWorldTranslation();
        pos.y += 0.5f;
        (*p)->m_LightAreaNo = 0;
        if (m_pObjArea) {
            if (isIdInRange((*p)->m_Id, OBJ_ID_EF, OBJ_ID_EL)) {
                continue;
            }
            if ((*p)->m_BaseFlag & cObjBase::BASE_NO_LIGHT_AREA) {
                continue;
            }
            for (i = m_pObjArea->m_Num - 1; i >= 0; i--) {
                if (m_pObjArea->m_Area[i].m_Area.HitCheck(pos)) {
                    (*p)->m_LightAreaNo = m_pObjArea->m_Area[i].m_No;
                }
            }
        } else {
            (*p)->m_LightAreaNo = 0;
        }
    }
    Set_bg_mode(BG_MODE_COLOR, m_BgR, m_BgG, m_BgB);
    cWorldLight *pWork = &World_light_work;
    for (i = 0; i < LIGHT_NUM; i++) {
        if (pWork->m_LightTbl[i].m_Time) {
            pWork->m_LightTbl[i].m_Time--;
            if (pWork->m_LightTbl[i].m_Time == 0) {
                pWork->m_LightTbl[i] = pWork->m_LightTbl[pWork->m_LightNum - 1];
                pWork->m_LightTbl[pWork->m_LightNum - 1].m_Type = LIGHT_DATA_TBL::TYPE_NONE;
                pWork->m_LightNum--;
            }
        }
    }
    field_0x16144[0] = field_0x16134[1];
    field_0x16144[1] = field_0x16134[2];
    field_0x16144[2] = field_0x16134[3];
    if (m_Flag & FLAG_CHANGE) {
        if (m_ChangeTime) {
            m_ChangeRate = (f32)m_ChangeCount / m_ChangeTime;
            m_ChangeCount++;
        }
        changeColor(m_NextNo, m_ChangeRate);
        if (m_ChangeRate >= 1.0f) {
            m_ChangeRate = 1.0f;
            Light_curent_set(m_NextNo);
            cFilter_tag.setRoomFilter(m_NextNo);
            m_Flag &= ~FLAG_CHANGE;
        }
    }
    int num = lesser(getLightNum(), ANIM_NUM);
    for (int i = 0; i < num; i++) {
        LIGHT_DATA_TBL *pLight = getLight(i);
        LIGHT_ANIM *pAnim = getAnim(i);
        if (isFlag(pLight->m_Flag, LIGHT_DATA_TBL::FLAG_ANIM)) {
            switch (pLight->m_AnimType) {
            case LIGHT_DATA_TBL::ANIM_FLICKER:
                pAnim->m_Ang += (pAnim->m_AngTo - pAnim->m_Ang) * 0.05f;
                pAnim->m_Dark += (pAnim->m_DarkTo - pAnim->m_Dark) * 0.05f;
                pAnim->m_Time--;
                if (pAnim->m_Time == 0) {
                    pAnim->m_AngTo = F16toF32(pLight->m_AnimAng) + fRand1_1() * F16toF32(pLight->m_AnimAngRand);
                    pAnim->m_DarkTo = (pLight->m_AnimDark + fRand1_1() * pLight->m_AnimDarkRand) / 100.0f;
                    pAnim->m_Time = 20;
                }
                break;
            case LIGHT_DATA_TBL::ANIM_STEADY:
            default:
                pAnim->m_Ang = F16toF32(pLight->m_AnimAng);
                pAnim->m_Dark = pLight->m_AnimDark / 100.0f;
                break;
            }
            pAnim->m_Turn += (int)((DEG_TO_RAD(pAnim->m_Ang) - PI + PI) / (2.0f * PI) * 256.0f);
        }
    }
}

void cWorldLight::setLightMatrix(cModel *pModel, cMatrix &light, cMatrix &color, const cVec &pos, cVec &rate, u8 areaNo) {
    sceVu0NormalLightMatrix(light, m_LightDir[0].v, m_LightDir[1].v, m_LightDir[2].v);
    light.m[3] = rate.v;
    color.m[0] = m_LightColor[0].v;
    color.m[1] = m_LightColor[1].v;
    color.m[2] = m_LightColor[2].v;
    color.m[3] = m_ObjColor.v;
    vu0ClampMatrix(color, 1.0f);
}

void cWorldLight::setLightColor(cMatrix &light, cMatrix &color, const cVec &pos, const cVec &rate) {
    sceVu0FVECTOR v;
    light.m[3][3] = 1.0f;
    sceVu0MulVector(v, m_ScrColor.v, rate.v);
    color.m[3] = v;
}

/* a number below zero gives 0 */
static inline u32 toColor(f32 x) {
    return x < 0.0f ? 0 : ftoi(x);
}

void cWorldLight::getFogColor(cVec *pFog, u64 *pColor, f32 depth) {
    *pColor = (u64)toColor(m_FogR) | (u64)toColor(m_FogG) << 8 | (u64)toColor(m_FogB) << 16;
    f32 fog;
    if (depth > 0.0f) {
        fog = (m_FogNear / (m_FogFar - m_FogNear) + 1.0f - depth / (m_FogFar - m_FogNear)) * 255.0f;
    } else {
        fog = 255.0f;
    }
    if (fog < 0.0f) {
        fog = 0.0f;
    }
    if (fog > 255.0f) {
        fog = 255.0f;
    }
    pFog[1].w = fog;
}

void cWorldLight::getFogRate(cVec *pFog, u64 *pColor) {
    *pColor = (u64)toColor(m_FogR) | (u64)toColor(m_FogG) << 8 | (u64)toColor(m_FogB) << 16;
    pFog[0].w = (m_FogNear / (m_FogFar - m_FogNear) + 1.0f) * 255.0f;
    pFog[1].w = -255.0f / (m_FogFar - m_FogNear);
}

void cWorldLight::saveCurrent(ROOM_LIGHT_DATA *pRoom, cWorldLight *pWork) {
    pRoom->m_ScrColor = pWork->m_ScrColor;
    pRoom->m_ObjColor = pWork->m_ObjColor;
    copyColor(&pRoom->m_BgR, &pWork->m_BgR);
    copyColor(&pRoom->m_R1, &pWork->m_R1);
    copyColor(&pRoom->m_R2, &pWork->m_R2);
    copyColor(&pRoom->m_R3, &pWork->m_R3);
    pRoom->m_Near1 = pWork->m_Near1;
    pRoom->m_Far1 = pWork->m_Far1;
    pRoom->m_Near2 = pWork->m_Near2;
    pRoom->m_Far2 = pWork->m_Far2;
    pRoom->m_Near3 = pWork->m_Near3;
    pRoom->m_Far3 = pWork->m_Far3;
    copyColor(&pRoom->m_R4, &pWork->m_R4);
    pRoom->m_Near4 = pWork->m_Near4;
    pRoom->m_Far4 = pWork->m_Far4;
    copyColor(&pRoom->m_R5, &pWork->m_R5);
    pRoom->m_Near5 = pWork->m_Near5;
    pRoom->m_Far5 = pWork->m_Far5;
    pRoom->m_LightNum = pWork->m_LightNum;
    for (int i = 0; i < pRoom->m_LightNum; i++) {
        if (pRoom->m_pLight) {
            memcpy(&pRoom->m_pLight[i], pWork->m_LightTbl, sizeof(LIGHT_DATA_TBL));
        }
    }
}

ROOM_LIGHT_DATA *cWorldLight::Light_curent_set(u32 no) {
    cWorldLight *pWork = &World_light_work;
    ROOM_LIGHT_DATA *pRoom = &World_light_work.m_RoomData.m_Light[no];
    if (pRoom == 0) {
        return 0;
    }
    m_CurrentNo = no;
    pWork->m_ScrColor = pRoom->m_ScrColor;
    pWork->m_ObjColor = pRoom->m_ObjColor;
    copyColor(&pWork->m_BgR, &pRoom->m_BgR);
    copyColor(&pWork->m_R1, &pRoom->m_R1);
    copyColor(&pWork->m_R2, &pRoom->m_R2);
    copyColor(&pWork->m_R3, &pRoom->m_R3);
    pWork->m_Near1 = pRoom->m_Near1;
    pWork->m_Far1 = pRoom->m_Far1;
    pWork->m_Near2 = pRoom->m_Near2;
    pWork->m_Far2 = pRoom->m_Far2;
    pWork->m_Near3 = pRoom->m_Near3;
    pWork->m_Far3 = pRoom->m_Far3;
    copyColor(&pWork->m_R4, &pRoom->m_R4);
    pWork->m_Near4 = pRoom->m_Near4;
    pWork->m_Far4 = pRoom->m_Far4;
    copyColor(&pWork->m_R5, &pRoom->m_R5);
    pWork->m_Near5 = pRoom->m_Near5;
    pWork->m_Far5 = pRoom->m_Far5;
    if (pRoom->m_pLight == 0) {
        return pRoom;
    }
    int num = 0;
    LIGHT_DATA_TBL light;
    for (int i = 0; i < pWork->m_LightNum; i++) {
        if (pWork->m_LightTbl[i].m_Type != LIGHT_DATA_TBL::TYPE_NONE && pWork->m_LightTbl[i].m_DelCode != 0) {
            memcpy(&light, &pWork->m_LightTbl[i], sizeof(light));
            pWork->m_LightTbl[i].setType(LIGHT_DATA_TBL::TYPE_NONE);
            memcpy(&pWork->m_LightTbl[num], &light, sizeof(light));
            num++;
        }
    }
    pWork->m_LightNum = num;
    for (int i = 0; i < pRoom->m_LightNum; i++) {
        if (pRoom->m_pLight[i].m_Type == LIGHT_DATA_TBL::TYPE_NONE) {
            continue;
        }
        if (pRoom->m_pLight[i].m_Area[LIGHT_DATA_TBL::AREA_ALL]) {
            memcpy(&pWork->m_LightTbl[pWork->m_LightNum], &pRoom->m_pLight[i], sizeof(LIGHT_DATA_TBL));
            if (bitGet(&pWork->m_LightTbl[pWork->m_LightNum].m_Flag, LIGHT_DATA_TBL::BIT_OFFSET)) {
                pWork->m_LightTbl[pWork->m_LightNum].m_Pos.w = 1.0f;
                if ((u32)pWork->m_LightTbl[pWork->m_LightNum].m_Area[LIGHT_DATA_TBL::AREA_NO] > Getplayer()->getPartsNum()) {
                    pWork->m_LightTbl[pWork->m_LightNum].m_pObj = Getplayer()->getParts(0);
                } else {
                    pWork->m_LightTbl[pWork->m_LightNum].m_pObj = Getplayer()->getParts(pWork->m_LightTbl[pWork->m_LightNum].m_Area[LIGHT_DATA_TBL::AREA_NO]);
                }
            }
        } else {
            memcpy(&pWork->m_LightTbl[pWork->m_LightNum], &pRoom->m_pLight[i], sizeof(LIGHT_DATA_TBL));
        }
        pWork->m_LightNum++;
    }
    return pRoom;
}

ROOM_LIGHT_DATA *cWorldLight::Light_curent_set2(u32 no) {
    ROOM_LIGHT_DATA *pRoom = &World_light_work.m_RoomData.m_Light[no];
    cWorldLight *pWork = &World_light_work;
    if (pRoom->m_pLight == 0) {
        return 0;
    }
    int num = 0;
    LIGHT_DATA_TBL light;
    for (int i = 0; i < pWork->m_LightNum; i++) {
        if (pWork->m_LightTbl[i].m_Type != LIGHT_DATA_TBL::TYPE_NONE && pWork->m_LightTbl[i].m_DelCode != 0) {
            memcpy(&light, &pWork->m_LightTbl[i], sizeof(light));
            pWork->m_LightTbl[i].setType(LIGHT_DATA_TBL::TYPE_NONE);
            memcpy(&pWork->m_LightTbl[num], &light, sizeof(light));
            num++;
        }
    }
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_EVENT)) {
        return 0;
    }
    pWork->m_LightNum = num;
    for (int i = 0; i < pRoom->m_LightNum; i++) {
        if (pRoom->m_pLight[i].m_Type == LIGHT_DATA_TBL::TYPE_NONE) {
            continue;
        }
        if (pRoom->m_pLight[i].m_Area[LIGHT_DATA_TBL::AREA_ALL]) {
            memcpy(&pWork->m_LightTbl[pWork->m_LightNum], &pRoom->m_pLight[i], sizeof(LIGHT_DATA_TBL));
        } else {
            memcpy(&pWork->m_LightTbl[pWork->m_LightNum], &pRoom->m_pLight[i], sizeof(LIGHT_DATA_TBL));
        }
        pWork->m_LightNum++;
    }
    return pRoom;
}

ROOM_LIGHT_DATA *cWorldLight::setCurrentColor(u32 no) {
    cWorldLight *pWork = &World_light_work;
    ROOM_LIGHT_DATA *pRoom = &World_light_work.m_RoomData.m_Light[no];
    if (pRoom == 0) {
        return 0;
    }
    m_CurrentNo = no;
    pWork->m_ScrColor = pRoom->m_ScrColor;
    pWork->m_ObjColor = pRoom->m_ObjColor;
    copyColor(&pWork->m_BgR, &pRoom->m_BgR);
    copyColor(&pWork->m_R1, &pRoom->m_R1);
    copyColor(&pWork->m_R2, &pRoom->m_R2);
    copyColor(&pWork->m_R3, &pRoom->m_R3);
    pWork->m_Near1 = pRoom->m_Near1;
    pWork->m_Far1 = pRoom->m_Far1;
    pWork->m_Near2 = pRoom->m_Near2;
    pWork->m_Far2 = pRoom->m_Far2;
    pWork->m_Near3 = pRoom->m_Near3;
    pWork->m_Far3 = pRoom->m_Far3;
    copyColor(&pWork->m_R4, &pRoom->m_R4);
    pWork->m_Near4 = pRoom->m_Near4;
    pWork->m_Far4 = pRoom->m_Far4;
    copyColor(&pWork->m_R5, &pRoom->m_R5);
    pWork->m_Near5 = pRoom->m_Near5;
    pWork->m_Far5 = pRoom->m_Far5;
    if (pRoom->m_pLight == 0) {
        return pRoom;
    }
    int num = 0;
    LIGHT_DATA_TBL light;
    for (int i = 0; i < pWork->m_LightNum; i++) {
        if (pWork->m_LightTbl[i].m_Type != LIGHT_DATA_TBL::TYPE_NONE && pWork->m_LightTbl[i].m_DelCode != 0) {
            memcpy(&light, &pWork->m_LightTbl[i], sizeof(light));
            pWork->m_LightTbl[i].setType(LIGHT_DATA_TBL::TYPE_NONE);
            memcpy(&pWork->m_LightTbl[num], &light, sizeof(light));
            num++;
        }
    }
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_EVENT)) {
        return 0;
    }
    return pRoom;
}

void cWorldLight::changeColor(u32 no, f32 rate) {
    ROOM_LIGHT_DATA *pRoom = &World_light_work.m_RoomData.m_Light[no];
    cWorldLight *pWork = &World_light_work;
    pWork->m_ScrColor.x += (pRoom->m_ScrColor.x - pWork->m_ScrColor.x) * rate;
    pWork->m_ScrColor.y += (pRoom->m_ScrColor.y - pWork->m_ScrColor.y) * rate;
    pWork->m_ScrColor.z += (pRoom->m_ScrColor.z - pWork->m_ScrColor.z) * rate;
    pWork->m_ObjColor.x += (pRoom->m_ObjColor.x - pWork->m_ObjColor.x) * rate;
    pWork->m_ObjColor.y += (pRoom->m_ObjColor.y - pWork->m_ObjColor.y) * rate;
    pWork->m_ObjColor.z += (pRoom->m_ObjColor.z - pWork->m_ObjColor.z) * rate;
    pWork->m_AddColor.x += (pRoom->m_AddColor.x - pWork->m_AddColor.x) * rate;
    pWork->m_AddColor.y += (pRoom->m_AddColor.y - pWork->m_AddColor.y) * rate;
    pWork->m_AddColor.z += (pRoom->m_AddColor.z - pWork->m_AddColor.z) * rate;
    pWork->m_BgR += (int)((pRoom->m_BgR - pWork->m_BgR) * rate);
    pWork->m_BgG += (int)((pRoom->m_BgG - pWork->m_BgG) * rate);
    pWork->m_BgB += (int)((pRoom->m_BgB - pWork->m_BgB) * rate);
}

void cWorldLight::Gaibu_set_off() {
    m_Flag = 0;
    field_0x16170 = 30;
}

void cWorldLight::startChange(u32 no, s16 time) {
    if (m_Flag & FLAG_CHANGE) {
        return;
    }
    int frames = 0;
    if (!(bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_EVENT))) {
        frames = time;
    }
    m_NextNo = no;
    m_ChangeCount = 0;
    m_ChangeTime = frames;
    if (frames <= 0) {
        m_ChangeRate = 1.0f;
    } else {
        m_ChangeRate = 0.0f;
    }
    m_Flag |= FLAG_CHANGE;
    m_Flag &= ~FLAG_0x00000020;
}

LIGHT_FOG *cWorldLight::getFog() {
    int no = m_CurrentNo;
    if (m_Flag & FLAG_CHANGE) {
        no = m_NextNo;
    }
    if (m_RoomData.m_pFog[no] == 0 || m_pFogArea == 0 || m_RoomData.m_pFog[no]->m_Num == 0) {
        return 0;
    }
    if (m_FogAreaNo == 0) {
        m_FogAreaNoLast = 0;
        return 0;
    }
    if (m_FogAreaNoLast == m_FogAreaNo) {
        return &m_RoomData.m_pFog[no]->m_Fog[m_FogNo];
    }
    m_FogAreaNoLast = m_FogAreaNo;
    for (u32 i = 0; i < m_pFogArea->m_Num; i++) {
        if (m_FogAreaNo == m_pFogArea->m_Area[i].m_No) {
            for (u32 j = 0; j < m_RoomData.m_pFog[no]->m_Num; j++) {
                if (m_pFogArea->m_Area[i].m_No == m_RoomData.m_pFog[no]->m_Fog[j].m_AreaNo) {
                    m_FogNo = j;
                    return &m_RoomData.m_pFog[no]->m_Fog[j];
                }
            }
        }
    }
    return 0;
}

int cWorldLight::getLightNum() {
    return m_LightNum;
}

LIGHT_DATA_TBL *cWorldLight::getLight(int no) {
    return &m_LightTbl[no];
}

LIGHT_ANIM *cWorldLight::getAnim(int no) {
    if (no >= ANIM_NUM) {
        no = ANIM_NUM - 1;
    }
    return &m_Anim[no];
}

LIGHT_DATA_TBL *cWorldLight::Get_LightData2(u16 delCode, u32 obj) {
    LIGHT_DATA_TBL *pLight = 0;
    int i;
    for (i = 0; i < m_LightNum; i++) {
        pLight = &m_LightTbl[i];
        if ((u32)pLight->m_pObj == obj && pLight->m_DelCode == delCode) {
            break;
        }
    }
    return i == m_LightNum ? 0 : pLight;
}

int cWorldLight::Set_LightData(LIGHT_DATA_TBL *pLight) {
    if (pLight->m_DelCode == 0 || m_LightNum >= LIGHT_NUM) {
        return 0;
    }
    memcpy(&m_LightTbl[m_LightNum], pLight, sizeof(LIGHT_DATA_TBL));
    m_LightNum++;
    if (!bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SUB_SCR)) {
        Light_curent_set2(m_CurrentNo);
    }
    return 1;
}

void cWorldLight::Del_LightData(u16 delCode, u32 obj) {
    if (delCode == 0) {
        return;
    }
    for (int i = 0; i < LIGHT_NUM; i++) {
        if (m_LightTbl[i].m_Type != LIGHT_DATA_TBL::TYPE_NONE && m_LightTbl[i].m_DelCode == delCode && (u32)m_LightTbl[i].m_pObj == obj) {
            m_LightTbl[i].m_Type = LIGHT_DATA_TBL::TYPE_NONE;
            for (int j = i; j < LIGHT_NUM - 1 && m_LightTbl[j + 1].m_Type != LIGHT_DATA_TBL::TYPE_NONE; j++) {
                m_LightTbl[j] = m_LightTbl[j + 1];
                m_LightTbl[j + 1].m_Type = LIGHT_DATA_TBL::TYPE_NONE;
            }
            m_LightNum--;
        }
    }
}

f32 cWorldLight::getAreaRate(int no) {
    if (m_pObjArea == 0 || no == 0) {
        return 1.0f;
    }
    union {
        f32 f;
        u32 u;
    } rate; /* GUESS: the type; the game holds the rate like a whole number */
    rate.f = 1.0f;
    for (u32 i = 0; i < m_pObjArea->m_Num; i++) {
        if (m_pObjArea->m_Area[i].m_No == no) {
            rate.f = m_pObjArea->m_Area[i].m_Rate;
            break;
        }
    }
    return rate.f;
}

u16 cWorldLight::getFreeDelCode() {
    u16 code = 0xFFFF;
    do {
        int isFree = 1;
        for (int i = 0; i < m_LightNum; i++) {
            if (m_LightTbl[i].m_DelCode == code) {
                isFree = 0;
                break;
            }
        }
        if (isFree) {
            break;
        }
        code--;
    } while (code != 0);
    return code;
}

LIGHT_WORK &LIGHT_WORK::operator=(LIGHT_WORK &o) {
    m_BgR = o.m_BgR;
    m_BgG = o.m_BgG;
    m_BgB = o.m_BgB;
    m_BgA = o.m_BgA;
    m_R1 = o.m_R1;
    m_G1 = o.m_G1;
    m_B1 = o.m_B1;
    m_A1 = o.m_A1;
    m_R2 = o.m_R2;
    m_G2 = o.m_G2;
    m_B2 = o.m_B2;
    m_A2 = o.m_A2;
    m_R3 = o.m_R3;
    m_G3 = o.m_G3;
    m_B3 = o.m_B3;
    m_A3 = o.m_A3;
    m_Near1 = o.m_Near1;
    m_Far1 = o.m_Far1;
    m_Near2 = o.m_Near2;
    m_Far2 = o.m_Far2;
    m_Near3 = o.m_Near3;
    m_Far3 = o.m_Far3;
    m_ScrColor = o.m_ScrColor;
    m_ObjColor = o.m_ObjColor;
    m_AddColor = o.m_AddColor;
    m_R4 = o.m_R4;
    m_G4 = o.m_G4;
    m_B4 = o.m_B4;
    m_A4 = o.m_A4;
    m_Near4 = o.m_Near4;
    m_Far4 = o.m_Far4;
    m_R5 = o.m_R5;
    m_G5 = o.m_G5;
    m_B5 = o.m_B5;
    m_A5 = o.m_A5;
    m_Near5 = o.m_Near5;
    m_Far5 = o.m_Far5;
    m_LightNum = o.m_LightNum;
    m_LightTbl = o.m_LightTbl;
    m_Anim = o.m_Anim;
    field_0x7440 = o.field_0x7440;
    return *this;
}

void cWorldLight::setSubScrLight() {
    m_Save = *this;
    clearLight();
    m_ObjColor.set(0.45f, 0.45f, 0.45f);
    LIGHT_DATA_TBL light;
    light.m_pObj = 0;
    light.m_Time = 0;
    light.m_Type = 1;
    light.m_DelCode = 1;
    light.m_Pos.set(0.0f, 0.4f, 3.5f, 1.0f);
    light.m_Color.set(0.5f, 0.5f, 0.5f, 1.0f);
    light.m_AttenSq = 0.01f;
    light.m_Atten = 0.0f;
    light.m_PowerAdd = 0.0f;
    light.m_Area[LIGHT_DATA_TBL::AREA_NO] = 0;
    light.m_Area[LIGHT_DATA_TBL::AREA_ALL] = 1;
    light.m_Flag = LIGHT_DATA_TBL::FLAG_PL | LIGHT_DATA_TBL::FLAG_OFFSET | LIGHT_DATA_TBL::FLAG_AREA | LIGHT_DATA_TBL::FLAG_CAMERA;
    Set_LightData(&light);
}

void cWorldLight::resetSubScrLight() {
    *(LIGHT_WORK *)this = m_Save;
}

void cWorldLight::Init_SatanLight(cObj *pObj) {
    LIGHT_DATA_TBL light;

    light.m_pObj = pObj;
    light.m_Time = 0;
    light.m_Type = 1;
    light.m_DelCode = 1;
    light.m_Pos.set(-2.389968f, 1.700025f, 0.09998f, 1.0f);
    light.m_Color.set(0.08f, 0.07f, 0.08f, 1.0f);
    light.m_AttenSq = 0.0f;
    light.m_Atten = 0.8f;
    light.m_PowerAdd = 0.0f;
    light.m_Area[LIGHT_DATA_TBL::AREA_NO] = 0;
    light.m_Area[LIGHT_DATA_TBL::AREA_ALL] = 1;
    light.m_Flag = LIGHT_DATA_TBL::FLAG_OFFSET | LIGHT_DATA_TBL::FLAG_CAMERA | LIGHT_DATA_TBL::FLAG_PARTS;
    Set_LightData(&light);

    light.m_pObj = pObj;
    light.m_Time = 0;
    light.m_Type = 1;
    light.m_DelCode = 2;
    light.m_Pos.set(-1.000152f, -12.299838f, -12.899819f, 1.0f);
    light.m_Color.set(0.6f, 0.02f, 0.02f, 1.0f);
    light.m_AttenSq = 0.0f;
    light.m_Atten = 0.1f;
    light.m_PowerAdd = 0.0f;
    light.m_Area[LIGHT_DATA_TBL::AREA_NO] = 0;
    light.m_Area[LIGHT_DATA_TBL::AREA_ALL] = 1;
    light.m_Flag = LIGHT_DATA_TBL::FLAG_OFFSET | LIGHT_DATA_TBL::FLAG_PARTS;
    light.m_AnimType = LIGHT_DATA_TBL::ANIM_FLICKER;
    light.m_AnimDark = 30;
    light.m_AnimAng = 0x5100; /* 40.0f */
    light.m_AnimDarkRand = 50;
    light.m_AnimAngRand = 0x3667; /* 0.4f */
    light.m_Flag |= LIGHT_DATA_TBL::FLAG_ANIM;
    Set_LightData(&light);

    light.m_pObj = pObj;
    light.m_Time = 0;
    light.m_Type = 1;
    light.m_DelCode = 2;
    light.m_Pos.set(-21.199732f, -5.809957f, -6.899814f, 1.0f);
    light.m_Color.set(0.0f, 0.53f, 0.0f, 1.0f);
    light.m_AttenSq = 0.0f;
    light.m_Atten = 0.1f;
    light.m_PowerAdd = 0.0f;
    light.m_Area[LIGHT_DATA_TBL::AREA_NO] = 0;
    light.m_Area[LIGHT_DATA_TBL::AREA_ALL] = 1;
    light.m_Flag = LIGHT_DATA_TBL::FLAG_OFFSET | LIGHT_DATA_TBL::FLAG_PARTS;
    Set_LightData(&light);
}

/* The name of a file on the computer of the programmers. GUESS: known are only its texts */
inline void getHostPath(char *path, const char *name) {
    if (strncmp(name, "//Express5800/share", 19) == 0) {
        sprintf(path, "host0:%s", name);
    } else {
        sprintf(path, "host0:d:%s", name);
    }
}

/* Reads the lights of a room from the computer of the programmers -> the version of the file, -1: another file.
   GUESS: the game removed this function; known are only its texts, with the marks of the older versions */
int LightData_LoadHost(const char *name) {
    char path[256];
    char mark[4];

    getHostPath(path, name);
    int fd = sceOpen(path, SCE_RDONLY);
    if (fd < 0) {
        return -1;
    }
    sceRead(fd, mark, sizeof(mark));
    sceClose(fd);
    if (memcmp(mark, "LI33", sizeof(mark)) == 0) {
        return 33;
    }
    if (memcmp(mark, "LI32", sizeof(mark)) == 0) {
        return 32;
    }
    if (memcmp(mark, "LI31", sizeof(mark)) == 0) {
        return 31;
    }
    if (memcmp(mark, "LI30", sizeof(mark)) == 0) {
        return 30;
    }
    if (memcmp(mark, "LI", 2) == 0) {
        return 0;
    }
    return -1;
}
