/* 89.41%. The outer loop's 0x5C (size of a holder) is moved out of the loop and shared with the inner one; the game loads it again in every
   round (`addiu $v0, 0x5C; mult`) and only the inner loop has it in $s7. So loop.c refused to move it: the outer loop was a little longer there.
   Excluded: bool or int results, `continue`, one or two loop variables, a pointer to the holder, `for` down to -1, permute.py (2 minutes).
   Next: an inline function of the holder or the manager around the links, which gives more instructions before the loop pass. */
void cDataManager::move() {
    int i = m_Num;
    while (i--) {
        m_pHolder[i].move();
        if (m_pHolder[i].isLinked(cDataHolder::LINK_PARENT)) {
            if (m_pHolder[i].m_State == cDataHolder::STATE_UNLOADED) {
                int id = m_pHolder[i].m_Id;
                m_pHolder[i].unlink(cDataHolder::LINK_PARENT);
                int j = m_Num;
                while (j--) {
                    if (m_pHolder[j].isUsed() && m_pHolder[j].isLinked(id) && m_pHolder[j].unlink(id)) {
                        m_pHolder[j].m_RefNum = 0;
                        m_pHolder[j].release(false);
                    }
                }
            }
        }
    }
}
