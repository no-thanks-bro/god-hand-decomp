#include "cGameObj.h"
#include "PathFinding.h"
#include "Sys.h"
#include "cCollisionScroll.h"
#include "cGame.h"
#include "cCamManager.h"
#include "cPlBase.h"
#include "fpu.h"
#include "include_asm.h"
#include "motion.h"
#include "motion_math.h"
#include "range.h"
#include "seqData.h"
#include "turn.h"
#include <float.h>
#include <stl_algo.h>
#include <stl_function.h>

/* The point and the line of the net of ways that are nearest to pos; 0: none. check: nothing of the scenery stands between. GUESS: the names */
PATH_POINT *searchNearPoint(const cVec &pos, int check);
PATH_LINE *searchNearLine(const cVec &pos, int check);



inline u32 maskTest(u32 flag, u32 mask) { return flag & mask; }

cGameObj::cGameObj()
    : m_RoutePos(0.0f, 0.0f, 0.0f) {
    m_pClassName = "cGameObj";
    m_MotionSpeed = 1.0f;
    m_RoutePointNo[0] = PathFinding::NO_POINT;
    m_RaderMark = -1;
    m_RouteLength = 0.0f;
    m_SaveName = 0;
    m_ScrName = 0;
    m_GameObjFlag = 0;
}

cGameObj::~cGameObj() {
}

int cGameObj::Initialize() {
    m_RoutePos.set(0.0f, 0.0f, 0.0f);
    m_MotionEffNo = -1;
    m_MotionEffErase = 2;
    m_MotionSpeed = 1.0f;
    m_SeqSpeedOld = 1.0f;
    m_GameObjFlag = 0;
    initHp(0);
    m_MutekiTime = 0.0f;
    m_TransFlag |= TRANS_LIGHT;
    return 1;
}

bool cGameObj::isClip() const {
    if (bitTest(m_GameObjFlag, GAMEOBJ_CLIP_0) || bitTest(m_GameObjFlag, GAMEOBJ_CLIP_1)) {
        return true;
    }
    if (cModel::isClip()) {
        return true;
    }
    return false;
}

void cGameObj::SetTgtTurn(const cVec &tgt, f32 speed) {
    m_Rot.y = Adjust_theta(m_Rot.y + Turn_dest(*m_pPos, m_Rot.y, tgt, speed * Sys.m_FrameStep));
}

void cGameObj::searchRoute(const cVec &goalPos, int) {
    cVec goal = goalPos + cVec(0.0f, Game.m_PathHeight, 0.0f);
    m_RoutePos = goal;
    m_RouteDirect = 1;
    cVec from = *m_pPos + cVec(0.0f, Game.m_PathHeight, 0.0f);
    f32 length = sqrtf((from - goal).magnitudeSq());
    int depth = 16;
    if (!(length < 30.0f)) {
        depth = min((int)((length - 30.0f) * 0.25f) + 16, 64);
    }
    if (fpuAbs(goalPos.y - m_pPos->y) > 3.0f) {
        depth = depth * 24 / 16;
    }
    if (Sys.m_RoomNo == 0x300) {
        depth = depth * 20 / 16;
    } else if (Sys.m_RoomNo == 0x700) {
        depth = depth / 2;
    }
    if (!ChkLine(from, goal, 0, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_PATH, 0, 0, 0, 0, 0, 0, true)) {
        m_RouteLength = length;
        m_RouteDirect = 1;
        return;
    }
    PATH_POINT *pGoalPoint = searchNearPoint(goal, 1);
    PathFinding *pPath = Game.getPath();
    if (!pGoalPoint) {
        m_RouteLength = length;
        m_RouteDirect = 1;
        return;
    }
    PATH_POINT *pStartPoint = searchNearPoint(from, 1);
    u16 startNo = pStartPoint ? pStartPoint - pPath->getPoint(0) : PathFinding::NO_POINT;
    if (pStartPoint) {
        m_RoutePos = pStartPoint->m_Pos;
        m_RouteLength = length;
        m_RouteDirect = 0;
        int goalNo = pGoalPoint - pPath->getPoint(0);
        m_RouteLength = pPath->search(m_RoutePointNo, 16, startNo, goalNo, depth);
        PATH_POINT *pFirst = pPath->getPoint(m_RoutePointNo[0]);
        if (!pFirst || m_RoutePointNo[0] == goalNo) {
            m_RoutePos = goal;
            m_RouteDirect = 1;
            return;
        }
        m_RoutePos = pFirst->m_Pos;
        m_RouteDirect = 0;
        if (m_RoutePointNo[0] != goalNo && m_RoutePointNo[1] != goalNo && m_RoutePointNo[2] != PathFinding::NO_POINT) {
            PATH_POINT *pPoint = pPath->getPoint(m_RoutePointNo[2]);
            if (pPoint && !ChkLine(from, pPoint->m_Pos, 0, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_PATH, 0, 0, 0, 0, 0, 0, true)) {
                m_RoutePos = pPoint->m_Pos;
                m_RouteDirect = 0;
                return;
            }
        }
        if (m_RoutePointNo[0] != goalNo && m_RoutePointNo[1] != PathFinding::NO_POINT) {
            PATH_POINT *pPoint = pPath->getPoint(m_RoutePointNo[1]);
            if (pPoint && !ChkLine(from, pPoint->m_Pos, 0, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_PATH, 0, 0, 0, 0, 0, 0, true)) {
                m_RoutePos = pPoint->m_Pos;
                m_RouteDirect = 0;
            }
        }
        return;
    }
    PATH_LINE *pLine = searchNearLine(from, 1);
    if (!pLine) {
        return;
    }
    m_RouteLineNo = pLine - pPath->getLine(0);
    PATH_POINT *pStart = pPath->getPoint(pLine->m_PointNo[0]);
    PATH_POINT *pEnd = pPath->getPoint(pLine->m_PointNo[1]);
    if (!pStart || !pEnd) {
        return;
    }
    m_RouteLength = pPath->search(m_RoutePointNo, 16, pLine->m_PointNo[0], pGoalPoint - pPath->getPoint(0), depth);
    if (m_RoutePointNo[1] == pLine->m_PointNo[1]) {
        memcpy(&m_RoutePointNo[0], &m_RoutePointNo[1], sizeof(int) * 15);
    }
    cVec normal = getLineNormal(pStart->m_Pos, pEnd->m_Pos, from);
    m_RoutePos = getFootOnLine(pStart->m_Pos, pEnd->m_Pos, from, from + normal);
    m_RouteDirect = 0;
    if (m_RoutePointNo[0] != PathFinding::NO_POINT) {
        PATH_POINT *pPoint = pPath->getPoint(m_RoutePointNo[0]);
        if (pPoint && !ChkLine(from, pPoint->m_Pos, 0, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_PATH, 0, 0, 0, 0, 0, 0, true)) {
            m_RoutePos = pPoint->m_Pos;
            m_RouteDirect = 1;
        }
    }
}

u8 cGameObj::getRoutePos(cVec &pos) {
    pos = m_RoutePos;
    return m_RouteDirect;
}

/* a point of the net of ways and how far away it is, squared */
struct NEAR_POINT {
    PATH_POINT *m_pPoint;
    f32 m_Dist;
};
inline bool operator<(const NEAR_POINT &a, const NEAR_POINT &b) { return a.m_Dist < b.m_Dist; }
struct NEAR_POINT_LESS : public binary_function<NEAR_POINT, NEAR_POINT, bool> {
    bool operator()(const NEAR_POINT &a, const NEAR_POINT &b) const { return a < b; }
};

/* of sort() for these points, not written in C++ yet */
template <>
void __adjust_heap(NEAR_POINT *first, int holeIndex, int len, NEAR_POINT value, NEAR_POINT_LESS comp);
template <>
void __make_heap(NEAR_POINT *first, NEAR_POINT *last, NEAR_POINT_LESS comp, NEAR_POINT *, int *);
template <>
void sort_heap(NEAR_POINT *first, NEAR_POINT *last, NEAR_POINT_LESS comp);
template <>
void __partial_sort(NEAR_POINT *first, NEAR_POINT *middle, NEAR_POINT *last, NEAR_POINT *, NEAR_POINT_LESS comp);
template <>
void __introsort_loop(NEAR_POINT *first, NEAR_POINT *last, NEAR_POINT *, int depthLimit, NEAR_POINT_LESS comp);
template <>
void __insertion_sort(NEAR_POINT *first, NEAR_POINT *last, NEAR_POINT_LESS comp);
template <>
void __unguarded_insertion_sort_aux(NEAR_POINT *first, NEAR_POINT *last, NEAR_POINT *, NEAR_POINT_LESS comp);

/* what these seven call */
template void __push_heap(NEAR_POINT *first, int holeIndex, int topIndex, NEAR_POINT value, NEAR_POINT_LESS comp);
template NEAR_POINT *__unguarded_partition(NEAR_POINT *first, NEAR_POINT *last, NEAR_POINT pivot, NEAR_POINT_LESS comp);
template void __unguarded_linear_insert(NEAR_POINT *last, NEAR_POINT value, NEAR_POINT_LESS comp);

/* whether something of the scenery stands between two places */
inline int isBlocked(const cVec &from, const cVec &to) {
    return ChkLine(from, to, 0, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_PATH, 0, 0, 0, 0, 0, 0, true);
}

/* The nearest point of the net of ways on the height of pos. check: nothing stands between the two. */
PATH_POINT *searchNearPoint(const cVec &pos, int check) {
    enum {
        NEAR_NUM = 8,
        FIRST_NUM = 4 /* the others count only when nothing is left of these */
    };
    PathFinding *pPath = Game.getPath();
    NEAR_POINT list[NEAR_NUM];
    int farthest = 0;
    for (int i = 0; i < NEAR_NUM; i++) {
        list[i].m_pPoint = 0;
        list[i].m_Dist = 600.0f * 600.0f;
    }
    for (int i = 0; i < pPath->m_PointNum; i++) {
        PATH_POINT *pPoint = pPath->getPoint(i);
        f32 dist = capVu0LengthSq(pPoint->m_Pos - pos);
        f32 height = fpuAbs(pPoint->m_Pos.y - pos.y);
        if (dist < list[farthest].m_Dist && height < 1.0f) {
            list[farthest].m_pPoint = pPoint;
            list[farthest].m_Dist = dist;
            farthest = 0;
            for (int j = 1; j < NEAR_NUM; j++) {
                if (list[farthest].m_Dist < list[j].m_Dist) {
                    farthest = j;
                }
            }
        }
    }
    sort(list, list + NEAR_NUM, NEAR_POINT_LESS());
    if (check) {
        for (int i = 0; i < FIRST_NUM; i++) {
            if (list[i].m_pPoint && isBlocked(pos, list[i].m_pPoint->m_Pos)) {
                list[i].m_pPoint = 0;
            }
        }
    }
    bool found = false;
    for (int i = 0; i < FIRST_NUM; i++) {
        if (list[i].m_pPoint) {
            found = true;
        }
    }
    if (!found) {
        for (int i = FIRST_NUM; i < NEAR_NUM; i++) {
            if (list[i].m_pPoint && isBlocked(pos, list[i].m_pPoint->m_Pos)) {
                list[i].m_pPoint = 0;
            }
        }
    } else {
        for (int i = FIRST_NUM; i < NEAR_NUM; i++) {
            list[i].m_pPoint = 0;
        }
    }
    for (int i = 0; i < NEAR_NUM; i++) {
        if (list[i].m_pPoint) {
            return list[i].m_pPoint;
        }
    }
    return 0;
}

PATH_LINE *searchNearLine(const cVec &pos, int check) {
    enum {
        NEAR_NUM = 4
    };
    PathFinding *pPath = Game.getPath();
    f32 dist[NEAR_NUM] = {FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX};
    PATH_LINE *pList[NEAR_NUM];
    int no = 0;
    memset(pList, 0, sizeof(pList));
    for (int i = 0; i < pPath->m_LineNum; i++) {
        PATH_LINE *pLine = pPath->getLine(i);
        if (!bitCkTop(&pLine->m_Flag, PATH_LINE::ENABLE) && bitCkTop(&pLine->m_Flag, PATH_LINE::DISABLE)) {
            continue;
        }
        LenPosLineReslt result;
        f32 lineDist = LengthPositionToGivenLine(pos, pPath->getPoint(pLine->m_PointNo[0])->m_Pos, pPath->getPoint(pLine->m_PointNo[1])->m_Pos, &result);
        if (lineDist < dist[no]) {
            dist[no] = lineDist;
            pList[no] = pLine;
            no = 0;
            for (int j = 1; j < NEAR_NUM; j++) {
                if (dist[no] < dist[j]) {
                    no = j;
                }
            }
        }
    }
    if (check) {
        for (int i = 0; i < NEAR_NUM; i++) {
            if (pList[i]) {
                PATH_POINT *pStart = pPath->getPoint(pList[i]->m_PointNo[0]);
                PATH_POINT *pEnd = pPath->getPoint(pList[i]->m_PointNo[1]);
                LenPosLineReslt result;
                LengthPositionToGivenLine(pos, pStart->m_Pos, pEnd->m_Pos, &result);
                if (result == LEN_POS_LINE_START) {
                    if (!ChkLine(pos, pStart->m_Pos, 0, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_PATH, 0, 0, 0, 0, 0, 0, true)) {
                        continue;
                    }
                } else if (result == LEN_POS_LINE_END) {
                    if (!ChkLine(pos, pEnd->m_Pos, 0, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_PATH, 0, 0, 0, 0, 0, 0, true)) {
                        continue;
                    }
                } else {
                    cVec foot = getLineNormal(pStart->m_Pos, pEnd->m_Pos, pos);
                    foot = getFootOnLine(pStart->m_Pos, pEnd->m_Pos, pos, pos + foot);
                    if (!ChkLine(pos, foot, 0, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_PATH, 0, 0, 0, 0, 0, 0, true)) {
                        continue;
                    }
                }
                pList[i] = 0;
                dist[i] = FLT_MAX;
            }
        }
    }
    no = 0;
    for (int i = 1; i < NEAR_NUM; i++) {
        if (dist[i] < dist[no]) {
            no = i;
        }
    }
    return pList[no];
}

void KillMotionEffect(cGameObj *pObj) {
    SEQ_DATA_HEADER_1 *pSeq = pObj->m_pSeq;
    if (pSeq) {
        SEQ_EFFECT *pEffect = (SEQ_EFFECT *)((u8 *)pSeq + pSeq->m_EffectOfs);
        for (u32 i = 0; i < pSeq->m_EffectNum; i++, pEffect++) {
            if (pEffect->m_No != -1) {
                if (pEffect->m_Flag & 2) {
                    KillEffect(pObj, pEffect->m_No, eEspEraseMode_Both);
                } else {
                    KillEffect(pObj, pEffect->m_No, eEspEraseMode_Emitter);
                }
            }
        }
    }
    if (pObj->m_MotionEffNo != -1) {
        KillEffect(pObj, pObj->m_MotionEffNo, (eEspEraseMode)pObj->m_MotionEffErase);
    }
    pObj->m_MotionEffNo = -1;
    pObj->m_MotionEffErase = 2;
}

void SetMotion(cGameObj *pObj, u32 data, u32 seq, u32 blend, f32 frame, u16 mode, u16 keepEffect) {
    if (!keepEffect) {
        KillMotionEffect(pObj);
    }
    setMotionInfo(pObj, data, seq, blend, pObj->m_MotionSpeed, frame, mode);
}

void SetMotionEffect(cGameObj *pObj, eEffDataType type, eEffId id, int no, eEspEraseMode erase, cObj *pParent) {
    tagEFF_PARAM param;
    pObj->m_MotionEffNo = no;
    pObj->m_MotionEffErase = erase;
    if (!pParent) {
        if (pObj && (pObj->m_MotionMode & cObjBase::MOTION_MIRROR)) {
            param.m_Flag |= tagEFF_PARAM::FLAG_MIRROR;
            param.m_SizeRate = pObj->m_Scale.y;
        }
        SetEffect(type, id, pObj, &param, no, pObj);
    } else {
        if (pObj) {
            param.m_SizeRate = pObj->m_Scale.y;
        }
        SetEffect(type, id, pParent, &param, no, pObj);
    }
}

void KillMotionEffectSub(cGameObj *pObj) {
    SEQ_DATA_HEADER_1 *pSeq = pObj->m_pSeq;
    if (pSeq) {
        SEQ_EFFECT *pEffect = (SEQ_EFFECT *)((u8 *)pSeq + pSeq->m_EffectOfs);
        for (u32 i = 0; i < pSeq->m_EffectNum; i++, pEffect++) {
            if (pEffect->m_No != -1) {
                if (pEffect->m_Flag & 2) {
                    KillEffect(pObj, pEffect->m_No, eEspEraseMode_Both);
                } else {
                    KillEffect(pObj, pEffect->m_No, eEspEraseMode_Emitter);
                }
            }
        }
    }
    if (pObj->m_MotionEffNo != -1) {
        KillEffect(pObj, pObj->m_MotionEffNo, (eEspEraseMode)pObj->m_MotionEffErase);
    }
    pObj->m_MotionEffNo = -1;
    pObj->m_MotionEffErase = 2;
}

void cGameObj::fadeNearCamera(const cVec *pPos) {
    if (maskTest(Sys.m_Flag5e4[0], cSys::MASK5E4_EVENT) || maskTest(Sys.m_Flag5e4[0], cSys::MASK5E4_UNPLAYABLE) || flagTest(Sys.m_Flag5e4[0], cSys::FLAG5E4_SOFT_EVENT)) {
        m_Color.w = 1.0f;
        m_ModelFlag &= ~MODEL_FADE;
        return;
    }
    cCamera *pCamera = &CamManager.m_PlCamera;
    cPlBase *pPlayer = Getplayer();
    cVec camPos;
    if (!CamWork()) {
        return;
    }
    if (!pPos) {
        pPos = m_pPos;
    }
    camPos = CamWork()->m_Pos;
    f32 playerDist = fpuSqrt((camPos.x - pPlayer->m_pPos->x) * (camPos.x - pPlayer->m_pPos->x) + (camPos.z - pPlayer->m_pPos->z) * (camPos.z - pPlayer->m_pPos->z));
    f32 dist = fpuSqrt((camPos.x - pPos->x) * (camPos.x - pPos->x) + (camPos.z - pPos->z) * (camPos.z - pPos->z));
    f32 rate = dist - 2.0f;
    rate *= rate * rate;
    if (isIdInRange(m_Id, 0x200, 0x300)) {
        if (camPos.y > pPos->y + 1.7f) {
            rate = 1.0f;
        }
        if (CamWork() != pCamera) {
            rate = 1.0f;
        }
    }
    if (playerDist <= dist || rate >= 1.0f) {
        m_Color.w = 1.0f;
        m_ModelFlag &= ~MODEL_FADE;
    } else if (rate < 0.15f) {
        m_Color.w = 0.0f;
        m_ModelFlag &= ~MODEL_FADE;
    } else {
        m_Color.w = rate;
        m_ModelFlag |= MODEL_FADE;
    }
}

INCLUDE_INLINE(__adjust_heap__H4ZP10NEAR_POINTZiZ10NEAR_POINTZ15NEAR_POINT_LESS_X01X11X11X21X31_v, 232);

INCLUDE_INLINE(__make_heap__H4ZP10NEAR_POINTZ15NEAR_POINT_LESSZ10NEAR_POINTZi_X01X01X11PX21PX31_v, 180);

INCLUDE_INLINE(sort_heap__H2ZP10NEAR_POINTZ15NEAR_POINT_LESS_X01X01X11_v, 228);

INCLUDE_INLINE(__partial_sort__H3ZP10NEAR_POINTZ10NEAR_POINTZ15NEAR_POINT_LESS_X01X01X01PX11X21_v, 280);

INCLUDE_INLINE(__introsort_loop__H4ZP10NEAR_POINTZ10NEAR_POINTZiZ15NEAR_POINT_LESS_X01X01PX11X21X31_v, 420);

INCLUDE_INLINE(__insertion_sort__H2ZP10NEAR_POINTZ15NEAR_POINT_LESS_X01X01X11_v, 268);

INCLUDE_INLINE(__unguarded_insertion_sort_aux__H3ZP10NEAR_POINTZ10NEAR_POINTZ15NEAR_POINT_LESS_X01X01PX11X21_v, 120);
