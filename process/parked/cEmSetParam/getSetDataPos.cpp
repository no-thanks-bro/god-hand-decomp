/* MATCH with itof() (volatile, "memory") and -mvu0-use-vf0-vf15, together with createEm, setEmAll and getSetDataPos.
   Waits only for the decision on itof() (process/leads/asm_conv_review.md). Then: itof() into include/fpu.h, getPos() as a member of EM_SAVE. */
static inline f32 itof(int x) {
    f32 r;
    __asm__ __volatile__("mtc1 %1, %0\nnop\ncvt.s.w %0, %0" : "=f"(r) : "r"(x) : "memory");
    return r;
}
static inline cVec getPos(EM_SAVE *pSave) {
    cVec pos(itof(pSave->m_Pos[0]) * 0.05f, itof(pSave->m_Pos[1]) * 0.05f, itof(pSave->m_Pos[2]) * 0.05f);
    return pos;
}

cVec cEmSetParam::getSetDataPos(u32 no) {
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave) {
        return getPos(pSave);
    }
    return ZeroVec;
}
