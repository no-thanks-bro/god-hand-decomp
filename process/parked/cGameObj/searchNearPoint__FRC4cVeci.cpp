/* 97.70% now (fpuAbs() is allowed); only point 2 is left. Five of the eleven functions of sort() match.
   The other six: the game loads a NEAR_POINT argument from the stack in two halves (lwu, lwu, dsll32, or), ours with one ld. Excluded on small tests: 60 forms of the type (packed, bit fields, base classes,
   unions, nested, volatile, const members, operator=, conversion) and 30 options. In the compiler the 64 bits are read as one whenever the argument stands in memory; with a constructor or a base class
   the type goes by address. The two halves come only where a function returns the type by value (cSescr, 0x2c7e30), so perhaps an inline function that returns it stands in between.
   93.09% with the test in PathFinding::getPoint() written `if (isInRange(no, 0, m_PointNum) == false) return 0;` (90.32% with `!isInRange(..)`; `if (isInRange(..)) return &..;` and ?: 91.24%).
   Needs cGame.h, cCollisionScroll.h, PathFinding.h. Open:
   1. abs.s of the height stands in front of the load of list[farthest].m_Dist, ours behind the first branch: solved by the helper of process/leads/asm_abs.md
      in place of fabsf (90.32% -> 94.93% with `!isInRange(..)`).
   2. the copy of the list to $a0 in front of the loop of __lg() (slot of `beq first, last`); ours makes it at the call. Not tried: other forms of sort() and __lg().
   The eleven functions of sort() (stl_algo.h) can only land together with this one. With the comparison below __push_heap and __final_insertion_sort match, which never did before;
   it needs both the empty base class (else __final_insertion_sort passes 0) and the operator< (else __push_heap has one `andi` too many).
   Left with it: sort_heap, __partial_sort, __unguarded_insertion_sort_aux, __make_heap, __adjust_heap, __introsort_loop: the game copies a NEAR_POINT to an argument with lw, lwu, dsll32, ours with one ld
   (excluded: a constructor, a copy constructor or an operator= of NEAR_POINT, all worse; next: *x in place of T(*x) in stl_algo.h). */
#include "stl_algo.h"
/* a point of the net of ways and how far away it is, squared */
struct NEAR_POINT {
    PATH_POINT *m_pPoint;
    f32 m_Dist;
};
inline bool operator<(const NEAR_POINT &a, const NEAR_POINT &b) { return a.m_Dist < b.m_Dist; }
template <class Arg1, class Arg2, class Result>
struct binary_function {
};
struct NEAR_POINT_LESS : public binary_function<NEAR_POINT, NEAR_POINT, bool> {
    bool operator()(const NEAR_POINT &a, const NEAR_POINT &b) const { return a < b; }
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
        f32 height = fpuAbs(point->m_Pos.y - pos.y);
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
