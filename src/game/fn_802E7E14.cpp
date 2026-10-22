#include "port/types.h"
extern "C" { char* fn_80190CB4(char* d, const char* s); void fn_801CE860(int h, char* b); extern S32 lbl_8038A148[]; extern char lbl_8038A150[]; }
struct Buf { S32 a, b; char rest[0x68]; };
extern "C" int fn_802E7E14(S32* o, const char* name) {
    Buf b;
    b.a = lbl_8038A148[0];
    b.b = lbl_8038A148[1];
    char* s = (char*)&b;
    fn_80190CB4(s, name);
    int i = 0;
    char* p = s;
    while (1) {
        char c = s[i];
        if (c == 0) break;
        if (c == 0x2e) { p[i] = 0; break; }
        i++;
    }
    fn_80190CB4(s, lbl_8038A150);
    fn_801CE860(*o, s);
    return 1;
}
