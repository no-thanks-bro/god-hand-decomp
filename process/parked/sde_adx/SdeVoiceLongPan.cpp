/* MATCH without -g (131 instructions); with -g one nop more, in front of the first div.s. Waits for the flags of the sound files in config/compiler.json, then put it in as it is. */
#include "math.h"
#include "sde_iss.h"
#include "sde_player.h"
#include "sde_system.h"

void SdeVoiceLongPan(SDE_VOICE *voice) {
    int srd = Sde_player[voice->m_No].isSrd();
    int num = Sde_player[voice->m_No].getChNum();

    for (int i = 0; i < num; i++) {
        if (Sde_system.m_OutMode == SDE_SYSTEM_WORK::OUT_MONO) {
            if (srd) {
                Sde_player[voice->m_No].setPos(0, -SDE_PLAYER::POS_MAX);
            } else {
                Sde_player[voice->m_No].setPan(0, i);
            }
        } else if (srd) {
            float x = -cosf(voice->m_SrdDir * 3.1415927f / 180.0f) * SDE_PLAYER::POS_MAX;
            float y = -sinf(voice->m_SrdDir * 3.1415927f / 180.0f) * SDE_PLAYER::POS_MAX;

            Sde_player[voice->m_No].setPos((int)x, (int)y);
        } else if (num >= 2) {
            if (i == 0) {
                Sde_player[voice->m_No].setPan(SDE_PLAYER::PAN_LEFT, 0);
            } else {
                Sde_player[voice->m_No].setPan(SDE_PLAYER::PAN_RIGHT, i);
            }
        } else {
            int pan = voice->m_StePan / 4;

            if (pan >= 16) {
                pan -= 16;
            } else {
                pan -= 15;
            }
            Sde_player[voice->m_No].setPan(pan, i);
        }
    }
}
