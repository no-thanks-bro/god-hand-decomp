/* 90.5% with the goto, 87.5% with while (1) and a break behind the |=. The first wait (do while (1)) is right. Left: `daddu $s1, $s0` (the second address of g_RoomSave) stands
   in front of `lui $s2, %hi(g_Sce)` in the game, behind it here, and the two registers are exchanged. In the second loop g_Sce gets a new address register in the game.
   No difference: the flag test as an inline function (bool, int, u32, by reference), bitCkTop. Next: a form of the second loop without goto. */
void cR500::QuoitsEventHuman() {
    do {
        if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EVENT) {
            break;
        }
        Sce()->sleep(1);
    } while (1);
    cEmWrap human(10);
    while (!human.isDead()) {
        if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_SUCCESS) {
            goto end;
        }
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_FAILED;
end:
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_FAILED) {
        Sce()->taskExec(cR500::QuoitsEventFailed, -1);
    }
    Sce()->exit();
}
