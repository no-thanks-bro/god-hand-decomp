/* The motions of the models, and rotations as four numbers. */
#include <new>
#include "Quaternion.h"
#include "IK.h"
#include "Sys.h"
#include "bit.h"
#include "cGameObj.h"
#include "cObjBase.h"
#include "float.h"
#include "fpu.h"
#include "libvu0.h"
#include "math.h"
#include "memory.h"
#include "motion.h"
#include "motion_math.h"
#include "mtx.h"
#include "range.h"
#include "seqData.h"
#include "turn.h"

/* How the keys of a track are kept. A key has the number of the frame, the value and how fast the value changes in front of and behind it.
   GUESS: the names of these types and of their members */
struct TRACK_KEY8 {
    u8 m_Frame; /* since the key before */
    u8 m_Value;
    u8 m_SpeedIn;
    u8 m_SpeedOut;
};
struct TRACK_KEY8_HEAD {
    u16 m_Base; /* 0x0 all of them numbers of 16 bits, see F16toF32 */
    u16 m_Scale;
    u16 m_SpeedInBase;
    u16 m_SpeedInScale;
    u16 m_SpeedOutBase;
    u16 m_SpeedOutScale;
    TRACK_KEY8 m_Key[1];
};
struct TRACK_KEY16 {
    u16 m_Frame;
    u16 m_Value;
    u16 m_SpeedIn;
    u16 m_SpeedOut;
};
struct TRACK_KEY16_HEAD {
    f32 m_Base;
    f32 m_Scale;
    f32 m_SpeedInBase;
    f32 m_SpeedInScale;
    f32 m_SpeedOutBase;
    f32 m_SpeedOutScale;
    TRACK_KEY16 m_Key[1];
};
struct TRACK_KEY_FLOAT {
    u16 m_Frame;
    f32 m_Value;
    f32 m_SpeedIn;
    f32 m_SpeedOut;
};
/* a value for each frame */
struct TRACK_FRAME16 {
    f32 m_Base;
    f32 m_Scale;
    /* behind it u16 for each frame */
};

enum { /* MOTION_TRACK::m_Type */
    TRACK_CONST = 0,
    TRACK_KEY_8 = 1,
    TRACK_KEY_16 = 3,
    TRACK_FRAME_16 = 4,
    TRACK_KEY_F = 5
};

enum { /* MOTION_TRACK::m_No of a part; of the motion itself: rotation and position the other way round */
    TRACK_POS_X, TRACK_POS_Y, TRACK_POS_Z,
    TRACK_ROT_X, TRACK_ROT_Y, TRACK_ROT_Z,
    TRACK_SCALE_X, TRACK_SCALE_Y, TRACK_SCALE_Z
};
enum { /* MOTION_TRACK::m_No of the motion itself, m_PartsNo -1 */
    TRACK_MOVE_X, TRACK_MOVE_Y, TRACK_MOVE_Z,
    TRACK_TURN_X, TRACK_TURN_Y, TRACK_TURN_Z,
    TRACK_SIZE_X, TRACK_SIZE_Y, TRACK_SIZE_Z
};


void resetMotionPose(cObjBase *pObj);
void calcMotion(cObjBase *pObj);
void initMotionCurves(cObjBase *pObj);
void clearMotionCurve(MOTION_CURVE *pCurve);
void initMotionCurve(MOTION_CURVE *pCurve, void *pMotion, MOTION_TRACK *pTrack);
f32 getMotionCurve(MOTION_CURVE *pCurve, void *pMotion, MOTION_TRACK *pTrack, f32 frame);
void readMotionCurveKeys(MOTION_CURVE *pCurve);

/* t: 0 to 1; from the key behind a value to the next one */
inline f32 hermite(f32 t, const f32 &from, const f32 &to, const f32 &fromSpeed, const f32 &toSpeed) {
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    return from * (2.0f * t3 - 3.0f * t2 + 1.0f) + to * (-(2.0f * t3) + 3.0f * t2) + fromSpeed * (t3 - t2 - t2 + t) + toSpeed * (t3 - t2);
}

inline f32 hermiteTrack(f32 t, f32 from, f32 to, f32 fromSpeed, f32 toSpeed) {
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    f32 rate = t3 - t2 - t2 + t; /* of fromSpeed */
    return (2.0f * t3 - 3.0f * t2) * from + from + to * (-(2.0f * t3) + 3.0f * t2) + fromSpeed * rate + toSpeed * (t3 - t2);
}

/* a time that is counted in frames of 1/30 second, in frames of the game. GUESS: the name */
inline f32 getFrameNum(f32 time) {
    if (Sys.m_FrameRate == 1) {
        time *= 2.0f;
    }
    return time;
}

int setMotionInfo(cObjBase *pObj, u32 data, u32 seq, u32 blend, f32 speed, f32 frame, u16 mode) {
    MOTION_DATA *pMotion = (MOTION_DATA *)data;
    pObj->m_pMotionData = pMotion;
    if (mode & cObjBase::MOTION_BACK) {
        pObj->m_MotionFrame = (pMotion->m_FrameNum - 1) - frame;
    } else {
        pObj->m_MotionFrame = frame;
    }
    pObj->m_MotionMode = mode;
    pObj->m_SeqSpeed = 1.0f;
    pObj->m_MotionStep = speed;
    if (mode & cObjBase::MOTION_BACK) {
        pObj->m_MotionStep = -speed;
    }
    f32 time = getFrameNum(blend);
    pObj->m_MotionEndCnt = 0;
    pObj->m_MotionBlend = pObj->m_MotionBlendMax = time;
    if (isSeqData((SEQ_DATA_HEADER_1 *)seq)) {
        pObj->m_pSeq = (SEQ_DATA_HEADER_1 *)seq;
    } else {
        pObj->m_pSeq = 0;
    }
    pObj->m_MotionPos.x = 0.0f;
    pObj->m_MotionPos.y = 0.0f;
    pObj->m_MotionPos.z = 0.0f;
    pObj->m_MotionPosOld = pObj->m_MotionPos;
    pObj->m_MotionPosDiff = pObj->m_MotionPos - pObj->m_MotionPosOld;
    pObj->m_MotionRot.x = 0.0f;
    pObj->m_MotionRot.y = 0.0f;
    pObj->m_MotionRot.z = 0.0f;
    pObj->m_MotionRotOld = pObj->m_MotionRot;
    pObj->m_MotionRotDiff = (const f32 *)(pObj->m_MotionRot - pObj->m_MotionRotOld);
    if (blend == 0) {
        pObj->m_BlendRate = 0.0f;
        resetMotionPose(pObj);
    } else {
        int num = pObj->m_PartsNum;
        for (int i = 0; i < num; i++) {
            cParts *pParts = pObj->getParts(i);
            bool turned = false;
            for (cParts *p = pParts; p; p = p->m_pParentParts) {
                turned = isFlag(p->m_PartsFlag, 1 << cParts::PARTS_TURN_Y);
                if (turned) {
                    break;
                }
            }
            if (turned) {
                bitOff(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
                pParts->calcWorldMtx(pObj->m_ModelFlag);
                bitOn(pParts->m_PartsFlag, cParts::PARTS_TURN_Y);
            }
            cMatrix inv;
            MtxInverse(inv, pParts->m_pParentParts->m_Mtx);
            sceVu0MulMatrix(pParts->m_BlendMtx, inv, pParts->m_Mtx);
        }
        pObj->m_BlendRate = 1.0f;
        resetMotionPose(pObj);
    }
    int mirror = (pObj->m_MotionMode >> 1) & 1;
    if (!pObj->m_pMotionData || memcmp(pObj->m_pMotionData, "mtb3", 4) != 0) {
        return 0;
    }
    initMotionCurves(pObj);
    if (speed <= frame) {
        MOTION_DATA *pNow = (MOTION_DATA *)pObj->m_pMotionData;
        MOTION_TRACK *pTrack = pNow->m_Track;
        frame -= speed;
        pObj->m_MotionPos.x = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_MOVE_X ? getMotionCurve(&pObj->m_RotCurve[0], pNow, pTrack++, frame) : 0.0f;
        pObj->m_MotionPos.y = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_MOVE_Y ? getMotionCurve(&pObj->m_RotCurve[1], pNow, pTrack++, frame) : 0.0f;
        pObj->m_MotionPos.z = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_MOVE_Z ? getMotionCurve(&pObj->m_RotCurve[2], pNow, pTrack++, frame) : 0.0f;
        if (mirror) {
            pObj->m_MotionPos.x = -pObj->m_MotionPos.x;
        }
        pObj->m_MotionRot.x = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_TURN_X ? MotionTrackFunc[pTrack->m_Type](pNow, pTrack++, frame) : 0.0f;
        pObj->m_MotionRot.y = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_TURN_Y ? MotionTrackFunc[pTrack->m_Type](pNow, pTrack++, frame) : 0.0f;
        pObj->m_MotionRot.z = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_TURN_Z ? MotionTrackFunc[pTrack->m_Type](pNow, pTrack++, frame) : 0.0f;
        pObj->m_MotionScale.x = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_SIZE_X ? MotionTrackFunc[pTrack->m_Type](pNow, pTrack++, frame) : 1.0f;
        pObj->m_MotionScale.y = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_SIZE_Y ? MotionTrackFunc[pTrack->m_Type](pNow, pTrack++, frame) : 1.0f;
        pObj->m_MotionScale.z = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_SIZE_Z ? MotionTrackFunc[pTrack->m_Type](pNow, pTrack, frame) : 1.0f;
    }
    if (mode & cObjBase::MOTION_NO_START_MOVE) {
        pObj->m_MotionPosOld = pObj->m_MotionPos;
    }
    pObj->m_IK.setMotion(pObj, (MOTION_DATA *)pObj->m_pMotionData);
    return 1;
}

int moveMotion(cObjBase *pObj) {
    if (!pObj->m_pMotionData) {
        return 0;
    }
    if (memcmp(pObj->m_pMotionData, "mtb3", 4) != 0) {
        return 1;
    }
    Motion_seq_ctr(pObj, pObj->m_pSeq);
    f32 rate = Sys.m_SpeedRate;
    if (Sys.m_FrameRate == 1) {
        rate *= 0.5f;
    }
    f32 step = pObj->m_MotionStep * pObj->m_SeqSpeed * rate;
    if (pObj->m_MotionMode & cObjBase::MOTION_PARTS_MOVE) {
        if (pObj->m_MotionBlend > 0.0f) {
            cParts *pParts = pObj->getParts(0);
            if (pParts) {
                VecSub(*pParts->m_pLocalPos, *pParts->m_pLocalPos, pObj->m_MotionPos);
            }
            pObj->m_MotionPos.set(0.0f, 0.0f, 0.0f);
        }
    }
    f32 time = pObj->m_MotionBlend - step;
    if (time < 0.0f) {
        time = 0.0f;
    }
    pObj->m_MotionBlend = time;
    if (time > 0.0f) {
        f32 blend = time / pObj->m_MotionBlendMax;
        calcMotion(pObj);
        pObj->m_BlendRate = blend;
    } else {
        calcMotion(pObj);
        pObj->m_BlendRate = 0.0f;
    }
    if (pObj->m_MotionMode & cObjBase::MOTION_PARTS_MOVE) {
        cParts *pParts = pObj->getParts(0);
        if (pParts) {
            VecAdd(*pParts->m_pLocalPos, *pParts->m_pLocalPos, pObj->m_MotionPos);
        }
        pObj->m_MotionPos.set(0.0f, 0.0f, 0.0f);
    }
    cVec rot(*(cVec *)&pObj->m_MotionRot);
    rot.y = -rot.y;
    pObj->m_MotionPosDiff = pObj->m_MotionPos - pObj->m_MotionPosOld;
    pObj->m_MotionPosOld = pObj->m_MotionPos;
    VecRotVec(pObj->m_MotionPosDiff, pObj->m_MotionPosDiff, rot, 0);
    pObj->m_MotionRotDiff = (const f32 *)(pObj->m_MotionRot - pObj->m_MotionRotOld);
    Adjust_theta_vec(pObj->m_MotionRotDiff);
    pObj->m_MotionRotOld = pObj->m_MotionRot;
    pObj->m_MotionScaleDiff = pObj->m_MotionScale - pObj->m_MotionScaleOld;
    pObj->m_MotionScaleOld = pObj->m_MotionScale;
    if (!(pObj->m_MotionMode & cObjBase::MOTION_STOP)) {
        pObj->m_MotionFrame += step;
        if (step == 1.0f) {
            pObj->m_MotionFrame = (int)(pObj->m_MotionFrame + 0.0001f);
        }
    }
    MOTION_DATA *pMotion = (MOTION_DATA *)pObj->m_pMotionData;
    if (pObj->m_MotionMode & cObjBase::MOTION_BACK) {
        if (!(!(pObj->m_MotionMode & cObjBase::MOTION_STOP) ? pObj->m_MotionFrame <= 0.0f : pObj->m_MotionFrame < 0.0f)) {
            return 0;
        }
        if ((pMotion->m_Flag & 1) && !(pObj->m_MotionMode & cObjBase::MOTION_NO_LOOP)) {
            pObj->m_MotionFrame = (pMotion->m_FrameNum - 1) - pObj->m_SeqSpeed * rate;
            pObj->m_MotionPosOld.x = 0.0f;
            pObj->m_MotionPosOld.y = 0.0f;
            pObj->m_MotionPosOld.z = 0.0f;
            pObj->m_MotionRotOld.x = 0.0f;
            pObj->m_MotionRotOld.y = 0.0f;
            pObj->m_MotionRotOld.z = 0.0f;
        } else {
            pObj->m_MotionFrame = 0.0f;
        }
    } else {
        if (!(pObj->m_MotionMode & cObjBase::MOTION_STOP)) {
            if (pObj->m_MotionFrame <= pMotion->m_FrameNum - 1) {
                return 0;
            }
        } else {
            if (!(pObj->m_MotionFrame > pMotion->m_FrameNum - 1)) {
                return 0;
            }
        }
        if ((pMotion->m_Flag & 1) && !(pObj->m_MotionMode & cObjBase::MOTION_NO_LOOP)) {
            pObj->m_MotionFrame = clampTo(0.0f, pObj->m_MotionFrame - (pMotion->m_FrameNum - 1), pMotion->m_FrameNum - 1.0f);
            pObj->m_MotionPosOld.x = 0.0f;
            pObj->m_MotionPosOld.y = 0.0f;
            pObj->m_MotionPosOld.z = 0.0f;
            pObj->m_MotionRotOld.x = 0.0f;
            pObj->m_MotionRotOld.y = 0.0f;
            pObj->m_MotionRotOld.z = 0.0f;
        } else {
            pObj->m_MotionFrame = pMotion->m_FrameNum - 1.0f;
        }
    }
    if (pObj->m_MotionEndCnt < 0xFF) {
        pObj->m_MotionEndCnt++;
    }
    return 1;
}

/* all parts as the file of the model has them */
void resetMotionPose(cObjBase *pObj) {
    if (pObj->m_pNext) {
        cModelData data(pObj->m_pScrHeader->getMesh(0));
        int no = 0;
        for (cParts *pParts = pObj->m_pNext; pParts; pParts = pParts->m_pNext, no++) {
            if (pParts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION)) {
                continue;
            }
            const JOINT *pJoint = data.getJoint(no);
            if (!(pParts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION_POS))) {
                pParts->m_JointPos.set(pJoint->m_Pos[0], pJoint->m_Pos[1], pJoint->m_Pos[2]);
                *pParts->m_pLocalPos = pParts->m_JointPos;
            }
            if (!isFlag(pParts->m_PartsFlag, 1 << cParts::PARTS_NO_MOTION_ROT)) {
                pParts->m_Rot.x = pParts->m_Rot.y = pParts->m_Rot.z = 0.0f;
            }
            if (!(pParts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION_SCALE))) {
                pParts->m_Scale.x = pParts->m_Scale.y = pParts->m_Scale.z = 1.0f;
            }
        }
    }
}

void SetMotionStep(cObjBase *pObj, f32 step) {
    if (pObj->m_MotionMode & cObjBase::MOTION_BACK) {
        step = -step;
    }
    pObj->m_MotionStep = step;
}

int changeMotion(cObjBase *pObj, u32 data, u32 seq, u32 blend, f32 speed, f32 frame, u16 mode) {
    if ((u32)pObj->m_pMotionData != data || (u32)pObj->m_pSeq != seq || pObj->m_SeqSpeed != (mode & cObjBase::MOTION_BACK ? -speed : speed)) {
        setMotionInfo(pObj, data, seq, blend, speed, frame, mode);
    }
    return moveMotion(pObj);
}

/* the way of the motion and the pose of all parts in the frame m_MotionFrame */
void calcMotion(cObjBase *pObj) {
    MOTION_DATA *pMotion = (MOTION_DATA *)pObj->m_pMotionData;
    MOTION_TRACK *pTrack = pMotion->m_Track;
    f32 frame = pObj->m_MotionFrame;
    int mirror = (pObj->m_MotionMode >> 1) & 1;
    pObj->m_MotionPos.x = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_MOVE_X ? getMotionCurve(&pObj->m_RotCurve[0], pMotion, pTrack++, frame) : 0.0f;
    if (mirror) {
        pObj->m_MotionPos.x = -pObj->m_MotionPos.x;
    }
    pObj->m_MotionPos.y = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_MOVE_Y ? getMotionCurve(&pObj->m_RotCurve[1], pMotion, pTrack++, frame) : 0.0f;
    pObj->m_MotionPos.z = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_MOVE_Z ? getMotionCurve(&pObj->m_RotCurve[2], pMotion, pTrack++, frame) : 0.0f;
    pObj->m_MotionRot.x = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_TURN_X ? MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, frame) : 0.0f;
    pObj->m_MotionRot.y = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_TURN_Y ? MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, frame) : 0.0f;
    pObj->m_MotionRot.z = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_TURN_Z ? MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, frame) : 0.0f;
    Adjust_theta_vec(pObj->m_MotionRot);
    if (mirror) {
        pObj->m_MotionRot.y = -pObj->m_MotionRot.y;
        pObj->m_MotionRot.z = -pObj->m_MotionRot.z;
    }
    pObj->m_MotionScale.x = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_SIZE_X ? MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, frame) : 1.0f;
    pObj->m_MotionScale.y = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_SIZE_Y ? MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, frame) : 1.0f;
    pObj->m_MotionScale.z = pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_SIZE_Z ? MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, frame) : 1.0f;

    int num = pObj->m_PartsNum;
    for (int i = 0; i < num; i++) {
        cParts *pOwn = pObj->getParts(i);
        cParts *pParts = pOwn;
        if (pParts->m_PartsFlag & (1 << cParts::PARTS_IK)) {
            pParts->m_PartsFlag |= 1 << cParts::PARTS_IK_ON;
        }
        if (pParts->m_PartsFlag & (1 << cParts::PARTS_RESET_ROT)) {
            pParts->m_PartsFlag |= 1 << cParts::PARTS_IK_LOCAL;
        }
        int swap = 0;
        if (mirror && pParts->m_pLinked) {
            swap = isFlagClear(pParts->m_PartsFlag, 1 << cParts::PARTS_NO_MIRROR);
        }
        int turn = 0;
        if (mirror && pOwn->m_pLinked && isFlagClear(pOwn->m_PartsFlag, 1 << cParts::PARTS_NO_MIRROR) && isFlagClear(pOwn->m_PartsFlag, 1 << cParts::PARTS_CAMERA_TARGET)) {
            turn = isFlagClear(pOwn->m_PartsFlag, 1 << cParts::PARTS_CAMERA_EYE);
        }
        if (swap) {
            pParts = pOwn->m_pLinked;
        }
        bitOff(pParts->m_PartsFlag, cParts::PARTS_MOVED);
        if (pParts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION)) {
            while (pTrack->m_PartsNo == i) {
                pTrack++;
            }
            continue;
        }
        if (!(pParts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION_POS))) {
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_POS_X) {
                f32 x = MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, frame);
                cVec *pos = pParts->m_pLocalPos;
                pos->x = x;
                if (swap) {
                    pos->x = -x;
                }
                pParts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (pObj->m_BlendRate > 0.0f && !(pParts->m_PartsFlag & (1 << cParts::PARTS_NO_BLEND))) {
                pParts->m_pLocalPos->x = pParts->m_JointPos.x;
            }
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_POS_Y) {
                pParts->m_pLocalPos->y = MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, frame);
                pParts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (pObj->m_BlendRate > 0.0f && !(pParts->m_PartsFlag & (1 << cParts::PARTS_NO_BLEND))) {
                pParts->m_pLocalPos->y = pParts->m_JointPos.y;
            }
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_POS_Z) {
                pParts->m_pLocalPos->z = MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, frame);
                pParts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (pObj->m_BlendRate > 0.0f && !(pParts->m_PartsFlag & (1 << cParts::PARTS_NO_BLEND))) {
                pParts->m_pLocalPos->z = pParts->m_JointPos.z;
            }
        } else {
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_POS_X) {
                pTrack++;
            }
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_POS_Y) {
                pTrack++;
            }
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_POS_Z) {
                pTrack++;
            }
        }
        if (!isFlag(pParts->m_PartsFlag, 1 << cParts::PARTS_NO_MOTION_ROT)) {
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_ROT_X) {
                pParts->m_Rot.x = getMotionCurve(&pParts->m_RotCurve[0], pMotion, pTrack++, frame);
                pParts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (isFlag(pParts->m_PartsFlag, 1 << cParts::PARTS_RESET_ROT)) {
                pParts->m_Rot.x = 0.0f;
            }
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_ROT_Y) {
                pParts->m_Rot.y = getMotionCurve(&pParts->m_RotCurve[1], pMotion, pTrack++, frame);
                if (turn) {
                    pParts->m_Rot.y = -pParts->m_Rot.y;
                }
                pParts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (isFlag(pParts->m_PartsFlag, 1 << cParts::PARTS_RESET_ROT)) {
                pParts->m_Rot.y = 0.0f;
            }
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_ROT_Z) {
                pParts->m_Rot.z = getMotionCurve(&pParts->m_RotCurve[2], pMotion, pTrack++, frame);
                if (turn) {
                    pParts->m_Rot.z = -pParts->m_Rot.z;
                }
                pParts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (isFlag(pParts->m_PartsFlag, 1 << cParts::PARTS_RESET_ROT)) {
                pParts->m_Rot.z = 0.0f;
            }
        } else {
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_ROT_X) {
                pTrack++;
            }
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_ROT_Y) {
                pTrack++;
            }
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_ROT_Z) {
                pTrack++;
            }
        }
        if (!(pParts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION_SCALE))) {
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_SCALE_X) {
                pParts->m_Scale.x = MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, frame);
                pParts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            }
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_SCALE_Y) {
                pParts->m_Scale.y = MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, frame);
                pParts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            }
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_SCALE_Z) {
                pParts->m_Scale.z = MotionTrackFunc[pTrack->m_Type](pMotion, pTrack++, frame);
                pParts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            }
        } else {
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_SCALE_X) {
                pTrack++;
            }
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_SCALE_Y) {
                pTrack++;
            }
            if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_SCALE_Z) {
                pTrack++;
            }
        }
    }
}

f32 getTrackConst(void *pMotion, MOTION_TRACK *pTrack, f32 frame) {
    return pTrack->m_Value;
}

/* FAKE: the goto. Two loops that end at their first key behind the frame give another code with break */
f32 getTrackKey8(void *pMotion, MOTION_TRACK *pTrack, f32 frame) {
    TRACK_KEY8_HEAD *pHead = (TRACK_KEY8_HEAD *)((u8 *)pMotion + pTrack->m_Offset);
    TRACK_KEY8 *pKey = pHead->m_Key;
    f32 base = unpackF16(pHead->m_Base);
    f32 scale = unpackF16(pHead->m_Scale);
    u32 num = pTrack->m_KeyNum;
    f32 now = 0.0f;
    f32 from;
    u32 i;
    u32 no;
    u32 next;
    for (i = 0; i < num; i++) {
        now += pKey[i].m_Frame;
        if (now == frame) {
            return pKey[i].m_Value * scale + base;
        }
        if (!(now < frame)) {
            from = now - pKey[i].m_Frame;
            no = i - 1;
            goto found;
        }
    }
    return pKey[num - 1].m_Value * scale + base;
found:
    now = from;
    for (i = no + 1; i < num; i++) {
        now += pKey[i].m_Frame;
        if (now == frame) {
            return pKey[i].m_Value * scale + base;
        }
        if (!(now < frame)) {
            next = i;
            goto between;
        }
    }
    return pKey[no].m_Value * scale + base;
between:
    F32X4 half;
    F32X4 speed;
    speed.bits[0] = pHead->m_SpeedInBase;
    speed.bits[1] = pHead->m_SpeedInScale;
    speed.bits[2] = pHead->m_SpeedOutBase;
    speed.bits[3] = pHead->m_SpeedOutScale;
    half = speed;
    unpackF16x4(speed, half);
    f32 inBase = speed.f[0];
    f32 inScale = speed.f[1];
    f32 outBase = speed.f[2];
    f32 outScale = speed.f[3];
    f32 t = (frame - from) / (now - from);
    f32 valueFrom = pKey[no].m_Value * scale + base;
    f32 valueTo = pKey[next].m_Value * scale + base;
    f32 speedIn = pKey[next].m_SpeedIn * inScale + inBase;
    f32 speedOut = pKey[no].m_SpeedOut * outScale + outBase;
    return hermiteTrack(t, valueFrom, valueTo, speedOut, speedIn);
}

f32 getTrackNone2(void *pMotion, MOTION_TRACK *pTrack, f32 frame) {
    return 0.0f;
}

/* FAKE: goto; with break the test for the end of the keys stands behind the loop a second time */
f32 getTrackKey16(void *pMotion, MOTION_TRACK *pTrack, f32 frame) {
    TRACK_KEY16_HEAD *pHead = (TRACK_KEY16_HEAD *)((u8 *)pMotion + pTrack->m_Offset);
    TRACK_KEY16 *pKey = pHead->m_Key;
    f32 base = pHead->m_Base;
    f32 scale = pHead->m_Scale;
    u32 num = pTrack->m_KeyNum;
    u32 i;
    u32 no;
    u32 next;
    for (i = 0; i < num; i++) {
        f32 now = pKey[i].m_Frame;
        if (now == frame) {
            return pKey[i].m_Value * scale + base;
        }
        if (!(now < frame)) {
            no = i - 1;
            goto found;
        }
    }
    return pKey[num - 1].m_Value * scale + base;
found:
    for (i = no + 1; i < num; i++) {
        f32 now = pKey[i].m_Frame;
        if (now == frame) {
            return pKey[i].m_Value * scale + base;
        }
        if (!(now < frame)) {
            next = i;
            goto between;
        }
    }
    return pKey[no].m_Value * scale + base;
between:
    f32 from = pKey[no].m_Frame;
    f32 to = pKey[next].m_Frame;
    f32 inBase = pHead->m_SpeedInBase;
    f32 inScale = pHead->m_SpeedInScale;
    f32 outBase = pHead->m_SpeedOutBase;
    f32 outScale = pHead->m_SpeedOutScale;
    f32 t = (frame - from) / (to - from);
    return hermiteTrack(t, pKey[no].m_Value * scale + base, pKey[next].m_Value * scale + base, pKey[no].m_SpeedOut * outScale + outBase, pKey[next].m_SpeedIn * inScale + inBase);
}

f32 getTrackFrame16(void *pMotion, MOTION_TRACK *pTrack, f32 frame) {
    int no = (int)frame;
    int num = ((MOTION_DATA *)pMotion)->m_FrameNum;
    TRACK_FRAME16 *pHead = (TRACK_FRAME16 *)((u8 *)pMotion + pTrack->m_Offset);
    u16 *value = (u16 *)(pHead + 1);
    if (no >= num - 1) {
        return value[num - 1] * pHead->m_Scale + pHead->m_Base;
    }
    f32 rate = frame - no;
    f32 now = value[no] * pHead->m_Scale + pHead->m_Base;
    f32 next = value[no + 1] * pHead->m_Scale + pHead->m_Base;
    if (pTrack->m_No == TRACK_ROT_X || pTrack->m_No == TRACK_ROT_Y || pTrack->m_No == TRACK_ROT_Z) {
        return Ang_mult_late(next, now, rate);
    }
    return now * (1.0f - rate) + next * rate;
}

/* FAKE: goto; with break the test for the end of the keys stands behind the loop a second time */
f32 getTrackKeyFloat(void *pMotion, MOTION_TRACK *pTrack, f32 frame) {
    TRACK_KEY_FLOAT *pKey = (TRACK_KEY_FLOAT *)((u8 *)pMotion + pTrack->m_Offset);
    u32 num = pTrack->m_KeyNum;
    u32 i;
    u32 no;
    u32 next;
    for (i = 0; i < num; i++) {
        f32 now = pKey[i].m_Frame;
        if (now == frame) {
            return pKey[i].m_Value;
        }
        if (!(now < frame)) {
            no = i - 1;
            goto found;
        }
    }
    return pKey[num - 1].m_Value;
found:
    for (i = no + 1; i < num; i++) {
        f32 now = pKey[i].m_Frame;
        if (now == frame) {
            return pKey[i].m_Value;
        }
        if (!(now < frame)) {
            next = i;
            goto between;
        }
    }
    return pKey[no].m_Value;
between:
    f32 from = pKey[no].m_Frame;
    f32 to = pKey[next].m_Frame;
    f32 t = (frame - from) / (to - from);
    return hermiteTrack(t, pKey[no].m_Value, pKey[next].m_Value, pKey[no].m_SpeedOut, pKey[next].m_SpeedIn);
}

f32 getTrackNone6(void *pMotion, MOTION_TRACK *pTrack, f32 frame) {
    return 0.0f;
}

/* by MOTION_TRACK::m_Type */
f32 (*MotionTrackFunc[])(void *pMotion, MOTION_TRACK *track, f32 frame) = {
    getTrackConst,    /* TRACK_CONST */
    getTrackKey8,     /* TRACK_KEY_8 */
    getTrackNone2,
    getTrackKey16,    /* TRACK_KEY_16 */
    getTrackFrame16,  /* TRACK_FRAME_16 */
    getTrackKeyFloat, /* TRACK_KEY_F */
    getTrackNone6
};

int MotionIsHaveParam(void *pMotion, int partsNo, int no) {
    MOTION_DATA *motion = (MOTION_DATA *)pMotion;
    if (!motion) {
        return 0;
    }
    MOTION_TRACK *pTrack = motion->m_Track;
    for (u32 i = 0; i < motion->m_TrackNum; i++, pTrack++) {
        if (pTrack->m_PartsNo == partsNo && (no == -1 || pTrack->m_No == no)) {
            return 1;
        }
    }
    return 0;
}

f32 MotionGetParam(void *pMotion, int partsNo, int no, f32 frame) {
    if (pMotion) {
        MOTION_DATA *motion = (MOTION_DATA *)pMotion;
        MOTION_TRACK *pTrack = motion->m_Track;
        for (u32 i = 0; i < motion->m_TrackNum; i++, pTrack++) {
            if (pTrack->m_PartsNo == partsNo && (no == -1 || pTrack->m_No == no)) {
                return MotionTrackFunc[pTrack->m_Type](motion, pTrack, frame);
            }
        }
    }
    switch (no) {
    default:
        return 0.0f;
    case TRACK_SCALE_X:
    case TRACK_SCALE_Y:
    case TRACK_SCALE_Z:
        return 1.0f;
    }
}

void SetSeqSEBase(cObjBase *pObj, int no) {
    pObj->m_SeqSeBase = no;
}

int GetSeqSEBase(cObjBase *pObj) {
    return pObj->m_SeqSeBase;
}

void initMotionCurves(cObjBase *pObj) {
    MOTION_DATA *pMotion = (MOTION_DATA *)pObj->m_pMotionData;
    MOTION_TRACK *pTrack = pMotion->m_Track;
    int mirror = (pObj->m_MotionMode >> 1) & 1;
    if (pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_MOVE_X) {
        initMotionCurve(&pObj->m_RotCurve[0], pMotion, pTrack++);
    } else {
        clearMotionCurve(&pObj->m_RotCurve[0]);
    }
    if (pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_MOVE_Y) {
        initMotionCurve(&pObj->m_RotCurve[1], pMotion, pTrack++);
    } else {
        clearMotionCurve(&pObj->m_RotCurve[1]);
    }
    if (pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_MOVE_Z) {
        initMotionCurve(&pObj->m_RotCurve[2], pMotion, pTrack++);
    } else {
        clearMotionCurve(&pObj->m_RotCurve[2]);
    }
    if (pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_TURN_X) {
        pTrack++;
    }
    if (pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_TURN_Y) {
        pTrack++;
    }
    if (pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_TURN_Z) {
        pTrack++;
    }
    if (pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_SIZE_X) {
        pTrack++;
    }
    if (pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_SIZE_Y) {
        pTrack++;
    }
    if (pTrack->m_PartsNo == -1 && pTrack->m_No == TRACK_SIZE_Z) {
        pTrack++;
    }
    int num = pObj->m_PartsNum;
    for (int i = 0; i < num; i++) {
        cParts *pOwn = pObj->getParts(i);
        cParts *pParts = pOwn;
        int swap = 0;
        if (mirror && pParts->m_pLinked) {
            swap = isFlagClear(pParts->m_PartsFlag, 1 << cParts::PARTS_NO_MIRROR);
        }
        if (swap) {
            pParts = pOwn->m_pLinked;
        }
        if (pParts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION)) {
            while (pTrack->m_PartsNo == i) {
                pTrack++;
            }
            continue;
        }
        if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_POS_X) {
            pTrack++;
        }
        if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_POS_Y) {
            pTrack++;
        }
        if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_POS_Z) {
            pTrack++;
        }
        if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_ROT_X) {
            initMotionCurve(&pParts->m_RotCurve[0], pMotion, pTrack++);
        } else {
            clearMotionCurve(&pParts->m_RotCurve[0]);
        }
        if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_ROT_Y) {
            initMotionCurve(&pParts->m_RotCurve[1], pMotion, pTrack++);
        } else {
            clearMotionCurve(&pParts->m_RotCurve[1]);
        }
        if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_ROT_Z) {
            initMotionCurve(&pParts->m_RotCurve[2], pMotion, pTrack++);
        } else {
            clearMotionCurve(&pParts->m_RotCurve[2]);
        }
        if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_SCALE_X) {
            pTrack++;
        }
        if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_SCALE_Y) {
            pTrack++;
        }
        if (pTrack->m_PartsNo == i && pTrack->m_No == TRACK_SCALE_Z) {
            pTrack++;
        }
    }
}

void clearMotionCurve(MOTION_CURVE *pCurve) {
    pCurve->m_pHead = 0;
    pCurve->m_pKey = 0;
    pCurve->m_FrameFrom = 0;
    pCurve->m_FrameTo = 0;
}

void initMotionCurve(MOTION_CURVE *pCurve, void *pMotion, MOTION_TRACK *pTrack) {
    pCurve->m_Type = pTrack->m_Type;
    switch (pCurve->m_Type) {
    case TRACK_KEY_8: {
        TRACK_KEY8_HEAD *pHead = (TRACK_KEY8_HEAD *)((u8 *)pMotion + pTrack->m_Offset);
        pCurve->m_pHead = pHead;
        pCurve->m_pKey = pHead->m_Key;
        if (pTrack->m_KeyNum >= 2) {
            pCurve->m_pKey = &pHead->m_Key[1];
            pCurve->m_FrameFrom = 0;
            pCurve->m_FrameTo = pHead->m_Key[1].m_Frame;
            readMotionCurveKeys(pCurve);
        } else {
            pCurve->m_Type = TRACK_CONST;
            pCurve->m_From = 0.0f;
        }
        break;
    }
    case TRACK_KEY_16: {
        TRACK_KEY16_HEAD *pHead = (TRACK_KEY16_HEAD *)((u8 *)pMotion + pTrack->m_Offset);
        pCurve->m_pHead = pHead;
        pCurve->m_pKey = pHead->m_Key;
        if (pTrack->m_KeyNum >= 2) {
            pCurve->m_pKey = &pHead->m_Key[1];
            pCurve->m_FrameFrom = 0;
            pCurve->m_FrameTo = pHead->m_Key[1].m_Frame;
            readMotionCurveKeys(pCurve);
        } else {
            pCurve->m_Type = TRACK_CONST;
            pCurve->m_From = 0.0f;
        }
        break;
    }
    case TRACK_KEY_F: {
        TRACK_KEY_FLOAT *pKey = (TRACK_KEY_FLOAT *)((u8 *)pMotion + pTrack->m_Offset);
        pCurve->m_pKey = pKey;
        if (pTrack->m_KeyNum >= 2) {
            pCurve->m_pKey = &pKey[1];
            pCurve->m_FrameFrom = 0;
            pCurve->m_FrameTo = pKey[1].m_Frame;
            readMotionCurveKeys(pCurve);
        } else {
            pCurve->m_Type = TRACK_CONST;
            pCurve->m_From = 0.0f;
        }
        break;
    }
    case TRACK_CONST:
    default:
        pCurve->m_From = pTrack->m_Value;
        break;
    }
}

f32 getMotionCurve(MOTION_CURVE *pCurve, void *pMotion, MOTION_TRACK *pTrack, f32 frame) {
    if (pCurve->m_Type == TRACK_CONST) {
        return pCurve->m_From;
    }
    bool isNew = false;
    u32 no = 0;
    if (!(frame < 0.0f)) {
        no = fpuCeil(frame);
    }
    if (frame < pCurve->m_FrameFrom) {
        initMotionCurve(pCurve, pMotion, pTrack);
    }
    switch (pCurve->m_Type) {
    case TRACK_KEY_8:
        while (pCurve->m_FrameTo < no) {
            TRACK_KEY8 *pKey = (TRACK_KEY8 *)pCurve->m_pKey;
            isNew = true;
            pCurve->m_FrameFrom = pCurve->m_FrameTo;
            pCurve->m_pKey = &pKey[1];
            pCurve->m_FrameTo += pKey[1].m_Frame;
        }
        break;
    case TRACK_KEY_16:
        while (pCurve->m_FrameTo < no) {
            TRACK_KEY16 *pKey = (TRACK_KEY16 *)pCurve->m_pKey;
            isNew = true;
            pCurve->m_pKey = &pKey[1];
            pCurve->m_FrameFrom = pCurve->m_FrameTo;
            pCurve->m_FrameTo = pKey[1].m_Frame;
        }
        break;
    case TRACK_KEY_F:
        while (pCurve->m_FrameTo < no) {
            TRACK_KEY_FLOAT *pKey = (TRACK_KEY_FLOAT *)pCurve->m_pKey;
            isNew = true;
            pCurve->m_pKey = &pKey[1];
            pCurve->m_FrameFrom = pCurve->m_FrameTo;
            pCurve->m_FrameTo = pKey[1].m_Frame;
        }
        break;
    }
    if (isNew) {
        readMotionCurveKeys(pCurve);
    }
    if (pCurve->m_FrameFrom == frame) {
        return pCurve->m_From;
    }
    if (pCurve->m_FrameTo == frame) {
        return pCurve->m_To;
    }
    switch (pCurve->m_Type) {
    case TRACK_KEY_8:
    case TRACK_KEY_16:
    case TRACK_KEY_F:
        return hermite((frame - pCurve->m_FrameFrom) / (pCurve->m_FrameTo - pCurve->m_FrameFrom), pCurve->m_From, pCurve->m_To, pCurve->m_SpeedFrom, pCurve->m_SpeedTo);
    }
    return pCurve->m_From;
}

/* the values of the two keys around the present frame */
void readMotionCurveKeys(MOTION_CURVE *pCurve) {
    switch (pCurve->m_Type) {
    case TRACK_CONST:
        break;
    case TRACK_KEY_8: {
        f32 base = unpackF16(((TRACK_KEY8_HEAD *)pCurve->m_pHead)->m_Base);
        f32 scale = unpackF16(((TRACK_KEY8_HEAD *)pCurve->m_pHead)->m_Scale);
        TRACK_KEY8_HEAD *pHead = (TRACK_KEY8_HEAD *)pCurve->m_pHead;
        F32X4 half = { { pHead->m_SpeedInBase, pHead->m_SpeedInScale, pHead->m_SpeedOutBase, pHead->m_SpeedOutScale } };
        F32X4 speed;
        unpackF16x4(speed, half);
        TRACK_KEY8 *pKey = (TRACK_KEY8 *)pCurve->m_pKey;
        TRACK_KEY8 *pBefore = pKey - 1;
        pCurve->m_To = pKey->m_Value * scale + base;
        pCurve->m_SpeedTo = pKey->m_SpeedIn * speed.f[1] + speed.f[0];
        pCurve->m_From = pBefore->m_Value * scale + base;
        pCurve->m_SpeedFrom = pBefore->m_SpeedOut * speed.f[3] + speed.f[2];
        break;
    }
    case TRACK_KEY_16: {
        TRACK_KEY16 *pKey = (TRACK_KEY16 *)pCurve->m_pKey;
        TRACK_KEY16_HEAD *pHead = (TRACK_KEY16_HEAD *)pCurve->m_pHead;
        TRACK_KEY16 *pBefore = pKey - 1;
        pCurve->m_To = pKey->m_Value * pHead->m_Scale + pHead->m_Base;
        pCurve->m_SpeedTo = pKey->m_SpeedIn * pHead->m_SpeedInScale + pHead->m_SpeedInBase;
        pCurve->m_From = pBefore->m_Value * pHead->m_Scale + pHead->m_Base;
        pCurve->m_SpeedFrom = pBefore->m_SpeedOut * pHead->m_SpeedOutScale + pHead->m_SpeedOutBase;
        break;
    }
    case TRACK_KEY_F: {
        TRACK_KEY_FLOAT *pKey = (TRACK_KEY_FLOAT *)pCurve->m_pKey;
        TRACK_KEY_FLOAT *pBefore = pKey - 1;
        pCurve->m_From = pBefore->m_Value;
        pCurve->m_To = pKey->m_Value;
        pCurve->m_SpeedFrom = pBefore->m_SpeedOut;
        pCurve->m_SpeedTo = pKey->m_SpeedIn;
        break;
    }
    }
}

void Quaternion::SetRotationAxis(const cVec &axis, f32 ang) {
    ang *= 0.5f;
    f32 s = sinf(ang);
    x = axis.x * s;
    y = axis.y * s;
    z = axis.z * s;
    w = capVu0Cos(ang);
}

void Quaternion::AddRotationAxis(const cVec &axis, f32 ang) {
    ang *= 0.5f;
    Quaternion q;
    q.x = x;
    q.y = y;
    q.z = z;
    q.w = w;
    f32 s = capVu0Sin(ang);
    f32 c = capVu0Cos(ang);
    x = (axis.y * q.z - axis.z * q.y + axis.x * q.w) * s + c * q.x;
    y = (axis.z * q.x - axis.x * q.z + axis.y * q.w) * s + c * q.y;
    z = (axis.x * q.y - axis.y * q.x + axis.z * q.w) * s + c * q.z;
    w = (axis.x * q.x + axis.y * q.y + axis.z * q.z) * -s + c * q.w;
}

void Quaternion::SetRotationMatrix(const cMatrix &mtx) {
    static const int Next[3] = {1, 2, 0};
    f32 trace = mtx.m[0][0] + mtx.m[1][1] + mtx.m[2][2];
    if (trace > 0.0f) {
        f32 s = sqrtf(trace + 1.0f);
        w = s * 0.5f;
        s = 0.5f / s;
        x = (mtx.m[1][2] - mtx.m[2][1]) * s;
        y = (mtx.m[2][0] - mtx.m[0][2]) * s;
        z = (mtx.m[0][1] - mtx.m[1][0]) * s;
    } else {
        int i = 0;
        if (mtx.m[0][0] < mtx.m[1][1]) {
            i = 1;
        }
        if (mtx.m[i][i] < mtx.m[2][2]) {
            i = 2;
        }
        int j = Next[i];
        int k = Next[j];
        f32 s = sqrtf(mtx.m[i][i] - mtx.m[j][j] - mtx.m[k][k] + 1.0f);
        v[i] = s * 0.5f;
        s = 0.5f / s;
        w = (mtx.m[j][k] - mtx.m[k][j]) * s;
        v[j] = (mtx.m[i][j] + mtx.m[j][i]) * s;
        v[k] = (mtx.m[i][k] + mtx.m[k][i]) * s;
    }
}

/* The smallest and the largest size of the four numbers. GUESS: nothing calls this function, all that is left of it in the game is what it begins with, the largest f32 and 0 */
void Quaternion::GetRange(f32 &min, f32 &max) const {
    f32 range[2] = {FLT_MAX, 0.0f};
    for (int i = 0; i < 4; i++) {
        f32 size = v[i] < 0.0f ? -v[i] : v[i];
        if (size < range[0]) {
            range[0] = size;
        }
        if (size > range[1]) {
            range[1] = size;
        }
    }
    min = range[0];
    max = range[1];
}
