#include <new>
#include "cCockRader.h"
#include "cObjBaseArray.h"
#include "cPlBase.h"
#include "fpu.h"
#include "gp.h"
#include "include_asm.h"
#include "memory.h"
#include "mtx.h"
#include "objId.h"
#include "packet.h"

/* where each mark lies in the picture: left, top, right, bottom */
static const f32 s_MarkUv[cCockRader::MARK_NUM][4] = {
    {0.875f, 0.125f, 0.99f, 0.1875f},
    {0.87f, 0.5574f, 0.99f, 0.6164f},
    {0.875f, 0.1875f, 0.99f, 0.25f},
    {0.875f, 0.0f, 0.99f, 0.0625f},
    {0.855f, 0.3166f, 0.99f, 0.3949f},
    {0.875f, 0.0625f, 0.99f, 0.125f},
    {0.875f, 0.25f, 0.99f, 0.3125f},
};

/* the size of MARK_EM */
struct SCALE_KEY {
    f32 frame; /* 0x0 */
    f32 scale; /* 0x4 */
};
static const SCALE_KEY s_ScaleKey[] = {
    {0.0f, 0.0f}, {2.0f, 1.0f}, {3.0f, 1.0f}, {12.0f, 0.0f}, {16.0f, 0.0f},
};

/* the colour of MARK_EM */
struct COLOR_KEY {
    u8 frame; /* 0x0 */
    u8 a;     /* 0x1 */
    u8 r;     /* 0x2 */
    u8 g;     /* 0x3 */
    u8 b;     /* 0x4 */
};
static const COLOR_KEY s_ColorKey[] = {
    {0, 0, 48, 3, 48}, {3, 128, 208, 208, 208}, {4, 128, 208, 208, 208}, {6, 0, 48, 48, 48}, {16, 0, 48, 48, 48},
};

/* GUESS: the names of the inline functions of this file */
inline s16 getMarkType(cGameObj *obj) { return obj->getRaderMark(); }
inline bool isArrow(u8 type) { return type >= cCockRader::MARK_ARROW && type <= cCockRader::MARK_ARROW_EM; }

void cCockRader::systemInit() {
    field_0x090 = 0;
    m_ID.initialize(ID_DATA_COMMON, ID_NO_RADER);
    m_ArrowID.initialize(ID_DATA_COMMON, ID_NO_RADER_ARROW);
    m_ArrowEmID.initialize(ID_DATA_COMMON, ID_NO_RADER_ARROW_EM);
    m_BackID.initialize(ID_DATA_COMMON, ID_NO_RADER_BACK);
    m_pTex = IDManager->getCommonTexAddr(ID_TEX_RADER);
}

void cCockRader::roomInit() {
    field_0x090 = 0;
    m_pPlayer = Getplayer();
    m_Range = 20.0f;
    m_ID.startAnim();
    m_ArrowID.startAnim();
    m_ArrowID.move();
    m_ArrowEmID.startAnim();
    m_ArrowEmID.move();
    m_BackID.startAnim();
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_ID.getIDWork(i);
    }
    m_pArrowWork = m_ArrowID.getIDWork(0);
    m_pArrowEmWork = m_ArrowEmID.getIDWork(0);
    m_pBackWork = m_BackID.getIDWork(0);
    m_MarkColor.rgba = ID_COLOR_DEFAULT;
    field_0x5dd = 0;
    m_AnimCount = 0;
}

void cCockRader::move() {
    int num = 0;
    cVec dir;
    cVec diff;
    cVec ang;
    f32 mtx[4][4];

    m_pPlayer = Getplayer();
    m_pArrowWork->hide();
    m_pArrowEmWork->hide();
    for (cObjBase **p = objbaseArray.begin(); p != objbaseArray.end() && num < MARK_MAX; p++) {
        cObjBase *base = *p;
        if (!isIdInRange(base->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(base->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            continue;
        }
        cGameObj *obj = (cGameObj *)*p;
        if (getMarkType(obj) == -1) {
            continue;
        }
        dir = *obj->m_pPos - *m_pPlayer->m_pPos;
        dir.y = 0.0f;
        if (fabsf(dir.x) > m_Range || fabsf(dir.z) > m_Range) {
            if (getMarkType(obj) != MARK_5 && getMarkType(obj) != MARK_6 && getMarkType(obj) != MARK_EM && getMarkType(obj) != MARK_FLASH) {
                continue;
            }
        }
        if (dir.magnitude() > m_Range) {
            if (getMarkType(obj) != MARK_5 && getMarkType(obj) != MARK_6 && getMarkType(obj) != MARK_EM && getMarkType(obj) != MARK_FLASH) {
                continue;
            }
        }
        ang = m_pPlayer->m_Rot * -1.0f;
        memset(mtx, 0, sizeof(mtx));
        mtx[0][0] = 1.0f;
        mtx[1][1] = 1.0f;
        mtx[2][2] = 1.0f;
        mtx[3][3] = 1.0f;
        sceVu0RotMatrix(mtx, mtx, ang);
        sceVu0ApplyMatrix(dir, mtx, dir);
        diff = dir - cVec(0.0f, 0.0f, 6.0f);
        if (diff.magnitude() > m_Range - 3.0f) {
            if (getMarkType(obj) != MARK_5 && getMarkType(obj) != MARK_6 && getMarkType(obj) != MARK_EM && getMarkType(obj) != MARK_FLASH) {
                continue;
            }
            if (getMarkType(obj) == MARK_FLASH || getMarkType(obj) == MARK_EM) {
                m_pArrowEmWork->offFlag(cIDWork::HIDE);
                m_Mark[num].type = MARK_ARROW_EM;
            } else {
                m_pArrowWork->offFlag(cIDWork::HIDE);
                m_Mark[num].type = MARK_ARROW;
            }
            sceVu0Normalize(dir, dir);
            f32 angle = capVu0Acos(sceVu0InnerProduct(dir, cVec(0.0f, 0.0f, 1.0f)));
            if (dir.x > 0.0f) {
                angle = -angle;
            }
            m_Mark[num].x = angle;
            num++;
            continue;
        }
        dir = dir / (m_Range - 3.0f) * 38.0f;
        m_Mark[num].x = -dir.x + 455.0f;
        m_Mark[num].y = -dir.z + 65.0f;
        f32 height = fabsf(obj->m_pPos->y - m_pPlayer->m_pPos->y);
        if (height > 0.5f && height < 3.0f) {
            f32 rate = (height - 0.5f) / 2.5f;
            m_Mark[num].color = ((u8)((1.0f - rate) * 122.0f) + 5) << 24 | 0x808080;
        } else if (height >= 3.0f) {
            m_Mark[num].color = 0x05808080;
        } else {
            m_Mark[num].color = 0x80808080;
        }
        m_Mark[num].type = obj->getRaderMark();
        if (obj->field_0x564 == OBJ_ID_EM6A) {
            m_Mark[num].color = 0x80808080;
        }
        num++;
    }
    m_MarkNum = num;
    m_pWork[1]->hide();
    m_ID.move();
    m_BackID.move();
    m_ArrowID.addAnimCount();
    m_ArrowEmID.addAnimCount();
}

void cCockRader::trans() {
    static u8 s_FlashAlpha = 0;
    GP_INFO info;
    info.m_Flag = GP_INFO::UV_RECT;

    s_FlashAlpha += 5;
    if (s_FlashAlpha > 0x80) {
        s_FlashAlpha = 0;
    }
    int i;
    f32 rate;
    i = 1;
    while (1) {
        if (m_AnimCount < s_ScaleKey[i].frame) {
            rate = (m_AnimCount - s_ScaleKey[i - 1].frame) / (s_ScaleKey[i].frame - s_ScaleKey[i - 1].frame);
            m_MarkScale = (s_ScaleKey[i].scale - s_ScaleKey[i - 1].scale) * rate + s_ScaleKey[i - 1].scale;
            break;
        }
        i++;
    }
    i = 1;
    while (1) {
        if (m_AnimCount < s_ColorKey[i].frame) {
            rate = ((f32)m_AnimCount - s_ColorKey[i - 1].frame) / (s_ColorKey[i].frame - s_ColorKey[i - 1].frame);
            s16 a = (s16)((s_ColorKey[i].a - s_ColorKey[i - 1].a) * rate);
            s16 r = (s16)((s_ColorKey[i].r - s_ColorKey[i - 1].r) * rate);
            s16 g = (s16)((s_ColorKey[i].g - s_ColorKey[i - 1].g) * rate);
            s16 b = (s16)((s_ColorKey[i].b - s_ColorKey[i - 1].b) * rate);
            m_MarkColor.c.a = s_ColorKey[i - 1].a + a;
            m_MarkColor.c.r = s_ColorKey[i - 1].r + r;
            m_MarkColor.c.g = s_ColorKey[i - 1].g + g;
            m_MarkColor.c.b = s_ColorKey[i - 1].b + b;
            break;
        }
        i++;
    }
    m_AnimCount++;
    if (m_AnimCount >= ANIM_FRAMES) {
        m_AnimCount = 0;
    }
    m_BackID.trans();
    for (int no = 1; no < MARK_NUM; no++) {
        for (i = 0; i < m_MarkNum; i++) {
            if (m_Mark[i].type == no || isArrow(m_Mark[i].type)) {
                continue;
            }
            cVec pos[4];
            cVec min;
            cVec max;
            min.v = V0001;
            max.v = V0001;
            u32 color = m_Mark[i].color;
            switch (m_Mark[i].type) {
            case MARK_6:
                min.x = m_Mark[i].x - 4.3f;
                min.y = m_Mark[i].y - 4.3f;
                max.x = m_Mark[i].x + 4.3f;
                max.y = m_Mark[i].y + 4.3f;
                break;
            case MARK_5:
                min.x = m_Mark[i].x - 3.5f;
                min.y = m_Mark[i].y - 3.5f;
                max.x = m_Mark[i].x + 3.5f;
                max.y = m_Mark[i].y + 3.5f;
                break;
            case MARK_FLASH:
                min.x = m_Mark[i].x - 10.0f;
                min.y = m_Mark[i].y - 10.0f;
                max.x = m_Mark[i].x + 10.0f;
                max.y = m_Mark[i].y + 10.0f;
                color = s_FlashAlpha << 24 | 0x808080;
                break;
            case MARK_EM:
                min.x = m_Mark[i].x - m_MarkScale * 7.0f;
                min.y = m_Mark[i].y - m_MarkScale * 7.0f;
                max.x = m_Mark[i].x + m_MarkScale * 7.0f;
                max.y = m_Mark[i].y + m_MarkScale * 7.0f;
                color = m_MarkColor.rgba;
                break;
            default:
                min.x = m_Mark[i].x - 2.0f;
                min.y = m_Mark[i].y - 2.0f;
                max.x = m_Mark[i].x + 2.0f;
                max.y = m_Mark[i].y + 2.0f;
                break;
            }
            pos[0].set(min.x, min.y, 0.0f, 1.0f);
            pos[1].set(max.x, min.y, 0.0f, 1.0f);
            pos[2].set(min.x, max.y, 0.0f, 1.0f);
            pos[3].set(max.x, max.y, 0.0f, 1.0f);
            info.m_Uv[0] = s_MarkUv[m_Mark[i].type][0];
            info.m_Uv[1] = s_MarkUv[m_Mark[i].type][1];
            info.m_Uv[2] = s_MarkUv[m_Mark[i].type][2];
            info.m_Uv[3] = s_MarkUv[m_Mark[i].type][3];
            GP_FT4_WORK *pWork = (GP_FT4_WORK *)Gp_draw_polyFT4((const f32 (*)[4])pos, color, 1, m_pTex, STENCIL_COCKPIT_ADDR, 0x1CF0, &info, OT_TYPE_6, 5);
            if (pWork) {
                pWork->test.data = 0x3001D;
            }
            if (m_Mark[i].type == MARK_FLASH) {
                m_Mark[i].type = MARK_EM_NEXT;
                i--;
            }
        }
    }
    for (i = 0; i < m_MarkNum; i++) {
        if (m_Mark[i].type < MARK_ARROW || m_Mark[i].type > MARK_ARROW_EM) {
            continue;
        }
        switch (m_Mark[i].type) {
        case MARK_ARROW:
            m_pArrowWork->m_Rot = m_Mark[i].x;
            m_ArrowID.move();
            m_ArrowID.trans();
            break;
        case MARK_ARROW_EM:
            m_pArrowEmWork->m_Rot = m_Mark[i].x;
            m_ArrowEmID.move();
            m_ArrowEmID.trans();
            break;
        }
    }
    m_ID.trans();
}
