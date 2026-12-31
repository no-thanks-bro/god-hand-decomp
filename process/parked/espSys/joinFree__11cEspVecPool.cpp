/* 87.5%, 40 of 40 instructions, five registers of the test: the game has m_pVec in $a0 and `m_Num << 4` in $v0 together with the sum; ours has m_pVec and the sum in $v0.
   So the sum is not tied to m_pVec in the local allocator: something uses m_pVec again behind the test and is gone at the end.
   Excluded: 30 forms of the test (locals, getters, bytes, the difference), m_pVec stored again in the block, all loops, permute.py 3 minutes.
   Read from the rules of the allocator (31 December 2026): the same registers come out when the sum belongs to more than one block: then it is tied to
   nothing and takes $v0 behind the shift. Compiled for that: `cVec *pEnd` for the whole function with a first value, a value set to NULL at the end, in the block or
   behind it (all 87.5, removed too early), the sum made a second time in the block or behind it (75, 36 instructions: other tests are joined).
   Next: a second mention that leaves no code until the registers are given, equal ends of both arms for instance. */
void cEspVecPool::joinFree() {
    ESP_VEC_BLOCK *p = &m_FreeHead;
    if (p->m_pNext) {
        do {
            ESP_VEC_BLOCK *pNext = p->m_pNext;
            if (p->m_pVec + p->m_Num == pNext->m_pVec) {
                p->m_Num += pNext->m_Num;
                if (pNext->m_pNext) {
                    pNext->m_pNext->m_pPrev = pNext->m_pPrev;
                }
                p->m_pNext = pNext->m_pNext;
                deleteBlock(pNext);
                p = &m_FreeHead;
            }
            p = p->m_pNext;
        } while (p && p->m_pNext);
    }
}
