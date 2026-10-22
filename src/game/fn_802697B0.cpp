#include "port/types.h"
extern "C" { extern char lbl_80382128[]; void fn_8026956C(void* o); void fn_80268DB8(void* o, int a); }
struct A { GP(GP(char)) data; S32 n; };
struct O { char pad[0x64]; GP(char) vt; char pad2[4]; GP(A) p70; };
extern "C" void fn_802697B0(O* o, int a) {
    o->vt = lbl_80382128;
    fn_8026956C(o);
    char* hdr = (char*)o + 0x68;
    A* arr = *(GP(A)*)(hdr + 8);
    if (arr) {
        int n = arr->n;
        if (n > 0) {
            int i = 0;
            do {
                if ((*(GP(A)*)(hdr + 8))->data[i]) delete[] (*(GP(A)*)(hdr + 8))->data[i];
                i++;
            } while (--n);
        }
        A* t = *(GP(A)*)(hdr + 8);
        if (t) {
            if (t->data) delete t->data;
            delete t;
        }
        *(GP(A)*)(hdr + 8) = 0;
    }
    fn_80268DB8(o, a);
}
