/* 90.00%, 38 of 40 instructions. Stuck: the result of `no == m_LevelNo` is calculated in $v0 and then copied to $a2 (+0x30); ours calculates it in $a2.
   The nop behind the last store is only the alignment that comes with this copy.
   Needs this inline function in class cSnd (the argument m_BgmNo is loaded at the top, so it is an inline call and not a plain test):
       int IsLevelSet(int blk, int no) {
           int set = 0;
           if (blk == m_LevelBlk) {
               set = no == m_LevelNo;
           }
           return set;
       }
   Excluded: result and local of it as int, bool or u8; two returns, && and ?: in it (they give one jump more); a second inline function inside of it;
   the test written out in the function (35%); `?:` in the second arm; `if (m_pLevel)` instead of the early return.
   Next idea: what keeps the copy is a second use or another width of the result, for example a method of cSnd that gives the level back through a pointer. */
int cBgm::UpdateLevel() {
    int set = 0;
    m_OldLevel = m_Level;
    if (Snd.IsLevelSet(GetBlk(), m_BgmNo) == 1) {
        m_Flag |= FLAG_LEVEL_SET;
        m_Level = Snd.m_Level;
        set = 1;
    } else {
        if (m_Flag & FLAG_LEVEL_SET) {
            set = 1;
        }
        m_Flag &= ~FLAG_LEVEL_SET;
        if (!m_pLevel) {
            return set;
        }
        m_Level = m_pLevel->m_Level;
    }
    return set;
}
