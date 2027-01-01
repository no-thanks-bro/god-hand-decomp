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
inline int getObjId(const cObj *pObj) { return pObj->m_Id; }

inline int getFloorSeType(cObjBase *pObj) {
    int type = FLOOR_SE_NONE;
    if (pObj->m_FloorAttr == AK_HIT_INFO::MATERIAL_WOOD) {
        type = FLOOR_SE_WOOD;
    }
    if (pObj->m_FloorAttr == AK_HIT_INFO::MATERIAL_IRON) {
        type = FLOOR_SE_IRON;
    }
    if (pObj->m_FloorAttr == AK_HIT_INFO::MATERIAL_STONE_TILE) {
        type = FLOOR_SE_STONE;
    }
    if (pObj->m_FloorAttr == AK_HIT_INFO::MATERIAL_CARPET) {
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

int isSeqData(SEQ_DATA_HEADER_1 *pSeq) {
    if (!pSeq) {
        return 0;
    }
    return (pSeq->m_Magic[0] | pSeq->m_Magic[1] << 8 | pSeq->m_Magic[2] << 16 | pSeq->m_Magic[3] << 24) == SEQ_MAGIC;
}

/* starts what belongs to the frame of the motion that the object has reached */
void Motion_seq_ctr(cObjBase *pObj, SEQ_DATA_HEADER_1 *pSeq) {
    f32 speed = Sys.m_SpeedRate;
    if (Sys.m_FrameRate == 1) {
        speed *= 0.5f;
    }
    if (!pSeq) {
        return;
    }
    if (!(pObj->m_MotionMode & cObjBase::MOTION_NO_SEQ_SPEED)) {
        SEQ_SPD_DATA *pSpd = (SEQ_SPD_DATA *)((u8 *)pSeq + pSeq->m_SpdOfs);
        if (pObj->m_pSeqSpd != (void *)pSpd) {
            for (u32 i = 0; i < cObjBase::SEQ_EFF_NUM; i++) {
                pObj->m_SeqEffState[i] = 0;
            }
        } else {
            pObj->m_pSeqSpd = (SEQ_DATA_HEADER_1 *)pSpd;
        }
        u32 num = pSeq->m_SpdNum;
        if (num) {
            pObj->m_SeqSpeed = 1.0f;
            for (; num; num--, pSpd++) {
                SEQ_SPD_DATA data;
                data = Motion_seq_readSpdData(pSpd, pSeq->m_SpdVersion);
                if (data.m_Start <= pObj->m_MotionFrame && pObj->m_MotionFrame < data.m_End) {
                    pObj->m_SeqSpeed = data.m_Speed;
                }
            }
        }
    }
    SEQ_SE_DATA *pSe = (SEQ_SE_DATA *)((u8 *)pSeq + pSeq->m_SeOfs);
    u32 seNum = pSeq->m_SeNum;
    if (seNum) {
        pObj->m_SeqSeBlk = 0;
        pObj->m_SeqSeNo = 0;
        pObj->m_SeqSeRandNum = 0;
        for (; seNum; pSe++, seNum--) {
            SEQ_SE_DATA data;
            data = Motion_seq_readSeData(pSe, pSeq->m_SeVersion);
            if (data.m_Frame <= pObj->m_MotionFrame && pObj->m_MotionFrame < data.m_Frame + pObj->m_MotionStep * pObj->m_SeqSpeedOld * speed && pObj->m_SeqFrame != pObj->m_MotionFrame) {
                pObj->m_SeqSeNo = data.m_No;
                pObj->m_SeqSeBlk = data.m_Blk;
                pObj->m_SeqSeRandNum = data.m_RandNum;
                u16 no = pObj->m_SeqSeNo + ((pObj->m_SeqSeBlk & 0x30) << 4);
                u8 blk = pObj->m_SeqSeBlk;
                if (pObj->m_Id == OBJ_ID_PL00) {
                    int costume;
                    switch (no) {
                    default:
                        break;
                    case 0x1E:
                    case 0x46:
                        switch (getFloorSeType(pObj)) {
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
                        if (costume < COSTUME_CARNIVAL) {
                            if (costume >= COSTUME_KARATE) {
                                no = 0x109;
                            }
                        }
                        break;
                    case 0x4A:
                        switch (getFloorSeType(pObj)) {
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
                        if (costume < COSTUME_CARNIVAL) {
                            if (costume >= COSTUME_KARATE) {
                                no = 0x10B;
                            }
                        }
                        break;
                    case 0x113:
                    case 0x114:
                        if (strcmp("pl00", pObj->m_pClassName) == 0) {
                            cOmWeapon *pWeapon = ((pl00 *)pObj)->m_pWeapon;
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
                if (isIdInRange(pObj->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
                    switch (no) {
                    case 0xAA:
                        switch (getFloorSeType(pObj)) {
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
                        switch (((cGameObj *)pObj)->m_EmKind) {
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
                            no = pObj->m_SeqSeBase + 17;
                            break;
                        }
                        break;
                    case 0xAE:
                        switch (getFloorSeType(pObj)) {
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
                        switch (((cGameObj *)pObj)->m_EmKind) {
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
                            no = pObj->m_SeqSeBase + 17;
                            break;
                        }
                        break;
                    case 0x113:
                    case 0x114:
                        if (strcmp("cEm00", pObj->m_pClassName) == 0) {
                            cOmWeapon *pWeapon = ((cEm00 *)pObj)->m_pHandWeapon;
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
                        if (strcmp("cEm00", pObj->m_pClassName) == 0) {
                            cOmWeapon *pWeapon = ((cEm00 *)pObj)->m_pHandWeapon;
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
                if (!(data.m_Flag & SEQ_SE_DATA::FLAG_4) || pObj->m_MotionEndCnt == 0) {
                    cParts *pParts = 0;
                    if (getObjId(pObj) >= OBJ_ID_EM && getObjId(pObj) < OBJ_ID_OM) {
                        if (((cGameObj *)pObj)->m_EmKind == OBJ_ID_EM6A) {
                            cParts *p = pObj->getParts(cEm00::PARTS_EM6A_HEAD);
                            pParts = p;
                        }
                        if (blk == SE_BLK_CORE || blk == SE_BLK_ROOM) {
                            Snd.SeCall((eSeBlk)blk, no, *pObj, 0, pParts, 0, 0);
                        } else {
                            int emBlk = Snd.EmSeCheck((eObjId)((cGameObj *)pObj)->m_EmKind);
                            if (emBlk != -1) {
                                Snd.SeCall((eSeBlk)emBlk, no, *pObj, 0, pParts, 0, 0);
                            }
                        }
                    } else {
                        switch (getObjId(pObj)) {
                        case OBJ_ID_OM59: {
                            cParts *p = pObj->getParts(5);
                            pParts = p;
                            break;
                        }
                        case OBJ_ID_OM50: {
                            cParts *p = pObj->getParts(1);
                            pParts = p;
                            break;
                        }
                        }
                        if (pObj->m_SeqSeRandNum) {
                            Snd.SeCall((eSeBlk)blk, no + (int)Rnd() % pObj->m_SeqSeRandNum, *pObj, 0, pParts, 0, 0);
                        } else {
                            Snd.SeCall((eSeBlk)blk, no, *pObj, 0, pParts, 0, 0);
                        }
                    }
                }
            }
        }
    }
    SEQ_FLAG_DATA *pFlag = (SEQ_FLAG_DATA *)((u8 *)pSeq + pSeq->m_FlagOfs);
    pObj->m_SeqFlag = 0;
    for (u32 flagNum = pSeq->m_FlagNum; flagNum; flagNum--, pFlag++) {
        SEQ_FLAG_DATA data;
        data = Motion_seq_readFlagData(pFlag, pSeq->m_FlagVersion);
        f32 start = data.m_Start;
        f32 end = data.m_End;
        if ((start <= pObj->m_MotionFrame && pObj->m_MotionFrame <= end) ||
            (pObj->m_MotionFrame <= end && end + pObj->m_MotionStep * pObj->m_SeqSpeedOld * speed < pObj->m_MotionFrame) ||
            (start <= pObj->m_MotionFrame && pObj->m_MotionFrame < start + pObj->m_MotionStep * pObj->m_SeqSpeedOld * speed)) {
            pObj->m_SeqFlag |= data.m_Flag;
        }
    }
    u32 effNum = 0;
    if (!(pObj->m_SeqStop & cObjBase::SEQ_STOP_EFFECT)) {
        SEQ_EFFECT *pEffect = (SEQ_EFFECT *)((u8 *)pSeq + pSeq->m_EffectOfs);
        u32 num = pSeq->m_EffectNum;
        for (; num; num--, pEffect++) {
            SEQ_EFFECT data;
            data = Motion_seq_readEffectData(pEffect, pSeq->m_EffectVersion);
            if (data.m_Frame <= pObj->m_MotionFrame && pObj->m_MotionFrame < data.m_Frame + pObj->m_MotionStep * pObj->m_SeqSpeedOld * speed) {
                if (effNum < 8 && !(pObj->m_SeqEffState[effNum] & 0x80)) {
                    pObj->m_SeqEff[effNum].m_No = data.m_No;
                    pObj->m_SeqEff[effNum].m_Id = data.m_Id;
                    pObj->m_SeqEff[effNum].m_PartsNo = data.m_PartsNo;
                    pObj->m_SeqEff[effNum].m_DataType = data.m_DataType;
                    pObj->m_SeqEff[effNum].m_Flag = data.m_Flag;
                    pObj->m_SeqEffState[effNum] |= 0x80;
                    effNum++;
                }
            }
        }
        pObj->m_SeqEffNum = effNum;
    }
    pObj->m_SeqFrame = pObj->m_MotionFrame;
    pObj->m_SeqSpeedOld = pObj->m_SeqSpeed;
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

