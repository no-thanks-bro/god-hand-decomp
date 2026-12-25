/* 96.55%: ours 29, original 29  [code] +daddu -nop. First version, only one or two forms tried. */
void SdeSsqReqMain() {
    for (int i = 0; i < SDE_SSQ_REQ_MAX; i++) {
        SDE_SSQ_REQ *req = &Sde_ssq_req[i];

        if (req->m_BeFlag) {
            if (req->m_Type & SDE_SSQ_REQ::TYPE_CTRL) {
                SdeSsqReqCtrl(req);
                req->m_BeFlag = 0;
            } else {
                SdeSsqReqPlay(req);
                req->m_BeFlag = 0;
            }
        }
    }
}
