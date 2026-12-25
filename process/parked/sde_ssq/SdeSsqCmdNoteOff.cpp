/* 97.14%: ours 35, original 35  [order] same operations, other order at 2 places. First version, only one or two forms tried. */
int SdeSsqCmdNoteOff(SDE_SSQ_WORK *work, SDE_SSQ_NOTE *note) {
    SDE_ISS_REQ *req = SdeIssReqGet();

    if (req) {
        req->m_BeFlag = 1;
        req->m_SndId = note->m_SndId;
        req->m_OwnerId = work->m_SndId;
        req->m_Type = SDE_ISS_REQ::TYPE_CTRL;
        req->m_Kind = SDE_KIND_SSQ;
        req->m_Time = -1;
        req->m_Ctrl = 0;
        req->m_OwnerNo = work->m_No;
        req->m_OwnerTrk = note->m_No;
        SdeSsqIssReqSet(work, req);
    }
    return 0;
}
