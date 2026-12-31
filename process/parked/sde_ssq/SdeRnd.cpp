/* 86.4%, only registers: rnd needs $v0 and ret $a0, ours has them the other way round (3 places).
   Cause: ret is only used for the return value, so it prefers $v0 and rnd keeps away from it (global.c, regs_someone_prefers); and cse makes ret, which lives longer, the first of the two copies (`ret = expr; rnd = ret`).
   Nearest: ret set in both arms with rnd as unsigned short (86.96%): rnd gets $v0, but one andi 0xFFFF too many and ret in $v1.
   Excluded: about 1500 combinations of the types of rnd, ret and a third copy, m_Rnd++ in one arm and the store in the other, an inline function around it, 4 minutes of tools/permute.py; a store and a `return` of its own in each arm (240 forms, 75% at best: the arms are not joined). */
unsigned char SdeRnd() {
    SDE_SYSTEM_WORK *sys = &Sde_system;
    short x = (short)sys->m_Rnd * 3;
    unsigned short lo = sys->m_Rnd + (x >> 8);
    int hi = (x >> 8) & 0xFF;
    lo &= 0xFF;
    int rnd = lo | (hi << 8);
    int ret = rnd;
    if (sys->m_Rnd == (short)rnd) {
        rnd = sys->m_Rnd;
        rnd++;
    }
    sys->m_Rnd = rnd;
    return ret;
}
