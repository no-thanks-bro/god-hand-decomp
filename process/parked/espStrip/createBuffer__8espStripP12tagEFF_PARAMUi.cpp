/* 93.60%, 123 instructions for 125. Open: the game copies the size of the points (num * 16) once more (daddu $a2, $s0) before the first loop and gives that
   copy to the _MemoryAlloc of the second row; the nop in front of the first loop follows from it.
   Excluded: one variable for all sizes, one for each block, a variable for only one of the two calls.
   Next idea: the two rows made by an inline function with the number of points as parameter. */
int espStrip::createBuffer(tagEFF_PARAM *pParam, u32 num) {
    u32 size;
    if (m_StripFlag & STRIP_COLORS) {
        size = num * sizeof(ESP_STRIP_COLOR_PACKET::POINT) + 0xF0;
        m_pColorPacket[0] = (ESP_STRIP_COLOR_PACKET *)_MemoryAlloc(size, 16, EspHeap);
        if (!m_pColorPacket[0]) {
            return 0;
        }
        m_pColorPacket[1] = (ESP_STRIP_COLOR_PACKET *)_MemoryAlloc(size, 16, EspHeap);
        if (!m_pColorPacket[1]) {
            return 0;
        }
    } else {
        size = num * sizeof(ESP_STRIP_PACKET::POINT) + 0xF0;
        m_pPacket[0] = (ESP_STRIP_PACKET *)_MemoryAlloc(size, 16, EspHeap);
        if (!m_pPacket[0]) {
            return 0;
        }
        m_pPacket[1] = (ESP_STRIP_PACKET *)_MemoryAlloc(size, 16, EspHeap);
        if (!m_pPacket[1]) {
            return 0;
        }
    }
    m_pPoint = (cVec *)_MemoryAlloc(num * sizeof(cVec), 16, EspHeap);
    if (!m_pPoint) {
        return 0;
    }
    for (u32 i = 0; i < num; i++) {
        m_pPoint[i].set(0.0f, 0.0f, 0.0f, 1.0f);
    }
    if (m_StripFlag & STRIP_SECOND_ROW) {
        m_pPoint2 = (cVec *)_MemoryAlloc(num * sizeof(cVec), 16, EspHeap);
        if (!m_pPoint2) {
            return 0;
        }
        for (u32 i = 0; i < num; i++) {
            m_pPoint2[i].set(0.0f, 0.0f, 0.0f, 1.0f);
        }
    }
    if (m_PatCols != 1 || m_PatRows != 1 || m_ScrollSpeed != 0.0f) {
        m_StripFlag |= STRIP_PICTURE;
    }
    m_DivNum = 1;
    return 1;
}
