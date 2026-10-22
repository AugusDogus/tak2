#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80264A80=0 PPC_FEWVALS=2
#include "game/vtab.h"
struct Ob { char pad[0x60]; VS8(a) VS8(b) VS5(c) virtual int S21(); virtual char* S22(int); };
struct M { char pad[0x3c]; VS1(a) virtual int S1(void*); };
struct Tg { virtual void D0(); virtual int S1(char*, int, char*); };
struct Me { char pad[0x28]; VS2(a) virtual void S2(); };
struct OB { char pad0[0x20]; S32 h; S32 f24; };
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_8030C594(void);
void fn_802648D4(float, M*, int);
void fn_8026491C(float, M*, int);
void fn_8026422C(float, M*, int);
void fn_80264274(float, M*, int);
void fn_8026410C(M*, int, char*);
void fn_8026419C(M*, int, char*);
void fn_802649BC(M*, int);
int fn_80264A80(M*, int);
void fn_8026A5CC(int, int);
}
extern "C" void fn_80265FA8(Me* o, Ob* a, M* b, int t)
{
    if (F(int, o, 0x24)) {
        int r = fn_8030C594();
        int n = a->S21();
        int i = r - (r / n) * n;
        char* x = a->S22(i);
        int ok = F(Tg*, o, 0x34)->S1(x, t, (char*)o + 0x38);
        if (!ok) {
            int c = 1;
            if (F(int, o, 0x20) == 0)
                c = 0;
            if (c)
                o->S2();
        } else {
            int v = b->S1(o);
            F(int, o, 0x20) = v;
            fn_802648D4(F(float, o, 0x50), b, v);
            fn_8026491C(F(float, o, 0x54), b, F(int, o, 0x20));
            fn_8026410C(b, F(int, o, 0x20), (char*)o + 0x38);
            fn_8026419C(b, F(int, o, 0x20), (char*)o + 0x44);
            fn_8026422C(F(float, o, 0x58), b, F(int, o, 0x20));
            fn_80264274(F(float, o, 0x5c), b, F(int, o, 0x20));
            fn_802649BC(b, F(int, o, 0x20));
            int p = fn_80264A80(b, F(int, o, 0x20));
            if (p == 0) {
                if (F(int, o, 0x20))
                    fn_8026A5CC(F(int, o, 0x20), 3);
                F(int, o, 0x20) = p;
            }
        }
    }
}
