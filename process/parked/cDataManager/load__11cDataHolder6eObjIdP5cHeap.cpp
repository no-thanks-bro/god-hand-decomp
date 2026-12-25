/* 95.56%, one instruction: the copy of the result of FileNoFromObjId to $s3 stands in the delay slot of the call of FileNameFromObjId in the
   game, ours comes before `daddu $a1, $s2`. Excluded: type of fileNo (int, u32, s64, eDvdId), a second variable, a pointer to name,
   the store of m_pHeap before the first call, permute.py (2 minutes). Next: the real type of FileNoFromObjId and of m_FileNo. */
void *cDataHolder::load(eObjId id, cHeap *pHeap) {
    char name[16];

    int fileNo = FileNoFromObjId(id);
    m_pHeap = pHeap;
    FileNameFromObjId(name, id);
    m_DvdId = Dvd.ReadAlloc(name, &m_pData, *m_pHeap, DVD_ID_NONE, 0, 0, 0);
    if (m_DvdId == DVD_ID_NONE) {
        return 0;
    }
    m_FileNo = fileNo;
    m_State = STATE_LOADING;
    m_Flag |= 1 << FLAG_LOADING;
    m_Id = id;
    return m_pData;
}
