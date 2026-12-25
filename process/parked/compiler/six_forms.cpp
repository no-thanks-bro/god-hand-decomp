// Six pieces of the game with global variables, to compare forms and compilers (docs/compiler.md). Names and types are stand-ins; none is a full match.
// NF=1 plain, NF=2 reference getter, NF=3 object. Compared were the order and the number of the loads and stores.
typedef unsigned int u32; typedef short s16;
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
struct cVec { float x, y, z, w; cVec() {} cVec &operator=(const cVec &v) { if (this != &v) { x = v.x; y = v.y; z = v.z; } return *this; }
 cVec(const cVec &v) { asm("lqc2 $vf4,0(%1); sqc2 $vf4,0(%0)" : : "r"(this), "r"(&v)); } } __attribute__((aligned(16)));
/* A: 0x2c4940 */
struct Pl { char p[0x214]; virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual cVec &pos(); virtual cVec &ang(); };
Pl *Getplayer();
struct Sc { cVec m_pos; float m_ang; s16 m_14, m_16; }; struct Sv { void setCheckPoint(bool, const cVec *, const cVec *); }; struct Co { char p[0x14]; u32 m_14; };
NUM(Sc *, g_Sce) NUM(Sv *, g_SaveManager) NUM(Co *, CoreSave) struct Sy { char p[0x584]; u32 m_584; }; extern Sy Sys;
void A() {
    N(CoreSave)->m_14 |= 0x4000000;
    cVec pos = Getplayer()->pos();
    cVec ang = Getplayer()->ang();
    N(g_Sce)->m_16 = 0;
    N(g_Sce)->m_pos = pos;
    N(g_Sce)->m_ang = ang.y;
    N(g_SaveManager)->setCheckPoint(false, 0, 0);
    Sys.m_584 |= 0x8000000;
}
/* B: the end of 0x1f5c48, written out and with a member function */
struct Id { char p[0xf0]; int m_f0, m_f4; void reset() { m_f0 = 0; m_f4 = 0; } }; NUM(Id *, IDManager) void rel(void *);
void B1(void *p) { rel(p); N(IDManager)->m_f0 = 0; N(IDManager)->m_f4 = 0; }
void B2(void *p) { rel(p); N(IDManager)->reset(); }
/* C: r003:0x1a0 */
void *operator new(u32); void task(void *, void (*)(), int); void fn();
struct Fl { u32 b0:1, b1:1; }; struct Ev { char p[0x38]; Fl *m_38; }; extern Ev Event;
struct W1 { int m0; float m4, m8; W1() { m0 = 0; m4 = 0.5f; m8 = 0.01f; } }; struct W2 { int m0; float m4, m8; void init() { m0 = 0; m4 = 0.5f; m8 = 0.01f; } };
NUM(W1 *, g_W1) NUM(W2 *, g_W2)
void C1() { N(g_W1) = new W1; if (Event.m_38->b0 && Event.m_38->b1) task(N(g_Sce), fn, -1); }
void C2() { N(g_W2) = new W2; N(g_W2)->init(); if (Event.m_38->b0 && Event.m_38->b1) task(N(g_Sce), fn, -1); }
void C3() { N(g_W2) = new W2; N(g_W2)->m0 = 0; N(g_W2)->m4 = 0.5f; N(g_W2)->m8 = 0.01f; if (Event.m_38->b0 && Event.m_38->b1) task(N(g_Sce), fn, -1); }
/* D: 0x268ce0 */
struct Q { char p[0x3a0]; float r, g, b; }; struct O { char p[0x16f0]; float t; }; Q *find(O *, const char *);
NUM(float, s_r) NUM(float, s_g) NUM(float, s_b)
void D(O *o) { Q *q = find(o, "x"); if (q) { q->r = N(s_r) + o->t * (1.0f - N(s_r)); q->g = N(s_g) + o->t * (1.0f - N(s_g)); q->b = N(s_b) + o->t * (1.0f - N(s_b)); } }
/* E: 0x13aaf4 */
struct P { char p[0x400]; float a[3], pad, b[3]; }; NUM(int, s_no) struct T7 { float v[7]; }; extern T7 t1[], t2[];
void E(P *p, float t) { p->a[0] = p->a[0] * t + t1[N(s_no)].v[0] * (1.0f - t); p->a[1] = p->a[1] * t + t1[N(s_no)].v[1] * (1.0f - t); p->a[2] = p->a[2] * t + t1[N(s_no)].v[2] * (1.0f - t); p->b[0] = p->b[0] * t + t2[N(s_no)].v[0] * (1.0f - t); }
/* F: 0x154138 */
struct R { char p[0x1c]; float a; char p1[12]; float b; }; NUM(float, s_n) NUM(float, s_f)
void F(R *r) { r->a = (N(s_n) / (N(s_f) - N(s_n)) + 1.0f) * 255.0f; r->b = -255.0f / (N(s_f) - N(s_n)); }
