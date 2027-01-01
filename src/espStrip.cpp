#include <new>
#include "espStrip.h"
#include "cCamera.h"
#include "cHeap.h"
#include "cModel.h"
#include "cSpline.h"
#include "display.h"
#include "memory.h"
#include "mtx.h"
#include "texture.h"

espStrip::~espStrip() {
    if (m_pColorPacket[0]) {
        cHeap::owner(m_pColorPacket[0])->free(m_pColorPacket[0]);
    }
    if (m_pColorPacket[1]) {
        cHeap::owner(m_pColorPacket[1])->free(m_pColorPacket[1]);
    }
    if (m_pPacket[0]) {
        cHeap::owner(m_pPacket[0])->free(m_pPacket[0]);
    }
    if (m_pPacket[1]) {
        cHeap::owner(m_pPacket[1])->free(m_pPacket[1]);
    }
    if (m_pPoint) {
        cHeap::owner(m_pPoint)->free(m_pPoint);
    }
    if (m_pPoint2) {
        cHeap::owner(m_pPoint2)->free(m_pPoint2);
    }
}

int espStrip::createBuffer(tagEFF_PARAM *pParam, u32 num) {
    u32 size;
    if (m_StripFlag & STRIP_COLORS) {
        size = num * sizeof(ESP_STRIP_COLOR_PACKET::POINT) + PACKET_ALLOC_SIZE;
        m_pColorPacket[0] = (ESP_STRIP_COLOR_PACKET *)_MemoryAlloc(size, 16, EspHeap);
        if (!m_pColorPacket[0]) {
            return 0;
        }
        m_pColorPacket[1] = (ESP_STRIP_COLOR_PACKET *)_MemoryAlloc(size, 16, EspHeap);
        if (!m_pColorPacket[1]) {
            return 0;
        }
    } else {
        size = num * sizeof(ESP_STRIP_PACKET::POINT) + PACKET_ALLOC_SIZE;
        m_pPacket[0] = (ESP_STRIP_PACKET *)_MemoryAlloc(size, 16, EspHeap);
        if (!m_pPacket[0]) {
            return 0;
        }
        m_pPacket[1] = (ESP_STRIP_PACKET *)_MemoryAlloc(size, 16, EspHeap);
        if (!m_pPacket[1]) {
            return 0;
        }
    }
    size = num * sizeof(cVec);
    m_pPoint = (cVec *)_MemoryAlloc(size, 16, EspHeap);
    if (!m_pPoint) {
        return 0;
    }
    for (u32 i = 0; i < num; i++) {
        m_pPoint[i].set(0.0f, 0.0f, 0.0f, 1.0f);
    }
    if (m_StripFlag & STRIP_SECOND_ROW) {
        size = num * sizeof(cVec);
        m_pPoint2 = (cVec *)_MemoryAlloc(size, 16, EspHeap);
        if (!m_pPoint2) {
            return 0;
        }
        for (u32 i = 0; i < num; i++) {
            m_pPoint2[i].set(0.0f, 0.0f, 0.0f, 1.0f);
        }
    }
    if (m_PatCols != 1 || m_PatRows != 1 || m_ScrollSpeed != 0.0f) {
        m_StripFlag |= STRIP_PICTURE;
    }
    m_DivNum = 1;
    return 1;
}

esp09::esp09() {
}

esp09::~esp09() {
}

int esp09::setup(tagEFF_PARAM *pParam) {
    m_PointNum = m_pEst->m_ParamB[1];
    if (m_PointNum > POINT_NUM_MAX || m_PointNum == 0) {
        m_PointNum = POINT_NUM_DEFAULT;
    }
    if (!espStrip::createBuffer(pParam, m_PointNum)) {
        return 0;
    }
    cVec pos = getWorldTranslation();
    for (int i = 0; i < m_PointNum; i++) {
        m_pPoint[i] = pos;
        m_pPacket[0]->regs.rgbaq.data = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, PACKET_Q_ONE);
        m_pPacket[0]->regs.rgbaq.addr = SCE_GS_RGBAQ;
        m_pPacket[1]->regs.rgbaq.data = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, PACKET_Q_ONE);
        m_pPacket[1]->regs.rgbaq.addr = SCE_GS_RGBAQ;
        f32 s = 1.0f;
        if (m_Flag & FLAG_FLIP_S) {
            s = -1.0f;
        }
        f32 t = 1.0f;
        if (!(m_Flag & FLAG_FLIP_T)) {
            t = -1.0f;
        }
        m_pPacket[0]->points.point[i].side[0].st.s = 0.0f;
        m_pPacket[0]->points.point[i].side[0].st.t = t * i / (m_PointNum - 1) * m_RepeatT;
        m_pPacket[0]->points.point[i].side[0].st.addr = SCE_GS_ST;
        m_pPacket[0]->points.point[i].side[1].st.s = s;
        m_pPacket[0]->points.point[i].side[1].st.t = m_pPacket[0]->points.point[i].side[0].st.t;
        m_pPacket[0]->points.point[i].side[1].st.addr = SCE_GS_ST;
        m_pPacket[1]->points.point[i].side[0].st.s = 0.0f;
        m_pPacket[1]->points.point[i].side[0].st.t = m_pPacket[0]->points.point[i].side[0].st.t;
        m_pPacket[1]->points.point[i].side[0].st.addr = SCE_GS_ST;
        m_pPacket[1]->points.point[i].side[1].st.s = s;
        m_pPacket[1]->points.point[i].side[1].st.t = m_pPacket[0]->points.point[i].side[0].st.t;
        m_pPacket[1]->points.point[i].side[1].st.addr = SCE_GS_ST;
    }
    cMatrix mtx; /* not used */
    MtxCopy(mtx, getWorldMatrix());
    cVec zero;
    MtxSetTrans(mtx, zero);
    m_DivNum = (u8)m_pEst->m_ParamB[0] + 1;
    if (m_pEst->m_ParamB[2]) {
        m_StripFlag |= STRIP_THIN_ENDS;
    }
    return 1;
}

void esp09::update() {
    espStrip::update();
    for (int i = m_PointNum - 1; i > 0; i--) {
        m_pPoint[i] = m_pPoint[i - 1];
    }
    m_pPoint[0] = getWorldTranslation();
    if (!(m_Flag & FLAG_DEPTH)) {
        for (int i = 0; i < m_PointNum - 1; i++) {
            m_pPoint[i].z = STRIP_Z_FRONT;
        }
    }
}

void espStrip::update() {
    espBase::update();
    if (m_ScrollSpeed != 0.0f) {
        m_Scroll += m_ScrollSpeed;
        if (m_Scroll > 1.0f) {
            m_Scroll -= 1.0f;
        }
        if (m_Scroll < 0.0f) {
            m_Scroll += 1.0f;
        }
    }
}

void espStrip::Trans() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (m_pObj && m_pObj->m_ModelFlag & cModel::MODEL_NO_CLIP_OUT && !isFlag(BIT_OWN_ALPHA)) {
        return;
    }
    if (m_DivNum != 1) {
        TransSmooth();
        return;
    }
    f32 rate = getFadeRate();
    if (m_StripFlag & STRIP_COLORS) {
        u32 pointSize = m_PointNum * sizeof(ESP_STRIP_COLOR_PACKET::POINT) + PACKET_POINTS_SIZE;
        u32 size = m_PointNum * sizeof(ESP_STRIP_COLOR_PACKET::POINT) + PACKET_SIZE;
        ESP_STRIP_COLOR_PACKET *pPacket;
        if (Sys.m_FrameNo & 1) {
            pPacket = m_pColorPacket[0];
        } else {
            pPacket = m_pColorPacket[1];
        }
        u32 qwc = (size >> 4) - 1;
        pPacket->vif[0] = VIF1_NOP;
        pPacket->dma = DMA_TAG_CNT | qwc;
        pPacket->vif[1] = VIF1_DIRECT | qwc;
        ESP_STRIP_REGS *pRegs = &pPacket->regs;
        pRegs->gif = SCE_GIF_SET_TAG(7, 1, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
        pRegs->gifRegs[0] = SCE_GIF_PACKED_AD;
        pRegs->gifRegs[1] = 0;
        if (m_Flag & FLAG_NO_DEPTH_TEST) {
            pRegs->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS);
        } else {
            pRegs->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL);
        }
        pRegs->test.addr = SCE_GS_TEST_1;
        setAlphaReg(&pRegs->alpha);
        pRegs->clamp.data = 0;
        pRegs->clamp.addr = SCE_GS_CLAMP_1;
        int type = m_Layer >= LAYER_COCKPIT ? cVram::TYPE_COCKPIT : cVram::TYPE_ALPHA;
        int texNo = cVram_work.load(m_pTim2, type);
        pRegs->tex0.data = cVram_work.getTex0(texNo);
        pRegs->tex0.addr = SCE_GS_TEX0_1;
        if (m_pEst->m_Flag2 & EST_DATA::FLAG2_WRITE_ALPHA) {
            pRegs->frame.data = SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0);
        } else {
            pRegs->frame.data = SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000);
        }
        pRegs->frame.addr = SCE_GS_FRAME_1;
        ESP_COLOR color = m_Color * 128.0f;
        color.clamp(0.0f, 255.0f);
        if (m_pObj && !isFlag(BIT_OWN_ALPHA)) {
            color.a *= m_pObj->getAlpha();
        } else {
            color.a *= rate;
        }
        pRegs->rgbaq.data = SCE_GS_SET_RGBAQ((u8)color.r, (u8)color.g, (u8)color.b, (u8)color.a, PACKET_Q_ONE);
        pRegs->rgbaq.addr = SCE_GS_RGBAQ;
        bool isMasked = isFlagClear(m_Flag, FLAG_NO_DEPTH_WRITE);
        pRegs->zbuf.data = SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, isMasked);
        pRegs->zbuf.addr = SCE_GS_ZBUF_1;
        ESP_STRIP_COLOR_PACKET::POINTS *pPoints = &pPacket->points;
        pPoints->gif = SCE_GIF_SET_TAG(((pointSize >> 4) - 1) | GIF_EOP, 0, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
        pPoints->gifRegs[0] = SCE_GIF_PACKED_AD;
        pPoints->gifRegs[1] = 0;
        bool isDepth = isFlagOn(m_Flag, FLAG_DEPTH);
        cMatrix mtx;
        if (isDepth) {
            MtxCopy(mtx, CamWork()->m_ScreenMtx);
        } else {
            mtx.setUnit();
            mtx.m[3][0] = 0x800 - DISPLAY_W / 2;
            mtx.m[3][1] = 0x800 - DISPLAY_H / 2;
        }
        cVec scale = getLocalScale();
        cVec camera = CamWork()->m_Pos;
        cVec side;
        cVec eye;
        cVec dir;
        f32 width = scale.y; /* half of it; scale.y at the newest point, scale.x at the other end */
        f32 step = (scale.x - scale.y) / m_PointNum;
        if (m_StripFlag & STRIP_THIN_ENDS) {
            step *= 2.0f;
        }
        if (!isDepth) {
            eye.x = 0.0f;
            eye.y = 0.0f;
            eye.z = 1.0f;
        }
        int z;
        {
            cVec pos = m_pPoint[0];
            if (m_DepthOffset != 0.0f) {
                cVec way = pos - CamWork()->m_Pos;
                pos += way.normalize() * m_DepthOffset;
            }
            sceVu0FVECTOR screen;
            sceVu0ApplyMatrix(screen, mtx, pos);
            f32 w = screen[3];
            if (w < 1.0f) {
                w = 1.0f;
            }
            z = (int)w;
            z += 50;
        }
        u8 outFlag = 6; /* ESP_OUT_...; 6: there are no two corners before the first one yet */
        for (int i = 0; i < m_PointNum; i++) {
            cVec pos = m_pPoint[i];
            if (!(m_StripFlag & STRIP_SECOND_ROW)) {
                if (i == 0) {
                    dir = m_pPoint[1] - m_pPoint[0];
                    width = scale.y;
                } else {
                    dir = m_pPoint[i] - m_pPoint[i - 1];
                    if (m_StripFlag & STRIP_THIN_ENDS) {
                        if (i < m_PointNum / 2) {
                            width += step;
                        } else {
                            width -= step;
                            if (width < 0.0f) {
                                width = 0.0f;
                            }
                        }
                    } else {
                        width += step;
                    }
                }
                if (isDepth) {
                    eye = pos - camera;
                }
                VecCross(side.v, eye, dir);
                VecNormalize(side.v);
                VecScale(side.v, width);
                pos.x -= side.x;
                pos.y -= side.y;
                pos.z -= side.z;
            }
            sceVu0FVECTOR screen;
            sceVu0IVECTOR place;
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= ESP_OUT_NEWEST;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN)) {
                    outFlag |= ESP_OUT_NEWEST;
                } else if (y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
                    outFlag |= ESP_OUT_NEWEST;
                }
            }
            pPoints->point[i].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            if (outFlag & ESP_OUT_ANY) {
                pPoints->point[i].side[0].xyz.addr = SCE_GS_XYZ3;
            } else {
                pPoints->point[i].side[0].xyz.addr = SCE_GS_XYZ2;
            }
            outFlag <<= 1;
            if (m_StripFlag & STRIP_SECOND_ROW) {
                pos = m_pPoint2[i];
            } else {
                pos = m_pPoint[i];
                pos.x += side.x;
                pos.y += side.y;
                pos.z += side.z;
            }
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= ESP_OUT_NEWEST;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN)) {
                    outFlag |= ESP_OUT_NEWEST;
                } else if (y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
                    outFlag |= ESP_OUT_NEWEST;
                }
            }
            pPoints->point[i].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            if (outFlag & ESP_OUT_ANY) {
                pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ3;
            } else {
                pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ2;
            }
            outFlag <<= 1;
        }
        if (m_StripFlag & STRIP_PICTURE) {
            int w;
            int h;
            getTex0Size(&cVram_work.m_Tex0[texNo][Sys.m_FrameNo & 1].m_Data, &w, &h);
            f32 ds = (f32)(w / m_PatCols) / w;
            f32 dt = (f32)(h / m_PatRows) / h;
            f32 s = m_PatPicNo % m_PatCols * ds;
            f32 t = m_PatPicNo / m_PatCols * dt;
            f32 scroll = m_Scroll * dt;
            if (m_Flag & FLAG_FLIP_S) {
                s += ds;
                ds = -ds;
            }
            if (m_Flag & FLAG_FLIP_T) {
                t += dt;
                dt = -dt;
            }
            for (int i = 0; i < m_PointNum; i++) {
                pPacket->points.point[i].side[0].st.s = s;
                pPacket->points.point[i].side[0].st.t = scroll + t + dt * i / (m_PointNum - 1) * m_RepeatT;
                pPacket->points.point[i].side[0].st.addr = SCE_GS_ST;
                pPacket->points.point[i].side[1].st.s = s + ds;
                pPacket->points.point[i].side[1].st.t = pPacket->points.point[i].side[0].st.t;
                pPacket->points.point[i].side[1].st.addr = SCE_GS_ST;
            }
        }
        u64 *pReg = (u64 *)&pPacket->points.point[m_PointNum];
        putPacketReg(pReg, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 0), SCE_GS_ZBUF_1);
        putPacketReg(pReg, SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0), SCE_GS_FRAME_1);
        addOt(z, pPacket, 0);
    } else {
        u32 pointSize = m_PointNum * sizeof(ESP_STRIP_PACKET::POINT) + PACKET_POINTS_SIZE;
        u32 size = m_PointNum * sizeof(ESP_STRIP_PACKET::POINT) + PACKET_SIZE;
        ESP_STRIP_PACKET *pPacket;
        if (Sys.m_FrameNo & 1) {
            pPacket = m_pPacket[0];
        } else {
            pPacket = m_pPacket[1];
        }
        u32 qwc = (size >> 4) - 1;
        pPacket->vif[0] = VIF1_NOP;
        pPacket->dma = DMA_TAG_CNT | qwc;
        pPacket->vif[1] = VIF1_DIRECT | qwc;
        ESP_STRIP_REGS *pRegs = &pPacket->regs;
        pRegs->gif = SCE_GIF_SET_TAG(7, 1, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
        pRegs->gifRegs[0] = SCE_GIF_PACKED_AD;
        pRegs->gifRegs[1] = 0;
        if (m_Flag & FLAG_NO_DEPTH_TEST) {
            pRegs->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS);
        } else {
            pRegs->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL);
        }
        pRegs->test.addr = SCE_GS_TEST_1;
        setAlphaReg(&pRegs->alpha);
        pRegs->clamp.data = 0;
        pRegs->clamp.addr = SCE_GS_CLAMP_1;
        int type = m_Layer >= LAYER_COCKPIT ? cVram::TYPE_COCKPIT : cVram::TYPE_ALPHA;
        int texNo = cVram_work.load(m_pTim2, type);
        pRegs->tex0.data = cVram_work.getTex0(texNo);
        pRegs->tex0.addr = SCE_GS_TEX0_1;
        if (m_pEst->m_Flag2 & EST_DATA::FLAG2_WRITE_ALPHA) {
            pRegs->frame.data = SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0);
        } else {
            pRegs->frame.data = SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000);
        }
        pRegs->frame.addr = SCE_GS_FRAME_1;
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
        pRegs->rgbaq.data = SCE_GS_SET_RGBAQ((u8)color.r, (u8)color.g, (u8)color.b, (u8)color.a, PACKET_Q_ONE);
        pRegs->rgbaq.addr = SCE_GS_RGBAQ;
        bool isMasked = isFlagClear(m_Flag, FLAG_NO_DEPTH_WRITE);
        pRegs->zbuf.data = SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, isMasked);
        pRegs->zbuf.addr = SCE_GS_ZBUF_1;
        ESP_STRIP_PACKET::POINTS *pPoints = &pPacket->points;
        pPoints->gif = SCE_GIF_SET_TAG(((pointSize >> 4) - 1) | GIF_EOP, 0, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
        pPoints->gifRegs[0] = SCE_GIF_PACKED_AD;
        pPoints->gifRegs[1] = 0;
        bool isDepth = isFlagOn(m_Flag, FLAG_DEPTH);
        cMatrix mtx;
        if (isDepth) {
            MtxCopy(mtx, CamWork()->m_ScreenMtx);
        } else {
            mtx.setUnit();
            mtx.m[3][0] = 0x800 - DISPLAY_W / 2;
            mtx.m[3][1] = 0x800 - DISPLAY_H / 2;
        }
        cVec scale = getLocalScale();
        cVec camera = CamWork()->m_Pos;
        cVec side;
        cVec eye;
        cVec dir;
        f32 width = scale.y; /* half of it; scale.y at the newest point, scale.x at the other end */
        f32 step = (scale.x - scale.y) / m_PointNum;
        if (m_StripFlag & STRIP_THIN_ENDS) {
            step *= 2.0f;
        }
        if (!isDepth) {
            eye.x = 0.0f;
            eye.y = 0.0f;
            eye.z = 1.0f;
        }
        int z;
        {
            cVec pos = m_pPoint[0];
            if (m_DepthOffset != 0.0f) {
                cVec way = pos - CamWork()->m_Pos;
                pos += way.normalize() * m_DepthOffset;
            }
            sceVu0FVECTOR screen;
            sceVu0ApplyMatrix(screen, mtx, pos);
            f32 w = screen[3];
            if (w < 1.0f) {
                w = 1.0f;
            }
            z = (int)w;
            z += 50;
        }
        u8 outFlag = 6; /* ESP_OUT_...; 6: there are no two corners before the first one yet */
        for (int i = 0; i < m_PointNum; i++) {
            cVec pos = m_pPoint[i];
            if (!(m_StripFlag & STRIP_SECOND_ROW)) {
                if (i == 0) {
                    dir = m_pPoint[1] - m_pPoint[0];
                    width = scale.y;
                } else {
                    dir = m_pPoint[i] - m_pPoint[i - 1];
                    if (m_StripFlag & STRIP_THIN_ENDS) {
                        if (i < m_PointNum / 2) {
                            width += step;
                        } else {
                            width -= step;
                            if (width < 0.0f) {
                                width = 0.0f;
                            }
                        }
                    } else {
                        width += step;
                    }
                }
                if (isDepth) {
                    eye = pos - camera;
                }
                VecCross(side.v, eye, dir);
                VecNormalize(side.v);
                VecScale(side.v, width);
                pos.x -= side.x;
                pos.y -= side.y;
                pos.z -= side.z;
            }
            sceVu0FVECTOR screen;
            sceVu0IVECTOR place;
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= ESP_OUT_NEWEST;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN)) {
                    outFlag |= ESP_OUT_NEWEST;
                } else if (y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
                    outFlag |= ESP_OUT_NEWEST;
                }
            }
            pPoints->point[i].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            if (outFlag & ESP_OUT_ANY) {
                pPoints->point[i].side[0].xyz.addr = SCE_GS_XYZ3;
            } else {
                pPoints->point[i].side[0].xyz.addr = SCE_GS_XYZ2;
            }
            outFlag <<= 1;
            if (m_StripFlag & STRIP_SECOND_ROW) {
                pos = m_pPoint2[i];
            } else {
                pos = m_pPoint[i];
                pos.x += side.x;
                pos.y += side.y;
                pos.z += side.z;
            }
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= ESP_OUT_NEWEST;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN)) {
                    outFlag |= ESP_OUT_NEWEST;
                } else if (y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
                    outFlag |= ESP_OUT_NEWEST;
                }
            }
            pPoints->point[i].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            if (outFlag & ESP_OUT_ANY) {
                pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ3;
            } else {
                pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ2;
            }
            outFlag <<= 1;
        }
        if (m_StripFlag & STRIP_PICTURE) {
            int w;
            int h;
            getTex0Size(&cVram_work.m_Tex0[texNo][Sys.m_FrameNo & 1].m_Data, &w, &h);
            f32 ds = (f32)(w / m_PatCols) / w;
            f32 dt = (f32)(h / m_PatRows) / h;
            f32 s = m_PatPicNo % m_PatCols * ds;
            f32 t = m_PatPicNo / m_PatCols * dt;
            f32 scroll = m_Scroll * dt;
            if (m_Flag & FLAG_FLIP_S) {
                s += ds;
                ds = -ds;
            }
            if (m_Flag & FLAG_FLIP_T) {
                t += dt;
                dt = -dt;
            }
            for (int i = 0; i < m_PointNum; i++) {
                pPacket->points.point[i].side[0].st.s = s;
                pPacket->points.point[i].side[0].st.t = scroll + t + dt * i / (m_PointNum - 1) * m_RepeatT;
                pPacket->points.point[i].side[0].st.addr = SCE_GS_ST;
                pPacket->points.point[i].side[1].st.s = s + ds;
                pPacket->points.point[i].side[1].st.t = scroll + t + dt * i / (m_PointNum - 1) * m_RepeatT;
                pPacket->points.point[i].side[1].st.addr = SCE_GS_ST;
            }
        }
        u64 *pReg = (u64 *)&pPacket->points.point[m_PointNum];
        putPacketReg(pReg, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 0), SCE_GS_ZBUF_1);
        putPacketReg(pReg, SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0), SCE_GS_FRAME_1);
        addOt(z, pPacket, 0);
    }
}

void espStrip::getSmoothPoint(cVec *pPoint, cVec &out, int no) {
    f32 rate = (f32)(no % m_DivNum) / m_DivNum;
    int first = no / m_DivNum;
    if (first == 0) {
        Spline.setBasePoint(pPoint);
        Spline.getPoint(out, rate);
    } else {
        Spline.setBasePoint(&pPoint[first - 1]);
        Spline.getPoint(out, rate + 1.0f);
    }
}

void espStrip::TransSmooth() {
    f32 rate = getFadeRate();
    if (m_StripFlag & STRIP_COLORS) {
        u32 pointSize = m_PointNum * sizeof(ESP_STRIP_COLOR_PACKET::POINT) + PACKET_POINTS_SIZE;
        u32 size = m_PointNum * sizeof(ESP_STRIP_COLOR_PACKET::POINT) + PACKET_SIZE;
        ESP_STRIP_COLOR_PACKET *pPacket;
        if (Sys.m_FrameNo & 1) {
            pPacket = m_pColorPacket[0];
        } else {
            pPacket = m_pColorPacket[1];
        }
        u32 qwc = (size >> 4) - 1;
        pPacket->vif[0] = VIF1_NOP;
        pPacket->dma = DMA_TAG_CNT | qwc;
        pPacket->vif[1] = VIF1_DIRECT | qwc;
        ESP_STRIP_REGS *pRegs = &pPacket->regs;
        pRegs->gif = SCE_GIF_SET_TAG(7, 1, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
        pRegs->gifRegs[0] = SCE_GIF_PACKED_AD;
        pRegs->gifRegs[1] = 0;
        if (m_Flag & FLAG_NO_DEPTH_TEST) {
            pRegs->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS);
        } else {
            pRegs->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL);
        }
        pRegs->test.addr = SCE_GS_TEST_1;
        setAlphaReg(&pRegs->alpha);
        pRegs->clamp.data = 0;
        pRegs->clamp.addr = SCE_GS_CLAMP_1;
        int type = m_Layer >= LAYER_COCKPIT ? cVram::TYPE_COCKPIT : cVram::TYPE_ALPHA;
        int texNo = cVram_work.load(m_pTim2, type);
        pRegs->tex0.data = cVram_work.getTex0(texNo);
        pRegs->tex0.addr = SCE_GS_TEX0_1;
        ESP_COLOR color = m_Color * 128.0f;
        color.clamp(0.0f, 255.0f);
        if (m_pEst->m_Flag2 & EST_DATA::FLAG2_WRITE_ALPHA) {
            pRegs->frame.data = SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0);
        } else {
            pRegs->frame.data = SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000);
        }
        pRegs->frame.addr = SCE_GS_FRAME_1;
        if (m_pObj && !isFlag(BIT_OWN_ALPHA)) {
            color.a *= m_pObj->getAlpha();
        } else {
            color.a *= rate;
        }
        pRegs->rgbaq.data = SCE_GS_SET_RGBAQ((u8)color.r, (u8)color.g, (u8)color.b, (u8)color.a, PACKET_Q_ONE);
        pRegs->rgbaq.addr = SCE_GS_RGBAQ;
        bool isMasked = isFlagClear(m_Flag, FLAG_NO_DEPTH_WRITE);
        pRegs->zbuf.data = SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, isMasked);
        pRegs->zbuf.addr = SCE_GS_ZBUF_1;
        ESP_STRIP_COLOR_PACKET::POINTS *pPoints = &pPacket->points;
        pPoints->gif = SCE_GIF_SET_TAG(((pointSize >> 4) - 1) | GIF_EOP, 0, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
        pPoints->gifRegs[0] = SCE_GIF_PACKED_AD;
        pPoints->gifRegs[1] = 0;
        bool isDepth = isFlagOn(m_Flag, FLAG_DEPTH);
        cMatrix mtx;
        if (isDepth) {
            MtxCopy(mtx, CamWork()->m_ScreenMtx);
        } else {
            mtx.setUnit();
            mtx.m[3][0] = 0x800 - DISPLAY_W / 2;
            mtx.m[3][1] = 0x800 - DISPLAY_H / 2;
        }
        cVec scale = getLocalScale();
        cVec camera = CamWork()->m_Pos;
        cVec side;
        cVec eye;
        cVec dir;
        f32 width = scale.y; /* half of it; scale.y at the newest point, scale.x at the other end */
        f32 step = (scale.x - scale.y) / m_PointNum;
        if (m_StripFlag & STRIP_THIN_ENDS) {
            step *= 2.0f;
        }
        if (!isDepth) {
            eye.x = 0.0f;
            eye.y = 0.0f;
            eye.z = 1.0f;
        }
        int z;
        {
            cVec pos = m_pPoint[0];
            if (m_DepthOffset != 0.0f) {
                cVec way = pos - CamWork()->m_Pos;
                pos += way.normalize() * m_DepthOffset;
            }
            sceVu0FVECTOR screen;
            sceVu0ApplyMatrix(screen, mtx, pos);
            f32 w = screen[3];
            if (w < 1.0f) {
                w = 1.0f;
            }
            z = (int)w;
            z += 50;
        }
        u8 outFlag = 6; /* ESP_OUT_...; 6: there are no two corners before the first one yet */
        for (int i = 0; i < m_PointNum; i++) {
            cVec pos;
            getSmoothPoint(m_pPoint, pos, i);
            if (!(m_StripFlag & STRIP_SECOND_ROW)) {
                if (i == 0) {
                    cVec next;
                    cVec prev;
                    getSmoothPoint(m_pPoint, next, 1);
                    getSmoothPoint(m_pPoint, prev, 0);
                    dir = next - prev;
                    width = scale.y;
                } else {
                    cVec next;
                    cVec prev;
                    getSmoothPoint(m_pPoint, next, i);
                    getSmoothPoint(m_pPoint, prev, i - 1);
                    dir = next - prev;
                    if (m_StripFlag & STRIP_THIN_ENDS) {
                        if (i < m_PointNum / 2) {
                            width += step;
                        } else {
                            width -= step;
                            if (width < 0.0f) {
                                width = 0.0f;
                            }
                        }
                    } else {
                        width += step;
                    }
                }
                if (isDepth) {
                    eye = pos - camera;
                }
                VecCross(side.v, eye, dir);
                VecNormalize(side.v);
                VecScale(side.v, width);
                pos.x -= side.x;
                pos.y -= side.y;
                pos.z -= side.z;
            }
            sceVu0FVECTOR screen;
            sceVu0IVECTOR place;
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= ESP_OUT_NEWEST;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN)) {
                    outFlag |= ESP_OUT_NEWEST;
                } else if (y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
                    outFlag |= ESP_OUT_NEWEST;
                }
            }
            pPoints->point[i].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            if (outFlag & ESP_OUT_ANY) {
                pPoints->point[i].side[0].xyz.addr = SCE_GS_XYZ3;
            } else {
                pPoints->point[i].side[0].xyz.addr = SCE_GS_XYZ2;
            }
            outFlag <<= 1;
            if (m_StripFlag & STRIP_SECOND_ROW) {
                getSmoothPoint(m_pPoint2, pos, i);
            } else {
                getSmoothPoint(m_pPoint, pos, i);
                pos.x += side.x;
                pos.y += side.y;
                pos.z += side.z;
            }
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= ESP_OUT_NEWEST;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN)) {
                    outFlag |= ESP_OUT_NEWEST;
                } else if (y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
                    outFlag |= ESP_OUT_NEWEST;
                }
            }
            pPoints->point[i].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            if (outFlag & ESP_OUT_ANY) {
                pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ3;
            } else {
                pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ2;
            }
            outFlag <<= 1;
        }
        if (m_StripFlag & STRIP_PICTURE) {
            int w;
            int h;
            getTex0Size(&cVram_work.m_Tex0[texNo][Sys.m_FrameNo & 1].m_Data, &w, &h);
            f32 ds = (f32)(w / m_PatCols) / w;
            f32 dt = (f32)(h / m_PatRows) / h;
            f32 s = m_PatPicNo % m_PatCols * ds;
            f32 t = m_PatPicNo / m_PatCols * dt;
            f32 scroll = m_Scroll * dt;
            if (m_Flag & FLAG_FLIP_S) {
                s += ds;
                ds = -ds;
            }
            if (m_Flag & FLAG_FLIP_T) {
                t += dt;
                dt = -dt;
            }
            for (int i = 0; i < m_PointNum; i++) {
                pPacket->points.point[i].side[0].st.s = s;
                pPacket->points.point[i].side[0].st.t = scroll + t + dt * i / (m_PointNum - 1) * m_RepeatT;
                pPacket->points.point[i].side[0].st.addr = SCE_GS_ST;
                pPacket->points.point[i].side[1].st.s = s + ds;
                pPacket->points.point[i].side[1].st.t = pPacket->points.point[i].side[0].st.t;
                pPacket->points.point[i].side[1].st.addr = SCE_GS_ST;
            }
        }
        u64 *pReg = (u64 *)&pPacket->points.point[m_PointNum];
        putPacketReg(pReg, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 0), SCE_GS_ZBUF_1);
        putPacketReg(pReg, SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0), SCE_GS_FRAME_1);
        addOt(z, pPacket, 0);
    } else {
        u32 pointSize = m_PointNum * sizeof(ESP_STRIP_PACKET::POINT) + PACKET_POINTS_SIZE;
        u32 size = m_PointNum * sizeof(ESP_STRIP_PACKET::POINT) + PACKET_SIZE;
        ESP_STRIP_PACKET *pPacket;
        if (Sys.m_FrameNo & 1) {
            pPacket = m_pPacket[0];
        } else {
            pPacket = m_pPacket[1];
        }
        u32 qwc = (size >> 4) - 1;
        pPacket->vif[0] = VIF1_NOP;
        pPacket->dma = DMA_TAG_CNT | qwc;
        pPacket->vif[1] = VIF1_DIRECT | qwc;
        ESP_STRIP_REGS *pRegs = &pPacket->regs;
        pRegs->gif = SCE_GIF_SET_TAG(7, 1, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
        pRegs->gifRegs[0] = SCE_GIF_PACKED_AD;
        pRegs->gifRegs[1] = 0;
        if (m_Flag & FLAG_NO_DEPTH_TEST) {
            pRegs->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS);
        } else {
            pRegs->test.data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL);
        }
        pRegs->test.addr = SCE_GS_TEST_1;
        setAlphaReg(&pRegs->alpha);
        pRegs->clamp.data = 0;
        pRegs->clamp.addr = SCE_GS_CLAMP_1;
        int type = m_Layer >= LAYER_COCKPIT ? cVram::TYPE_COCKPIT : cVram::TYPE_ALPHA;
        int texNo = cVram_work.load(m_pTim2, type);
        pRegs->tex0.data = cVram_work.getTex0(texNo);
        pRegs->tex0.addr = SCE_GS_TEX0_1;
        ESP_COLOR color = m_Color * 128.0f;
        color.clamp(0.0f, 255.0f);
        if (m_pEst->m_Flag2 & EST_DATA::FLAG2_WRITE_ALPHA) {
            pRegs->frame.data = SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0);
        } else {
            pRegs->frame.data = SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000);
        }
        pRegs->frame.addr = SCE_GS_FRAME_1;
        if (m_pObj && !isFlag(BIT_OWN_ALPHA)) {
            color.a *= m_pObj->getAlpha();
        } else {
            color.a *= rate;
        }
        pRegs->rgbaq.data = SCE_GS_SET_RGBAQ((u8)color.r, (u8)color.g, (u8)color.b, (u8)color.a, PACKET_Q_ONE);
        pRegs->rgbaq.addr = SCE_GS_RGBAQ;
        bool isMasked = isFlagClear(m_Flag, FLAG_NO_DEPTH_WRITE);
        pRegs->zbuf.data = SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, isMasked);
        pRegs->zbuf.addr = SCE_GS_ZBUF_1;
        ESP_STRIP_PACKET::POINTS *pPoints = &pPacket->points;
        pPoints->gif = SCE_GIF_SET_TAG(((pointSize >> 4) - 1) | GIF_EOP, 0, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
        pPoints->gifRegs[0] = SCE_GIF_PACKED_AD;
        pPoints->gifRegs[1] = 0;
        bool isDepth = isFlagOn(m_Flag, FLAG_DEPTH);
        cMatrix mtx;
        if (isDepth) {
            MtxCopy(mtx, CamWork()->m_ScreenMtx);
        } else {
            mtx.setUnit();
            mtx.m[3][0] = 0x800 - DISPLAY_W / 2;
            mtx.m[3][1] = 0x800 - DISPLAY_H / 2;
        }
        cVec scale = getLocalScale();
        cVec camera = CamWork()->m_Pos;
        cVec side;
        cVec eye;
        cVec dir;
        f32 width = scale.y; /* half of it; scale.y at the newest point, scale.x at the other end */
        f32 step = (scale.x - scale.y) / m_PointNum;
        if (m_StripFlag & STRIP_THIN_ENDS) {
            step *= 2.0f;
        }
        if (!isDepth) {
            eye.x = 0.0f;
            eye.y = 0.0f;
            eye.z = 1.0f;
        }
        int z;
        {
            cVec pos = m_pPoint[0];
            if (m_DepthOffset != 0.0f) {
                cVec way = pos - CamWork()->m_Pos;
                pos += way.normalize() * m_DepthOffset;
            }
            sceVu0FVECTOR screen;
            sceVu0ApplyMatrix(screen, mtx, pos);
            f32 w = screen[3];
            if (w < 1.0f) {
                w = 1.0f;
            }
            z = (int)w;
            z += 50;
        }
        u8 outFlag = 6; /* ESP_OUT_...; 6: there are no two corners before the first one yet */
        for (int i = 0; i < m_PointNum; i++) {
            cVec pos;
            getSmoothPoint(m_pPoint, pos, i);
            if (!(m_StripFlag & STRIP_SECOND_ROW)) {
                if (i == 0) {
                    cVec next;
                    cVec prev;
                    getSmoothPoint(m_pPoint, next, 1);
                    getSmoothPoint(m_pPoint, prev, 0);
                    dir = next - prev;
                    width = scale.y;
                } else {
                    cVec next;
                    cVec prev;
                    getSmoothPoint(m_pPoint, next, i);
                    getSmoothPoint(m_pPoint, prev, i - 1);
                    dir = next - prev;
                    if (m_StripFlag & STRIP_THIN_ENDS) {
                        if (i < m_PointNum / 2) {
                            width += step;
                        } else {
                            width -= step;
                            if (width < 0.0f) {
                                width = 0.0f;
                            }
                        }
                    } else {
                        width += step;
                    }
                }
                if (isDepth) {
                    eye = pos - camera;
                }
                VecCross(side.v, eye, dir);
                VecNormalize(side.v);
                VecScale(side.v, width);
                pos.x -= side.x;
                pos.y -= side.y;
                pos.z -= side.z;
            }
            sceVu0FVECTOR screen;
            sceVu0IVECTOR place;
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= ESP_OUT_NEWEST;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN)) {
                    outFlag |= ESP_OUT_NEWEST;
                } else if (y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
                    outFlag |= ESP_OUT_NEWEST;
                }
            }
            pPoints->point[i].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            if (outFlag & ESP_OUT_ANY) {
                pPoints->point[i].side[0].xyz.addr = SCE_GS_XYZ3;
            } else {
                pPoints->point[i].side[0].xyz.addr = SCE_GS_XYZ2;
            }
            outFlag <<= 1;
            if (m_StripFlag & STRIP_SECOND_ROW) {
                getSmoothPoint(m_pPoint2, pos, i);
            } else {
                getSmoothPoint(m_pPoint, pos, i);
                pos.x += side.x;
                pos.y += side.y;
                pos.z += side.z;
            }
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= ESP_OUT_NEWEST;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN)) {
                    outFlag |= ESP_OUT_NEWEST;
                } else if (y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
                    outFlag |= ESP_OUT_NEWEST;
                }
            }
            pPoints->point[i].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            if (outFlag & ESP_OUT_ANY) {
                pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ3;
            } else {
                pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ2;
            }
            outFlag <<= 1;
        }
        if (m_StripFlag & STRIP_PICTURE) {
            int w;
            int h;
            getTex0Size(&cVram_work.m_Tex0[texNo][Sys.m_FrameNo & 1].m_Data, &w, &h);
            f32 ds = (f32)(w / m_PatCols) / w;
            f32 dt = (f32)(h / m_PatRows) / h;
            f32 s = m_PatPicNo % m_PatCols * ds;
            f32 t = m_PatPicNo / m_PatCols * dt;
            f32 scroll = m_Scroll * dt;
            if (m_Flag & FLAG_FLIP_S) {
                s += ds;
                ds = -ds;
            }
            if (m_Flag & FLAG_FLIP_T) {
                t += dt;
                dt = -dt;
            }
            for (int i = 0; i < m_PointNum; i++) {
                pPacket->points.point[i].side[0].st.s = s;
                pPacket->points.point[i].side[0].st.t = scroll + t + dt * i / (m_PointNum - 1) * m_RepeatT;
                pPacket->points.point[i].side[0].st.addr = SCE_GS_ST;
                pPacket->points.point[i].side[1].st.s = s + ds;
                pPacket->points.point[i].side[1].st.t = pPacket->points.point[i].side[0].st.t;
                pPacket->points.point[i].side[1].st.addr = SCE_GS_ST;
            }
        }
        u64 *pReg = (u64 *)&pPacket->points.point[m_PointNum];
        putPacketReg(pReg, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 0), SCE_GS_ZBUF_1);
        putPacketReg(pReg, SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0), SCE_GS_FRAME_1);
        addOt(z, pPacket, 0);
    }
}
