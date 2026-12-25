#include "cIDParam.h"
#include "string.h"

cIDParam::cIDParam() {
    initialize();
}

void cIDParam::initialize() {
    memset(this, 0, sizeof(cIDParam));
    m_OtType = ID_OT_TYPE_DEFAULT;
    m_OtNo = ID_OT_NO_DEFAULT;
    m_Color.rgba = ID_COLOR_DEFAULT;
    m_X = 256.0f;
    m_Y = 224.0f;
    m_ParentNo = -1;
    m_Id = -1;
    field_0x10 = 0.0f;
    m_W = 0.0f;
    m_H = 0.0f;
    m_U1 = 1.0f;
    m_V1 = 1.0f;
    m_ScaleX = 1.0f;
    m_ScaleY = 1.0f;
    field_0x30 = 1.0f;
    m_TexAnimColumns = 1;
    m_TexAnimRows = 1;
    m_TexAnimWait = 1;
    m_PosNum = 1;
    m_PosKeyNum = 1;
    m_ScaleKeyNum = 1;
    m_RotKeyNum = 1;
    m_ColorKeyNum = 1;
    m_ColorEnd.rgba = ID_COLOR_DEFAULT;
}

cIDWork::cIDWork() {
    initialize();
}

void cIDWork::initialize() {
    memset(this, 0, sizeof(cIDParam)); /* the size of the wrong class: what lies behind the work is cleared too */
    m_OtType = ID_OT_TYPE_DEFAULT;
    m_OtNo = ID_OT_NO_DEFAULT;
    m_Color.rgba = ID_COLOR_DEFAULT;
    m_V1 = 1.0f;
    m_U1 = 1.0f;
    m_ScaleX = 1.0f;
    m_TexCount = 0;
    m_PosCount = 0;
    m_RotCount = 0;
    m_ColorCount = 0;
    m_ScaleCount = 0;
}
