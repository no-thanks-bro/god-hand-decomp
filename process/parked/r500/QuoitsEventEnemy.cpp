/* 70.3%, 195 instructions against 191. The first wait: the game tests `flag & 0x80000000` with `and` / `bnez` at the top and jumps back (loop not turned round, the constant
   in $s7); ours is turned round and tests with `bltz`. The same in the two waits behind it. Tried: while, while (1), do while (1) with the exit first, all the same code.
   In QuoitsEventHuman do while (1) gives the first wait as in the game: find out why not here (the floats and references in the body?). Then the fourth loop. */
void cR500::QuoitsEventEnemy() {
    cEmWrap em0(3);
    cEmWrap em1(4);
    cEmWrap em2(5);
    do {
        if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EVENT) {
            break;
        }
        em0.setMutekiTimer(2.0f);
        em0.setLockOff(true);
        em1.setMutekiTimer(2.0f);
        em1.setLockOff(true);
        em2.setMutekiTimer(2.0f);
        em2.setLockOff(true);
        Sce()->sleep(1);
    } while (1);
    em0.setLockOff(false);
    em1.setLockOff(false);
    em2.setLockOff(false);
    em0.StartAction();
    em1.StartAction();
    em2.StartAction();
    do {
        if ((g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_FAILED) || g_SceAt.isHit(2, SCE_HIT_0)) {
            break;
        }
        Sce()->sleep(1);
    } while (1);
    g_SceAt.SetDisable(2);
    em0.setGoto(em0.getPos(), EM00_GOTO_2, 0, 999999.9f);
    em2.setGoto(em2.getPos(), EM00_GOTO_2, 0, 999999.9f);
    do {
        if ((g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_FAILED) || (em0.isDead() && em2.isDead())) {
            break;
        }
        Sce()->sleep(1);
    } while (1);
    em1.setGoto(em1.getPos(), EM00_GOTO_2, 0, 999999.9f);
    do {
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_FAILED) && em0.isDead() && em1.isDead() && em2.isDead()) {
            g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_SUCCESS;
            break;
        }
        Sce()->sleep(1);
    } while (1);
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_SUCCESS) {
        Sce()->taskExec(cR500::QuoitsEventSuccess, -1);
    }
    Sce()->exit();
}
