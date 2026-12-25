/* 90.00% with flagTest(), 40 of 39 instructions (one copy too many); this form 84.62%. Stuck: the game tests the bit in the value from before `m_Flag &= ~FLAG_OPEN`.
   Tried: flagTest(), bitTest(). Next: an inline function that clears a flag, or the test of FLAG_CLOSE through a getter. */
void MessScript::endClose() {
    m_Flag &= ~FLAG_OPEN;
    if (bitTest(m_Flag, 6)) {
        setState(STATE_END);
        return;
    }
    switch (*m_pScript & 0xFF00) {
    case 0x8000:
        setState(STATE_END);
        break;
    case 0x9000:
        setMessage(m_pScript[1]);
        setState(STATE_START);
        break;
    default:
        setState(STATE_START);
        break;
    }
}
