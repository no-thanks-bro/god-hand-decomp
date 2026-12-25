/* 12.77%: ours 92, original 94  [code] -sq -lq. First version, only one or two forms tried. */
void SdeSsqNotePlay(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note) {
    SDE_ISS_TBL *tbl = &Sde_ssq_hed[work->m_BlkNo].m_pIss[note->m_ReqNo];

    if (tbl->m_Attr & SDE_ISS_TBL::ATTR_DUMMY) {
        return;
    }
    SDE_ISS_REQ *req = SdeIssReqGet();
    if (req) {
        req->m_BeFlag = 3;
        req->m_SndId = note->m_SndId;
        req->m_OwnerId = work->m_SndId;
        req->m_Type = work->m_Type;
        req->m_Kind = SDE_KIND_SSQ;
        req->m_Ctrl = -1;
        req->m_Time = 0;
        req->m_OwnerNo = work->m_No;
        req->m_OwnerTrk = note->m_No;
        SdeSsqIssReqSet(work, req);
        req->m_Tbl.m_BlkNo = note->m_BlkNo;
        req->m_Tbl.m_ReqNo = note->m_ReqNo;
        req->m_Tbl.field_0x04 = tbl->field_0x04;
        req->m_Tbl.m_ChNo = work->m_ChNo + note->m_No;
        req->m_Tbl.m_ChMax = 0;
        req->m_Tbl.m_Prio = 127;
        req->m_Tbl.field_0x09 = 0;
        req->m_Tbl.m_SetFlag = 0;
        req->m_Tbl.m_Flag = work->m_Flag;
        req->m_Tbl.m_Attr = 0x17;
        req->m_Tbl.m_SteVol = note->m_Vol;
        req->m_Tbl.m_SrdVol = note->m_Vol;
        req->m_Tbl.m_StePan = note->m_Pan;
        req->m_Tbl.m_SrdDir = 0;
        req->m_Tbl.m_PitchMin = tbl->m_PitchMin;
        req->m_Tbl.m_PitchMax = tbl->m_PitchMax;
        req->m_Tbl.m_PitchAdd = note->m_Pitch;
        req->m_Tbl.m_Curve = -1;
        req->m_Tbl.field_0x20[0] = 0;
        req->m_Tbl.field_0x20[1] = 0;
        req->m_Tbl.field_0x20[2] = 0;
        req->m_Tbl.field_0x20[3] = 0;
    }
}
