/* 97.73%, 8 forms of the middle loop. The pointer of the loop for the lowest priority is &Sde_channel[no].m_Prio (0x1E added in front of the loop, lb 0(p));
   ours is &Sde_channel[no] with lb 0x1E(p). Excluded: index, pointer to the channel, ? : both ways, a local copy, a pointer or reference to the member.
   Next: an inline function that returns the priority of channel no, or the lowest one of a range. */
#include "math.h"
#include "sde_iss.h"
#include "sde_player.h"
#include "sde_system.h"

SDE_CHANNEL *SdeChannelGetPrio(SDE_ISS_TBL *tbl) {
    int i;
    SDE_CHANNEL *ch;
    int prio;
    SDE_CHANNEL *old;
    unsigned int cnt;

    for (i = 0; i <= tbl->m_ChMax; i++) {
        ch = &Sde_channel[tbl->m_ChNo + i];

        if (ch->m_BeFlag == 0) {
            return ch;
        }
    }
    prio = 0x7F;
    for (i = 0; i <= tbl->m_ChMax; i++) {
        if (Sde_channel[tbl->m_ChNo + i].m_Prio <= prio) {
            prio = Sde_channel[tbl->m_ChNo + i].m_Prio;
        }
    }
    if (prio > tbl->m_Prio) {
        return 0;
    }
    if (prio != tbl->m_Prio || (tbl->m_Attr & SDE_ISS_TBL::ATTR_CHANGE)) {
        old = 0;
        cnt = 0;
        for (i = 0; i <= tbl->m_ChMax; i++) {
            ch = &Sde_channel[tbl->m_ChNo + i];

            if (ch->m_Prio == prio && ch->m_FrameCnt >= cnt) {
                old = ch;
                cnt = ch->m_FrameCnt;
            }
        }
        if (old) {
            SdeVoiceFadeOut(old->m_pVoice, -1);
            return old;
        }
    }
    return 0;
}
