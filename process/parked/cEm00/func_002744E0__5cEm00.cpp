/* 79%, 34 instructions short. His cry at a blow, by kind. The game's switch begins at the kind 0x202 (one or more kinds from there on stand at `default`),
   ours at 0x209. Equal arms of different kinds (+15 of EM0B, EM09, EM1F) are joined here and stand apart in the game. A local `no` with one call behind each inner
   switch gives 30%. Next: the first kinds from the jump table 0x447380, then the call of each arm. */
void cEm00::func_002744E0() {
    switch (field_0x564) {
    default:
        if (irand() & 1) {
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
        } else {
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 11, *this, 0, 0, 0, 0);
        }
        break;
    case OBJ_ID_EM0B:
        switch (irand() & 3) {
        default:
        case 0:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
            break;
        case 1:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 11, *this, 0, 0, 0, 0);
            break;
        case 2:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 14, *this, 0, 0, 0, 0);
            break;
        case 3:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 15, *this, 0, 0, 0, 0);
            break;
        }
        break;
    case OBJ_ID_EM09:
        if (field_0x3ac & SEQ_BLOW2) {
            switch (irand() & 1) {
            default:
            case 0:
                Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
                break;
            case 1:
                Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 15, *this, 0, 0, 0, 0);
                break;
            }
        } else if (irand() & 1) {
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 15, *this, 0, 0, 0, 0);
        } else {
            switch (irand() & 1) {
            default:
            case 0:
                Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 11, *this, 0, 0, 0, 0);
                break;
            case 1:
                Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 14, *this, 0, 0, 0, 0);
                break;
            }
        }
        break;
    case OBJ_ID_EM1F:
        switch (irand() % 6) {
        default:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
            break;
        case 1:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 11, *this, 0, 0, 0, 0);
            break;
        case 2:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 14, *this, 0, 0, 0, 0);
            break;
        case 3:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 15, *this, 0, 0, 0, 0);
            break;
        case 5:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 17, *this, 0, 0, 0, 0);
            break;
        case 4:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 16, *this, 0, 0, 0, 0);
            break;
        }
        break;
    case OBJ_ID_EM13:
    case OBJ_ID_EM17:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM52:
    case OBJ_ID_EM60:
        switch (irand() % 5) {
        default:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
            break;
        case 1:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 11, *this, 0, 0, 0, 0);
            break;
        case 2:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 14, *this, 0, 0, 0, 0);
            break;
        case 3:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 15, *this, 0, 0, 0, 0);
            break;
        }
        break;
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
        switch (irand() % 5) {
        default:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
            break;
        case 1:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 11, *this, 0, 0, 0, 0);
            break;
        case 2:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 14, *this, 0, 0, 0, 0);
            break;
        case 3:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 15, *this, 0, 0, 0, 0);
            break;
        case 5:
            Snd.SeCall(SE_BLK_EM, 26, *this, 0, 0, 0, 0);
            break;
        }
        break;
    case OBJ_ID_EM64:
        if (irand() & 1) {
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
        } else {
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 11, *this, 0, 0, 0, 0);
        }
        break;
    case OBJ_ID_EM65:
        switch (irand() & 3) {
        default:
        case 0:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
            break;
        case 1:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 11, *this, 0, 0, 0, 0);
            break;
        case 2:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 14, *this, 0, 0, 0, 0);
            break;
        case 3:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 15, *this, 0, 0, 0, 0);
            break;
        }
        break;
    case OBJ_ID_EM6A:
        switch (irand() % 3) {
        default:
        case 0:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
            break;
        case 1:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 11, *this, 0, 0, 0, 0);
            break;
        case 2:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 14, *this, 0, 0, 0, 0);
            break;
        }
        break;
    case OBJ_ID_EM70:
        switch (irand() % 3) {
        default:
        case 0:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
            break;
        case 1:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 11, *this, 0, 0, 0, 0);
            break;
        case 2:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 14, *this, 0, 0, 0, 0);
            break;
        }
        break;
    case OBJ_ID_EM71:
        switch (irand() % 3) {
        default:
        case 0:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
            break;
        case 1:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 11, *this, 0, 0, 0, 0);
            break;
        case 2:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 14, *this, 0, 0, 0, 0);
            break;
        }
        break;
    case OBJ_ID_EM72:
        switch (irand() % 3) {
        default:
        case 0:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
            break;
        case 1:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 11, *this, 0, 0, 0, 0);
            break;
        case 2:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 14, *this, 0, 0, 0, 0);
            break;
        }
        break;
    case OBJ_ID_EM73:
        switch (irand() % 3) {
        default:
        case 0:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
            break;
        case 1:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 11, *this, 0, 0, 0, 0);
            break;
        case 2:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 14, *this, 0, 0, 0, 0);
            break;
        }
        break;
    case OBJ_ID_EM74:
        switch (irand() & 1) {
        default:
        case 0:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 10, *this, 0, 0, 0, 0);
            break;
        case 1:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 11, *this, 0, 0, 0, 0);
            break;
        }
        break;
    case OBJ_ID_EM56:
    case OBJ_ID_EM7E:
        if (field_0x3ac & SEQ_BLOW2) {
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 11, *this, 0, 0, 0, 0);
            return;
        }
        switch (irand() % 5) {
        default:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 11, *this, 0, 0, 0, 0);
            return;
        case 1:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 14, *this, 0, 0, 0, 0);
            return;
        case 2:
            Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this) + 15, *this, 0, 0, 0, 0);
            return;
        case 4:
            Snd.SeCall(SE_BLK_EM, (GetSeqSEBase(this) + 17), *this, 0, 0, 0, 0);
            break;
        }
        break;
    }
}
