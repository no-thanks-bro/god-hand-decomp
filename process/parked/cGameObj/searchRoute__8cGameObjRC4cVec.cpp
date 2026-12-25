/* 56.65% (60.3% with a bool of four bytes and an inline range test that ended in `return 0`). Flow at the tests of getPoint(): the game has bnel behind andi 0xff, 92 blocks.
   Next: the form of PathFinding::getPoint / getLine with the one-byte bool.
   Not compared yet with the getter as `if (isInRange(..) == false) return 0;`, which gives the bnel of the game in searchNearPoint. Needs cGame.h, cCollisionScroll.h, motion_math.h. */
/* whether something of the scenery stands between two places */
inline int isBlocked(const cVec &from, const cVec &to) {
    return ChkLine(from, to, NULL, NULL, 7, 0x60, NULL, 0, NULL, NULL, 0, NULL, true);
}

void cGameObj::searchRoute(const cVec &goalPos) {
    cVec goal = goalPos + cVec(0.0f, Game.m_PathHeight, 0.0f);
    m_RoutePos = goal;
    m_RouteDirect = 1;
    cVec from = *m_pPos + cVec(0.0f, Game.m_PathHeight, 0.0f);
    f32 length = sqrtf(capVu0LengthSq(from - goal));
    int depth = 16;
    if (length >= 30.0f) {
        depth = (int)((length - 30.0f) * 0.25f) + 16;
        if (depth >= 64) {
            depth = 64;
        }
    }
    if (fabsf(goalPos.y - m_pPos->y) > 3.0f) {
        depth = depth * 24 / 16;
    }
    if (Sys.m_RoomNo == 0x300) {
        depth = depth * 20 / 16;
    } else if (Sys.m_RoomNo == 0x700) {
        depth = depth / 2;
    }
    PATH_POINT *goalPoint;
    if (!isBlocked(from, goal) || !(goalPoint = searchNearPoint(goal, 1))) {
        m_RouteDirect = 1;
        m_RouteLength = length;
        return;
    }
    PathFinding *path = Game.getPath();
    PATH_POINT *startPoint = searchNearPoint(from, 1);
    u16 startNo = PathFinding::NO_POINT;
    if (startPoint) {
        startNo = startPoint - path->getPoint(0);
    }
    if (startPoint) {
        m_RoutePos = startPoint->m_Pos;
        m_RouteLength = length;
        m_RouteDirect = 0;
        int goalNo = goalPoint - path->getPoint(0);
        m_RouteLength = path->search(m_RoutePointNo, 16, startNo, goalNo, depth);
        PATH_POINT *point = path->getPoint(m_RoutePointNo[0]);
        if (!point || m_RoutePointNo[0] == goalNo) {
            m_RoutePos = goal;
            m_RouteDirect = 1;
            return;
        }
        m_RoutePos = point->m_Pos;
        m_RouteDirect = 0;
        if (m_RoutePointNo[0] != goalNo && m_RoutePointNo[1] != goalNo && m_RoutePointNo[2] != PathFinding::NO_POINT) {
            point = path->getPoint(m_RoutePointNo[2]);
            if (point && !isBlocked(from, point->m_Pos)) {
                m_RoutePos = point->m_Pos;
                m_RouteDirect = 0;
                return;
            }
        }
        if (m_RoutePointNo[0] != goalNo && m_RoutePointNo[1] != PathFinding::NO_POINT) {
            point = path->getPoint(m_RoutePointNo[1]);
            if (point && !isBlocked(from, point->m_Pos)) {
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
        if (point && !isBlocked(from, point->m_Pos)) {
            m_RoutePos = point->m_Pos;
            m_RouteDirect = 1;
        }
    }
}
