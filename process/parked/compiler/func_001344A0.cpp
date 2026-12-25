//@ f__FP1P@main:0x1344a0
// Matches in full; types and names are stand-ins. Undecided is only how the counter at 0x460d18 are declared (docs/compiler.md):
// NF=1 plain: matches with the profile ee-gcc2.95.3-136-late-loads. NF=2 reference getter, NF=3 object: match with the unchanged build.
//   tools/try.py THIS -f f__FP1P@main:0x1344a0 --add="-DNF=1" --profile ee-gcc2.95.3-136-late-loads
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
struct Q { Q *next; char p[0x2c]; virtual ~Q(); }; struct P { int a; Q *m_4; }; NUM(int, D_00460D18)
void f(P *p) {
    while (p->m_4) {
        Q *next = p->m_4->next;
        delete p->m_4;
        p->m_4 = next;
        N(D_00460D18)--;
    }
}
