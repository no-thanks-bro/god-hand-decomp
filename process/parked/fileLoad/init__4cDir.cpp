/* 80%, 87 of 87 instructions. Stuck: the loop that makes m_Config small. The game keeps m_Config twice (a3, copied back into s0 on each turn) and stores and tests through
   a third pointer that counts up (a2), while it reads with s0 + i. Ours makes s0 + i for each access.
   Proven: `size` as a variable (else memcpy is written out), `i = 0` in front of loadPartition().
   Excluded: s[i] of a local pointer, an inline function toLower(char *), *s++, while, i++ in the store.
   Next: a macro or inline function with two pointers (destination and source). */
int cDir::init() {
    HEADER header;
    int size = sizeof(header);
    int i;
    memset(m_Config, 0, sizeof(m_Config));
    strcpy(m_Config, "Release");
    for (i = 0; m_Config[i] != 0; i++) {
        m_Config[i] = tolower(m_Config[i]);
    }
    i = 0;
    loadPartition("_DATA.AFS");
    m_pName = (char *)loadFile("GodHand.fst");
    memcpy(&header, m_pName, size);
    m_pEntry = (ENTRY *)(m_pName + header.entryOffset);
    m_pName += header.nameOffset;
    ENTRY *p = m_pEntry;
    for (; i < m_Num; i++, p++) {
        if (p->type == ENTRY_DIR && p->pChild != 0) {
            p->pChild = (ENTRY *)((u32)p->pChild + (u32)m_pEntry);
        }
        p->pName += (u32)m_pName;
    }
    return 1;
}

