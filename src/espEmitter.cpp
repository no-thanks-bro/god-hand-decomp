#include <new>
#include <string.h>
#include "espEmitter.h"
#include "fpu.h"
#include "moji.h"
#include "libvu0.h"
#include "rnd.h"

enum {
    EMITTER_NUM = 0x100
};

struct EMITTER_BUF {
    u8 data[0x260]; /* the largest class of an emitter has room in it */
} __attribute__((aligned(16)));

/* the memory of all emitters, and a bit for each: it is there; it is removed; it was removed one frame ago */
EMITTER_BUF g_EmitterBuf[EMITTER_NUM];
u32 g_EmitterUsed[EMITTER_NUM / 32];
u32 g_EmitterKill[EMITTER_NUM / 32];
u32 g_EmitterKillOld[EMITTER_NUM / 32];

int g_iEmitterNum = 0;

inline int getBit(int flag, int no) { return (flag >> no) & 1; }

inline espEmitter *getEmitter(int no) { return (espEmitter *)&g_EmitterBuf[no]; }

template <class T>
T *createEmitter(void *pBuf) {
    return new (pBuf) T;
}

inline espEmitter *createEmitter(void *pBuf, u8 id) {
    espEmitter *pEmitter;
    switch (id) {
    case 0:
        pEmitter = createEmitter<espEmitter>(pBuf);
        break;
    case 1:
        pEmitter = createEmitter<espEmitter01>(pBuf);
        break;
    case 2:
        pEmitter = createEmitter<espEmitter02>(pBuf);
        break;
    case 3:
        pEmitter = createEmitter<espEmitter03>(pBuf);
        break;
    default:
        pEmitter = createEmitter<espEmitter>(pBuf);
        break;
    }
    pEmitter->m_Id = id;
    return pEmitter;
}

void InitEmitterWork() {
    memset(g_EmitterBuf, 0, sizeof(g_EmitterBuf));
    memset(g_EmitterUsed, 0, sizeof(g_EmitterUsed));
    memset(g_EmitterKill, 0, sizeof(g_EmitterKill));
    memset(g_EmitterKillOld, 0, sizeof(g_EmitterKillOld));
}

espEmitter *PullEmitter(u8 id) {
    for (int i = 0; i < EMITTER_NUM; i++) {
        if (!bitCkTop(g_EmitterUsed, i)) {
            bitOnTop(g_EmitterUsed, i);
            bitOffTop(g_EmitterKill, i);
            bitOffTop(g_EmitterKillOld, i);
            memset(&g_EmitterBuf[i], 0, sizeof(EMITTER_BUF));
            espEmitter *pEmitter;
            switch (id) {
            case 0:
                pEmitter = createEmitter<espEmitter>(&g_EmitterBuf[i]);
                break;
            case 1:
                pEmitter = createEmitter<espEmitter01>(&g_EmitterBuf[i]);
                break;
            case 2:
                pEmitter = createEmitter<espEmitter02>(&g_EmitterBuf[i]);
                break;
            case 3:
                pEmitter = createEmitter<espEmitter03>(&g_EmitterBuf[i]);
                break;
            default:
                pEmitter = createEmitter<espEmitter>(&g_EmitterBuf[i]);
                break;
            }
            pEmitter->m_Id = id;
            return pEmitter;
        }
    }
    return 0;
}

void PushEmitter(espEmitter *pEmitter) {
    u32 no = ((u32)pEmitter - (u32)g_EmitterBuf) / sizeof(EMITTER_BUF);
    bitOnTop(g_EmitterKill, no);
}

void MoveEmitter() {
    int count = 0;
    bool isStop = bitCkTop(Sys.m_Flag5e4, cSys::NO5E4_EFFECT_STOP);
    for (int i = 0; i < EMITTER_NUM; i++) {
        if (bitCkTop(g_EmitterUsed, i)) {
            espEmitter *pEmitter = getEmitter(i);
            if (bitCkTop(g_EmitterKillOld, i)) {
                pEmitter->~espEmitter();
                bitOffTop(g_EmitterUsed, i);
            } else if (bitCkTop(g_EmitterKill, i)) {
                bitOnTop(g_EmitterKillOld, i);
            } else {
                if (!pEmitter->checkFlag(espEmitter::FLAG_END)) {
                    if (pEmitter->m_pObj && (pEmitter->m_pObj->m_ModelFlag & cObj::MODEL_SUSPEND)) {
                        continue;
                    }
                    bool isObjMoving = false;
                    if (pEmitter->m_pObj) {
                        isObjMoving = isFlagClear(pEmitter->m_pObj->m_ModelFlag, cObj::MODEL_SUSPEND);
                    }
                    if (isStop && !(pEmitter->m_ParamFlag & tagEFF_PARAM::FLAG_EVENT)) {
                        if (!getBit(pEmitter->m_ParamFlag, tagEFF_PARAM::BIT_NO_SPEED_RATE)) {
                            if (!isObjMoving) {
                                continue;
                            }
                        } else if (!bitCkTop(Sys.m_Flag5e4, cSys::NO5E4_EFFECT_MOVE)) {
                            continue;
                        }
                    }
                }
                count++;
                pEmitter->Move();
            }
        }
    }
    printf(100, 100, 0, 4, "emitter %d", count);
    g_iEmitterNum = count;
}

void EmitterAllKill() {
    for (int i = 0; i < EMITTER_NUM; i++) {
        if (bitCkTop(g_EmitterUsed, i) && !bitCkTop(g_EmitterKill, i) && !bitCkTop(g_EmitterKillOld, i)) {
            espEmitter *pEmitter = getEmitter(i);
            pEmitter->kill();
        }
    }
}

void KillEventEmitter() {
    for (int i = 0; i < EMITTER_NUM; i++) {
        if (bitCkTop(g_EmitterUsed, i) && !bitCkTop(g_EmitterKill, i) && !bitCkTop(g_EmitterKillOld, i)) {
            espEmitter *pEmitter = getEmitter(i);
            if ((pEmitter->m_ParamFlag & tagEFF_PARAM::FLAG_EVENT) && pEmitter->m_DataType != eEffDataType_Em7f) {
                pEmitter->kill();
            }
        }
    }
}

void KillEmitterOf(cObj *pOwner, int ownerId) {
    for (int i = 0; i < EMITTER_NUM; i++) {
        if (bitCkTop(g_EmitterUsed, i) && !bitCkTop(g_EmitterKill, i) && !bitCkTop(g_EmitterKillOld, i)) {
            espEmitter *pEmitter = getEmitter(i);
            pEmitter->killOf(pOwner, ownerId);
        }
    }
}

void KillEmitterOfType(eEffDataType type, int isOthers) {
    for (int i = 0; i < EMITTER_NUM; i++) {
        if (bitCkTop(g_EmitterUsed, i) && !bitCkTop(g_EmitterKill, i) && !bitCkTop(g_EmitterKillOld, i)) {
            espEmitter *pEmitter = getEmitter(i);
            if ((isOthers == 0 && pEmitter->m_DataType == type) || (isOthers == 1 && pEmitter->m_DataType != type)) {
                pEmitter->kill();
            }
        }
    }
}

void KillEmitterOfFlag(int flag, int isSet) {
    for (int i = 0; i < EMITTER_NUM; i++) {
        if (bitCkTop(g_EmitterUsed, i) && !bitCkTop(g_EmitterKill, i) && !bitCkTop(g_EmitterKillOld, i)) {
            espEmitter *pEmitter = getEmitter(i);
            if ((isSet == 1 && (pEmitter->m_ParamFlag & flag)) || (isSet == 0 && !(pEmitter->m_ParamFlag & flag))) {
                pEmitter->kill();
            }
        }
    }
}

void KillEmitter(eEffDataType type, eEffId id) {
    for (int i = 0; i < EMITTER_NUM; i++) {
        if (bitCkTop(g_EmitterUsed, i) && !bitCkTop(g_EmitterKill, i) && !bitCkTop(g_EmitterKillOld, i)) {
            espEmitter *pEmitter = getEmitter(i);
            if (pEmitter->m_DataType == type && pEmitter->m_EffId == id) {
                pEmitter->kill();
            }
        }
    }
}

/* Does the object have the part that an emitter is to follow? GUESS: nothing calls this function, all that is left of it in the game is its text */
bool checkPartsNo(const cObj *pObj, int partsNo) {
    bool isOk = true;
    if (partsNo >= pObj->getPartsNum()) {
        printf(100, 100, 0, 4, "PartsNo is too Large");
        isOk = false;
    }
    return isOk;
}

void espEmitter::initEsp(espBase *pEsp) {
    if (m_pEst->m_RandSeed) {
        m_RandSeed = irand(&m_RandSeed);
    } else {
        m_RandSeed = irand();
    }
    int endFrame = 0;
    if (m_EndFrame) {
        endFrame = (u16)(m_EndFrame - (int)m_FrameCnt);
        if (endFrame == 0) {
            endFrame = 1;
        }
    }
    pEsp->init(this, m_pEst, &m_Param, m_EffId, m_pObj, m_pOwner, m_OwnerId, m_ParamFlag, m_DataType, m_Flag, m_RandSeed, endFrame);
}

inline int isFlagSet(u32 flag, u32 mask) {
    if (flag & mask) {
        return 1;
    }
    return 0;
}

void espBase::init(cNode *pParent, EST_DATA *pEst, tagEFF_PARAM *pParam, int effId, cObj *pObj, cObj *pOwner, int ownerId, int paramFlag, int dataType,
                   int emitterFlag, u32 seed, u16 endFrame) {
    int isMirror = isFlagOn(pParam->m_Flag, tagEFF_PARAM::FLAG_MIRROR);
    m_RandSeed = seed;
    m_EffId = effId;
    m_pOwner = pOwner;
    m_pObj = pObj;
    m_OwnerId = ownerId;
    m_pControl = pParam->m_pControl;
    int partsNo = pEst->m_PartsNo;
    if (pParam->m_PartsNo >= EST_DATA::PARTS_INVALID) {
        if (pParam->m_PartsNo != EST_DATA::PARTS_OBJ) {
            partsNo = pParam->m_PartsNo;
        }
    }
    if (partsNo != EST_DATA::PARTS_SCREEN) {
        setParent(pParent);
    }
    m_ParamFlag = paramFlag;
    m_EndFrame = endFrame;
    m_pEst = pEst;
    m_Layer = pEst->m_Layer;
    int tim2 = EspSys.getEffT32Addr((eEffDataType)pEst->m_Tim2Type, pEst->m_Tim2No);
    if (tim2 == 0) {
        tim2 = EspSys.getEffT32Addr(eEffDataType_Core, 0xFF);
    }
    m_pTim2 = (void *)tim2;
    if (pEst->m_Flag2 & EST_DATA::FLAG2_SUB_TIM2) {
        tim2 = EspSys.getEffT32Addr((eEffDataType)m_pEst->m_Tim2Type, m_pEst->m_Tim2SubNo);
    }
    m_pTim2Sub = (void *)tim2;
    m_DataType = dataType;
    setPat(pEst->m_PatCols, pEst->m_PatRows);
    setPivot(pEst->m_PivotX, pEst->m_PivotY);
    if ((pEst->m_Flag & EST_DATA::FLAG_2D) || pEst->m_PartsNo == EST_DATA::PARTS_SCREEN) {
        m_Flag &= ~FLAG_HIDE;
        m_pObj = 0;
        m_Flag &= ~FLAG_DEPTH;
    } else {
        m_WidthRate = pEst->m_WidthRate;
        setCameraRot(pEst->m_Flag & EST_DATA::FLAG_NO_CAMERA_ROT);
        setKeepRot(pEst->m_Flag & EST_DATA::FLAG_KEEP_ROT);
        setFaceCamera(pEst->m_Flag & EST_DATA::FLAG_FACE_CAMERA);
        m_Flag |= FLAG_DEPTH;
    }
    setDetachedPos(isFlagOn(pEst->m_Flag, EST_DATA::FLAG_DETACHED_POS));
    setNoDepthWrite(flagTest(pEst->m_Flag, EST_DATA::BIT_NO_DEPTH_WRITE));
    setNoDepthTest(pEst->m_Flag & EST_DATA::FLAG_NO_DEPTH_TEST);
    setStayPat(pEst->m_Flag2 & EST_DATA::FLAG2_STAY_PAT);
    setLoopPat(pEst->m_Flag2 & EST_DATA::FLAG2_LOOP_PAT);
    setScreenSize(pEst->m_Flag2 & EST_DATA::FLAG2_SCREEN_SIZE);
    if (!(pEst->m_Flag2 & EST_DATA::FLAG2_OWN_SPEED)) {
        setSpeedRate(emitterFlag & espEmitter::FLAG_SPEED_RATE);
    }
    if (pParam->m_Flag & tagEFF_PARAM::FLAG_NO_SPEED_RATE) {
        m_Flag &= ~FLAG_SPEED_RATE;
    }
    setOwnAlpha(pEst->m_Flag2 & EST_DATA::FLAG2_OWN_ALPHA);
    bool isFlip;
    if (pEst->m_Flag & EST_DATA::FLAG_FLIP_S_RAND) {
        isFlip = irand(&m_RandSeed) & 1;
    } else {
        isFlip = pEst->checkFlag(EST_DATA::FLAG_FLIP_S);
    }
    setFlipS(isFlip);
    if (pEst->m_Flag & EST_DATA::FLAG_FLIP_T_RAND) {
        isFlip = irand(&m_RandSeed) & 1;
    } else {
        isFlip = pEst->checkFlag(EST_DATA::FLAG_FLIP_T);
    }
    setFlipT(isFlip);
    setDetachFrame(pEst->m_DetachFrame);
    setPic(pEst->m_Flag & EST_DATA::FLAG_PIC);
    setPicLoop(pEst->m_Flag & EST_DATA::FLAG_PIC_LOOP);
    setPicFrame(pEst->m_PicFrame);
    int picNo = 0;
    if (pEst->m_Flag & EST_DATA::FLAG_PIC_RAND) {
        picNo = irand(&m_RandSeed) % (u32)(pEst->m_PatCols * pEst->m_PatRows);
    } else {
        if (pEst->m_PatPicNo >= 0 && pEst->m_PatPicNo < pEst->m_PatCols * pEst->m_PatRows) {
            picNo = pEst->m_PatPicNo;
        }
    }
    m_PatPicNo = picNo;
    int picNum = pEst->m_PicNum;
    if (picNum > 0) {
        m_PicNum = picNum;
    } else {
        m_PicNum = pEst->m_PatCols * pEst->m_PatRows;
    }
    s16 patNum;
    if (pParam->m_PatNum) {
        patNum = pParam->m_PatNum;
    } else {
        patNum = pEst->m_PatNum;
    }
    m_PatNum = patNum;
    if (patNum == 0) {
        m_PatNum = -1;
    }
    m_ScaleType = pEst->m_ScaleType;
    if (m_ScaleType == SCALE_TYPE_SWING) {
        m_ScaleSwing.scale[0] = pEst->m_Scale[0] + pEst->m_ScaleAdd[0] * fRand1_1(&m_RandSeed);
        m_ScaleSwing.scale[1] = pEst->m_Scale[1] + pEst->m_ScaleAdd[1] * fRand1_1(&m_RandSeed);
        m_ScaleSwing.add[0] = pEst->m_ScaleSwing.add[0];
        m_ScaleSwing.add[1] = pEst->m_ScaleSwing.add[1];
        m_ScaleSwing.addKeep[0] = pEst->m_ScaleSwing.addKeep[0];
        m_ScaleSwing.addKeep[1] = pEst->m_ScaleSwing.addKeep[1];
        m_ScaleSwing.swing[0] = pEst->m_ScaleSwing.swing[0];
        m_ScaleSwing.swing[1] = pEst->m_ScaleSwing.swing[1];
        m_ScaleSwing.swingSpeed[0] = pEst->m_ScaleSwing.swingSpeed[0];
        m_ScaleSwing.swingSpeed[1] = pEst->m_ScaleSwing.swingSpeed[1];
        m_ScaleSwing.swingAng[0] = 0;
        m_ScaleSwing.swingAng[1] = 0;
        if (pParam->m_SizeRate != 1.0f) {
            m_ScaleSwing.scale[0] *= pParam->m_SizeRate;
            m_ScaleSwing.scale[1] *= pParam->m_SizeRate;
            m_ScaleSwing.add[0] *= pParam->m_SizeRate;
            m_ScaleSwing.add[1] *= pParam->m_SizeRate;
            m_ScaleSwing.swing[0] = (int)(m_ScaleSwing.swing[0] * pParam->m_SizeRate);
            m_ScaleSwing.swing[1] = (int)(m_ScaleSwing.swing[1] * pParam->m_SizeRate);
        }
        if (isFlagOn(pEst->m_Flag, EST_DATA::FLAG_SQUARE)) {
            m_ScaleSwing.scale[1] = m_ScaleSwing.scale[0];
        }
        cVec scale(m_ScaleSwing.scale[0], m_ScaleSwing.scale[1], 1.0f);
        if (scale.x == 0.0f && scale.y == 0.0f) {
            scale.y = scale.x = 0.00001f;
        }
        setLocalScale(scale);
    } else {
        cVec scale(pEst->m_Scale[0], pEst->m_Scale[1], 1.0f);
        if (m_ScaleType == SCALE_TYPE_KEY || (pEst->m_Flag & EST_DATA::FLAG_SCALE_KEY)) {
            scale.x *= pEst->m_ScaleKey[0].value;
            scale.y *= pEst->m_ScaleKey[0].value;
            if (isFlagOn(pEst->m_Flag, EST_DATA::FLAG_SQUARE)) {
                scale.y = scale.x;
            }
        } else {
            scale *= pParam->m_SizeRate;
            f32 addX = pEst->m_ScaleAdd[0] * scale.x;
            f32 limitX = pEst->m_ScaleLimit.limit[0] * scale.x;
            f32 addY;
            f32 limitY;
            scale.x *= frand(pEst->m_ScaleLimit.randX[0], pEst->m_ScaleLimit.randX[1], &m_RandSeed);
            if (isFlagOn(pEst->m_Flag, EST_DATA::FLAG_SQUARE)) {
                addY = limitY = addX;
                scale.y = scale.x;
            } else {
                addY = pEst->m_ScaleAdd[1] * scale.y;
                limitY = pEst->m_ScaleLimit.limit[1] * scale.y;
                scale.y *= frand(pEst->m_ScaleLimit.randY[0], pEst->m_ScaleLimit.randY[1], &m_RandSeed);
            }
            setScaleAdd(addX, addY);
            setScaleLimit(limitX, limitY);
        }
        if (scale.x == 0.0f && scale.y == 0.0f) {
            scale.y = scale.x = 0.00001f;
        }
        scale.z = 1.0f;
        setLocalScale(scale);
        if (m_ScaleType == SCALE_TYPE_KEY || (pEst->m_Flag & EST_DATA::FLAG_SCALE_KEY)) {
            m_Flag |= FLAG_SCALE_KEY;
            m_ScaleKey.key[0] = pEst->m_ScaleKey[0];
            m_ScaleKey.key[1] = pEst->m_ScaleKey[1];
            m_ScaleKey.key[2] = pEst->m_ScaleKey[2];
            m_ScaleKey.key[3] = pEst->m_ScaleKey[3];
            f32 randX = pEst->m_ScaleAdd[0] * fRand1_1(&m_RandSeed);
            f32 randY = pEst->m_ScaleAdd[1] * fRand1_1(&m_RandSeed);
            m_ScaleKey.x = (pEst->m_Scale[0] + randX) * pParam->m_SizeRate;
            m_ScaleKey.y = (pEst->m_Scale[1] + randY) * pParam->m_SizeRate;
            if (isFlagOn(pEst->m_Flag, EST_DATA::FLAG_SQUARE)) {
                m_ScaleKey.y = m_ScaleKey.x;
            }
        }
    }

    cVec rot(pEst->m_Rot[0], pEst->m_Rot[1], pEst->m_Rot[2]);
    if (pEst->m_RotType == EST_DATA::ROT_TYPE_RANGE) {
        f32 add = frand(pEst->m_RotRand[0], pEst->m_RotRand[1], &m_RandSeed);
        if (flagTest(pEst->m_Flag, EST_DATA::BIT_ROT_RAND_X)) {
            rot.x += add;
        }
        if (flagTest(pEst->m_Flag, EST_DATA::BIT_ROT_RAND_Y)) {
            rot.y += add;
        }
        if (flagTest(pEst->m_Flag, EST_DATA::BIT_ROT_RAND_Z)) {
            rot.z += add;
        }
        if (!isMirror) {
            setRotSpeed(cVec(pEst->m_RotSpeed[0], pEst->m_RotSpeed[1], pEst->m_RotSpeed[2]));
        } else {
            setRotSpeed(cVec(pEst->m_RotSpeed[0], -pEst->m_RotSpeed[1], -pEst->m_RotSpeed[2]));
        }
    } else if (pEst->m_RotType == EST_DATA::ROT_TYPE_AXIS) {
        cVec speed(pEst->m_RotSpeed[0], pEst->m_RotSpeed[1], pEst->m_RotSpeed[2]);
        rot.x += fRand1_1(&m_RandSeed) * pEst->m_RotRand[0];
        rot.y += fRand1_1(&m_RandSeed) * pEst->m_RotRand[1];
        rot.z += fRand1_1(&m_RandSeed) * pEst->m_RotRand[2];
        speed.x += fRand1_1(&m_RandSeed) * pEst->m_RotSpeedRand[0];
        speed.y += fRand1_1(&m_RandSeed) * pEst->m_RotSpeedRand[1];
        speed.z += fRand1_1(&m_RandSeed) * pEst->m_RotSpeedRand[2];
        if (isMirror) {
            speed.y = -speed.y;
            speed.z = -speed.z;
        }
        setRotSpeed(speed);
    }
    if (isMirror) {
        rot.y = -rot.y;
        rot.z = -rot.z;
    }
    setLocalRotation(rot);

    cVec trans(pEst->m_Trans[0], pEst->m_Trans[1], pEst->m_Trans[2]);
    if (pEst->m_TransType == EST_DATA::TRANS_TYPE_RANGE) {
        f32 min = pEst->m_TransRand[0];
        f32 max = pEst->m_TransRand[1];
        if (pEst->m_Flag & EST_DATA::FLAG_TRANS_RAND_X) {
            trans.x += frand(min, max, &m_RandSeed);
        }
        if (pEst->m_Flag & EST_DATA::FLAG_TRANS_RAND_Y) {
            trans.y += frand(min, max, &m_RandSeed);
        }
        if (pEst->m_Flag & EST_DATA::FLAG_TRANS_RAND_Z) {
            trans.z += frand(min, max, &m_RandSeed);
        }
    } else if (pEst->m_TransType == EST_DATA::TRANS_TYPE_AXIS) {
        trans.x += fRand1_1(&m_RandSeed) * pEst->m_TransRand[0];
        trans.y += fRand1_1(&m_RandSeed) * pEst->m_TransRand[1];
        trans.z += fRand1_1(&m_RandSeed) * pEst->m_TransRand[2];
    }
    if (partsNo == EST_DATA::PARTS_SCREEN) {
        if (!(pEst->m_Flag2 & EST_DATA::FLAG2_SCREEN_POS)) {
            trans += pParam->m_Trans;
            trans.x -= 256.0f;
            trans.y -= 224.0f;
        }
        trans *= 1.0f / pParam->m_SizeRate;
    }
    if (isFlagSet(pEst->m_Flag2, EST_DATA::FLAG2_ORBIT)) {
        m_OrbitAng[0] = m_OrbitAng[1] = m_OrbitAng[2] = (pEst->m_OrbitAng + pEst->m_OrbitAngRand * fRand1_1(&m_RandSeed)) * (PI / 100.0f);
        m_OrbitScale = pEst->m_OrbitScaleRand * 0.01f * fRand1_1(&m_RandSeed) + 1.0f;
        m_OrbitSpeedRate = pEst->m_OrbitSpeedRand * 0.0001f * fRand1_1(&m_RandSeed) + 0.01f;
        m_OrbitSpeedRate *= pEst->m_OrbitSpeedRate;
    }
    if (pParam->m_SizeRate != 1.0f) {
        trans *= pParam->m_SizeRate;
        m_OrbitScale *= pParam->m_SizeRate;
    }
    if (isMirror) {
        trans.x = -trans.x;
        m_OrbitScale = -m_OrbitScale;
    }
    if (pEst->m_Flag2 & EST_DATA::FLAG2_ORBIT) {
        trans.x += pEst->m_OrbitSize[0] * capVu0Sin(m_OrbitAng[0]) * m_OrbitScale;
        trans.y += pEst->m_OrbitSize[1] * capVu0Cos(m_OrbitAng[1]) * m_OrbitScale;
        trans.z += pEst->m_OrbitSize[2] * capVu0Cos(m_OrbitAng[2]) * m_OrbitScale;
    }
    setLocalTranslation(trans);

    cVec speed;
    m_SpeedType = pEst->m_SpeedType;
    if (m_SpeedType >= SPEED_TYPE_NUM) {
        m_SpeedType = SPEED_TYPE_DIR;
    }
    if (m_SpeedType == SPEED_TYPE_DIR) {
        speed = cVec(pEst->m_SpeedDir.dir[0], pEst->m_SpeedDir.dir[1], pEst->m_SpeedDir.dir[2]);
        speed = speed.normalize();
        f32 dirRand = pEst->m_SpeedDir.dirRand;
        if (pEst->m_Flag & EST_DATA::FLAG_DIR_RAND_X) {
            speed.x += fRand1_1(&m_RandSeed) * dirRand;
        }
        if (pEst->m_Flag & EST_DATA::FLAG_DIR_RAND_Y) {
            speed.y += fRand1_1(&m_RandSeed) * dirRand;
        }
        if (pEst->m_Flag & EST_DATA::FLAG_DIR_RAND_Z) {
            speed.z += fRand1_1(&m_RandSeed) * dirRand;
        }
        speed = speed.normalize() * (pEst->m_SpeedDir.speed + pEst->m_SpeedDir.speedRand * fRand1_1(&m_RandSeed)) * pParam->m_SizeRate;
        if (isMirror) {
            speed.x = -speed.x;
        }
        setSpeed(speed);
        m_SpeedKeep = pEst->m_SpeedDir.keep;
        m_Accel[1] = pEst->m_SpeedDir.gravity * pParam->m_SizeRate;
    } else if (m_SpeedType == SPEED_TYPE_AXIS) {
        f32 randX = fRand1_1(&m_RandSeed);
        f32 randY = fRand1_1(&m_RandSeed);
        f32 randZ = fRand1_1(&m_RandSeed);
        speed.set((pEst->m_SpeedAxis.speed[0] + pEst->m_SpeedAxis.randX * randX) * pParam->m_SizeRate,
                   (pEst->m_SpeedAxis.speed[1] + pEst->m_SpeedAxis.randY * randY) * pParam->m_SizeRate,
                   (pEst->m_SpeedAxis.speed[2] + pEst->m_SpeedAxis.randZ * randZ) * pParam->m_SizeRate);
        if (isMirror) {
            speed.x = -speed.x;
        }
        setSpeed(speed);
        m_SpeedKeep = pEst->m_SpeedAxis.keep;
        if (!isMirror) {
            m_Accel[0] = pEst->m_SpeedAxis.accel[0] * pParam->m_SizeRate;
        } else {
            m_Accel[0] = -(pEst->m_SpeedAxis.accel[0] * pParam->m_SizeRate);
        }
        m_Accel[1] = pEst->m_SpeedAxis.accel[1] * pParam->m_SizeRate;
        m_Accel[2] = pEst->m_SpeedAxis.accel[2] * pParam->m_SizeRate;
    }

    m_ColorType = pEst->m_ColorType;
    {
        ESP_COLOR color(1.0f, 1.0f, 1.0f, 1.0f);
        switch (m_ColorType) {
        case COLOR_TYPE_KEY:
            color.a = pEst->m_ColorKey.alpha[0].value;
            color.r = pEst->m_ColorKey.color[0].r;
            color.g = pEst->m_ColorKey.color[0].g;
            color.b = pEst->m_ColorKey.color[0].b;
            break;
        case COLOR_TYPE_FADE:
            color.a = pEst->m_ColorFade.color[3];
            color.r = pEst->m_ColorFade.color[0];
            color.g = pEst->m_ColorFade.color[1];
            color.b = pEst->m_ColorFade.color[2];
            break;
        }
        if (pParam->m_Color.r != 1.0f || pParam->m_Color.g != 1.0f || pParam->m_Color.b != 1.0f || pParam->m_Color.a != 1.0f) {
            switch (m_ColorType) {
            case COLOR_TYPE_KEY:
            case COLOR_TYPE_FADE:
                m_ColorFlag |= COLOR_FLAG_TINT;
                m_Tint[0] = (int)(pParam->m_Color.r * 255.0f);
                m_Tint[1] = (int)(pParam->m_Color.g * 255.0f);
                m_Tint[2] = (int)(pParam->m_Color.b * 255.0f);
                m_Tint[3] = (int)(pParam->m_Color.a * 255.0f);
                break;
            }
        }
        if (pEst->m_Flag2 & EST_DATA::FLAG2_COLOR_START_RAND) {
            m_ColorStart = (int)(fRand0_1(&m_RandSeed) * 255.0f);
        }
        if (m_ColorType == COLOR_TYPE_KEY) {
            f32 rate = pEst->m_ColorRand;
            f32 r = fRand0_1(&m_RandSeed);
            f32 g = fRand0_1(&m_RandSeed);
            f32 b = fRand0_1(&m_RandSeed);
            ESP_COLOR other(r, g, b, color.a);
            color = other * rate + color * (1.0f - rate);
            m_ColorRand = rate;
            m_BaseColor = color;
            m_Color = color;
        } else {
            m_ColorRand = 0.0f;
            m_Color = color;
        }
        switch (m_ColorType) {
        case COLOR_TYPE_KEY:
            m_ColorKey.alpha[0] = pEst->m_ColorKey.alpha[0];
            m_ColorKey.alpha[1] = pEst->m_ColorKey.alpha[1];
            m_ColorKey.alpha[2] = pEst->m_ColorKey.alpha[2];
            m_ColorKey.alpha[3] = pEst->m_ColorKey.alpha[3];
            m_ColorKey.color[0] = pEst->m_ColorKey.color[0];
            m_ColorKey.color[0].r = color.r;
            m_ColorKey.color[0].g = color.g;
            m_ColorKey.color[0].b = color.b;
            m_ColorKey.color[1] = pEst->m_ColorKey.color[1];
            m_ColorKey.color[2] = pEst->m_ColorKey.color[2];
            m_ColorKey.color[3] = pEst->m_ColorKey.color[3];
            break;
        case COLOR_TYPE_FADE:
            m_ColorFade.color[0] = pEst->m_ColorFade.color[0];
            m_ColorFade.color[1] = pEst->m_ColorFade.color[1];
            m_ColorFade.color[2] = pEst->m_ColorFade.color[2];
            m_ColorFade.color[3] = pEst->m_ColorFade.color[3];
            m_ColorFade.keep[0] = pEst->m_ColorFade.keep[0];
            m_ColorFade.keep[1] = pEst->m_ColorFade.keep[1];
            m_ColorFade.keep[2] = pEst->m_ColorFade.keep[2];
            m_ColorFade.keep[3] = pEst->m_ColorFade.keep[3];
            m_ColorFade.field_0x1b8[0] = pEst->m_ColorFade.field_0xe4[0];
            m_ColorFade.field_0x1b8[1] = pEst->m_ColorFade.field_0xe4[1];
            m_ColorFade.field_0x1b8[2] = pEst->m_ColorFade.field_0xe4[2];
            m_ColorFade.field_0x1b8[3] = pEst->m_ColorFade.field_0xe4[3];
            break;
        }
    }
    m_BlendId = pEst->m_BlendId;
    m_NearFade = pEst->m_NearFade;
    m_FadeWidth = pEst->m_FadeWidth;
    m_FarFade = pEst->m_FarFade;
    m_DepthOffset = -pEst->m_DepthOffset;
    if ((pEst->m_Flag & EST_DATA::FLAG_ROT_SPEED_RAND) && fRand1_1(&m_RandSeed) > 0.0f) {
        cVec speed(m_RotSpeed[0], m_RotSpeed[1], m_RotSpeed[2]);
        speed *= -1.0f;
        setRotSpeed(speed);
    }
    if (pEst->checkFlag2(EST_DATA::FLAG2_END_WITH_STATE2) || pEst->checkFlag2(EST_DATA::FLAG2_END_WITH_STATE)) {
        if (m_pObj) {
            m_StartRno0 = m_pObj->m_Rno0;
            m_StartRno1 = m_pObj->m_Rno1;
        }
    }
}

espEmitter::espEmitter()
    : cNode(0, 0), m_pParts(0), m_pObj(0), m_pOwner(0), m_OwnerId(0), m_Flag(0), m_SpeedX(0.0f), m_SpeedY(0.0f), m_SpeedZ(0.0f), m_RotSpeedX(0.0f), m_RotSpeedY(0.0f), m_RotSpeedZ(0.0f), m_SpeedPosX(0.0f), m_SpeedPosY(0.0f), m_SpeedPosZ(0.0f), m_PartsPosX(0.0f), m_PartsPosY(0.0f), m_PartsPosZ(0.0f), m_TransSpeedX(0.0f), m_TransSpeedY(0.0f), m_TransSpeedZ(0.0f), m_TransAccelX(0.0f), m_TransAccelY(0.0f), m_TransAccelZ(0.0f), m_OffsetX(0.0f), m_OffsetY(0.0f), m_OffsetZ(0.0f), m_Accel(0.0f), m_SpeedKeep(0.0f), m_Gravity(0.0f), m_Interval(0.0f),
      m_Timer(0.0f), field_0x184(0), m_StartFrame(0), m_LastFrame(0), m_DetachCnt(0), m_EffId(0), m_Id(0), m_MakeCnt(1.0f) {
    m_Accel = 0.0f;
    m_SpeedKeep = 0.0f;
    m_Gravity = 0.0f;
    field_0x230 = 0;
}

espEmitter::~espEmitter() {
}

void espEmitter::kill() {
    m_Flag |= FLAG_END;
}

void espEmitter::setEndFrame(int frame, int mode) {
    u16 end = frame;
    if (m_EndFrame == 0) {
        m_EndFrame = end;
        return;
    }
    int count = (int)m_FrameCnt;
    int rest = m_EndFrame - (u16)count;
    if (mode == 1 || (mode == 0 && rest < end)) {
        m_EndFrame = end + count;
    }
}

void espEmitter::setEst(EST_DATA *pEst) {
    m_pEst = pEst;
    m_StartFrame = pEst->m_StartFrame + m_Param.m_Delay;
    u16 last = pEst->m_LastFrame;
    m_LastFrame = last;
    if (m_LastFrame > 0) {
        m_LastFrame = last + m_Param.m_Delay;
    }
}

void espEmitter::Move() {
    if (m_Flag & FLAG_STOP) {
        return;
    }
    setSpeedRate();
    if (m_ParamFlag & tagEFF_PARAM::FLAG_NO_SPEED_RATE) {
        clearSpeedRate();
    }
    if (m_pEst->m_Flag2 & EST_DATA::FLAG2_OWN_SPEED) {
        clearSpeedRate();
    }
    if (m_pEst->checkFlag2(EST_DATA::FLAG2_END_WITH_STATE2) || m_pEst->checkFlag2(EST_DATA::FLAG2_END_WITH_STATE)) {
        if (m_pObj && m_pObj->m_Rno0 == 2) { /* defeated: R0_DIE of the enemies */
            kill();
        }
    }
    if (m_pObj && (m_pObj->m_ModelFlag & cObj::MODEL_RELEASED)) {
        m_DetachCnt = 0;
        kill();
    }
    if (m_Timer >= m_StartFrame) {
        if (flagTest(m_pEst->m_Flag, EST_DATA::BIT_MOVE)) {
            stepSpeed();
            leaveParent();
            stepRot();
            stepPos();
        } else {
            cMatrix mtx;
            if (m_pParts) {
                if (m_pEst->m_Flag2 & EST_DATA::FLAG2_PARTS_POS) {
                    MtxCopy(mtx, m_pObj->m_Mtx);
                    cVec pos = m_pParts->getWorldTranslation();
                    mtx.m[3][0] = pos.x;
                    mtx.m[3][1] = pos.y;
                    mtx.m[3][2] = pos.z;
                } else {
                    MtxCopy(mtx, m_pParts->m_Mtx);
                }
                cMatrix offset;
                MtxInitRotVec(offset, m_Param.m_Rot, 0);
                cMatrix trans;
                MtxInitTransVec(trans, m_Param.m_Trans);
                MtxMultiply(offset, trans, offset);
                MtxMultiply(mtx, mtx, offset);
            } else {
                MtxCopy(mtx, getWorldMatrix());
            }
            cVec rot;
            MtxGetRotVec(rot, mtx, 0);
            setLocalRotation(rot);
            cVec pos;
            MtxGetTrans(pos, mtx);
            setLocalTranslation(pos);
        }
        setPlaced();
    }
    if (m_Flag & FLAG_END) {
        if (getChildNum() == 0) {
            leave(getParent());
            PushEmitter(this);
        }
        return;
    }
    if (ESP_IS_SCALED) {
        addFrameRate(&m_Timer);
    } else {
        m_Timer += 1.0f;
    }
    if (ESP_IS_SCALED) {
        addFrameRate(&m_FrameCnt);
    } else {
        m_FrameCnt += 1.0f;
    }
    if (m_EndFrame && (s16)m_FrameCnt >= m_EndFrame) {
        kill();
        return;
    }
    int num = getMakeNum();
    while (num-- > 0) {
        espBase *pEsp = (espBase *)PullEsp((eEspId)m_pEst->m_EspId);
        if (pEsp) {
            initEsp(pEsp);
            if (pEsp->setup(&m_Param) == 0) {
                pEsp->kill();
            }
        }
    }
}

void espEmitter::stepRot() {
    cVec rot = getLocalRotation();
    f32 rate = getMoveRate();
    if (rate >= m_pEst->m_Emitter.m_RotKeepStart) {
        m_RotSpeedX *= m_pEst->m_Emitter.m_RotKeep[0];
        m_RotSpeedY *= m_pEst->m_Emitter.m_RotKeep[1];
        m_RotSpeedZ *= m_pEst->m_Emitter.m_RotKeep[2];
        Adjust_theta_vec(rot);
    }
    if (rate >= m_pEst->m_Emitter.m_RotStart) {
        cVec speed(m_RotSpeedX, m_RotSpeedY, m_RotSpeedZ);
        capVu0AddVectorXYZ(rot, rot, speed);
        Adjust_theta_vec(rot);
    }
    setLocalRotation(rot);
}

void espEmitter::stepPos() {
    cVec pos;
    cVec trans;
    cVec tmp;
    f32 rate = getMoveRate();
    if (rate >= m_pEst->m_Emitter.m_TransStart && rate < m_pEst->m_Emitter.m_TransEnd) {
        cVec speed(m_TransSpeedX, m_TransSpeedY, m_TransSpeedZ);
        tmp = cVec(m_pEst->m_Emitter.m_TransAccel[0], m_pEst->m_Emitter.m_TransAccel[1], m_pEst->m_Emitter.m_TransAccel[2]);
        capVu0AddVectorXYZ(speed, speed, tmp);
        m_TransSpeedX = speed.x;
        m_TransSpeedY = speed.y;
        m_TransSpeedZ = speed.z;
    }
    if (rate >= m_pEst->m_Emitter.m_TransKeepStart) {
        m_TransSpeedX *= m_pEst->m_Emitter.m_TransKeep[0];
        m_TransSpeedY *= m_pEst->m_Emitter.m_TransKeep[1];
        m_TransSpeedZ *= m_pEst->m_Emitter.m_TransKeep[2];
    }
    cMatrix mtx;
    MtxCopy(mtx, getLocalMatrix());
    MtxSetTrans(mtx, cVec());
    cVec transSpeed(m_TransSpeedX, m_TransSpeedY, m_TransSpeedZ);
    sceVu0MulVector(tmp, transSpeed, m_Param.m_Scale);
    sceVu0ApplyMatrix(trans, mtx, tmp);
    cVec speedPos(m_SpeedPosX, m_SpeedPosY, m_SpeedPosZ);
    if (m_DetachCnt != 0) {
        if (m_pParts) {
            cVec parts = m_pParts->getWorldTranslation();
            capVu0AddVectorXYZ(pos, parts, speedPos);
            m_PartsPosX = parts.x;
            m_PartsPosY = parts.y;
            m_PartsPosZ = parts.z;
        }
    } else {
        cVec parts(m_PartsPosX, m_PartsPosY, m_PartsPosZ);
        capVu0AddVectorXYZ(pos, parts, speedPos);
    }
    capVu0AddVectorXYZ(pos, pos, trans);
    if (rate >= m_pEst->m_Emitter.m_OffsetKeepStart) {
        cVec offset(m_pEst->m_Emitter.m_Offset[0], m_pEst->m_Emitter.m_Offset[1], m_pEst->m_Emitter.m_Offset[2]);
        m_OffsetX *= m_pEst->m_Emitter.m_OffsetKeep[0];
        m_OffsetY *= m_pEst->m_Emitter.m_OffsetKeep[1];
        m_OffsetZ *= m_pEst->m_Emitter.m_OffsetKeep[2];
        cVec sum(m_OffsetX, m_OffsetY, m_OffsetZ);
        capVu0AddVectorXYZ(tmp, offset, sum);
        capVu0AddVectorXYZ(pos, pos, tmp);
    }
    if (rate >= m_pEst->m_Emitter.m_OffsetStart && rate < m_pEst->m_Emitter.m_OffsetEnd) {
        cVec offset(m_pEst->m_Emitter.m_Offset[0], m_pEst->m_Emitter.m_Offset[1], m_pEst->m_Emitter.m_Offset[2]);
        cVec speed(m_pEst->m_Emitter.m_OffsetSpeed[0], m_pEst->m_Emitter.m_OffsetSpeed[1], m_pEst->m_Emitter.m_OffsetSpeed[2]);
        cVec sum(m_OffsetX, m_OffsetY, m_OffsetZ);
        capVu0AddVectorXYZ(sum, sum, speed);
        capVu0AddVectorXYZ(tmp, sum, offset);
        capVu0AddVectorXYZ(pos, pos, tmp);
        m_OffsetX = sum.x;
        m_OffsetY = sum.y;
        m_OffsetZ = sum.z;
    }
    setWorldTranslation(pos);
}

void espEmitter::stepSpeed() {
    cVec speed(m_SpeedX, m_SpeedY, m_SpeedZ);
    cVec pos(m_SpeedPosX, m_SpeedPosY, m_SpeedPosZ);
    if (m_SpeedKeep != 0.0f) {
        sceVu0ScaleVectorXYZ(speed, speed, m_SpeedKeep);
    }
    cVec accel;
    sceVu0Normalize(accel, speed);
    sceVu0ScaleVectorXYZ(accel, accel, m_Accel);
    capVu0AddVectorXYZ(speed, speed, accel);
    speed.y -= m_Gravity;
    pos += speed;
    m_SpeedX = speed.x;
    m_SpeedY = speed.y;
    m_SpeedZ = speed.z;
    m_SpeedPosX = pos.x;
    m_SpeedPosY = pos.y;
    m_SpeedPosX = pos.z; /* a slip of the game: the last one should be z */
}

void espEmitter::leaveParent() {
    if (m_pParts && m_DetachCnt >= 0) {
        m_DetachCnt -= 2;
        if (m_DetachCnt <= 0) {
            m_DetachCnt = 0;
            cVec speed(m_SpeedX, m_SpeedY, m_SpeedZ);
            cMatrix mtx;
            MtxCopy(mtx, m_pObj->m_Mtx);
            MtxSetTrans(mtx, cVec());
            sceVu0ApplyMatrix(speed, mtx, speed);
            m_SpeedX = speed.x;
            m_SpeedY = speed.y;
            m_SpeedZ = speed.z;
            cVec localRot = getLocalRotation();
            cVec rot;
            MtxGetRotVec(rot, getWorldMatrix(), 0);
            setLocalRotation(localRot);
            setWorldRotation(rot);
            setParent(0);
            m_pParts = 0;
        }
    }
}

int espEmitter::getMakeNum() {
    f32 time = fpuTruncate(m_Timer);
    if (time <= m_StartFrame) {
        return 0;
    }
    if (m_LastFrame > 0 && time > m_LastFrame) {
        kill();
        return 0;
    }
    if ((m_pEst->m_Flag & EST_DATA::FLAG_MAKE_RAND) && (irand(&m_RandSeed) & 7) < 4) {
        return 0;
    }
    if (!(m_Flag & FLAG_PLACED)) {
        if (flagTest(m_pEst->m_Flag, EST_DATA::BIT_MOVE)) {
            stepSpeed();
            leaveParent();
            stepRot();
            stepPos();
        } else {
            cMatrix mtx;
            if (m_pParts) {
                if (m_pEst->m_Flag2 & EST_DATA::FLAG2_PARTS_POS) {
                    MtxCopy(mtx, m_pObj->m_Mtx);
                    cVec pos = m_pParts->getWorldTranslation();
                    mtx.m[3][0] = pos.x;
                    mtx.m[3][1] = pos.y;
                    mtx.m[3][2] = pos.z;
                } else {
                    MtxCopy(mtx, m_pParts->m_Mtx);
                }
                cMatrix offset;
                MtxInitRotVec(offset, m_Param.m_Rot, 0);
                cMatrix trans;
                MtxInitTransVec(trans, m_Param.m_Trans);
                MtxMultiply(offset, trans, offset);
                MtxMultiply(mtx, mtx, offset);
            } else {
                MtxCopy(mtx, getWorldMatrix());
            }
            cVec rot;
            MtxGetRotVec(rot, mtx, 0);
            setLocalRotation(rot);
            cVec pos;
            MtxGetTrans(pos, mtx);
            setLocalTranslation(pos);
        }
        setPlaced();
    }
    if (m_pEst->m_IntervalAdd == 0 && m_pEst->m_Interval == 0) {
        if (ESP_IS_SCALED) {
            addFrameRate(&m_MakeCnt);
            if (m_MakeCnt >= 1.0f) {
                m_MakeCnt = 0.0f;
                return m_pEst->m_MakeNum < 1 ? 0 : m_pEst->m_MakeNum;
            }
            return 0;
        }
        return m_pEst->m_MakeNum < 1 ? 0 : m_pEst->m_MakeNum;
    }
    if (ESP_IS_SCALED) {
        subFrameRate(&m_Interval);
    } else {
        m_Interval -= 1.0f;
    }
    if (m_Interval <= 0.0f) {
        m_Interval = m_pEst->m_Interval;
        if (m_pEst->m_IntervalAdd) {
            m_Interval += (int)(m_Timer / m_LastFrame * m_pEst->m_IntervalAdd);
            if (m_Interval < 0.0f) {
                m_Interval = 0.0f;
            }
        }
        return m_pEst->m_MakeNum < 1 ? 0 : m_pEst->m_MakeNum;
    }
    return 0;
}

void espEmitter::killOf(cObj *pOwner, int ownerId) {
    if (m_pOwner == pOwner && m_OwnerId == ownerId) {
        kill();
    }
}

int espEmitter::setup() {
    m_EndFrame = m_Param.m_EndFrame;
    return 1;
}

int espEmitter::init(EST_DATA *pEst, cObj *pObj, cObj *pOwner, tagEFF_PARAM *pParam, int dataType, int ownerId, int effId) {
    m_pOwner = pOwner;
    m_OwnerId = ownerId;
    m_EffId = effId;
    m_DataType = dataType;
    m_pObj = pObj;
    if (pParam) {
        m_ParamFlag = pParam->m_Flag & ~tagEFF_PARAM::FLAG_EVENT_OBJ;
    }
    if (pEst->m_RandSeed) {
        m_RandSeed = pEst->m_RandSeed;
    } else {
        m_RandSeed = irand();
    }
    bool isMirror = isFlagOn(m_ParamFlag, tagEFF_PARAM::FLAG_MIRROR);
    EST_EMITTER data = pEst->m_Emitter;
    cVec vec(data.m_Dir[0], data.m_Dir[1], data.m_Dir[2]);
    sceVu0Normalize(vec, vec);
    sceVu0ScaleVectorXYZ(vec, vec, data.m_Speed);
    if (isMirror) {
        vec.x = -vec.x;
    }
    m_SpeedX = vec.x;
    m_SpeedY = vec.y;
    m_SpeedZ = vec.z;
    m_SpeedKeep = data.m_SpeedKeep;
    m_Gravity = -data.m_Gravity;
    m_DetachCnt = data.m_DetachFrame * 2;
    if (!isMirror) {
        vec = cVec(data.m_Rot[0], data.m_Rot[1], data.m_Rot[2]);
        setLocalRotation(vec);
        vec = cVec(data.m_RotSpeed[0], data.m_RotSpeed[1], data.m_RotSpeed[2]);
        m_RotSpeedX = vec.x;
        m_RotSpeedY = vec.y;
        m_RotSpeedZ = vec.z;
    } else {
        vec = cVec(data.m_Rot[0], -data.m_Rot[1], -data.m_Rot[2]);
        setLocalRotation(vec);
        vec = cVec(data.m_RotSpeed[0], -data.m_RotSpeed[1], -data.m_RotSpeed[2]);
        m_RotSpeedX = vec.x;
        m_RotSpeedY = vec.y;
        m_RotSpeedZ = vec.z;
    }
    vec = cVec(data.m_TransSpeed[0], data.m_TransSpeed[1], data.m_TransSpeed[2]);
    if (isMirror) {
        vec.x = -vec.x;
    }
    m_TransSpeedX = vec.x;
    m_TransSpeedY = vec.y;
    m_TransSpeedZ = vec.z;
    vec = cVec(data.m_TransAccel[0], data.m_TransAccel[1], data.m_TransAccel[2]);
    if (isMirror) {
        vec.x = -vec.x;
    }
    m_TransAccelX = vec.x;
    m_TransAccelY = vec.y;
    m_TransAccelZ = vec.z;
    vec = cVec(data.m_Offset[0], data.m_Offset[1], data.m_Offset[2]);
    if (isMirror) {
        vec.x = -vec.x;
    }
    setLocalTranslation(vec);
    vec = cVec(data.m_OffsetSpeed[0], data.m_OffsetSpeed[1], data.m_OffsetSpeed[2]);
    if (isMirror) {
        vec.x = -vec.x;
    }
    m_OffsetX = vec.x;
    m_OffsetY = vec.y;
    m_OffsetZ = vec.z;
    int partsNo = pEst->m_PartsNo;
    if (pParam) {
        m_Param = *pParam;
        if (pParam->m_PartsNo >= EST_DATA::PARTS_INVALID) {
            if (pParam->m_PartsNo != EST_DATA::PARTS_OBJ) {
                partsNo = pParam->m_PartsNo;
            }
        }
    }
    if (partsNo >= EST_DATA::PARTS_OBJ_PARENT && partsNo != EST_DATA::PARTS_OBJ) {
        if (pObj) {
            if (partsNo >= pObj->getPartsNum()) {
                char name[64]; /* for a message that is not printed any more */
                getEffTypeString(name, (eEffDataType)m_DataType);
                return 0;
            }
            cParts *pParts;
            if (partsNo != EST_DATA::PARTS_OBJ_PARENT) {
                cParts *p = pObj->getParts(partsNo);
                pParts = p;
            } else {
                pParts = pObj;
            }
            if (partsNo != EST_DATA::PARTS_OBJ_PARENT && isMirror && pParts) {
                if (pParts->m_pLinked) {
                    pParts = pParts->m_pLinked;
                    m_Param.m_PartsNo = pParts - pObj->getParts(0);
                } else {
                    char name[64]; /* the same */
                    getEffTypeString(name, (eEffDataType)m_DataType);
                }
            }
            m_pParts = pParts;
        }
    } else if (partsNo == EST_DATA::PARTS_INVALID) {
        return 0;
    }
    setEst(pEst);
    if (m_pParts == 0) {
        cMatrix mtx;
        MtxCopy(mtx, getWorldMatrix());
        cMatrix offset;
        MtxInitRotVec(offset, m_Param.m_Rot, 0);
        cMatrix trans;
        MtxInitTransVec(trans, m_Param.m_Trans);
        MtxMultiply(offset, trans, offset);
        MtxMultiply(mtx, mtx, offset);
        cVec rot;
        MtxGetRotVec(rot, mtx, 0);
        setLocalRotation(rot);
        cVec pos;
        MtxGetTrans(pos, mtx);
        setLocalTranslation(pos);
    }
    if (m_pEst->checkFlag2(EST_DATA::FLAG2_END_WITH_STATE2) || m_pEst->checkFlag2(EST_DATA::FLAG2_END_WITH_STATE)) {
        if (m_pObj) {
            m_StartRno0 = m_pObj->m_Rno0;
            m_StartRno1 = m_pObj->m_Rno1;
        }
    }
    return 1;
}

void espEmitter02::Move() {
    if (m_Flag & FLAG_STOP) {
        return;
    }
    setPlaced();
    setSpeedRate();
    if (m_ParamFlag & tagEFF_PARAM::FLAG_NO_SPEED_RATE) {
        clearSpeedRate();
    }
    if (m_pEst->m_Flag2 & EST_DATA::FLAG2_OWN_SPEED) {
        clearSpeedRate();
    }
    if (m_pObj && (m_pObj->m_ModelFlag & cObj::MODEL_RELEASED)) {
        m_DetachCnt = 0;
        kill();
    }
    if (ESP_IS_SCALED) {
        addFrameRate(&m_FrameCnt);
    } else {
        m_FrameCnt += 1.0f;
    }
    if (m_EndFrame && m_FrameCnt >= m_EndFrame) {
        kill();
        return;
    }
    if (m_Timer >= m_StartFrame) {
        m_Radius += m_RadiusSpeed;
        m_RadiusSpeed += m_RadiusAccel;
        m_RadiusSpeed *= m_RadiusKeep;
        stepSpeed();
        leaveParent();
        stepRot();
        stepPos();
        if (m_pParts) {
            cMatrix parts;
            cMatrix mtx;
            MtxCopy(mtx, getWorldMatrix());
            MtxCopy(parts, m_pParts->m_Mtx);
            cVec scale;
            MtxGetScaleVec(scale, parts);
            scale.x = 1.0f / scale.x;
            scale.y = 1.0f / scale.y;
            scale.z = 1.0f / scale.z;
            cMatrix inv;
            MtxInitScaleVec(inv, scale);
            MtxMultiply(parts, parts, inv);
            MtxMultiply(mtx, parts, mtx);
            setWorldMatrix(mtx);
        }
    }
    if (m_Flag & FLAG_END) {
        if (getChildNum() == 0) {
            leave(getParent());
            PushEmitter(this);
        }
        return;
    }
    if (ESP_IS_SCALED) {
        addFrameRate(&m_Timer);
    } else {
        m_Timer += 1.0f;
    }
    int num = getMakeNum();
    cMatrix center;
    MtxCopy(center, getWorldMatrix());
    cVec rot(0.0f, 0.0f, 0.0f);
    f32 step = PI * 2.0f / num;
    if (m_pEst->m_Emitter.m_EndScale != 0.0f && m_LastFrame != m_StartFrame) {
        f32 rate = m_Timer / (m_LastFrame - m_StartFrame);
        m_Scale = (1.0f - rate) + m_pEst->m_Emitter.m_EndScale * rate;
    } else {
        m_Scale = 1.0f;
    }
    cVec trans(0.0f, 0.0f, 0.0f);
    if (m_Axis == AXIS_Z) {
        trans.z = m_Radius;
    } else if (m_Axis == AXIS_X) {
        trans.x = m_Radius;
    } else if (m_Axis == AXIS_Y) {
        trans.y = m_Radius;
    }
    while (num-- > 0) {
        setWorldMatrix(center);
        cMatrix rotMtx;
        cMatrix transMtx;
        cMatrix mtx;
        MtxCopy(mtx, getWorldMatrix());
        MtxInitRotVec(rotMtx, rot, 0);
        MtxInitTransVec(transMtx, trans);
        MtxMultiply(rotMtx, rotMtx, transMtx);
        MtxMultiply(mtx, mtx, rotMtx);
        setWorldMatrix(mtx);
        cMatrix world;
        MtxCopy(world, getWorldMatrix());
        if (m_Axis == AXIS_Z) {
            rot.y += step;
            rot.y = Adjust_theta(rot.y);
        } else if (m_Axis == AXIS_X) {
            rot.z += step;
            rot.z = Adjust_theta(rot.z);
        } else if (m_Axis == AXIS_Y) {
            rot.x += step;
            rot.x = Adjust_theta(rot.x);
        }
        espBase *pEsp = (espBase *)PullEsp((eEspId)m_pEst->m_EspId);
        if (pEsp) {
            f32 scale = m_Param.m_SizeRate;
            m_Param.m_SizeRate *= m_Scale;
            initEsp(pEsp);
            m_Param.m_SizeRate = scale;
            if (pEsp->setup(&m_Param) == 0) {
                pEsp->kill();
            }
            int partsNo = m_pEst->m_PartsNo;
            if (pEsp->m_DetachFrame == 0 || partsNo == EST_DATA::PARTS_OBJ) {
                pEsp->leaveParent();
            } else {
                pEsp->detach();
            }
        }
    }
    setWorldMatrix(center);
}

void espEmitter02::stepRot() {
    cVec rot = getLocalRotation();
    m_RotSpeedX *= m_pEst->m_Emitter.m_RotKeepStart;
    m_RotSpeedY *= m_pEst->m_Emitter.m_RotKeepStart;
    m_RotSpeedZ *= m_pEst->m_Emitter.m_RotKeepStart;
    m_RotSpeedX = Adjust_theta(m_RotSpeedX + m_pEst->m_Emitter.m_RotKeep[0] * 0.001f);
    m_RotSpeedY = Adjust_theta(m_RotSpeedY + m_pEst->m_Emitter.m_RotKeep[1] * 0.001f);
    m_RotSpeedZ = Adjust_theta(m_RotSpeedZ + m_pEst->m_Emitter.m_RotKeep[2] * 0.001f);
    cVec speed(m_RotSpeedX, m_RotSpeedY, m_RotSpeedZ);
    capVu0AddVectorXYZ(rot, rot, speed);
    Adjust_theta_vec(rot);
    setLocalRotation(rot);
}

void espEmitter02::stepPos() {
}

void espEmitter02::stepSpeed() {
    cVec speed(m_SpeedX, m_SpeedY, m_SpeedZ);
    cVec pos;
    pos = getLocalTranslation();
    if (m_SpeedKeep != 0.0f) {
        sceVu0ScaleVectorXYZ(speed, speed, m_SpeedKeep);
    }
    cVec accel;
    sceVu0Normalize(accel, speed);
    sceVu0ScaleVectorXYZ(accel, accel, m_Accel);
    capVu0AddVectorXYZ(speed, speed, accel);
    speed.y -= m_Gravity;
    pos += speed;
    m_SpeedX = speed.x;
    m_SpeedY = speed.y;
    m_SpeedZ = speed.z;
    setLocalTranslation(pos);
}

void espEmitter02::leaveParent() {
    if (m_pParts && m_DetachCnt >= 0) {
        m_DetachCnt -= 2;
        if (m_DetachCnt <= 0) {
            m_DetachCnt = 0;
            cMatrix mtx;
            MtxCopy(mtx, getWorldMatrix());
            if (m_pParts) {
                cMatrix parts;
                MtxCopy(parts, m_pParts->m_Mtx);
                MtxMultiply(mtx, parts, mtx);
                setWorldMatrix(mtx);
            }
            cVec scale = getWorldScale();
            cVec rot;
            MtxGetRotVec(rot, mtx, 0);
            cVec trans = getWorldTranslation();
            setLocalScale(scale);
            setLocalRotation(rot);
            setLocalTranslation(trans);
            cVec speed(m_SpeedX, m_SpeedY, m_SpeedZ);
            MtxSetTrans(mtx, cVec());
            sceVu0ApplyMatrix(speed, mtx, speed);
            m_SpeedX = speed.x;
            m_SpeedY = speed.y;
            m_SpeedZ = speed.z;
            setParent(0);
            m_pParts = 0;
        }
    }
}

int espEmitter02::setup() {
    m_Radius = m_pEst->m_Emitter.m_Radius;
    m_RadiusSpeed = m_pEst->m_Emitter.m_RadiusSpeed;
    m_RadiusAccel = m_pEst->m_Emitter.m_RadiusAccel;
    m_RadiusKeep = 1.0f - m_pEst->m_Emitter.m_RadiusLoss;
    m_Axis = m_pEst->m_Emitter.m_CircleAxis;
    return 1;
}

int espEmitter03::setup() {
    if (m_pObj) {
        m_Rno0 = m_pObj->m_Rno0;
        m_Rno1 = m_pObj->m_Rno1;
        m_Rno2 = m_pObj->m_Rno2;
        m_Rno3 = m_pObj->m_Rno3;
        return espEmitter::setup();
    }
    return 0;
}

void espEmitter03::Move() {
    bool isSame = true;
    if (isRno0(m_pObj, 0) && m_pObj->m_Rno0 != m_Rno0) {
        isSame = false;
    }
    if (isRno0(m_pObj, 1) && m_pObj->m_Rno1 != m_Rno1) {
        isSame = false;
    }
    if (isRno0(m_pObj, 2) && m_pObj->m_Rno2 != m_Rno2) {
        isSame = false;
    }
    if (isRno0(m_pObj, 3) && m_pObj->m_Rno3 != m_Rno3) {
        isSame = false;
    }
    if (!isSame) {
        kill();
    }
    espEmitter::Move();
}
