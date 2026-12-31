/* 90.3% with -mvu0-use-vf0-vf15; without it the text matched with an inline getFront(6.0f) for the vector,
   which had been fitted to the shorter loops of that setting (tools/loops.py: the threshold is 79 now, it was 64). Earlier texts: git log -p of the source file. */
void cCockRader::move() {
    int num = 0;
    cVec dir;
    cVec diff;
    cVec ang;
    f32 mtx[4][4];

    m_pPlayer = Getplayer();
    m_pArrowWork->hide();
    m_pArrowEmWork->hide();
    for (cObjBase **p = objbaseArray.begin(); p != objbaseArray.end() && num < MARK_MAX; p++) {
        cObjBase *base = *p;
        if (!isIdInRange(base->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(base->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            continue;
        }
        cGameObj *obj = (cGameObj *)*p;
        if (getMarkType(obj) == -1) {
            continue;
        }
        dir = *obj->m_pPos - *m_pPlayer->m_pPos;
        dir.y = 0.0f;
        if (fabsf(dir.x) > m_Range || fabsf(dir.z) > m_Range) {
            if (getMarkType(obj) != MARK_5 && getMarkType(obj) != MARK_6 && getMarkType(obj) != MARK_EM && getMarkType(obj) != MARK_FLASH) {
                continue;
            }
        }
        if (dir.magnitude() > m_Range) {
            if (getMarkType(obj) != MARK_5 && getMarkType(obj) != MARK_6 && getMarkType(obj) != MARK_EM && getMarkType(obj) != MARK_FLASH) {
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
            if (getMarkType(obj) != MARK_5 && getMarkType(obj) != MARK_6 && getMarkType(obj) != MARK_EM && getMarkType(obj) != MARK_FLASH) {
                continue;
            }
            if (getMarkType(obj) == MARK_FLASH || getMarkType(obj) == MARK_EM) {
                m_pArrowEmWork->offFlag(cIDWork::HIDE);
                m_Mark[num].type = MARK_ARROW_EM;
            } else {
                m_pArrowWork->offFlag(cIDWork::HIDE);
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
            f32 rate = (height - 0.5f) / 2.5f;
            m_Mark[num].color = ((u8)((1.0f - rate) * 122.0f) + 5) << 24 | 0x808080;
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
