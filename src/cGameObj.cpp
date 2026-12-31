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

/* The point and the line of the net of ways that are nearest to pos; 0: none. check: nothing of the scenery stands between. GUESS: the names */
PATH_POINT *searchNearPoint(const cVec &pos, int check);
PATH_LINE *searchNearLine(const cVec &pos, int check);

static const f32 FLT_MAX = 3.4028235e+38f;

f32 Turn_dest(const f32 *pos, f32 angY, const f32 *tgt, f32 speed);

inline u32 maskTest(u32 flag, u32 mask) { return flag & mask; }

cGameObj::cGameObj()
    : m_RoutePos(0.0f, 0.0f, 0.0f) {
    m_pClassName = "cGameObj";
    m_MotionSpeed = 1.0f;
    m_RoutePointNo[0] = PathFinding::NO_POINT;
    field_0x531 = -1;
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
    field_0x3a8 = 1.0f;
    m_GameObjFlag = 0;
    initHp(this, 0);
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
    if (!ChkLine(from, goal, NULL, NULL, 7, 0x60, NULL, 0, NULL, NULL, 0, NULL, true)) {
        m_RouteLength = length;
        m_RouteDirect = 1;
        return;
    }
    PATH_POINT *goalPoint = searchNearPoint(goal, 1);
    PathFinding *path = Game.getPath();
    if (!goalPoint) {
        m_RouteLength = length;
        m_RouteDirect = 1;
        return;
    }
    PATH_POINT *startPoint = searchNearPoint(from, 1);
    u16 startNo = startPoint ? startPoint - path->getPoint(0) : PathFinding::NO_POINT;
    if (startPoint) {
        m_RoutePos = startPoint->m_Pos;
        m_RouteLength = length;
        m_RouteDirect = 0;
        int goalNo = goalPoint - path->getPoint(0);
        m_RouteLength = path->search(m_RoutePointNo, 16, startNo, goalNo, depth);
        PATH_POINT *first = path->getPoint(m_RoutePointNo[0]);
        if (!first || m_RoutePointNo[0] == goalNo) {
            m_RoutePos = goal;
            m_RouteDirect = 1;
            return;
        }
        m_RoutePos = first->m_Pos;
        m_RouteDirect = 0;
        if (m_RoutePointNo[0] != goalNo && m_RoutePointNo[1] != goalNo && m_RoutePointNo[2] != PathFinding::NO_POINT) {
            PATH_POINT *point = path->getPoint(m_RoutePointNo[2]);
            if (point && !ChkLine(from, point->m_Pos, NULL, NULL, 7, 0x60, NULL, 0, NULL, NULL, 0, NULL, true)) {
                m_RoutePos = point->m_Pos;
                m_RouteDirect = 0;
                return;
            }
        }
        if (m_RoutePointNo[0] != goalNo && m_RoutePointNo[1] != PathFinding::NO_POINT) {
            PATH_POINT *point = path->getPoint(m_RoutePointNo[1]);
            if (point && !ChkLine(from, point->m_Pos, NULL, NULL, 7, 0x60, NULL, 0, NULL, NULL, 0, NULL, true)) {
                m_RoutePos = point->m_Pos;
                m_RouteDirect = 0;
            }
        }
        return;
    }
    PATH_LINE *line = searchNearLine(from, 1);
    if (!line) {
        return;
    }
    m_RouteLineNo = line - path->getLine(0);
    PATH_POINT *start = path->getPoint(line->m_PointNo[0]);
    PATH_POINT *end = path->getPoint(line->m_PointNo[1]);
    if (!start || !end) {
        return;
    }
    m_RouteLength = path->search(m_RoutePointNo, 16, line->m_PointNo[0], goalPoint - path->getPoint(0), depth);
    if (m_RoutePointNo[1] == line->m_PointNo[1]) {
        memcpy(&m_RoutePointNo[0], &m_RoutePointNo[1], sizeof(int) * 15);
    }
    cVec normal = getLineNormal(start->m_Pos, end->m_Pos, from);
    m_RoutePos = getFootOnLine(start->m_Pos, end->m_Pos, from, from + normal);
    m_RouteDirect = 0;
    if (m_RoutePointNo[0] != PathFinding::NO_POINT) {
        PATH_POINT *point = path->getPoint(m_RoutePointNo[0]);
        if (point && !ChkLine(from, point->m_Pos, NULL, NULL, 7, 0x60, NULL, 0, NULL, NULL, 0, NULL, true)) {
            m_RoutePos = point->m_Pos;
            m_RouteDirect = 1;
        }
    }
}

u8 cGameObj::getRoutePos(cVec &pos) {
    pos = m_RoutePos;
    return m_RouteDirect;
}

INCLUDE_ASM(searchNearPoint__FRC4cVeci);

PATH_LINE *searchNearLine(const cVec &pos, int check) {
    PathFinding *path = Game.getPath();
    f32 dist[4] = {FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX};
    PATH_LINE *list[4];
    int no = 0;
    memset(list, 0, sizeof(list));
    for (int i = 0; i < path->m_LineNum; i++) {
        PATH_LINE *line = path->getLine(i);
        if (!bitCkTop(&line->m_Flag, PATH_LINE::ENABLE) && bitCkTop(&line->m_Flag, PATH_LINE::DISABLE)) {
            continue;
        }
        LenPosLineReslt result;
        f32 d = LengthPositionToGivenLine(pos, path->getPoint(line->m_PointNo[0])->m_Pos, path->getPoint(line->m_PointNo[1])->m_Pos, &result);
        if (d < dist[no]) {
            dist[no] = d;
            list[no] = line;
            no = 0;
            for (int j = 1; j < 4; j++) {
                if (dist[no] < dist[j]) {
                    no = j;
                }
            }
        }
    }
    if (check) {
        for (int i = 0; i < 4; i++) {
            if (list[i]) {
                PATH_POINT *start = path->getPoint(list[i]->m_PointNo[0]);
                PATH_POINT *end = path->getPoint(list[i]->m_PointNo[1]);
                LenPosLineReslt result;
                LengthPositionToGivenLine(pos, start->m_Pos, end->m_Pos, &result);
                if (result == LEN_POS_LINE_START) {
                    if (!ChkLine(pos, start->m_Pos, NULL, NULL, 7, 0x60, NULL, 0, NULL, NULL, 0, NULL, true)) {
                        continue;
                    }
                } else if (result == LEN_POS_LINE_END) {
                    if (!ChkLine(pos, end->m_Pos, NULL, NULL, 7, 0x60, NULL, 0, NULL, NULL, 0, NULL, true)) {
                        continue;
                    }
                } else {
                    cVec foot = getLineNormal(start->m_Pos, end->m_Pos, pos);
                    foot = getFootOnLine(start->m_Pos, end->m_Pos, pos, pos + foot);
                    if (!ChkLine(pos, foot, NULL, NULL, 7, 0x60, NULL, 0, NULL, NULL, 0, NULL, true)) {
                        continue;
                    }
                }
                list[i] = NULL;
                dist[i] = FLT_MAX;
            }
        }
    }
    no = 0;
    for (int i = 1; i < 4; i++) {
        if (dist[i] < dist[no]) {
            no = i;
        }
    }
    return list[no];
}

void KillMotionEffect(cGameObj *obj) {
    SEQ_DATA_HEADER_1 *seq = obj->field_0x42c;
    if (seq) {
        SEQ_EFFECT *effect = (SEQ_EFFECT *)((u8 *)seq + seq->m_EffectOfs);
        for (u32 i = 0; i < seq->m_EffectNum; i++, effect++) {
            if (effect->m_No != -1) {
                if (effect->m_Flag & 2) {
                    KillEffect(obj, effect->m_No, (eEspEraseMode)2);
                } else {
                    KillEffect(obj, effect->m_No, eEspEraseMode_0);
                }
            }
        }
    }
    if (obj->m_MotionEffNo != -1) {
        KillEffect(obj, obj->m_MotionEffNo, (eEspEraseMode)obj->m_MotionEffErase);
    }
    obj->m_MotionEffNo = -1;
    obj->m_MotionEffErase = 2;
}

void SetMotion(cGameObj *obj, u32 no, u32 blend, u32 flag, f32 frame, u16 mode, u16 keepEffect) {
    if (!keepEffect) {
        KillMotionEffect(obj);
    }
    setMotionInfo(obj, no, blend, flag, obj->m_MotionSpeed, frame, mode);
}

void SetMotionEffect(cGameObj *obj, eEffDataType type, eEffId id, int no, eEspEraseMode erase, cObj *parent) {
    tagEFF_PARAM param;
    obj->m_MotionEffNo = no;
    obj->m_MotionEffErase = erase;
    if (!parent) {
        if (obj && (obj->field_0x434 & 2)) {
            param.m_Flag |= 0x80;
            param.field_0x40 = obj->m_Scale.y;
        }
        SetEffect(type, id, obj, &param, no, obj);
    } else {
        if (obj) {
            param.field_0x40 = obj->m_Scale.y;
        }
        SetEffect(type, id, parent, &param, no, obj);
    }
}

void KillMotionEffectSub(cGameObj *obj) {
    SEQ_DATA_HEADER_1 *seq = obj->field_0x42c;
    if (seq) {
        SEQ_EFFECT *effect = (SEQ_EFFECT *)((u8 *)seq + seq->m_EffectOfs);
        for (u32 i = 0; i < seq->m_EffectNum; i++, effect++) {
            if (effect->m_No != -1) {
                if (effect->m_Flag & 2) {
                    KillEffect(obj, effect->m_No, (eEspEraseMode)2);
                } else {
                    KillEffect(obj, effect->m_No, eEspEraseMode_0);
                }
            }
        }
    }
    if (obj->m_MotionEffNo != -1) {
        KillEffect(obj, obj->m_MotionEffNo, (eEspEraseMode)obj->m_MotionEffErase);
    }
    obj->m_MotionEffNo = -1;
    obj->m_MotionEffErase = 2;
}

void cGameObj::fadeNearCamera(const cVec *pPos) {
    if (maskTest(Sys.m_Flag5e4[0], 0x20000000) || maskTest(Sys.m_Flag5e4[0], 0x40000000) || flagTest(Sys.m_Flag5e4[0], 6)) {
        m_Color.w = 1.0f;
        m_ModelFlag &= ~MODEL_FADE;
        return;
    }
    cCamera *camera = &CamManager.m_PlCamera;
    cPlBase *player = Getplayer();
    cVec camPos;
    if (!CamWork()) {
        return;
    }
    if (!pPos) {
        pPos = m_pPos;
    }
    camPos = CamWork()->m_Pos;
    f32 playerDist = fpuSqrt((camPos.x - player->m_pPos->x) * (camPos.x - player->m_pPos->x) + (camPos.z - player->m_pPos->z) * (camPos.z - player->m_pPos->z));
    f32 dist = fpuSqrt((camPos.x - pPos->x) * (camPos.x - pPos->x) + (camPos.z - pPos->z) * (camPos.z - pPos->z));
    f32 rate = dist - 2.0f;
    rate *= rate * rate;
    if (isIdInRange(m_Id, 0x200, 0x300)) {
        if (camPos.y > pPos->y + 1.7f) {
            rate = 1.0f;
        }
        if (CamWork() != camera) {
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

INCLUDE_ASM(__push_heap__H4ZP10NEAR_POINTZiZ10NEAR_POINTZ15NEAR_POINT_LESS_X01X11X11X21X31_v);

INCLUDE_ASM(__adjust_heap__H4ZP10NEAR_POINTZiZ10NEAR_POINTZ15NEAR_POINT_LESS_X01X11X11X21X31_v);

INCLUDE_ASM(__make_heap__H4ZP10NEAR_POINTZ15NEAR_POINT_LESSZ10NEAR_POINTZi_X01X01X11PX21PX31_v);

INCLUDE_ASM(sort_heap__H2ZP10NEAR_POINTZ15NEAR_POINT_LESS_X01X01X11_v);

INCLUDE_ASM(__partial_sort__H3ZP10NEAR_POINTZ10NEAR_POINTZ15NEAR_POINT_LESS_X01X01X01PX11X21_v);

INCLUDE_ASM(__unguarded_partition__H3ZP10NEAR_POINTZ10NEAR_POINTZ15NEAR_POINT_LESS_X01X01X11X21_X01);

INCLUDE_ASM(__introsort_loop__H4ZP10NEAR_POINTZ10NEAR_POINTZiZ15NEAR_POINT_LESS_X01X01PX11X21X31_v);

INCLUDE_ASM(__unguarded_linear_insert__H3ZP10NEAR_POINTZ10NEAR_POINTZ15NEAR_POINT_LESS_X01X11X21_v);

INCLUDE_ASM(__insertion_sort__H2ZP10NEAR_POINTZ15NEAR_POINT_LESS_X01X01X11_v);

INCLUDE_ASM(__unguarded_insertion_sort_aux__H3ZP10NEAR_POINTZ10NEAR_POINTZ15NEAR_POINT_LESS_X01X01PX11X21_v);

INCLUDE_ASM(__final_insertion_sort__H2ZP10NEAR_POINTZ15NEAR_POINT_LESS_X01X01X11_v);
