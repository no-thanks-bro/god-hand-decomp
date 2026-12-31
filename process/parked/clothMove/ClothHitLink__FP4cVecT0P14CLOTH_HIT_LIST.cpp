/* without -mvu0-use-vf0-vf15 this text matches, with it 99.1%. It was fitted to the shorter loops that the compiler takes without the option
   (tools/loops.py: the threshold is 79 now, it was 64), so an odd form in it may be wrong. Earlier texts: git log -p of the source file. */
void ClothHitLink(cVec *posA, cVec *posB, CLOTH_HIT_LIST *list) {
    cVec from;
    cVec to;
    cVec line;
    cVec dir;
    f32 distanceSq;
    if (!list) {
        return;
    }
    from = *posB;
    to = *posA;
    line = to - from;
    line.x = to.x - from.x;
    line.y = to.y - from.y;
    line.z = to.z - from.z;
    if (line.x == 0.0f && line.y == 0.0f && line.z == 0.0f) {
        line.y = 1.0f;
    }
    dir = line.normalize();
    f32 lengthSq = line.x * line.x + line.y * line.y + line.z * line.z;
    f32 length = fpuSqrt(lengthSq);
    if (length == 0.0f) {
        return;
    }
    f32 lengthSqInv = 1.0f / lengthSq;
    CLOTH_HIT *hit = list->m_pHit - 1;
    u32 num = list->m_Num;
    while (num--) {
        hit++;
        if (hit->m_Type == CLOTH_COLLISION::BALL) {
            cVec push;
            f32 radiusSq = hit->m_Radius * hit->m_Radius;
            f32 dot = (hit->m_Pos[0] - from.x) * line.x;
            dot += (hit->m_Pos[1] - from.y) * line.y;
            dot += (hit->m_Pos[2] - from.z) * line.z;
            f32 rate = dot * lengthSqInv;
            push.x = dir.x * rate + from.x - hit->m_Pos[0];
            push.y = dir.y * rate + from.y - hit->m_Pos[1];
            push.z = dir.z * rate + from.z - hit->m_Pos[2];
            distanceSq = push.x * push.x + push.y * push.y + push.z * push.z;
            if (distanceSq >= radiusSq) {
                continue;
            }
            f32 fromSq = (hit->m_Pos[0] - from.x) * (hit->m_Pos[0] - from.x);
            fromSq += (hit->m_Pos[1] - from.y) * (hit->m_Pos[1] - from.y);
            fromSq += (hit->m_Pos[2] - from.z) * (hit->m_Pos[2] - from.z);
            f32 toSq = (hit->m_Pos[0] - to.x) * (hit->m_Pos[0] - to.x);
            toSq += (hit->m_Pos[1] - to.y) * (hit->m_Pos[1] - to.y);
            toSq += (hit->m_Pos[2] - to.z) * (hit->m_Pos[2] - to.z);
            if (fromSq > radiusSq && toSq > radiusSq) {
                if (dot < 0.0f || dot >= lengthSq) {
                    continue;
                }
            }
            distanceSq = hit->m_Radius - fpuSqrt(distanceSq);
            if (push.x == 0.0f && push.y == 0.0f && push.z == 0.0f) {
                push.y = 1.0f;
            }
            push = push.normalize();
            push.x *= distanceSq;
            push.y *= distanceSq;
            push.z *= distanceSq;
            from.x += push.x;
            from.y += push.y;
            from.z += push.z;
            to.x += push.x;
            to.y += push.y;
            to.z += push.z;
        } else {
            cVec localFrom;
            cVec localTo;
            cVec flat;
            cVec localDir;
            cVec push;
            localFrom = *(cMatrix *)hit->m_MtxInv * from;
            localTo = *(cMatrix *)hit->m_MtxInv * to;
            flat.x = localTo.x - localFrom.x;
            flat.y = 0.0f;
            flat.z = localTo.z - localFrom.z;
            localDir.x = localTo.x - localFrom.x;
            localDir.y = localTo.y - localFrom.y;
            localDir.z = localTo.z - localFrom.z;
            f32 radiusSq = hit->m_Radius * hit->m_Radius;
            f32 dot = -localFrom.x * flat.x;
            dot += -localFrom.z * flat.z;
            f32 flatSq = flat.x * flat.x + flat.z * flat.z;
            f32 fromSq = localFrom.x * localFrom.x + localFrom.z * localFrom.z;
            f32 toSq = localTo.x * localTo.x + localTo.z * localTo.z;
            if (fromSq > radiusSq && toSq > radiusSq) {
                if (dot < 0.0f || dot >= flatSq) {
                    continue;
                }
            }
            f32 rate = dot / flatSq;
            if (flat.x == 0.0f && flat.z == 0.0f) {
                flat.x = 1.0f;
            }
            localDir = localDir.normalize();
            push.x = localDir.x * rate + localFrom.x;
            push.y = localDir.y * rate + localFrom.y;
            push.z = localDir.z * rate + localFrom.z;
            if (push.y < 0.0f || push.y > hit->m_Length) {
                continue;
            }
            push.y = 0.0f;
            distanceSq = push.x * push.x + push.z * push.z;
            if (distanceSq >= hit->m_Radius * hit->m_Radius) {
                continue;
            }
            distanceSq = hit->m_Radius - fpuSqrt(distanceSq);
            if (push.x == 0.0f && push.y == 0.0f && push.z == 0.0f) {
                continue;
            }
            push = push.normalize();
            push.x *= distanceSq;
            push.y *= distanceSq;
            push.z *= distanceSq;
            localFrom.x += push.x;
            localFrom.y += push.y;
            localFrom.z += push.z;
            localTo.x += push.x;
            localTo.y += push.y;
            localTo.z += push.z;
            from = *(cMatrix *)hit->m_Mtx * localFrom;
            to = *(cMatrix *)hit->m_Mtx * localTo;
        }
    }
    *posB = from;
    *posA = to;
}
