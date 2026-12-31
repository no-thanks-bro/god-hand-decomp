/* 96.50% with the option -mvu0-use-vf0-vf15, 512 instructions for 514 (83.5% before). The two functions in front belong into espBase as inline methods.
   Open: the game keeps m_PatNum << 16 ($t0) and makes the s16 from it again (sra) at each use in the first loop, ours has it once: 2 sra too few; $t0 for $v0 at the first lh.
   Found: m_PatCnt is a parameter; the test is on (s16) of an int; m_PatNum is loaded again for getKeyAlpha; * (1.0f / 255.0f), not / 255.0f.
   Excluded: the whole case in one inline function (85.8%), m_PatCnt read in the functions, s16 local or parameter in all places (94.7 to 96.3%).
   Read in the passes: the game's shift is that of the load itself (lh into a 16 bit register, sll 16 shared, one sra for the test and `%`, one for `float`), so there is
   no `int num` in it: a second sign extension of the int is a second shift and gcse puts it into both arms of the test in the loop.
   m_PatNum read at `%`, `*` and `/` in place of the parameter, 288 mixtures: 96.69% at best (test and `%` read the member, the other two the parameter), 510 instructions.
   Excluded too: const, s16 and reference parameters, a local for `%`.
   Next: from that 96.69% form, what keeps the number in 16 bits: a member of a struct copied whole, a template with the type of the member. */
inline ESP_COLOR getKeyColor(espBase *p, f32 cnt, int num) {
        if (p->m_ColorKey.color[0].time == 1.0f) {
            return ESP_COLOR(p->m_ColorKey.color[0].r, p->m_ColorKey.color[0].g, p->m_ColorKey.color[0].b, 1.0f);
        }
        int frame = (int)cnt;
        for (u32 i = 0; i < 3; i++) {
            if (p->field_0x208 > 0.0f) {
                return p->m_BaseColor;
            }
            f32 now;
            if (p->m_ColorStart) {
                now = (frame + p->m_ColorStart) % (s16)num;
            } else {
                now = frame;
            }
            f32 end = (int)(p->m_ColorKey.color[i + 1].time * (s16)num + 0.0001f);
            if (now <= end) {
                f32 rate = (cnt / (s16)num - p->m_ColorKey.color[i].time) / (p->m_ColorKey.color[i + 1].time - p->m_ColorKey.color[i].time);
                ESP_COLOR a(p->m_ColorKey.color[i].r, p->m_ColorKey.color[i].g, p->m_ColorKey.color[i].b, 1.0f);
                ESP_COLOR b(p->m_ColorKey.color[i + 1].r, p->m_ColorKey.color[i + 1].g, p->m_ColorKey.color[i + 1].b, 1.0f);
                return a * (1.0f - rate) + b * rate;
            }
        }
        return ESP_COLOR(1.0f, 1.0f, 1.0f, 1.0f);
    }
inline f32 getKeyAlpha(espBase *p, f32 cnt, int num) {
        if (p->m_ColorKey.alpha[0].time == 1.0f) {
            return p->m_ColorKey.alpha[0].value;
        }
        for (u32 i = 0; i < 3; i++) {
            if ((int)(p->m_ColorKey.alpha[i + 1].time * (s16)num + 0.0001f) >= (int)cnt) {
                f32 rate = (cnt / (s16)num - p->m_ColorKey.alpha[i].time) / (p->m_ColorKey.alpha[i + 1].time - p->m_ColorKey.alpha[i].time);
                return p->m_ColorKey.alpha[i].value * (1.0f - rate) + p->m_ColorKey.alpha[i + 1].value * rate;
            }
        }
        return 1.0f;
    }

int espBase::stepColor() {
    switch (m_ColorType) {
    case COLOR_TYPE_KEY: {
        int num = m_PatNum;
        if ((s16)num < 0) {
            return 0;
        }
        m_Color = getKeyColor(this, m_PatCnt, num);
        m_Color.a = getKeyAlpha(this, m_PatCnt, m_PatNum);
        if (m_ColorFlag & 1) {
            m_Color.r *= m_Tint[0] * (1.0f / 255.0f);
            m_Color.g *= m_Tint[1] * (1.0f / 255.0f);
            m_Color.b *= m_Tint[2] * (1.0f / 255.0f);
            m_Color.a *= m_Tint[3] * (1.0f / 255.0f);
        }
        break;
    }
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
