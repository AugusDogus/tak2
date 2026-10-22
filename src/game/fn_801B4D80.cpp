#include "port/types.h"
#include "game/vtab.h"
extern "C" { char* fn_80256CD0(void*, int); char* fn_80256D14(void*, int); int fn_80190E70(char*); char* fn_80190DEC(char*, char*); }
struct Src { char pad[0x18]; S32 n1; S32 n2; };
struct K { VS8(a) VS2(b) virtual void V10(); };
struct S {
    GP(Src) src; char pad[8]; GP(K) dummy;
};
struct T {
    GP(Src) src; char pad[8]; S32 vp; S32 z; S32 n1, n2; GP(GP(char)) p1; GP(GP(char)) p2;
    void Init() {
        n1 = src->n1;
        n2 = src->n2;
        p1 = new char*[n1];
        p2 = new char*[n2];
        int i;
        for (i = 0; i < n1; i++) {
            char* s = fn_80256CD0(src, i);
            if (s) { GP(char)* b = p1; b[i] = new char[fn_80190E70(s) + 1]; fn_80190DEC(p1[i], s); }
        }
        for (i = 0; i < n2; i++) {
            char* s = fn_80256D14(src, i);
            if (s) { GP(char)* b = p2; b[i] = new char[fn_80190E70(s) + 1]; fn_80190DEC(p2[i], s); }
        }
        z = 0;
        ((K*)&vp)->V10();
    }
};
extern "C" void fn_801B4D80(T* t) { t->Init(); }
