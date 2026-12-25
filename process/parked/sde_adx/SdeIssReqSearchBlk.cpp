/* 90.00%, first draft, tried once. Difference: [flow] +b; 9 blocks, the original 8 */
#include "sde_iss.h"
#include "sde_system.h"

SDE_ISS_REQ *SdeIssReqSearchBlk(unsigned char kind, short blk) {
    for (SDE_ISS_REQ *req = Sde_iss_req; req < &Sde_iss_req[SDE_ISS_REQ_MAX]; req++) {
        if (req->m_BeFlag && !(req->m_Type & SDE_ISS_REQ::TYPE_CTRL) && (req->m_Kind & kind) && req->m_Tbl.m_BlkNo == blk) {
            return req;
        }
    }
    return 0;
}
