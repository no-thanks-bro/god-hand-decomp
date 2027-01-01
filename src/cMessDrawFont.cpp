#include "bit.h"
#include "cFont.h"
#include "cIDManager.h"
#include "cMessage.h"
#include "cSnd.h"
#include "gp.h"
#include "messScript.h"
#include "stageData.h"
#include "Sys.h"

enum { MESS_DIGITS = 4 }; /* the message with the letters 0 to 9 */
enum { MESS_LETTER_TIME = 30 }; /* GUESS: the name; the time until the next letter */

/* GUESS: the names of all these */
u16 MessWaitTime = 90; /* frames, code 0x8700 sets it for the codes 0xA900 */
/* one row for each cMessDrawFont::m_FontKind, one color for each m_Palette */
u32 MessFontColor[10][5] = {
    { 0x80808080, 0x800A0A64, 0x80106010, 0x80802020, 0x80403080 },
    { 0x80808080, 0x80000050, 0x80106010, 0x80802020, 0x80403080 },
    { 0x80F1E4BB, 0x800A0A64, 0x80106010, 0x80802020, 0x80403080 },
    { 0x80000000, 0x80000000, 0x80000000, 0x80000000, 0x80000000 },
    { 0x805A6A6E, 0x803F4466, 0x804C6236, 0x806F6059, 0x80675D70 },
    { 0x80303030, 0x80006480, 0x80106010, 0x80802020, 0x80403080 },
    { 0x80080D1A, 0x800A0A64, 0x80106010, 0x80802020, 0x80403080 },
    { 0xB232383C, 0x8039355C, 0x80485B40, 0x805C4240, 0x801B1D22 },
    { 0x805A6A6E, 0x8046487F, 0x802A6E7F, 0x807F565C, 0x80403080 },
    { 0x801E2324, 0x8017182A, 0x800E242A, 0x802A1C1E, 0x80403080 }
};
MESS_WINDOW_PART MessWindowPart[10] = {
    { 4, { 0.0f, 0.0f, 0.1666f, 0.3333f } },
    { 4, { 0.1666f, 0.0f, 0.3333f, 0.3333f } },
    { 4, { 0.3333f, 0.0f, 0.5f, 0.3333f } },
    { 4, { 0.0f, 0.3333f, 0.1666f, 0.6666f } },
    { 4, { 0.1666f, 0.3333f, 0.3333f, 0.6666f } },
    { 4, { 0.3333f, 0.3333f, 0.5f, 0.6666f } },
    { 4, { 0.0f, 0.6666f, 0.1666f, 1.0f } },
    { 4, { 0.1666f, 0.6666f, 0.3333f, 1.0f } },
    { 4, { 0.3333f, 0.6666f, 0.5f, 1.0f } },
    { 4, { 0.5625f, 0.0625f, 0.9f, 0.9f } }
};
/* GUESS: nothing in the game reads these three */
u32 MessColor[3] = { 0x80808080, 0x686E7864, 0x80808080 };
u32 MessWindowColor = 0x80808080;
cMessDrawFont MessDrawFont;
MESS_WINDOW MessWindow;


int isIcon(const u16 *code);
f32 getIconSize();
void drawIcon(const u16 *code, f32 x, f32 y, f32 scale); /* GUESS: the names of these three */

int cMessCommon::isSpaceCode(u16 code) {
    if ((code >> 15) == 0) {
        return 0;
    }
    if (isPageEndCode(code)) {
        return 1;
    }
    return (code & MESS_CODE_MASK) == MESS_CODE_LINE;
}

int cMessCommon::isPageEndCode(u16 code) {
    if ((code >> 15) == 0) {
        return 0;
    }
    switch (code & MESS_CODE_MASK) {
    case MESS_CODE_END:
    case MESS_CODE_SPEAKER:
    case MESS_CODE_SPEAKER_NO_SE:
    case MESS_CODE_FREE:
    case MESS_CODE_END2:
    case MESS_CODE_NEXT_MESS:
    case MESS_CODE_NEW_PAGE:
    case 0xA500:
    case MESS_CODE_SELECT:
    case MESS_CODE_SELECT2:
    case 0xD200:
    case 0xD900:
    case MESS_CODE_CAMERA:
    case 0xE200:
    case MESS_CODE_CUT:
    case MESS_CODE_WAIT_CUT_FRAME:
    case MESS_CODE_CUT_FRAME:
        return 1;
    }
    return 0;
}

int cMessCommon::getCodeSize(u16 code) {
    if ((code >> 15) != 0) {
        return code & 15;
    }
    return 1;
}

u16 cMessCommon::getCodeTime(const u16 *code) {
    if ((*code >> 15) != 0) {
        switch (*code & MESS_CODE_MASK) {
        case MESS_CODE_WAIT_TIME:
            return code[1] * 900;
        case MESS_CODE_WAIT_TIME2:
            return MessWaitTime * 900;
        case MESS_CODE_END:
        case MESS_CODE_LINE:
        case MESS_CODE_WAIT_BUTTON:
        case 0xA500:
            return 0;
        case MESS_CODE_NEW_PAGE:
            return 0;
        default:
            return 0;
        case MESS_CODE_NUMBER:
            return getDigitNum(getMessage()->m_Number[code[1]]) * MESS_LETTER_TIME;
        case MESS_CODE_SCROLL_MESS:
            return getLetterNum(getMessage()->m_ScrollMessNo) * MESS_LETTER_TIME;
        case MESS_CODE_WAIT_KEY:
            MessWaitTime = code[1];
            return 0;
        }
    }
    return MESS_LETTER_TIME;
}

int cMessCommon::getDigitNum(int no) {
    int num = 1;

    for (int limit = 10; no >= limit; limit *= 10) {
        num++;
    }
    return num;
}

int cMessCommon::getLetterNum(u16 no) {
    int num = 0;
    const u16 *code = getMessage()->getMessageAddr(no);

    while (1) {
        if ((*code >> 15) != 0) {
            if ((*code & MESS_CODE_MASK) == MESS_CODE_END) {
                break;
            }
        } else {
            num++;
        }
        code += getCodeSize(*code);
    }
    return num;
}

void cMessDrawFont::setEnvInit() {
    m_Flag = 0;
    setBodyData(0, 0, 0);
    setRubyData(0, 0);
    setDrawCounter(0, 0);
    setDrawPos(0.0f, 0.0f, (eMessDrawFontPosAttr)2);
    if (Sys.m_Language == cSys::LANGUAGE_JP) { /* both branches do the same */
        setSpace(2.0f, -10.0f);
    } else {
        setSpace(2.0f, -10.0f);
    }
    setRubySpace(1.0f, 0.0f);
    if (Sys.m_Language == cSys::LANGUAGE_JP) {
        setBaseScale(1.0f, 1.0f);
        setScale(1.0f, 1.0f);
    } else {
        setBaseScale(0.9f, 1.0f);
        setScale(0.9f, 1.0f);
    }
    setFont(3, 0);
    setRuby(1);
    setSelect(-1);
    setOt(6, 0xFFFFFFFF);
    setZ(65535.0f);
}

void cMessDrawFont::setMessage(u16 no) {
    const u16 *text = getMessage()->getMessageAddr(no);
    const u16 *ruby = getMessage()->getRubyAddr(no);
    setBodyData(text, text, 0);
    setRubyData(ruby, ruby);
    setDrawCounter(0, 0xFFFFFFF);
}

void cMessDrawFont::setBodyData(const u16 *text, const u16 *start, const u16 *end) {
    m_pText = text;
    m_pStart = start;
    m_pEnd = end;
}

void cMessDrawFont::setRubyData(const u16 *ruby, const u16 *start) {
    m_pRuby = ruby;
    m_pRubyStart = start;
}

void cMessDrawFont::setDrawCounter(int from, int to) {
    m_From = from;
    m_To = to;
}

void cMessDrawFont::setDrawPos(f32 x, f32 y, eMessDrawFontPosAttr attr) {
    m_PosX = x;
    m_PosY = y;
    m_Attr = attr;
}

void cMessDrawFont::setSpace(f32 x, f32 y) {
    m_SpaceX = x;
    m_SpaceY = y;
}

void cMessDrawFont::setRubySpace(f32 x, f32 y) {
    m_RubySpaceX = x;
    m_RubySpaceY = y;
}

void cMessDrawFont::setBaseScale(f32 x, f32 y) {
    m_BaseScaleX = x;
    m_BaseScaleY = y;
}

void cMessDrawFont::setScale(f32 x, f32 y) {
    m_ScaleX = x;
    m_ScaleY = y;
}

void cMessDrawFont::setFont(int kind, int palette) {
    m_FontKind = kind;
    m_Palette = palette;
}

void cMessDrawFont::setRuby(int on) {
    if (on) {
        m_Flag |= FLAG_RUBY;
    } else {
        m_Flag &= ~FLAG_RUBY;
    }
}

void cMessDrawFont::setShadow(int on) {
    if (on) {
        m_Flag |= FLAG_SHADOW;
    } else {
        m_Flag &= ~FLAG_SHADOW;
    }
}

void cMessDrawFont::setSelect(int no) {
    m_Select = no;
}

void cMessDrawFont::setOt(int type, u32 no) {
    m_OtType = type;
    m_OtNo = no;
}

void cMessDrawFont::setZ(f32 z) {
    m_Z = z;
}

void cMessDrawFont::draw(f32 *pW, f32 *pH) {
    MESS_FONT_ENV env;
    f32 lineScale;

    getTextSize(m_pStart, &m_Width, &m_Height);
    if (m_Attr & 1) {
        m_LineX = m_PosX - m_Width * 0.5f;
    } else {
        m_LineX = m_PosX;
    }
    m_pCode = m_pStart;
    m_pRubyCode = (m_Flag & FLAG_RUBY) ? m_pRubyStart : 0;
    m_Time = m_From;
    f32 startY = m_PosY;
    if (m_Attr & 2) {
        startY -= m_Height * 0.5f;
    }
    m_Y = m_StartY = startY;
    m_X = m_LineX;
    initEnv(&env);
    int isLineTop = 1;
    int isShifted = 0;
    getFont()->setParam(0x80808080, cFont::ALIGN_LEFT | cFont::ALIGN_BOTTOM, 1.0f, 1.0f, 1.0f, OT_TYPE_6, 0xFFFFFFFF);
    getFont()->startPacket();
    getFont()->m_Align = cFont::ALIGN_LEFT | cFont::ALIGN_TOP;
    getFont()->m_ScaleX = getScaleX(&env);
    getFont()->m_ScaleY = getScaleY(&env);
    getFont()->setColor(env.m_Color);
    getFont()->setOtType((eOtType)m_OtType);
    getFont()->setOtNo(m_OtNo);
    getLineScale(m_pCode, &env, &lineScale);
    f32 y = m_Y;
    while (m_Time <= m_To && (!m_pEnd || m_pCode <= m_pEnd) && (*m_pCode & MESS_CODE_MASK) != MESS_CODE_END) {
        if (isLineTop) {
            MESS_FONT_ENV lineEnv = env;
            getLineSize(m_pCode, &lineEnv, &m_LineWidth, &m_LineHeight);
            getLineScale(m_pCode, &env, &lineScale);
            isLineTop = 0;
        }
        if ((*m_pCode >> 15) != 0) {
            if (!setEnvCode(m_pCode, &env)) {
                drawCode(&env);
            }
            if (cMessCommon::isSpaceCode(*m_pCode)) {
                isLineTop = 1;
                m_X = m_LineX;
                y = m_Y = y + m_LineHeight + m_SpaceY * m_ScaleY;
            }
        } else {
            f32 scale = getScaleY(&env);
            if (scale != lineScale) {
                m_Y = y;
                if (Sys.m_Language == cSys::LANGUAGE_JP) {
                    m_Y += lineScale * 26.0f - scale * 26.0f;
                } else {
                    m_Y += lineScale * 32.0f - scale * 32.0f;
                }
                isShifted = 1;
            } else if (isShifted == 1) {
                m_Y = y;
                isShifted = 0;
            }
            m_pRubyCode = drawLetter(&env);
        }
        f32 width = getCodeWidth(m_pCode, &env);
        if (width != 0.0f) {
            if (!isIcon(m_pCode)) {
                if ((m_Flag >> 2) & 1) {
                    if (isDigit(m_pCode)) {
                        m_X += getScaleX(&env) * 16.0f;
                    } else if (Sys.m_Language == cSys::LANGUAGE_JP) {
                        m_X += getScaleX(&env) * 26.0f;
                    } else {
                        m_X += getScaleX(&env) * 32.0f;
                    }
                } else {
                    m_X += width + m_SpaceX * m_ScaleX;
                }
            } else {
                if (Sys.m_Language == cSys::LANGUAGE_JP) {
                    m_X += getScaleY(&env) * 26.0f;
                } else {
                    m_X += getScaleY(&env) * 32.0f;
                }
            }
        }
        m_Time += cMessCommon::getCodeTime(m_pCode);
        m_pCode += cMessCommon::getCodeSize(*m_pCode);
    }
    getFont()->endPacket();
    if (pW) {
        *pW = m_Width;
    }
    if (pH) {
        *pH = m_Height;
    }
}

const u16 *cMessDrawFont::drawLetter(MESS_FONT_ENV *pEnv) {
    return drawLetter(m_X, m_Y, m_pText, m_pCode, m_pRubyCode, pEnv, m_To - m_Time);
}

const u16 *cMessDrawFont::drawLetter(f32 x, f32 y, const u16 *text, const u16 *code, const u16 *ruby, MESS_FONT_ENV *pEnv, int time) {
    const u16 *next;

    if (ruby && code == &text[ruby[0]]) {
        next = 0;
        ruby += ruby[2] + 3;
        if (*ruby != 0xFFFF) {
            next = ruby;
        }
    } else {
        next = ruby;
    }
    if (m_Flag & FLAG_RUBY) {
        y += (m_RubySpaceY + 12.0f) * m_ScaleY;
    }
    if ((m_Flag >> 1) & 1) {
        getFont()->setColor(0xFF000000);
        getFont()->m_ScaleX = getScaleX(pEnv);
        getFont()->m_ScaleY = getScaleY(pEnv);
        if (!isIcon(code)) {
            getFont()->draw(*code, x + 2.0f, y + 2.0f, 65535.0f);
        }
    } else {
        getFont()->setColor(pEnv->m_Color);
        getFont()->m_ScaleX = getScaleX(pEnv);
        getFont()->m_ScaleY = getScaleY(pEnv);
        if (isIcon(code)) {
            if (m_FontKind != FONT_BLACK) {
                drawIcon(code, x, y, getScaleY(pEnv));
            }
        } else {
            getFont()->draw(*code, x, y, 65535.0f);
            if (pEnv->m_Flag & MESS_FONT_ENV::FLAG_BOLD) {
                getFont()->draw(*code, x + 1.0f, y + 1.0f, 65535.0f);
                getFont()->draw(*code, x + 1.0f, y - 1.0f, 65535.0f);
            }
        }
    }
    return next;
}

void cMessDrawFont::drawMessage(u16 no, MESS_FONT_ENV *pEnv, f32 x, f32 y, int time) {
    const u16 *code = getMessage()->getMessageAddr(no);
    const u16 *ruby = getMessage()->getRubyAddr(no);
    const u16 *text = code;
    int now = 0;

    while (now <= time) {
        if ((*code >> 15) != 0) {
            if ((*code & MESS_CODE_MASK) == MESS_CODE_END) {
                break;
            }
        } else {
            ruby = drawLetter(x, y, text, code, ruby, pEnv, time - now);
        }
        f32 width = getCodeWidth(code, pEnv);
        if (width != 0.0f) {
            x += width + m_SpaceX * m_ScaleX;
        }
        now += cMessCommon::getCodeTime(code);
        code += cMessCommon::getCodeSize(*code);
    }
}

void cMessDrawFont::drawCode(MESS_FONT_ENV *pEnv) {
    switch (*m_pCode & MESS_CODE_MASK) {
    case MESS_CODE_ANSWER:
        drawSelect();
        break;
    case MESS_CODE_NUMBER:
        drawNumber(pEnv);
        break;
    case MESS_CODE_SCROLL_MESS:
        drawScrollMess(pEnv);
        break;
    }
}

void cMessDrawFont::drawSelect() {
    if (m_pCode[1] == m_Select) {
        f32 x = m_X;
        f32 y = m_Y;
        if (m_Flag & FLAG_RUBY) {
            y += (m_RubySpaceY + 12.0f) * m_ScaleY;
        }
        if (Sys.m_Language == cSys::LANGUAGE_JP) {
            x += 8.0f;
        } else {
            x += 4.0f;
            y += 4.0f;
        }
        f32 cy = y + 13.0f;
        GP_INFO info;
        info.m_Flag = GP_INFO::UV_RECT;
        info.m_Uv[0] = 0.0f;
        info.m_Uv[1] = 1.0f;
        info.m_Uv[2] = 1.0f;
        info.m_Uv[3] = 0.0f;
        f32 pos[4][4];
        pos[0][0] = x;
        pos[0][1] = cy + 17.0f;
        pos[0][2] = 65535.0f;
        pos[0][3] = 1.0f;
        pos[2][0] = x;
        pos[2][1] = cy - 17.0f;
        pos[2][2] = 65535.0f;
        pos[2][3] = 1.0f;
        pos[1][0] = x + 34.0f;
        pos[1][1] = cy + 17.0f;
        pos[1][2] = 65535.0f;
        pos[1][3] = 1.0f;
        pos[3][0] = x + 34.0f;
        pos[3][1] = cy - 17.0f;
        pos[3][2] = 65535.0f;
        pos[3][3] = 1.0f;
        Gp_draw_polyFT4(pos, 0x80808080, 1, IDManager->getCommonTexAddr(47), cFont::TEXTURE_ADDR, 0x1CF0, &info, OT_TYPE_6, 2);
    }
}

void cMessDrawFont::drawNumber(MESS_FONT_ENV *pEnv) {
    f32 x = m_X;
    int time = m_Time;
    f32 y = m_Y;
    int no = getNumber(m_pCode);
    int digitNum = cMessCommon::getDigitNum(no);
    int unit = 1;

    for (u32 i = 1; i < digitNum; i++) {
        unit *= 10;
    }
    if (m_Flag & FLAG_RUBY) {
        y += (m_RubySpaceY + 12.0f) * m_ScaleY;
    }
    while (unit) {
        int digit = no / unit;
        time += MESS_LETTER_TIME;
        u16 code = getMessage()->getMessageAddr(MESS_DIGITS)[digit];
        getFont()->m_ScaleX = getScaleX(pEnv);
        getFont()->m_ScaleY = getScaleY(pEnv);
        getFont()->setColor(pEnv->m_Color);
        getFont()->draw(code, x, y, 65535.0f);
        x += getFont()->getWidth(code) * getScaleX(pEnv) + m_SpaceX * m_ScaleX;
        no -= digit * unit;
        if (time > m_To) {
            break;
        }
        unit /= 10;
    }
}

void cMessDrawFont::drawScrollMess(MESS_FONT_ENV *pEnv) {
    int time = m_To - m_Time;
    drawMessage(getScrollMessNo(), pEnv, m_X, m_Y, time);
}

void cMessDrawFont::initEnv(MESS_FONT_ENV *pEnv) {
    pEnv->m_Scale = 1.0f;
    pEnv->m_Color = MessFontColor[m_FontKind][m_Palette];
    pEnv->m_Flag = 0;
}

int cMessDrawFont::setEnvCode(const u16 *code, MESS_FONT_ENV *pEnv) {
    if ((*code >> 15) == 0) {
        return 0;
    }
    switch (*code & MESS_CODE_MASK) {
    case MESS_CODE_FONT_SCALE:
        pEnv->m_Scale = code[1] / 100.0f;
        return 1;
    case MESS_CODE_FONT_COLOR:
        pEnv->m_Color = (code[1] << 16) | code[2];
        return 1;
    case MESS_CODE_FONT_COLOR_OFF:
        pEnv->m_Color = MessFontColor[m_FontKind][m_Palette];
        return 1;
    case MESS_CODE_FONT_PALETTE:
        pEnv->m_Color = MessFontColor[m_FontKind][code[1]];
        return 1;
    case MESS_CODE_FONT_BOLD:
        pEnv->m_Flag |= MESS_FONT_ENV::FLAG_BOLD;
        return 1;
    case MESS_CODE_FONT_BOLD_OFF:
        pEnv->m_Flag &= ~MESS_FONT_ENV::FLAG_BOLD;
        return 1;
    }
    return 0;
}

void cMessDrawFont::getTextSize(const u16 *code, f32 *pW, f32 *pH) {
    MESS_FONT_ENV env;
    f32 width;
    f32 height;

    *pW = 0.0f;
    *pH = 0.0f;
    initEnv(&env);
    while (1) {
        code = getLineSize(code, &env, &width, &height);
        if (*pW < width) {
            *pW = width;
        }
        *pH += height;
        if (cMessCommon::isPageEndCode(*code)) {
            break;
        }
        *pH += m_SpaceY * m_ScaleY;
        code += cMessCommon::getCodeSize(*code);
    }
}

const u16 *cMessDrawFont::getLineSize(const u16 *code, MESS_FONT_ENV *pEnv, f32 *pW, f32 *pH) {
    *pW = 0.0f;
    *pH = 0.0f;
    while (1) {
        if ((*code >> 15) != 0) {
            setEnvCode(code, pEnv);
            if (cMessCommon::isSpaceCode(*code)) {
                break;
            }
        } else {
            *pW += m_SpaceX * m_ScaleX;
        }
        f32 width = getCodeWidth(code, pEnv);
        f32 height = getCodeHeight(code, pEnv);
        if (width != 0.0f) {
            *pW += width;
        }
        if (*pH < height) {
            *pH = height;
        }
        code += cMessCommon::getCodeSize(*code);
    }
    *pW -= m_SpaceX * m_ScaleX;
    return code;
}

const u16 *cMessDrawFont::getLineScale(const u16 *code, MESS_FONT_ENV *pEnv, f32 *pScale) {
    f32 max = 0.0f;

    *pScale = 0.0f;
    while (1) {
        if ((*code >> 15) != 0) {
            setEnvCode(code, pEnv);
            if (cMessCommon::isSpaceCode(*code)) {
                break;
            }
        }
        f32 height = getCodeLetterHeight(code, pEnv);
        if (max < height) {
            max = height;
            *pScale = getScaleY(pEnv);
        }
        code += cMessCommon::getCodeSize(*code);
    }
    return code;
}

f32 cMessDrawFont::getCodeWidth(const u16 *code, MESS_FONT_ENV *pEnv) {
    f32 width;

    if ((*code >> 15) != 0) {
        switch (*code & MESS_CODE_MASK) {
        case MESS_CODE_ANSWER:
            width = getScaleX(pEnv) * 40.0f;
            break;
        case MESS_CODE_NUMBER:
            width = getNumberWidth(getNumber(code), pEnv);
            break;
        case MESS_CODE_SCROLL_MESS:
            width = getMessageWidth(getScrollMessNo(), pEnv);
            break;
        default:
            width = 0.0f;
            break;
        }
    } else {
        if (!isIcon(code)) {
            width = Font->getWidth(*code) * getScaleX(pEnv);
        } else {
            width = getIconSize() * getScaleX(pEnv);
        }
    }
    return width;
}

f32 cMessDrawFont::getCodeHeight(const u16 *code, MESS_FONT_ENV *pEnv) {
    f32 height;

    if ((*code >> 15) != 0) {
        switch (*code & MESS_CODE_MASK) {
        case MESS_CODE_ANSWER:
            height = getScaleY(pEnv) * 26.0f;
            break;
        case MESS_CODE_NUMBER:
            height = getNumberHeight(getNumber(code), pEnv);
            break;
        case MESS_CODE_SCROLL_MESS:
            height = getMessageHeight(getScrollMessNo(), pEnv);
            break;
        default:
            height = 0.0f;
            break;
        }
    } else {
        if (isIcon(code)) {
            height = getIconSize() * getScaleY(pEnv);
            if (m_Flag & FLAG_RUBY) {
                height += (m_RubySpaceY + 12.0f) * m_ScaleY;
            }
        } else {
            height = Font->getHeight(*code) * getScaleY(pEnv);
            if (m_Flag & FLAG_RUBY) {
                height += (m_RubySpaceY + 12.0f) * m_ScaleY;
            }
        }
    }
    return height;
}

f32 cMessDrawFont::getCodeLetterHeight(const u16 *code, MESS_FONT_ENV *pEnv) {
    f32 height;

    if ((*code >> 15) != 0) {
        switch (*code & MESS_CODE_MASK) {
        case MESS_CODE_ANSWER:
            height = getScaleY(pEnv) * 26.0f;
            break;
        case MESS_CODE_NUMBER:
            height = getNumberHeight(getNumber(code), pEnv);
            break;
        case MESS_CODE_SCROLL_MESS:
            height = getMessageHeight(getScrollMessNo(), pEnv);
            break;
        default:
            height = 0.0f;
            break;
        }
    } else {
        if (isIcon(code)) {
            height = getIconSize() * getScaleY(pEnv);
            if (m_Flag & FLAG_RUBY) {
                height += (m_RubySpaceY + 12.0f) * m_ScaleY;
            }
        } else {
            height = Font->getLetterHeight(*code) * getScaleY(pEnv);
            if (m_Flag & FLAG_RUBY) {
                height += (m_RubySpaceY + 12.0f) * m_ScaleY;
            }
        }
    }
    return height;
}

f32 cMessDrawFont::getNumberWidth(int no, MESS_FONT_ENV *pEnv) {
    int digitNum = cMessCommon::getDigitNum(no);
    f32 width = 0.0f;
    int unit = 1;

    for (u32 i = 1; i < digitNum; i++) {
        unit *= 10;
    }
    while (unit) {
        int digit = no / unit;
        u16 code = getMessage()->getMessageAddr(MESS_DIGITS)[digit];
        width += Font->getWidth(code) * getScaleX(pEnv) + m_SpaceX * m_ScaleX;
        no -= digit * unit;
        unit /= 10;
    }
    return width - m_SpaceX * m_ScaleX;
}

int cMessDrawFont::isDigit(const u16 *code) {
    const u16 *digit = getMessage()->getMessageAddr(MESS_DIGITS);

    for (u32 i = 0; i < 10; i++, digit++) {
        if (*code == *digit) {
            return 1;
        }
    }
    return 0;
}

f32 cMessDrawFont::getNumberHeight(int no, MESS_FONT_ENV *pEnv) {
    int digitNum = cMessCommon::getDigitNum(no);
    f32 height = 0.0f;
    int unit = 1;

    for (u32 i = 1; i < digitNum; i++) {
        unit *= 10;
    }
    while (unit) {
        int digit = no / unit;
        u16 code = getMessage()->getMessageAddr(MESS_DIGITS)[digit];
        f32 letter = Font->getHeight(code) * getScaleY(pEnv);
        if (height < letter) {
            height = letter;
        }
        no -= digit * unit;
        unit /= 10;
    }
    if (m_Flag & FLAG_RUBY) {
        height += (m_RubySpaceY + 12.0f) * m_ScaleY;
    }
    return height;
}

f32 cMessDrawFont::getMessageWidth(u16 no, MESS_FONT_ENV *pEnv) {
    f32 width = 0.0f;
    const u16 *code = getMessage()->getMessageAddr(no);

    while (1) {
        if ((*code >> 15) != 0) {
            if ((*code & MESS_CODE_MASK) == MESS_CODE_END) {
                break;
            }
        } else {
            width += Font->getWidth(*code) * getScaleX(pEnv) + m_SpaceX * m_ScaleX;
        }
        code += cMessCommon::getCodeSize(*code);
    }
    return width - m_SpaceX * m_ScaleX;
}

f32 cMessDrawFont::getMessageHeight(u16 no, MESS_FONT_ENV *pEnv) {
    f32 height = 0.0f;
    const u16 *code = getMessage()->getMessageAddr(no);

    while (1) {
        if ((*code >> 15) != 0) {
            if ((*code & MESS_CODE_MASK) == MESS_CODE_END) {
                break;
            }
        } else {
            f32 letter = Font->getHeight(*code) * getScaleY(pEnv);
            if (height < letter) {
                height = letter;
            }
        }
        code += cMessCommon::getCodeSize(*code);
    }
    if (m_Flag & FLAG_RUBY) {
        height += (m_RubySpaceY + 12.0f) * m_ScaleY;
    }
    return height;
}

int cMessDrawFont::getNumber(const u16 *code) {
    return getMessage()->m_Number[code[1]];
}

u16 cMessDrawFont::getScrollMessNo() {
    return getMessage()->m_ScrollMessNo;
}

/* the first letters are pictures of the buttons */
int isIcon(const u16 *code) {
    switch (*code) {
    case 0: return 1;
    case 1: return 1;
    case 2: return 1;
    case 3: return 1;
    case 4: return 1;
    case 5: return 1;
    case 6: return 1;
    case 7: return 1;
    case 8: return 1;
    case 9: return 1;
    case 10: return 1;
    case 11: return 1;
    case 12: return 1;
    case 13: return 1;
    }
    return 0;
}

f32 getIconSize() {
    if (Sys.m_Language == cSys::LANGUAGE_JP) {
        return 26.0f;
    }
    return 32.0f;
}

void drawIcon(const u16 *code, f32 x, f32 y, f32 scale) {
    GP_INFO info;
    u32 *tex = IDManager->getCommonTexAddr(24);

    if (Sys.m_Language != cSys::LANGUAGE_JP) {
        y += 3.0f;
    }
    switch (*code) {
    case 0:
        info.m_Uv[0] = 0.0f;
        info.m_Uv[1] = 0.0f;
        info.m_Uv[2] = 0.25f;
        info.m_Uv[3] = 0.25f;
        break;
    case 1:
        info.m_Uv[0] = 0.25f;
        info.m_Uv[1] = 0.0f;
        info.m_Uv[2] = 0.5f;
        info.m_Uv[3] = 0.25f;
        break;
    case 2:
        info.m_Uv[0] = 0.5f;
        info.m_Uv[1] = 0.0f;
        info.m_Uv[2] = 0.75f;
        info.m_Uv[3] = 0.25f;
        break;
    case 3:
        info.m_Uv[0] = 0.75f;
        info.m_Uv[1] = 0.0f;
        info.m_Uv[2] = 1.0f;
        info.m_Uv[3] = 0.25f;
        break;
    case 4:
        info.m_Uv[0] = 0.5f;
        info.m_Uv[1] = 0.25f;
        info.m_Uv[2] = 0.75f;
        info.m_Uv[3] = 0.5f;
        break;
    case 5:
        info.m_Uv[0] = 0.0f;
        info.m_Uv[1] = 0.25f;
        info.m_Uv[2] = 0.25f;
        info.m_Uv[3] = 0.5f;
        break;
    case 6:
        info.m_Uv[0] = 0.75f;
        info.m_Uv[1] = 0.25f;
        info.m_Uv[2] = 1.0f;
        info.m_Uv[3] = 0.5f;
        break;
    case 7:
        info.m_Uv[0] = 0.25f;
        info.m_Uv[1] = 0.25f;
        info.m_Uv[2] = 0.5f;
        info.m_Uv[3] = 0.5f;
        break;
    case 8:
        info.m_Uv[0] = 0.25f;
        info.m_Uv[1] = 0.5f;
        info.m_Uv[2] = 0.5f;
        info.m_Uv[3] = 0.75f;
        break;
    case 9:
        info.m_Uv[0] = 0.0f;
        info.m_Uv[1] = 0.5f;
        info.m_Uv[2] = 0.25f;
        info.m_Uv[3] = 0.75f;
        break;
    case 10:
        info.m_Uv[0] = 0.75f;
        info.m_Uv[1] = 0.5f;
        info.m_Uv[2] = 1.0f;
        info.m_Uv[3] = 0.75f;
        break;
    case 11:
        info.m_Uv[0] = 0.5f;
        info.m_Uv[1] = 0.5f;
        info.m_Uv[2] = 0.75f;
        info.m_Uv[3] = 0.75f;
        break;
    case 12:
        info.m_Uv[0] = 0.25f;
        info.m_Uv[1] = 0.75f;
        info.m_Uv[2] = 0.5f;
        info.m_Uv[3] = 1.0f;
        break;
    case 13:
        info.m_Uv[0] = 0.0f;
        info.m_Uv[1] = 0.75f;
        info.m_Uv[2] = 0.25f;
        info.m_Uv[3] = 1.0f;
        break;
    default:
        return;
    }
    info.m_Flag = GP_INFO::UV_RECT;
    cVec pos[4];
    cVec min;
    cVec max;
    min = cVec(-1.0f, -1.0f, 0.0f);
    max = cVec(513.0f, 448.0f, 0.0f);
    f32 size = scale * 26.0f;
    pos[0].set(x, y, 65535.0f, 1.0f);
    pos[1].set(x + size, y, 65535.0f, 1.0f);
    pos[2].set(x, y + size, 65535.0f, 1.0f);
    pos[3].set(x + size, y + size, 65535.0f, 1.0f);
    Gp_draw_polyFT4((const f32 (*)[4])pos, 0x80808080, 1, tex, cFont::TEXTURE_ADDR, 0x1CF0, &info, OT_TYPE_6, 5);
}

void MessScript::draw() {
    if (flagTest(Sys.m_Flag58c, cSys::FLAG58C_NO_MESSAGE)) {
        return;
    }
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SUB_SCR)) {
        return;
    }
    switch (m_Kind) {
    case KIND_NORMAL:
        drawNormal();
        break;
    case KIND_NONE:
        break;
    case KIND_FREE:
        drawFree();
        break;
    case KIND_BALLOON:
        drawBalloon();
        break;
    case KIND_HIGH:
        drawHigh();
        break;
    case KIND_HIGHER:
        drawHigher();
        break;
    }
}

void MessScript::drawNormal() {
    m_Width = 480;
    m_Height = 136;
    m_PosX = 256;
    m_PosY = 386;
    m_TextX = 256;
    m_TextY = 386;
    drawText();
}

void MessScript::drawFree() {
    m_TextX = m_PosX;
    m_TextY = m_PosY;
    drawText();
}

void MessScript::drawBalloon() {
    m_TextX = m_PosX;
    m_TextY = m_PosY;
    setFontScale(1.0f, 1.0f);
    setSpace(1, -20);
    drawText();
    drawWindow();
}

void MessScript::drawWindow() {
    if (!flagTest(m_Flag, 3)) {
        return;
    }
    f32 width = MessDrawFont.m_Width + m_ScaleX * 24.0f;
    f32 x = m_PosX - 12.0f;
    f32 y = m_PosY - 12.0f;
    f32 height = MessDrawFont.m_Height + m_ScaleY * 24.0f;
    MESS_WINDOW *pWindow = &MessWindow;
    pWindow->m_pPart = MessWindowPart;
    pWindow->drawPart(0, MessWindowColor, x, y, 21.0f, 21.0f);
    pWindow->drawPart(1, MessWindowColor, x + 21.0f, y, width - 42.0f, 21.0f);
    pWindow->drawPart(2, MessWindowColor, x + width - 21.0f, y, 21.0f, 21.0f);
    pWindow->drawPart(3, MessWindowColor, x, y + 21.0f, 21.0f, height - 42.0f);
    pWindow->drawPart(4, MessWindowColor, x + 21.0f, y + 21.0f, width - 42.0f, height - 42.0f);
    pWindow->drawPart(5, MessWindowColor, x + width - 21.0f, y + 21.0f, 21.0f, height - 42.0f);
    pWindow->drawPart(6, MessWindowColor, x, y + height - 21.0f, 21.0f, 21.0f);
    pWindow->drawPart(7, MessWindowColor, x + 21.0f, y + height - 21.0f, width - 42.0f, 21.0f);
    pWindow->drawPart(8, MessWindowColor, x + width - 21.0f, y + height - 21.0f, 21.0f, 21.0f);
    switch (m_Arrow) {
    case ARROW_LEFT_TOP:
        pWindow->drawPart(9, MessWindowColor, x - 42.0f, y + 21.0f, m_ScaleX * 42.0f, m_ScaleY * 42.0f);
        break;
    case ARROW_RIGHT_TOP:
        pWindow->drawPart(9, MessWindowColor, x + width + 42.0f, y + 21.0f, m_ScaleX * -42.0f, m_ScaleY * 42.0f);
        break;
    case ARROW_LEFT_BOTTOM:
        pWindow->drawPart(9, MessWindowColor, x - 42.0f, y + height - 21.0f, m_ScaleX * 42.0f, m_ScaleY * -42.0f);
        break;
    case ARROW_RIGHT_BOTTOM:
        pWindow->drawPart(9, MessWindowColor, x + width + 42.0f, y + height - 21.0f, m_ScaleX * -42.0f, m_ScaleY * -42.0f);
        break;
    }
}

void MessScript::drawHigh() {
    m_Width = 480;
    m_Height = 120;
    m_PosX = 256;
    m_PosY = 368;
    m_TextX = 256;
    m_TextY = 368;
    drawText();
}

void MessScript::drawHigher() {
    m_Width = 480;
    m_Height = 120;
    m_PosX = 256;
    m_PosY = 324;
    m_TextX = 256;
    m_TextY = 324;
    drawText();
}

void MessScript::drawText() {
    if (!flagTest(m_Flag, 4)) {
        return;
    }
    m_pPageRuby = m_pRuby;
    while (m_pPageRuby) {
        if (*m_pPageRuby == 0xFFFF) {
            m_pPageRuby = 0;
        } else if (m_pText + *m_pPageRuby < m_pPage) {
            m_pPageRuby += m_pPageRuby[2] + 3;
        } else {
            break;
        }
    }
    MessDrawFont.setEnvInit();
    MessDrawFont.setBodyData(m_pText, m_pPage, m_pScript);
    MessDrawFont.setRubyData(m_pRuby, m_pPageRuby);
    MessDrawFont.setDrawCounter(m_PageTime, m_Time);
    MessDrawFont.setFlag(cMessDrawFont::FLAG_FIXED_WIDTH, 0);
    if (m_Kind == KIND_FREE) {
        MessDrawFont.setDrawPos(m_TextX, m_TextY, MESS_DRAW_FONT_LEFT);
        MessDrawFont.setScale(m_FontScaleX, m_FontScaleY);
        MessDrawFont.setSpace(m_SpaceX, m_SpaceY);
        MessDrawFont.setFont(m_FontKind, 0);
    } else if (m_Kind == KIND_BALLOON) {
        MessDrawFont.setDrawPos(m_TextX, m_TextY, MESS_DRAW_FONT_LEFT);
        MessDrawFont.setScale(m_FontScaleX, m_FontScaleY);
        MessDrawFont.setSpace(m_SpaceX, m_SpaceY);
        MessDrawFont.setFont(cMessDrawFont::FONT_BEIGE, 0);
    } else {
        MessDrawFont.setDrawPos(m_TextX, m_TextY, MESS_DRAW_FONT_CENTER);
        MessDrawFont.setFont(cMessDrawFont::FONT_BEIGE, 0);
        if (Sys.m_Language == cSys::LANGUAGE_JP) {
            MessDrawFont.setScale(0.9f, 1.0f);
        } else {
            MessDrawFont.setScale(0.9f, 1.1f);
        }
    }
    MessDrawFont.setRuby(1);
    MessDrawFont.setShadow(0);
    if (flagTest(m_Flag, 5)) {
        MessDrawFont.setSelect(m_Select);
    }
    MessDrawFont.draw(0, 0);
    if (m_Kind != KIND_FREE) {
        MessDrawFont.setShadow(1);
        MessDrawFont.draw(0, 0);
        MessDrawFont.setShadow(0);
    }
}

void MESS_WINDOW::drawRect(int no, u32 color, f32 left, f32 top, f32 right, f32 bottom) {
    const MESS_WINDOW_PART *pPart = &m_pPart[no];
    int tex = pPart->m_Tex;
    if (tex == -1) {
        tex = m_Tex;
    }
    u32 *pTex = (u32 *)(Sys.m_pTex[tex] + (u32)Sys.m_pTex);
    GP_INFO info;
    f32 pos[2][4];
    info.m_Flag = GP_INFO::UV_RECT;
    info.m_Uv[0] = pPart->m_Uv[0];
    info.m_Uv[1] = pPart->m_Uv[1];
    info.m_Uv[2] = pPart->m_Uv[2];
    info.m_Uv[3] = pPart->m_Uv[3];
    pos[0][0] = left;
    pos[0][1] = top;
    pos[0][2] = 65535.0f;
    pos[0][3] = 1.0f;
    pos[1][0] = right;
    pos[1][1] = bottom;
    pos[1][2] = 65535.0f;
    pos[1][3] = 1.0f;
    Gp_draw_spriteFT4(pos, color, 1, pTex, cFont::TEXTURE_ADDR, 0x1CF0, &info, OT_TYPE_6, 2);
}

void MESS_WINDOW::drawPart(int no, u32 color, f32 x, f32 y, f32 width, f32 height) {
    drawRect(no, color, x, y, x + width, y + height);
}

void MessScript::clear() {
    *this = MessScriptEmpty;
}

void MessScript::init(u16 no, u8 group, cObj *pObj) {
    m_Flag |= FLAG_USED;
    setObj(pObj);
    m_Group = group;
    m_pVoiceData = 0;
    field_0x2d = 0;
    m_WaitCount = 0;
    m_Wait = 0;
    m_StartCut = 0;
    m_EndCut = 0;
    m_EndFrame = 0;
    m_Page = m_VoiceId = -1;
    setMessage(no);
    m_State = STATE_START;
    m_Step = 0;
    m_StepSub = 0;
    m_StateSub = 0;
}

void MessScript::setMessage(u16 no) {
    const u16 *text = getMessage()->getMessageAddr(no);
    const u16 *ruby = getMessage()->getRubyAddr(no);

    m_Select = 0;
    field_0x88 = 0xFFFF;
    m_Flag |= FLAG_SPEAK;
    m_VoiceKind = VOICE_OBJ;
    m_Kind = KIND_NORMAL;
    m_KeyMode = 0;
    for (u32 i = 0; i < VOICE_NUM; i++) {
        m_VoiceQueue[i] = 0xFFFF;
    }
    m_No = no;
    m_pText = m_pPage = m_pScript = text;
    m_Speed = 1.0f;
    m_Page = -1;
    m_Time = 0;
    m_ScriptTime = 0;
    m_PageTime = 0;
    m_pRuby = ruby;
    field_0x38 = 0;
    m_pPageRuby = ruby;
    field_0x3c = 0;
}

void MessScript::setObj(cObj *pObj) {
    m_pObj = pObj;
}

void MessScript::link(MessScript *pPrev, MessScript *pNext, s16 priority, u16 id) {
    if (pPrev) {
        pPrev->m_pNext = this;
    }
    if (pNext) {
        pNext->m_pPrev = this;
    }
    m_pPrev = pPrev;
    m_pNext = pNext;
    m_Priority = priority;
    m_Id = id;
}

MessScript *MessScript::unlink() {
    if (m_pPrev) {
        m_pPrev->m_pNext = m_pNext;
    }
    if (m_pNext) {
        m_pNext->m_pPrev = m_pPrev;
    }
    return m_pNext;
}

void MessScript::end() {
    if (m_Flag & FLAG_USED) {
        if (m_pVoiceData) {
            Snd.SeDataDelete(m_VoiceId);
        }
        m_pVoiceData = 0;
        m_VoiceId = -1;
        if (!getMessage()->isCamKeep()) {
            setCamera(0, 0);
        } else {
            getMessage()->clearCamKeep();
        }
        onPageEnd();
        m_Flag &= ~FLAG_USED;
        m_State = STATE_END;
        m_Step = 0;
        m_StepSub = 0;
        m_StateSub = 0;
    }
}

void MessScript::startClose() {
    m_Flag |= FLAG_CLOSE;
    if (m_State != STATE_CLOSE && m_State != STATE_END) {
        m_State = STATE_CLOSE;
        m_Step = 0;
        m_StepSub = 0;
        m_StateSub = 0;
    }
}

/* Is there a picture for the texts? GUESS: nothing calls this function, all that is left of it in the game is its text */
bool isMessTexture() {
    return SearchData(Sys.m_pSysData, "TM3", 0) != 0;
}
