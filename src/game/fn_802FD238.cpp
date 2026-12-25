#include "port/types.h"
extern "C" { void fn_802FDC60(void* b); int Water__ExecutePoolScript(char* a, char* b, void* buf); int fn_802FD2C8(void* o, int u, void* s, char* c, int x, int y); extern F32 lbl_80406F88; }
struct E { char c[0xb0]; E() {} };
struct B { char pad[0x9c]; E e[5]; char pad2[0x10]; F32 f; char pad3[0x440]; };
extern "C" int fn_802FD238(void* o, char* a, char* b) {
    B buf;
    fn_802FDC60(&buf);
    if (!Water__ExecutePoolScript(a, b, &buf)) return 0;
    buf.f *= lbl_80406F88;
    return fn_802FD2C8(o, 1, &buf, b, -1, -1);
}
