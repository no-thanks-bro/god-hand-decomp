/* without -mvu0-use-vf0-vf15 this text matches, with it 98.7%. It was fitted to the shorter loops that the compiler takes without the option
   (tools/loops.py: the threshold is 79 now, it was 64), so an odd form in it may be wrong. Earlier texts: git log -p of the source file. */
void cCollisionScroll::checkSphereSolid(cObj *pObj) {
    cVec nearest;
    for (cCollisionScrollSolid *pSolid = m_pSolid; pSolid; pSolid = pSolid->m_pNext) {
        if (!bitTest(pSolid->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE)) {
            continue;
        }
        m_CheckMin = cVec(m_HitPos.x - m_Radius, m_HitPos.y - m_Radius, m_HitPos.z - m_Radius);
        m_CheckMax = cVec(m_HitPos.x + m_Radius, m_HitPos.y + m_Radius, m_HitPos.z + m_Radius);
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
            const cVec *pos[4] = { &p->m_Corner[s_BoardFace[0]], &p->m_Corner[s_BoardFace[1]], &p->m_Corner[s_BoardFace[2]], &p->m_Corner[s_BoardFace[3]] };
            cVec normal;
            sceVu0OuterProduct(normal, *pos[1] - *pos[0], *pos[3] - *pos[0]);
            sceVu0Normalize(normal, normal);
            cVec dir[4];
            dir[0] = (*pos[0] - m_HitPos).normalize();
            dir[1] = (*pos[1] - m_HitPos).normalize();
            dir[2] = (*pos[2] - m_HitPos).normalize();
            dir[3] = (*pos[3] - m_HitPos).normalize();
            if (sceVu0InnerProduct(normal, dir[0]) >= 0.0f && sceVu0InnerProduct(normal, dir[1]) >= 0.0f && sceVu0InnerProduct(normal, dir[2]) >= 0.0f && sceVu0InnerProduct(normal, dir[3]) >= 0.0f) {
                break;
            }
            if (SphereSquare(m_HitPos, m_Radius, *pos[0], *pos[1], *pos[2], *pos[3], &nearest)) {
                f32 dist = (m_HitPos.x - nearest.x) * (m_HitPos.x - nearest.x) + (m_HitPos.z - nearest.z) * (m_HitPos.z - nearest.z);
                nearest.y = m_SpherePos.y;
                f32 push[4];
                sceVu0SubVector(push, nearest, m_HitPos);
                sceVu0ScaleVector(push, push, m_Radius);
                sceVu0DivVector(push, push, fpuSqrt(dist));
                sceVu0SubVector(push, nearest, push);
                m_HitPos = push;
                if (m_ppInfo) {
                    if (m_InfoNum < m_InfoMax) {
                        m_ppInfo[m_InfoNum] = pInfo;
                        m_InfoNum++;
                    }
                }
                p->addTouch(pObj);
                m_IsHit = true;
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
                const cVec *pos[4] = { &p->m_Corner[s_BoxFace[i][0]], &p->m_Corner[s_BoxFace[i][1]], &p->m_Corner[s_BoxFace[i][2]], &p->m_Corner[s_BoxFace[i][3]] };
                cVec normal;
                sceVu0OuterProduct(normal, *pos[1] - *pos[0], *pos[3] - *pos[0]);
                sceVu0Normalize(normal, normal);
                cVec dir[4];
                dir[0] = (*pos[0] - m_HitPos).normalize();
                dir[1] = (*pos[1] - m_HitPos).normalize();
                dir[2] = (*pos[2] - m_HitPos).normalize();
                dir[3] = (*pos[3] - m_HitPos).normalize();
                if (sceVu0InnerProduct(normal, dir[0]) >= 0.0f && sceVu0InnerProduct(normal, dir[1]) >= 0.0f && sceVu0InnerProduct(normal, dir[2]) >= 0.0f && sceVu0InnerProduct(normal, dir[3]) >= 0.0f) {
                    continue;
                }
                if (SphereSquare(m_HitPos, m_Radius, *pos[0], *pos[1], *pos[2], *pos[3], &nearest)) {
                    f32 dist = (m_HitPos.x - nearest.x) * (m_HitPos.x - nearest.x) + (m_HitPos.z - nearest.z) * (m_HitPos.z - nearest.z);
                    nearest.y = m_SpherePos.y;
                    f32 push[4];
                    sceVu0SubVector(push, nearest, m_HitPos);
                    sceVu0ScaleVector(push, push, m_Radius);
                    sceVu0DivVector(push, push, fpuSqrt(dist));
                    sceVu0SubVector(push, nearest, push);
                    m_HitPos = push;
                    if (m_ppInfo) {
                        if (m_InfoNum < m_InfoMax) {
                            m_ppInfo[m_InfoNum] = pInfo;
                            m_InfoNum++;
                        }
                    }
                    p->addTouch(pObj);
                    m_IsHit = true;
                }
            }
            break;
        }
        }
    }
}
