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

f32 Ang_mult_late(f32 ang, f32 dest, f32 rate);
void Motion_seq_ctr(cObjBase *obj, SEQ_DATA_HEADER_1 *seq);
int isSeqData(SEQ_DATA_HEADER_1 *seq);

void resetMotionPose(cObjBase *obj);
void calcMotion(cObjBase *obj);
void initMotionCurves(cObjBase *obj);
void clearMotionCurve(MOTION_CURVE *curve);
void initMotionCurve(MOTION_CURVE *curve, void *pMotion, MOTION_TRACK *track);
f32 getMotionCurve(MOTION_CURVE *curve, void *pMotion, MOTION_TRACK *track, f32 frame);
void readMotionCurveKeys(MOTION_CURVE *curve);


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

int setMotionInfo(cObjBase *obj, u32 data, u32 seq, u32 blend, f32 speed, f32 frame, u16 mode) {
    MOTION_DATA *motion = (MOTION_DATA *)data;
    obj->m_pMotionData = motion;
    if (mode & cObjBase::MOTION_BACK) {
        obj->m_MotionFrame = (motion->m_FrameNum - 1) - frame;
    } else {
        obj->m_MotionFrame = frame;
    }
    obj->m_MotionMode = mode;
    obj->m_SeqSpeed = 1.0f;
    obj->m_MotionStep = speed;
    if (mode & cObjBase::MOTION_BACK) {
        obj->m_MotionStep = -speed;
    }
    f32 time = getFrameNum(blend);
    obj->m_MotionEndCnt = 0;
    obj->m_MotionBlend = obj->m_MotionBlendMax = time;
    if (isSeqData((SEQ_DATA_HEADER_1 *)seq)) {
        obj->m_pSeq = (SEQ_DATA_HEADER_1 *)seq;
    } else {
        obj->m_pSeq = 0;
    }
    obj->m_MotionPos.x = 0.0f;
    obj->m_MotionPos.y = 0.0f;
    obj->m_MotionPos.z = 0.0f;
    obj->m_MotionPosOld = obj->m_MotionPos;
    obj->m_MotionPosDiff = obj->m_MotionPos - obj->m_MotionPosOld;
    obj->m_MotionRot.x = 0.0f;
    obj->m_MotionRot.y = 0.0f;
    obj->m_MotionRot.z = 0.0f;
    obj->m_MotionRotOld = obj->m_MotionRot;
    obj->m_MotionRotDiff = (const f32 *)(obj->m_MotionRot - obj->m_MotionRotOld);
    if (blend == 0) {
        obj->m_BlendRate = 0.0f;
        resetMotionPose(obj);
    } else {
        int num = obj->m_PartsNum;
        for (int i = 0; i < num; i++) {
            cParts *parts = obj->getParts(i);
            bool turned = false;
            for (cParts *p = parts; p; p = p->m_pParentParts) {
                turned = isFlag(p->m_PartsFlag, 1 << cParts::PARTS_TURN_Y);
                if (turned) {
                    break;
                }
            }
            if (turned) {
                bitOff(parts->m_PartsFlag, cParts::PARTS_TURN_Y);
                parts->calcWorldMtx(obj->m_ModelFlag);
                bitOn(parts->m_PartsFlag, cParts::PARTS_TURN_Y);
            }
            cMatrix inv;
            MtxInverse(inv, parts->m_pParentParts->m_Mtx);
            sceVu0MulMatrix(parts->m_BlendMtx, inv, parts->m_Mtx);
        }
        obj->m_BlendRate = 1.0f;
        resetMotionPose(obj);
    }
    int mirror = (obj->m_MotionMode >> 1) & 1;
    if (!obj->m_pMotionData || memcmp(obj->m_pMotionData, "mtb3", 4) != 0) {
        return 0;
    }
    initMotionCurves(obj);
    if (speed <= frame) {
        MOTION_DATA *now = (MOTION_DATA *)obj->m_pMotionData;
        MOTION_TRACK *track = now->m_Track;
        frame -= speed;
        obj->m_MotionPos.x = track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_X ? getMotionCurve(&obj->m_RotCurve[0], now, track++, frame) : 0.0f;
        obj->m_MotionPos.y = track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_Y ? getMotionCurve(&obj->m_RotCurve[1], now, track++, frame) : 0.0f;
        obj->m_MotionPos.z = track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_Z ? getMotionCurve(&obj->m_RotCurve[2], now, track++, frame) : 0.0f;
        if (mirror) {
            obj->m_MotionPos.x = -obj->m_MotionPos.x;
        }
        obj->m_MotionRot.x = track->m_PartsNo == -1 && track->m_No == TRACK_TURN_X ? MotionTrackFunc[track->m_Type](now, track++, frame) : 0.0f;
        obj->m_MotionRot.y = track->m_PartsNo == -1 && track->m_No == TRACK_TURN_Y ? MotionTrackFunc[track->m_Type](now, track++, frame) : 0.0f;
        obj->m_MotionRot.z = track->m_PartsNo == -1 && track->m_No == TRACK_TURN_Z ? MotionTrackFunc[track->m_Type](now, track++, frame) : 0.0f;
        obj->m_MotionScale.x = track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_X ? MotionTrackFunc[track->m_Type](now, track++, frame) : 1.0f;
        obj->m_MotionScale.y = track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_Y ? MotionTrackFunc[track->m_Type](now, track++, frame) : 1.0f;
        obj->m_MotionScale.z = track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_Z ? MotionTrackFunc[track->m_Type](now, track, frame) : 1.0f;
    }
    if (mode & cObjBase::MOTION_NO_START_MOVE) {
        obj->m_MotionPosOld = obj->m_MotionPos;
    }
    obj->m_IK.setMotion(obj, (MOTION_DATA *)obj->m_pMotionData);
    return 1;
}

int moveMotion(cObjBase *obj) {
    if (!obj->m_pMotionData) {
        return 0;
    }
    if (memcmp(obj->m_pMotionData, "mtb3", 4) != 0) {
        return 1;
    }
    Motion_seq_ctr(obj, obj->m_pSeq);
    f32 rate = Sys.m_SpeedRate;
    if (Sys.m_FrameRate == 1) {
        rate *= 0.5f;
    }
    f32 step = obj->m_MotionStep * obj->m_SeqSpeed * rate;
    if (obj->m_MotionMode & cObjBase::MOTION_PARTS_MOVE) {
        if (obj->m_MotionBlend > 0.0f) {
            cParts *parts = obj->getParts(0);
            if (parts) {
                VecSub(*parts->m_pLocalPos, *parts->m_pLocalPos, obj->m_MotionPos);
            }
            obj->m_MotionPos.set(0.0f, 0.0f, 0.0f);
        }
    }
    f32 time = obj->m_MotionBlend - step;
    if (time < 0.0f) {
        time = 0.0f;
    }
    obj->m_MotionBlend = time;
    if (time > 0.0f) {
        f32 blend = time / obj->m_MotionBlendMax;
        calcMotion(obj);
        obj->m_BlendRate = blend;
    } else {
        calcMotion(obj);
        obj->m_BlendRate = 0.0f;
    }
    if (obj->m_MotionMode & cObjBase::MOTION_PARTS_MOVE) {
        cParts *parts = obj->getParts(0);
        if (parts) {
            VecAdd(*parts->m_pLocalPos, *parts->m_pLocalPos, obj->m_MotionPos);
        }
        obj->m_MotionPos.set(0.0f, 0.0f, 0.0f);
    }
    cVec rot(*(cVec *)&obj->m_MotionRot);
    rot.y = -rot.y;
    obj->m_MotionPosDiff = obj->m_MotionPos - obj->m_MotionPosOld;
    obj->m_MotionPosOld = obj->m_MotionPos;
    VecRotVec(obj->m_MotionPosDiff, obj->m_MotionPosDiff, rot, 0);
    obj->m_MotionRotDiff = (const f32 *)(obj->m_MotionRot - obj->m_MotionRotOld);
    Adjust_theta_vec(obj->m_MotionRotDiff);
    obj->m_MotionRotOld = obj->m_MotionRot;
    obj->m_MotionScaleDiff = obj->m_MotionScale - obj->m_MotionScaleOld;
    obj->m_MotionScaleOld = obj->m_MotionScale;
    if (!(obj->m_MotionMode & cObjBase::MOTION_STOP)) {
        obj->m_MotionFrame += step;
        if (step == 1.0f) {
            obj->m_MotionFrame = (int)(obj->m_MotionFrame + 0.0001f);
        }
    }
    MOTION_DATA *motion = (MOTION_DATA *)obj->m_pMotionData;
    if (obj->m_MotionMode & cObjBase::MOTION_BACK) {
        if (!(!(obj->m_MotionMode & cObjBase::MOTION_STOP) ? obj->m_MotionFrame <= 0.0f : obj->m_MotionFrame < 0.0f)) {
            return 0;
        }
        if ((motion->m_Flag & 1) && !(obj->m_MotionMode & cObjBase::MOTION_NO_LOOP)) {
            obj->m_MotionFrame = (motion->m_FrameNum - 1) - obj->m_SeqSpeed * rate;
            obj->m_MotionPosOld.x = 0.0f;
            obj->m_MotionPosOld.y = 0.0f;
            obj->m_MotionPosOld.z = 0.0f;
            obj->m_MotionRotOld.x = 0.0f;
            obj->m_MotionRotOld.y = 0.0f;
            obj->m_MotionRotOld.z = 0.0f;
        } else {
            obj->m_MotionFrame = 0.0f;
        }
    } else {
        if (!(obj->m_MotionMode & cObjBase::MOTION_STOP)) {
            if (obj->m_MotionFrame <= motion->m_FrameNum - 1) {
                return 0;
            }
        } else {
            if (!(obj->m_MotionFrame > motion->m_FrameNum - 1)) {
                return 0;
            }
        }
        if ((motion->m_Flag & 1) && !(obj->m_MotionMode & cObjBase::MOTION_NO_LOOP)) {
            obj->m_MotionFrame = clampTo(0.0f, obj->m_MotionFrame - (motion->m_FrameNum - 1), motion->m_FrameNum - 1.0f);
            obj->m_MotionPosOld.x = 0.0f;
            obj->m_MotionPosOld.y = 0.0f;
            obj->m_MotionPosOld.z = 0.0f;
            obj->m_MotionRotOld.x = 0.0f;
            obj->m_MotionRotOld.y = 0.0f;
            obj->m_MotionRotOld.z = 0.0f;
        } else {
            obj->m_MotionFrame = motion->m_FrameNum - 1.0f;
        }
    }
    if (obj->m_MotionEndCnt < 0xFF) {
        obj->m_MotionEndCnt++;
    }
    return 1;
}

/* all parts as the file of the model has them */
void resetMotionPose(cObjBase *obj) {
    if (obj->m_pNext) {
        cModelData data(obj->m_pScrHeader->getMesh(0));
        int no = 0;
        for (cParts *parts = obj->m_pNext; parts; parts = parts->m_pNext, no++) {
            if (parts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION)) {
                continue;
            }
            const JOINT *joint = data.getJoint(no);
            if (!(parts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION_POS))) {
                parts->m_JointPos.set(joint->m_Pos[0], joint->m_Pos[1], joint->m_Pos[2]);
                *parts->m_pLocalPos = parts->m_JointPos;
            }
            if (!isFlag(parts->m_PartsFlag, 1 << cParts::PARTS_NO_MOTION_ROT)) {
                parts->m_Rot.x = parts->m_Rot.y = parts->m_Rot.z = 0.0f;
            }
            if (!(parts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION_SCALE))) {
                parts->m_Scale.x = parts->m_Scale.y = parts->m_Scale.z = 1.0f;
            }
        }
    }
}

void SetMotionStep(cObjBase *obj, f32 step) {
    if (obj->m_MotionMode & cObjBase::MOTION_BACK) {
        step = -step;
    }
    obj->m_MotionStep = step;
}

int changeMotion(cObjBase *obj, u32 data, u32 seq, u32 blend, f32 speed, f32 frame, u16 mode) {
    if ((u32)obj->m_pMotionData != data || (u32)obj->m_pSeq != seq || obj->m_SeqSpeed != (mode & cObjBase::MOTION_BACK ? -speed : speed)) {
        setMotionInfo(obj, data, seq, blend, speed, frame, mode);
    }
    return moveMotion(obj);
}

/* the way of the motion and the pose of all parts in the frame m_MotionFrame */
void calcMotion(cObjBase *obj) {
    MOTION_DATA *motion = (MOTION_DATA *)obj->m_pMotionData;
    MOTION_TRACK *track = motion->m_Track;
    f32 frame = obj->m_MotionFrame;
    int mirror = (obj->m_MotionMode >> 1) & 1;
    obj->m_MotionPos.x = track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_X ? getMotionCurve(&obj->m_RotCurve[0], motion, track++, frame) : 0.0f;
    if (mirror) {
        obj->m_MotionPos.x = -obj->m_MotionPos.x;
    }
    obj->m_MotionPos.y = track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_Y ? getMotionCurve(&obj->m_RotCurve[1], motion, track++, frame) : 0.0f;
    obj->m_MotionPos.z = track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_Z ? getMotionCurve(&obj->m_RotCurve[2], motion, track++, frame) : 0.0f;
    obj->m_MotionRot.x = track->m_PartsNo == -1 && track->m_No == TRACK_TURN_X ? MotionTrackFunc[track->m_Type](motion, track++, frame) : 0.0f;
    obj->m_MotionRot.y = track->m_PartsNo == -1 && track->m_No == TRACK_TURN_Y ? MotionTrackFunc[track->m_Type](motion, track++, frame) : 0.0f;
    obj->m_MotionRot.z = track->m_PartsNo == -1 && track->m_No == TRACK_TURN_Z ? MotionTrackFunc[track->m_Type](motion, track++, frame) : 0.0f;
    Adjust_theta_vec(obj->m_MotionRot);
    if (mirror) {
        obj->m_MotionRot.y = -obj->m_MotionRot.y;
        obj->m_MotionRot.z = -obj->m_MotionRot.z;
    }
    obj->m_MotionScale.x = track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_X ? MotionTrackFunc[track->m_Type](motion, track++, frame) : 1.0f;
    obj->m_MotionScale.y = track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_Y ? MotionTrackFunc[track->m_Type](motion, track++, frame) : 1.0f;
    obj->m_MotionScale.z = track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_Z ? MotionTrackFunc[track->m_Type](motion, track++, frame) : 1.0f;

    int num = obj->m_PartsNum;
    for (int i = 0; i < num; i++) {
        cParts *own = obj->getParts(i);
        cParts *parts = own;
        if (parts->m_PartsFlag & (1 << cParts::PARTS_IK)) {
            parts->m_PartsFlag |= 1 << cParts::PARTS_IK_ON;
        }
        if (parts->m_PartsFlag & (1 << cParts::PARTS_RESET_ROT)) {
            parts->m_PartsFlag |= 1 << cParts::PARTS_IK_LOCAL;
        }
        int swap = 0;
        if (mirror && parts->m_pLinked) {
            swap = isFlagClear(parts->m_PartsFlag, 1 << cParts::PARTS_NO_MIRROR);
        }
        int turn = 0;
        if (mirror && own->m_pLinked && isFlagClear(own->m_PartsFlag, 1 << cParts::PARTS_NO_MIRROR) && isFlagClear(own->m_PartsFlag, 0x2000000)) {
            turn = isFlagClear(own->m_PartsFlag, 0x1000000);
        }
        if (swap) {
            parts = own->m_pLinked;
        }
        bitOff(parts->m_PartsFlag, cParts::PARTS_MOVED);
        if (parts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION)) {
            while (track->m_PartsNo == i) {
                track++;
            }
            continue;
        }
        if (!(parts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION_POS))) {
            if (track->m_PartsNo == i && track->m_No == TRACK_POS_X) {
                f32 x = MotionTrackFunc[track->m_Type](motion, track++, frame);
                cVec *pos = parts->m_pLocalPos;
                pos->x = x;
                if (swap) {
                    pos->x = -x;
                }
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (obj->m_BlendRate > 0.0f && !(parts->m_PartsFlag & (1 << cParts::PARTS_NO_BLEND))) {
                parts->m_pLocalPos->x = parts->m_JointPos.x;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_POS_Y) {
                parts->m_pLocalPos->y = MotionTrackFunc[track->m_Type](motion, track++, frame);
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (obj->m_BlendRate > 0.0f && !(parts->m_PartsFlag & (1 << cParts::PARTS_NO_BLEND))) {
                parts->m_pLocalPos->y = parts->m_JointPos.y;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_POS_Z) {
                parts->m_pLocalPos->z = MotionTrackFunc[track->m_Type](motion, track++, frame);
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (obj->m_BlendRate > 0.0f && !(parts->m_PartsFlag & (1 << cParts::PARTS_NO_BLEND))) {
                parts->m_pLocalPos->z = parts->m_JointPos.z;
            }
        } else {
            if (track->m_PartsNo == i && track->m_No == TRACK_POS_X) {
                track++;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_POS_Y) {
                track++;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_POS_Z) {
                track++;
            }
        }
        if (!isFlag(parts->m_PartsFlag, 1 << cParts::PARTS_NO_MOTION_ROT)) {
            if (track->m_PartsNo == i && track->m_No == TRACK_ROT_X) {
                parts->m_Rot.x = getMotionCurve(&parts->m_RotCurve[0], motion, track++, frame);
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (isFlag(parts->m_PartsFlag, 1 << cParts::PARTS_RESET_ROT)) {
                parts->m_Rot.x = 0.0f;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_ROT_Y) {
                parts->m_Rot.y = getMotionCurve(&parts->m_RotCurve[1], motion, track++, frame);
                if (turn) {
                    parts->m_Rot.y = -parts->m_Rot.y;
                }
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (isFlag(parts->m_PartsFlag, 1 << cParts::PARTS_RESET_ROT)) {
                parts->m_Rot.y = 0.0f;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_ROT_Z) {
                parts->m_Rot.z = getMotionCurve(&parts->m_RotCurve[2], motion, track++, frame);
                if (turn) {
                    parts->m_Rot.z = -parts->m_Rot.z;
                }
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (isFlag(parts->m_PartsFlag, 1 << cParts::PARTS_RESET_ROT)) {
                parts->m_Rot.z = 0.0f;
            }
        } else {
            if (track->m_PartsNo == i && track->m_No == TRACK_ROT_X) {
                track++;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_ROT_Y) {
                track++;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_ROT_Z) {
                track++;
            }
        }
        if (!(parts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION_SCALE))) {
            if (track->m_PartsNo == i && track->m_No == TRACK_SCALE_X) {
                parts->m_Scale.x = MotionTrackFunc[track->m_Type](motion, track++, frame);
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_SCALE_Y) {
                parts->m_Scale.y = MotionTrackFunc[track->m_Type](motion, track++, frame);
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_SCALE_Z) {
                parts->m_Scale.z = MotionTrackFunc[track->m_Type](motion, track++, frame);
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            }
        } else {
            if (track->m_PartsNo == i && track->m_No == TRACK_SCALE_X) {
                track++;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_SCALE_Y) {
                track++;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_SCALE_Z) {
                track++;
            }
        }
    }
}

f32 getTrackConst(void *pMotion, MOTION_TRACK *track, f32 frame) {
    return track->m_Value;
}

/* FAKE: the goto. Two loops that end at their first key behind the frame give another code with break */
f32 getTrackKey8(void *pMotion, MOTION_TRACK *track, f32 frame) {
    TRACK_KEY8_HEAD *head = (TRACK_KEY8_HEAD *)((u8 *)pMotion + track->m_Offset);
    TRACK_KEY8 *key = head->m_Key;
    f32 base = unpackF16(head->m_Base);
    f32 scale = unpackF16(head->m_Scale);
    u32 num = track->m_KeyNum;
    f32 now = 0.0f;
    f32 from;
    u32 i;
    u32 no;
    u32 next;
    for (i = 0; i < num; i++) {
        now += key[i].m_Frame;
        if (now == frame) {
            return key[i].m_Value * scale + base;
        }
        if (!(now < frame)) {
            from = now - key[i].m_Frame;
            no = i - 1;
            goto found;
        }
    }
    return key[num - 1].m_Value * scale + base;
found:
    now = from;
    for (i = no + 1; i < num; i++) {
        now += key[i].m_Frame;
        if (now == frame) {
            return key[i].m_Value * scale + base;
        }
        if (!(now < frame)) {
            next = i;
            goto between;
        }
    }
    return key[no].m_Value * scale + base;
between:
    F32X4 half;
    F32X4 speed;
    speed.bits[0] = head->m_SpeedInBase;
    speed.bits[1] = head->m_SpeedInScale;
    speed.bits[2] = head->m_SpeedOutBase;
    speed.bits[3] = head->m_SpeedOutScale;
    half = speed;
    unpackF16x4(speed, half);
    f32 inBase = speed.f[0];
    f32 inScale = speed.f[1];
    f32 outBase = speed.f[2];
    f32 outScale = speed.f[3];
    f32 t = (frame - from) / (now - from);
    f32 a = key[no].m_Value * scale + base;
    f32 b = key[next].m_Value * scale + base;
    f32 d = key[next].m_SpeedIn * inScale + inBase;
    f32 c = key[no].m_SpeedOut * outScale + outBase;
    return hermiteTrack(t, a, b, c, d);
}

f32 getTrackNone2(void *pMotion, MOTION_TRACK *track, f32 frame) {
    return 0.0f;
}

/* FAKE: goto; with break the test for the end of the keys stands behind the loop a second time */
f32 getTrackKey16(void *pMotion, MOTION_TRACK *track, f32 frame) {
    TRACK_KEY16_HEAD *head = (TRACK_KEY16_HEAD *)((u8 *)pMotion + track->m_Offset);
    TRACK_KEY16 *key = head->m_Key;
    f32 base = head->m_Base;
    f32 scale = head->m_Scale;
    u32 num = track->m_KeyNum;
    u32 i;
    u32 no;
    u32 next;
    for (i = 0; i < num; i++) {
        f32 now = key[i].m_Frame;
        if (now == frame) {
            return key[i].m_Value * scale + base;
        }
        if (!(now < frame)) {
            no = i - 1;
            goto found;
        }
    }
    return key[num - 1].m_Value * scale + base;
found:
    for (i = no + 1; i < num; i++) {
        f32 now = key[i].m_Frame;
        if (now == frame) {
            return key[i].m_Value * scale + base;
        }
        if (!(now < frame)) {
            next = i;
            goto between;
        }
    }
    return key[no].m_Value * scale + base;
between:
    f32 from = key[no].m_Frame;
    f32 to = key[next].m_Frame;
    f32 inBase = head->m_SpeedInBase;
    f32 inScale = head->m_SpeedInScale;
    f32 outBase = head->m_SpeedOutBase;
    f32 outScale = head->m_SpeedOutScale;
    f32 t = (frame - from) / (to - from);
    return hermiteTrack(t, key[no].m_Value * scale + base, key[next].m_Value * scale + base, key[no].m_SpeedOut * outScale + outBase, key[next].m_SpeedIn * inScale + inBase);
}

f32 getTrackFrame16(void *pMotion, MOTION_TRACK *track, f32 frame) {
    int no = (int)frame;
    int num = ((MOTION_DATA *)pMotion)->m_FrameNum;
    TRACK_FRAME16 *head = (TRACK_FRAME16 *)((u8 *)pMotion + track->m_Offset);
    u16 *value = (u16 *)(head + 1);
    if (no >= num - 1) {
        return value[num - 1] * head->m_Scale + head->m_Base;
    }
    f32 rate = frame - no;
    f32 now = value[no] * head->m_Scale + head->m_Base;
    f32 next = value[no + 1] * head->m_Scale + head->m_Base;
    if (track->m_No == TRACK_ROT_X || track->m_No == TRACK_ROT_Y || track->m_No == TRACK_ROT_Z) {
        return Ang_mult_late(next, now, rate);
    }
    return now * (1.0f - rate) + next * rate;
}

/* FAKE: goto; with break the test for the end of the keys stands behind the loop a second time */
f32 getTrackKeyFloat(void *pMotion, MOTION_TRACK *track, f32 frame) {
    TRACK_KEY_FLOAT *key = (TRACK_KEY_FLOAT *)((u8 *)pMotion + track->m_Offset);
    u32 num = track->m_KeyNum;
    u32 i;
    u32 no;
    u32 next;
    for (i = 0; i < num; i++) {
        f32 now = key[i].m_Frame;
        if (now == frame) {
            return key[i].m_Value;
        }
        if (!(now < frame)) {
            no = i - 1;
            goto found;
        }
    }
    return key[num - 1].m_Value;
found:
    for (i = no + 1; i < num; i++) {
        f32 now = key[i].m_Frame;
        if (now == frame) {
            return key[i].m_Value;
        }
        if (!(now < frame)) {
            next = i;
            goto between;
        }
    }
    return key[no].m_Value;
between:
    f32 from = key[no].m_Frame;
    f32 to = key[next].m_Frame;
    f32 t = (frame - from) / (to - from);
    return hermiteTrack(t, key[no].m_Value, key[next].m_Value, key[no].m_SpeedOut, key[next].m_SpeedIn);
}

f32 getTrackNone6(void *pMotion, MOTION_TRACK *track, f32 frame) {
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
    MOTION_TRACK *track = motion->m_Track;
    for (u32 i = 0; i < motion->m_TrackNum; i++, track++) {
        if (track->m_PartsNo == partsNo && (no == -1 || track->m_No == no)) {
            return 1;
        }
    }
    return 0;
}

f32 MotionGetParam(void *pMotion, int partsNo, int no, f32 frame) {
    if (pMotion) {
        MOTION_DATA *motion = (MOTION_DATA *)pMotion;
        MOTION_TRACK *track = motion->m_Track;
        for (u32 i = 0; i < motion->m_TrackNum; i++, track++) {
            if (track->m_PartsNo == partsNo && (no == -1 || track->m_No == no)) {
                return MotionTrackFunc[track->m_Type](motion, track, frame);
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

void SetSeqSEBase(cObjBase *obj, int no) {
    obj->m_SeqSeBase = no;
}

int GetSeqSEBase(cObjBase *obj) {
    return obj->m_SeqSeBase;
}

void initMotionCurves(cObjBase *obj) {
    MOTION_DATA *motion = (MOTION_DATA *)obj->m_pMotionData;
    MOTION_TRACK *track = motion->m_Track;
    int mirror = (obj->m_MotionMode >> 1) & 1;
    if (track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_X) {
        initMotionCurve(&obj->m_RotCurve[0], motion, track++);
    } else {
        clearMotionCurve(&obj->m_RotCurve[0]);
    }
    if (track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_Y) {
        initMotionCurve(&obj->m_RotCurve[1], motion, track++);
    } else {
        clearMotionCurve(&obj->m_RotCurve[1]);
    }
    if (track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_Z) {
        initMotionCurve(&obj->m_RotCurve[2], motion, track++);
    } else {
        clearMotionCurve(&obj->m_RotCurve[2]);
    }
    if (track->m_PartsNo == -1 && track->m_No == TRACK_TURN_X) {
        track++;
    }
    if (track->m_PartsNo == -1 && track->m_No == TRACK_TURN_Y) {
        track++;
    }
    if (track->m_PartsNo == -1 && track->m_No == TRACK_TURN_Z) {
        track++;
    }
    if (track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_X) {
        track++;
    }
    if (track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_Y) {
        track++;
    }
    if (track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_Z) {
        track++;
    }
    int num = obj->m_PartsNum;
    for (int i = 0; i < num; i++) {
        cParts *own = obj->getParts(i);
        cParts *parts = own;
        int swap = 0;
        if (mirror && parts->m_pLinked) {
            swap = isFlagClear(parts->m_PartsFlag, 0x800000);
        }
        if (swap) {
            parts = own->m_pLinked;
        }
        if (parts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION)) {
            while (track->m_PartsNo == i) {
                track++;
            }
            continue;
        }
        if (track->m_PartsNo == i && track->m_No == TRACK_POS_X) {
            track++;
        }
        if (track->m_PartsNo == i && track->m_No == TRACK_POS_Y) {
            track++;
        }
        if (track->m_PartsNo == i && track->m_No == TRACK_POS_Z) {
            track++;
        }
        if (track->m_PartsNo == i && track->m_No == TRACK_ROT_X) {
            initMotionCurve(&parts->m_RotCurve[0], motion, track++);
        } else {
            clearMotionCurve(&parts->m_RotCurve[0]);
        }
        if (track->m_PartsNo == i && track->m_No == TRACK_ROT_Y) {
            initMotionCurve(&parts->m_RotCurve[1], motion, track++);
        } else {
            clearMotionCurve(&parts->m_RotCurve[1]);
        }
        if (track->m_PartsNo == i && track->m_No == TRACK_ROT_Z) {
            initMotionCurve(&parts->m_RotCurve[2], motion, track++);
        } else {
            clearMotionCurve(&parts->m_RotCurve[2]);
        }
        if (track->m_PartsNo == i && track->m_No == TRACK_SCALE_X) {
            track++;
        }
        if (track->m_PartsNo == i && track->m_No == TRACK_SCALE_Y) {
            track++;
        }
        if (track->m_PartsNo == i && track->m_No == TRACK_SCALE_Z) {
            track++;
        }
    }
}

void clearMotionCurve(MOTION_CURVE *curve) {
    curve->m_pHead = 0;
    curve->m_pKey = 0;
    curve->m_FrameFrom = 0;
    curve->m_FrameTo = 0;
}

void initMotionCurve(MOTION_CURVE *curve, void *pMotion, MOTION_TRACK *track) {
    curve->m_Type = track->m_Type;
    switch (curve->m_Type) {
    case TRACK_KEY_8: {
        TRACK_KEY8_HEAD *head = (TRACK_KEY8_HEAD *)((u8 *)pMotion + track->m_Offset);
        curve->m_pHead = head;
        curve->m_pKey = head->m_Key;
        if (track->m_KeyNum >= 2) {
            curve->m_pKey = &head->m_Key[1];
            curve->m_FrameFrom = 0;
            curve->m_FrameTo = head->m_Key[1].m_Frame;
            readMotionCurveKeys(curve);
        } else {
            curve->m_Type = TRACK_CONST;
            curve->m_From = 0.0f;
        }
        break;
    }
    case TRACK_KEY_16: {
        TRACK_KEY16_HEAD *head = (TRACK_KEY16_HEAD *)((u8 *)pMotion + track->m_Offset);
        curve->m_pHead = head;
        curve->m_pKey = head->m_Key;
        if (track->m_KeyNum >= 2) {
            curve->m_pKey = &head->m_Key[1];
            curve->m_FrameFrom = 0;
            curve->m_FrameTo = head->m_Key[1].m_Frame;
            readMotionCurveKeys(curve);
        } else {
            curve->m_Type = TRACK_CONST;
            curve->m_From = 0.0f;
        }
        break;
    }
    case TRACK_KEY_F: {
        TRACK_KEY_FLOAT *key = (TRACK_KEY_FLOAT *)((u8 *)pMotion + track->m_Offset);
        curve->m_pKey = key;
        if (track->m_KeyNum >= 2) {
            curve->m_pKey = &key[1];
            curve->m_FrameFrom = 0;
            curve->m_FrameTo = key[1].m_Frame;
            readMotionCurveKeys(curve);
        } else {
            curve->m_Type = TRACK_CONST;
            curve->m_From = 0.0f;
        }
        break;
    }
    case TRACK_CONST:
    default:
        curve->m_From = track->m_Value;
        break;
    }
}

f32 getMotionCurve(MOTION_CURVE *curve, void *pMotion, MOTION_TRACK *track, f32 frame) {
    if (curve->m_Type == TRACK_CONST) {
        return curve->m_From;
    }
    bool isNew = false;
    u32 no = 0;
    if (!(frame < 0.0f)) {
        no = fpuCeil(frame);
    }
    if (frame < curve->m_FrameFrom) {
        initMotionCurve(curve, pMotion, track);
    }
    switch (curve->m_Type) {
    case TRACK_KEY_8:
        while (curve->m_FrameTo < no) {
            TRACK_KEY8 *key = (TRACK_KEY8 *)curve->m_pKey;
            isNew = true;
            curve->m_FrameFrom = curve->m_FrameTo;
            curve->m_pKey = &key[1];
            curve->m_FrameTo += key[1].m_Frame;
        }
        break;
    case TRACK_KEY_16:
        while (curve->m_FrameTo < no) {
            TRACK_KEY16 *key = (TRACK_KEY16 *)curve->m_pKey;
            isNew = true;
            curve->m_pKey = &key[1];
            curve->m_FrameFrom = curve->m_FrameTo;
            curve->m_FrameTo = key[1].m_Frame;
        }
        break;
    case TRACK_KEY_F:
        while (curve->m_FrameTo < no) {
            TRACK_KEY_FLOAT *key = (TRACK_KEY_FLOAT *)curve->m_pKey;
            isNew = true;
            curve->m_pKey = &key[1];
            curve->m_FrameFrom = curve->m_FrameTo;
            curve->m_FrameTo = key[1].m_Frame;
        }
        break;
    }
    if (isNew) {
        readMotionCurveKeys(curve);
    }
    if (curve->m_FrameFrom == frame) {
        return curve->m_From;
    }
    if (curve->m_FrameTo == frame) {
        return curve->m_To;
    }
    switch (curve->m_Type) {
    case TRACK_KEY_8:
    case TRACK_KEY_16:
    case TRACK_KEY_F:
        return hermite((frame - curve->m_FrameFrom) / (curve->m_FrameTo - curve->m_FrameFrom), curve->m_From, curve->m_To, curve->m_SpeedFrom, curve->m_SpeedTo);
    }
    return curve->m_From;
}

/* the values of the two keys around the present frame */
void readMotionCurveKeys(MOTION_CURVE *curve) {
    switch (curve->m_Type) {
    case TRACK_CONST:
        break;
    case TRACK_KEY_8: {
        f32 base = unpackF16(((TRACK_KEY8_HEAD *)curve->m_pHead)->m_Base);
        f32 scale = unpackF16(((TRACK_KEY8_HEAD *)curve->m_pHead)->m_Scale);
        TRACK_KEY8_HEAD *head = (TRACK_KEY8_HEAD *)curve->m_pHead;
        F32X4 half = { { head->m_SpeedInBase, head->m_SpeedInScale, head->m_SpeedOutBase, head->m_SpeedOutScale } };
        F32X4 speed;
        unpackF16x4(speed, half);
        TRACK_KEY8 *key = (TRACK_KEY8 *)curve->m_pKey;
        TRACK_KEY8 *before = key - 1;
        curve->m_To = key->m_Value * scale + base;
        curve->m_SpeedTo = key->m_SpeedIn * speed.f[1] + speed.f[0];
        curve->m_From = before->m_Value * scale + base;
        curve->m_SpeedFrom = before->m_SpeedOut * speed.f[3] + speed.f[2];
        break;
    }
    case TRACK_KEY_16: {
        TRACK_KEY16 *key = (TRACK_KEY16 *)curve->m_pKey;
        TRACK_KEY16_HEAD *head = (TRACK_KEY16_HEAD *)curve->m_pHead;
        TRACK_KEY16 *before = key - 1;
        curve->m_To = key->m_Value * head->m_Scale + head->m_Base;
        curve->m_SpeedTo = key->m_SpeedIn * head->m_SpeedInScale + head->m_SpeedInBase;
        curve->m_From = before->m_Value * head->m_Scale + head->m_Base;
        curve->m_SpeedFrom = before->m_SpeedOut * head->m_SpeedOutScale + head->m_SpeedOutBase;
        break;
    }
    case TRACK_KEY_F: {
        TRACK_KEY_FLOAT *key = (TRACK_KEY_FLOAT *)curve->m_pKey;
        TRACK_KEY_FLOAT *before = key - 1;
        curve->m_From = before->m_Value;
        curve->m_To = key->m_Value;
        curve->m_SpeedFrom = before->m_SpeedOut;
        curve->m_SpeedTo = key->m_SpeedIn;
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
