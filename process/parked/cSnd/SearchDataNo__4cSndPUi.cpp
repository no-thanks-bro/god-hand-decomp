/* SearchDataNo__4cSndPUi: 97%, one version tried. One addu has its operands the other way round (m_pSeData + i). */
int cSnd::SearchDataNo(u32 *data) {
    for (int i = SE_DATA_FREE; i < SE_DATA_MAX; i++) {
        if (m_pSeData[i].IsAlive() == 1 && m_pSeData[i].m_pData == data) {
            return i;
        }
    }
    return -1;
}
