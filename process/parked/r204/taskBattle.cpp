/* without -mvu0-use-vf0-vf15 this text matches, with it 88.2%. It was fitted to the shorter loops that the compiler takes without the option
   (tools/loops.py: the threshold is 79 now, it was 64), so an odd form in it may be wrong. Earlier texts: git log -p of the source file. */
/* func_000009C8 */
static void taskBattle() {
    int state = BATTLE_INIT;
    int timer = 300;
    int isGoto = false;
    int isStart = false;
    cVec center; /* not used */
    g_SceAt.getCenterPos(AT_BOMB, center);
    cEmWrap em0(0);
    cEmWrap em1(3);
    cEmWrap em2(4);
    cEmWrap em3(1);
    cEmWrap em4(5);
    cEmWrap em5(6);
    cEmWrap em6(7);
    cEmWrap *first[] = {&em0, &em1, &em2};
    cEmWrap *second[] = {&em4, &em5, &em6};
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_BATTLE;
    while (1) {
        if (Room()->m_Part != PART_BOMB || bitCk(&Sys.m_Flag5ec, BIT_BATTLE_END)) {
            Snd.SetBgmState(BGM_STATE_0);
            break;
        }
        switch (state) {
        case BATTLE_INIT:
            Room()->m_pBomb[0] = (cOmbb *)CreateObj(OBJ_ID_OMBB, OBJ_ID_NONE);
            Room()->m_pBomb[0]->Initialize();
            Room()->m_pBomb[0]->setPos(cVec(-9.37f, -4.65f, -29.38f));
            Room()->m_pBomb[1] = (cOmbb *)CreateObj(OBJ_ID_OMBB, OBJ_ID_NONE);
            Room()->m_pBomb[1]->Initialize();
            Room()->m_pBomb[1]->setPos(cVec(-9.37f, -4.65f, -29.38f));
            Room()->m_pBomb[1]->setRot(cVec(0.0f, PI, 0.0f));
            Sce()->taskExec(taskStartEvent, -1);
            Snd.SetBgmState(BGM_STATE_2);
            state = BATTLE_START;
            break;
        case BATTLE_START:
            if (bitCk(&Sys.m_Flag5ec, BIT_BATTLE_START)) {
                for (u32 i = 0; i < 3; i++) {
                    g_EmSet.setEm(first[i]->m_No);
                    first[i]->SetRaderType(4);
                    if (i == g_RoomSave.getFree(3)) {
                        first[i]->StartAction();
                    }
                }
                for (u32 i = 0; i < 3; i++) {
                    g_EmSet.setEm(second[i]->m_No);
                }
                g_RoomSave.getFree(3)++;
                Room()->m_pBomb[0]->setFire();
                state++;
                timer = 450;
            }
            break;
        case BATTLE_WAIT:
            if (timer > 0) {
                timer--;
            }
            if (first[g_RoomSave.getFree(3)]->CkActive()) {
                timer = 0;
            }
            if (timer == 0) {
                if (!first[g_RoomSave.getFree(3)]->CkActive()) {
                    first[g_RoomSave.getFree(3)]->StartAction();
                }
                g_RoomSave.getFree(3)++;
                state = BATTLE_MAIN;
            }
            break;
        case BATTLE_MAIN: {
            if (Room()->m_pBomb[0]->ckBomb() || Room()->m_pBomb[1]->ckBomb()) {
                Sce()->taskExec(taskLostEvent, -1);
                state = BATTLE_END;
            }
            int num = getDeadEmNum();
            if (num >= 7) {
                Sce()->taskExec(taskWonEvent, -1);
                state++;
            } else {
                if ((u32)g_RoomSave.getFree(3) < 3 && getFirstEmNum() < 2) {
                    first[g_RoomSave.getFree(3)++]->StartAction();
                }
                if (num >= 4 && !isGoto) {
                    if (!em3.CkActive()) {
                        em3.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, 999999.9f);
                    }
                    isGoto = true;
                }
                if (num >= 6 && !isStart) {
                    if (!em6.CkActive()) {
                        em6.StartAction();
                    }
                    isStart = true;
                }
            }
            break;
        }
        }
        Sce()->sleep(1);
    }
    g_SceAt.SetDisable(AT_BOMB);
    Sce()->exit();
}
