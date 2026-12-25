/* Code equal except for the name of cActionButton::set. Waits for the headers of cActionButton (eScePriority 3, eActType 0x1B, eActBtnType 0x12), Getplayer and Dest_ck. */
#include "cOmBase.h"

void cOmBase::setPickUpButton(f32 distance) {
    if (!bitTest(m_OmStat, OM_STAT_NO_BREAK)) {
        cVec d = *Getplayer()->getPos() - *getLockOnPos();
        if (capVu0LengthSq(d) < distance * distance) {
            if (Dest_ck(*Getplayer()->getPos(), Getplayer()->getRot()->y, *getLockOnPos(), 1.3089969f)) {
                g_ActBtn.set(P3, T1, B1, 0, 0, 0);
            }
        }
    }
}
