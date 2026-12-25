/* 78.45% (84.8% before the one-byte bool). The game joins the three calls of ChkLine to one, ours keeps two; getPoint() as in searchRoute.
   Not compared yet with the getter as `if (isInRange(..) == false) return 0;`, which gives the bnel of the game in searchNearPoint. Needs cGame.h, cCollisionScroll.h, motion_math.h. */
#define FLT_MAX 3.4028235e+38f

/* whether something of the scenery stands between two places */
inline int isBlocked(const cVec &from, const cVec &to) {
    return ChkLine(from, to, NULL, NULL, 7, 0x60, NULL, 0, NULL, NULL, 0, NULL, true);
}

/* The nearest line of the net of ways. check: nothing stands between it and pos. */
PATH_LINE *searchNearLine(const cVec &pos, int check) {
    PathFinding *path = Game.getPath();
    f32 dist[4] = {FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX};
    PATH_LINE *list[4];
    int farthest = 0;
    memset(list, 0, sizeof(list));
    for (int i = 0; i < path->m_LineNum; i++) {
        PATH_LINE *line = path->getLine(i);
        if (!(line->m_Flag & PATH_LINE::ENABLE) && (line->m_Flag & PATH_LINE::DISABLE)) {
            continue;
        }
        LenPosLineReslt result;
        f32 d = LengthPositionToGivenLine(pos, path->getPoint(line->m_PointNo[0])->m_Pos, path->getPoint(line->m_PointNo[1])->m_Pos, &result);
        if (d < dist[farthest]) {
            dist[farthest] = d;
            list[farthest] = line;
            farthest = 0;
            for (int j = 1; j < 4; j++) {
                if (dist[farthest] < dist[j]) {
                    farthest = j;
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
                int hit;
                if (result == LEN_POS_LINE_START) {
                    hit = isBlocked(pos, start->m_Pos);
                } else if (result == LEN_POS_LINE_END) {
                    hit = isBlocked(pos, end->m_Pos);
                } else {
                    cVec foot = getLineNormal(start->m_Pos, end->m_Pos, pos);
                    foot = getFootOnLine(start->m_Pos, end->m_Pos, pos, pos + foot);
                    hit = isBlocked(pos, foot);
                }
                if (hit) {
                    list[i] = NULL;
                    dist[i] = FLT_MAX;
                }
            }
        }
    }
    int nearest = 0;
    for (int i = 1; i < 4; i++) {
        if (dist[i] < dist[nearest]) {
            nearest = i;
        }
    }
    return list[nearest];
}
