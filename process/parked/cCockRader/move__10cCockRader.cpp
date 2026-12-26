/* 81%, 398 of 401 instructions. The loop pass must take ~cIDWork::HIDE (savings 2, life 2) out of the loop, as the constants 5, 6, 1, 4 and -1.0f;
   in the game it is a stack slot (0xA8). tools/loops.py shows it. Everything else follows from the registers of that.
   Excluded: one pointer for both arrows (the constant stays too), the arrow in three arms (moved, but 6.0f then stays inside).
   The four numbers of a mark are not joined to a range because they are read through a getter. Next: what makes the second run of the pass see
   fewer than 294 instructions, and what begins the statement with the division by 2.5f (nop; nop). */
/* where each mark lies in the picture: left, top, right, bottom */
static const f32 s_MarkUv[cCockRader::MARK_NUM][4] = {
    {0.875f, 0.125f, 0.99f, 0.1875f},
    {0.87f, 0.5574f, 0.99f, 0.6164f},
    {0.875f, 0.1875f, 0.99f, 0.25f},
    {0.875f, 0.0f, 0.99f, 0.0625f},
    {0.855f, 0.3166f, 0.99f, 0.3949f},
    {0.875f, 0.0625f, 0.99f, 0.125f},
    {0.875f, 0.25f, 0.99f, 0.3125f},
};

/* the size of MARK_EM: the frame, the factor */
static const f32 s_ScaleKey[5][2] = {
    {0.0f, 0.0f}, {2.0f, 1.0f}, {3.0f, 1.0f}, {12.0f, 0.0f}, {16.0f, 0.0f},
};

/* the colour of MARK_EM: the frame, alpha, red, green, blue */
static const u8 s_ColorKey[5][5] = {
    {0, 0, 48, 3, 48}, {3, 128, 208, 208, 208}, {4, 128, 208, 208, 208}, {6, 0, 48, 48, 48}, {16, 0, 48, 48, 48},
};

/* GUESS: the names of the inline functions of this file */
inline bool isArrow(u8 type) { return type >= cCockRader::MARK_ARROW && type <= cCockRader::MARK_ARROW_EM; }

void cCockRader::move() {
    int num = 0;
    cVec dir;
    cVec diff;
    cVec ang;
    f32 mtx[4][4];

    m_pPlayer = Getplayer();
    m_pArrowWork->hide();
    m_pArrowEmWork->hide();
    for (cObjBase **p = objbaseArray.m_pList->m_pBegin; p != objbaseArray.m_pList->m_pEnd && num < MARK_MAX; p++) {
        cObjBase *base = *p;
        cGameObj *obj = (cGameObj *)base;
        if (!isIdInRange(obj->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(obj->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            continue;
        }
        if (obj->getRaderMark() == -1) {
            continue;
        }
        dir = *obj->m_pPos - *m_pPlayer->m_pPos;
        dir.y = 0.0f;
        if (fabsf(dir.x) > m_Range || fabsf(dir.z) > m_Range) {
            if (obj->getRaderMark() != MARK_5 && obj->getRaderMark() != MARK_6 && obj->getRaderMark() != MARK_EM && obj->getRaderMark() != MARK_FLASH) {
                continue;
            }
        }
        if (dir.magnitude() > m_Range) {
            if (obj->getRaderMark() != MARK_5 && obj->getRaderMark() != MARK_6 && obj->getRaderMark() != MARK_EM && obj->getRaderMark() != MARK_FLASH) {
                continue;
            }
        }
        ang = m_pPlayer->m_Rot * -1.0f;
        memset(mtx, 0, sizeof(mtx));
        mtx[0][0] = 1.0f;
        mtx[1][1] = 1.0f;
        mtx[2][2] = 1.0f;
        mtx[3][3] = 1.0f;
        sceVu0RotMatrix(mtx, mtx, ang);
        sceVu0ApplyMatrix(dir, mtx, dir);
        diff = dir - cVec(0.0f, 0.0f, 6.0f);
        if (diff.magnitude() > m_Range - 3.0f) {
            if (obj->getRaderMark() != MARK_5 && obj->getRaderMark() != MARK_6 && obj->getRaderMark() != MARK_EM && obj->getRaderMark() != MARK_FLASH) {
                continue;
            }
            if (obj->getRaderMark() == MARK_FLASH || obj->getRaderMark() == MARK_EM) {
                m_pArrowEmWork->show();
                m_Mark[num].type = MARK_ARROW_EM;
            } else {
                m_pArrowWork->show();
                m_Mark[num].type = MARK_ARROW;
            }
            sceVu0Normalize(dir, dir);
            f32 angle = capVu0Acos(sceVu0InnerProduct(dir, cVec(0.0f, 0.0f, 1.0f)));
            if (dir.x > 0.0f) {
                angle = -angle;
            }
            m_Mark[num].x = angle;
            num++;
            continue;
        }
        dir = dir / (m_Range - 3.0f) * 38.0f;
        m_Mark[num].x = -dir.x + 455.0f;
        m_Mark[num].y = -dir.z + 65.0f;
        f32 height = fabsf(obj->m_pPos->y - m_pPlayer->m_pPos->y);
        if (height > 0.5f && height < 3.0f) {
            m_Mark[num].color = ((u8)((1.0f - (height - 0.5f) / 2.5f) * 122.0f) + 5) << 24 | 0x808080;
        } else if (height >= 3.0f) {
            m_Mark[num].color = 0x05808080;
        } else {
            m_Mark[num].color = 0x80808080;
        }
        m_Mark[num].type = obj->getRaderMark();
        if (obj->field_0x564 == OBJ_ID_EM6A) {
            m_Mark[num].color = 0x80808080;
        }
        num++;
    }
    m_MarkNum = num;
    m_pWork[1]->hide();
    m_ID.move();
    m_BackID.move();
    m_ArrowID.addAnimCount();
    m_ArrowEmID.addAnimCount();
}
