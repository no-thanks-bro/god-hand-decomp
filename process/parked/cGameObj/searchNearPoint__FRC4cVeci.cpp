/* 90.32% (93.1% before the one-byte bool). Open: fabsf stands behind the load of the distance to compare with; the copy of the list in $a0 in front of __lg(); getPoint().
   Nine of the eleven functions of sort() (stl_algo.h) match in the same file; they can only land together with this one. The other two:
   __push_heap: 39 of 39 instructions, 9 other registers when the test gives an int, one `andi` too many when it gives a bool;
   __final_insertion_sort: the game keeps the comparison (empty, in $s2) for the calls, ours passes 0. */
#include "stl_algo.h"
/* a point of the net of ways and how far away it is, squared */
struct NEAR_POINT {
    PATH_POINT *m_pPoint;
    f32 m_Dist;
};
struct NEAR_POINT_LESS {
    bool operator()(const NEAR_POINT &a, const NEAR_POINT &b) const { return a.m_Dist < b.m_Dist; }
};

/* whether something of the scenery stands between two places */
inline int isBlocked(const cVec &from, const cVec &to) {
    return ChkLine(from, to, NULL, NULL, 7, 0x60, NULL, 0, NULL, NULL, 0, NULL, true);
}

/* The nearest point of the net of ways on the height of pos. check: nothing stands between the two. */
PATH_POINT *searchNearPoint(const cVec &pos, int check) {
    PathFinding *path = Game.getPath();
    NEAR_POINT list[8];
    int farthest = 0;
    for (int i = 0; i < 8; i++) {
        list[i].m_pPoint = NULL;
        list[i].m_Dist = 600.0f * 600.0f;
    }
    for (int i = 0; i < path->m_PointNum; i++) {
        PATH_POINT *point = path->getPoint(i);
        f32 dist = capVu0LengthSq(point->m_Pos - pos);
        f32 height = fabsf(point->m_Pos.y - pos.y);
        if (dist < list[farthest].m_Dist && height < 1.0f) {
            list[farthest].m_pPoint = point;
            list[farthest].m_Dist = dist;
            farthest = 0;
            for (int j = 1; j < 8; j++) {
                if (list[farthest].m_Dist < list[j].m_Dist) {
                    farthest = j;
                }
            }
        }
    }
    sort(list, list + 8, NEAR_POINT_LESS());
    if (check) {
        for (int i = 0; i < 4; i++) {
            if (list[i].m_pPoint && isBlocked(pos, list[i].m_pPoint->m_Pos)) {
                list[i].m_pPoint = NULL;
            }
        }
    }
    bool found = false;
    for (int i = 0; i < 4; i++) {
        if (list[i].m_pPoint) {
            found = true;
        }
    }
    if (!found) {
        for (int i = 4; i < 8; i++) {
            if (list[i].m_pPoint && isBlocked(pos, list[i].m_pPoint->m_Pos)) {
                list[i].m_pPoint = NULL;
            }
        }
    } else {
        for (int i = 4; i < 8; i++) {
            list[i].m_pPoint = NULL;
        }
    }
    for (int i = 0; i < 8; i++) {
        if (list[i].m_pPoint) {
            return list[i].m_pPoint;
        }
    }
    return NULL;
}
