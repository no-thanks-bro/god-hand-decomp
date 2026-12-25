/* 40.91%: ours 20, original 22  [flow] +bnel -bnez; 3 blocks, the original 3. First version, only one or two forms tried. */
unsigned char SdeRnd() {
    SDE_SYSTEM_WORK *sys = &Sde_system;
    short old = sys->m_Rnd;
    unsigned char hi = (short)(old * 3) >> 8;
    unsigned char lo = old + hi;
    short rnd = lo | (hi << 8);

    if (rnd == sys->m_Rnd) {
        sys->m_Rnd++;
    } else {
        sys->m_Rnd = rnd;
    }
    return rnd;
}
