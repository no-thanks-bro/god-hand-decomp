/* r205 0xea8, 82.6%. Stuck: the shape of the loop. The game has the start of the body (y += 0.1f and the load of door->m_pPos) twice, in front of the loop
   (y is 0.1 at once) and at its end behind the exit: body; sleep; if (!(y < 10.0f)) leave; y += 0.1f; load; b body. Here the test is at the end (bc1tl).
   g_Sce and Sys + 0x5ec get each other's register, very likely only a result of that.
   Excluded: for, while (1), do while (1), for (;;) with break; y from 0.1 with the step at the end; a flag (while (!end)) with and without break; the code behind
   the loop written in front of the break; door->m_pPos in a local.
   Closest in shape: while (door) { ...; break; } (it copies the start of the body, but one test stays). Next: a test at the top of the loop that the compiler drops later,
   and tools/permute.py from this text (its only run began from another form). */
static void taskOpenDoor() {
    cOmBase *door = objbaseArray.SearchOM("dr_01");
    Snd.SeCall(SE_BLK_2, 14, -1, -1, 0, 0);
    if (door) {
        door->setScrSollEnable(false);
        f32 y = 0.0f;
        do {
            y += 0.1f;
            door->m_pPos->z += 0.1f;
            Sce()->sleep(1);
        } while (y < 10.0f);
        bitOn(Sys.m_Flag5ec, NO5EC_DOOR_OPEN);
        bitOn(door->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_0);
        ReleaseObj(door);
    }
    Sce()->exit();
}

