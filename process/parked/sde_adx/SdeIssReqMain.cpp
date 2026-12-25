/* 79.41%, first draft, tried once. Difference: [flow] +b; 9 blocks, the original 8 */
#include "sde_iss.h"
#include "sde_system.h"

void SdeIssReqMain() {
    for (SDE_ISS_REQ *req = Sde_iss_req; req < &Sde_iss_req[SDE_ISS_REQ_MAX]; req++) {
        if (req->m_BeFlag) {
            if (req->m_Type & SDE_ISS_REQ::TYPE_CTRL) {
                SdeIssReqCtrl(req);
            } else {
                SdeIssReqPlay(req);
            }
            req->m_BeFlag = 0;
        }
    }
}
