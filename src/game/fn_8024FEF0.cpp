#include "port/types.h"
#include "game/vtab.h"
struct Obj { char pad[0xc]; GP(char) list; GP(char) d10; };
struct H { char pad[0x34]; VS1(a) virtual int S1(); virtual int S2(int); virtual int S3(int, int); virtual int S4(Obj*, char*); };
extern "C" {
extern const char lbl_80380A40[];
int fn_8023E828(H*, char*);
int fn_80190E70(char*);
int fn_8018E650(char*, const char*, ...);
int fn_802AF10C(char*, S32*, char*);
}
extern "C" int fn_8024FEF0(H* h, Obj* a, char* name, char* d)
{
    if (fn_8023E828(h, name)) {
        int n = 1;
        int k = 16 - fn_80190E70(name);
        if (k > 0) {
            do {
                n *= 10;
                if (--k <= 0)
                    break;
            } while (n <= 0xccccccc);
            if (k > 0)
                n = 0x7fffffff;
        }
        char* list = a->list;
        int p = 1;
        char buf[0x18];
        int out;
        while (p < n) {
            fn_8018E650(buf, lbl_80380A40, name, p);
            if (fn_802AF10C(list, &out, buf) == 0)
                break;
            p++;
        }
        if (h->S2(p)) {
            int i = 1;
            for (; i < p; i++) {
                fn_8018E650(buf, lbl_80380A40, name, i);
                fn_802AF10C(list, &out, buf);
                if (!h->S3(i, out))
                    return h->S1();
            }
            if (d == 0)
                d = (char*)a + 0x10;
            if (h->S4(a, d))
                return 1;
        }
    }
    return h->S1();
}
