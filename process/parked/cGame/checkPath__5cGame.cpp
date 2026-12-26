/* checkPath__5cGame: 53%; the inline functions getLine and getPoint of PathFinding.h test with andi 0xff, ours with xori 1; m_LineNum is read from this, m_pLine from the pointer */
void cGame::checkPath() {
    if (bitCk(Sys.m_Flag58c, 115)) {
        return;
    }
    PathFinding *pPath = &m_Path;
    if (pPath->m_LineNum <= 0) {
        return;
    }
    for (int i = 0; i < PATH_CHECK_NUM; i++) {
        PATH_LINE *pLine = pPath->getLine(m_PathNo);
        if (pLine && pLine->m_PointNo[0] != PathFinding::NO_POINT && pLine->m_PointNo[1] != PathFinding::NO_POINT) {
            PATH_POINT *pPoint0 = pPath->getPoint(pLine->m_PointNo[0]);
            PATH_POINT *pPoint1 = pPath->getPoint(pLine->m_PointNo[1]);
            if (ChkLine(pPoint0->m_Pos, pPoint1->m_Pos, 0, 0, 1, 0x40, 0, 0, 0, 0, 0, 0, true)) {
                pLine->m_Flag |= PATH_LINE::DISABLE;
            } else {
                pLine->m_Flag &= ~PATH_LINE::DISABLE;
            }
        }
        m_PathNo = (m_PathNo + 1) % (u32)pPath->m_LineNum;
    }
}
