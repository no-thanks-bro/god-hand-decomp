/* r103 0x258 taskGuard, 124 of 124 instructions, 92.7% (95.2% with plain g_Sce-> in place of Sce()->).
   Stuck: which constants of the loop get a saved register. The game keeps 1, 0x10000000, 0x20000000, 5, 4 in $s4 to $s7 and $fp and loads
   the address of g_Sce where it is used, twice (sleep in the loop, exit behind it); ours moves g_Sce out of the loop into $s4 and has no place for 4.
   Excluded: break first or last, exit() and return in the loop (one lui missing), do/while, for(;;), flagTest, a plain & with the number, em1 before em0.
   Next: tools/loops.py and tools/lreg.py for the weight of g_Sce; write it together with 0x670, which sets the four bits. */
/* numbers of the bits of Sys.m_Flag5ec: the pair is in the battle; before that it cannot be hurt */
enum {
    NO5EC_PAIR_4 = 28, /* the enemies 0 and 1 */
    NO5EC_PAIR_3 = 29, /* 4 and 5 */
    NO5EC_PAIR_2 = 30, /* 6 and 7 */
    NO5EC_PAIR_1 = 31  /* 2 and 3 */
};

/* the enemies who wait cannot be hurt */
static void taskGuard() {
    while (1) {
        if (!bitCk(&Sys.m_Flag5ec, NO5EC_PAIR_1)) {
            cEmWrap em0(2);
            cEmWrap em1(3);
            em0.setMutekiTimer(20.0f);
            em1.setMutekiTimer(20.0f);
            em0.setLockOff(true);
            em1.setLockOff(true);
        }
        if (!bitCk(&Sys.m_Flag5ec, NO5EC_PAIR_2)) {
            cEmWrap em0(6);
            cEmWrap em1(7);
            em0.setMutekiTimer(20.0f);
            em1.setMutekiTimer(20.0f);
            em0.setLockOff(true);
            em1.setLockOff(true);
        }
        if (!bitCk(&Sys.m_Flag5ec, NO5EC_PAIR_3)) {
            cEmWrap em0(4);
            cEmWrap em1(5);
            em0.setMutekiTimer(20.0f);
            em1.setMutekiTimer(20.0f);
            em0.setLockOff(true);
            em1.setLockOff(true);
        }
        if (bitCk(&Sys.m_Flag5ec, NO5EC_PAIR_4)) {
            break;
        }
        cEmWrap em0(0);
        cEmWrap em1(1);
        em0.setMutekiTimer(20.0f);
        em1.setMutekiTimer(20.0f);
        em0.setLockOff(true);
        em1.setLockOff(true);
        Sce()->sleep(1);
    }
    Sce()->exit();
}

