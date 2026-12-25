// CkDevilEvent, 71%: 12 instructions, the game has 14. The game has two separate `return 0`: one right behind the test of m_Rno0, one at the
// end; here jump optimisation joins them. Excluded: `&&` (tests both bytes at once with ld), two early returns, a switch on m_Rno0 with an if
// or a switch inside. Next idea: an inline function that tests the state (m_Rno0, m_Rno1) and returns 0 by itself.
int cEm00::CkDevilEvent() {
    switch (m_Rno0) {
    case 0:
        switch (m_Rno1) {
        case 4:
            return m_Rno2 >= 2;
        }
        break;
    }
    return 0;
}
