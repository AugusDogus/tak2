#include "port/types.h"
#include "game/vtab.h"
struct P { char pad[0x54]; VS2(a) virtual int S2(); };
struct PP : P { };
struct Pn { char pad[0x54]; VS2(a) virtual int S2(); };
struct O { char pad[0x58]; S32 i58; char pad2[4]; S32 i60; };
extern "C" {
int fn_802684C0(Pn*);
S32* fn_80268488(Pn*);
void* fn_8025E3C4(S32*);
void* fn_802629DC(void*, int);
int fn_80268EC8(O*);
int fn_802694A4(O*, Pn*);
void fn_802684D8(Pn*, void*);
void fn_80262AC0(void*, void*);
int fn_802689F4(Pn*);
void fn_80269144(O*, Pn*);
}
extern "C" int fn_8026900C(O* o, Pn* p) {
    if (!p) return 0;
    if (fn_802684C0(p)) return 1;
    int k = *fn_80268488(p);
    void* y = fn_8025E3C4(fn_80268488(p));
    if (y) {
        void* z = 0;
        if (p->S2()) {
            z = fn_802629DC(y, k);
            if (z && fn_80268EC8(o) < o->i58) goto take;
            o->i60 = o->i60 + 1;
            if (fn_802694A4(o, p)) {
            take:
                if (!z) {
                    z = fn_802629DC(y, k);
                    if (!z) goto done;
                }
                fn_802684D8(p, z);
                return 1;
            }
        }
        if (z) fn_80262AC0(y, z);
    done:
        if (fn_802689F4(p)) fn_80269144(o, p);
    }
    return 0;
}
