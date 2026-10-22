#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_801150AC=0 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=0
// ppcdiff-run: PPC_RET=fn_801150AC=0 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=4
// ppcdiff-run: PPC_RET=fn_801150AC=0 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=32
// ppcdiff-run: PPC_RET=fn_801150AC=0 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=64
// ppcdiff-run: PPC_RET=fn_801150AC=0 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=16388
// ppcdiff-run: PPC_RET=fn_801150AC=0 PPC_POKE=a1+0=0x92000000,0x920064d8=0x92100000,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=0
// ppcdiff-run: PPC_RET=fn_801150AC=0 PPC_POKE=a1+0=0x92000000,0x920064d8=0x92100000,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=4
// ppcdiff-run: PPC_RET=fn_801150AC=0 PPC_POKE=a1+0=0x92000000,0x920064d8=0x92100000,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=32
// ppcdiff-run: PPC_RET=fn_801150AC=0 PPC_POKE=a1+0=0x92000000,0x920064d8=0x92100000,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=64
// ppcdiff-run: PPC_RET=fn_801150AC=0 PPC_POKE=a1+0=0x92000000,0x920064d8=0x92100000,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=16388
// ppcdiff-run: PPC_RET=fn_801150AC=1 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=0
// ppcdiff-run: PPC_RET=fn_801150AC=1 PPC_POKE=a1+0=0x92000000,0x920064d8=0x92100000,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=0
// ppcdiff-run: PPC_RET=fn_801150AC=2 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=0
// ppcdiff-run: PPC_RET=fn_801150AC=2 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=32
// ppcdiff-run: PPC_RET=fn_801150AC=2 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=64
// ppcdiff-run: PPC_RET=fn_801150AC=2 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=16388
// ppcdiff-run: PPC_RET=fn_801150AC=2 PPC_POKE=a1+0=0x92000000,0x920064d8=0x92100000,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=0
// ppcdiff-run: PPC_RET=fn_801150AC=2 PPC_POKE=a1+0=0x92000000,0x920064d8=0x92100000,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=32
// ppcdiff-run: PPC_RET=fn_801150AC=2 PPC_POKE=a1+0=0x92000000,0x920064d8=0x92100000,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=64
// ppcdiff-run: PPC_RET=fn_801150AC=2 PPC_POKE=a1+0=0x92000000,0x920064d8=0x92100000,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=16388
// ppcdiff-run: PPC_RET=fn_801150AC=3 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=0
// ppcdiff-run: PPC_RET=fn_801150AC=3 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=4
// ppcdiff-run: PPC_RET=fn_801150AC=3 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=32
// ppcdiff-run: PPC_RET=fn_801150AC=3 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=64
// ppcdiff-run: PPC_RET=fn_801150AC=3 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=16388
// ppcdiff-run: PPC_RET=fn_801150AC=3 PPC_POKE=a1+0=0x92000000,0x920064d8=0x92100000,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=0,0x92000098=0x92400000,0x80405708=0
// ppcdiff-run: PPC_RET=fn_801150AC=3 PPC_POKE=a1+0=0x92000000,0x920064d8=0x92100000,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=4,0x92000098=0x92400000,0x80405708=16
// ppcdiff-run: PPC_RET=fn_801150AC=3 PPC_POKE=a1+0=0x92000000,0x920064d8=0x92100000,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=32,0x92000098=0x92400000,0x80405708=0
// ppcdiff-run: PPC_RET=fn_801150AC=3 PPC_POKE=a1+0=0x92000000,0x920064d8=0x92100000,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=64,0x92000098=0x92400000,0x80405708=0
// ppcdiff-run: PPC_RET=fn_801150AC=3 PPC_POKE=a1+0=0x92000000,0x920064d8=0x92100000,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=16388,0x92000098=0x92400000,0x80405708=16
// ppcdiff-run: PPC_RET=fn_801150AC=4 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=0
// ppcdiff-run: PPC_RET=fn_801150AC=4 PPC_POKE=a1+0=0x92000000,0x920064d8=0x92100000,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=0
// ppcdiff-run: PPC_RET=fn_801150AC=3 PPC_POKE=a1+0=0x92000000,0x920064d8=0x92100000,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=4,0x92000098=0
// ppcdiff-run: PPC_RET=fn_801150AC=3 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=4,0x92000098=0
// ppcdiff-run: PPC_RET=fn_801150AC=3 PPC_POKE=a1+0=0x92000000,0x920064d8=0,0x92005bf8=0x92200000,0x922001a4=0x92300000,0x922001b0=0,0x92300000=4,0x92000098=0x92400000,0x80405708=0x10
#include "game/vtab.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
int fn_801150AC(char*, int);
void fn_8011C600(char*);
void fn_8005559C(char*, int, int, float);
void fn_8011E364(F32* out, char* src);     // out a1=3
void fn_8011BDD8(char*, int);
void fn_8011E644(char*);
void* fn_801BB8D8(int);
int fn_8009B7D4(int);
char* fn_80099AD4(char* p, int idx, F32* v, int);   // in a3=3
void fn_8009A874(char*, int);
void fn_8023AF58(char*, float);
extern GP(char) lbl_80404EDC;
extern S32 lbl_80405708;
extern F32 lbl_8036346C[], lbl_80363470[], lbl_80363474[];
}
// Actor (vptr at +0).
struct Actor {
    virtual char* A0(); virtual char* A1(); virtual char* A2(); virtual char* A3(); virtual char* A4();
    virtual char* Obj();                 // slot 5
};
// Controlled object (vptr at +0x30).
struct Ctl {
    char pad[0x30];
    virtual void c0(); VS8(a) VS2(b)
    virtual void Reset(int);             // slot 11
    VS5(d)
    virtual void Init();                 // slot 17
    VS2(e)
    virtual void Start();                // slot 20
};
struct V3 { F32 x, y, z; };

static inline unsigned PadFlags(char* P) {
    char* pad = F(char*, P, 0x5bf8);
    return F(unsigned, F(char*, pad, 0x1a4), F(int, pad, 0x1b0) * 0xd0);
}
// base + v * (3x3 matrix at P+0x40), row-vector form
static inline void Place(V3& out, const V3& base, const V3& v, char* P) {
    F32* M = (F32*)(P + 0x40);
    V3 r;
    r.z = v.y * M[5] + v.x * M[2] + v.z * M[8];
    r.x = v.x * M[0] + v.y * M[3] + v.z * M[6];
    r.y = v.x * M[1] + v.y * M[4] + v.z * M[7];
    out.x = base.x + r.x; out.y = base.y + r.y; out.z = base.z + r.z;
}
static inline void Attach(Ctl* g, char* P, float zero) {
    char* a = F(char*, P, 0x98);
    F(char*, g, 0x374) = a;
    if (a) {
        F(char*, g, 0x28) = ((Actor*)a)->Obj();
        char* w = F(char*, g, 0x374);
        char* r = ((Actor*)w)->Obj();
        int m = lbl_80405708;
        F(char*, g, 0x378) = r;
        if (m) F(int, r, 0x10c) = F(int, r, 0x10c) | m;
    } else {
        F(char*, g, 0x378) = a;
        F(char*, g, 0x28) = a;
    }
}

// Player carry/throw state handler for state fn_801150AC(P): with a held object g (P+0x64d8) it resets/starts it, drops it when the
// grab button bits (0x20/0x40) are pressed, or places it at the hand offset; without one, the grab bit 0x4 spawns it (fn_80099AD4).
extern "C" void fn_80148834(char* T, int pa4) {
    char* P = F(char*, T, 0);
    int st = fn_801150AC(P, pa4);
    char* gp = F(char*, P, 0x64d8);
    float zero = lbl_8036346C[0];
    if (gp) {
        Ctl* g = (Ctl*)gp;
        if (st == 2) {
            fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, zero);
            unsigned fl = PadFlags(P);
            if (fl & 0x20) {
                PORT_TEMP0(V3, v8);
                v8.x = zero; v8.y = zero; v8.z = zero;
                V3 v18 = v8;
                F(V3, P, 0x5fa4) = v18;
                F(int, P, 0x5fc0) = 0;
                fn_8011E644(P + 0x5bfc);
            } else if (fl & 0x40) {
                Ctl* g2 = (Ctl*)F(char*, P, 0x64d8);
                PORT_TEMP0(V3, v8);
                fn_8011E364(&v8.x, P + 0x5bfc);
                F(V3, g2, 0x34) = v8;
                g2->Reset(0);
                fn_8011BDD8(F(char*, P, 0x5bf8), 0);
            }
        } else if (st == 3) {
            fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, zero);
            unsigned fl = PadFlags(P);
            if (fl & 4) {
                float z31 = lbl_8036346C[0];
                Ctl* g3 = (Ctl*)F(char*, P, 0x64d8);
                PORT_TEMP0(V3, v8);
                v8.x = lbl_80363470[0]; v8.z = lbl_80363474[0]; v8.y = z31;
                PORT_TEMP0(V3, v38);
                fn_8011E364(&v38.x, P + 0x5bfc);
                PORT_TEMP0(V3, v28);
                Place(v28, v38, v8, P);
                fn_8011BDD8(F(char*, P, 0x5bf8), 0);
                F(V3, g3, 0x34) = v28;
                F(float, g3, 0x6c) = z31;
                F(float, g3, 0x64) = z31;
                g3->Init();
                g3->Start();
                Attach(g3, F(char*, T, 0), z31);
            } else if (fl & 0x20) {
                fn_8023AF58(F(char*, P, 0x64d8), zero);
                fn_8011BDD8(F(char*, P, 0x5bf8), 1);
            }
        } else if (st == 0) {
            g->Reset(0);
            ((Ctl*)F(char*, F(char*, T, 0), 0x64d8))->Init();
            ((Ctl*)F(char*, F(char*, T, 0), 0x64d8))->Start();
            fn_8011BDD8(F(char*, F(char*, T, 0), 0x5bf8), 0);
        } else if (st == 1) {
            fn_8011C600(F(char*, P, 0x5bf8));
        }
    } else {
        if (st == 2) {
            fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, zero);
            unsigned fl = PadFlags(P);
            if (fl & 0x20) {
                PORT_TEMP0(V3, v8);
                v8.x = zero; v8.y = zero; v8.z = zero;
                V3 v18 = v8;
                F(V3, P, 0x5fa4) = v18;
                F(int, P, 0x5fc0) = (int)gp;
                fn_8011E644(P + 0x5bfc);
            } else if (fl & 0x40) {
                fn_8011BDD8(F(char*, P, 0x5bf8), 0);
            }
        } else if (st == 0) {
            if (PadFlags(P) & 4) {
                PORT_TEMP0(V3, v8);
                fn_8011E364(&v8.x, P + 0x5bfc);
                char* p = (char*)fn_801BB8D8(0x648);
                int idx = fn_8009B7D4(F(int, F(char*, P, 0x5bf8), 0x1b0));
                char* g2 = fn_80099AD4(p, idx, &v8.x, -2);
                fn_8009A874(g2, 0);
                if (PadFlags(F(char*, T, 0)) & 0x4000) F(int, g2, 0x63c) = 1;
                F(char*, F(char*, T, 0), 0x64d8) = g2;
                fn_8011BDD8(F(char*, F(char*, T, 0), 0x5bf8), 0);
            }
        } else if (st == 3) {
            fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, zero);
            unsigned fl = PadFlags(P);
            if (fl & 4) {
                PORT_TEMP0(V3, v8);
                PORT_TEMP0(V3, hand);
                fn_8011E364(&hand.x, P + 0x5bfc);
                char* p = (char*)fn_801BB8D8(0x648);
                int idx = fn_8009B7D4(F(int, F(char*, P, 0x5bf8), 0x1b0));
                char* g3p = fn_80099AD4(p, idx, &hand.x, -2);
                float z31 = lbl_8036346C[0];
                v8.z = lbl_80363470[0]; v8.x = z31; v8.y = z31;
                PORT_TEMP0(V3, v28);
                fn_8011E364(&v28.x, F(char*, T, 0) + 0x5bfc);
                PORT_TEMP0(V3, v18);
                Place(v18, v28, v8, F(char*, T, 0));
                fn_8011BDD8(F(char*, P, 0x5bf8), 0);
                Ctl* g3 = (Ctl*)g3p;
                F(V3, g3, 0x34) = v18;
                F(float, g3, 0x6c) = z31;
                F(float, g3, 0x64) = z31;
                g3->Init();
                g3->Start();
                Attach(g3, F(char*, T, 0), z31);
            } else if (fl & 0x20) {
                fn_8011BDD8(F(char*, P, 0x5bf8), 1);
            }
        } else if (st == 4) {
            fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, zero);
            fn_8011BDD8(F(char*, P, 0x5bf8), 0);
        }
    }
    F(int, T, 0xfc) = 1;
}
