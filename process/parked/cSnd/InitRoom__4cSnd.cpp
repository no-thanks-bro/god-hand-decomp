/* InitRoom__4cSnd: 96.38%. Registers only: the address of "TS" gets $s3, needs $s4; the pointer to m_VolEnd the other way round.
   This text matched while the rows of the file (SndSeData, SndSe, ...) were only declared `extern`, not defined: so look first at what the definitions in front of it change
   (lreg.py: priorities of the three). Excluded: order of m_MemSize and m_EfxNo, the stores of the loop apart.
   Needs in the extern "C" block: f32 func_002D2CF0(cSnd *pSnd);
   and two inline functions of the class, with their bodies in src/cSnd.cpp in front of SndEfxTbl (in cSnd.h their texts come into every file that includes it: too much .rodata in cOl06 and others):
       void SetSeHead(u32 *data) { m_pSeHead = (SE_HEAD *)SearchData(data, "SEH", 0); }
       void SetBgmHead(u32 *data) { m_pBgmHead = SearchData(data, "BMH", 0); } */
void cSnd::InitRoom() {
    int memSize = 0xC8000;
    SetBgmHead(Sys.m_pRoomData);
    SetSeHead(Sys.m_pRoomData);
    int efxNo = 0;
    if (m_pSeHead) {
        if (m_pSeHead->m_Version == 1.1f) {
            memSize = m_pSeHead->m_MemSize;
            efxNo = m_pSeHead->m_EfxNo;
        } else {
            m_pSeHead = 0;
        }
    }
    SetEfx(efxNo);
    int size = 0xFFFC0;
    if (SndEfxTbl[m_EfxNo][1].m_Type != 0) {
        size = 0xDFFC0 - SdeEfxSizeGet(SndEfxTbl[m_EfxNo][1].m_Type);
    } else {
        size -= SdeEfxSizeGet(SndEfxTbl[m_EfxNo][0].m_Type);
    }
    SpuHeapHigh.Create(0x100000, size);
    SpuHeapRoom.Create(&SpuHeapHigh, memSize);
    if (!SeFileLoad(2, Sys.m_RoomNo)) {
        SeFileLoad(2, 0x100);
    }
    while (!SeDataLoadCk(2)) {
        taskSleep(1);
    }
    u32 *data = SearchData(Sys.m_pRoomData, "TS", 0);
    m_pSescrData = data;
    SetSescr(data);
    field_0x09c = 1.0f;
    field_0x0a0 = func_002D2CF0(this);
    for (int i = 0; i < VOL_NUM; i++) {
        m_Vol[i] = m_VolEnd[i] = field_0x09c;
        m_VolAdd[i] = field_0x0a0;
    }
    m_LevelBlk = -1;
    m_LevelNo = -2;
    m_Level = -1;
}
