#include "port/types.h"
struct Names {
    S32 pad0;
    GP(char) buf;
    S32 n1, n2;
    GP(GP(char)) a1;
    GP(GP(char)) a2;
    void Clear() {
        int i;
        for (i = 0; i < n1; i++) delete a1[i];
        delete[] a1;
        a1 = 0; n1 = 0;
        for (i = 0; i < n2; i++) delete a2[i];
        delete[] a2;
        a2 = 0; n2 = 0;
    }
    void FreeBuf() { if (buf) { delete[] buf; buf = 0; } }
};
struct O { char a[0xc]; Names b; };
extern "C" void fn_802E7CD4(O* o)
{
    Names* a = &o->b; a->Clear(); o->b.FreeBuf();
}
