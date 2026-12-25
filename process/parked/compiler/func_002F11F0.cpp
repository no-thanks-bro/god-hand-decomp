//@ f__FP1P@main:0x2f11f0
// Matches in full; types and names are stand-ins. Undecided is only how the numbers at 0x61b670, 0x61b674, 0x3c3bb0, 0x3c3bb4 are declared (docs/compiler.md):
// NF=1 plain: matches with the profile ee-gcc2.95.3-136-late-loads. NF=2 reference getter, NF=3 object: match with the unchanged build.
//   tools/try.py THIS -f f__FP1P@main:0x2f11f0 --add="-DNF=1" --profile ee-gcc2.95.3-136-late-loads
typedef unsigned int u32; typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef unsigned long u64;
#if NF == 1
#define NUM(T,n) extern T n;
#define N(n) n
#elif NF == 3
#define NUM(T,n) struct S_##n { T v; }; extern S_##n n;
#define N(n) n.v
#else
#define NUM(T,n) extern T n; inline T &get_##n() { return n; }
#define N(n) get_##n()
#endif
struct In { char p[0x16c]; u8 a; char p1[3]; u8 b; char p2[3]; int c; }; struct P { char p[0x110]; In *m_110; char p1[0x2b0 - 0x114]; int m_2b0, m_2b4; }; NUM(int, D_0061B674) NUM(u8, D_0061B670) NUM(u8, D_003C3BB0) NUM(int, D_003C3BB4)
extern char EspSys[]; int *func_00306030(void *, int, int); void func_002D9F68(P *, const char *, int, int); extern char D_0044EC08[], D_0044EC28[];
int f(P *p) {
    p->m_2b0 = p->m_110->a;
    p->m_2b4 = p->m_110->b;
    N(D_0061B674) = p->m_110->c;
    int *q = func_00306030(EspSys, p->m_2b0, p->m_2b4 + 1);
    if (q == 0) {
        func_002D9F68(p, D_0044EC08, p->m_2b0, p->m_2b4);
        return 0;
    }
    if (*q != 0x545345) {
        func_002D9F68(p, D_0044EC28, p->m_2b0, p->m_2b4);
        return 0;
    }
    N(D_003C3BB0) = 0;
    N(D_003C3BB4) = 0;
    N(D_0061B674) = 0;
    N(D_0061B670) = 0;
    return 1;
}
