/* 31%, not worked on: written from Trans of the same file with getSmoothPoint for the points; do Trans first. The order at its start differs from Trans:
   the colour is made before FRAME_1, and there is no second alpha test in the colour half. */
void espStrip::TransSmooth() {
    f32 rate = getFadeRate();
    if (m_StripFlag & STRIP_COLORS) {
        u32 size = m_PointNum * sizeof(ESP_STRIP_COLOR_PACKET::POINT) + 0xC0;
        u32 pointSize = m_PointNum * sizeof(ESP_STRIP_COLOR_PACKET::POINT) + 0x30;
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
        if (m_Flag & 0x1000) {
            pRegs->test.data = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1);
        } else {
            pRegs->test.data = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2);
        }
        pRegs->test.addr = SCE_GS_TEST_1;
        setAlphaReg(&pRegs->alpha);
        pRegs->clamp.data = 0;
        pRegs->clamp.addr = SCE_GS_CLAMP_1;
        int type;
        if (field_0x101 < 3) {
            type = 1;
        } else {
            type = 2;
        }
        int texNo = cVram_work.load(m_pTim2, type);
        pRegs->tex0.data = cVram_work.getTex0(texNo);
        pRegs->tex0.addr = SCE_GS_TEX0_1;
        if (m_pEst->m_Flag2 & 0x1000) {
            pRegs->frame.data = SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0);
        } else {
            pRegs->frame.data = SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0xFF000000);
        }
        pRegs->frame.addr = SCE_GS_FRAME_1;
        ESP_COLOR color = m_Color * 128.0f;
        color.clamp(0.0f, 255.0f);
        if (m_pObj && !isFlag(FLAG_OWN_ALPHA)) {
            color.a *= m_pObj->getAlpha();
        } else {
            color.a *= rate;
        }
        pRegs->rgbaq.data = SCE_GS_SET_RGBAQ((u8)color.r, (u8)color.g, (u8)color.b, (u8)color.a, PACKET_Q_ONE);
        pRegs->rgbaq.addr = SCE_GS_RGBAQ;
        bool isMasked = !(m_Flag & 0x80000);
        pRegs->zbuf.data = SCE_GS_SET_ZBUF(0xF8, 0xA, isMasked);
        pRegs->zbuf.addr = SCE_GS_ZBUF_1;
        ESP_STRIP_COLOR_PACKET::POINTS *pPoints = &pPacket->points;
        pPoints->gif = SCE_GIF_SET_TAG(((pointSize >> 4) - 1) | 0x8000, 0, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
        pPoints->gifRegs[0] = SCE_GIF_PACKED_AD;
        pPoints->gifRegs[1] = 0;
        bool isDepth = m_Flag & FLAG_DEPTH;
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
        f32 width = scale.y;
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
        u8 outFlag = 6; /* a bit for each of the last three corners */
        for (int i = 0; i < m_PointNum; i++) {
            cVec pos;
            getSmoothPoint(m_pPoint, pos, i);
            if (!(m_StripFlag & STRIP_SECOND_ROW)) {
                if (i == 0) {
                    cVec next;
                    cVec last;
                    getSmoothPoint(m_pPoint, next, 1);
                    getSmoothPoint(m_pPoint, last, 0);
                    dir = next - last;
                    width = scale.y;
                } else {
                    cVec next;
                    cVec last;
                    getSmoothPoint(m_pPoint, next, i);
                    getSmoothPoint(m_pPoint, last, i - 1);
                    dir = next - last;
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
                sceVu0OuterProduct(side, eye, dir);
                sceVu0Normalize(side, side);
                sceVu0ScaleVector(side, side, width);
                pos.x -= side.x;
                pos.y -= side.y;
                pos.z -= side.z;
            }
            sceVu0FVECTOR screen;
            sceVu0IVECTOR place;
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0 || place[0] >> 4 < 0x400 - DISPLAY_W / 2 || place[0] >> 4 > DISPLAY_W - DISPLAY_W / 2 + 0xC00 || place[1] >> 4 < DISPLAY_TOP - 0x400 ||
                place[1] >> 4 > DISPLAY_TOP + DISPLAY_H + 0x400) {
                outFlag |= 1;
            }
            pPoints->point[i].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            pPoints->point[i].side[0].xyz.addr = outFlag & 7 ? SCE_GS_XYZ3 : SCE_GS_XYZ2;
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
            if (place[2] < 0 || place[0] >> 4 < 0x400 - DISPLAY_W / 2 || place[0] >> 4 > DISPLAY_W - DISPLAY_W / 2 + 0xC00 || place[1] >> 4 < DISPLAY_TOP - 0x400 ||
                place[1] >> 4 > DISPLAY_TOP + DISPLAY_H + 0x400) {
                outFlag |= 1;
            }
            pPoints->point[i].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            pPoints->point[i].side[1].xyz.addr = outFlag & 7 ? SCE_GS_XYZ3 : SCE_GS_XYZ2;
            outFlag <<= 1;
        }
        if (m_StripFlag & STRIP_PICTURE) {
            int w;
            int h;
            getTex0Size(&cVram_work.m_Tex0[texNo][Sys.m_FrameNo & 1], &w, &h);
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
                pPacket->points.point[i].side[0].st.addr = SCE_GS_ST;
                pPacket->points.point[i].side[1].st.s = s + ds;
                pPacket->points.point[i].side[1].st.addr = SCE_GS_ST;
                pPacket->points.point[i].side[0].st.t = pPacket->points.point[i].side[1].st.t = scroll + t + dt * i / (m_PointNum - 1) * m_RepeatT;
            }
        }
        ESP_STRIP_END *pEnd = (ESP_STRIP_END *)&pPacket->points.point[m_PointNum];
        pEnd->zbuf.data = SCE_GS_SET_ZBUF(0xF8, 0xA, 0);
        pEnd->zbuf.addr = SCE_GS_ZBUF_1;
        pEnd->frame.data = SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0);
        pEnd->frame.addr = SCE_GS_FRAME_1;
        addOt(z, pPacket, 0);
    } else {
        u32 size = m_PointNum * sizeof(ESP_STRIP_PACKET::POINT) + 0xC0;
        u32 pointSize = m_PointNum * sizeof(ESP_STRIP_PACKET::POINT) + 0x30;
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
        if (m_Flag & 0x1000) {
            pRegs->test.data = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1);
        } else {
            pRegs->test.data = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2);
        }
        pRegs->test.addr = SCE_GS_TEST_1;
        setAlphaReg(&pRegs->alpha);
        pRegs->clamp.data = 0;
        pRegs->clamp.addr = SCE_GS_CLAMP_1;
        int type;
        if (field_0x101 < 3) {
            type = 1;
        } else {
            type = 2;
        }
        int texNo = cVram_work.load(m_pTim2, type);
        pRegs->tex0.data = cVram_work.getTex0(texNo);
        pRegs->tex0.addr = SCE_GS_TEX0_1;
        if (m_pEst->m_Flag2 & 0x1000) {
            pRegs->frame.data = SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0);
        } else {
            pRegs->frame.data = SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0xFF000000);
        }
        pRegs->frame.addr = SCE_GS_FRAME_1;
        ESP_COLOR color = m_Color * 128.0f;
        color.clamp(0.0f, 255.0f);
        if (m_pObj && !isFlag(FLAG_OWN_ALPHA)) {
            if (m_pObj->m_ModelFlag & 2) {
                color.a = 0.0f;
            } else {
                color.a *= m_pObj->getAlpha();
            }
        } else {
            color.a *= rate;
        }
        pRegs->rgbaq.data = SCE_GS_SET_RGBAQ((u8)color.r, (u8)color.g, (u8)color.b, (u8)color.a, PACKET_Q_ONE);
        pRegs->rgbaq.addr = SCE_GS_RGBAQ;
        bool isMasked = !(m_Flag & 0x80000);
        pRegs->zbuf.data = SCE_GS_SET_ZBUF(0xF8, 0xA, isMasked);
        pRegs->zbuf.addr = SCE_GS_ZBUF_1;
        ESP_STRIP_PACKET::POINTS *pPoints = &pPacket->points;
        pPoints->gif = SCE_GIF_SET_TAG(((pointSize >> 4) - 1) | 0x8000, 0, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
        pPoints->gifRegs[0] = SCE_GIF_PACKED_AD;
        pPoints->gifRegs[1] = 0;
        bool isDepth = m_Flag & FLAG_DEPTH;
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
        f32 width = scale.y;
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
        u8 outFlag = 6; /* a bit for each of the last three corners */
        for (int i = 0; i < m_PointNum; i++) {
            cVec pos;
            getSmoothPoint(m_pPoint, pos, i);
            if (!(m_StripFlag & STRIP_SECOND_ROW)) {
                if (i == 0) {
                    cVec next;
                    cVec last;
                    getSmoothPoint(m_pPoint, next, 1);
                    getSmoothPoint(m_pPoint, last, 0);
                    dir = next - last;
                    width = scale.y;
                } else {
                    cVec next;
                    cVec last;
                    getSmoothPoint(m_pPoint, next, i);
                    getSmoothPoint(m_pPoint, last, i - 1);
                    dir = next - last;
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
                sceVu0OuterProduct(side, eye, dir);
                sceVu0Normalize(side, side);
                sceVu0ScaleVector(side, side, width);
                pos.x -= side.x;
                pos.y -= side.y;
                pos.z -= side.z;
            }
            sceVu0FVECTOR screen;
            sceVu0IVECTOR place;
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0 || place[0] >> 4 < 0x400 - DISPLAY_W / 2 || place[0] >> 4 > DISPLAY_W - DISPLAY_W / 2 + 0xC00 || place[1] >> 4 < DISPLAY_TOP - 0x400 ||
                place[1] >> 4 > DISPLAY_TOP + DISPLAY_H + 0x400) {
                outFlag |= 1;
            }
            pPoints->point[i].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            if (outFlag & 7) {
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
            if (place[2] < 0 || place[0] >> 4 < 0x400 - DISPLAY_W / 2 || place[0] >> 4 > DISPLAY_W - DISPLAY_W / 2 + 0xC00 || place[1] >> 4 < DISPLAY_TOP - 0x400 ||
                place[1] >> 4 > DISPLAY_TOP + DISPLAY_H + 0x400) {
                outFlag |= 1;
            }
            pPoints->point[i].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            if (outFlag & 7) {
                pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ3;
            } else {
                pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ2;
            }
            outFlag <<= 1;
        }
        if (m_StripFlag & STRIP_PICTURE) {
            int w;
            int h;
            getTex0Size(&cVram_work.m_Tex0[texNo][Sys.m_FrameNo & 1], &w, &h);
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
        ESP_STRIP_END *pEnd = (ESP_STRIP_END *)&pPacket->points.point[m_PointNum];
        pEnd->zbuf.data = SCE_GS_SET_ZBUF(0xF8, 0xA, 0);
        pEnd->zbuf.addr = SCE_GS_ZBUF_1;
        pEnd->frame.data = SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0);
        pEnd->frame.addr = SCE_GS_FRAME_1;
        addOt(z, pPacket, 0);
    }
}
