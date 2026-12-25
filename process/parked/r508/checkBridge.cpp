/* 89.3%, only registers: after the first loop the address of the room's pointer gets $s0, the game keeps a copy of it in $s3,
   and g_Sce of the second loop gets $s0, the game has $s2.
   Excluded: for (;;), while (1) and while (!= 1) for the first loop (its test is copied to the end then), do/while (1) for the second,
   the plain pointer in place of Room() in the first loop, in the second, for setClose, and everywhere.
   Next idea: one of the two loops stands in an inline function of its own (or in a method of cOl1b), so that it has its own copy of the address. */
void cR508::checkBridge() {
    do {
        if (Room()->m_pBridge->isActive() == 1) {
            break;
        }
        Sce()->sleep(1);
    } while (1);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_BRIDGE;
    Room()->m_pBridge2->setClose();
    while (Room()->m_pBridge->isActive()) {
        Sce()->sleep(1);
    }
    g_CollScr.SetCollEnable("MOV_BRD1", false);
    Sce()->exit();
}
