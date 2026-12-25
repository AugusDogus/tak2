#include "port/types.h"
struct Cl { char d[0x60];
    virtual ~Cl();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual unsigned T();
};
struct Tk { char d[0x54];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void A(unsigned);
    virtual void B(unsigned);
};
struct Tk2 { char pad[0x50]; GP(Tk2) dummy; };
struct O { GP(Cl) clk; char pad[0x44]; GP(Tk) first; char pad2[0x10]; S32 i5c; };
extern "C" {
unsigned fn_80268654(Tk*);
int fn_802684C0(Tk*);
int fn_802685A8(Tk*);
void SoundGroup__ReleaseVoice(O*, Tk*);
int fn_802689FC(Tk*);
int fn_802689EC(Tk*);
unsigned fn_80268548(Tk*);
int SoundGroup__StartVoice(O*, Tk*);
void fn_80268564(Tk*, unsigned);
}
static inline Tk* Next(Tk* t) { return *(GP(Tk)*)((char*)t + 0x50); }
extern "C" void SoundGroup__Update(O* o)
{
    int cnt = 0;
    unsigned t = o->clk->T();
    Tk* n = o->first;
    if (n) do {
        Tk* next = Next(n);
        if (fn_80268654(n) && t >= fn_80268654(n)) n->A(t);
        if (fn_802684C0(n)) cnt++;
        if (fn_802685A8(n)) SoundGroup__ReleaseVoice(o, n);
        n = next;
    } while (n);
    if (cnt > o->i5c) o->i5c = cnt;
    n = o->first;
    if (n) do {
        if (fn_802689FC(n)) {
            if (!fn_802689EC(n) && !fn_802684C0(n) && t >= fn_80268548(n)) {
                if (SoundGroup__StartVoice(o, n)) n->B(t);
                else fn_80268564(n, t);
            }
        }
        n = Next(n);
    } while (n);
}
