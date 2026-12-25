/* 60.00%, first draft, tried once. Difference: [flow] +b; 10 blocks, the original 10 */
#include "sde_iss.h"
#include "sde_system.h"

SDE_ISS_REQ *SdeIssReqSearchId(unsigned char kind, int id) {
    for (SDE_ISS_REQ *req = Sde_iss_req; req < &Sde_iss_req[SDE_ISS_REQ_MAX]; req++) {
        if (req->m_BeFlag && !(req->m_Type & SDE_ISS_REQ::TYPE_CTRL) && (req->m_Kind & kind) && (id == 0 || req->m_SndId == id)) {
            return req;
        }
    }
    return 0;
}
