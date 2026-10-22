#include "port/types.h"
extern "C" { void fn_802FDC60(void* b); int fn_802FDF04(char* a, char* b, void* buf); int fn_802FD2C8(void* o, int u, void* s, char* c, int x, int y); extern F32 lbl_80406F88; }
struct E { char c[4]; E() {} };
struct B { char pad[0x41c]; F32 f; char pad2[0x100]; E e[5]; char pad3[0x340 - 20]; B() { fn_802FDC60(this); } };
extern "C" int fn_802FD238(void* o, char* a, char* b) {
    B buf;
    if (!fn_802FDF04(a, b, &buf)) return 0;
    buf.f = buf.f * lbl_80406F88;
    return fn_802FD2C8(o, 1, &buf, b, -1, -1);
}
