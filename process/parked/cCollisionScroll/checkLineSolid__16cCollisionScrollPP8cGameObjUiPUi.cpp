/* 97.79%, ours 680, original 680: 18 registers.
   What brought it from 71.60%: a pointer to the corners in both cases, and the numbers of the corners 1 and 3 of the box read through an inline function
   (at(): the address of s_BoxFace[0][1] then lives one instruction longer, so loop.c takes it out of the loop; without that 90.59%).
   Stuck: the 1 of the last `m_IsHit = true` gets $v1, needs $v0, in the case of the board and in that of the box; everything behind it is turned by it.
   It is reload's round of $v0, $v1, $a0: in the game two reloads more (or one less) stand between the last `lw $v0, 0xB8($sp)` and that store, and leave no code.
   One guess explains both places: a piece of the tail stands twice in the source and is joined after the registers are given; then s_BoxFace[i][1] and [3] would
   have a third use and need no at().
   Excluded: forms of m_IsHit = true (setter, local, |=), another order of m_DistMin and m_HitPos, the edges in a function (calcNormal(), with an array),
   s_BoardFace through at(), s_BoxFace[0][i * 4 + n]. Also excluded (31 December 2026): m_IsHit = true in the arms of m_IsFirst and of m_Dist < m_DistMin, 49 mixtures of both cases (each gives a jump more);
   `.v` for the vectors in the calls, all 128 mixtures (no difference). The second place shows again in front of the loop of the box (0x574: the round of the addresses 0x90, 0x70, 0x10, m_Dir).
   With m_IsHit = true once more behind `m_To = m_HitPos` of the board (98.39%, one jump too many) only these stores differ. Next: which statement could stand twice.
   To compile: the text without this comment behind a line `//== base`, try.py --variants. */
inline int at(const int *p, int i) { return p[i]; }

void cCollisionScroll::checkLineSolid(cGameObj **ppObj, u32 objMax, u32 *pObjNum) {
    cVec hit;
    if (pObjNum) {
        *pObjNum = 0;
    }
    for (cCollisionScrollSolid *pSolid = m_pSolid; pSolid; pSolid = pSolid->m_pNext) {
        if (!bitTest(pSolid->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE)) {
            continue;
        }
        if (!isOverlap(m_CheckMin, m_CheckMax, pSolid->m_Min, pSolid->m_Max)) {
            continue;
        }
        switch (pSolid->m_Type) {
        case cCollisionScrollSolid::TYPE_BOARD: {
            cCollisionScrollBoard *p = (cCollisionScrollBoard *)pSolid;
            AK_HIT_INFO *pInfo = &p->m_Attr;
            if (!(pInfo->m_Kind & m_Mask)) {
                break;
            }
            if (pInfo->m_Flag & m_NoMask) {
                break;
            }
            const cVec *pCorner = p->m_Corner;
            cVec pos[4];
            pos[0] = pCorner[s_BoardFace[0]];
            pos[1] = pCorner[s_BoardFace[1]];
            pos[2] = pCorner[s_BoardFace[2]];
            pos[3] = pCorner[s_BoardFace[3]];
            cVec normal;
            {
                cVec edge[2];
                sceVu0Normalize(edge[0], pos[1] - pos[0]);
                sceVu0Normalize(edge[1], pos[3] - pos[0]);
                sceVu0OuterProduct(normal, edge[0], edge[1]);
            }
            if (sceVu0InnerProduct(m_Dir, normal) < 0.0f) {
                if (LineSquare(m_From, m_To, pos, normal, &hit)) {
                    addInfo(pInfo);
                    if (ppObj && pObjNum && objMax) {
                        if (m_IsFirst) {
                            if (p->m_pObj) {
                                ppObj[0] = (cGameObj *)p->m_pObj;
                                *pObjNum = 1;
                            }
                        } else if (*pObjNum < objMax) {
                            if (p->m_pObj) {
                                ppObj[*pObjNum] = (cGameObj *)p->m_pObj;
                                (*pObjNum)++;
                            }
                        }
                    }
                    m_Dist = getDistSq(m_From, hit);
                    if (m_Dist < m_DistMin) {
                        cVec edge[2];
                        edge[0] = pCorner[s_BoardFace[1]] - pCorner[s_BoardFace[0]];
                        edge[1] = pCorner[s_BoardFace[3]] - pCorner[s_BoardFace[0]];
                        sceVu0OuterProduct(m_HitNormal, edge[0], edge[1]);
                        sceVu0Normalize(m_HitNormal, m_HitNormal);
                        m_DistMin = m_Dist;
                        m_HitPos = hit;
                        if (m_IsFirst) {
                            m_To = m_HitPos;
                        }
                    }
                    m_IsHit = true;
                }
            }
            break;
        }
        case cCollisionScrollSolid::TYPE_BOX: {
            cCollisionScrollBox *p = (cCollisionScrollBox *)pSolid;
            for (u32 i = 0; i < cCollisionScrollBox::FACE_NUM; i++) {
                AK_HIT_INFO *pInfo = &p->m_Attr[i];
                if (!(pInfo->m_Kind & m_Mask)) {
                    continue;
                }
                if (pInfo->m_Flag & m_NoMask) {
                    continue;
                }
                const cVec *pCorner = p->m_Corner;
            cVec pos[4];
                pos[0] = pCorner[s_BoxFace[i][0]];
                pos[1] = pCorner[at(&s_BoxFace[0][1], i * 4)];
                pos[2] = pCorner[s_BoxFace[i][2]];
                pos[3] = pCorner[at(&s_BoxFace[0][3], i * 4)];
                cVec normal;
                {
                    cVec edge[2];
                    sceVu0Normalize(edge[0], pos[1] - pos[0]);
                    sceVu0Normalize(edge[1], pos[3] - pos[0]);
                    sceVu0OuterProduct(normal, edge[0], edge[1]);
                }
                if (sceVu0InnerProduct(m_Dir, normal) < 0.0f) {
                    if (LineSquare(m_From, m_To, pos, normal, &hit)) {
                        addInfo(pInfo);
                        if (ppObj && pObjNum && objMax) {
                            if (m_IsFirst) {
                                if (p->m_pObj) {
                                    ppObj[0] = (cGameObj *)p->m_pObj;
                                    *pObjNum = 1;
                                }
                            } else if (*pObjNum < objMax) {
                                bool isNew = true;
                                for (u32 j = 0; j < *pObjNum; j++) {
                                    if (ppObj[j] == p->m_pObj) {
                                        isNew = false;
                                        break;
                                    }
                                }
                                if (isNew && p->m_pObj) {
                                    ppObj[*pObjNum] = (cGameObj *)p->m_pObj;
                                    (*pObjNum)++;
                                }
                            }
                        }
                        m_Dist = getDistSq(m_From, hit);
                        if (m_Dist < m_DistMin) {
                            cVec edge[2];
                            edge[0] = pCorner[s_BoxFace[i][1]] - pCorner[s_BoxFace[i][0]];
                            edge[1] = pCorner[s_BoxFace[i][3]] - pCorner[s_BoxFace[i][0]];
                            sceVu0OuterProduct(m_HitNormal, edge[0], edge[1]);
                            sceVu0Normalize(m_HitNormal, m_HitNormal);
                            m_DistMin = m_Dist;
                            m_HitPos = hit;
                            if (m_IsFirst) {
                                m_To = m_HitPos;
                            }
                        }
                        m_IsHit = true;
                    }
                }
            }
            break;
        }
        }
    }
}
