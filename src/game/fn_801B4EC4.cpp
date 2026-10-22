#include "port/types.h"
struct O { S32 x; };
struct L {
    S32 pad0; GP(char) name; S32 n1, n2; GP(GP(O)) p1; GP(GP(O)) p2;
    void Lists() {
        int i;
        for (i = 0; i < n1; i++) delete p1[i];
        if (p1) delete[] p1;
        p1 = 0; n1 = 0;
        for (i = 0; i < n2; i++) delete p2[i];
        if (p2) delete[] p2;
        p2 = 0; n2 = 0;
    }
    void Name() { if (name) { delete[] name; name = 0; } }
};
struct S { char pad[0xc]; L l;
    void Clear() { l.Lists(); l.Name(); }
};
extern "C" void fn_801B4EC4(S* s) { s->Clear(); }
