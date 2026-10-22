#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=0
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern S32 lbl_80405624;
char* fn_801B9AC8(); int DVDConvertPathToEntrynum(const char*); int fn_8019E38C(int, void*);
void fn_801B8EDC(const char*); void fn_801B9B48(void*);
}
extern "C" int fn_801B92D8(const char* path, GP(char)* out, int flags) {
    lbl_80405624 = 0;
    *out = 0;
    char* e = fn_801B9AC8();
    if (out) {
        int neg = -1;
        F(int, e, 0) = flags;
        F(int, e, 4) = 0;
        F(int, e, 0x14) = 0;
        F(int, e, 0x18) = 0;
        F(int, e, 0x6c) = neg;
        int ok = 0;
        int n = DVDConvertPathToEntrynum(path);
        if (n != -1) { if (fn_8019E38C(n, e + 0x28)) ok = 1; }
        if (ok) {
            F(int, e, 8) = F(int, e, 0x5c);
            F(char*, e, 0x54) = e;
            *out = e;
            fn_801B8EDC(path);
            return 1;
        }
        fn_801B9B48(e);
    }
    lbl_80405624 = 1;
    return 0;
}
