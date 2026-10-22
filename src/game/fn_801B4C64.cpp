#include "port/types.h"
struct E { S32 a; F32 b, c; };
extern "C" { int fn_8018E650(char*, const char*, ...); int fn_80190E70(char*); void fn_801CEB50(void*, char*, int); }
struct S { GP(void) f; char pad[0x28]; GP(E) arr;
    void Write(int i) {
        char buf[0x50];
        fn_8018E650(buf, "collisionType %d", arr[i].a);
        fn_801CEB50(f, buf, fn_80190E70(buf));
        fn_8018E650(buf, "cor %f", arr[i].b);
        fn_801CEB50(f, buf, fn_80190E70(buf));
        fn_8018E650(buf, "cog %f", arr[i].c);
        fn_801CEB50(f, buf, fn_80190E70(buf));
    }
};
extern "C" void fn_801B4C64(S* s, int i) { s->Write(i); }
