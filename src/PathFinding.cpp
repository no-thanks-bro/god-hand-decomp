#include <new>
#include <string.h>

#include "PathFinding.h"

PathFinding::PathFinding() {
    m_IsCopy = 0;
    m_pLine = 0;
    m_pPoint = 0;
}

void PathFinding::init() {
    m_LineNum = 0;
    m_PointNum = 0;
    m_LineNoNum = 0;
}

f32 PathFinding::search(int *pPointNo, u32 max, int start, int goal, int depth) {
    f32 result = 0.0f;
    bool isFound = false;
    int route[depth];
    int lineNo[depth];
    bool isUsed[m_PointNum];
    f32 length[m_PointNum];

    if (start == goal) {
        if (max > 0) {
            pPointNo[0] = goal;
        }
        if (max > 1) {
            pPointNo[1] = NO_POINT;
        }
        return result;
    }
    for (int i = 0; i < m_PointNum; i++) {
        isUsed[i] = false;
        length[i] = 3.402823466e38f;
    }
    route[0] = start;
    lineNo[0] = -1;
    u32 num = 1;
    result = 0.0f;
    f32 len = result;
    while (1) {
        int no = route[num - 1];
        PATH_POINT *point = &m_pPoint[no];
        isUsed[no] = true;
        length[no] = len;
        lineNo[num - 1]++;
        if (no == goal || lineNo[num - 1] >= point->m_LineNum) {
            if (no == goal) {
                isFound = true;
                memcpy(pPointNo, route, min(num + 1, max) * sizeof(int));
                result = len;
            }
            isUsed[no] = false;
            route[num] = NO_POINT;
            num--;
            if (num == 0) {
                break;
            }
            len = length[route[num - 1]];
        } else {
            PATH_LINE *pLine = &m_pLine[point->m_pLineNo[lineNo[num - 1]]];
            if (!bitCkTop(&pLine->m_Flag, PATH_LINE::ENABLE) && bitCkTop(&pLine->m_Flag, PATH_LINE::DISABLE)) {
                continue;
            }
            if (bitCkTop(&pLine->m_Flag, PATH_LINE::ONE_WAY) && pLine->m_PointNo[1] == no) {
                continue;
            }
            int next = pLine->getOther(no);
            if (isUsed[next] == true) {
                continue;
            }
            f32 nextLen = len + pLine->m_Length;
            if (length[next] < nextLen) {
                continue;
            }
            if (num < depth - 1) {
                route[num] = next;
                route[num + 1] = NO_POINT;
                lineNo[num] = -1;
                len = nextLen;
                num++;
            }
        }
    }
    if (!isFound) {
        result = 3.402823466e38f;
    }
    return result;
}

/* The number of the nearest point. GUESS: nothing calls this function, all that is left of it in the game is its number, the largest f32 */
int PathFinding::getNearPoint(const cVec &pos) {
    int nearNo = NO_POINT;
    f32 dist = 3.402823466e38f;
    int num = m_PointNum;
    for (int i = 0; i < num; i++) {
        f32 pointDist = capVu0LengthAB(m_pPoint[i].m_Pos, pos);
        if (pointDist < dist) {
            dist = pointDist;
            nearNo = i;
        }
    }
    return nearNo;
}

/* The same without the height. GUESS: nothing calls this function, all that is left of it in the game is its number, the largest f32 */
int PathFinding::getNearPointXZ(const cVec &pos) {
    int nearNo = NO_POINT;
    f32 dist = 3.402823466e38f;
    int num = m_PointNum;
    for (int i = 0; i < num; i++) {
        f32 pointDist = capVu0MagnitudeXZ(m_pPoint[i].m_Pos, pos);
        if (pointDist < dist) {
            dist = pointDist;
            nearNo = i;
        }
    }
    return nearNo;
}

void PathFinding::setData(void *pData) {
    if (pData) {
        if (memcmp(pData, "PFD2", 4) == 0) {
            setData((HEAD *)((u8 *)pData + 4), (u8 *)pData + 0x20);
        }
    }
}

void PathFinding::setData(HEAD *pHead, u8 *pData) {
    if (!m_IsCopy) {
        m_pPoint = (PATH_POINT *)(pData + pHead->ofsPoint);
        m_pLine = (PATH_LINE *)(pData + pHead->ofsLine);
        m_pLineNo = (u16 *)(pData + pHead->ofsLineNo);
    } else {
        memcpy(m_pPoint, pData + pHead->ofsPoint, pHead->pointNum * sizeof(PATH_POINT));
        memcpy(m_pLine, pData + pHead->ofsLine, pHead->lineNum * sizeof(PATH_LINE));
        memcpy(m_pLineNo, pData + pHead->ofsLineNo, pHead->lineNoNum * sizeof(u16));
    }
    m_PointNum = pHead->pointNum;
    m_LineNum = pHead->lineNum;
    m_LineNoNum = pHead->lineNoNum;
    for (int i = 0; i < m_PointNum; i++) {
        m_pPoint[i].m_pLineNo = (u16 *)((u32)m_pPoint[i].m_pLineNo + (u32)m_pLineNo);
    }
}
