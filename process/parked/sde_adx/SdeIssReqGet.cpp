/* 70.59%, first draft, tried once. Difference: [flow] +b; 6 blocks, the original 5 */
#include "sde_iss.h"
#include "sde_system.h"

SDE_ISS_REQ *SdeIssReqGet() {
    for (SDE_ISS_REQ *req = Sde_iss_req; req < &Sde_iss_req[SDE_ISS_REQ_MAX]; req++) {
        if (req->m_BeFlag == 0) {
            return req;
        }
    }
    return 0;
}
