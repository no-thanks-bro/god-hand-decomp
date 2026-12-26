/* 71.60%, ours 683, original 680.
   Next: the game takes the addresses of s_BoxFace[0][1] and [0][3] apart: another form of the index. */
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
            cVec pos[4];
            pos[0] = p->m_Corner[s_BoardFace[0]];
            pos[1] = p->m_Corner[s_BoardFace[1]];
            pos[2] = p->m_Corner[s_BoardFace[2]];
            pos[3] = p->m_Corner[s_BoardFace[3]];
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
                        edge[0] = p->m_Corner[s_BoardFace[1]] - p->m_Corner[s_BoardFace[0]];
                        edge[1] = p->m_Corner[s_BoardFace[3]] - p->m_Corner[s_BoardFace[0]];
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
                cVec pos[4];
                pos[0] = p->m_Corner[s_BoxFace[i][0]];
                pos[1] = p->m_Corner[s_BoxFace[i][1]];
                pos[2] = p->m_Corner[s_BoxFace[i][2]];
                pos[3] = p->m_Corner[s_BoxFace[i][3]];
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
                            edge[0] = p->m_Corner[s_BoxFace[i][1]] - p->m_Corner[s_BoxFace[i][0]];
                            edge[1] = p->m_Corner[s_BoxFace[i][3]] - p->m_Corner[s_BoxFace[i][0]];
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
