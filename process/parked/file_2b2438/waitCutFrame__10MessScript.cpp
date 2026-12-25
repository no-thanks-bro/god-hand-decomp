/* 89.29%, 26 of 28 instructions. Stuck: the game has two blocks that give 0 (behind the flag, behind the comparison); ours are joined.
   Tried: ? :, if / else, one condition with &&. Next: an inline function for the test of the flag that returns a value of its own. */
int MessScript::waitCutFrame() {
    if ((Sys.m_Flag5e4[0] & 0x20000000) && !(Event.getCutFrame() >= m_pScript[1])) {
        return CODE_WAIT;
    }
    return CODE_NEXT;
}
