/* r300 0xB68 taskMachines, 73 of 73 instructions, one difference: the game copies the object into a second register behind the test of
   m_Id (delay slot) and compares the last machine (D) with the first register, A to C with the second one. The compiler folds the
   copy here. Excluded: two variables of either type, made before or behind the test of m_Id, `obj` or `*p` in the last comparison only.
   Next idea: an inline function that gets the object, with the comparison with D outside of it: tried, see process/leads/rooms.md. */
/* remembers which machines the player broke */
static void taskMachines() {
    Sce()->sleep(1);
    while (1) {
        for (cObj **p = objArray.begin(); p != objArray.end(); p++) {
            cObj *obj = *p;
            if (obj->m_Id == OBJ_ID_OMB3) {
                cOmb3 *machine = (cOmb3 *)obj;
                if (machine->m_ModelFlag & cObj::MODEL_RELEASED) {
                    if (Room()->m_pMachineA == machine) {
                        Room()->m_pMachineA = 0;
                        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_MACHINE_A;
                    } else if (Room()->m_pMachineB == machine) {
                        Room()->m_pMachineB = 0;
                        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_MACHINE_B;
                    } else if (Room()->m_pMachineC == machine) {
                        Room()->m_pMachineC = 0;
                        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_MACHINE_C;
                    } else if (Room()->m_pMachineD == machine) {
                        Room()->m_pMachineD = 0;
                        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_MACHINE_D;
                    }
                }
            }
        }
        Sce()->sleep(1);
    }
}
