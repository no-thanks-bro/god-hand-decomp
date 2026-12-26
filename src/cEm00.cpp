#include "cEm00.h"
#include "Sys.h"
#include "cPlBase.h"
#include "capVu0.h"
#include "dbObj.h"
#include "fpu.h"
#include "math.h"
#include "mesh.h"
#include "turn.h"
#include "include_asm.h"

/* ---- constructor and destructor ---- */

cEm00::cEm00() {
    m_pClassName = "cEm00";
}

INCLUDE_ASM(_$_5cEm00);

/* ---- setup: kind, model, clothes, weapon ---- */

INCLUDE_ASM(func_002022D0);

/* ---- clothes and model; Release, Move ---- */

INCLUDE_ASM(func_00207EE0__5cEm00);

INCLUDE_ASM(func_00208260__5cEm00);

INCLUDE_ASM(func_00208268__5cEm00);

INCLUDE_ASM(Release__5cEm00);

INCLUDE_ASM(Move__5cEm00);

/* ---- what it does next ---- */

INCLUDE_ASM(func_0020A178__5cEm00);

INCLUDE_ASM(func_0020CAC8__5cEm00i);

INCLUDE_ASM(func_0020CD00__5cEm00);

INCLUDE_ASM(func_0020D138__5cEm00);

/* ---- what it does next; the choice of the state while it acts (m_Rno0 0 and 3) ---- */

INCLUDE_ASM(func_0020D140__5cEm00);

INCLUDE_ASM(func_0020D398__5cEm00);

INCLUDE_ASM(func_0020DA18__5cEm00);

INCLUDE_ASM(func_0020DCF0__5cEm00);

INCLUDE_ASM(func_0020E480__5cEm00);

INCLUDE_ASM(func_0020EF08__5cEm00);

INCLUDE_ASM(func_0020F310__5cEm00);

INCLUDE_ASM(func_0020F3C0__5cEm00);

/* ---- acting: states 0 to 3 ---- */

INCLUDE_ASM(func_0020FBB8__5cEm00);

INCLUDE_ASM(func_00210EE8__5cEm00);

INCLUDE_ASM(func_002112F0__5cEm00);

INCLUDE_ASM(func_00211C08__5cEm00);

/* ---- acting: states 4 to 10 ---- */

INCLUDE_ASM(func_00212C08__5cEm00);

INCLUDE_ASM(func_002130C8__5cEm00);

INCLUDE_ASM(func_00213710__5cEm00);

INCLUDE_ASM(func_00213EA8__5cEm00);

INCLUDE_ASM(func_00214298__5cEm00);

INCLUDE_ASM(func_002147D0__5cEm00);

INCLUDE_ASM(func_00214DE0__5cEm00);

/* ---- acting: states 11 to 18 ---- */

INCLUDE_ASM(func_00215D40__5cEm00);

INCLUDE_ASM(func_00216078__5cEm00);

INCLUDE_ASM(func_00216760__5cEm00);

INCLUDE_ASM(func_00216B58__5cEm00);

INCLUDE_ASM(func_002170B8__5cEm00);

INCLUDE_ASM(func_00217310__5cEm00);

INCLUDE_ASM(func_00217560__5cEm00);

INCLUDE_ASM(func_00217980__5cEm00);

/* ---- acting: states 19 and 20 ---- */

INCLUDE_ASM(func_00218C48__5cEm00);

INCLUDE_ASM(func_0021A218__5cEm00);

/* ---- acting: state 21 ---- */

INCLUDE_ASM(func_0021A538__5cEm00);

/* ---- acting: state 22 ---- */

INCLUDE_ASM(func_0021FD50__5cEm00);

/* ---- acting: states 24 to 32 ---- */

INCLUDE_ASM(func_00223470__5cEm00);

INCLUDE_ASM(func_002236E8__5cEm00);

INCLUDE_ASM(func_00224090__5cEm00);

INCLUDE_ASM(func_00224A28__5cEm00);

INCLUDE_ASM(func_00225110__5cEm00);

INCLUDE_ASM(func_002256C8__5cEm00);

INCLUDE_ASM(func_002258C0__5cEm00);

INCLUDE_ASM(func_00225E30__5cEm00);

INCLUDE_ASM(func_002261C8__5cEm00);

/* ---- acting: states 33 to 45 ---- */

INCLUDE_ASM(func_00226450__5cEm00);

INCLUDE_ASM(func_002266F0__5cEm00);

INCLUDE_ASM(func_002269F0__5cEm00);

INCLUDE_ASM(func_002274A0__5cEm00);

INCLUDE_ASM(func_002276B0__5cEm00);

INCLUDE_ASM(func_00227BB0__5cEm00);

INCLUDE_ASM(func_00227CA8__5cEm00);

INCLUDE_ASM(func_00227FE8__5cEm00);

INCLUDE_ASM(func_002282B8__5cEm00);

INCLUDE_ASM(func_002284C8__5cEm00);

INCLUDE_ASM(func_002289B8__5cEm00);

INCLUDE_ASM(func_00228E18__5cEm00);

INCLUDE_ASM(func_00229268__5cEm00);

/* ---- acting: states 46 to 58 ---- */

INCLUDE_ASM(func_002294E0__5cEm00);

INCLUDE_ASM(func_002299C0__5cEm00);

INCLUDE_ASM(func_00229D08__5cEm00);

INCLUDE_ASM(func_0022A258__5cEm00);

INCLUDE_ASM(func_0022A3F8__5cEm00);

INCLUDE_ASM(func_0022A8D0__5cEm00);

INCLUDE_ASM(func_0022ACE0__5cEm00);

INCLUDE_ASM(func_0022AF90__5cEm00);

INCLUDE_ASM(func_0022B358__5cEm00);

INCLUDE_ASM(func_0022B790__5cEm00);

INCLUDE_ASM(func_0022B9E0__5cEm00);

INCLUDE_ASM(func_0022BD10__5cEm00);

INCLUDE_ASM(func_0022C1A8__5cEm00);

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

INCLUDE_ASM(func_00230F20__5cEm00);

INCLUDE_ASM(func_002311A8__5cEm00);

INCLUDE_ASM(func_00231300__5cEm00);

/* ---- acting: states 68 to 73 ---- */

INCLUDE_ASM(func_00231AC0__5cEm00);

INCLUDE_ASM(func_00232500__5cEm00);

INCLUDE_ASM(func_00233248__5cEm00);

INCLUDE_ASM(func_00233738__5cEm00);

INCLUDE_ASM(func_00233DD8__5cEm00);

INCLUDE_ASM(func_00234368__5cEm00);

/* ---- acting: states 74 to 85 ---- */

INCLUDE_ASM(func_002349F8__5cEm00);

INCLUDE_ASM(func_00234D30__5cEm00);

INCLUDE_ASM(func_00235DB8__5cEm00);

INCLUDE_ASM(func_00236190__5cEm00);

INCLUDE_ASM(func_002363E8__5cEm00);

INCLUDE_ASM(func_002367C0__5cEm00);

INCLUDE_ASM(func_00236C60__5cEm00);

INCLUDE_ASM(func_00236D98__5cEm00);

INCLUDE_ASM(func_00236ED0__5cEm00);

INCLUDE_ASM(func_00237078__5cEm00);

INCLUDE_ASM(func_002373B0__5cEm00);

INCLUDE_ASM(func_002376C0__5cEm00);

INCLUDE_ASM(func_002376D0__5cEm00);

/* ---- acting: states 86 to 100, 102 and 173 ---- */

INCLUDE_ASM(func_00237AB0__5cEm00);

INCLUDE_ASM(func_00237E90__5cEm00);

INCLUDE_ASM(func_00237F98__5cEm00);

INCLUDE_ASM(func_002380D0__5cEm00);

INCLUDE_ASM(func_002383D0__5cEm00);

INCLUDE_ASM(func_002387B8__5cEm00);

INCLUDE_ASM(func_00238898__5cEm00);

INCLUDE_ASM(func_00238C50__5cEm00);

INCLUDE_ASM(func_00238F10__5cEm00);

INCLUDE_ASM(func_00239240__5cEm00);

INCLUDE_ASM(func_00239570__5cEm00);

INCLUDE_ASM(func_00239698__5cEm00);

INCLUDE_ASM(func_002397C0__5cEm00);

INCLUDE_ASM(func_00239B88__5cEm00);

INCLUDE_ASM(func_0023A010__5cEm00);

INCLUDE_ASM(func_0023A138__5cEm00);

INCLUDE_ASM(GetPlMotion__5cEm0015EM00_PLMOT_TYPEff);

INCLUDE_ASM(func_0023A950__5cEm00);

/* ---- acting: states 103 to 110 ---- */

INCLUDE_ASM(func_0023AAD0__5cEm00);

INCLUDE_ASM(func_0023ADB8__5cEm00);

INCLUDE_ASM(func_0023AFD8__5cEm00);

INCLUDE_ASM(func_0023B678__5cEm00);

INCLUDE_ASM(func_0023B968__5cEm00);

INCLUDE_ASM(func_0023C620__5cEm00);

INCLUDE_ASM(func_0023D410__5cEm00);

INCLUDE_ASM(func_0023D568__5cEm00);

/* ---- acting: states 111 to 116 ---- */

INCLUDE_ASM(func_0023D7D0__5cEm00);

INCLUDE_ASM(func_0023E6B0__5cEm00);

INCLUDE_ASM(func_0023F028__5cEm00);

INCLUDE_ASM(func_0023F5C8__5cEm00);

INCLUDE_ASM(func_0023F970__5cEm00);

INCLUDE_ASM(func_0023FA88__5cEm00);

/* ---- acting: states 117 to 127 ---- */

INCLUDE_ASM(func_00240548__5cEm00);

INCLUDE_ASM(func_00240FA0__5cEm00);

INCLUDE_ASM(func_002412A8__5cEm00);

INCLUDE_ASM(func_00241500__5cEm00);

INCLUDE_ASM(func_00241908__5cEm00);

INCLUDE_ASM(func_00241C18__5cEm00);

INCLUDE_ASM(func_00241EB0__5cEm00);

INCLUDE_ASM(func_00242388__5cEm00);

INCLUDE_ASM(func_002426A0__5cEm00);

INCLUDE_ASM(func_00242880__5cEm00);

INCLUDE_ASM(func_00242B68__5cEm00);

/* ---- acting: states 128 to 142 ---- */

INCLUDE_ASM(func_00243408__5cEm00);

INCLUDE_ASM(func_002439A0__5cEm00);

INCLUDE_ASM(func_00243FA0__5cEm00);

INCLUDE_ASM(func_00244398__5cEm00);

INCLUDE_ASM(func_00244610__5cEm00);

INCLUDE_ASM(func_00244708__5cEm00);

INCLUDE_ASM(func_002448E0__5cEm00);

INCLUDE_ASM(func_00244CF8__5cEm00);

INCLUDE_ASM(func_00244FC8__5cEm00);

INCLUDE_ASM(func_00245538__5cEm00);

INCLUDE_ASM(func_002457D0__5cEm00);

INCLUDE_ASM(func_00245A18__5cEm00);

INCLUDE_ASM(func_00246088__5cEm00);

INCLUDE_ASM(func_002461F0__5cEm00);

INCLUDE_ASM(func_00246370__5cEm00);

/* ---- acting: states 143 to 160 ---- */

INCLUDE_ASM(func_002464E0__5cEm00);

INCLUDE_ASM(func_00246698__5cEm00);

INCLUDE_ASM(func_00246D18__5cEm00);

INCLUDE_ASM(func_00246F40__5cEm00);

INCLUDE_ASM(func_00247050__5cEm00);

INCLUDE_ASM(func_00247218__5cEm00);

INCLUDE_ASM(func_00247320__5cEm00);

INCLUDE_ASM(func_00247588__5cEm00);

INCLUDE_ASM(func_00247708__5cEm00);

INCLUDE_ASM(func_002477F0__5cEm00);

INCLUDE_ASM(func_002478B8__5cEm00);

INCLUDE_ASM(func_002478D8__5cEm00);

INCLUDE_ASM(func_00247B18__5cEm00);

INCLUDE_ASM(func_00247E60__5cEm00);

INCLUDE_ASM(func_00248058__5cEm00);

INCLUDE_ASM(func_00248738__5cEm00);

INCLUDE_ASM(func_00248D00__5cEm00);

INCLUDE_ASM(func_00248FE0__5cEm00);

INCLUDE_ASM(func_00249250__5cEm00);

/* ---- acting: states 161 to 172; the choice of the state while it is hurt (m_Rno0 1) ---- */

INCLUDE_ASM(func_002495E0__5cEm00f);

INCLUDE_ASM(func_00249770__5cEm00f);

INCLUDE_ASM(func_002498A8__5cEm00f);

INCLUDE_ASM(func_00249960__5cEm00);

INCLUDE_ASM(func_00249AB0__5cEm00);

INCLUDE_ASM(func_00249EF8__5cEm00);

INCLUDE_ASM(func_0024A0B0__5cEm00);

INCLUDE_ASM(func_0024A518__5cEm00);

INCLUDE_ASM(func_0024A768__5cEm00);

INCLUDE_ASM(func_0024AA68__5cEm00);

INCLUDE_ASM(func_0024ABC0__5cEm00);

INCLUDE_ASM(func_0024AE50__5cEm00);

INCLUDE_ASM(func_0024B218__5cEm00);

INCLUDE_ASM(func_0024B3D0__5cEm00);

INCLUDE_ASM(func_0024B660__5cEm00);

INCLUDE_ASM(func_0024BB68__5cEm00);

INCLUDE_ASM(func_0024BDA0__5cEm00);

INCLUDE_ASM(func_0024BF20__5cEm00);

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

INCLUDE_ASM(func_00257560__5cEm00);

INCLUDE_ASM(func_00257948__5cEm00);

INCLUDE_ASM(func_00257E90__5cEm00);

INCLUDE_ASM(func_002580B8__5cEm00);

INCLUDE_ASM(func_00258C40__5cEm00);

INCLUDE_ASM(func_00258D80__5cEm00);

INCLUDE_ASM(func_002591F8__5cEm00);

INCLUDE_ASM(func_00259548__5cEm00);

INCLUDE_ASM(func_00259A88__5cEm00);

/* ---- hurt: states 21 to 34 ---- */

INCLUDE_ASM(func_0025A3E8__5cEm00);

INCLUDE_ASM(func_0025A920__5cEm00);

INCLUDE_ASM(func_0025AB70__5cEm00);

INCLUDE_ASM(func_0025ADC0__5cEm00);

INCLUDE_ASM(func_0025B158__5cEm00);

INCLUDE_ASM(func_0025B5A8__5cEm00);

INCLUDE_ASM(func_0025B6E8__5cEm00);

INCLUDE_ASM(func_0025B9F0__5cEm00);

INCLUDE_ASM(func_0025BCC0__5cEm00);

INCLUDE_ASM(func_0025C010__5cEm00);

INCLUDE_ASM(func_0025C1D0__5cEm00);

INCLUDE_ASM(func_0025C5D8__5cEm00);

INCLUDE_ASM(func_0025C830__5cEm00);

INCLUDE_ASM(func_0025CCC0__5cEm00);

/* ---- hurt: states 35 to 39; dying (m_Rno0 2): states 0 to 4 ---- */

INCLUDE_ASM(func_0025D0B8__5cEm00);

INCLUDE_ASM(func_0025D678__5cEm00);

INCLUDE_ASM(func_0025DB70__5cEm00);

INCLUDE_ASM(func_0025DE58__5cEm00);

INCLUDE_ASM(func_0025E248__5cEm00);

INCLUDE_ASM(func_0025E600__5cEm00);

INCLUDE_ASM(func_0025E790__5cEm00);

INCLUDE_ASM(func_0025ED00__5cEm00);

INCLUDE_ASM(func_0025F1F0__5cEm00);

INCLUDE_ASM(func_0025FA18__5cEm00);

INCLUDE_ASM(func_0025FCF8__5cEm00);

INCLUDE_ASM(func_0025FE30__5cEm00Uii);

/* ---- creating other enemies; the volumes of its blows ---- */

INCLUDE_ASM(func_00260278__5cEm00);

INCLUDE_ASM(func_00260438__5cEm00);

INCLUDE_ASM(func_00260650__5cEm00);

INCLUDE_ASM(func_002606E8__5cEm006eObjId);

INCLUDE_ASM(func_00260890__5cEm00i);

INCLUDE_ASM(func_002609A8__5cEm00iiiis);

INCLUDE_ASM(func_002609E0__5cEm00iiiis);

INCLUDE_ASM(func_002609F8__5cEm00iiiis);

INCLUDE_ASM(func_00260A10__5cEm00iP4cVec);

INCLUDE_ASM(func_00260B30__5cEm00);

INCLUDE_ASM(func_00262750__5cEm00Ui);

INCLUDE_ASM(func_00262980__5cEm00);

INCLUDE_ASM(func_00262A10__5cEm00);

/* ---- the reaction to a blow ---- */

INCLUDE_ASM(func_00262AA8__5cEm00);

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

INCLUDE_ASM(func_00268788__5cEm00);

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
                func_00273F08();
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

INCLUDE_ASM(func_0026A638__5cEm00i);

INCLUDE_ASM(func_0026A838__5cEm00i);

INCLUDE_ASM(func_0026A938__5cEm00ii);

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

INCLUDE_ASM(func_0026AB20__5cEm00P9cOmWeapon6eObjId);

INCLUDE_ASM(func_0026ADF8__5cEm00P9cOmWeaponi);

INCLUDE_ASM(func_0026AF20__5cEm00P9cOmWeaponi);

INCLUDE_ASM(func_0026B1E8__5cEm00);

/* ---- things that it throws and shoots ---- */

INCLUDE_ASM(func_0026B240__5cEm00P9cOmWeapon6eObjIdi);

INCLUDE_ASM(func_0026B4E8__5cEm00);

INCLUDE_ASM(func_0026B600__5cEm00);

INCLUDE_ASM(func_0026B9E8__5cEm00);

INCLUDE_ASM(func_0026BAD8__5cEm00Uii);

INCLUDE_ASM(func_0026BB70__5cEm00);

INCLUDE_ASM(func_0026BBD0__5cEm00P9cOmWeapon);

INCLUDE_ASM(func_0026BDD0__5cEm00P9cOmWeapon);

INCLUDE_ASM(func_0026BEF0__5cEm00ii);

INCLUDE_ASM(func_0026DB00__5cEm00ii);

/* ---- going to a place; stun and anger; what is around it ---- */

INCLUDE_ASM(func_0026E258__5cEm00);

INCLUDE_ASM(func_0026E458__5cEm00);

INCLUDE_ASM(func_0026E588__5cEm00);

INCLUDE_ASM(func_0026E6B0__5cEm00);

INCLUDE_ASM(func_0026E7A0);

INCLUDE_ASM(func_0026E7A8);

INCLUDE_ASM(func_0026E7D8__5cEm00);

INCLUDE_ASM(setGoto__5cEm00RC4cVec14EM00_GOTO_TYPEUif);

INCLUDE_ASM(func_0026EA28);

INCLUDE_ASM(func_0026EA50__5cEm00);

INCLUDE_ASM(func_0026EB00__5cEm00);

INCLUDE_ASM(func_0026EB20__5cEm00);

INCLUDE_ASM(func_0026EC60__5cEm00);

INCLUDE_ASM(func_0026ECC0);

INCLUDE_ASM(func_0026ECD0__5cEm00i);

INCLUDE_ASM(func_0026EE40__5cEm00ii);

INCLUDE_ASM(func_0026EF60__5cEm00);

INCLUDE_ASM(ckDown__5cEm00);

INCLUDE_ASM(func_0026F120__5cEm00);

INCLUDE_ASM(func_0026F1D8__5cEm00);

INCLUDE_ASM(func_0026F200);

INCLUDE_ASM(func_0026F2B8);

INCLUDE_ASM(func_0026F2F0);

INCLUDE_ASM(func_0026F308__5cEm00);

INCLUDE_ASM(func_0026F318);

INCLUDE_ASM(func_0026F328__5cEm00);

INCLUDE_ASM(func_0026F478__5cEm00);

INCLUDE_ASM(func_00270160__5cEm00iff);

INCLUDE_ASM(func_00270338__5cEm00);

INCLUDE_ASM(func_002705D8__5cEm00);

INCLUDE_ASM(func_00270C78__5cEm00);

INCLUDE_ASM(func_00270D00__5cEm00);

INCLUDE_ASM(func_00270DB0__5cEm00);

INCLUDE_ASM(func_00271148__5cEm00);

INCLUDE_ASM(func_00271298__5cEm00);

/* ---- clothes, neck, places, items; what events set ---- */

INCLUDE_ASM(func_00271410__5cEm00);

INCLUDE_ASM(func_002714B0__5cEm00);

INCLUDE_ASM(func_002714E8__5cEm00);

INCLUDE_ASM(func_00271518__5cEm00P4cVec);

INCLUDE_ASM(func_002717D0__5cEm00);

INCLUDE_ASM(func_00271810__5cEm00);

INCLUDE_ASM(func_00271EB0__5cEm00);

void cEm00::StartAction() {
    m_Flag |= FLAG_START_ACTION;
}

INCLUDE_ASM(func_00272588__5cEm00);

INCLUDE_ASM(func_00272688__5cEm00);

INCLUDE_ASM(func_002726F8__5cEm00);

INCLUDE_ASM(func_00272DD8__5cEm00);

INCLUDE_ASM(func_00273230__5cEm00);

INCLUDE_ASM(func_00273630__5cEm00);

INCLUDE_ASM(CkDevilEvent__5cEm00);

void cEm00::setSitChair(const cVec &pos, f32 ang) {
    m_Flag &= ~FLAG_START_ACTION;
    field_0x16ec = 0;
    m_PosOld = pos;
    *m_pPos = m_PosOld;
    m_Rot.y = ang;
    m_Set.field_0x30 = 5;
    m_Rno0 = 0;
    m_Rno1 = 1;
    m_Rno2 = 0;
    m_Rno3 = 0;
}

INCLUDE_ASM(func_002736F8);

INCLUDE_ASM(func_00273748__5cEm00);

INCLUDE_ASM(func_00273960__5cEm00f);

INCLUDE_ASM(func_00273C38__5cEm00);

void cEm00::setAlphaMode(bool on) {
    field_0x1868 = on;
}

INCLUDE_ASM(func_00273D30__5cEm00);

INCLUDE_ASM(func_00273EB8__5cEm00);

INCLUDE_ASM(func_00273EE0__5cEm00);

INCLUDE_ASM(func_00273F08__5cEm00);

INCLUDE_ASM(func_00273F98__5cEm00);

INCLUDE_ASM(func_00274018__5cEm00);

INCLUDE_ASM(func_002740D8__5cEm00);

void cEm00::setNoLost() {
    m_Flag2 |= FLAG2_NO_LOST;
}

INCLUDE_ASM(func_00274150__5cEm00);

INCLUDE_ASM(func_00274238__5cEm00b);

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

INCLUDE_ASM(func_00274D18__5cEm00);

INCLUDE_ASM(func_00274E98__5cEm00);

INCLUDE_ASM(func_00274F50__5cEm00);

INCLUDE_ASM(func_00274FE8__5cEm00);

INCLUDE_ASM(setR302Switch__5cEm00);

INCLUDE_ASM(func_002751F0__5cEm00);

INCLUDE_ASM(setSuspend__5cEm00b);

INCLUDE_ASM(setDevilFlag__5cEm00);

INCLUDE_ASM(setDevilEventFlag__5cEm00);

INCLUDE_ASM(ckBananaDance__5cEm00);

INCLUDE_ASM(func_00275668__5cEm00);

INCLUDE_ASM(func_00275888__5cEm00f);

INCLUDE_ASM(getLockOnPos__5cEm00);

INCLUDE_ASM(func_00275D68__5cEm00);

INCLUDE_ASM(func_00275DA8__5cEm00);

INCLUDE_ASM(func_00276090);

INCLUDE_ASM(offSunglass__5cEm00b);

INCLUDE_ASM(setR608EventEnd__5cEm00);

INCLUDE_ASM(setEm65Separate__5cEm00);

INCLUDE_ASM(setNeckMoveOff__5cEm00);

INCLUDE_ASM(setNeckMoveOn__5cEm00);

INCLUDE_ASM(setPos__5cEm00RC4cVec);

INCLUDE_ASM(func_00276468__5cEm00);

INCLUDE_ASM(func_00276478__5cEm00);

INCLUDE_ASM(func_00276618);

INCLUDE_ASM(__tf5cEm00);

INCLUDE_ASM(func_002767E0);

INCLUDE_ASM(func_002767E8);
