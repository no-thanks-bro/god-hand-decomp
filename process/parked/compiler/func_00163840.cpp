//@ f__FP1P@main:0x163840
// Matches in full; types and names are stand-ins. Undecided is only how the numbers at 0x3bd9d0, 0x3bd9d4 are declared (docs/compiler.md):
// NF=1 plain: matches with the profile ee-gcc2.95.3-136-late-loads. NF=2 reference getter, NF=3 object: match with the unchanged build.
//   tools/try.py THIS -f f__FP1P@main:0x163840 --add="-DNF=1" --profile ee-gcc2.95.3-136-late-loads
typedef unsigned int u32; typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef unsigned long u64;
#if NF == 3
#define NUM(T,n) struct S_##n { T v; }; extern S_##n n;
#define N(n) n.v
#elif NF == 1
#define NUM(T,n) extern T n;
#define N(n) n
#else
#define NUM(T,n) extern T n; inline T &get_##n() { return n; }
#define N(n) get_##n()
#endif
struct Org { float a, b, x; }; struct I { char p0[0x1c]; Org *m_1c; char p1[0x2c - 0x20]; u32 m_Flag; char p2[8]; float x, y; };
struct P { char p0[0x5b]; s8 m_5b, m_5c; char p1[0x80 - 0x5d]; I *m_80; char p2[0xc4 - 0x84]; I *m_C4, *m_C8, *m_CC, *m_D0, *m_D4, *m_D8, *m_DC, *m_E0; char p3[0xf0 - 0xe4]; s8 m_f0; char p4[0x120 - 0xf1]; float m_120, m_124, m_128, m_12c; s16 m_130; u8 m_132; };
struct cVecQ { float x, y, z, w; cVecQ() {} cVecQ &operator=(const cVecQ &v) { if (this != &v) { x = v.x; y = v.y; z = v.z; } return *this; } cVecQ(const cVecQ &v) { asm("lqc2 $vf4,0(%1); sqc2 $vf4,0(%0)" : : "r"(this), "r"(&v)); } } __attribute__((aligned(16)));
struct Pt { float v[4]; };
extern cVecQ V0001; extern char D_00567D70[]; extern Pt D_0041F630[]; struct Sy { char p[0x1a0]; u64 m_1a0; char p2[0x56c - 0x1a8]; int m_56c; }; extern Sy Sy_ asm("Sys");
cVecQ func_001646C0(void *, float);
NUM(float, D_003BD9D0) NUM(float, D_003BD9D4)
void f(P *p) {
    cVecQ v = V0001;
    switch (p->m_5c) {
    case 0:
        N(D_003BD9D0) = 0.0f;
        p->m_5c++;
    case 1:
        if (p->m_f0 == -1) {
            p->m_5c++;
        } else {
            v = func_001646C0(D_00567D70, p->m_120 + (p->m_124 - p->m_120) * N(D_003BD9D0));
            p->m_80->x = v.x;
            p->m_80->y = v.y - 16.0f;
            N(D_003BD9D0) += 0.01f;
            p->m_DC->x = N(D_003BD9D0) * 623.0f + p->m_DC->m_1c->x;
            if (N(D_003BD9D0) > 1.0f) {
                N(D_003BD9D4) = p->m_124;
                p->m_128 = p->m_80->x;
                p->m_12c = p->m_80->y;
                p->m_5c++;
            }
        }
        break;
    case 2:
        p->m_E0->m_Flag &= ~0x8000000;
        p->m_C4->m_Flag &= ~0x8000000;
        p->m_CC->m_Flag |= 0x8000000;
        p->m_D8->m_Flag |= 0x8000000;
        p->m_D4->m_Flag |= 0x8000000;
        p->m_D0->m_Flag |= 0x8000000;
        switch (p->m_130) {
        case 0: p->m_C8->y = D_0041F630[Sy_.m_56c].v[0]; p->m_CC->m_Flag &= ~0x8000000; p->m_132 = 0; break;
        case 1: p->m_C8->y = D_0041F630[Sy_.m_56c].v[1]; p->m_D0->m_Flag &= ~0x8000000; p->m_132 = 0; break;
        case 2: p->m_C8->y = D_0041F630[Sy_.m_56c].v[2]; p->m_D4->m_Flag &= ~0x8000000; p->m_132 = 1; break;
        case 3: p->m_C8->y = D_0041F630[Sy_.m_56c].v[3]; p->m_D8->m_Flag &= ~0x8000000; p->m_132 = 1; break;
        }
        if (p->m_132 == 0) { p->m_80->x = p->m_128; p->m_80->y = p->m_12c; }
        if (p->m_132 == 1) { p->m_80->x = 255.0f; p->m_80->y = 283.0f; }
        if (Sy_.m_1a0 & 0x10000000) p->m_5c++;
        break;
    case 3:
        p->m_5c++;
        break;
    case 4:
        p->m_5c = 0;
        p->m_5b++;
        break;
    }
    if (p->m_5c != 1) N(D_003BD9D0) += 0.01f;
    p->m_DC->x = N(D_003BD9D0) * 623.0f + p->m_DC->m_1c->x;
    if (N(D_003BD9D0) > 2.0f) N(D_003BD9D0) = 0.0f;
}
