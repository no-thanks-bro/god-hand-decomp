/* 95.48%: only four places on the stack for addresses. The game: end of reelCommand 0x1A8, pos 0x1AC, posOld 0x1A0, rot 0x1A4; ours in the order 0x1A0, 0x1A8, 0x1AC, 0x1A4
   is reel, posOld, rot, pos. Excluded: isPaper earlier or later, getPos(), an own line for setPos. The sister endExtraGame matches with the same statements. */
#include "cSaveManager.h"

void cSaveManager::endKurohukuBattle() {
    COMBO_SAVE combo[6];
    memcpy(combo, CoreSave.m_pSave->m_Combo, sizeof(combo));
    s8 skill[128];
    memcpy(skill, CoreSave.m_pSave->m_Skill, sizeof(skill));
    u8 reelCommand[10];
    memcpy(reelCommand, CoreSave.m_pSave->m_ReelCommand, sizeof(reelCommand));
    int soundOutMode = CoreSave.m_pSave->m_SoundOutMode;
    int vibration = CoreSave.m_pSave->m_Vibration;
    int option = CoreSave.m_pSave->m_Option;
    pl00 *pPl = (pl00 *)Getplayer();
    bool isPaper = pPl->m_pHair != 0;
    cVec pos(*pPl->m_pPos);
    cVec posOld(pPl->m_PosOld);
    cVec rot(pPl->m_Rot);

    getCheckPoint(false);

    memcpy(CoreSave.m_pSave->m_Combo, combo, sizeof(combo));
    memcpy(CoreSave.m_pSave->m_Skill, skill, sizeof(skill));
    memcpy(CoreSave.m_pSave->m_ReelCommand, reelCommand, sizeof(reelCommand));
    CoreSave.m_pSave->m_SoundOutMode = soundOutMode;
    CoreSave.m_pSave->m_Vibration = vibration;
    CoreSave.m_pSave->m_Paper = isPaper;
    CoreSave.m_pSave->m_Option = option;
    if (!bitTest(g_CasinoWork.m_Flag, 4)) {
        CoreSave.setVital(1);
    }
    Getplayer()->cGameObj::setHp(CoreSave.getVital());
    *pPl->m_pPos = pos;
    pPl->m_PosOld = posOld;
    pPl->m_Rot = rot;
    getCockpit()->m_PlBar.initData();
}
