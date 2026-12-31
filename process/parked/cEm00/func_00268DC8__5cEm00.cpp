/* 98.6%, 829 of 830 instructions. Draws the meshes of the hands: which one of four the motion marks (field_0x3ac), and what lies in them.
   Left: in the right hand the 1 of getting no is in $a2 and movz stands in both arms of field_0x17c3; here it is $a3 and one shared movz.
   The left hand has exactly the form that ours gives. Excluded: 6 forms of the first step of no, no set in front of the if, the result of isRightHandFree() used as no,
   permute.py (6 minutes), 48 more (`no = 1` first, `? :`, else arms, inline marks, per arm). In the game the 1 dies at `no = 1` of the right hand (its register holds the mask 0x8080 behind it). Next: isRightHandFree() with another form of its three tests; name: dispHands. 
   Also excluded: 60 forms (one variable for no or one per hand, the arms turned round, no as `!= 0`, five forms of isRightHandFree).
   Read from the dumps: in the game the copy no = 1 stands in front of the mask 0x8080 as an instruction of its own and movz then takes no itself (`no = 1; if (!bit) no = 0;` made late); written so, the first pass makes sltu of it.
   Also excluded: 21 forms with an inline function for the test of the bit, no = isRightHandFree() with six forms, bool or int; the three tests of a hand as one inline function (77), with no by reference (94.3), no = 1 in front of the if over field_0x17c3 (98.2). */
inline int isRightHandFree(cEm00 *p) {
    int isDisp = isFlagClear(p->m_Flag2, 0x80);
    if (p->m_Flag2 & 0x100) {
        isDisp = 0;
    }
    if (p->m_Flag2 & 0x10000) {
        isDisp = 0;
    }
    if (!isDisp) {
        return 0;
    }
    return 1;
}
inline int isLeftHandFree(cEm00 *p) {
    if (p->m_Flag2 & 0x200) {
        return 0;
    }
    return 1;
}
void cEm00::func_00268DC8() {
    tagEFF_PARAM param;
    MESH *pMesh;
    u32 no;

    param.field_0x40 = m_Scale.y;
    switch (field_0x564) {
    case OBJ_ID_EM0B:
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
        return;
    }
    switch (field_0x564) {
    case OBJ_ID_EM56:
        if (m_Flag2 & 0x4400000) {
            m_TransFlag |= 0x10000000;
            setTextureExchange((u32 *)m_TexFile, (void *)(m_pData[33] + (u32)m_pData), 0);
            if (!(m_Flag2 & 0x800000)) {
                m_Flag2 |= 0x800000;
                SetEffect((eEffDataType)0xAE, eEffId_1, this, &param, 1, (cObj *)-1);
            }
        } else {
            m_TransFlag &= ~0x10000000;
            if (m_Flag2 & 0x800000) {
                m_Flag2 &= ~0x800000;
                KillEffect(this, 1, (eEspEraseMode)2);
            }
        }
        break;
    case OBJ_ID_EM7E:
        if (m_Flag2 & 0x4400000) {
            m_TransFlag |= 0x10000000;
            setTextureExchange((u32 *)m_TexFile, (void *)(m_pData[36] + (u32)m_pData), 0);
            if (!(m_Flag2 & 0x800000)) {
                m_Flag2 |= 0x800000;
                SetEffect((eEffDataType)0, (eEffId)0x72, this, &param, 1, (cObj *)-1);
            }
        } else {
            m_TransFlag &= ~0x10000000;
            if (m_Flag2 & 0x800000) {
                m_Flag2 &= ~0x800000;
                KillEffect(this, 1, (eEspEraseMode)2);
            }
        }
        break;
    }
    if (field_0x1774[0]) {
        field_0x1774[0]->m_Flag |= 1;
    }
    if (field_0x1774[1]) {
        field_0x1774[1]->m_Flag |= 1;
    }
    if (field_0x1774[2]) {
        field_0x1774[2]->m_Flag |= 1;
    }
    if (field_0x1780[0]) {
        field_0x1780[0]->m_Flag |= 1;
    }
    if (field_0x1780[1]) {
        field_0x1780[1]->m_Flag |= 1;
    }
    if (field_0x1780[2]) {
        field_0x1780[2]->m_Flag |= 1;
    }
    switch (field_0x564) {
    case OBJ_ID_EM76:
        pMesh = getMeshPtr("magic-h");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
    case OBJ_ID_EM75:
        pMesh = getMeshPtr("misso_h");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("misso_1");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("misso_2");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("misso_3");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("misso_4");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("dolil1");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("dolil2");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("Z_te_DR");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("A_te_DR");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("Z_te_DL");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("A_te_DL");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        if (m_Flag2 & 0x200) {
            pMesh = getMeshPtr("magic-h");
            if (pMesh) {
                pMesh->m_Flag &= ~1;
            }
            pMesh = getMeshPtr("Z_te_DR");
            if (pMesh) {
                pMesh->m_Flag &= ~1;
            }
            pMesh = getMeshPtr("A_te_DR");
            if (pMesh) {
                pMesh->m_Flag &= ~1;
            }
        }
        if (m_Flag2 & 0x80) {
            pMesh = getMeshPtr("dolil1");
            if (pMesh) {
                pMesh->m_Flag &= ~1;
            }
            pMesh = getMeshPtr("dolil2");
            if (pMesh) {
                pMesh->m_Flag &= ~1;
            }
            pMesh = getMeshPtr("Z_te_DL");
            if (pMesh) {
                pMesh->m_Flag &= ~1;
            }
            pMesh = getMeshPtr("A_te_DL");
            if (pMesh) {
                pMesh->m_Flag &= ~1;
            }
        } else if (m_Flag2 & 0x100) {
            pMesh = getMeshPtr("misso_h");
            if (pMesh) {
                pMesh->m_Flag &= ~1;
            }
            if (field_0x1869 > 0) {
                pMesh = getMeshPtr("misso_1");
                if (pMesh) {
                    pMesh->m_Flag &= ~1;
                }
            }
            if (field_0x1869 > 1) {
                pMesh = getMeshPtr("misso_2");
                if (pMesh) {
                    pMesh->m_Flag &= ~1;
                }
            }
            if (field_0x1869 > 2) {
                pMesh = getMeshPtr("misso_3");
                if (pMesh) {
                    pMesh->m_Flag &= ~1;
                }
            }
            if (field_0x1869 > 3) {
                pMesh = getMeshPtr("misso_4");
                if (pMesh) {
                    pMesh->m_Flag &= ~1;
                }
            }
            pMesh = getMeshPtr("Z_te_DL");
            if (pMesh) {
                pMesh->m_Flag &= ~1;
            }
            pMesh = getMeshPtr("A_te_DL");
            if (pMesh) {
                pMesh->m_Flag &= ~1;
            }
        } else {
            if (!(m_Flag2 & 0x10000)) {
                pMesh = getMeshPtr("Z_te_DR");
                if (pMesh) {
                    pMesh->m_Flag &= ~1;
                }
                pMesh = getMeshPtr("A_te_DR");
                if (pMesh) {
                    pMesh->m_Flag &= ~1;
                }
            }
            pMesh = getMeshPtr("Z_te_DL");
            if (pMesh) {
                pMesh->m_Flag &= ~1;
            }
            pMesh = getMeshPtr("A_te_DL");
            if (pMesh) {
                pMesh->m_Flag &= ~1;
            }
        }
        break;
    case OBJ_ID_EM23:
        pMesh = getMeshPtr("RH_00_1");
        if (pMesh) {
            pMesh->m_Flag &= ~1;
        }
        pMesh = getMeshPtr("RH_01_1");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("RH_00_2");
        if (pMesh) {
            pMesh->m_Flag &= ~1;
        }
        pMesh = getMeshPtr("RH_01_2");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("LH_00_1");
        if (pMesh) {
            pMesh->m_Flag &= ~1;
        }
        pMesh = getMeshPtr("LH_01_1");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("LH_00_2");
        if (pMesh) {
            pMesh->m_Flag &= ~1;
        }
        pMesh = getMeshPtr("LH_01_2");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        return;
    case OBJ_ID_EM42:
    case OBJ_ID_EM43:
    case OBJ_ID_EM44:
        if (field_0x1774[1]) {
            field_0x1774[1]->m_Flag &= ~1;
        }
        if (field_0x1780[1]) {
            field_0x1780[1]->m_Flag &= ~1;
        }
        return;
    case OBJ_ID_EM52:
        pMesh = getMeshPtr("RH_00a");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("RH_01a");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("LH_00a");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("LH_01a");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        break;
    case OBJ_ID_EM56:
    case OBJ_ID_EM7E:
        pMesh = getMeshPtr("RH_03");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        pMesh = getMeshPtr("LH_03");
        if (pMesh) {
            pMesh->m_Flag |= 1;
        }
        break;
    }
    if (isRightHandFree(this)) {
        if (field_0x17c3) {
            no = 0;
            if (field_0x3ac & 0x80) {
                no = 1;
            }
            if (field_0x3ac & 0x8000) {
                no = 2;
            }
            if ((field_0x3ac & 0x80) && (field_0x3ac & 0x8000)) {
                no = 3;
            }
        } else {
            no = 0;
            if (field_0x3ac & 0x40) {
                no = 1;
            }
            if (field_0x3ac & 0x4000) {
                no = 2;
            }
            if ((field_0x3ac & 0x40) && (field_0x3ac & 0x4000)) {
                no = 3;
            }
        }
        switch (no) {
        case 0:
        default:
            pMesh = field_0x1774[0];
            break;
        case 1:
            pMesh = field_0x1774[1];
            break;
        case 2:
            pMesh = field_0x1774[2];
            break;
        case 3:
            pMesh = getMeshPtr("RH_03");
            break;
        }
        if (pMesh) {
            pMesh->m_Flag &= ~1;
        }
        if (field_0x564 == OBJ_ID_EM52) {
            switch (no) {
            case 0:
            default:
                pMesh = getMeshPtr("RH_00a");
                if (pMesh) {
                    pMesh->m_Flag &= ~1;
                }
                break;
            case 1:
                pMesh = getMeshPtr("RH_01a");
                if (pMesh) {
                    pMesh->m_Flag &= ~1;
                }
                break;
            case 2:
            case 3:
                break;
            }
        }
    }
    if (isLeftHandFree(this)) {
        if (field_0x17c3) {
            no = 0;
            if (field_0x3ac & 0x40) {
                no = 1;
            }
            if (field_0x3ac & 0x4000) {
                no = 2;
            }
            if ((field_0x3ac & 0x40) && (field_0x3ac & 0x4000)) {
                no = 3;
            }
        } else {
            no = 0;
            if (field_0x3ac & 0x80) {
                no = 1;
            }
            if (field_0x3ac & 0x8000) {
                no = 2;
            }
            if ((field_0x3ac & 0x80) && (field_0x3ac & 0x8000)) {
                no = 3;
            }
        }
        switch (no) {
        case 0:
        default:
            pMesh = field_0x1780[0];
            break;
        case 1:
            pMesh = field_0x1780[1];
            break;
        case 2:
            pMesh = field_0x1780[2];
            break;
        case 3:
            pMesh = getMeshPtr("LH_03");
            break;
        }
        if (pMesh) {
            pMesh->m_Flag &= ~1;
        }
        if (field_0x564 == OBJ_ID_EM52) {
            switch (no) {
            case 0:
            default:
                pMesh = getMeshPtr("LH_00a");
                if (pMesh) {
                    pMesh->m_Flag &= ~1;
                }
                break;
            case 1:
                pMesh = getMeshPtr("LH_01a");
                if (pMesh) {
                    pMesh->m_Flag &= ~1;
                }
                break;
            case 2:
                break;
            }
        }
    }
}

