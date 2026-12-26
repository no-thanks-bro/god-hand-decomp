// func_00271810 (effects and sounds of a blow), 91%: 425 instructions, the game has 423. The only difference is one saved register too many:
// pParts gets $s1 here, needs $a0, so the address of param moves to $s3 and the frame grows by 0x10 (one lbu/lui of m_HeatMode follows).
// It must be a register that does not live across a call: the switch without a default leaves pParts without a value on one path, back to irand().
// One form was compiled. Next ideas: `default:` with return in the switch over irand() & 7; pParts = 0 first; one variable for the whole function.
// Needs cEmManage.h, cHeatSys.h and: extern "C" int func_0012C748(cPlBase *pPl); (as in cEmBase.cpp)
void cEm00::func_00271810() {
    cPlBase *pPl = Getplayer();
    cVec pos;
    tagEFF_PARAM param;
    param.field_0x40 = m_Scale.y;
    if (m_pDamageTake && m_pDamageTake->field_0x46 == 85) {
        Snd.SeCall(SE_BLK_0, 299, *this, 0, 0, 0, 0);
    }
    switch (field_0x564) {
    default:
        if (m_pDamageTake == 0) {
            break;
        }
        if (m_pDamageTake->field_0x46 >= 54) {
            break;
        }
        if (m_pDamageTake->field_0x46 < 52) {
            break;
        }
    case OBJ_ID_EM07:
    case OBJ_ID_EM40:
    case OBJ_ID_EM49:
    case OBJ_ID_EM4A:
    case OBJ_ID_EM4E:
        SetEffect(eEffDataType_58, (eEffId)0x9E, this, &param, -1, (cObj *)-1);
        Snd.SeCall(SE_BLK_0, 299, *this, 0, 0, 0, 0);
        break;
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
        SetEffect((eEffDataType)0xCD, (eEffId)0x16, this, &param, -1, (cObj *)-1);
        Snd.SeCall(SE_BLK_0, 299, *this, 0, 0, 0, 0);
        break;
    }
    if (m_pDamageTake->field_0x46 == 35) {
        switch (field_0x564) {
        default: {
            cParts *pParts;
            switch (irand() & 7) {
            case 0:
                pParts = getParts(1);
                break;
            case 1:
                pParts = getParts(2);
                break;
            case 2:
                pParts = getParts(3);
                break;
            case 3:
                pParts = getParts(4);
                break;
            case 4:
                pParts = getParts(9);
                break;
            case 5:
                pParts = getParts(15);
                break;
            case 6:
                pParts = getParts(18);
                break;
            case 7:
                pParts = getParts(22);
                break;
            }
            if (pParts == 0) {
                return;
            }
            pos = *pParts->m_pPos;
            pos.x += fRand1_1() * 0.1f;
            pos.y += fRand1_1() * 0.1f;
            pos.z += fRand1_1() * 0.1f;
            SetEffectPos(eEffDataType_0, (eEffId)12, 0, pos, 1.0f, -1);
            break;
        }
        case OBJ_ID_EM60:
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
        case OBJ_ID_EM6A:
            pos.x = fRand1_1() * 0.3f;
            pos.y = fRand1_1() * 0.2f + 1.5f;
            pos.z = fRand1_1() * 0.3f + 0.5f;
            pos *= pPl->m_Mtx;
            SetEffectPos(eEffDataType_0, (eEffId)12, 0, pos, 1.0f, -1);
            break;
        }
    } else {
        getHitPos(&pos);
        if (g_EmManage.m_SlotWait > 0) {
            SetEffectPos(eEffDataType_0, (eEffId)12, 0, pos, 1.0f, -1);
            if (g_HeatSys.m_HeatMode || func_0012C748(pPl)) {
                Snd.SeCall(SE_BLK_0, 289, *this, 0, 0, 0, 0);
            }
        } else if (field_0x3ac & 0x100) {
            if ((Sys.m_Flag58c[1] & 0x800) == 0 && (m_Flag2 & 0x8000) == 0) {
                if (g_EmManage.CkBigHitEffWait() == 0) {
                    SetEffectPos(eEffDataType_58, (eEffId)0x12, 0, pos, 1.0f, -1);
                }
                Snd.SeCall(SE_BLK_0, 1, *this, 0, 0, 0, 0);
            }
            SetEffectPos(eEffDataType_0, (eEffId)0x40, 0, pos, 1.0f, -1);
            Snd.SeCall(SE_BLK_0, 289, *this, 0, 0, 0, 0);
        } else if (g_HeatSys.m_HeatMode || func_0012C748(pPl)) {
            SetEffectPos(eEffDataType_0, (eEffId)0x40, 0, pos, 1.0f, -1);
            Snd.SeCall(SE_BLK_0, 289, *this, 0, 0, 0, 0);
        } else {
            switch (CoreSave.getCostumeNo()) {
            case 1:
            case 3:
            case 5:
            case 7:
                SetEffectPos(eEffDataType_0, (eEffId)0x40, 0, pos, 1.0f, -1);
                break;
            case 0:
            case 2:
            case 4:
            case 6:
            default:
                SetEffectPos(eEffDataType_58, (eEffId)0x10, 0, pos, 1.0f, -1);
                break;
            }
        }
    }
}
