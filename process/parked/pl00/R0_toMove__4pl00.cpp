/* Matches as it stands. It is the last INCLUDE_ASM of the file on purpose: without one the file counts as whole, and its .data and .rodata do not have the
   size of the game yet (process/leads/player.md). Put it back when they do. */
void pl00::R0_toMove() {
    m_Rno0 = R0_MOVE;
}
