/* 76.60%: ours 47, original 47  [flow] +bnez -bnel; 6 blocks, the original 6. First version, only one or two forms tried. */
void SdeStrOutSet() {
    SDE_STR_WORK *work = Sde_str_work;
    SDE_STR_OUT *out = Sde_str_out;

    for (int i = 0; i < SDE_STR_MAX; i++, work++, out++) {
        if (work->m_BeFlag == 0) {
            out->m_BeFlag = 0;
            out->m_SndId = 0;
        } else {
            out->m_BeFlag = work->m_BeFlag;
            out->m_Type = work->m_Type;
            out->m_Kind = work->m_Kind;
            out->m_SndId = work->m_SndId;
            out->m_BlkNo = work->m_BlkNo;
            out->m_ReqNo = work->m_ReqNo;
            out->m_StrNo = work->m_StrNo;
            out->m_Flag = work->m_Flag;
            out->m_TrkMax = work->m_TrkMax;
            out->m_SmpRate = work->m_SmpRate;
            out->m_Ofst = work->m_Ofst;
            out->m_Size = work->m_Size;
            out->m_LoopTop = work->m_LoopTop;
            out->m_LoopEnd = work->m_LoopEnd;
        }
    }
}
