#include "espWork.h"
#include <new>
#include <string.h>
#include "cCamera.h"
#include "cOtManager.h"
#include "cParts.h"
#include "dbEffErr.h"
#include "display.h"
#include "espPacket.h"
#include "esp01.h"
#include "esp02.h"
#include "esp03.h"
#include "esp04.h"
#include "esp05.h"
#include "esp06.h"
#include "esp07.h"
#include "esp08.h"
#include "esp15.h"
#include "esp16.h"
#include "esp18.h"
#include "esp19.h"
#include "esp20.h"
#include "esp21.h"
#include "esp22.h"
#include "esp24.h"
#include "esp25.h"
#include "esp26.h"
#include "esp29.h"
#include "esp30.h"
#include "esp31.h"
#include "esp32.h"
#include "esp33.h"
#include "esp35.h"
#include "esp36.h"
#include "esp37.h"
#include "esp38.h"
#include "fpu.h"
#include "gp.h"
#include "mtx.h"
#include "texture.h"

enum {
    /* a corner has to lie between them, 10 points from the edge of what the GS can draw on. GUESS: the names */
    GS_POS_MIN = 10 << 4,
    GS_POS_MAX = (0x1000 - 10) << 4,
    ESP_NUM = 0x400,
    ESP_SIZE = 0x400 /* the largest class of an effect has room in it */
};

struct ESP_BUF {
    u8 data[ESP_SIZE];
} __attribute__((aligned(16)));

/* the memory of all effects, and a bit for each: it is there; it is removed; it was removed one frame ago */
static ESP_BUF g_EspBuf[ESP_NUM];
static u32 g_EspUsed[ESP_NUM / 32];
static u32 g_EspKill[ESP_NUM / 32];
static u32 g_EspKillOld[ESP_NUM / 32];

int g_iObjCnt = 0;
int g_EspMaxZ = 1000000;
sceVu0FVECTOR g_EspCenter;
sceVu0FVECTOR g_EspOrigin;
sceVu0FVECTOR g_EspPlace[4];
sceVu0IVECTOR g_EspCorner[4];
u16 *g_pEspGifTag;
f32 g_EspCornerQ[4];

inline int getBit(int flag, int no) { return (flag >> no) & 1; }

inline espBase *getEsp(int no) { return (espBase *)&g_EspBuf[no]; }

template <class T>
T *createEsp(void *pBuf) {
    return new (pBuf) T;
}

static espBase *createEsp(int no, eEspId id);

inline int calcGs(int pos, int half) { return (pos - half) * 16; } /* a place on the screen for the GS */

/* the registers of a sprite in order, four bits for each: PRIM, TEX0, RGBAQ, two times UV and XYZ2 */
#define COPY_SPRITE_REGS 0x5353160

/* Copies the picture so far to addr, half as large: strips of 64 points. */
void addScreenCopy(eOtType type, u32 no, u32 addr) {
    u64 *p = (u64 *)Gp_alloc(0x3C0);
    if (!p) {
        return;
    }
    u64 *pTop = p;
    PUT_START(p, 4);
    PUT_REG(p, SCE_GS_SET_FRAME(addr >> 5, DISPLAY_W / 128, SCE_GS_PSMCT32, 0xFF000000), SCE_GS_FRAME_1);
    PUT_REG(p, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, 1), SCE_GS_ZBUF_1);
    PUT_REG(p, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS), SCE_GS_TEST_1);
    PUT_REG(p, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
    PUT(p, 0);
    PUT(p, VIF1_PAIR(VIF1_NOP, VIF1_DIRECT | DISPLAY_W / 64 * 6));
    int x;
    int u;
    for (u = 0, x = 0; u < DISPLAY_W; u += 64, x += 32) {
        u64 *pSprite = p;
        p += 10;
        pSprite[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_REGLIST, 7);
        pSprite[1] = COPY_SPRITE_REGS;
        pSprite[2] = SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST;
        pSprite[3] = SCE_GS_SET_TEX0(DISP_TEX_ADDR, 8, SCE_GS_PSMCT32, 9, 9, 1, 0, 0, 0, 0, 0, 1);
        pSprite[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, PACKET_Q_ONE);
        pSprite[6] = SCE_GS_SET_XYZ(calcGs((s16)x + 0x800, DISPLAY_W / 2), calcGs(0x800, DISPLAY_H / 2), 0xFFFF);
        pSprite[8] = SCE_GS_SET_XYZ(calcGs((s16)(x + 32) + 0x800, DISPLAY_W / 2), calcGs((s16)(DISPLAY_H / 2) + 0x800, DISPLAY_H / 2), 0xFFFF);
        pSprite[5] = SCE_GS_SET_UV((u16)u * 16 + 8, 4);
        pSprite[7] = SCE_GS_SET_UV((u16)(u + 64) * 16 + 8, (u16)DISPLAY_H * 16 + 4);
        u64 *pEnd = p;
        p += 2;
        pEnd[0] = SCE_GIF_SET_TAG(0, 1, 0, 0, SCE_GIF_REGLIST, 0);
        pEnd[1] = 0;
    }
    PUT_RESTORE(p);
    *(u16 *)pTop = (((int)p - (int)pTop) >> 4) - 1;
    OtManager.add(type, no, pTop, 0);
}

void InitEspWork() {
    memset(g_EspBuf, 0, sizeof(g_EspBuf));
    memset(g_EspUsed, 0, sizeof(g_EspUsed));
    memset(g_EspKill, 0, sizeof(g_EspKill));
    memset(g_EspKillOld, 0, sizeof(g_EspKillOld));
}

espWork *PullEsp(eEspId id) {
    for (int i = 0; i < ESP_NUM; i++) {
        if (!bitCkTop(g_EspUsed, i)) {
            memset(&g_EspBuf[i], 0, ESP_SIZE);
            espBase *pEsp = createEsp(i, id);
            if (pEsp == 0) {
                return 0;
            }
            bitOnTop(g_EspUsed, i);
            bitOffTop(g_EspKill, i);
            bitOffTop(g_EspKillOld, i);
            return pEsp;
        }
    }
    return 0;
}

espWork *PullEspLast(eEspId id) {
    for (int i = ESP_NUM - 1; i >= 0; i--) {
        if (!bitCkTop(g_EspUsed, i)) {
            memset(&g_EspBuf[i], 0, ESP_SIZE);
            espBase *pEsp = createEsp(i, id);
            if (pEsp == 0) {
                continue;
            }
            bitOnTop(g_EspUsed, i);
            bitOffTop(g_EspKill, i);
            bitOffTop(g_EspKillOld, i);
            return pEsp;
        }
    }
    return 0;
}

/* the constructor of its class at a place of the buffer; 0: there is no such effect */
static espBase *createEsp(int no, eEspId id) {
    espBase *pEsp;
    switch (id) {
    case 0:
        pEsp = createEsp<espBase>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 1:
        pEsp = createEsp<esp01>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 2:
        pEsp = createEsp<esp02>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 3:
        pEsp = createEsp<esp03>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 4:
        pEsp = createEsp<esp04>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 5:
        pEsp = createEsp<esp05>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 6:
        pEsp = createEsp<esp06>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 7:
        pEsp = createEsp<esp07>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 8:
        pEsp = createEsp<esp08>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 9:
        pEsp = createEsp<esp09>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 15:
        pEsp = createEsp<esp15>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 16:
        pEsp = createEsp<esp16>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 18:
        pEsp = createEsp<esp18>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 19:
        pEsp = createEsp<esp19>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 20:
        pEsp = createEsp<esp20>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 21:
        pEsp = createEsp<esp21>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 22:
        pEsp = createEsp<esp22>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 24:
        pEsp = createEsp<esp24>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 25:
        pEsp = createEsp<esp25>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 26:
        pEsp = createEsp<esp26>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 29:
        pEsp = createEsp<esp29>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 30:
        pEsp = createEsp<esp30>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 31:
        pEsp = createEsp<esp31>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 32:
        pEsp = createEsp<esp32>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 33:
        pEsp = createEsp<esp33>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 35:
        pEsp = createEsp<esp35>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 36:
        pEsp = createEsp<esp36>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 37:
        pEsp = createEsp<esp37>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    case 38:
        pEsp = createEsp<esp38>(&g_EspBuf[no]);
        pEsp->m_EspId = id;
        return pEsp;
    }
    return 0;
}

void PushEsp(espWork *pEsp) {
    u32 no = ((u32)pEsp - (u32)g_EspBuf) / ESP_SIZE;
    bitOnTop(g_EspKill, no);
}

bool isEspUsed(espWork *pEsp) {
    u32 no = ((u32)pEsp - (u32)g_EspBuf) / ESP_SIZE;
    if (no >= ESP_NUM || !bitCkTop(g_EspUsed, no)) {
        return false;
    }
    if (bitCkTop(g_EspKill, no)) {
        return false;
    }
    return !bitCkTop(g_EspKillOld, no);
}

void MoveEsp() {
    if (!bitCkTop(Sys.m_Flag5e4, cSys::NO5E4_EVENT) && !flagTest(Sys.m_Flag5e4[0], cSys::FLAG5E4_SOFT_EVENT)) {
        EspSys.checkArea();
    } else if (bitCkTop(Sys.m_Flag5e4, cSys::NO5E4_EFFECT_MOVE)) {
        EspSys.checkArea();
    }
    int count = 0;
    EspVecPool.update();
    bool isStop = bitCkTop(Sys.m_Flag5e4, cSys::NO5E4_EFFECT_STOP);
    for (int i = 0; i < ESP_NUM; i++) {
        if (bitCkTop(g_EspUsed, i)) {
            espBase *pEsp = getEsp(i);
            if (bitCkTop(g_EspKillOld, i)) {
                pEsp->~espBase();
                bitOffTop(g_EspUsed, i);
            } else if (bitCkTop(g_EspKill, i)) {
                bitOnTop(g_EspKillOld, i);
            } else {
                if (pEsp->m_pObj && (pEsp->m_pObj->m_ModelFlag & cObj::MODEL_SUSPEND)) {
                    continue;
                }
                bool isObjMoving = false;
                if (isStop) {
                    if (pEsp->m_pObj) {
                        isObjMoving = isFlagClear(pEsp->m_pObj->m_ModelFlag, cObj::MODEL_SUSPEND);
                    }
                    if (!(pEsp->m_ParamFlag & tagEFF_PARAM::FLAG_EVENT)) {
                        if (!getBit(pEsp->m_ParamFlag, tagEFF_PARAM::BIT_NO_SPEED_RATE)) {
                            if (!isObjMoving) {
                                continue;
                            }
                        } else if (!bitCkTop(Sys.m_Flag5e4, cSys::NO5E4_EFFECT_MOVE)) {
                            continue;
                        }
                    }
                }
                count++;
                pEsp->Move();
            }
        }
    }
    g_iObjCnt = count;
}

void TransEsp() {
    bool isStop = bitCkTop(Sys.m_Flag5e4, cSys::NO5E4_EFFECT_STOP);
    if (stopCk(cSys::NOSTOP2_EFFECT) || bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_EFFECT)) {
        return;
    }
    for (int i = 0; i < ESP_NUM; i++) {
        if (bitCkTop(g_EspUsed, i) && !bitCkTop(g_EspKill, i) && !bitCkTop(g_EspKillOld, i)) {
            espBase *pEsp = getEsp(i);
            if (pEsp->m_pObj && (pEsp->m_pObj->m_ModelFlag & cObj::MODEL_SUSPEND)) {
                continue;
            }
            bool isObjMoving = false;
            if (pEsp->m_pObj && !(pEsp->m_pObj->m_ModelFlag & cObj::MODEL_SUSPEND)) {
                isObjMoving = true;
            }
            if (isStop && !(pEsp->m_ParamFlag & tagEFF_PARAM::FLAG_EVENT)) {
                if (!getBit(pEsp->m_ParamFlag, tagEFF_PARAM::BIT_NO_SPEED_RATE)) {
                    if (!isObjMoving) {
                        continue;
                    }
                } else if (!bitCkTop(Sys.m_Flag5e4, cSys::NO5E4_EFFECT_MOVE)) {
                    continue;
                }
            }
            pEsp->Trans();
        }
    }
}

void KillEventEsp() {
    for (int i = 0; i < ESP_NUM; i++) {
        if (bitCkTop(g_EspUsed, i) && !bitCkTop(g_EspKill, i) && !bitCkTop(g_EspKillOld, i)) {
            espBase *pEsp = getEsp(i);
            if ((pEsp->m_ParamFlag & tagEFF_PARAM::FLAG_EVENT) && pEsp->m_DataType != eEffDataType_Em7f) {
                pEsp->kill();
            }
        }
    }
}

void KillEspOf(cObj *pOwner, int ownerId) {
    for (int i = 0; i < ESP_NUM; i++) {
        if (bitCkTop(g_EspUsed, i) && !bitCkTop(g_EspKill, i) && !bitCkTop(g_EspKillOld, i)) {
            espBase *pEsp = getEsp(i);
            if (pEsp->m_OwnerId == ownerId && pEsp->m_pOwner == pOwner) {
                pEsp->killOf(pOwner, ownerId);
            }
        }
    }
}

void KillEspOfType(eEffDataType type) {
    for (int i = 0; i < ESP_NUM; i++) {
        if (bitCkTop(g_EspUsed, i) && !bitCkTop(g_EspKill, i) && !bitCkTop(g_EspKillOld, i)) {
            espBase *pEsp = getEsp(i);
            if (pEsp->m_DataType == type) {
                pEsp->kill();
            }
        }
    }
}

void KillEspOfFlag(int flag) {
    for (int i = 0; i < ESP_NUM; i++) {
        if (bitCkTop(g_EspUsed, i) && !bitCkTop(g_EspKill, i) && !bitCkTop(g_EspKillOld, i)) {
            espBase *pEsp = getEsp(i);
            if ((pEsp->m_ParamFlag & flag)) {
                pEsp->kill();
            }
        }
    }
}

void KillEsp(eEffDataType type, eEffId id) {
    for (int i = 0; i < ESP_NUM; i++) {
        if (bitCkTop(g_EspUsed, i) && !bitCkTop(g_EspKill, i) && !bitCkTop(g_EspKillOld, i)) {
            espBase *pEsp = getEsp(i);
            if (pEsp->m_DataType == type && pEsp->m_EffId == id) {
                pEsp->kill();
            }
        }
    }
}

void EspAllKill() {
    for (int i = 0; i < ESP_NUM; i++) {
        if (bitCkTop(g_EspUsed, i) && !bitCkTop(g_EspKill, i) && !bitCkTop(g_EspKillOld, i)) {
            getEsp(i)->kill();
        }
    }
}

void VanishEspOf(cObj *pOwner, int ownerId, u8 frame) {
    for (int i = 0; i < ESP_NUM; i++) {
        if (bitCkTop(g_EspUsed, i) && !bitCkTop(g_EspKill, i) && !bitCkTop(g_EspKillOld, i)) {
            espBase *pEsp = getEsp(i);
            if (pEsp->m_OwnerId == ownerId && pEsp->m_pOwner == pOwner) {
                pEsp->vanish(frame);
            }
        }
    }
}

void VanishEsp(eEffDataType type, eEffId id, u8 frame, int isOthers) {
    for (int i = 0; i < ESP_NUM; i++) {
        if (bitCkTop(g_EspUsed, i) && !bitCkTop(g_EspKill, i) && !bitCkTop(g_EspKillOld, i)) {
            espBase *pEsp = getEsp(i);
            if ((isOthers == 0 && pEsp->m_DataType == type && pEsp->m_EffId == id) || (isOthers == 1 && !(pEsp->m_DataType == type && pEsp->m_EffId == id))) {
                pEsp->vanish(frame);
            }
        }
    }
}

espBase::espBase()
    : m_Color(1.0f, 1.0f, 1.0f, 1.0f), m_BaseColor(1.0f, 1.0f, 1.0f, 1.0f), m_WidthRate(1.0f), m_PatNum(-1), field_0x23e(1), m_PicFrame(1), m_PicCnt(1.0f),
      m_PatCols(1), m_PatRows(1) {
    m_Flag |= FLAG_PIC;
    m_Flag |= FLAG_PIC_LOOP;
    m_OrbitStep.x = 0.0f;
    m_OrbitStep.y = 0.0f;
    m_OrbitStep.z = 0.0f;
    m_OrbitPos.x = 0.0f;
    m_OrbitPos.y = 0.0f;
    m_OrbitPos.z = 0.0f;
    field_0x2a1 = 0;
    m_PicNum = 0;
    m_FarFade = 0;
}

espWork::espWork()
    : cNode(0, 0) {
}

espWork::~espWork() {
}

int espWork::setup(tagEFF_PARAM *) {
    return 0;
}

void espWork::Move() {
}

void espWork::update() {
}

void espWork::Trans() {
}

espBase::~espBase() {
}

void espWork::kill() {
    leave(getParent());
    PushEsp(this);
}

void espBase::Move() {
    if (!(m_Flag & FLAG_STOP)) {
        update();
    }
}

int espBase::setup(tagEFF_PARAM *) {
    return 1;
}

void espBase::update() {
    if (getParent() && m_pObj && (m_pObj->m_ModelFlag & cObj::MODEL_RELEASED)) {
        kill();
    }
    step();
    if (m_pEst->m_Flag2 & EST_DATA::FLAG2_ONLY_IN_AREA) {
        if (EspSys.m_IsInArea == 0) {
            m_Flag |= FLAG_HIDE;
        } else {
            m_Flag &= ~FLAG_HIDE;
        }
    }
    if (m_pEst->m_Flag2 & EST_DATA::FLAG2_NOT_IN_AREA) {
        if (EspSys.m_IsInArea != 0) {
            m_Flag |= FLAG_HIDE;
        } else {
            m_Flag &= ~FLAG_HIDE;
        }
    }
}

void espBase::step() {
    if (ESP_IS_SCALED) {
        addFrameRate(&m_FrameCnt);
    } else {
        m_FrameCnt += 1.0f;
    }
    m_Frame = (u16)m_FrameCnt;
    if (m_EndFrame && m_Frame >= m_EndFrame) {
        kill();
        return;
    }
    if (stepVanish() || stepPattern() || stepColor()) {
        return;
    }
    stepPic();
    stepScale();
    stepRot();
    stepPos();
    if (!ESP_IS_SCALED || m_OldPatNo != m_PatNo) {
        m_Speed[0] += m_Accel[0];
        m_Speed[1] += m_Accel[1];
        m_Speed[2] += m_Accel[2];
    }
    stepSpeed();
    leaveParent();
    m_OldPatNo = m_PatNo;
}

int espBase::stepColor() {
    switch (m_ColorType) {
    case COLOR_TYPE_KEY:
        if (getPatNum() < 0) {
            return 0;
        }
        m_Color = getKeyColor(m_PatCnt);
        m_Color.a = getKeyAlpha(m_PatCnt);
        if (m_ColorFlag & COLOR_FLAG_TINT) {
            m_Color.r *= m_Tint[0] * (1.0f / 255.0f);
            m_Color.g *= m_Tint[1] * (1.0f / 255.0f);
            m_Color.b *= m_Tint[2] * (1.0f / 255.0f);
            m_Color.a *= m_Tint[3] * (1.0f / 255.0f);
        }
        break;
    case COLOR_TYPE_FADE:
        if (m_PatNo > m_pEst->m_FadeStart) {
            if (m_PatNo < m_pEst->m_FadeStart + m_pEst->m_FadeStay) {
                return 0;
            }
            if (ESP_IS_SCALED) {
                m_Color.r -= m_ColorFade.sub[0] * (EspSys.m_SpeedRate * Sys.m_SpeedRate);
                m_Color.g -= m_ColorFade.sub[1] * (EspSys.m_SpeedRate * Sys.m_SpeedRate);
                m_Color.b -= m_ColorFade.sub[2] * (EspSys.m_SpeedRate * Sys.m_SpeedRate);
                m_Color.a -= m_ColorFade.sub[3] * (EspSys.m_SpeedRate * Sys.m_SpeedRate);
            } else {
                m_Color.r *= m_ColorFade.keep[0];
                m_Color.g *= m_ColorFade.keep[1];
                m_Color.b *= m_ColorFade.keep[2];
                m_Color.a *= m_ColorFade.keep[3];
            }
            if (m_Color.r > 1.0f) {
                m_Color.r = 1.0f;
            }
            if (m_Color.g > 1.0f) {
                m_Color.g = 1.0f;
            }
            if (m_Color.b > 1.0f) {
                m_Color.b = 1.0f;
            }
            if (m_Color.a > 1.0f) {
                m_Color.a = 1.0f;
            }
            if (m_Color.a < 0.005f) {
                kill();
                return 1;
            }
            if (!(m_pEst->m_Flag2 & EST_DATA::FLAG2_OWN_SPEED)) {
                ESP_COLOR next(m_Color.r * m_ColorFade.keep[0], m_Color.g * m_ColorFade.keep[1], m_Color.b * m_ColorFade.keep[2], m_Color.a * m_ColorFade.keep[3]);
                m_ColorFade.sub[0] = m_Color.r - next.r;
                m_ColorFade.sub[1] = m_Color.g - next.g;
                m_ColorFade.sub[2] = m_Color.b - next.b;
                m_ColorFade.sub[3] = m_Color.a - next.a;
            }
            return 0;
        }
        if (m_pEst->m_FadeStart) {
            f32 rate = m_PatCnt / m_pEst->m_FadeStart;
            if (rate > 1.0f) {
                rate = 1.0f;
            }
            m_Color.a = m_ColorFade.color[3] * rate;
        } else {
            return 0;
        }
        break;
    default:
        printEffErr(this, "ESP_ID[%d] : m_col_type[%d] invalid.", m_EspId, m_ColorType);
        break;
    }
    return 0;
}

int espBase::stepPattern() {
    if (m_PatNum <= 0) {
        if (ESP_IS_SCALED) {
            addFrameRate(&m_PatCnt);
        } else {
            m_PatCnt += 1.0f;
        }
        m_PatNo = (int)m_PatCnt;
        return 0;
    }
    if (m_PatNo >= m_PatNum) {
        if (m_Flag & FLAG_STAY_PAT) {
            if (m_Flag & FLAG_LOOP_PAT) {
                m_PatNo = 0;
            } else {
                m_PatNo = m_PatNum;
            }
        } else {
            kill();
            return 1;
        }
    }
    if (ESP_IS_SCALED) {
        addFrameRate(&m_PatCnt);
    } else {
        m_PatCnt += 1.0f;
    }
    m_PatNo = (int)m_PatCnt;
    return 0;
}

int espBase::stepVanish() {
    if (m_VanishFrame == 0) {
        return 0;
    }
    if (ESP_IS_SCALED) {
        addFrameRate(&m_VanishTimer);
    } else {
        m_VanishTimer += 1.0f;
    }
    m_VanishCnt = (int)m_VanishTimer;
    if (m_VanishCnt >= m_VanishFrame) {
        kill();
        return 1;
    }
    return 0;
}

void espBase::leaveParent() {
    if (getParent() && m_DetachFrame >= 0 && m_DetachFrame - m_PatNo <= 0) {
        m_DetachFrame = 0;
        cVec rot = getLocalRotation();
        if (!(m_Flag & FLAG_DETACHED_POS)) {
            if (m_Flag & FLAG_DETACHED) {
                return;
            }
            m_Flag |= FLAG_DETACHED;
            cVec speed(m_Speed[0], m_Speed[1], m_Speed[2]);
            cMatrix mtx;
            MtxCopy(mtx, getParent()->getWorldMatrix());
            MtxSetTrans(mtx, cVec());
            sceVu0ApplyMatrix(speed, mtx, speed);
            m_Speed[0] = speed.x;
            m_Speed[1] = speed.y;
            m_Speed[2] = speed.z;
            if (m_SpeedType == SPEED_TYPE_AXIS) {
                cVec accel(m_Accel[0], m_Accel[1], m_Accel[2]);
                sceVu0ApplyMatrix(accel, mtx, accel);
                m_Accel[0] = accel.x;
                m_Accel[1] = accel.y;
                m_Accel[2] = accel.z;
            }
        }
        if (getParent() && !(m_Flag & FLAG_KEEP_ROT)) {
            rot = getWorldRotation();
        }
        setParent(0);
        setLocalRotation(rot);
    }
}

void espBase::detach() {
    if (getParent()) {
        m_DetachFrame = 0;
        if (!(m_Flag & FLAG_DETACHED_POS)) {
            if (m_Flag & FLAG_DETACHED) {
                return;
            }
            m_Flag |= FLAG_DETACHED;
            cVec speed(m_Speed[0], m_Speed[1], m_Speed[2]);
            cMatrix mtx;
            MtxCopy(mtx, getParent()->getWorldMatrix());
            MtxSetTrans(mtx, cVec());
            sceVu0ApplyMatrix(speed, mtx, speed);
            m_Speed[0] = speed.x;
            m_Speed[1] = speed.y;
            m_Speed[2] = speed.z;
            if (m_SpeedType == SPEED_TYPE_AXIS) {
                cVec accel(m_Accel[0], m_Accel[1], m_Accel[2]);
                sceVu0ApplyMatrix(accel, mtx, accel);
                m_Accel[0] = accel.x;
                m_Accel[1] = accel.y;
                m_Accel[2] = accel.z;
            }
        }
        cVec rot = getLocalRotation();
        if (getParent() && !(m_Flag & FLAG_KEEP_ROT)) {
            rot = getWorldRotation();
        }
        setLocalRotation(rot);
        cVec pos = getWorldTranslation();
        int no = m_pEst->m_PartsNo;
        if (no < m_pObj->getPartsNum()) {
            cParts *pParts = no == EST_DATA::PARTS_OBJ_PARENT ? m_pObj : m_pObj->getParts(no);
            cMatrix inv;
            MtxInvertRigid(inv, pParts->m_Mtx);
            sceVu0ApplyMatrix(pos, inv, pos);
            setLocalTranslation(pos);
        }
    }
}

void espBase::stepPic() {
    if (!(m_Flag & FLAG_PIC)) {
        return;
    }
    if (ESP_IS_SCALED) {
        addFrameRate(&m_PicCnt);
    } else {
        m_PicCnt += 1.0f;
    }
    if ((s8)(int)m_PicCnt >= m_PicFrame) {
        m_PicCnt = 0.0f;
        m_PatPicNo++;
        if (m_PatPicNo >= m_PicNum) {
            if (m_Flag & FLAG_PIC_LOOP) {
                m_PatPicNo = 0;
            } else {
                m_PatPicNo--;
            }
        }
    }
}

void espBase::stepScale() {
    cVec scale = getLocalScale();
    if (m_ScaleType == SCALE_TYPE_KEY || (m_Flag & FLAG_SCALE_KEY)) {
        f32 rate = getKeyScale();
        scale.x = m_ScaleKey.x * rate;
        scale.y = m_ScaleKey.y * rate;
        if (isFlagOn(m_pEst->m_Flag, EST_DATA::FLAG_SQUARE)) {
            scale.y = scale.x;
        }
    } else if (m_ScaleType == SCALE_TYPE_ADD) {
        if (ESP_IS_SCALED) {
            f32 rate = EspSys.m_SpeedRate * Sys.m_SpeedRate;
            scale.x += m_ScaleAdd[0].add * rate;
            scale.y += m_ScaleAdd[1].add * rate;
        } else {
            scale.x += m_ScaleAdd[0].add;
            scale.y += m_ScaleAdd[1].add;
        }
        if (m_ScaleAdd[0].limit != 0.0f) {
            if (m_ScaleAdd[0].add > 0.0f) {
                if (scale.x > m_ScaleAdd[0].limit) {
                    scale.x = m_ScaleAdd[0].limit;
                }
            } else if (m_ScaleAdd[0].add < 0.0f) {
                if (scale.x < m_ScaleAdd[0].limit) {
                    scale.x = m_ScaleAdd[0].limit;
                }
            }
        }
        if (m_ScaleAdd[1].limit != 0.0f) {
            if (m_ScaleAdd[1].add > 0.0f) {
                if (scale.y > m_ScaleAdd[1].limit) {
                    scale.y = m_ScaleAdd[1].limit;
                }
            } else if (m_ScaleAdd[1].add < 0.0f) {
                if (scale.y < m_ScaleAdd[1].limit) {
                    scale.y = m_ScaleAdd[1].limit;
                }
            }
        }
        if (isFlagOn(m_pEst->m_Flag, EST_DATA::FLAG_SQUARE)) {
            scale.y = scale.x;
        }
    } else if (m_ScaleType == SCALE_TYPE_SWING) {
        if (ESP_IS_SCALED && m_PatNo == m_OldPatNo) {
            return;
        }
        m_ScaleSwing.scale[0] += m_ScaleSwing.add[0];
        m_ScaleSwing.add[0] *= m_ScaleSwing.addKeep[0];
        scale.x = m_ScaleSwing.scale[0];
        scale.y = m_ScaleSwing.scale[1];
        if (m_ScaleSwing.swingSpeed[0]) {
            m_ScaleSwing.swingAng[0] += m_ScaleSwing.swingSpeed[0];
            if (m_ScaleSwing.swingAng[0] > 0x400) {
                m_ScaleSwing.swingAng[0] -= 0x800;
            }
            if (m_ScaleSwing.swingAng[0] < -0x400) {
                m_ScaleSwing.swingAng[0] += 0x800;
            }
            scale.x += m_ScaleSwing.swing[0] * 0.01f * capVu0Sin(m_ScaleSwing.swingAng[0] * (PI / 1024.0f));
        }
        if (isFlagOn(m_pEst->m_Flag, EST_DATA::FLAG_SQUARE)) {
            scale.y = scale.x;
        } else {
            m_ScaleSwing.scale[1] += m_ScaleSwing.add[1];
            m_ScaleSwing.add[1] *= m_ScaleSwing.addKeep[1];
            if (m_ScaleSwing.swingSpeed[1]) {
                m_ScaleSwing.swingAng[1] += m_ScaleSwing.swingSpeed[1];
                if (m_ScaleSwing.swingAng[1] > 0x400) {
                    m_ScaleSwing.swingAng[1] -= 0x800;
                }
                if (m_ScaleSwing.swingAng[1] < -0x400) {
                    m_ScaleSwing.swingAng[1] += 0x800;
                }
                scale.y += m_ScaleSwing.swing[1] * 0.01f * capVu0Sin(m_ScaleSwing.swingAng[1] * (PI / 1024.0f));
            }
        }
    }
    setLocalScale(scale);
}

void espBase::stepRot() {
    cVec rot = getLocalRotation();
    cVec speed(m_RotSpeed[0], m_RotSpeed[1], m_RotSpeed[2]);
    scaleSpeed(speed);
    capVu0AddVectorXYZ(rot, rot, speed);
    Adjust_theta_vec(rot);
    setLocalRotation(rot);
}

void espBase::stepPos() {
    cVec speed(m_Speed[0], m_Speed[1], m_Speed[2]);
    cVec pos = getLocalTranslation();
    cVec now;
    cVec next;
    if (ESP_IS_SCALED) {
        sceVu0ScaleVector(speed, speed, EspSys.m_SpeedRate * Sys.m_SpeedRate);
    }
    pos += speed;
    if (m_pEst->m_Flag2 & EST_DATA::FLAG2_ORBIT) {
        if (ESP_IS_SCALED && m_PatNo == m_OldPatNo) {
            f32 rate = EspSys.m_SpeedRate * Sys.m_SpeedRate;
            pos += m_OrbitStep * rate;
            m_OrbitPos += m_OrbitStep * rate;
            setLocalTranslation(pos);
            return;
        }
        if (!(m_pEst->m_Flag2 & EST_DATA::FLAG2_ORBIT_DRIFT)) {
            pos -= m_OrbitPos;
            pos.x -= m_pEst->m_OrbitSize[0] * capVu0Sin(m_OrbitAng[0]) * m_OrbitScale;
            pos.y -= m_pEst->m_OrbitSize[1] * capVu0Cos(m_OrbitAng[1]) * m_OrbitScale;
            pos.z -= m_pEst->m_OrbitSize[2] * capVu0Cos(m_OrbitAng[2]) * m_OrbitScale;
        }
        m_OrbitPos.set(0.0f, 0.0f, 0.0f);
        if (!(m_pEst->m_Flag2 & EST_DATA::FLAG2_OWN_SPEED)) {
            m_OrbitScale += m_pEst->m_OrbitAdd * 0.001f;
            m_OrbitScale *= m_pEst->m_OrbitGrow * 0.001f + 1.0f;
            m_OrbitSpeedRate *= m_pEst->m_OrbitSpeedGrow * 0.001f + 1.0f;
            m_OrbitAng[0] += m_pEst->m_OrbitSpeed[0] * m_OrbitSpeedRate;
            m_OrbitAng[1] += m_pEst->m_OrbitSpeed[1] * m_OrbitSpeedRate;
            m_OrbitAng[2] += m_pEst->m_OrbitSpeed[2] * m_OrbitSpeedRate;
            m_OrbitAng[0] = Adjust_theta(m_OrbitAng[0]);
            m_OrbitAng[1] = Adjust_theta(m_OrbitAng[1]);
            m_OrbitAng[2] = Adjust_theta(m_OrbitAng[2]);
            now.x = m_pEst->m_OrbitSize[0] * capVu0Sin(m_OrbitAng[0]) * m_OrbitScale;
            now.y = m_pEst->m_OrbitSize[1] * capVu0Cos(m_OrbitAng[1]) * m_OrbitScale;
            now.z = m_pEst->m_OrbitSize[2] * capVu0Cos(m_OrbitAng[2]) * m_OrbitScale;
            f32 scale = m_OrbitScale;
            f32 speedRate = m_OrbitSpeedRate;
            f32 angX = m_OrbitAng[0];
            f32 angY = m_OrbitAng[1];
            f32 angZ = m_OrbitAng[2];
            scale += m_pEst->m_OrbitAdd * 0.001f;
            scale *= m_pEst->m_OrbitGrow * 0.001f + 1.0f;
            speedRate *= m_pEst->m_OrbitSpeedGrow * 0.001f + 1.0f;
            angX += m_pEst->m_OrbitSpeed[0] * speedRate;
            angY += m_pEst->m_OrbitSpeed[1] * speedRate;
            angZ += m_pEst->m_OrbitSpeed[2] * speedRate;
            angX = Adjust_theta(angX);
            angY = Adjust_theta(angY);
            angZ = Adjust_theta(angZ);
            next.x = m_pEst->m_OrbitSize[0] * capVu0Sin(angX) * scale;
            next.y = m_pEst->m_OrbitSize[1] * capVu0Cos(angY) * scale;
            next.z = m_pEst->m_OrbitSize[2] * capVu0Cos(angZ) * scale;
            m_OrbitStep = next - now;
            pos += now;
        } else {
            m_OrbitScale += m_pEst->m_OrbitAdd * 0.001f;
            m_OrbitScale *= m_pEst->m_OrbitGrow * 0.001f + 1.0f;
            m_OrbitSpeedRate *= m_pEst->m_OrbitSpeedGrow * 0.001f + 1.0f;
            m_OrbitAng[0] += m_pEst->m_OrbitSpeed[0] * m_OrbitSpeedRate;
            m_OrbitAng[1] += m_pEst->m_OrbitSpeed[1] * m_OrbitSpeedRate;
            m_OrbitAng[2] += m_pEst->m_OrbitSpeed[2] * m_OrbitSpeedRate;
            m_OrbitAng[0] = Adjust_theta(m_OrbitAng[0]);
            m_OrbitAng[1] = Adjust_theta(m_OrbitAng[1]);
            m_OrbitAng[2] = Adjust_theta(m_OrbitAng[2]);
            pos.x += m_pEst->m_OrbitSize[0] * capVu0Sin(m_OrbitAng[0]) * m_OrbitScale;
            pos.y += m_pEst->m_OrbitSize[1] * capVu0Cos(m_OrbitAng[1]) * m_OrbitScale;
            pos.z += m_pEst->m_OrbitSize[2] * capVu0Cos(m_OrbitAng[2]) * m_OrbitScale;
        }
    }
    setLocalTranslation(pos);
}

void espBase::stepSpeed() {
    cVec speed(m_Speed[0], m_Speed[1], m_Speed[2]);
    if ((m_pEst->m_Flag2 & EST_DATA::FLAG2_OWN_SPEED) || !isFlag(BIT_SPEED_RATE) || m_OldPatNo != m_PatNo) {
        speed *= m_SpeedKeep;
    }
    m_Speed[0] = speed.x;
    m_Speed[1] = speed.y;
    m_Speed[2] = speed.z;
}

int calcDepth(const cMatrix &mtx, int *pZ) {
    sceVu0FVECTOR point;
    sceVu0FVECTOR pos = {0.0f, 0.0f, 0.0f, 1.0f};
    sceVu0IVECTOR place;
    sceVu0ApplyMatrix(point, mtx, pos);
    *pZ = (int)(point[3] * 10.0f) + 50;
    sceVu0DivVector(point, point, point[3]);
    sceVu0FTOI4Vector(place, point);
    if (place[2] < 0) {
        return -1;
    }
    int x = place[0];
    int y = place[1];
    if (x < GS_POS_MIN || x > GS_POS_MAX) {
        return -1;
    }
    if (y < GS_POS_MIN || y > GS_POS_MAX) {
        return -1;
    }
    return 0;
}

int calcDepthOffset(const cMatrix &mtx, const cVec &pos, f32 offset, int *pZ, f32 *pOffset) {
    f32 z;
    {
        sceVu0FVECTOR point;
        sceVu0FVECTOR origin = {0.0f, 0.0f, 0.0f, 1.0f};
        sceVu0IVECTOR place;
        MtxApply(point, mtx.m, origin);
        sceVu0DivVector(point, point, point[3]);
        sceVu0FTOI4Vector(place, point);
        z = place[2];
        if (place[2] < 0) {
            return -1;
        }
        int x = place[0];
        int y = place[1];
        if (x < GS_POS_MIN || x > GS_POS_MAX) {
            return -1;
        }
        if (y < GS_POS_MIN || y > GS_POS_MAX) {
            return -1;
        }
    }
    cVec dir = pos - CamWork()->m_Pos;
    cVec moved = pos + dir.normalize() * offset;
    cMatrix screen;
    sceVu0FVECTOR point;
    sceVu0IVECTOR place;
    MtxMultiply(screen, CamWork()->m_ProjMtx, CamWork()->m_ViewMtx);
    sceVu0ApplyMatrix(point, screen, moved);
    f32 w = point[3];
    sceVu0DivVector(point, point, w);
    sceVu0FTOI4Vector(place, point);
    if (place[2] < 0) {
        place[2] = g_EspMaxZ;
        *pZ = 50;
    } else {
        *pZ = (int)(w * 10.0f) + 50;
    }
    *pOffset = place[2] - z;
    return 0;
}

inline void flipPivot(int flag, f32 &x, f32 &y) {
    if (flag & espBase::FLAG_FLIP_S) {
        x = 1.0f - x;
    }
    if (flag & espBase::FLAG_FLIP_T) {
        y = 1.0f - y;
    }
}

int espBase::calcCorner(sceVu0IVECTOR *pCorner) {
    int z;
    f32 offset;
    cMatrix mtx;
    MtxCopy(mtx, CamWork()->m_ProjMtx);
    if (checkFlag(FLAG_CAMERA_ROT) && checkFlag(FLAG_KEEP_ROT) && checkFlag(FLAG_FACE_CAMERA)) {
        cMatrix local;
        cMatrix view;
        MtxCopy(view, CamWork()->m_ViewMtx);
        cVec pos = getWorldTranslation();
        pos *= view;
        MtxCopy(local, getLocalMatrix());
        MtxSetTrans(local, pos);
        MtxMultiply(mtx, mtx, local);
    } else if (m_Flag & FLAG_KEEP_ROT) {
        cMatrix local;
        cMatrix world;
        cMatrix view;
        MtxCopy(view, CamWork()->m_ViewMtx);
        cVec pos = getWorldTranslation();
        pos *= view;
        MtxCopy(world, getLocalMatrix());
        cVec rot = CamWork()->m_Rot;
        rot.y = 0.0f;
        MtxMulRotVec(local, world, rot, 4);
        MtxSetTrans(local, pos);
        MtxMultiply(mtx, mtx, local);
    } else {
        cMatrix world;
        cMatrix screen;
        MtxCopy(world, getWorldMatrix());
        MtxCopy(screen, CamWork()->m_ScreenMtx);
        MtxMultiply(mtx, screen, world);
    }
    offset = 0.0f;
    if (m_DepthOffset != 0.0f) {
        cVec pos = getWorldTranslation();
        int isOut = calcDepthOffset(mtx, pos, m_DepthOffset, &z, &offset);
        if (isOut) {
            return isOut;
        }
    } else {
        int isOut = calcDepth(mtx, &z);
        if (isOut) {
            return isOut;
        }
    }
    f32 pivotX = m_PivotX;
    f32 pivotY = m_PivotY;
    flipPivot(m_Flag, pivotX, pivotY);
    cVec size(m_WidthRate, 1.0f, 0.0f);
    if (m_Flag & FLAG_SCREEN_SIZE) {
        g_EspOrigin[0] = 0.0f;
        g_EspOrigin[1] = 0.0f;
        g_EspOrigin[2] = 0.0f;
        g_EspOrigin[3] = 1.0f;
        sceVu0ApplyMatrix(g_EspCenter, mtx, g_EspOrigin);
        g_EspCornerQ[0] = g_EspCornerQ[1] = g_EspCornerQ[2] = g_EspCornerQ[3] = 1.0f / g_EspCenter[3];
        sceVu0DivVector(g_EspCenter, g_EspCenter, g_EspCenter[3]);
        cVec scale = getLocalScale();
        f32 left = -(scale.x * pivotX);
        f32 top = -(scale.y * pivotY);
        f32 right = -(-scale.x * (1.0f - pivotX));
        f32 bottom = -(-scale.y * (1.0f - pivotY));
        g_EspPlace[0][0] = left;
        g_EspPlace[0][1] = top;
        g_EspPlace[0][2] = 0.0f;
        g_EspPlace[0][3] = 1.0f;
        g_EspPlace[1][0] = right;
        g_EspPlace[1][1] = top;
        g_EspPlace[1][2] = 0.0f;
        g_EspPlace[1][3] = 1.0f;
        g_EspPlace[2][0] = left;
        g_EspPlace[2][1] = bottom;
        g_EspPlace[2][2] = 0.0f;
        g_EspPlace[2][3] = 1.0f;
        g_EspPlace[3][0] = right;
        g_EspPlace[3][1] = bottom;
        g_EspPlace[3][2] = 0.0f;
        g_EspPlace[3][3] = 1.0f;
        cMatrix rotMtx;
        cVec rot = getLocalRotation();
        MtxInitRotVec(rotMtx, rot, 0);
        sceVu0ApplyMatrix(g_EspPlace[0], rotMtx, g_EspPlace[0]);
        sceVu0ApplyMatrix(g_EspPlace[1], rotMtx, g_EspPlace[1]);
        sceVu0ApplyMatrix(g_EspPlace[2], rotMtx, g_EspPlace[2]);
        sceVu0ApplyMatrix(g_EspPlace[3], rotMtx, g_EspPlace[3]);
        sceVu0AddVector(g_EspPlace[0], g_EspPlace[0], g_EspCenter);
        sceVu0AddVector(g_EspPlace[1], g_EspPlace[1], g_EspCenter);
        sceVu0AddVector(g_EspPlace[2], g_EspPlace[2], g_EspCenter);
        sceVu0AddVector(g_EspPlace[3], g_EspPlace[3], g_EspCenter);
        sceVu0FTOI4Vector(pCorner[0], g_EspPlace[0]);
        sceVu0FTOI4Vector(pCorner[1], g_EspPlace[1]);
        sceVu0FTOI4Vector(pCorner[2], g_EspPlace[2]);
        sceVu0FTOI4Vector(pCorner[3], g_EspPlace[3]);
        if (m_DepthOffset != 0.0f) {
            int add = (int)offset;
            pCorner[0][2] += add;
            pCorner[1][2] += add;
            pCorner[2][2] += add;
            pCorner[3][2] += add;
        }
        int outLeft = 0;
        int outRight = 0;
        int outTop = 0;
        int outBottom = 0;
        for (int i = 0; i < 4; i++) {
            if (pCorner[i][2] < 0) {
                return -1;
            }
            int x = pCorner[i][0];
            int y = pCorner[i][1];
            if (x < GS_POS_MIN || x > GS_POS_MAX) {
                return -1;
            }
            if (y < GS_POS_MIN || y > GS_POS_MAX) {
                return -1;
            }
            if (x < ((0x800 - DISPLAY_W / 2) << 4)) {
                outLeft++;
            }
            if (x > ((0x800 - DISPLAY_W / 2 + DISPLAY_W) << 4)) {
                outRight++;
            }
            if (y < (DISPLAY_TOP << 4)) {
                outTop++;
            }
            if (y > ((DISPLAY_TOP + DISPLAY_H) << 4)) {
                outBottom++;
            }
        }
        if (outLeft == 4 || outRight == 4 || outTop == 4 || outBottom == 4) {
            return -1;
        }
    } else {
        f32 left = size.x * pivotX;
        f32 top = size.y * pivotY;
        f32 right = -size.x * (1.0f - pivotX);
        f32 bottom = -size.y * (1.0f - pivotY);
        sceVu0FVECTOR place[4];
        place[0][0] = left;
        place[0][1] = top;
        place[0][2] = 0.0f;
        place[0][3] = 1.0f;
        place[1][0] = right;
        place[1][1] = top;
        place[1][2] = 0.0f;
        place[1][3] = 1.0f;
        place[2][0] = left;
        place[2][1] = bottom;
        place[2][2] = 0.0f;
        place[2][3] = 1.0f;
        place[3][0] = right;
        place[3][1] = bottom;
        place[3][2] = 0.0f;
        place[3][3] = 1.0f;
        int outLeft = 0;
        int outRight = 0;
        int outTop = 0;
        int outBottom = 0;
        for (int i = 0; i < ARRAY_NUM(place); i++) {
            sceVu0FVECTOR point;
            sceVu0ApplyMatrix(point, mtx, place[i]);
            g_EspCornerQ[i] = 1.0f / point[3];
            sceVu0ScaleVector(point, point, g_EspCornerQ[i]);
            sceVu0FTOI4Vector(pCorner[i], point);
            if (m_DepthOffset != 0.0f) {
                pCorner[i][2] += (int)offset;
            }
            if (pCorner[i][2] < 0) {
                return -1;
            }
            int x = pCorner[i][0];
            int y = pCorner[i][1];
            if (x < GS_POS_MIN || x > GS_POS_MAX) {
                return -1;
            }
            if (y < GS_POS_MIN || y > GS_POS_MAX) {
                return -1;
            }
            if (x < ((0x800 - DISPLAY_W / 2) << 4)) {
                outLeft++;
            }
            if (x > ((0x800 - DISPLAY_W / 2 + DISPLAY_W) << 4)) {
                outRight++;
            }
            if (y < (DISPLAY_TOP << 4)) {
                outTop++;
            }
            if (y > ((DISPLAY_TOP + DISPLAY_H) << 4)) {
                outBottom++;
            }
        }
        if (outLeft == 4 || outRight == 4 || outTop == 4 || outBottom == 4) {
            return -1;
        }
    }
    return z;
}

int espBase::calcCornerFlat(sceVu0IVECTOR *pCorner) {
    sceVu0FVECTOR place[4];
    f32 x1 = (1.0f - m_PivotX) * m_WidthRate;
    f32 y1 = 1.0f - m_PivotY;
    place[2][0] = -m_PivotX * m_WidthRate;
    place[0][0] = -m_PivotX * m_WidthRate;
    place[3][0] = x1;
    place[1][1] = -m_PivotY;
    place[0][1] = -m_PivotY;
    place[1][0] = x1;
    place[3][1] = y1;
    place[2][1] = y1;
    place[0][2] = place[1][2] = place[2][2] = place[3][2] = 0.0f;
    place[0][3] = place[1][3] = place[2][3] = place[3][3] = 1.0f;
    cMatrix mtx;
    MtxCopy(mtx, getLocalMatrix());
    int outLeft = 0;
    int outRight = 0;
    int outTop = 0;
    int outBottom = 0;
    for (int i = 3; i >= 0; i--) {
        sceVu0ApplyMatrix(place[i], mtx, place[i]);
        int x = (int)(place[i][0] * 16.0f) + ((0x800 - DISPLAY_W / 2) << 4);
        pCorner[i][0] = x;
        int y = (int)(place[i][1] * 16.0f) + (DISPLAY_TOP << 4);
        pCorner[i][1] = y;
        if (x < GS_POS_MIN || x > GS_POS_MAX) {
            return -1;
        }
        if (y < GS_POS_MIN || y > GS_POS_MAX) {
            return -1;
        }
        int maxX = (0x800 - DISPLAY_W / 2 + DISPLAY_W) << 4;
        int maxY = (DISPLAY_TOP + DISPLAY_H) << 4;
        outLeft += x < (0x800 - DISPLAY_W / 2) << 4;
        outRight += x > maxX;
        outTop += y < DISPLAY_TOP << 4;
        outBottom += y > maxY;
        pCorner[i][2] = 0xFFF00; /* in front of everything */
        pCorner[i][3] = 1;
    }
    if (outLeft == 4 || outRight == 4 || outTop == 4 || outBottom == 4) {
        return -1;
    }
    g_EspCornerQ[0] = 1.0f;
    g_EspCornerQ[1] = 1.0f;
    g_EspCornerQ[2] = 1.0f;
    g_EspCornerQ[3] = 1.0f;
    return 1;
}

void espBase::Trans() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (m_pObj && m_pObj->m_ModelFlag & cModel::MODEL_NO_CLIP_OUT && !isFlag(BIT_OWN_ALPHA)) {
        return;
    }
    draw();
}

void espBase::killOf(cObj *pOwner, int ownerId) {
    if (pOwner == m_pOwner && ownerId == m_OwnerId) {
        kill();
    }
}

void espWork::vanish(int) {
    kill();
}

void espWork::setEndFrame(int, int) {
}

void espBase::vanish(int frame) {
    m_VanishFrame = frame;
}

void espBase::setEndFrame(int frame, int mode) {
    u16 end = frame;
    if (m_EndFrame == 0) {
        m_EndFrame = end;
        return;
    }
    int rest = m_EndFrame - m_Frame;
    if (mode == 1 || (mode == 0 && rest < end)) {
        m_EndFrame = m_Frame + end;
    }
}

void espBase::vfunc_08() {
}

inline void espBase::setAlphaReg(PACKET_REG *pReg) {
    switch (m_BlendId) {
    case BLEND_NORMAL:
        pReg->data = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80);
        break;
    case BLEND_ADD:
        pReg->data = SCE_GS_SET_ALPHA(0, 2, 0, 1, 0x80);
        break;
    case BLEND_INVERT_FULL:
        pReg->data = SCE_GS_SET_ALPHA(1, 0, 2, 2, 0x80);
        break;
    case BLEND_INVERT:
        pReg->data = SCE_GS_SET_ALPHA(1, 0, 0, 1, 0x80);
        break;
    case BLEND_BRIGHTEN:
        pReg->data = SCE_GS_SET_ALPHA(1, 2, 0, 1, 0x80);
        break;
    case BLEND_ADD_FULL:
        pReg->data = SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80);
        break;
    case BLEND_COVER_ADD:
        pReg->data = SCE_GS_SET_ALPHA(1, 2, 0, 0, 0x80);
        break;
    case BLEND_DARKEN:
        pReg->data = SCE_GS_SET_ALPHA(2, 1, 0, 1, 0x80);
        break;
    case BLEND_DIFF_FULL:
        pReg->data = SCE_GS_SET_ALPHA(0, 1, 2, 2, 0x80);
        break;
    case BLEND_SUB:
        pReg->data = SCE_GS_SET_ALPHA(2, 0, 0, 1, 0x80);
        break;
    case BLEND_COVER_SUB:
        pReg->data = SCE_GS_SET_ALPHA(2, 1, 0, 0, 0x80);
        break;
    default:
        printEffErr(this, "ESP_ID[%d] : blendID[%d] invalid.", m_EspId, m_BlendId);
        break;
    }
    pReg->addr = SCE_GS_ALPHA_1;
}

void espBase::draw() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (m_Color.a < 0.001f) {
        return;
    }
    int z;
    {
        int isScaled = 0;
        cVec scale;
        if (isControlled() == true && m_pControl->m_Flag & ESP_CONTROL::FLAG_SCALE) {
            isScaled = 1;
            scale = getLocalScale();
            cVec next = scale;
            next *= m_pControl->m_Scale;
            setLocalScale(next);
        }
        if (!(m_Flag & FLAG_DEPTH)) {
            z = calcCornerFlat(g_EspCorner);
        } else {
            z = calcCorner(g_EspCorner);
        }
        if (isScaled == 1) {
            setLocalScale(scale);
        }
    }
    if (z < 0) {
        return;
    }
    f32 rate = 1.0f;
    int end = (m_NearFade + m_FadeWidth) * 2;
    int start;
    if (m_NearFade) {
        start = m_NearFade * 2;
        if (z < start) {
            return;
        }
        if (z < end) {
            rate = (f32)(z - start) / (f32)(m_FadeWidth * 2);
        }
    }
    start = (m_FarFade - m_FadeWidth) * 2;
    if (m_FarFade) {
        end = m_FarFade * 2;
        if (z > end) {
            return;
        }
        if (z > start) {
            rate = fpuAbs(z - end) / (m_FadeWidth * 2);
        }
    }
    if (m_VanishFrame) {
        rate *= (f32)(m_VanishFrame - m_VanishCnt) / (f32)m_VanishFrame;
    }
    if (isControlled() == true && (m_pControl->m_Flag >> ESP_CONTROL::BIT_ALPHA) & 1) {
        rate *= m_pControl->m_Alpha;
    }
    int type = cVram::TYPE_ALPHA;
    if (m_Layer >= LAYER_COCKPIT) {
        type = cVram::TYPE_COCKPIT;
    }
    int texNo = cVram_work.load(m_pTim2, type);
    int texW;
    int texH;
    getTex0Size(&cVram_work.m_Tex0[texNo][Sys.m_FrameNo & 1].m_Data, &texW, &texH);
    f32 du = (f32)(texW / m_PatCols) / (f32)texW;
    f32 dv = (f32)(texH / m_PatRows) / (f32)texH;
    f32 u = (f32)(m_PatPicNo % m_PatCols) * du;
    f32 v = (f32)(m_PatPicNo / m_PatCols) * dv;
    if (m_Flag & FLAG_FLIP_S) {
        u += du;
        du = -du;
    }
    if (m_Flag & FLAG_FLIP_T) {
        v += dv;
        dv = -dv;
    }
    ESP_COLOR color = m_Color * 128.0f;
    color.clamp(0.0f, 255.0f);
    if (m_pObj) {
        if (!isFlag(BIT_OWN_ALPHA)) {
            if (m_pObj->m_ModelFlag & cModel::MODEL_NO_CLIP_OUT) {
                color.a = 0.0f;
            } else {
                color.a *= m_pObj->getAlpha();
            }
        } else {
            color.a *= rate;
        }
    } else {
        color.a *= rate;
    }
    int b;
    int a;
    int g;
    int r;
    r = (u8)color.r;
    g = (u8)color.g;
    b = (u8)color.b;
    a = (u8)color.a;
    PACKET_HEAD *pPacket = (PACKET_HEAD *)Gp_alloc(0x180);
    if (!pPacket) {
        return;
    }
    pPacket->dma = DMA_TAG_CNT | 0x17;
    pPacket->vif[1] = VIF1_DIRECT | 0x17;
    pPacket->vif[0] = VIF1_NOP;
    g_pEspGifTag = 0;
    u64 *pReg = &pPacket->gif;
    putGifTag(pReg, SCE_GIF_SET_TAG(6, 0, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    if (m_pEst->m_Flag2 & EST_DATA::FLAG2_WRITE_ALPHA) {
        putGsReg(pReg, SCE_GS_FRAME_1, SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0));
    } else {
        putGsReg(pReg, SCE_GS_FRAME_1, SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000));
    }
    putGsReg(pReg, SCE_GS_CLAMP_1, 0);
    if (m_Flag & FLAG_NO_DEPTH_TEST || m_Layer == LAYER_COCKPIT_TOP) {
        putGsReg(pReg, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    } else {
        putGsReg(pReg, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL));
    }
    bool isMasked = isFlagClear(m_Flag, FLAG_NO_DEPTH_WRITE);
    putGsReg(pReg, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, isMasked));
    setAlphaReg((PACKET_REG *)pReg);
    pReg += 2;
    putGsReg(pReg, SCE_GS_TEX0_1, cVram_work.getTex0(texNo));
    nextGifTag(pReg, SCE_GIF_SET_TAG(12, 1, 0, 0, SCE_GIF_PACKED, 1));
    putPacketSt(pReg, u * g_EspCornerQ[0], v * g_EspCornerQ[0]);
    putGsReg(pReg, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&g_EspCornerQ[0]));
    putGsReg(pReg, SCE_GS_XYZ2, SCE_GS_SET_XYZ(g_EspCorner[0][0], g_EspCorner[0][1], g_EspCorner[0][2] >> 4));
    putPacketSt(pReg, (u + du) * g_EspCornerQ[1], v * g_EspCornerQ[1]);
    putGsReg(pReg, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&g_EspCornerQ[1]));
    putGsReg(pReg, SCE_GS_XYZ2, SCE_GS_SET_XYZ(g_EspCorner[1][0], g_EspCorner[1][1], g_EspCorner[1][2] >> 4));
    putPacketSt(pReg, u * g_EspCornerQ[2], (v + dv) * g_EspCornerQ[2]);
    putGsReg(pReg, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&g_EspCornerQ[2]));
    putGsReg(pReg, SCE_GS_XYZ2, SCE_GS_SET_XYZ(g_EspCorner[2][0], g_EspCorner[2][1], g_EspCorner[2][2] >> 4));
    putPacketSt(pReg, (u + du) * g_EspCornerQ[3], (v + dv) * g_EspCornerQ[3]);
    putGsReg(pReg, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&g_EspCornerQ[3]));
    putGsReg(pReg, SCE_GS_XYZ2, SCE_GS_SET_XYZ(g_EspCorner[3][0], g_EspCorner[3][1], g_EspCorner[3][2] >> 4));
    nextGifTag(pReg, SCE_GIF_SET_TAG(2, 1, 0, 0, SCE_GIF_PACKED, 1));
    putGsReg(pReg, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, 0));
    putGsReg(pReg, SCE_GS_FRAME_1, SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0));
    addOt(z, pPacket, 0);
}

void espBase::addOt(int z, void *pPacket, void *pLast) {
    int type = OT_TYPE_2;
    if (!(m_Flag & FLAG_DEPTH)) {
        type = OT_TYPE_4;
        switch (m_Layer) {
        case -2:
            z = 12;
            break;
        case -1:
            z = 11;
            break;
        case 0:
            z = 10;
            break;
        case 1:
            z = 9;
            break;
        case 2:
            z = 8;
            break;
        case LAYER_COCKPIT:
            type = OT_TYPE_6;
            z = 7;
            break;
        case LAYER_COCKPIT_TOP:
            type = OT_TYPE_6;
            z = 3;
            break;
        }
    } else {
        if (z >= 0x3FC) {
            z = 0x3FC;
        }
        if (z < 0) {
            z = 0;
        }
    }
    if (m_Flag & FLAG_OT_2) {
        if (m_Flag & FLAG_OT_5) {
            type = OT_TYPE_3;
            z = 1;
        } else {
            type = OT_TYPE_3;
            z = 2;
        }
    } else if (m_Flag & FLAG_OT_5) {
        type = OT_TYPE_3;
        z = 5;
    }
    if (m_Layer >= LAYER_COCKPIT) {
        if (m_Layer == LAYER_COCKPIT) {
            type = OT_TYPE_6;
            z = 7;
        } else if (m_Layer == LAYER_COCKPIT_TOP) {
            type = OT_TYPE_6;
            z = 3;
        }
    }
    OtManager.add((eOtType)type, z, pPacket, pLast);
}

void espBase::addOt(int z, void *pPacket, void *pLast, int copy, int notUsed) {
    int type = OT_TYPE_2;
    if (!(m_Flag & FLAG_DEPTH)) {
        type = OT_TYPE_4;
        switch (m_Layer) {
        case -2:
            z = 12;
            break;
        case -1:
            z = 11;
            break;
        case 0:
            z = 10;
            break;
        case 1:
            z = 9;
            break;
        case 2:
            z = 8;
            break;
        case LAYER_COCKPIT:
            type = OT_TYPE_6;
            z = 7;
            break;
        case LAYER_COCKPIT_TOP:
            type = OT_TYPE_6;
            z = 3;
            break;
        }
    } else {
        if (z >= 0x3FC) {
            z = 0x3FC;
        }
        if (z < 0) {
            z = 0;
        }
    }
    if (m_Flag & FLAG_OT_2) {
        if (m_Flag & FLAG_OT_5) {
            type = OT_TYPE_3;
            z = 1;
        } else {
            type = OT_TYPE_3;
            z = 2;
        }
    } else if (m_Flag & FLAG_OT_5) {
        type = OT_TYPE_3;
        z = 5;
    }
    if (m_Layer >= LAYER_COCKPIT) {
        if (m_Layer == LAYER_COCKPIT) {
            type = OT_TYPE_6;
            z = 7;
        } else if (m_Layer == LAYER_COCKPIT_TOP) {
            type = OT_TYPE_6;
            z = 3;
        }
    }
    if (copy == COPY_AFTER) {
        addScreenCopy((eOtType)type, z, DISP_HALF_ADDR);
    }
    OtManager.add((eOtType)type, z, pPacket, pLast);
    if (copy == COPY_BEFORE) {
        addScreenCopy((eOtType)type, z, DISP_HALF_ADDR);
    }
}
