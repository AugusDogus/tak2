#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_8025E998=0xffffffff,fn_8025EA2C=2 PPC_POKE=a1+8=0x81000000
// ppcdiff-run: PPC_RET=fn_8025E998=0xffffffff,fn_8025EA2C=0xffffffff PPC_POKE=a1+8=0x81000000
// ppcdiff-run: PPC_RET=fn_8025E998=1 PPC_POKE=a1+8=0x81000000
// ppcdiff-run: PPC_POKE=a1+8=0
// ppcdiff-run: PPC_FEWVALS=2
extern "C" { int fn_8025E998(void* o, char*); int fn_8025EA2C(void* o, char* key); char* fn_8025EAC0(void* o, char* p); }
struct T { char pad[0x18]; GP(char) p18; GP(char) p1c; };
struct O { char pad[8]; GP(T) t; };
extern "C" char* fn_8025EC08(O* o, char* key) {
    char* r = 0;
    if (o->t) {
        int i = fn_8025E998(o, key);
        if (i >= 0) return fn_8025EAC0(o, o->t->p1c + i * 0x14);
        i = fn_8025EA2C(o, key);
        if (i < 0) return 0;
        int off = i * 0x14;
        r = o->t->p18 + off;
    }
    return r;
}
