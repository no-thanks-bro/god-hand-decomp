#include <new>
#include "cSescr.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cEm00.h"
#include "cGameObj.h"
#include "cObjBase.h"
#include "cOmWeapon.h"
#include "cPlBase.h"
#include "cSe.h"
#include "cSnd.h"
#include "pl00.h"
#include "rnd.h"
#include "seqData.h"
#include "setScrollFlagScrollLayer.h"
#include "string.h"
#include "Sys.h"

/* The sounds of steps by the ground. GUESS: the names */
enum {
    FLOOR_SE_NONE,
    FLOOR_SE_WOOD,
    FLOOR_SE_IRON,
    FLOOR_SE_STONE,
    FLOOR_SE_CARPET
};

/* GUESS: the names of these two */
inline int getObjId(const cObj *obj) { return obj->m_Id; }

inline int getFloorSeType(cObjBase *obj) {
    int type = FLOOR_SE_NONE;
    if (obj->m_FloorAttr == AK_HIT_INFO::MATERIAL_WOOD) {
        type = FLOOR_SE_WOOD;
    }
    if (obj->m_FloorAttr == AK_HIT_INFO::MATERIAL_IRON) {
        type = FLOOR_SE_IRON;
    }
    if (obj->m_FloorAttr == AK_HIT_INFO::MATERIAL_STONE_TILE) {
        type = FLOOR_SE_STONE;
    }
    if (obj->m_FloorAttr == AK_HIT_INFO::MATERIAL_CARPET) {
        type = FLOOR_SE_CARPET;
    }
    return type;
}

SEQ_SPD_DATA Motion_seq_readSpdData(void *pData, u8 version) {
    SEQ_SPD_DATA data;
    memset(&data, 0, sizeof(data));
    if (version == 1) {
        memcpy(&data, pData, sizeof(data));
    }
    return data;
}

SEQ_SE_DATA Motion_seq_readSeData(void *pData, u8 version) {
    SEQ_SE_DATA data;
    memset(&data, 0, sizeof(data));
    if (version == 1) {
        memcpy(&data, pData, sizeof(data));
    }
    return data;
}

SEQ_FLAG_DATA Motion_seq_readFlagData(void *pData, u8 version) {
    SEQ_FLAG_DATA data;
    memset(&data, 0, sizeof(data));
    if (version == 1) {
        memcpy(&data, pData, sizeof(data));
    }
    return data;
}

SEQ_EFFECT Motion_seq_readEffectData(void *pData, u8 version) {
    SEQ_EFFECT data;
    memset(&data, 0, sizeof(data));
    if (version == 1) {
        memcpy(&data, pData, sizeof(data));
    }
    return data;
}

int isSeqData(SEQ_DATA_HEADER_1 *seq) {
    if (!seq) {
        return 0;
    }
    return (seq->m_Magic[0] | seq->m_Magic[1] << 8 | seq->m_Magic[2] << 16 | seq->m_Magic[3] << 24) == SEQ_MAGIC;
}

/* starts what belongs to the frame of the motion that the object has reached */
void Motion_seq_ctr(cObjBase *obj, SEQ_DATA_HEADER_1 *seq) {
    f32 speed = Sys.m_SpeedRate;
    if (Sys.m_FrameRate == 1) {
        speed *= 0.5f;
    }
    if (!seq) {
        return;
    }
    if (!(obj->m_MotionMode & cObjBase::MOTION_NO_SEQ_SPEED)) {
        SEQ_SPD_DATA *pSpd = (SEQ_SPD_DATA *)((u8 *)seq + seq->m_SpdOfs);
        if (obj->m_pSeqSpd != (void *)pSpd) {
            for (u32 i = 0; i < 8; i++) {
                obj->m_SeqEffState[i] = 0;
            }
        } else {
            obj->m_pSeqSpd = (SEQ_DATA_HEADER_1 *)pSpd;
        }
        u32 num = seq->m_SpdNum;
        if (num) {
            obj->m_SeqSpeed = 1.0f;
            for (; num; num--, pSpd++) {
                SEQ_SPD_DATA data;
                data = Motion_seq_readSpdData(pSpd, seq->m_SpdVersion);
                if (data.m_Start <= obj->m_MotionFrame && obj->m_MotionFrame < data.m_End) {
                    obj->m_SeqSpeed = data.m_Speed;
                }
            }
        }
    }
    SEQ_SE_DATA *pSe = (SEQ_SE_DATA *)((u8 *)seq + seq->m_SeOfs);
    u32 seNum = seq->m_SeNum;
    if (seNum) {
        obj->m_SeqSeBlk = 0;
        obj->m_SeqSeNo = 0;
        obj->m_SeqSeRandNum = 0;
        for (; seNum; pSe++, seNum--) {
            SEQ_SE_DATA data;
            data = Motion_seq_readSeData(pSe, seq->m_SeVersion);
            if (data.m_Frame <= obj->m_MotionFrame && obj->m_MotionFrame < data.m_Frame + obj->m_MotionStep * obj->m_SeqSpeedOld * speed && obj->m_SeqFrame != obj->m_MotionFrame) {
                obj->m_SeqSeNo = data.m_No;
                obj->m_SeqSeBlk = data.m_Blk;
                obj->m_SeqSeRandNum = data.m_RandNum;
                u16 no = obj->m_SeqSeNo + ((obj->m_SeqSeBlk & 0x30) << 4);
                u8 blk = obj->m_SeqSeBlk;
                if (obj->m_Id == OBJ_ID_PL00) {
                    int costume;
                    switch (no) {
                    default:
                        break;
                    case 0x1E:
                    case 0x46:
                        switch (getFloorSeType(obj)) {
                        case FLOOR_SE_NONE:
                            break;
                        case FLOOR_SE_WOOD:
                            no = 0x48;
                            break;
                        case FLOOR_SE_IRON:
                            no = 0x55;
                            break;
                        case FLOOR_SE_STONE:
                            no = 0x52;
                            break;
                        case FLOOR_SE_CARPET:
                            no = 0x4C;
                            break;
                        }
                        costume = CoreSave.getCostumeNo();
                        if (costume < 6) {
                            if (costume >= 4) {
                                no = 0x109;
                            }
                        }
                        break;
                    case 0x4A:
                        switch (getFloorSeType(obj)) {
                        case FLOOR_SE_NONE:
                            break;
                        case FLOOR_SE_WOOD:
                            no = 0x4B;
                            break;
                        case FLOOR_SE_IRON:
                            no = 0x57;
                            break;
                        case FLOOR_SE_STONE:
                            no = 0x54;
                            break;
                        case FLOOR_SE_CARPET:
                            no = 0x4E;
                            break;
                        }
                        costume = CoreSave.getCostumeNo();
                        if (costume < 6) {
                            if (costume >= 4) {
                                no = 0x10B;
                            }
                        }
                        break;
                    case 0x113:
                    case 0x114:
                        if (strcmp("pl00", obj->m_pClassName) == 0) {
                            cOmWeapon *pWeapon = ((pl00 *)obj)->m_pWeapon;
                            if (pWeapon) {
                                switch (pWeapon->m_Id) {
                                case OBJ_ID_OM61:
                                case OBJ_ID_OM63:
                                case OBJ_ID_OM64:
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
                                case OBJ_ID_OM71:
                                case OBJ_ID_OM72:
                                case OBJ_ID_OM73:
                                case OBJ_ID_OM74:
                                case OBJ_ID_OM7A:
                                case OBJ_ID_OM7B:
                                case OBJ_ID_OM7C:
                                case OBJ_ID_OM7D:
                                case OBJ_ID_OM7E:
                                case OBJ_ID_OM7F:
                                default:
                                    no = 0x113;
                                    break;
                                case OBJ_ID_OM80:
                                    no = 0x17;
                                    break;
                                case OBJ_ID_OM62:
                                case OBJ_ID_OM79:
                                    no = 0x114;
                                    break;
                                case OBJ_ID_OMB7:
                                    blk = SE_BLK_ROOM;
                                    no = 0x23;
                                    break;
                                case OBJ_ID_OMAF:
                                    blk = SE_BLK_ROOM;
                                    no = 0xD5;
                                    break;
                                case OBJ_ID_OM75:
                                case OBJ_ID_OM77:
                                case OBJ_ID_OM78:
                                    no = 0x145;
                                    break;
                                }
                            }
                        }
                        break;
                    }
                }
                if (isIdInRange(obj->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
                    switch (no) {
                    case 0xAA:
                        switch (getFloorSeType(obj)) {
                        case FLOOR_SE_NONE:
                            break;
                        case FLOOR_SE_WOOD:
                            no = 0xAC;
                            break;
                        case FLOOR_SE_IRON:
                            no = 0xB9;
                            break;
                        case FLOOR_SE_STONE:
                            no = 0xB6;
                            break;
                        case FLOOR_SE_CARPET:
                            no = 0xB0;
                            break;
                        }
                        switch (((cGameObj *)obj)->m_EmKind) {
                        case OBJ_ID_EM0A:
                        case OBJ_ID_EM0B:
                        case OBJ_ID_EM0C:
                        case OBJ_ID_EM0D:
                        case OBJ_ID_EM0E:
                        case OBJ_ID_EM18:
                        case OBJ_ID_EM20:
                        case OBJ_ID_EM21:
                        case OBJ_ID_EM22:
                        case OBJ_ID_EM23:
                        case OBJ_ID_EM3B:
                        case OBJ_ID_EM45:
                        case OBJ_ID_EM46:
                        case OBJ_ID_EM47:
                        case OBJ_ID_EM50:
                        case OBJ_ID_EM51:
                        case OBJ_ID_EM60:
                        case OBJ_ID_EM64:
                        case OBJ_ID_EM65:
                        case OBJ_ID_EM75:
                        case OBJ_ID_EM76:
                        case OBJ_ID_EM78:
                        case OBJ_ID_EM79:
                            blk = SE_BLK_EM;
                            no = obj->m_SeqSeBase + 17;
                            break;
                        }
                        break;
                    case 0xAE:
                        switch (getFloorSeType(obj)) {
                        case FLOOR_SE_NONE:
                            break;
                        case FLOOR_SE_WOOD:
                            no = 0xAF;
                            break;
                        case FLOOR_SE_IRON:
                            no = 0xBB;
                            break;
                        case FLOOR_SE_STONE:
                            no = 0xB8;
                            break;
                        case FLOOR_SE_CARPET:
                            no = 0xB2;
                            break;
                        }
                        switch (((cGameObj *)obj)->m_EmKind) {
                        case OBJ_ID_EM0A:
                        case OBJ_ID_EM0B:
                        case OBJ_ID_EM0C:
                        case OBJ_ID_EM0D:
                        case OBJ_ID_EM0E:
                        case OBJ_ID_EM18:
                        case OBJ_ID_EM20:
                        case OBJ_ID_EM21:
                        case OBJ_ID_EM22:
                        case OBJ_ID_EM23:
                        case OBJ_ID_EM3B:
                        case OBJ_ID_EM45:
                        case OBJ_ID_EM46:
                        case OBJ_ID_EM47:
                        case OBJ_ID_EM50:
                        case OBJ_ID_EM51:
                        case OBJ_ID_EM60:
                        case OBJ_ID_EM64:
                        case OBJ_ID_EM65:
                        case OBJ_ID_EM75:
                        case OBJ_ID_EM76:
                        case OBJ_ID_EM78:
                        case OBJ_ID_EM79:
                            blk = SE_BLK_EM;
                            no = obj->m_SeqSeBase + 17;
                            break;
                        }
                        break;
                    case 0x113:
                    case 0x114:
                        if (strcmp("cEm00", obj->m_pClassName) == 0) {
                            cOmWeapon *pWeapon = ((cEm00 *)obj)->m_pHandWeapon;
                            if (pWeapon) {
                                switch (pWeapon->m_Id) {
                                case OBJ_ID_OM61:
                                case OBJ_ID_OM63:
                                case OBJ_ID_OM64:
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
                                case OBJ_ID_OM71:
                                case OBJ_ID_OM72:
                                case OBJ_ID_OM73:
                                case OBJ_ID_OM74:
                                case OBJ_ID_OM75:
                                case OBJ_ID_OM77:
                                case OBJ_ID_OM78:
                                case OBJ_ID_OM7A:
                                case OBJ_ID_OM7B:
                                case OBJ_ID_OM7C:
                                case OBJ_ID_OM7D:
                                case OBJ_ID_OM7E:
                                case OBJ_ID_OM7F:
                                default:
                                    no = 0x113;
                                    break;
                                case OBJ_ID_OM80:
                                    no = 0x83;
                                    break;
                                case OBJ_ID_OM62:
                                case OBJ_ID_OM79:
                                    no = 0x114;
                                    break;
                                case OBJ_ID_OMB7:
                                    blk = SE_BLK_ROOM;
                                    no = 0x23;
                                    break;
                                }
                            }
                        }
                        break;
                    case 0x111:
                    case 0x112:
                    case 0x11D:
                        if (strcmp("cEm00", obj->m_pClassName) == 0) {
                            cOmWeapon *pWeapon = ((cEm00 *)obj)->m_pHandWeapon;
                            if (pWeapon) {
                                switch (pWeapon->m_Id) {
                                case OBJ_ID_OM61:
                                case OBJ_ID_OM64:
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
                                case OBJ_ID_OM71:
                                case OBJ_ID_OM72:
                                case OBJ_ID_OM73:
                                case OBJ_ID_OM74:
                                case OBJ_ID_OM75:
                                case OBJ_ID_OM77:
                                case OBJ_ID_OM78:
                                case OBJ_ID_OM79:
                                case OBJ_ID_OM7A:
                                case OBJ_ID_OM7B:
                                case OBJ_ID_OM7C:
                                case OBJ_ID_OM7D:
                                case OBJ_ID_OM7E:
                                case OBJ_ID_OM7F:
                                default:
                                    no = 0x111;
                                    break;
                                case OBJ_ID_OM62:
                                    no = 0x112;
                                    break;
                                case OBJ_ID_OM63:
                                case OBJ_ID_OMB7:
                                    no = 0x11D;
                                    break;
                                case OBJ_ID_OM80:
                                    no = 0xEA;
                                    break;
                                }
                            }
                        }
                        break;
                    }
                }
                if (!(data.m_Flag & SEQ_SE_DATA::FLAG_4) || obj->m_MotionEndCnt == 0) {
                    cParts *pParts = 0;
                    if (getObjId(obj) >= OBJ_ID_EM && getObjId(obj) < OBJ_ID_OM) {
                        if (((cGameObj *)obj)->m_EmKind == OBJ_ID_EM6A) {
                            cParts *p = obj->getParts(cEm00::PARTS_EM6A_HEAD);
                            pParts = p;
                        }
                        if (blk == SE_BLK_CORE || blk == SE_BLK_ROOM) {
                            Snd.SeCall((eSeBlk)blk, no, *obj, 0, pParts, 0, 0);
                        } else {
                            int emBlk = Snd.EmSeCheck((eObjId)((cGameObj *)obj)->m_EmKind);
                            if (emBlk != -1) {
                                Snd.SeCall((eSeBlk)emBlk, no, *obj, 0, pParts, 0, 0);
                            }
                        }
                    } else {
                        switch (getObjId(obj)) {
                        case OBJ_ID_OM59: {
                            cParts *p = obj->getParts(5);
                            pParts = p;
                            break;
                        }
                        case OBJ_ID_OM50: {
                            cParts *p = obj->getParts(1);
                            pParts = p;
                            break;
                        }
                        }
                        if (obj->m_SeqSeRandNum) {
                            Snd.SeCall((eSeBlk)blk, no + (int)Rnd() % obj->m_SeqSeRandNum, *obj, 0, pParts, 0, 0);
                        } else {
                            Snd.SeCall((eSeBlk)blk, no, *obj, 0, pParts, 0, 0);
                        }
                    }
                }
            }
        }
    }
    SEQ_FLAG_DATA *pFlag = (SEQ_FLAG_DATA *)((u8 *)seq + seq->m_FlagOfs);
    obj->m_SeqFlag = 0;
    for (u32 flagNum = seq->m_FlagNum; flagNum; flagNum--, pFlag++) {
        SEQ_FLAG_DATA data;
        data = Motion_seq_readFlagData(pFlag, seq->m_FlagVersion);
        f32 start = data.m_Start;
        f32 end = data.m_End;
        if ((start <= obj->m_MotionFrame && obj->m_MotionFrame <= end) ||
            (obj->m_MotionFrame <= end && end + obj->m_MotionStep * obj->m_SeqSpeedOld * speed < obj->m_MotionFrame) ||
            (start <= obj->m_MotionFrame && obj->m_MotionFrame < start + obj->m_MotionStep * obj->m_SeqSpeedOld * speed)) {
            obj->m_SeqFlag |= data.m_Flag;
        }
    }
    u32 effNum = 0;
    if (!(obj->m_SeqStop & cObjBase::SEQ_STOP_EFFECT)) {
        SEQ_EFFECT *pEffect = (SEQ_EFFECT *)((u8 *)seq + seq->m_EffectOfs);
        u32 num = seq->m_EffectNum;
        for (; num; num--, pEffect++) {
            SEQ_EFFECT data;
            data = Motion_seq_readEffectData(pEffect, seq->m_EffectVersion);
            if (data.m_Frame <= obj->m_MotionFrame && obj->m_MotionFrame < data.m_Frame + obj->m_MotionStep * obj->m_SeqSpeedOld * speed) {
                if (effNum < 8 && !(obj->m_SeqEffState[effNum] & 0x80)) {
                    obj->m_SeqEff[effNum].m_No = data.m_No;
                    obj->m_SeqEff[effNum].m_Id = data.m_Id;
                    obj->m_SeqEff[effNum].m_PartsNo = data.m_PartsNo;
                    obj->m_SeqEff[effNum].m_DataType = data.m_DataType;
                    obj->m_SeqEff[effNum].m_Flag = data.m_Flag;
                    obj->m_SeqEffState[effNum] |= 0x80;
                    effNum++;
                }
            }
        }
        obj->m_SeqEffNum = effNum;
    }
    obj->m_SeqFrame = obj->m_MotionFrame;
    obj->m_SeqSpeedOld = obj->m_SeqSpeed;
}

void cSescr::Move() {
    if (!(m_Flag & FLAG_ON) || Snd.IsSescrStop() == 1) {
        if (m_SeId != 0) {
            m_State = STATE_END;
            if (m_Param.m_IsNoSound == 0) {
                Snd.SeFadeOut((eSndId)m_SeId, 10);
            }
            m_SeId = 0;
        }
    } else if (m_IsPause == 0) {
        moveSound();
    }
}

void cSescr::moveSound() {
    SESCR_PARAM *pParam = &m_Param;
    cVec pos;
    At_ck(Getplayer()->m_pPos, 1.5f, &pos);
    switch (m_State) {
    case STATE_WAIT:
        if (m_Flag & FLAG_NEAR) {
            m_State = STATE_START;
        }
        break;
    case STATE_START:
        if (pParam->m_IsNoSound == 0) {
            m_SeId = Snd.SeCall((eSeBlk)pParam->m_Blk, pParam->m_No, (f32 *)(pParam + 1), 0x20000, 0);
            if (m_SeId == 0) {
                m_Flag = 0;
                break;
            }
        }
        m_State = STATE_PLAY;
        break;
    case STATE_PLAY:
        if (!(m_Flag & FLAG_NEAR)) {
            m_State = STATE_STOP;
            break;
        }
        if (pParam->m_IsNoSound == 0) {
            cSe *pSe = Snd.SearchSe((eSndId)m_SeId);
            if (pSe == 0) {
                m_State = STATE_END;
                break;
            }
            pSe->setPos(pos);
            pSe->setDist(m_Dist);
        }
        break;
    case STATE_STOP:
        if (pParam->m_IsNoSound == 0) {
            Snd.SeFadeOut((eSndId)m_SeId, 30);
        }
        m_State = STATE_END;
        /* fall through */
    case STATE_END:
        m_SeId = 0;
        m_State = STATE_WAIT;
        break;
    }
}

int cSescr::At_ck(cVec *pPos, f32 radius, cVec *pHit) {
    int isHit = 0;
    SESCR_PARAM *pParam = &m_Param;
    cVec *pPoint = (cVec *)(this + 1);
    f32 dist;
    switch (m_Shape) {
    case SHAPE_CYLINDER:
        isHit = hitCkCylinder(&pPoint[0], &pPoint[1], pPos, pParam->m_Radius, radius, &dist, pHit);
        break;
    case SHAPE_BOX:
        isHit = hitCkBox(&pPoint[0], &pPoint[1], pPos, pParam->m_Radius, pParam->m_Height, radius, &dist, pHit);
        break;
    case SHAPE_SPHERE:
        isHit = hitCkSphere(pPoint, pPos, pParam->m_Radius, radius, &dist, pHit);
        break;
    case SHAPE_CYLINDER_Y:
        isHit = hitCkCylinderY(pPoint, pPos, pParam->m_Radius, pParam->m_Height, radius, &dist, pHit);
        break;
    }
    m_Dist = (int)dist;
    m_Flag &= ~FLAG_NEAR;
    if (isHit) {
        m_Flag |= FLAG_NEAR;
    }
    return isHit;
}

