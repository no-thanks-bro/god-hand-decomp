#include "cIDBase.h"
#include "bit.h"
#include "capVu0.h"
#include "cCamera.h"
#include "cFont.h"
#include "cMessage.h"
#include "ESLib.h"
#include "fpu.h"
#include "gp.h"
#include "libgraph.h"
#include "math.h"
#include "mtx.h"
#include "packet.h"
#include "rnd.h"
#include "stageData.h"
#include "string.h"
#include "Sys.h"

/* the middle of the picture */
#define SCREEN_CENTER_X 256.0f
#define SCREEN_CENTER_Y 224.0f

/* what stands for a part that a group does not have */
cIDParam DefaultParam;
cIDWork DefaultWork;

cIDBase::cIDBase() {
    clear();
}

void cIDBase::clear() {
    m_pParam = 0;
    m_pWork = 0;
    m_pMessData = 0;
    m_WorkNum = 0;
    m_IsStop = 0;
    m_IsHide = 0;
    m_AnimCount = 0;
    m_IsAnim = 0;
    field_0x1d = 0;
    field_0x1e = 0;
    m_WorldPos.v = V0001;
    m_Offset.v = V0001;
    m_Scale = 0.01f;
    m_OtNo = 128;
    m_OtType = ID_OT_TYPE_DEFAULT;
}

int cIDBase::initialize(eIdData data, eIdNo no) {
    clear();
    m_No = no;
    m_Data = data;
    m_OtType = ID_OT_TYPE_DEFAULT;
    u32 *pData = getIDSys()->pManager->getGroupAddr(data, no + 1);
    if (pData == 0) {
        return 0;
    }
    if (setWorkFromData(pData)) {
        resetAnim();
    }
    return 1;
}

int cIDBase::setPackedMessData(eIdData data, eIdNo no) {
    u32 *pData = getIDSys()->pManager->getGroupAddr(data, no + 1);
    if (pData == 0) {
        return 0;
    }
    m_pMessData = pData;
    switch (Sys.m_Language) {
    case cSys::LANGUAGE_JP:
        Font->setTextureAddr(FONT_KIND_3, SearchData(pData, "MST", 0), SearchData(pData, "MSA", 0));
        break;
    case cSys::LANGUAGE_US:
    case cSys::LANGUAGE_EN:
    case cSys::LANGUAGE_FR:
    case cSys::LANGUAGE_GE:
    case cSys::LANGUAGE_IT:
    case cSys::LANGUAGE_SP:
        Font->setTextureAddr(FONT_KIND_3, SearchData(Sys.m_pSysData, "MST", 0), SearchData(pData, "MSA", 0));
        break;
    }
    Message->m_pData[cMessage::DATA_ID] = (cMessage::MESS_DATA *)SearchData(pData, "MSD", 0);
    MessDrawFont.setEnvInit();
    MessDrawFont.setFont(cMessDrawFont::FONT_LIGHT_BLUE, 0);
    return 1;
}

int cIDBase::release() {
    int isRelease = 0;
    if (m_pWork) {
        getIDSys()->pManager->releaseWork(m_pWork, m_Data, m_No);
        m_pParam = 0;
        m_pWork = 0;
        m_pMessData = 0;
        isRelease = 1;
    }
    return isRelease;
}

int cIDBase::setWorkFromData(u32 *pData) {
    ID_FILE *pFile = (ID_FILE *)pData;
    if (pFile->mark != ID_FILE_MARK) {
        return 0;
    }
    cIDParam *pParam = pFile->param;
    m_WorkNum = 0;
    if (getIDSys()->pManager == getIDManager()) {
        for (u32 i = 0; i < pFile->num; i++) {
            if (!(pFile->param[i].m_Flag & cIDWork::FLAG_COMMON)) {
                m_WorkNum++;
            }
        }
    } else {
        m_WorkNum = pFile->num;
    }
    if (m_WorkNum != 0) {
        if (m_pWork == 0) {
            m_pWork = getIDSys()->pManager->allocWork(m_WorkNum, m_Data, m_No);
        }
        if (m_pWork) {
            initWork(pParam, m_WorkNum);
            setParent();
            return 1;
        }
    }
    return 0;
}

void cIDBase::initWork(cIDParam *pParam, int num) {
    m_pParam = pParam;
    memset(m_pWork, 0, num * sizeof(cIDWork));
    for (int i = 0; i < num; i++) {
        if (getIDSys()->pManager == getIDManager()) {
            while (pParam->m_Flag & cIDWork::FLAG_COMMON) {
                pParam++;
            }
        }
        setParam(pParam, &m_pWork[i]);
        pParam++;
    }
}

void cIDBase::setParam(cIDParam *pParam, cIDWork *pWork) {
    pWork->m_pParam = pParam;
    pWork->m_Number = 12345678;
    pWork->m_Type = pParam->m_Type;
    pWork->m_Flag = pParam->m_Flag;
    pWork->m_X = pParam->m_X;
    pWork->m_Y = pParam->m_Y;
    pWork->m_ScaleX = pParam->m_ScaleX;
    pWork->m_ScaleY = pParam->m_ScaleY;
    pWork->m_Rot = pParam->m_Rot;
    pWork->m_Color.rgba = pParam->m_Color.rgba;
    pWork->m_W = pParam->m_W;
    pWork->m_H = pParam->m_H;
    pWork->m_U0 = pParam->m_U0;
    pWork->m_V0 = pParam->m_V0;
    pWork->m_U1 = pParam->m_U1;
    pWork->m_V1 = pParam->m_V1;
    pWork->m_Align = pParam->m_Align;
    pWork->m_No = pParam->m_No;
    pWork->m_ParentNo = pParam->m_ParentNo;
    pWork->m_Id = pParam->m_Id;
    pWork->m_TexData = pParam->m_TexData;
    pWork->m_TexNo = pParam->m_TexNo;
    pWork->m_OtType = pParam->m_OtType;
    pWork->m_OtNo = pParam->m_OtNo;
    pWork->m_ScreenRate = pParam->m_ScreenRate;
    pWork->m_Layer = pParam->m_Layer;
    pWork->m_Digit = pParam->m_Digit;
    pWork->m_pPos = pParam->m_Pos;
    pWork->m_pPosKey = pParam->m_PosKey;
    pWork->m_pScaleKey = pParam->m_ScaleKey;
    pWork->m_pRotKey = pParam->m_RotKey;
    pWork->m_pColorKey = pParam->m_ColorKey;
    pWork->m_MessageNo = 0;
}

void cIDBase::resetWork(int no) {
    cIDWork *pWork = getIDWork(no);
    if (pWork) {
        setParam(pWork->m_pParam, pWork);
    }
}

cIDWork *cIDBase::getIDWork(int no) {
    if (m_pWork == 0) {
        return &DefaultWork;
    }
    for (int i = 0; i < m_WorkNum; i++) {
        if (isFlag(m_pWork[i].m_Flag, cIDWork::FLAG_USED) && m_pWork[i].m_Id == no) {
            return &m_pWork[i];
        }
    }
    return &DefaultWork;
}

void cIDBase::setParent() {
    for (int i = 0; i < m_WorkNum; i++) {
        if (m_pWork[i].m_ParentNo < 0) {
            m_pWork[i].m_pParent = 0;
            continue;
        }
        if (m_pWork[i].m_ParentNo == m_pWork[i].m_No) {
            m_pWork[i].m_pParent = 0;
            return;
        }
        for (int j = 0; j < m_WorkNum; j++) {
            if (i != j) {
                if (m_pWork[i].m_ParentNo == m_pWork[j].m_No) {
                    m_pWork[i].m_pParent = &m_pWork[j];
                }
            }
        }
    }
}

void cIDBase::setDispFamily(int no, bool isDisp) {
    cIDWork *pWork = getIDWork(no);
    setDispParent(pWork, isDisp);
    setDispChild(pWork, isDisp);
}

void cIDBase::setDispParent(cIDWork *pWork, bool isDisp) {
    if (pWork->m_pParent) {
        pWork->m_pParent->setHideFamily(!isDisp);
        setDispParent(pWork->m_pParent, isDisp);
    }
}

void cIDBase::setDispChild(cIDWork *pWork, bool isDisp) {
    for (int i = 0; i < m_WorkNum; i++) {
        if (pWork != &m_pWork[i] && pWork == m_pWork[i].m_pParent) {
            m_pWork[i].setHideFamily(!isDisp);
            setDispChild(&m_pWork[i], isDisp);
        }
    }
}

void cIDBase::calcDisp() {
    for (int i = 0; i < m_WorkNum; i++) {
        cIDWork *pWork = &m_pWork[i];
        if (pWork) {
            pWork->m_DispRot = 0.0f;
            f32 scaleX = pWork->m_DispScaleX = pWork->m_ScaleX;
            f32 scaleY = pWork->m_DispScaleY = pWork->m_ScaleY;
            if (pWork->m_ParentNo >= 0) {
                for (cIDWork *pParent = pWork->m_pParent; pParent; pParent = pParent->m_pParent) {
                    if (pWork->m_Flag & cIDWork::FLAG_PARENT_SCALE) {
                        pWork->m_DispScaleX *= pParent->m_ScaleX;
                        pWork->m_DispScaleY *= pParent->m_ScaleY;
                    }
                    scaleX *= pParent->m_ScaleX;
                    scaleY *= pParent->m_ScaleY;
                    if (!flagTest(pWork->m_Flag, cIDWork::NO_OWN_ROT)) {
                        if (pParent->m_Rot != 0.0f) {
                            pWork->m_DispRot = Adjust_theta(pWork->m_DispRot + pParent->m_Rot);
                        }
                    }
                }
            }
            if (pWork->m_DispRot != 0.0f) {
                f32 s = capVu0Sin(pWork->m_DispRot);
                f32 c = capVu0Cos(pWork->m_DispRot);
                pWork->m_LocalX = c * pWork->m_X - s * pWork->m_Y;
                pWork->m_LocalY = s * pWork->m_X + c * pWork->m_Y;
            } else {
                pWork->m_LocalX = pWork->m_X;
                pWork->m_LocalY = pWork->m_Y;
            }
            if (pWork->m_Flag & cIDWork::FLAG_SCALE_POS) {
                pWork->m_LocalX *= scaleX;
                pWork->m_LocalY *= scaleY;
            }
            pWork->m_DispRot = Adjust_theta(pWork->m_DispRot + pWork->m_Rot);
            pWork->m_DispX = pWork->m_LocalX;
            pWork->m_DispY = pWork->m_LocalY;
            pWork->m_DispColor.rgba = pWork->m_Color.rgba;
            f32 offsetY;
            f32 offsetX = pWork->m_OffsetX;
            offsetY = pWork->m_OffsetY;
            if (pWork->m_ParentNo >= 0) {
                for (cIDWork *pParent = pWork->m_pParent; pParent; pParent = pParent->m_pParent) {
                    if (flagTest(pParent->m_Flag, cIDWork::NO_CHILD_TYPE)) {
                        pWork->m_Type = pParent->m_Type;
                    }
                    pWork->m_DispX += pParent->m_LocalX;
                    pWork->m_DispY += pParent->m_LocalY;
                    offsetX += pParent->m_OffsetX;
                    offsetY += pParent->m_OffsetY;
                    if (!(pParent->m_Flag & cIDWork::FLAG_OWN_COLOR) && !(pWork->m_Flag & cIDWork::FLAG_OWN_COLOR)) {
                        pWork->m_DispColor.c.r = (u8)(pWork->m_DispColor.c.r * pParent->m_Color.c.r / 128.0f);
                        pWork->m_DispColor.c.g = (u8)(pWork->m_DispColor.c.g * pParent->m_Color.c.g / 128.0f);
                        pWork->m_DispColor.c.b = (u8)(pWork->m_DispColor.c.b * pParent->m_Color.c.b / 128.0f);
                        pWork->m_DispColor.c.a = (u8)(pWork->m_DispColor.c.a * pParent->m_Color.c.a / 128.0f);
                    }
                }
            }
            pWork->m_DispX += offsetX;
            pWork->m_DispY += offsetY;
        }
    }
}

void cIDBase::move() {
    if (m_IsStop) {
        return;
    }
    if (m_pWork == 0) {
        return;
    }
    calcDisp();
    if (m_IsAnim == 0) {
        return;
    }
    m_AnimCount++;
    if (m_AnimCount >= 10000) {
        m_AnimCount = 0;
    }
    for (int i = 0; i < m_WorkNum; i++) {
        cIDWork *pWork = &m_pWork[i];
        if (pWork) {
            moveTex(pWork);
            movePos(pWork);
            moveScale(pWork);
            moveRot(pWork);
            moveColor(pWork);
            if (pWork->m_Type == ID_TYPE_MESSAGE_WINDOW && !flagTest(pWork->m_Flag, cIDWork::NO_MESSAGE_ON)) {
                if (pWork->m_MessageNo != cMessage::MESS_NONE) {
                    getMessage()->create(pWork->m_MessageNo, 0, 0, 0);
                    pWork->m_Flag |= cIDWork::FLAG_MESSAGE_ON;
                }
            }
        }
    }
}

void cIDBase::addAnimCount() {
    if (m_IsAnim) {
        for (int i = 0; i < m_WorkNum; i++) {
            cIDWork *pWork = &m_pWork[i];
            if (pWork) {
                pWork->m_TexCount++;
                pWork->m_PosCount++;
                pWork->m_RotCount++;
                pWork->m_ColorCount++;
                pWork->m_ScaleCount++;
            }
        }
    }
}

void cIDBase::trans() {
    cScrSpriteDraw draw;

    if (m_IsHide) {
        return;
    }
    if (m_pWork == 0) {
        return;
    }
    draw.drawInit();
    draw.m_Z = 0;
    if (m_pMessData) {
        switch (Sys.m_Language) {
        case cSys::LANGUAGE_JP:
            Font->setTextureAddr(FONT_KIND_3, SearchData(m_pMessData, "MST", 0), SearchData(m_pMessData, "MSA", 0));
            break;
        case cSys::LANGUAGE_US:
        case cSys::LANGUAGE_EN:
        case cSys::LANGUAGE_FR:
        case cSys::LANGUAGE_GE:
        case cSys::LANGUAGE_IT:
        case cSys::LANGUAGE_SP:
            Font->setTextureAddr(FONT_KIND_3, SearchData(Sys.m_pSysData, "MST", 0), SearchData(m_pMessData, "MSA", 0));
            break;
        }
        getMessage()->m_pData[cMessage::DATA_ID] = (cMessage::MESS_DATA *)SearchData(m_pMessData, "MSD", 0);
    }
    MessDrawFont.setEnvInit();
    MessDrawFont.setFont(cMessDrawFont::FONT_LIGHT_BLUE, 0);
    for (int layer = 4; layer >= -4; layer--) {
        for (int i = 0; i < m_WorkNum; i++) {
            cIDWork *pWork = &m_pWork[i];
            if (pWork == 0) {
                continue;
            }
            if (pWork->m_Layer != layer) {
                continue;
            }
            if (isFlag(pWork->m_Flag, cIDWork::FLAG_HIDE_FAMILY)) {
                continue;
            }
            if (pWork->m_ParentNo >= 0) {
                bool isHide = false;
                for (cIDWork *pParent = pWork->m_pParent; pParent; pParent = pParent->m_pParent) {
                    if (flagTest(pParent->m_Flag, cIDWork::NO_3)) {
                        if (isFlag(pParent->m_Flag, cIDWork::HIDE)) {
                            isHide = true;
                        }
                    }
                }
                if (isHide == true) {
                    continue;
                }
            }
            if (isFlag(pWork->m_Flag, cIDWork::HIDE)) {
                continue;
            }
            switch (pWork->m_Type) {
            case ID_TYPE_SPRITE_NUM:
                transNumber(&draw, pWork);
                break;
            case ID_TYPE_MESSAGE:
                transMessage(pWork);
                break;
            case ID_TYPE_MESSAGE_WINDOW:
                transMessageWindow(pWork);
                break;
            case ID_TYPE_BOARD:
                transBoard(pWork);
                break;
            default:
                transSprite(&draw, pWork);
                break;
            }
        }
    }
}

static inline u32 *getTex(cIDWork *pWork) {
    if (pWork->m_pTex) {
        return pWork->m_pTex;
    }
    return getIDSys()->pManager->getTexAddr((eIdData)pWork->m_TexData, pWork->m_TexNo + 1);
}

void cIDBase::transSprite(cScrSpriteDraw *pDraw, cIDWork *pWork) {
    u32 *pTex = getTex(pWork);
    if (m_OtType == ID_OT_TYPE_DEFAULT) {
        pDraw->m_OtType = pWork->m_OtType;
    } else {
        pDraw->m_OtType = m_OtType;
    }
    pDraw->m_OtNo = pWork->m_OtNo;
    pDraw->drawTexRot(pTex, pWork->m_DispX, pWork->m_DispY, pWork->getDispSize().x, pWork->getDispSize().y, pWork->m_DispRot, pWork->m_U0, pWork->m_V0,
                      pWork->m_U1, pWork->m_V1, pWork->m_DispColor.rgba, pWork->m_ScreenRate, (eSpriteRot)pWork->m_Align);
}

void cIDBase::transNumber(cScrSpriteDraw *pDraw, cIDWork *pWork) {
    if (m_OtType == ID_OT_TYPE_DEFAULT) {
        pDraw->m_OtType = pWork->m_OtType;
    } else {
        pDraw->m_OtType = m_OtType;
    }
    pDraw->m_OtNo = pWork->m_OtNo;
    pDraw->drawNumber(pWork->m_Digit, pWork->m_Number, pWork->m_DispX, pWork->m_DispY, pWork->getDispSize().x / pWork->m_Digit,
                      pWork->getDispSize().y, pWork->m_DispColor.rgba, isFlag(pWork->m_Flag, cIDWork::FLAG_NUMBER_ZERO), pWork->m_Align,
                      pWork->m_TexNo, pWork->m_TexData, pWork->m_U0);
}

void cIDBase::transMessage(cIDWork *pWork) {
    eMessDrawFontPosAttr attr = MESS_DRAW_FONT_RIGHT;
    setMessageFont(pWork->m_TexNo);
    switch (pWork->m_Align) {
    case SPRITE_ROT_LEFT_TOP:
    case SPRITE_ROT_RIGHT_TOP:
    case SPRITE_ROT_LEFT_BOTTOM:
    case SPRITE_ROT_RIGHT_BOTTOM:
        attr = MESS_DRAW_FONT_LEFT;
        break;
    case SPRITE_ROT_CENTER:
        attr = MESS_DRAW_FONT_CENTER;
        break;
    }
    if (m_OtType == ID_OT_TYPE_DEFAULT) {
        MessDrawFont.setOt(pWork->m_OtType, ID_OT_NO_DEFAULT);
    } else {
        MessDrawFont.setOt(m_OtType, ID_OT_NO_DEFAULT);
    }
    MessDrawFont.setZ(pWork->m_OtNo);
    MessDrawFont.setScale(pWork->m_DispScaleX, pWork->m_DispScaleY);
    if (Sys.m_Language == cSys::LANGUAGE_JP) { /* both branches do the same */
        MessDrawFont.setSpace(2.0f, -pWork->m_DispScaleY * 26.0f + 8.0f);
    } else {
        MessDrawFont.setSpace(2.0f, -pWork->m_DispScaleY * 26.0f + 8.0f);
    }
    MessDrawFont.setDrawPos(pWork->m_DispX, pWork->m_DispY, attr);
    MessDrawFont.setMessage(pWork->m_MessageNo ? pWork->m_MessageNo : cMessage::TEXT_TEMPORARY);
    if (flagTest(pWork->m_Flag, cIDWork::NO_MESSAGE_LETTER)) {
        MessDrawFont.setFlag(cMessDrawFont::FLAG_FIXED_WIDTH, true);
    } else {
        MessDrawFont.setFlag(cMessDrawFont::FLAG_FIXED_WIDTH, false);
    }
    if (pWork->m_MessageNo == 0 && pWork->m_Digit != 0) {
        MessDrawFont.setDrawCounter(0, (pWork->m_Digit - 1) * 30);
    }
    MessDrawFont.draw(0, 0);
}

void cIDBase::transMessageWindow(cIDWork *pWork) {
    MessScript *pMess = getMessage()->searchMessNo(pWork->m_MessageNo ? pWork->m_MessageNo : cMessage::TEXT_TEMPORARY);
    if (pMess) {
        pMess->setPos((s16)pWork->m_DispX, (s16)pWork->m_DispY);
        pMess->setFontScale(pWork->m_DispScaleX, pWork->m_DispScaleY);
        pMess->setSpace(1, (s16)(-pWork->m_DispScaleY * 24.0f + 4.0f));
        setMessageFont(pWork->m_TexNo);
    }
}

/* GUESS: the names of both */
inline void getViewMtx(cMatrix &dst) { sceVu0CopyMatrix(dst.m, CamWork()->m_ViewMtx.m); }

/* a part that stands in the world and always turns to the camera */
void cIDBase::transBoard(cIDWork *pWork) {
    u32 *pTex = getTex(pWork);
    cVec front(*(const cVec *)V0001);
    cVec dir(*(const cVec *)V0001);
    sceVu0ApplyMatrix(front.v, CamWork()->m_ScreenMtx.m, m_WorldPos.v);
    if (front.z / front.w < 0.0f) {
        return;
    }
    {
        front = CamWork()->m_Target - CamWork()->m_Pos;
        front.w = 1.0f;
        cVec diff = m_WorldPos - CamWork()->m_Pos;
        dir.set(diff.x, diff.y, diff.z);
        dir.w = 1.0f;
    }
    f32 lengthSq = capVu0LengthSq(front);
    f32 length = sqrtf(lengthSq);
    f32 depth = sceVu0InnerProduct(front.v, dir.v);
    depth /= length;
    /* what comes nearer than the point the camera looks at fades away */
    if (depth < length) {
        if (depth < 0.0f) {
            pWork->m_DispColor.rgba &= 0x00FFFFFF;
        }
        depth /= length;
        depth *= 0.5f;
        u32 alpha = (f32)((pWork->m_DispColor.rgba & 0xFF000000) >> 24) * depth;
        pWork->m_DispColor.rgba = (pWork->m_DispColor.rgba & 0x00FFFFFF) | alpha << 24;
    }
    cVec pos[4];
    GP_INFO info;
    info.m_Flag = GP_INFO::UV_RECT;
    f32 left = -0.5f;
    f32 top = -0.5f;
    f32 right = 0.5f;
    f32 bottom = 0.5f;
    switch (pWork->m_Align) {
    case SPRITE_ROT_LEFT_TOP:
        left = -1.0f;
        top = -1.0f;
        right = 0.0f;
        bottom = 0.0f;
        break;
    case SPRITE_ROT_RIGHT_TOP:
        left = 1.0f;
        top = -1.0f;
        right = 0.0f;
        bottom = 0.0f;
        break;
    case SPRITE_ROT_LEFT_BOTTOM:
        left = -1.0f;
        top = 0.0f;
        right = 0.0f;
        bottom = 1.0f;
        break;
    case SPRITE_ROT_RIGHT_BOTTOM:
        left = 0.0f;
        top = 0.0f;
        right = 1.0f;
        bottom = 1.0f;
        break;
    }
    cMatrix view;
    cMatrix inv;
    cVec min;
    cVec max;
    min.v = V0001;
    max.v = V0001;
    min.x = (-(pWork->m_DispX - SCREEN_CENTER_X) + pWork->getDispSize().x * left) * m_Scale + m_Offset.x;
    min.y = (-(pWork->m_DispY - SCREEN_CENTER_Y) + pWork->getDispSize().y * top) * m_Scale + m_Offset.y;
    max.x = (-(pWork->m_DispX - SCREEN_CENTER_X) + pWork->getDispSize().x * right) * m_Scale + m_Offset.x;
    max.y = (-(pWork->m_DispY - SCREEN_CENTER_Y) + pWork->getDispSize().y * bottom) * m_Scale + m_Offset.y;
    pos[0].set(min.x, min.y, min.z, 1.0f);
    pos[1].set(max.x, min.y, min.z, 1.0f);
    pos[2].set(min.x, max.y, min.z, 1.0f);
    pos[3].set(max.x, max.y, min.z, 1.0f);
    getViewMtx(view);
    view.m[3][0] = 0.0f;
    view.m[3][1] = 0.0f;
    view.m[3][2] = 0.0f;
    MtxInverse(inv, view);
    for (u16 i = 0; i < ARRAY_NUM(pos); i++) {
        MtxApply(pos[i].v, inv.m, pos[i].v);
        sceVu0AddVector(pos[i], pos[i], m_WorldPos.v);
        pos[i].w = 1.0f;
    }
    info.m_Uv[0] = pWork->m_U1;
    info.m_Uv[1] = pWork->m_V1;
    info.m_Uv[2] = pWork->m_U0;
    info.m_Uv[3] = pWork->m_V0;
    GP_FT4_WORK *p = (GP_FT4_WORK *)Gp_draw_polyFT4((const f32 (*)[4])pos, pWork->m_DispColor.rgba, 0, pTex, STENCIL_COCKPIT_ADDR, 0x1CF0, &info, OT_TYPE_6, m_OtNo);
    if (p) {
        p->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL);
    }
}

void cIDBase::setMessageFont(u8 no) {
    u8 palette = no / 10;
    switch (no % 10) {
    case 1:
        MessDrawFont.setFont(cMessDrawFont::FONT_BLACK, palette);
        break;
    case 2:
        MessDrawFont.setFont(cMessDrawFont::FONT_BEIGE, palette);
        break;
    case 3:
        MessDrawFont.setFont(cMessDrawFont::FONT_GREY, palette);
        break;
    case 4:
        MessDrawFont.setFont(cMessDrawFont::FONT_BROWN, palette);
        break;
    case 5:
        MessDrawFont.setFont(cMessDrawFont::FONT_GREY_STRONG, palette);
        break;
    case 6:
        MessDrawFont.setFont(cMessDrawFont::FONT_BEIGE_BRIGHT, palette);
        break;
    case 7:
        MessDrawFont.setFont(cMessDrawFont::FONT_DARK_GREY, palette);
        break;
    default:
        MessDrawFont.setFont(cMessDrawFont::FONT_LIGHT_BLUE, palette);
        break;
    }
}

void cIDBase::resetAnim() {
    m_AnimCount = 0;
    field_0x1d = 0;
    field_0x1e = 0;
    if (m_pWork) {
        for (int i = 0; i < m_WorkNum; i++) {
            cIDWork *pWork = &m_pWork[i];
            if (pWork) {
                if (flagTest(pWork->m_Flag, cIDWork::NO_RANDOM_START)) {
                    pWork->m_TexCount = irand() % 9999;
                    pWork->m_PosCount = irand() % 9999;
                    pWork->m_RotCount = irand() % 9999;
                    pWork->m_ColorCount = irand() % 9999;
                    pWork->m_ScaleCount = irand() % 9999;
                } else {
                    pWork->resetCount();
                }
                setTexAnim(pWork);
                setPosAnim(pWork);
                setScaleAnim(pWork);
                setRotAnim(pWork);
                setColorAnim(pWork);
            }
        }
    }
}

void cIDBase::restartAnim() {
    resetAnim();
    m_IsAnim = 1;
}

void cIDBase::setTexAnim(cIDWork *pWork) {
    pWork->m_TexCount = 0;
    pWork->offFlag(cIDWork::FLAG_TEX_END);
}

/* the length of the straight line between two points */
static inline f32 getDistance(const cIDPoint &a, const cIDPoint &b) {
    f32 x = a.x - b.x;
    f32 y = a.y - b.y;
    x = fpuAbs(x);
    y = fpuAbs(y);
    return fpuSqrt(x * x + y * y);
}

/* an animation needs more than one key */
static inline bool isAnim(int keyNum) {
    return keyNum >= 2;
}

/* and a way more than one point */
static inline bool isWay(int keyNum, int num) {
    return keyNum >= 2 && num >= 2;
}

void cIDBase::setPosAnim(cIDWork *pWork) {
    cIDParam *pParam = pWork->m_pParam;
    int keyNum = pParam->m_PosKeyNum;
    int num = pParam->m_PosNum;
    pWork->m_PosCount = 0;
    if (pParam->m_PosAnimOff == 0) {
        pWork->setFlag(cIDWork::FLAG_POS_END, !isWay(keyNum, num));
    }
    pWork->m_PosLength = 0.0f;
    for (int i = 0; i < num - 3; i++) {
        cIDPoint *p = &pWork->m_pPos[i];
        pWork->m_PosLength += getDistance(p[1], p[2]);
    }
}

void cIDBase::setScaleAnim(cIDWork *pWork) {
    cIDParam *pParam = pWork->m_pParam;
    int keyNum = pParam->m_ScaleKeyNum;
    pWork->m_ScaleCount = 0;
    if (pParam->m_ScaleAnimOff == 0) {
        pWork->setFlag(cIDWork::FLAG_SCALE_END, !isAnim(keyNum));
    }
}

void cIDBase::setRotAnim(cIDWork *pWork) {
    cIDParam *pParam = pWork->m_pParam;
    int keyNum = pParam->m_RotKeyNum;
    pWork->m_RotCount = 0;
    if (pParam->m_RotAnimOff == 0) {
        pWork->setFlag(cIDWork::FLAG_ROT_END, !isAnim(keyNum));
    }
}

void cIDBase::setColorAnim(cIDWork *pWork) {
    cIDParam *pParam = pWork->m_pParam;
    int keyNum = pParam->m_ColorKeyNum;
    pWork->m_ColorCount = 0;
    if (pParam->m_ColorAnimOff == 0) {
        pWork->setFlag(cIDWork::FLAG_COLOR_END, !isAnim(keyNum));
    }
}

void cIDBase::moveTex(cIDWork *pWork) {
    cIDParam *pParam = pWork->m_pParam;
    if (!(pParam->m_Flag & cIDParam::TEX_ANIM) || (pWork->m_Flag & cIDWork::FLAG_TEX_END) || pParam->m_TexAnimOff != 0) {
        return;
    }
    int num = pParam->m_TexAnimColumns * pParam->m_TexAnimRows;
    if (pWork->m_TexCount % pParam->m_TexAnimWait == 0) {
        field_0x1d = 0;
        int no = 0;
        int count = pWork->m_TexCount / pParam->m_TexAnimWait % (num * num);
        int back = count;
        if (count >= num) {
            back = (num - 1) * 2 - pWork->m_TexCount;
        }
        switch (pParam->m_TexAnimType) {
        case ID_TEX_ANIM_FORWARD:
            no = count;
            break;
        case ID_TEX_ANIM_FORWARD_BACK:
            no = back;
            break;
        case ID_TEX_ANIM_BACK: {
            int next = count + 1;
            no = num - next;
            break;
        }
        case ID_TEX_ANIM_BACK_FORWARD: {
            int next = back + 1;
            no = num - next;
            break;
        }
        }
        int column = no % pParam->m_TexAnimColumns;
        int row = no / pParam->m_TexAnimColumns % pParam->m_TexAnimRows;
        pWork->m_U0 = (f32)column / pParam->m_TexAnimColumns;
        pWork->m_U1 = (f32)(column + 1) / pParam->m_TexAnimColumns;
        pWork->m_V0 = (f32)row / pParam->m_TexAnimRows;
        pWork->m_V1 = (f32)(row + 1) / pParam->m_TexAnimRows;
        bool isLoop = isFlag(pParam->m_Flag, cIDParam::TEX_LOOP);
        switch (pParam->m_TexAnimType) {
        case ID_TEX_ANIM_FORWARD:
        case ID_TEX_ANIM_BACK:
            if (count >= num) {
                pWork->setFlag(cIDWork::FLAG_TEX_END, !isLoop);
            }
            break;
        case ID_TEX_ANIM_FORWARD_BACK:
        case ID_TEX_ANIM_BACK_FORWARD:
            if (count >= num * 2 - 1) {
                pWork->setFlag(cIDWork::FLAG_TEX_END, !isLoop);
            }
            break;
        }
    }
    if (!flagTest(pWork->m_Flag, cIDWork::NO_STOP)) {
        pWork->m_TexCount++;
    }
}

void cIDBase::movePos(cIDWork *pWork) {
    cIDParam *pParam = pWork->m_pParam;
    if (!(pParam->m_Flag & cIDParam::POS_ANIM) || (pWork->m_Flag & cIDWork::FLAG_POS_END) || pParam->m_PosAnimOff != 0) {
        return;
    }
    int num = pParam->m_PosKeyNum;
    int end = pParam->m_PosKey[num - 1].frame;
    if (pParam->m_Flag & cIDParam::POS_LOOP) {
        if (pWork->m_PosCount > end) {
            pWork->m_PosCount = 0;
        }
    } else {
        if (pWork->m_PosCount > end) {
            pWork->m_Flag |= cIDWork::FLAG_POS_END;
            return;
        }
    }
    f32 rate = getKeyValue(pWork->m_PosCount, num, pWork->m_pPosKey);
    f32 x;
    f32 y;
    int isPos = 0;
    switch (pParam->m_PosAnimType) {
    case ID_POS_ANIM_CURVE:
        isPos = getPosCurve(&x, &y, pWork, rate);
        break;
    case ID_POS_ANIM_LINE:
        isPos = getPosLine(&x, &y, pWork, rate);
        break;
    }
    if (isPos) {
        pWork->m_X = pWork->m_pParam->m_X + (x - SCREEN_CENTER_X);
        pWork->m_Y = pWork->m_pParam->m_Y + (y - SCREEN_CENTER_Y);
    }
    if (!flagTest(pWork->m_Flag, cIDWork::NO_STOP)) {
        pWork->m_PosCount++;
    }
}

void cIDBase::moveScale(cIDWork *pWork) {
    cIDParam *pParam = pWork->m_pParam;
    if (!(pParam->m_Flag & cIDParam::SCALE_ANIM) || (pWork->m_Flag & cIDWork::FLAG_SCALE_END) || pParam->m_ScaleAnimOff != 0) {
        return;
    }
    int num = pParam->m_ScaleKeyNum;
    int end = pParam->m_ScaleKey[num - 1].frame;
    if (pParam->m_Flag & cIDParam::SCALE_LOOP) {
        if (pWork->m_ScaleCount > end) {
            pWork->m_ScaleCount = 0;
        }
    } else {
        if (pWork->m_ScaleCount > end) {
            pWork->m_Flag |= cIDWork::FLAG_SCALE_END;
            return;
        }
    }
    pWork->m_ScaleY = pWork->m_ScaleX = getKeyValue(pWork->m_ScaleCount, num, pWork->m_pScaleKey);
    if (!flagTest(pWork->m_Flag, cIDWork::NO_STOP)) {
        pWork->m_ScaleCount++;
    }
}

/* it runs by the count of the size, and the count of the turn is only kept */
void cIDBase::moveRot(cIDWork *pWork) {
    cIDParam *pParam = pWork->m_pParam;
    if (!(pParam->m_Flag & cIDParam::ROT_ANIM) || (pWork->m_Flag & cIDWork::FLAG_ROT_END) || pParam->m_RotAnimOff != 0) {
        return;
    }
    int num = pParam->m_RotKeyNum;
    int end = pParam->m_RotKey[num - 1].frame;
    if (pParam->m_Flag & cIDParam::ROT_LOOP) {
        if (pWork->m_ScaleCount > end) {
            pWork->m_ScaleCount = 0;
        }
    } else {
        if (pWork->m_ScaleCount > end) {
            pWork->m_Flag |= cIDWork::FLAG_ROT_END;
            return;
        }
    }
    pWork->m_Rot = getKeyValue(pWork->m_ScaleCount, num, pWork->m_pRotKey) * 360.0f;
    if (!flagTest(pWork->m_Flag, cIDWork::NO_STOP)) {
        pWork->m_RotCount++;
    }
}

void cIDBase::moveColor(cIDWork *pWork) {
    cIDParam *pParam = pWork->m_pParam;
    if (!(pParam->m_Flag & cIDParam::COLOR_ANIM) || (pWork->m_Flag & cIDWork::FLAG_COLOR_END) || pParam->m_ColorAnimOff != 0) {
        return;
    }
    int num = pParam->m_ColorKeyNum;
    int end = pParam->m_ColorKey[num - 1].frame;
    if (pParam->m_Flag & cIDParam::COLOR_LOOP) {
        if (pWork->m_ColorCount > end) {
            pWork->m_ColorCount = 0;
        }
    } else {
        if (pWork->m_ColorCount > end) {
            pWork->m_Flag |= cIDWork::FLAG_COLOR_END;
            return;
        }
    }
    f32 rate = getKeyValue(pWork->m_ColorCount, num, pWork->m_pColorKey);
    pWork->m_Color.c.r = (u8)(pParam->m_Color.c.r * (1.0f - rate) + pParam->m_ColorEnd.c.r * rate);
    pWork->m_Color.c.g = (u8)(pParam->m_Color.c.g * (1.0f - rate) + pParam->m_ColorEnd.c.g * rate);
    pWork->m_Color.c.b = (u8)(pParam->m_Color.c.b * (1.0f - rate) + pParam->m_ColorEnd.c.b * rate);
    pWork->m_Color.c.a = (u8)(pParam->m_Color.c.a * (1.0f - rate) + pParam->m_ColorEnd.c.a * rate);
    if (!flagTest(pWork->m_Flag, cIDWork::NO_STOP)) {
        pWork->m_ColorCount++;
    }
}

int cIDBase::searchKey(s16 frame, int num, cIDKey *pKey) {
    if (num == 0) {
        return -1;
    }
    if (pKey[0].frame >= frame) {
        return -1;
    }
    int i;
    for (i = 1; i < num; i++) {
        if (pKey[i].frame >= frame) {
            i--;
            break;
        }
    }
    return i;
}

f32 cIDBase::getKeyRate(s16 frame, int no, cIDKey *pKey) {
    cIDKey *pFrom = &pKey[no];
    cIDKey *pTo = pFrom + 1;
    f32 now = frame - pFrom->frame;
    f32 length = pTo->frame - pFrom->frame;
    f32 out = pFrom->speedOut / 4096.0f;
    f32 in = pTo->speedIn / 4096.0f;
    f32 rate = now / length;
    return ESLib::ESHermite(rate, 0.0f, 1.0f, out, in);
}

f32 cIDBase::getKeyValue(s16 frame, int num, cIDKey *pKey) {
    int no = searchKey(frame, num, pKey);
    if (no < 0) {
        return 0.0f;
    }
    return pKey[no].value + (pKey[no + 1].value - pKey[no].value) * getKeyRate(frame, no, pKey);
}

int cIDBase::getPosCurve(f32 *pX, f32 *pY, cIDWork *pWork, f32 rate) {
    f32 length[cIDParam::POS_KEY_NUM * 2];

    if (rate > 1.0f) {
        return 0;
    }
    int num = pWork->m_pParam->m_PosNum;
    int i;
    f32 to = 0.0f;
    for (i = 1; i < num - 2; i++) {
        to = rate * pWork->m_PosLength;
        length[i] = getDistance(pWork->m_pPos[i], pWork->m_pPos[i + 1]) + length[i - 1];
        if (length[i] > to) {
            break;
        }
    }
    if (num >= 4) {
        f32 t = (to - length[i - 1]) / (length[i] - length[i - 1]);
        cIDPoint *p = pWork->m_pPos;
        *pX = ESLib::ESCatMullRom(t, p[i - 1].x, p[i].x, p[i + 1].x, p[i + 2].x);
        *pY = ESLib::ESCatMullRom(t, p[i - 1].y, p[i].y, p[i + 1].y, p[i + 2].y);
        return 1;
    }
    return 0;
}

int cIDBase::getPosLine(f32 *pX, f32 *pY, cIDWork *pWork, f32 rate) {
    f32 length[cIDParam::POS_KEY_NUM * 2];

    if (rate > 1.0f) {
        return 0;
    }
    int num = pWork->m_pParam->m_PosNum;
    int i;
    f32 to = 0.0f;
    for (i = 1; i < num - 2; i++) {
        to = rate * pWork->m_PosLength;
        length[i] = getDistance(pWork->m_pPos[i], pWork->m_pPos[i + 1]) + length[i - 1];
        if (length[i] > to) {
            break;
        }
    }
    if (num >= 4) {
        f32 t = (to - length[i - 1]) / (length[i] - length[i - 1]);
        cIDPoint *p = pWork->m_pPos;
        *pX = p[i].x + (p[i + 1].x - p[i].x) * t;
        *pY = p[i].y + (p[i + 1].y - p[i].y) * t;
        return 1;
    }
    return 0;
}

void cIDBase::restartWorkAnim(cIDWork *pWork, u16 isEnd) {
    m_AnimCount = 0;
    field_0x1d = 0;
    field_0x1e = 0;
    if (pWork == 0) {
        return;
    }
    pWork->resetCount();
    setTexAnim(pWork);
    setPosAnim(pWork);
    setScaleAnim(pWork);
    setRotAnim(pWork);
    setColorAnim(pWork);
    moveTex(pWork);
    movePos(pWork);
    moveScale(pWork);
    moveRot(pWork);
    moveColor(pWork);
    if (isEnd == 0) {
        pWork->clearEnd();
    } else {
        pWork->m_Flag |= cIDWork::FLAG_TEX_END | cIDWork::FLAG_POS_END | cIDWork::FLAG_SCALE_END | cIDWork::FLAG_ROT_END | cIDWork::FLAG_COLOR_END;
    }
    for (int i = 0; i < m_WorkNum; i++) {
        if (pWork == m_pWork[i].m_pParent) {
            cIDWork *pChild = &m_pWork[i];
            pChild->resetCount();
            setTexAnim(pChild);
            setPosAnim(pChild);
            setScaleAnim(pChild);
            setRotAnim(pChild);
            setColorAnim(pChild);
            moveTex(pChild);
            movePos(pChild);
            moveScale(pChild);
            moveRot(pChild);
            moveColor(pChild);
            pChild->clearEnd();
        }
    }
}

inline void cMessDrawFont::setFlag(int flag, int on) {
    if (on) {
        m_Flag |= flag;
    } else {
        m_Flag &= ~flag;
    }
}
