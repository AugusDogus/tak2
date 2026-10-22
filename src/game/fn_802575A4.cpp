#include "port/types.h"
extern "C" { int fn_8018E650(char* d, const char* f, ...); char* fn_80190CB4(char* d, const char* s); extern char lbl_80380F5C[]; extern char lbl_80380F64[]; extern char lbl_80380F6C[]; extern char lbl_80380F78[]; extern char lbl_80380F84[]; }
struct O { char pad[0x10]; S32 c10; };
extern "C" int fn_802575A4(O* o, char* buf, int n) {
    buf[0] = 0;
    int rem = n - 1;
    rem = rem - o->c10;
    if (rem >= 0) {
        fn_8018E650(buf, lbl_80380F5C, (int)o->c10, lbl_80380F64);   // "%-*s": an int through ... (explicit for the host wrapper types)
        rem -= 10;
        if (rem < 0) return 1;
        fn_80190CB4(buf, lbl_80380F6C);
        rem -= 10;
        if (rem < 0) return 1;
        fn_80190CB4(buf, lbl_80380F78);
        if (rem - 10 < 0) return 1;
        fn_80190CB4(buf, lbl_80380F84);
    }
    return 1;
}
